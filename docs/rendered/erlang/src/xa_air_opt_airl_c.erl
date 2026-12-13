% [Alien pure view (erlang) | 194 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_l_demanded_mask_fn/1, xa_air_opt_l_sl_fix_guard/3, xa_air_opt_l_inline_straight_mod/1, xa_air_opt_l_ic_push_vec/4, xa_air_opt_l_ic_incnts/5, xa_air_opt_l_ic_has_hcase_p/3, xa_air_opt_l_ifconv_fn/1, xa_air_opt_l_c3_selftest/0, xa_air_opt_l_af_s60_p/1, xa_air_opt_l_af_fdef_blks/4, xa_air_opt_l_af_var_imm/1, xa_air_opt_l_af_var_ublk/4, xa_air_opt_l_af_sort_arms/2, xa_air_opt_l_af_targets_safe_p/4, xa_air_opt_l_alg_fold_fn/1, xa_air_opt_loop_eq_to_u/8]).

%% Mask limit 2^58 (strictly inside 61-bit positive fixnums so all mask ops stay fixnum-exact).
% local
xa_air_opt_l_dm_lim() ->
    288230376151711744.

%% Trailing-zero bitmask `(2^k - 1)` for non-negative `i64` constant `c` (`0 < c < 2^58`); 0 for odd, `2^58 - 1` for 0.
%% True when `v` is an unboxed Alien fixnum integer (never an f64 or bignum, safe for `fx*` ops).
% local
xa_air_opt_l_dm_fx_p(V) ->
    case is_number(V) of
        true ->
            case (not is_float(V)) of true -> xa_air_l_fixnum_fits(V); false -> nil end;
        false -> nil
    end.

%% Bitmask of guaranteed trailing zeros of constant `c` within `[0, 2^58)`, or `0` otherwise.
% local
xa_air_opt_l_dm_tzm(C) ->
    case (not al_truthy(xa_air_opt_l_dm_fx_p(C))) of
        true -> 0;
        false -> case (C =:= 0) of
            true -> al_wrap((xa_air_opt_l_dm_lim() - 1));
            false -> case ((C < 0) orelse (C >= xa_air_opt_l_dm_lim())) of
                true -> 0;
                false -> al_wrap(((C band al_wrap((0 - C))) - 1))
            end
        end
    end.

%% Fill all bits below MSB of positive mask `m < 2^58` -> `(2^(msb(m)+1) - 1)`, or `'all` if outside range.
% local
xa_air_opt_l_dm_fill_low(M) ->
    case (M =:= all) of
        true -> all;
        false -> case (M =:= 0) of
            true -> 0;
            false -> case ((M < 0) orelse (M >= xa_air_opt_l_dm_lim())) of
                true -> all;
                false -> X1 = (M bor (M bsr 1)),
                X2 = (X1 bor (X1 bsr 2)),
                X3 = (X2 bor (X2 bsr 4)),
                X4 = (X3 bor (X3 bsr 8)),
                X5 = (X4 bor (X4 bsr 16)),
                (X5 bor (X5 bsr 32))
            end
        end
    end.

%% Trailing-zero mask of operand `opnd` from `lzm`, or 0.
% local
xa_air_opt_l_dm_op_lz(Opnd, Lzm) ->
    Tg = xa_air_v_op_tag(Opnd),
    case (Tg =:= 'imm-i') of
        true -> xa_air_opt_l_dm_tzm(xa_air_v_op_arg1(Opnd));
        false -> case (Tg =:= var) of
            true -> Z = maps:get(xa_air_v_op_arg1(Opnd), Lzm, nil),
            case is_number(Z) of
                true -> Z;
                false -> 0
            end;
            false -> 0
        end
    end.

%% True when fact list `fl` contains any `(range ...)` fact (so narrow demand must not drop high-bit masks).
% local
xa_air_opt_l_dm_has_range_p(Fl) ->
    case (Fl =:= nil orelse Fl =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fl)) andalso (al_car(al_car(Fl)) =:= "range")) of
            true -> true;
            false -> xa_air_opt_l_dm_has_range_p(al_cdr(Fl))
        end
    end.

%% Forward pass over instructions `i..n-1` recording guaranteed trailing-zero masks in `lzm`.
% local
xa_air_opt_l_dm_lz_insts(Insts, I, N, Valtbl, Lzm) ->
    case (I >= N) of
        true -> Lzm;
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Args = xa_air_inst_args(Ins),
            D0 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> al_car(Dsts);
                false -> nil
            end,
            Dnm = case (D0 =:= nil orelse D0 =:= []) of
                true -> nil;
                false -> xa_air_v_dst_name(D0)
            end,
            Dty = case (D0 =:= nil orelse D0 =:= []) of
                true -> "";
                false -> al_str(xa_air_v_dst_type(D0))
            end,
            Z = case (Dnm =:= nil orelse Dnm =:= []) of
                true -> 0;
                false -> case ((Op =:= "l.fix.word") andalso (Dty =:= "val") andalso (is_list(Args) andalso Args =/= [])) of
                    true -> (xa_air_opt_l_dm_op_lz(al_car(Args), Lzm) bor 7);
                    false -> case ((Op =:= "l.select") andalso
                        ((Dty =:= "i64") orelse (Dty =:= "val")) andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args)) andalso
                        al_pairp(al_cdr(al_cdr(Args)))) of
                        true -> (xa_air_opt_l_dm_op_lz(al_nth(1, Args), Lzm) band xa_air_opt_l_dm_op_lz(al_nth(2, Args), Lzm));
                        false -> case (not (Dty =:= "i64")) of
                            true -> 0;
                            false -> case ((Op =:= "l.val.bits") andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                                true -> Z0 = xa_air_opt_l_dm_op_lz(al_car(Args), Lzm),
                                Fxp = xa_air_v_has_fact_p(xa_air_v_val_facts(xa_air_v_op_arg1(al_car(Args)), Valtbl), "fix"),
                                case al_truthy(Fxp) of
                                    true -> (Z0 bor 7);
                                    false -> Z0
                                end;
                                false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub") orelse (Op =:= "l.or") orelse (Op =:= "l.xor")) andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    al_pairp(al_cdr(Args))) of
                                    true -> (xa_air_opt_l_dm_op_lz(al_nth(0, Args), Lzm) band xa_air_opt_l_dm_op_lz(al_nth(1, Args), Lzm));
                                    false -> case ((Op =:= "l.mul") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                        true -> (xa_air_opt_l_dm_op_lz(al_nth(0, Args), Lzm) bor xa_air_opt_l_dm_op_lz(al_nth(1, Args), Lzm));
                                        false -> case ((Op =:= "l.and") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                            true -> (xa_air_opt_l_dm_op_lz(al_nth(0, Args), Lzm) bor xa_air_opt_l_dm_op_lz(al_nth(1, Args), Lzm));
                                            false -> case ((Op =:= "l.shl") andalso
                                                (is_list(Args) andalso Args =/= []) andalso
                                                al_pairp(al_cdr(Args)) andalso
                                                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i')) of
                                                true -> K = xa_air_v_op_arg1(al_nth(1, Args)),
                                                case (al_truthy(xa_air_opt_l_dm_fx_p(K)) andalso (K >= 0) andalso (K < 57)) of
                                                    true ->
                                                        Lim1 = al_wrap((xa_air_opt_l_dm_lim() - 1)),
                                                        Z0_1 = xa_air_opt_l_dm_op_lz(al_nth(0, Args), Lzm),
                                                        Low = al_wrap((al_wrap((1 bsl (K band 63))) - 1)),
                                                        Hi = al_wrap(((Z0_1 band (Lim1 bsr (K band 63))) bsl (K band 63))),
                                                        (Low bor Hi);
                                                    false -> 0
                                                end;
                                                false -> 0
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end,
            xa_air_opt_l_dm_lz_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                case (Z > 0) of
                    true -> al_put(Lzm, Dnm, Z);
                    false -> Lzm
                end
            )
    end.

%% If block `blk` ends in a fixnum entry-guard (`l.and x 7 == 0` branching to `next` vs `trap`), record `x -> 7` in `lzm`.
% local
xa_air_opt_l_dm_lz_guard(Blk, Blocks, Blkidx, Lzm) ->
    G = xa_air_opt_l_sl_fix_guard(Blk, Blocks, Blkidx),
    case (G =:= nil orelse G =:= []) of
        true -> Lzm;
        false ->
            D0 = al_car(xa_air_inst_dsts(al_nth(2, G))),
            al_put(Lzm, xa_air_v_dst_name(D0), 7)
    end.

%% Compute forward trailing-zero map across all blocks `b..nb-1`.
% local
xa_air_opt_l_dm_lz_blks(Blocks, B, Nb, Blkidx, Valtbl, Lzm) ->
    case (B >= Nb) of
        true -> Lzm;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            _Th1 = Lzm,
            _Th2 = xa_air_opt_l_dm_lz_insts(Insts, 0, al_len(Insts), Valtbl, _Th1),
            _Th3 = xa_air_opt_l_dm_lz_guard(Blk, Blocks, Blkidx, _Th2),
            xa_air_opt_l_dm_lz_blks(Blocks, al_wrap((B + 1)), Nb, Blkidx, Valtbl, _Th3)
    end.

%% Merge demand `d` into demand map `dm` for SSA var `nm` (`'all` dominates); returns `(dm . changed)`.
% local
xa_air_opt_l_dm_add(Dm, Nm, D, Chg) ->
    Cur = maps:get(Nm, Dm, nil),
    case (Cur =:= all) of
        true -> al_cons(Dm, Chg);
        false -> case (D =:= all) of
            true -> al_cons(al_put(Dm, Nm, all), true);
            false -> case (D =:= 0) of
                true -> al_cons(Dm, Chg);
                false -> case (Cur =:= nil orelse Cur =:= []) of
                    true -> al_cons(al_put(Dm, Nm, D), true);
                    false -> Nv = (Cur bor D),
                    case (Nv =:= Cur) of
                        true -> al_cons(Dm, Chg);
                        false -> al_cons(al_put(Dm, Nm, Nv), true)
                    end
                end
            end
        end
    end.

%% Merge demand `d` onto a flat list of `'var` operands `vs` (used inside `'blk-ref` args).
% local
xa_air_opt_l_dm_mark_vars(Vs, D, Dm, Chg) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> al_cons(Dm, Chg);
        false ->
            O = al_car(Vs),
            case (xa_air_v_op_tag(O) =:= var) of
                true ->
                    R = xa_air_opt_l_dm_add(Dm, xa_air_v_op_arg1(O), D, Chg),
                    xa_air_opt_l_dm_mark_vars(al_cdr(Vs), D, al_car(R), al_cdr(R));
                false -> xa_air_opt_l_dm_mark_vars(al_cdr(Vs), D, Dm, Chg)
            end
    end.

%% Merge demand `d` onto all `'var` operands in `ops`; returns `(dm . changed)`.
% local
xa_air_opt_l_dm_mark_ops(Ops, D, Dm, Chg) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(Dm, Chg);
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case (Tg =:= var) of
                true -> R = xa_air_opt_l_dm_add(Dm, xa_air_v_op_arg1(O), D, Chg),
                xa_air_opt_l_dm_mark_ops(al_cdr(Ops), D, al_car(R), al_cdr(R));
                false -> case (Tg =:= 'blk-ref') of
                    true -> R_1 = xa_air_opt_l_dm_mark_vars(al_nth(2, O), D, Dm, Chg),
                    xa_air_opt_l_dm_mark_ops(al_cdr(Ops), D, al_car(R_1), al_cdr(R_1));
                    false -> case ((Tg =:= 'sw-arm') andalso al_pairp(al_nth(2, O)) andalso (al_car(al_nth(2, O)) =:= 'blk-ref')) of
                        true -> R_2 = xa_air_opt_l_dm_mark_vars(al_nth(2, al_nth(2, O)), D, Dm, Chg),
                        xa_air_opt_l_dm_mark_ops(al_cdr(Ops), D, al_car(R_2), al_cdr(R_2));
                        false -> xa_air_opt_l_dm_mark_ops(al_cdr(Ops), D, Dm, Chg)
                    end
                end
            end
    end.

%% Propagate backward bit demand across one instruction `ins`; returns `(dm . changed)`.
% local
xa_air_opt_l_dm_back_inst(Ins, Valtbl, Dm, Chg) ->
    Dsts = xa_air_inst_dsts(Ins),
    Op0 = xa_air_inst_op(Ins),
    Op = case is_list(Op0) of
        true -> Op0;
        false -> al_str(Op0)
    end,
    Args = xa_air_inst_args(Ins),
    D0 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
        true -> al_car(Dsts);
        false -> nil
    end,
    Dnm = case (D0 =:= nil orelse D0 =:= []) of
        true -> nil;
        false -> xa_air_v_dst_name(D0)
    end,
    Dty = case (D0 =:= nil orelse D0 =:= []) of
        true -> "";
        false -> al_str(xa_air_v_dst_type(D0))
    end,
    Od0 = case (Dnm =:= nil orelse Dnm =:= []) of
        true -> all;
        false ->
            V = maps:get(Dnm, Dm, nil),
            case (V =:= nil orelse V =:= []) of
                true -> 0;
                false -> V
            end
    end,
    Od = case (is_list(Dnm) andalso al_truthy(xa_air_opt_l_dm_has_range_p(xa_air_v_val_facts(Dnm, Valtbl)))) of
        true -> all;
        false -> Od0
    end,
    case (Dnm =:= nil orelse Dnm =:= []) of
        true -> xa_air_opt_l_dm_mark_ops(Args, all, Dm, Chg);
        false -> case ((Op =:= "l.fix.word") andalso (Dty =:= "val") andalso (is_list(Args) andalso Args =/= [])) of
            true -> Nd = case is_number(Od) of
                true -> (Od bor 7);
                false -> all
            end,
            xa_air_opt_l_dm_mark_ops([al_nth(0, Args)], Nd, Dm, Chg);
            false -> case ((Op =:= "l.val.bits") andalso (Dty =:= "i64") andalso (is_list(Args) andalso Args =/= [])) of
                true -> xa_air_opt_l_dm_mark_ops([al_nth(0, Args)], Od, Dm, Chg);
                false -> case ((Op =:= "l.select") andalso
                    ((Dty =:= "i64") orelse (Dty =:= "val")) andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    al_pairp(al_cdr(Args)) andalso
                    al_pairp(al_cdr(al_cdr(Args)))) of
                    true -> R1 = xa_air_opt_l_dm_mark_ops([al_nth(0, Args)], all, Dm, Chg),
                    xa_air_opt_l_dm_mark_ops(al_cdr(Args), Od, al_car(R1), al_cdr(R1));
                    false -> case (not (Dty =:= "i64")) of
                        true -> xa_air_opt_l_dm_mark_ops(Args, all, Dm, Chg);
                        false -> case ((Op =:= "l.and") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            al_pairp(al_cdr(Args)) andalso
                            (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i')) of
                            true -> C = xa_air_v_op_arg1(al_nth(1, Args)),
                            case (al_truthy(xa_air_opt_l_dm_fx_p(C)) andalso (C >= 0) andalso (C < xa_air_opt_l_dm_lim())) of
                                true ->
                                    Nd_1 = case (Od =:= all) of
                                        true -> C;
                                        false -> (Od band C)
                                    end,
                                    xa_air_opt_l_dm_mark_ops([al_nth(0, Args)], Nd_1, Dm, Chg);
                                false -> xa_air_opt_l_dm_mark_ops(Args, all, Dm, Chg)
                            end;
                            false -> case (((Op =:= "l.or") orelse (Op =:= "l.xor")) andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_pairp(al_cdr(Args))) of
                                true -> xa_air_opt_l_dm_mark_ops(Args, Od, Dm, Chg);
                                false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub") orelse (Op =:= "l.mul") orelse (Op =:= "l.neg")) andalso
                                    (is_list(Args) andalso Args =/= [])) of
                                    true -> xa_air_opt_l_dm_mark_ops(Args, xa_air_opt_l_dm_fill_low(Od), Dm, Chg);
                                    false -> case ((Op =:= "l.shl") andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args)) andalso
                                        (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i')) of
                                        true -> K = xa_air_v_op_arg1(al_nth(1, Args)),
                                        case (al_truthy(xa_air_opt_l_dm_fx_p(K)) andalso (K >= 0) andalso (K < 58) andalso is_number(Od)) of
                                            true -> xa_air_opt_l_dm_mark_ops([al_nth(0, Args)], (Od bsr (K band 63)), Dm, Chg);
                                            false -> xa_air_opt_l_dm_mark_ops(Args, all, Dm, Chg)
                                        end;
                                        false -> xa_air_opt_l_dm_mark_ops(Args, all, Dm, Chg)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Backward pass over instructions `i` down to `0`; returns `(dm . changed)`.
% local
xa_air_opt_l_dm_back_insts(Insts, I, Valtbl, Dm, Chg) ->
    case (I < 0) of
        true -> al_cons(Dm, Chg);
        false ->
            R = xa_air_opt_l_dm_back_inst(al_at(Insts, I), Valtbl, Dm, Chg),
            xa_air_opt_l_dm_back_insts(Insts, al_wrap((I - 1)), Valtbl, al_car(R), al_cdr(R))
    end.

%% Backward pass over blocks `b` down to `0`; returns `(dm . changed)`.
% local
xa_air_opt_l_dm_back_blks(Blocks, B, Valtbl, Dm, Chg) ->
    case (B < 0) of
        true -> al_cons(Dm, Chg);
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            R1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> al_cons(Dm, Chg);
                false -> xa_air_opt_l_dm_mark_ops(xa_air_term_args(Tm), all, Dm, Chg)
            end,
            Insts = xa_air_blk_insts(Blk),
            R2 = xa_air_opt_l_dm_back_insts(Insts, al_wrap((al_len(Insts) - 1)), Valtbl, al_car(R1), al_cdr(R1)),
            xa_air_opt_l_dm_back_blks(Blocks, al_wrap((B - 1)), Valtbl, al_car(R2), al_cdr(R2))
    end.

%% Run backward demand propagation to fixpoint (up to `left` sweeps); returns converged map or nil if unconverged.
% local
xa_air_opt_l_dm_back_fix(Blocks, Nb, Valtbl, Dm, Left) ->
    case (Left =< 0) of
        true -> nil;
        false ->
            R = xa_air_opt_l_dm_back_blks(Blocks, al_wrap((Nb - 1)), Valtbl, Dm, nil),
            case al_null(al_cdr(R)) of
                true -> al_car(R);
                false -> xa_air_opt_l_dm_back_fix(Blocks, Nb, Valtbl, al_car(R), al_wrap((Left - 1)))
            end
    end.

%% Find the FIRST redundant `(= (v i64) (l.and x (i M)))` in `insts[i..n-1]`; returns `(cons vnm x-op)` or nil.
%% Committing one mask removal per sweep and recomputing `lzm`/`dm` prevents simultaneous removals from invalidating each other.
% local
xa_air_opt_l_dm_find_one_insts(Insts, I, N, Lzm, Dm) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Args = xa_air_inst_args(Ins),
            case ((Op =:= "l.and") andalso
                (is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "i64") andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i')) of
                true ->
                    Vnm = xa_air_v_dst_name(al_car(Dsts)),
                    M = xa_air_v_op_arg1(al_nth(1, Args)),
                    D = maps:get(Vnm, Dm, nil),
                    case (al_truthy(xa_air_opt_l_dm_fx_p(M)) andalso
                        (M > 0) andalso
                        (M < xa_air_opt_l_dm_lim()) andalso
                        is_number(D) andalso
                        (D > 0) andalso
                        (D < xa_air_opt_l_dm_lim())) of
                        true ->
                            Cleared = al_wrap((D - (D band M))),
                            Lzx = xa_air_opt_l_dm_op_lz(al_nth(0, Args), Lzm),
                            case ((Cleared band Lzx) =:= Cleared) of
                                true -> al_cons(Vnm, al_nth(0, Args));
                                false -> xa_air_opt_l_dm_find_one_insts(Insts, al_wrap((I + 1)), N, Lzm, Dm)
                            end;
                        false -> xa_air_opt_l_dm_find_one_insts(Insts, al_wrap((I + 1)), N, Lzm, Dm)
                    end;
                false -> xa_air_opt_l_dm_find_one_insts(Insts, al_wrap((I + 1)), N, Lzm, Dm)
            end
    end.

%% Find the FIRST redundant mask across blocks `b..nb-1`; returns `(cons vnm x-op)` or nil.
% local
xa_air_opt_l_dm_find_one_blks(Blocks, B, Nb, Lzm, Dm) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            Hit = xa_air_opt_l_dm_find_one_insts(Insts, 0, al_len(Insts), Lzm, Dm),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> xa_air_opt_l_dm_find_one_blks(Blocks, al_wrap((B + 1)), Nb, Lzm, Dm)
            end
    end.

%% Drop the single dead `(= (vnm ...) ...)` definition across blocks `b..nb-1` immediately after substituting `vnm -> x`.
% local
xa_air_opt_l_dm_drop_def_insts(Insts, I, N, Vnm, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            MatchP = ((is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                (xa_air_v_dst_name(al_car(Dsts)) =:= Vnm)),
            xa_air_opt_l_dm_drop_def_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Vnm,
                case al_truthy(MatchP) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end
            )
    end.

% local
xa_air_opt_l_dm_drop_def_blks(Blocks, B, Nb, Vnm, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Ni = xa_air_opt_l_dm_drop_def_insts(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Vnm, nil),
            xa_air_opt_l_dm_drop_def_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Vnm,
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    Ni,
                    xa_air_blk_term(Blk),
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Iterate single-mask removals up to `rem` sweeps, recomputing `lzm` and `dm` fresh after every removal.
% local
xa_air_opt_l_dm_elim_iter(Blocks, Nb, Blkidx, Vt, Rem, Chg) ->
    case (Rem =< 0) of
        true -> al_cons(Blocks, Chg);
        false ->
            Lzm = xa_air_opt_l_dm_lz_blks(Blocks, 0, Nb, Blkidx, Vt, #{}),
            Dm1 = xa_air_opt_l_dm_back_fix(Blocks, Nb, Vt, #{}, 8),
            Hit = case (Dm1 =:= nil orelse Dm1 =:= []) of
                true -> nil;
                false -> xa_air_opt_l_dm_find_one_blks(Blocks, 0, Nb, Lzm, Dm1)
            end,
            case (Hit =:= nil orelse Hit =:= []) of
                true -> al_cons(Blocks, Chg);
                false ->
                    Rep = al_put(#{}, al_car(Hit), al_cdr(Hit)),
                    B1 = xa_air_opt_l_sl_apply_sm(Blocks, 0, Nb, Rep, nil),
                    B2 = xa_air_opt_l_dm_drop_def_blks(B1, 0, Nb, al_car(Hit), nil),
                    xa_air_opt_l_dm_elim_iter(B2, Nb, Blkidx, Vt, al_wrap((Rem - 1)), true)
            end
    end.

%% Stamp `(attr tag0 t)` onto any `(l.fix.word x)` lacking `tag0` whose input `x` has proven `lz >= 7` in `lzm`.
% local
xa_air_opt_l_dm_tag0_insts(Insts, I, N, Lzm, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Insts
end, Chg);
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Args = xa_air_inst_args(Ins),
            At = xa_air_inst_attrs(Ins),
            AddT0 = ((Op =:= "l.fix.word") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "tag0"))) andalso
                ((xa_air_opt_l_dm_op_lz(al_car(Args), Lzm) band 7) =:= 7)),
            Nins = case al_truthy(AddT0) of
                true ->
                    xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        Op0,
                        Args,
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        al_cons(["tag0", true], At)
                    );
                false -> Ins
            end,
            xa_air_opt_l_dm_tag0_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Lzm,
                al_cons(Nins, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> AddT0 end
            )
    end.

%% Apply `xa-air-opt-l-dm-tag0-insts` across blocks `b..nb-1`; returns `(blocks1 . changed)`.
% local
xa_air_opt_l_dm_tag0_blks(Blocks, B, Nb, Lzm, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blocks
end, Chg);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_opt_l_dm_tag0_insts(Insts, 0, al_len(Insts), Lzm, nil, nil),
            Nblk = case al_truthy(al_cdr(R)) of
                true ->
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_car(R),
                        xa_air_blk_term(Blk),
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_opt_l_dm_tag0_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Lzm,
                al_cons(Nblk, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(R) end
            )
    end.

%% Public AIR-L pass: eliminate `i64` `l.and x (i M)` masks one-at-a-time with fresh demand/known-zero recomputation,
%% then compute fresh `lzm` on the rewritten IR before re-stamping proven `(attr tag0 t)` on `l.fix.word`.
xa_air_opt_l_demanded_mask_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case (Nb =< 0) of
        true -> Fn;
        false ->
            Vt = xa_air_fn_valtbl(Fn),
            Bi = xa_air_fn_blkidx(Fn),
            Er = xa_air_opt_l_dm_elim_iter(Blocks, Nb, Bi, Vt, 64, nil),
            B1 = al_car(Er),
            LzmFinal = xa_air_opt_l_dm_lz_blks(B1, 0, Nb, Bi, Vt, #{}),
            T0r = xa_air_opt_l_dm_tag0_blks(B1, 0, Nb, LzmFinal, nil, nil),
            case (al_null(al_cdr(Er)) andalso al_null(al_cdr(T0r))) of
                true -> Fn;
                false -> xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(Fn, al_car(T0r), Bi))
            end
    end.

%% Check if block `blk` is a pure 3-inst fixnum type-guard (`l.val.bits p; l.and 7; l.eq 0; br c next trap`).
%% Returns `(list pnm next-id bits-inst m1-nm c2-nm)` or nil.
xa_air_opt_l_sl_fix_guard(Blk, Blks, Blkidx) ->
    Insts = xa_air_blk_insts(Blk),
    Tm = xa_air_blk_term(Blk),
    case ((not (al_len(Insts) =:= 3)) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(Blk), "handler")) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
        true -> nil;
        false ->
            I0 = al_at(Insts, 0),
            I1 = al_at(Insts, 1),
            I2 = al_at(Insts, 2),
            Targs = xa_air_term_args(Tm),
            case ((al_str(xa_air_inst_op(I0)) =:= "l.val.bits") andalso
                (al_str(xa_air_inst_op(I1)) =:= "l.and") andalso
                (al_str(xa_air_inst_op(I2)) =:= "l.eq") andalso
                (xa_list_len(Targs) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(1, Targs)) =:= 'blk-ref') andalso
                al_null(al_nth(2, al_nth(1, Targs))) andalso
                (xa_air_v_op_tag(al_nth(2, Targs)) =:= 'blk-ref') andalso
                al_null(al_nth(2, al_nth(2, Targs))) andalso
                al_pairp(xa_air_inst_args(I0)) andalso
                (xa_air_v_op_tag(al_car(xa_air_inst_args(I0))) =:= var)) of
                true ->
                    B0 = xa_air_v_dst_name(al_car(xa_air_inst_dsts(I0))),
                    A1 = xa_air_inst_args(I1),
                    M1 = xa_air_v_dst_name(al_car(xa_air_inst_dsts(I1))),
                    A2 = xa_air_inst_args(I2),
                    C2 = xa_air_v_dst_name(al_car(xa_air_inst_dsts(I2))),
                    Tid = maps:get(al_nth(1, al_nth(1, Targs)), Blkidx, nil),
                    Fid = maps:get(al_nth(1, al_nth(2, Targs)), Blkidx, nil),
                    case ((is_list(A1) andalso A1 =/= []) andalso
                        al_pairp(al_cdr(A1)) andalso
                        (al_nth(0, A1) =:= [var, B0]) andalso
                        (al_nth(1, A1) =:= ['imm-i', 7]) andalso
                        (is_list(A2) andalso A2 =/= []) andalso
                        al_pairp(al_cdr(A2)) andalso
                        (al_nth(0, A2) =:= [var, M1]) andalso
                        (al_nth(1, A2) =:= ['imm-i', 0]) andalso
                        (al_nth(0, Targs) =:= [var, C2]) andalso
                        is_number(Tid) andalso
                        is_number(Fid) andalso
                        al_truthy(begin
                            Fb = al_at(Blks, Fid),
                            Ft = xa_air_blk_term(Fb),
                            ((al_len(xa_air_blk_insts(Fb)) =:= 0) andalso
                                (not (Ft =:= nil orelse Ft =:= [])) andalso
                                (al_str(xa_air_term_op(Ft)) =:= "trap"))
                        end)) of
                        true -> [xa_air_v_op_arg1(al_car(xa_air_inst_args(I0))), Tid, I0, M1, C2];
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when none of the dropped peeled-guard temporary SSA names in `drops` are referenced by `insts` or `rv`.
% local
xa_air_opt_l_sl_drops_unused_p(Drops, Insts, Rv) ->
    case (Drops =:= nil orelse Drops =:= []) of
        true -> true;
        false -> case (al_truthy(xa_air_opt_l_ic_ops_use_p([Rv], al_car(Drops))) orelse
            al_truthy(xa_air_opt_l_ic_vec_uses_p(Insts, 0, al_len(Insts), al_car(Drops)))) of
            true -> nil;
            false -> xa_air_opt_l_sl_drops_unused_p(al_cdr(Drops), Insts, Rv)
        end
    end.

%% Walk linear fixnum entry-guard blocks from `bid` to a single pure straight-line body block.
%% Returns `(list body-blk guarded-pnames-set hoisted-bits-insts-fwd)` or nil.
% local
xa_air_opt_l_sl_peel_guards(Bid, Blks, Blkidx, Left, GpM, BitsAcc, Drops) ->
    case (Left =< 0) of
        true -> nil;
        false ->
            Blk = al_at(Blks, Bid),
            Rv = xa_air_opt_l_ic_ret1(Blk),
            case (not (Rv =:= nil orelse Rv =:= [])) of
                true ->
                    Insts = xa_air_blk_insts(Blk),
                    case ((al_len(Insts) =< 280) andalso
                        (xa_air_v_op_tag(Rv) =:= var) andalso
                        (not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                        al_truthy(xa_air_opt_l_ic_arm_ok_p(Insts, 0, al_len(Insts))) andalso
                        al_truthy(xa_air_opt_l_sl_drops_unused_p(Drops, Insts, Rv))) of
                        true -> [Blk, GpM, lists:reverse(BitsAcc)];
                        false -> nil
                    end;
                false ->
                    G = xa_air_opt_l_sl_fix_guard(Blk, Blks, Blkidx),
                    case (G =:= nil orelse G =:= []) of
                        true -> nil;
                        false ->
                            xa_air_opt_l_sl_peel_guards(
                                al_nth(1, G),
                                Blks,
                                Blkidx,
                                al_wrap((Left - 1)),
                                al_put(GpM, al_nth(0, G), true),
                                al_cons(al_nth(2, G), BitsAcc),
                                [al_nth(3, G) | al_cons(al_nth(4, G), Drops)]
                            )
                    end
            end
    end.

%% True when fact list `fs` contains only `"fix"` and/or `("range" lo hi)` facts (never var-referencing facts like `len-of`).
%% Allow `"fix"`, `(range lo hi)`, `(len-is K)`, and `(kind T)` facts on loop-splice candidates.
% local
xa_air_opt_l_sl_facts_ok_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false -> case (al_str(al_car(Fs)) =:= "fix") of
            true -> xa_air_opt_l_sl_facts_ok_p(al_cdr(Fs));
            false -> case (al_pairp(al_car(Fs)) andalso
                (al_str(al_car(al_car(Fs))) =:= "range") andalso
                al_pairp(al_cdr(al_car(Fs))) andalso
                al_pairp(al_cdr(al_cdr(al_car(Fs)))) andalso
                is_number(al_nth(1, al_car(Fs))) andalso
                is_number(al_nth(2, al_car(Fs)))) of
                true -> xa_air_opt_l_sl_facts_ok_p(al_cdr(Fs));
                false -> case (al_pairp(al_car(Fs)) andalso
                    (al_str(al_car(al_car(Fs))) =:= "len-is") andalso
                    al_pairp(al_cdr(al_car(Fs))) andalso
                    al_null(al_cdr(al_cdr(al_car(Fs)))) andalso
                    is_number(al_nth(1, al_car(Fs)))) of
                    true -> xa_air_opt_l_sl_facts_ok_p(al_cdr(Fs));
                    false -> case (al_pairp(al_car(Fs)) andalso
                        (al_str(al_car(al_car(Fs))) =:= "kind") andalso
                        al_pairp(al_cdr(al_car(Fs))) andalso
                        al_null(al_cdr(al_cdr(al_car(Fs))))) of
                        true -> xa_air_opt_l_sl_facts_ok_p(al_cdr(Fs));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Seed `gp-m` with every parameter in `ps` that carries `"fix"`, returning `'reject` on any non-fix/non-range fact.
% local
xa_air_opt_l_sl_seed_param_fix(Ps, GpM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> GpM;
        false ->
            P = al_car(Ps),
            Fs = xa_air_v_param_facts(P),
            case (Fs =:= nil orelse Fs =:= []) of
                true -> xa_air_opt_l_sl_seed_param_fix(al_cdr(Ps), GpM);
                false -> case al_truthy(xa_air_opt_l_sl_facts_ok_p(Fs)) of
                    true -> xa_air_opt_l_sl_seed_param_fix(
                        al_cdr(Ps),
                        case al_truthy(xa_air_v_has_fact_p(Fs, "fix")) of
                            true -> al_put(GpM, xa_air_v_param_name(P), true);
                            false -> GpM
                        end
                    );
                    false -> reject
                end
            end
    end.

%% True when every parameter in `ps` carries only plain, `(fix)`, or `(range lo hi)` facts.
% local
xa_air_opt_l_sl_params_fix_only_p(Ps) ->
    (not (xa_air_opt_l_sl_seed_param_fix(Ps, #{}) =:= reject)).

%% Collect `l.fix.word` and fixnum `h.const` definitions across `insts[i..n-1]` into `gp`.
% local
xa_air_opt_l_sl_fix_insts(Insts, I, N, Gp) ->
    case (I >= N) of
        true -> Gp;
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Dsts = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            D0 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> al_car(Dsts);
                false -> nil
            end,
            Dnm = case (D0 =:= nil orelse D0 =:= []) of
                true -> nil;
                false -> xa_air_v_dst_name(D0)
            end,
            IsFx = case is_list(Dnm) of
                true ->
                    case (Op =:= "l.fix.word") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (Op =:= "h.const") of
                                true ->
                                    case (is_list(Args) andalso Args =/= []) of
                                        true ->
                                            case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-i') of
                                                true ->
                                                    case is_number(xa_air_v_op_arg1(al_car(Args))) of
                                                        true ->
                                                            xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_car(Args)));
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            xa_air_opt_l_sl_fix_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case al_truthy(IsFx) of
                    true -> al_put(Gp, Dnm, true);
                    false -> Gp
                end
            )
    end.

%% Collect `l.fix.word` and fixnum `h.const` definitions across `blks[b..nb-1]` into `gp`.
% local
xa_air_opt_l_sl_fix_blks(Blks, B, Nb, Gp) ->
    case (B >= Nb) of
        true -> Gp;
        false ->
            Insts = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_opt_l_sl_fix_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_air_opt_l_sl_fix_insts(Insts, 0, al_len(Insts), Gp)
            )
    end.

%% Candidate descriptor `(list fn body-blk gp-m bits-insts)` for a straight-line pure helper, or nil.
% local
xa_air_opt_l_sl_cand_desc(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    Vt = xa_air_fn_valtbl(Fn),
    case ((Nb =< 0) orelse
        (not is_map(xa_air_fn_blkidx(Fn))) orelse
        (not is_map(Vt)) orelse
        (not (xa_air_fn_caps(Fn) =:= 0)) orelse
        al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(Fn)) orelse
        (not al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_fn_params(Fn), Vt))) orelse
        (not (xa_list_len(xa_air_fn_rets(Fn)) =:= 1))) of
        true -> nil;
        false ->
            Ep = xa_air_blk_params(al_at(Blks, 0)),
            Bps = case (Ep =:= nil orelse Ep =:= []) of
                true -> xa_air_fn_params(Fn);
                false -> Ep
            end,
            Gp0 = xa_air_opt_l_sl_seed_param_fix(Bps, #{}),
            case (Gp0 =:= reject) of
                true -> nil;
                false ->
                    R = xa_air_opt_l_sl_peel_guards(0, Blks, xa_air_fn_blkidx(Fn), 8, Gp0, nil, nil),
                    case (R =:= nil orelse R =:= []) of
                        true -> nil;
                        false -> [Fn, al_nth(0, R), al_nth(1, R), al_nth(2, R)]
                    end
            end
    end.

%% Index pure straight-line helpers (incl. guarded `ffi-export` helpers) by function name.
% local
xa_air_opt_l_sl_collect(Fns, M) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> M;
        false ->
            D = xa_air_opt_l_sl_cand_desc(al_car(Fns)),
            xa_air_opt_l_sl_collect(
                al_cdr(Fns),
                case (D =:= nil orelse D =:= []) of
                    true -> M;
                    false -> al_put(M, al_str(xa_air_fn_name(al_car(Fns))), D)
                end
            )
    end.

%% Check that every caller argument's type in `caller-vt` matches its corresponding callee parameter type.
% local
xa_air_opt_l_sl_args_ty_ok_p(Ps, Args, CallerVt) ->
    case ((Ps =:= nil orelse Ps =:= []) andalso (Args =:= nil orelse Args =:= [])) of
        true -> true;
        false -> case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
            true -> nil;
            false -> Aty = xa_air_v_op_type(al_car(Args), CallerVt),
            case ((not (Aty =:= nil orelse Aty =:= [])) andalso
                (al_str(Aty) =:= al_str(xa_air_v_param_type(al_car(Ps))))) of
                true -> xa_air_opt_l_sl_args_ty_ok_p(al_cdr(Ps), al_cdr(Args), CallerVt);
                false -> nil
            end
        end
    end.

%% Walk linear single-pred entry fixnum guards of a caller function to collect entry-proved fixnum params.
% local
xa_air_opt_l_sl_entry_fix_walk(Bid, Blks, Blkidx, Ic, Seen, Left, Fm) ->
    case ((Left =< 0) orelse maps:is_key(Bid, Seen)) of
        true -> Fm;
        false ->
            G = xa_air_opt_l_sl_fix_guard(al_at(Blks, Bid), Blks, Blkidx),
            case (G =:= nil orelse G =:= []) of
                true -> Fm;
                false ->
                    Nid = al_nth(1, G),
                    case ((Nid =:= 0) orelse (not (maps:get(Nid, Ic, nil) =:= 1))) of
                        true -> Fm;
                        false ->
                            xa_air_opt_l_sl_entry_fix_walk(
                                Nid,
                                Blks,
                                Blkidx,
                                Ic,
                                al_put(Seen, Bid, true),
                                al_wrap((Left - 1)),
                                al_put(Fm, al_nth(0, G), true)
                            )
                    end
            end
    end.

%% Collect vars in `insts[i..n-1]` statically known to hold tagged fixnums (`l.fix.word`, integer `h.const`, or `l.select`).
% local
xa_air_opt_l_sl_insts_fix(Insts, I, N, Fm) ->
    case (I >= N) of
        true -> Fm;
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            case (not ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts)))) of
                true -> xa_air_opt_l_sl_insts_fix(Insts, al_wrap((I + 1)), N, Fm);
                false ->
                    Dn = xa_air_v_dst_name(al_car(Dsts)),
                    Op0 = xa_air_inst_op(Ins),
                    Op = case is_list(Op0) of
                        true -> Op0;
                        false -> al_str(Op0)
                    end,
                    Args = xa_air_inst_args(Ins),
                    IsFx = case (Op =:= "l.fix.word") of
                        true -> true;
                        false -> case ((Op =:= "h.const") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            (xa_air_v_op_tag(al_car(Args)) =:= 'imm-i') andalso
                            al_truthy(begin
                                K = xa_air_v_op_arg1(al_car(Args)),
                                (is_number(K) andalso
                                    (not is_float(K)) andalso
                                    (K >= -1152921504606846976) andalso
                                    (K =< 1152921504606846975))
                            end)) of
                            true -> true;
                            false -> case ((Op =:= "l.select") andalso
                                (xa_list_len(Args) =:= 3) andalso
                                (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(al_nth(1, Args)), Fm) andalso
                                (xa_air_v_op_tag(al_nth(2, Args)) =:= var) andalso
                                maps:is_key(xa_air_v_op_arg1(al_nth(2, Args)), Fm)) of
                                true -> true;
                                false -> nil
                            end
                        end
                    end,
                    xa_air_opt_l_sl_insts_fix(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        case al_truthy(IsFx) of
                            true -> al_put(Fm, Dn, true);
                            false -> Fm
                        end
                    )
            end
    end.

%% Sweep all blocks `b..nb-1` to collect known-fixnum SSA vars into `fm`.
% local
xa_air_opt_l_sl_blks_fix(Blks, B, Nb, Fm) ->
    case (B >= Nb) of
        true -> Fm;
        false ->
            Insts = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_opt_l_sl_blks_fix(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_air_opt_l_sl_insts_fix(Insts, 0, al_len(Insts), Fm)
            )
    end.

%% Build caller known-fixnum var map (entry-guarded params when no catch handler exists + `l.fix.word` + int `h.const` + `l.select`).
%% Note: `xa-air-opt-l-sl-fix-guard` requires every failure edge to be an empty 0-inst `(trap ...)` block with 0 successors,
%% and each peeled guard block has strictly 3 pure ALU ops (0 calls), so every call in `fn` is strictly dominated by all peeled guards.
% local
xa_air_opt_l_sl_caller_fix_map(Fn, Blks, Nb) ->
    Bi = xa_air_fn_blkidx(Fn),
    Ic = xa_air_opt_l_ic_incnts(Blks, 0, Nb, Bi, #{}),
    _Th1 = case ((Nb > 0) andalso (not al_truthy(xa_air_opt_has_handler_p(Blks, 0, Nb)))) of
        true -> xa_air_opt_l_sl_entry_fix_walk(0, Blks, Bi, Ic, #{}, 8, #{});
        false -> #{}
    end,
    _Th2 = xa_air_opt_l_sl_blks_fix(Blks, 0, Nb, _Th1),
    xa_air_opt_l_sl_blks_fix(Blks, 0, Nb, _Th2).

%% Check that every guarded or `(fix)`-annotated parameter in `gp-m` receives a caller argument proven `fix` in `caller-vt` or `caller-fm`.
% local
xa_air_opt_l_sl_args_fix_p(Ps, Args, GpM, CallerVt, CallerFm) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> true;
        false -> case maps:is_key(xa_air_v_param_name(al_car(Ps)), GpM) of
            true -> case ((xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                al_truthy(begin
                    An = xa_air_v_op_arg1(al_car(Args)),
                    case maps:is_key(An, CallerFm) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_air_v_has_fact_p(xa_air_v_val_facts(An, CallerVt), "fix")
                    end
                end)) of
                true -> xa_air_opt_l_sl_args_fix_p(al_cdr(Ps), al_cdr(Args), GpM, CallerVt, CallerFm);
                false -> nil
            end;
            false -> xa_air_opt_l_sl_args_fix_p(al_cdr(Ps), al_cdr(Args), GpM, CallerVt, CallerFm)
        end
    end.

%% Substitute one AIR operand through var-replacement map `sm` (var-name -> operand).
% local
xa_air_opt_l_sl_sub_op(O, Sm) ->
    Tg = xa_air_v_op_tag(O),
    case (Tg =:= var) of
        true -> H = maps:get(xa_air_v_op_arg1(O), Sm, nil),
        case (H =:= nil orelse H =:= []) of
            true -> O;
            false -> H
        end;
        false -> case (Tg =:= 'blk-ref') of
            true -> ['blk-ref', al_nth(1, O), xa_air_opt_l_sl_sub_ops(al_nth(2, O), Sm, nil)];
            false -> case ((Tg =:= 'sw-arm') andalso al_pairp(al_nth(2, O)) andalso (al_car(al_nth(2, O)) =:= 'blk-ref')) of
                true -> Br = al_nth(2, O),
                [
                    'sw-arm',
                    al_nth(1, O),
                    ['blk-ref', al_nth(1, Br), xa_air_opt_l_sl_sub_ops(al_nth(2, Br), Sm, nil)]
                ];
                false -> O
            end
        end
    end.

%% Substitute an operand list through `sm`.
% local
xa_air_opt_l_sl_sub_ops(Ops, Sm, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_l_sl_sub_ops(al_cdr(Ops), Sm, al_cons(xa_air_opt_l_sl_sub_op(al_car(Ops), Sm), Acc))
    end.

%% Seed parameter substitution map `p_i -> arg_i`.
% local
xa_air_opt_l_sl_bind_params(Ps, Args, Sm) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Sm;
        false ->
            xa_air_opt_l_sl_bind_params(
                al_cdr(Ps),
                al_cdr(Args),
                al_put(Sm, xa_air_v_param_name(al_car(Ps)), al_car(Args))
            )
    end.

%% Splice renamed callee instructions `i..n-1` onto `acc`, extending local rename map `lm`.
% local
xa_air_opt_l_sl_splice(Cinsts, I, N, Pfx, Lm, Acc) ->
    case (I >= N) of
        true -> al_cons(Acc, Lm);
        false ->
            Ins = al_at(Cinsts, I),
            D0 = al_car(xa_air_inst_dsts(Ins)),
            Onm = xa_air_v_dst_name(D0),
            Nnm = (Pfx ++ Onm),
            Nargs = xa_air_opt_l_sl_sub_ops(xa_air_inst_args(Ins), Lm, nil),
            Nins = xa_air_mk_inst(
                [[Nnm, xa_air_v_dst_type(D0)]],
                xa_air_inst_op(Ins),
                Nargs,
                xa_air_inst_facts(Ins),
                xa_air_inst_src(Ins),
                xa_air_inst_attrs(Ins)
            ),
            xa_air_opt_l_sl_splice(
                Cinsts,
                al_wrap((I + 1)),
                N,
                Pfx,
                al_put(Lm, Onm, [var, Nnm]),
                al_cons(Nins, Acc)
            )
    end.

%% Splice renamed callee list instructions onto `acc`, extending local rename map `lm`.
% local
xa_air_opt_l_sl_splice_list(Xs, Pfx, Lm, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Acc, Lm);
        false ->
            Ins = al_car(Xs),
            D0 = al_car(xa_air_inst_dsts(Ins)),
            Onm = xa_air_v_dst_name(D0),
            Nnm = (Pfx ++ Onm),
            Nargs = xa_air_opt_l_sl_sub_ops(xa_air_inst_args(Ins), Lm, nil),
            Nins = xa_air_mk_inst(
                [[Nnm, xa_air_v_dst_type(D0)]],
                xa_air_inst_op(Ins),
                Nargs,
                xa_air_inst_facts(Ins),
                xa_air_inst_src(Ins),
                xa_air_inst_attrs(Ins)
            ),
            xa_air_opt_l_sl_splice_list(al_cdr(Xs), Pfx, al_put(Lm, Onm, [var, Nnm]), al_cons(Nins, Acc))
    end.

%% True when no key in `ks` starts with string prefix `pfx`.
% local
xa_air_opt_l_sl_pfx_free_keys_p(Ks, Pfx, Plen) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case al_truthy(begin
            K = al_car(Ks),
            case is_list(K) of
                true ->
                    case (al_len(K) >= Plen) of true -> string_eq_at(K, 0, Pfx); false -> nil end;
                false -> nil
            end
        end) of
            true -> nil;
            false -> xa_air_opt_l_sl_pfx_free_keys_p(al_cdr(Ks), Pfx, Plen)
        end
    end.

%% Choose a fresh prefix `<base><k>_` guaranteed unused as a prefix of any SSA var or block label in `fn`.
% local
xa_air_opt_l_sl_fresh_pfx(Base, Vks, Bks, K) ->
    Pfx = (Base ++ (al_str(K) ++ "_")),
    case (al_truthy(xa_air_opt_l_sl_pfx_free_keys_p(Vks, Pfx, al_len(Pfx))) andalso
        al_truthy(xa_air_opt_l_sl_pfx_free_keys_p(Bks, Pfx, al_len(Pfx)))) of
        true -> Pfx;
        false -> xa_air_opt_l_sl_fresh_pfx(Base, Vks, Bks, al_wrap((K + 1)))
    end.

%% True when a direct `call`/`call.u` instruction has no attributes or ownership facts blocking AIR-L splicing
%% (a `(ret-guard "fix")` attr is allowed iff the callee's return value is independently proved `"fix"` at the splice site).
% local
xa_air_opt_l_sl_call_attrs_ok_p(Ins, CallerVt) ->
    Attrs = xa_air_inst_attrs(Ins),
    Facts = xa_air_inst_facts(Ins),
    Rg = xa_air_v_get_attr(Attrs, "ret-guard"),
    ((not al_truthy(xa_air_v_has_attr_p(Attrs, "noinline"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(Attrs, "cap"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(Attrs, "caps"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(Attrs, "abi"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(Attrs, "handler"))) andalso
        (not al_truthy(xa_air_v_has_attr_p(Attrs, "safepoint"))) andalso
        ((Rg =:= nil orelse Rg =:= []) orelse (al_cdr(Rg) =:= "fix")) andalso
        (not al_truthy(xa_air_v_has_fact_p(Facts, "unique"))) andalso
        (not al_truthy(xa_air_v_has_fact_p(Facts, "consuming"))) andalso
        (not al_truthy(xa_air_opt_h_inline_dsts_unique_p(xa_air_inst_dsts(Ins), CallerVt)))).

%% True when any parameter in `ps` carries declared AIR facts that caller arguments must cover.
% local
xa_air_opt_l_sl_params_have_facts_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> nil;
        false -> case (not al_null(xa_air_v_param_facts(al_car(Ps)))) of
            true -> true;
            false -> xa_air_opt_l_sl_params_have_facts_p(al_cdr(Ps))
        end
    end.

%% Tighten `[lo . hi]` range `r` of var `vn` using dominating single-pred branch bounds `(lo-m . hi-m)` in `dom-b`.
% local
xa_air_opt_l_sl_apply_dom_b(Vn, R, DomB) ->
    case ((R =:= nil orelse R =:= []) orelse (DomB =:= nil orelse DomB =:= [])) of
        true -> R;
        false ->
            LoM = al_car(DomB),
            HiM = al_cdr(DomB),
            Lo0 = al_car(R),
            Hi0 = al_cdr(R),
            Lo1 = case maps:is_key(Vn, LoM) of
                true ->
                    Dl = maps:get(Vn, LoM, nil),
                    case (Dl > Lo0) of
                        true -> Dl;
                        false -> Lo0
                    end;
                false -> Lo0
            end,
            Hi1 = case maps:is_key(Vn, HiM) of
                true ->
                    Dh = maps:get(Vn, HiM, nil),
                    case (Dh < Hi0) of
                        true -> Dh;
                        false -> Hi0
                    end;
                false -> Hi0
            end,
            case (Lo1 =< Hi1) of
                true -> al_cons(Lo1, Hi1);
                false -> R
            end
    end.

%% Extract proven `[lo . hi]` untagged fixnum range from a leaf `i64` bits operand (`l.val.bits` or `imm-i` mult-of-8).
% local
xa_air_opt_l_sl_bits_leaf(Opnd, Valtbl, Blocks, DomB) ->
    Tg = xa_air_v_op_tag(Opnd),
    case (Tg =:= 'imm-i') of
        true -> K = xa_air_v_op_arg1(Opnd),
        case (is_number(K) andalso
            (not is_float(K)) andalso
            (al_mod(K, 8) == 0) andalso
            al_truthy(xa_air_opt_l_af_s60_p(K))) of
            true -> al_cons(al_div(K, 8), al_div(K, 8));
            false -> nil
        end;
        false -> case (Tg =:= var) of
            true -> Ve = xa_air_v_val_entry(xa_air_v_op_arg1(Opnd), Valtbl),
            B = case (Ve =:= nil orelse Ve =:= []) of
                true -> -1;
                false -> al_nth(3, Ve)
            end,
            Idx = case (Ve =:= nil orelse Ve =:= []) of
                true -> -1;
                false -> al_nth(4, Ve)
            end,
            case (not (is_number(B) andalso (B >= 0) andalso is_number(Idx) andalso (Idx >= 0))) of
                true -> nil;
                false ->
                    Ins = al_at(xa_air_blk_insts(al_at(Blocks, B)), Idx),
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case ((Op =:= "l.val.bits") andalso
                        (is_list(As) andalso As =/= []) andalso
                        (xa_air_v_op_tag(al_car(As)) =:= var)) of
                        true ->
                            Vn = xa_air_v_op_arg1(al_car(As)),
                            xa_air_opt_l_sl_apply_dom_b(Vn, xa_air_opt_kb_param_rng(xa_air_v_val_facts(Vn, Valtbl)), DomB);
                        false -> nil
                    end
            end;
            false -> nil
        end
    end.

%% Extract proven `[lo . hi]` untagged fixnum range from a leaf or `l.add`/`l.sub` of two leaf `i64` bits operands.
% local
xa_air_opt_l_sl_bits_range(Opnd, Valtbl, Blocks, DomB) ->
    R0 = xa_air_opt_l_sl_bits_leaf(Opnd, Valtbl, Blocks, DomB),
    case (is_list(R0) andalso R0 =/= []) of
        true -> R0;
        false -> case (not (xa_air_v_op_tag(Opnd) =:= var)) of
            true -> nil;
            false -> Ve = xa_air_v_val_entry(xa_air_v_op_arg1(Opnd), Valtbl),
            B = case (Ve =:= nil orelse Ve =:= []) of
                true -> -1;
                false -> al_nth(3, Ve)
            end,
            Idx = case (Ve =:= nil orelse Ve =:= []) of
                true -> -1;
                false -> al_nth(4, Ve)
            end,
            case (not (is_number(B) andalso (B >= 0) andalso is_number(Idx) andalso (Idx >= 0))) of
                true -> nil;
                false ->
                    Ins = al_at(xa_air_blk_insts(al_at(Blocks, B)), Idx),
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso (xa_list_len(As) =:= 2)) of
                        true ->
                            R1 = xa_air_opt_l_sl_bits_leaf(al_nth(0, As), Valtbl, Blocks, DomB),
                            R2 = xa_air_opt_l_sl_bits_leaf(al_nth(1, As), Valtbl, Blocks, DomB),
                            case ((is_list(R1) andalso R1 =/= []) andalso (is_list(R2) andalso R2 =/= [])) of
                                true ->
                                    Nlo = case (Op =:= "l.add") of
                                        true -> (al_car(R1) + al_car(R2));
                                        false -> (al_car(R1) - al_cdr(R2))
                                    end,
                                    Nhi = case (Op =:= "l.add") of
                                        true -> (al_cdr(R1) + al_cdr(R2));
                                        false -> (al_cdr(R1) - al_car(R2))
                                    end,
                                    case (al_truthy(xa_air_opt_l_af_s60_p(Nlo)) andalso al_truthy(xa_air_opt_l_af_s60_p(Nhi))) of
                                        true -> al_cons(Nlo, Nhi);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end
        end
    end.

%% Extract proven `[lo . hi]` fixnum range from constant `h.const`/`imm-i`, `l.fix.word (l.and _ (i 8*m))`,
%% or `l.fix.word` of ranged `l.val.bits` / `l.add`/`l.sub` expression (tightened by `dom-b`), or nil.
% local
xa_air_opt_l_sl_arg_range_leaf(A, Valtbl, Blocks, DomB) ->
    case ((xa_air_v_op_tag(A) =:= 'imm-i') andalso al_truthy(xa_air_opt_l_af_s60_p(xa_air_v_op_arg1(A)))) of
        true -> al_cons(xa_air_v_op_arg1(A), xa_air_v_op_arg1(A));
        false -> case (xa_air_v_op_tag(A) =:= var) of
            true -> An = xa_air_v_op_arg1(A),
            Pr = xa_air_opt_l_sl_apply_dom_b(An, xa_air_opt_kb_param_rng(xa_air_v_val_facts(An, Valtbl)), DomB),
            case (is_list(Pr) andalso Pr =/= []) of
                true -> Pr;
                false ->
                    Ve = xa_air_v_val_entry(An, Valtbl),
                    B = case (Ve =:= nil orelse Ve =:= []) of
                        true -> -1;
                        false -> al_nth(3, Ve)
                    end,
                    Idx = case (Ve =:= nil orelse Ve =:= []) of
                        true -> -1;
                        false -> al_nth(4, Ve)
                    end,
                    case (is_number(B) andalso (B >= 0) andalso is_number(Idx) andalso (Idx >= 0)) of
                        true ->
                            Ins = al_at(xa_air_blk_insts(al_at(Blocks, B)), Idx),
                            Op = al_str(xa_air_inst_op(Ins)),
                            As = xa_air_inst_args(Ins),
                            case ((Op =:= "h.const") andalso
                                (is_list(As) andalso As =/= []) andalso
                                (xa_air_v_op_tag(al_car(As)) =:= 'imm-i') andalso
                                al_truthy(xa_air_opt_l_af_s60_p(xa_air_v_op_arg1(al_car(As))))) of
                                true -> al_cons(xa_air_v_op_arg1(al_car(As)), xa_air_v_op_arg1(al_car(As)));
                                false -> case ((Op =:= "l.fix.word") andalso
                                    (is_list(As) andalso As =/= []) andalso
                                    (xa_air_v_op_tag(al_car(As)) =:= var)) of
                                    true -> Br = xa_air_opt_l_sl_bits_range(al_car(As), Valtbl, Blocks, DomB),
                                    case (is_list(Br) andalso Br =/= []) of
                                        true -> Br;
                                        false ->
                                            Ve2 = xa_air_v_val_entry(xa_air_v_op_arg1(al_car(As)), Valtbl),
                                            B2 = case (Ve2 =:= nil orelse Ve2 =:= []) of
                                                true -> -1;
                                                false -> al_nth(3, Ve2)
                                            end,
                                            I2 = case (Ve2 =:= nil orelse Ve2 =:= []) of
                                                true -> -1;
                                                false -> al_nth(4, Ve2)
                                            end,
                                            case (is_number(B2) andalso (B2 >= 0) andalso is_number(I2) andalso (I2 >= 0)) of
                                                true ->
                                                    In2 = al_at(xa_air_blk_insts(al_at(Blocks, B2)), I2),
                                                    Vi = case (al_str(xa_air_inst_op(In2)) =:= "l.and") of
                                                        true -> xa_air_opt_l_af_var_imm(xa_air_inst_args(In2));
                                                        false -> nil
                                                    end,
                                                    case ((not (Vi =:= nil orelse Vi =:= [])) andalso
                                                        al_truthy(xa_air_opt_l_af_u60_p(al_cdr(Vi))) andalso
                                                        (al_mod(al_cdr(Vi), 8) == 0)) of
                                                        true -> al_cons(0, al_div(al_cdr(Vi), 8));
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end
                                    end;
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end
            end;
            false -> nil
        end
    end.

%% Extend `xa-air-opt-l-sl-arg-range-leaf` by one `l.select` join (`min(lo1, lo2) .. max(hi1, hi2)`).
% local
xa_air_opt_l_sl_arg_range_dh(A, Valtbl, Blocks, DomHi) ->
    R0 = xa_air_opt_l_sl_arg_range_leaf(A, Valtbl, Blocks, DomHi),
    case (not (R0 =:= nil orelse R0 =:= [])) of
        true -> R0;
        false -> case (not (xa_air_v_op_tag(A) =:= var)) of
            true -> nil;
            false -> Ve = xa_air_v_val_entry(xa_air_v_op_arg1(A), Valtbl),
            B = case (Ve =:= nil orelse Ve =:= []) of
                true -> -1;
                false -> al_nth(3, Ve)
            end,
            Idx = case (Ve =:= nil orelse Ve =:= []) of
                true -> -1;
                false -> al_nth(4, Ve)
            end,
            case (not (is_number(B) andalso (B >= 0) andalso is_number(Idx) andalso (Idx >= 0))) of
                true -> nil;
                false ->
                    Ins = al_at(xa_air_blk_insts(al_at(Blocks, B)), Idx),
                    As = xa_air_inst_args(Ins),
                    case ((al_str(xa_air_inst_op(Ins)) =:= "l.select") andalso (xa_list_len(As) =:= 3)) of
                        true ->
                            R1 = xa_air_opt_l_sl_arg_range_leaf(al_nth(1, As), Valtbl, Blocks, DomHi),
                            R2 = xa_air_opt_l_sl_arg_range_leaf(al_nth(2, As), Valtbl, Blocks, DomHi),
                            case ((not (R1 =:= nil orelse R1 =:= [])) andalso (not (R2 =:= nil orelse R2 =:= []))) of
                                true ->
                                    al_cons(case (al_car(R1) < al_car(R2)) of
    true -> al_car(R1);
    false -> al_car(R2)
end, case (al_cdr(R1) > al_cdr(R2)) of
    true -> al_cdr(R1);
    false -> al_cdr(R2)
end);
                                false -> nil
                            end;
                        false -> nil
                    end
            end
        end
    end.

% local
xa_air_opt_l_sl_arg_range(A, Valtbl, Blocks) ->
    xa_air_opt_l_sl_arg_range_dh(A, Valtbl, Blocks, nil).

%% True when every fact in `need` is covered by `caller-fm` (`"fix"`), proven range `cr` (`(range lo hi)`/`"fix"`), or `caller-vt`.
% local
xa_air_opt_l_sl_need_covered_p(Need, A, Bp, CallerVt, CallerBlks, CallerFm, Cr) ->
    case (Need =:= nil orelse Need =:= []) of
        true -> true;
        false -> F = al_car(Need),
        case (((F =:= "fix") andalso
                ((not (Cr =:= nil orelse Cr =:= [])) orelse
                    ((xa_air_v_op_tag(A) =:= var) andalso maps:is_key(xa_air_v_op_arg1(A), CallerFm)))) orelse
            ((not (Cr =:= nil orelse Cr =:= [])) andalso
                (is_list(F) andalso F =/= []) andalso
                (al_str(al_car(F)) =:= "range") andalso
                (xa_list_len(F) =:= 3) andalso
                is_number(al_nth(1, F)) andalso
                is_number(al_nth(2, F)) andalso
                (al_car(Cr) >= al_nth(1, F)) andalso
                (al_cdr(Cr) =< al_nth(2, F))) orelse
            ((xa_air_v_op_tag(A) =:= var) andalso
                al_truthy(xa_air_opt_licm_facts_sub_p([F], xa_air_v_val_facts(xa_air_v_op_arg1(A), CallerVt))))) of
            true -> xa_air_opt_l_sl_need_covered_p(al_cdr(Need), A, Bp, CallerVt, CallerBlks, CallerFm, Cr);
            false -> nil
        end
    end.

%% Verify caller arguments cover callee parameter facts (with optional dominating-guard `dom-hi` range tightening).
% local
xa_air_opt_l_sl_args_facts_ok_dh(Cargs, Bps, CallerVt, CallerBlks, CallerFm, DomHi) ->
    case ((Cargs =:= nil orelse Cargs =:= []) orelse (Bps =:= nil orelse Bps =:= [])) of
        true -> ((Cargs =:= nil orelse Cargs =:= []) andalso (Bps =:= nil orelse Bps =:= []));
        false -> A = al_car(Cargs),
        Bp = al_car(Bps),
        Need = xa_air_v_param_facts(Bp),
        Aty = xa_air_v_op_type(A, CallerVt),
        Pty = xa_air_v_param_type(Bp),
        Cr = case (Need =:= nil orelse Need =:= []) of
            true -> nil;
            false -> xa_air_opt_l_sl_arg_range_dh(A, CallerVt, CallerBlks, DomHi)
        end,
        case ((not (Aty =:= nil orelse Aty =:= [])) andalso
            al_truthy(xa_air_type_eq_p(Aty, Pty)) andalso
            ((Need =:= nil orelse Need =:= []) orelse
                al_truthy(xa_air_opt_ll_args_ok_p([A], [Bp], CallerVt, CallerBlks)) orelse
                al_truthy(xa_air_opt_l_sl_need_covered_p(Need, A, Bp, CallerVt, CallerBlks, CallerFm, Cr)))) of
            true -> xa_air_opt_l_sl_args_facts_ok_dh(al_cdr(Cargs), al_cdr(Bps), CallerVt, CallerBlks, CallerFm, DomHi);
            false -> nil
        end
    end.

% local
xa_air_opt_l_sl_args_facts_ok_p(Cargs, Bps, CallerVt, CallerBlks, CallerFm) ->
    xa_air_opt_l_sl_args_facts_ok_dh(Cargs, Bps, CallerVt, CallerBlks, CallerFm, nil).

%% Verify caller arguments cover callee parameter facts (when any parameter declares facts).
% local
xa_air_opt_l_sl_pfs_ok_p(Bps, Cargs, CallerVt, CallerBlks, CallerFm) ->
    case (not al_truthy(xa_air_opt_l_sl_params_have_facts_p(Bps))) of
        true -> true;
        false -> xa_air_opt_l_sl_args_facts_ok_p(Cargs, Bps, CallerVt, CallerBlks, CallerFm)
    end.

%% True when `need` destination facts on a call are covered by the callee's return operand or its substituted caller var.
% local
xa_air_opt_l_sl_ret_facts_ok_p(Need, RvCal, RvSub, Callee, CallerVt) ->
    CalleeVt = xa_air_fn_valtbl(Callee),
    Cblks = xa_air_fn_blocks(Callee),
    case (Need =:= nil orelse Need =:= []) of
        true -> true;
        false -> case ((xa_air_v_op_tag(RvCal) =:= var) andalso
            al_truthy(xa_air_opt_l_sl_need_covered_p(
                Need,
                RvCal,
                nil,
                CalleeVt,
                Cblks,
                xa_air_opt_l_sl_caller_fix_map(Callee, Cblks, al_len(Cblks)),
                xa_air_opt_l_sl_arg_range(RvCal, CalleeVt, Cblks)
            ))) of
            true -> true;
            false -> case ((xa_air_v_op_tag(RvSub) =:= var) andalso
                al_truthy(xa_air_opt_licm_facts_sub_p(Need, xa_air_v_val_facts(xa_air_v_op_arg1(RvSub), CallerVt)))) of
                true -> true;
                false -> nil
            end
        end
    end.

%% Scan one block's instructions `i..n-1`, splicing calls to straight-line pure helpers in `cands`.
% local
xa_air_opt_l_sl_blk_insts(Insts, I, N, Cands, SelfNm, CallerVt, CallerBlks, CallerFm, MaxSz, Pfx0, Sm, Cnt, Acc, Chg) ->
    case (I >= N) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Sm, Cnt, Chg, CallerFm];
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Dsts = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            CalNm = case (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_truthy(xa_air_opt_l_sl_call_attrs_ok_p(Ins, CallerVt))) of
                true -> xa_air_v_callee_name(Args);
                false -> nil
            end,
            Desc = case (is_list(CalNm) andalso (not (CalNm =:= SelfNm))) of
                true -> maps:get(CalNm, Cands, nil);
                false -> nil
            end,
            Callee = case (Desc =:= nil orelse Desc =:= []) of
                true -> nil;
                false -> al_nth(0, Desc)
            end,
            Cargs = case (Desc =:= nil orelse Desc =:= []) of
                true -> nil;
                false -> xa_air_opt_l_sl_sub_ops(al_cdr(Args), Sm, nil)
            end,
            Bps = case (Desc =:= nil orelse Desc =:= []) of
                true -> nil;
                false ->
                    Cb0 = al_at(xa_air_fn_blocks(Callee), 0),
                    Ep = xa_air_blk_params(Cb0),
                    case (Ep =:= nil orelse Ep =:= []) of
                        true -> xa_air_fn_params(Callee);
                        false -> Ep
                    end
            end,
            BodyB = case (Desc =:= nil orelse Desc =:= []) of
                true -> nil;
                false -> al_nth(1, Desc)
            end,
            Rv0 = case (BodyB =:= nil orelse BodyB =:= []) of
                true -> nil;
                false -> xa_air_opt_l_ic_ret1(BodyB)
            end,
            NeedF0 = xa_air_inst_facts(Ins),
            NeedF = case ((not al_null(xa_air_v_get_attr(xa_air_inst_attrs(Ins), "ret-guard"))) andalso
                (not al_truthy(xa_air_v_has_fact_p(NeedF0, "fix")))) of
                true -> al_cons("fix", NeedF0);
                false -> NeedF0
            end,
            case ((not (Desc =:= nil orelse Desc =:= [])) andalso
                (al_len(xa_air_blk_insts(al_nth(1, Desc))) =< MaxSz) andalso
                (xa_list_len(Cargs) =:= xa_list_len(Bps)) andalso
                (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= al_str(al_car(xa_air_fn_rets(Callee)))) andalso
                al_truthy(xa_air_opt_l_sl_args_ty_ok_p(Bps, al_cdr(Args), CallerVt)) andalso
                al_truthy(xa_air_opt_l_sl_args_fix_p(Bps, Cargs, al_nth(2, Desc), CallerVt, CallerFm)) andalso
                al_truthy(xa_air_opt_l_sl_pfs_ok_p(Bps, Cargs, CallerVt, CallerBlks, CallerFm)) andalso
                al_truthy(xa_air_opt_l_sl_ret_facts_ok_p(
                    NeedF,
                    Rv0,
                    xa_air_opt_l_sl_sub_op(Rv0, xa_air_opt_l_sl_bind_params(Bps, Cargs, #{})),
                    Callee,
                    CallerVt
                ))) of
                true ->
                    Lm0 = xa_air_opt_l_sl_bind_params(Bps, Cargs, #{}),
                    Pfx = (Pfx0 ++ (al_str(Cnt) ++ "_")),
                    Sp0 = xa_air_opt_l_sl_splice_list(al_nth(3, Desc), Pfx, Lm0, Acc),
                    Sp = xa_air_opt_l_sl_splice(
                        xa_air_blk_insts(BodyB),
                        0,
                        al_len(xa_air_blk_insts(BodyB)),
                        Pfx,
                        al_cdr(Sp0),
                        al_car(Sp0)
                    ),
                    Rv = xa_air_opt_l_sl_sub_op(Rv0, al_cdr(Sp)),
                    case (xa_air_v_op_tag(Rv) =:= var) of
                        true ->
                            Fm1 = case al_truthy(xa_air_opt_l_sl_ret_facts_ok_p(["fix"], Rv0, xa_air_opt_l_sl_sub_op(Rv0, Lm0), Callee, CallerVt)) of
                                true -> al_put(CallerFm, xa_air_v_op_arg1(Rv), true);
                                false -> CallerFm
                            end,
                            xa_air_opt_l_sl_blk_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Cands,
                                SelfNm,
                                CallerVt,
                                CallerBlks,
                                Fm1,
                                MaxSz,
                                Pfx0,
                                al_put(Sm, xa_air_v_dst_name(al_car(Dsts)), Rv),
                                al_wrap((Cnt + 1)),
                                al_car(Sp),
                                true
                            );
                        false ->
                            Nins = case (al_len(Sm) =:= 0) of
                                true -> Ins;
                                false ->
                                    xa_air_mk_inst(
                                        Dsts,
                                        Op0,
                                        xa_air_opt_l_sl_sub_ops(Args, Sm, nil),
                                        NeedF0,
                                        xa_air_inst_src(Ins),
                                        xa_air_inst_attrs(Ins)
                                    )
                            end,
                            xa_air_opt_l_sl_blk_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Cands,
                                SelfNm,
                                CallerVt,
                                CallerBlks,
                                CallerFm,
                                MaxSz,
                                Pfx0,
                                Sm,
                                Cnt,
                                al_cons(Nins, Acc),
                                Chg
                            )
                    end;
                false ->
                    Nins_1 = case (al_len(Sm) =:= 0) of
                        true -> Ins;
                        false ->
                            xa_air_mk_inst(
                                Dsts,
                                Op0,
                                xa_air_opt_l_sl_sub_ops(Args, Sm, nil),
                                NeedF0,
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            )
                    end,
                    xa_air_opt_l_sl_blk_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Cands,
                        SelfNm,
                        CallerVt,
                        CallerBlks,
                        CallerFm,
                        MaxSz,
                        Pfx0,
                        Sm,
                        Cnt,
                        al_cons(Nins_1, Acc),
                        Chg
                    )
            end
    end.

%% Apply accumulated substitution `sm` across all blocks of `fn` when any splice occurred.
% local
xa_air_opt_l_sl_apply_sm(Blocks, B, Nb, Sm, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Ni = al_len(Insts),
            Ninsts = xa_air_opt_l_sl_apply_insts(Insts, 0, Ni, Sm, nil),
            Tm = xa_air_blk_term(Blk),
            Ntm = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(Tm),
                        xa_air_opt_l_sl_sub_ops(xa_air_term_args(Tm), Sm, nil),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    )
            end,
            xa_air_opt_l_sl_apply_sm(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Sm,
                al_cons(xa_air_mk_blk(
                    xa_air_blk_id(Blk),
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    Ninsts,
                    Ntm,
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Helper for `xa-air-opt-l-sl-apply-sm` over one block's instructions.
% local
xa_air_opt_l_sl_apply_insts(Insts, I, N, Sm, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            xa_air_opt_l_sl_apply_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Sm,
                al_cons(xa_air_mk_inst(
                    xa_air_inst_dsts(Ins),
                    xa_air_inst_op(Ins),
                    xa_air_opt_l_sl_sub_ops(xa_air_inst_args(Ins), Sm, nil),
                    xa_air_inst_facts(Ins),
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                ), Acc)
            )
    end.

%% Inline a plain `tailcall`/`tailcall.u` terminator (no `ret-guard`/ABI/handler attrs) into `blk` if its callee is in `cands`.
% local
xa_air_opt_l_sl_try_tail(Blk, Cands, SelfNm, CallerVt, CallerBlks, CallerFm, MaxSz, CallerRet, Pfx0, Sm, Cnt) ->
    Tm = xa_air_blk_term(Blk),
    Top = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false ->
            O = xa_air_term_op(Tm),
            case is_list(O) of
                true -> O;
                false -> al_str(O)
            end
    end,
    Targs = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    case (not (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
        al_null(xa_air_term_attrs(Tm)) andalso
        (is_list(Targs) andalso Targs =/= []) andalso
        is_list(CallerRet))) of
        true -> nil;
        false ->
            CalNm = xa_air_v_callee_name(Targs),
            Desc = case (is_list(CalNm) andalso (not (CalNm =:= SelfNm))) of
                true -> maps:get(CalNm, Cands, nil);
                false -> nil
            end,
            Callee = case (Desc =:= nil orelse Desc =:= []) of
                true -> nil;
                false -> al_nth(0, Desc)
            end,
            Cargs = case (Desc =:= nil orelse Desc =:= []) of
                true -> nil;
                false -> xa_air_opt_l_sl_sub_ops(al_cdr(Targs), Sm, nil)
            end,
            Bps = case (Desc =:= nil orelse Desc =:= []) of
                true -> nil;
                false ->
                    Cb0 = al_at(xa_air_fn_blocks(Callee), 0),
                    Ep = xa_air_blk_params(Cb0),
                    case (Ep =:= nil orelse Ep =:= []) of
                        true -> xa_air_fn_params(Callee);
                        false -> Ep
                    end
            end,
            case ((not (Desc =:= nil orelse Desc =:= [])) andalso
                (al_len(xa_air_blk_insts(al_nth(1, Desc))) =< MaxSz) andalso
                (xa_list_len(Cargs) =:= xa_list_len(Bps)) andalso
                (CallerRet =:= al_str(al_car(xa_air_fn_rets(Callee)))) andalso
                al_truthy(xa_air_opt_l_sl_args_ty_ok_p(Bps, al_cdr(Targs), CallerVt)) andalso
                al_truthy(xa_air_opt_l_sl_args_fix_p(Bps, Cargs, al_nth(2, Desc), CallerVt, CallerFm)) andalso
                al_truthy(xa_air_opt_l_sl_pfs_ok_p(Bps, Cargs, CallerVt, CallerBlks, CallerFm))) of
                true ->
                    BodyB = al_nth(1, Desc),
                    Lm0 = xa_air_opt_l_sl_bind_params(Bps, Cargs, #{}),
                    Pfx = (Pfx0 ++ (al_str(Cnt) ++ "_")),
                    CurI = xa_air_blk_insts(Blk),
                    Acc0 = xa_air_opt_l_ic_push_vec(CurI, 0, al_len(CurI), nil),
                    Sp0 = xa_air_opt_l_sl_splice_list(al_nth(3, Desc), Pfx, Lm0, Acc0),
                    Sp = xa_air_opt_l_sl_splice(
                        xa_air_blk_insts(BodyB),
                        0,
                        al_len(xa_air_blk_insts(BodyB)),
                        Pfx,
                        al_cdr(Sp0),
                        al_car(Sp0)
                    ),
                    Rv = xa_air_opt_l_sl_sub_op(xa_air_opt_l_ic_ret1(BodyB), al_cdr(Sp)),
                    Nblk = xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        xa_air_list_to_vec(lists:reverse(al_car(Sp))),
                        xa_air_mk_term("ret", [Rv], xa_air_term_src(Tm), nil),
                        xa_air_blk_attrs(Blk)
                    ),
                    [Nblk, al_wrap((Cnt + 1)), true];
                false -> nil
            end
    end.

%% Transitively resolve variable substitution chain `sm` (so out-of-order block vectors `[entry, use, def]` never leave dangling deleted defs).
% local
xa_air_opt_l_sl_res_op(O, Sm, Left) ->
    case (not (xa_air_v_op_tag(O) =:= var)) of
        true -> O;
        false ->
            H = maps:get(xa_air_v_op_arg1(O), Sm, nil),
            case (H =:= nil orelse H =:= []) of
                true -> O;
                false -> case (Left =< 0) of
                    true -> nil;
                    false -> xa_air_opt_l_sl_res_op(H, Sm, al_wrap((Left - 1)))
                end
            end
    end.

%% Flatten `sm` so every mapped key resolves directly to its final non-deleted operand.
% local
xa_air_opt_l_sl_flatten_sm(Ks, Sm, Lim, Out) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Out;
        false ->
            Rv = xa_air_opt_l_sl_res_op(maps:get(al_car(Ks), Sm, nil), Sm, Lim),
            case (Rv =:= nil orelse Rv =:= []) of
                true -> nil;
                false -> xa_air_opt_l_sl_flatten_sm(al_cdr(Ks), Sm, Lim, al_put(Out, al_car(Ks), Rv))
            end
    end.

%% Inline straight-line pure-ALU helpers across one caller function, then run ifconv + algebraic + demanded-mask cleanup.
% local
xa_air_opt_l_sl_inline_fn(Fn, Cands) ->
    case ((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "loop-opt"))) orelse
        (not is_map(xa_air_fn_valtbl(Fn))) orelse
        (not is_map(xa_air_fn_blkidx(Fn)))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            SelfNm = al_str(xa_air_fn_name(Fn)),
            CallerVt = xa_air_fn_valtbl(Fn),
            CallerBi = xa_air_fn_blkidx(Fn),
            CallerFm = xa_air_opt_l_sl_caller_fix_map(Fn, Blks, Nb),
            MaxSz = case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "wasm-compact")) of
                true -> 240;
                false -> 280
            end,
            Rets = xa_air_fn_rets(Fn),
            CallerRet = case ((is_list(Rets) andalso Rets =/= []) andalso al_null(al_cdr(Rets))) of
                true -> al_str(al_car(Rets));
                false -> nil
            end,
            Pfx0 = xa_air_opt_l_sl_fresh_pfx("_sl", maps:keys(CallerVt), maps:keys(CallerBi), 0),
            R = xa_air_opt_l_sl_blks(
                Blks,
                0,
                Nb,
                Cands,
                SelfNm,
                CallerVt,
                CallerFm,
                MaxSz,
                CallerRet,
                Pfx0,
                #{},
                0,
                nil,
                nil
            ),
            case al_null(al_nth(2, R)) of
                true -> Fn;
                false ->
                    B1 = xa_air_list_to_vec(lists:reverse(al_nth(0, R))),
                    Sm0 = al_nth(1, R),
                    SmN = al_len(Sm0),
                    Sm1 = case (SmN =:= 0) of
                        true -> Sm0;
                        false -> xa_air_opt_l_sl_flatten_sm(maps:keys(Sm0), Sm0, al_wrap((SmN + 1)), #{})
                    end,
                    case (Sm1 =:= nil orelse Sm1 =:= []) of
                        true -> Fn;
                        false ->
                            B2 = case (SmN =:= 0) of
                                true -> B1;
                                false -> xa_air_opt_l_sl_apply_sm(B1, 0, Nb, Sm1, nil)
                            end,
                            xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_alg_fold_fn(xa_air_opt_l_ifconv_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn_bi(Fn, B2, CallerBi)))))
                    end
            end
    end.

%% Loop over blocks `b..nb-1` splicing calls and tailcalls to straight-line pure helpers.
% local
xa_air_opt_l_sl_blks(Blks, B, Nb, Cands, SelfNm, CallerVt, CallerFm, MaxSz, CallerRet, Pfx0, Sm, Cnt, Acc, Chg) ->
    case (B >= Nb) of
        true -> [Acc, Sm, Chg];
        false ->
            Blk = al_at(Blks, B),
            R = xa_air_opt_l_sl_blk_insts(
                xa_air_blk_insts(Blk),
                0,
                al_len(xa_air_blk_insts(Blk)),
                Cands,
                SelfNm,
                CallerVt,
                Blks,
                CallerFm,
                MaxSz,
                Pfx0,
                Sm,
                Cnt,
                nil,
                nil
            ),
            Nblk0 = xa_air_mk_blk(
                xa_air_blk_id(Blk),
                xa_air_blk_name(Blk),
                xa_air_blk_params(Blk),
                al_nth(0, R),
                xa_air_blk_term(Blk),
                xa_air_blk_attrs(Blk)
            ),
            Tr = xa_air_opt_l_sl_try_tail(
                Nblk0,
                Cands,
                SelfNm,
                CallerVt,
                Blks,
                al_nth(4, R),
                MaxSz,
                CallerRet,
                Pfx0,
                al_nth(1, R),
                al_nth(2, R)
            ),
            Nblk = case (Tr =:= nil orelse Tr =:= []) of
                true -> Nblk0;
                false -> al_nth(0, Tr)
            end,
            Cnt1 = case (Tr =:= nil orelse Tr =:= []) of
                true -> al_nth(2, R);
                false -> al_nth(1, Tr)
            end,
            Chg1 = case Chg of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_nth(3, R) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            (not (Tr =:= nil orelse Tr =:= []))
                    end
            end,
            xa_air_opt_l_sl_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Cands,
                SelfNm,
                CallerVt,
                al_nth(4, R),
                MaxSz,
                CallerRet,
                Pfx0,
                al_nth(1, R),
                Cnt1,
                al_cons(Nblk, Acc),
                Chg1
            )
    end.

%% One sweep of straight-line pure-ALU helper inlining across `fns`; returns `(fns1 . changed)`.
% local
xa_air_opt_l_sl_mod_sweep(Fns, Cands, Acc, Chg) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            F0 = al_car(Fns),
            F1 = xa_air_opt_l_sl_inline_fn(F0, Cands),
            xa_air_opt_l_sl_mod_sweep(
                al_cdr(Fns),
                Cands,
                al_cons(F1, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (F1 =:= F0)) end
            )
    end.

%% True when AIR-L opcode string `op` is a safe `nogc` memory/FP/ALU op allowed inside spliced loops.
% local
xa_air_opt_l_sl_mem_op_p(Op) ->
    ((Op =:= "l.load") orelse
        (Op =:= "l.loadx") orelse
        (Op =:= "l.store") orelse
        (Op =:= "l.storex") orelse
        (Op =:= "l.fadd") orelse
        (Op =:= "l.fsub") orelse
        (Op =:= "l.fmul") orelse
        (Op =:= "l.fdiv") orelse
        (Op =:= "l.fsqrt") orelse
        (Op =:= "l.ffloor") orelse
        (Op =:= "l.fceil") orelse
        (Op =:= "l.ftrunc") orelse
        (Op =:= "l.fma") orelse
        (Op =:= "l.fmsub") orelse
        (Op =:= "l.fmin") orelse
        (Op =:= "l.fmax") orelse
        (Op =:= "l.fcmp") orelse
        (Op =:= "l.bitcast") orelse
        (Op =:= "l.cvt.f64.i64") orelse
        (Op =:= "l.cvt.i64.f64") orelse
        (Op =:= "l.add.ovf") orelse
        (Op =:= "l.sub.ovf") orelse
        (Op =:= "l.umulh") orelse
        (Op =:= "l.mulh")).

%% Build unique-predecessor map `tid -> pred-bid` (or `-1` if multi-pred) for dominating-guard range tightening.
%% Sound because callers with handlers or catch/arena regions are rejected by `xa-air-opt-l-sl-tail-loop-fn`.
% local
xa_air_opt_l_sl_pred_ops(Ops, B, Blkidx, Pm) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Pm;
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case (Tg =:= 'blk-ref') of
                true -> Tid = maps:get(al_nth(1, O), Blkidx, nil),
                xa_air_opt_l_sl_pred_ops(
                    al_cdr(Ops),
                    B,
                    Blkidx,
                    case (Tid =:= nil orelse Tid =:= []) of
                        true -> Pm;
                        false ->
                            al_put(Pm, Tid, case maps:is_key(Tid, Pm) of
                        true -> -1;
                        false -> B
                    end)
                    end
                );
                false -> case ((Tg =:= 'sw-arm') andalso al_pairp(al_nth(2, O))) of
                    true -> xa_air_opt_l_sl_pred_ops(al_cons(al_nth(2, O), al_cdr(Ops)), B, Blkidx, Pm);
                    false -> xa_air_opt_l_sl_pred_ops(al_cdr(Ops), B, Blkidx, Pm)
                end
            end
    end.

%% Map each block ID in `blks[b..nb-1]` to its unique CFG predecessor block ID, or `-1` if multi-pred.
% local
xa_air_opt_l_sl_uniq_preds(Blks, B, Nb, Blkidx, Pm) ->
    case (B >= Nb) of
        true -> Pm;
        false ->
            Tm = xa_air_blk_term(al_at(Blks, B)),
            xa_air_opt_l_sl_uniq_preds(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> Pm;
                    false -> xa_air_opt_l_sl_pred_ops(xa_air_term_args(Tm), B, Blkidx, Pm)
                end
            )
    end.

%% Extract `(list dir var-name bound)` (`'hi` or `'lo`) proved on the false edge of `br c other child`.
% local
xa_air_opt_l_sl_br_false_bnd(Pblk, ChildNm, Blks, Valtbl) ->
    Tm = xa_air_blk_term(Pblk),
    Top = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Tm))
    end,
    Ta = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    case (not ((Top =:= "br") andalso
        (xa_list_len(Ta) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(2, Ta)) =:= 'blk-ref') andalso
        (al_str(al_nth(1, al_nth(2, Ta))) =:= ChildNm))) of
        true -> nil;
        false ->
            Ve = xa_air_v_val_entry(xa_air_v_op_arg1(al_nth(0, Ta)), Valtbl),
            Cb = case (Ve =:= nil orelse Ve =:= []) of
                true -> -1;
                false -> al_nth(3, Ve)
            end,
            Ci = case (Ve =:= nil orelse Ve =:= []) of
                true -> -1;
                false -> al_nth(4, Ve)
            end,
            case (not (is_number(Cb) andalso (Cb >= 0) andalso is_number(Ci) andalso (Ci >= 0))) of
                true -> nil;
                false ->
                    Cins = al_at(xa_air_blk_insts(al_at(Blks, Cb)), Ci),
                    Cop = al_str(xa_air_inst_op(Cins)),
                    Cas = xa_air_inst_args(Cins),
                    case (not (((Cop =:= "l.gt") orelse
                            (Cop =:= "l.ge") orelse
                            (Cop =:= "l.eq") orelse
                            (Cop =:= "l.lt") orelse
                            (Cop =:= "l.le")) andalso
                        (xa_list_len(Cas) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Cas)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, Cas)) =:= 'imm-i'))) of
                        true -> nil;
                        false ->
                            K = xa_air_v_op_arg1(al_nth(1, Cas)),
                            case (not (al_truthy(xa_air_opt_l_af_s60_p(K)) andalso (al_mod(K, 8) == 0))) of
                                true -> nil;
                                false ->
                                    Ve2 = xa_air_v_val_entry(xa_air_v_op_arg1(al_nth(0, Cas)), Valtbl),
                                    B2 = case (Ve2 =:= nil orelse Ve2 =:= []) of
                                        true -> -1;
                                        false -> al_nth(3, Ve2)
                                    end,
                                    I2 = case (Ve2 =:= nil orelse Ve2 =:= []) of
                                        true -> -1;
                                        false -> al_nth(4, Ve2)
                                    end,
                                    case (not (is_number(B2) andalso (B2 >= 0) andalso is_number(I2) andalso (I2 >= 0))) of
                                        true -> nil;
                                        false ->
                                            Bi = al_at(xa_air_blk_insts(al_at(Blks, B2)), I2),
                                            Bas = xa_air_inst_args(Bi),
                                            case (not ((al_str(xa_air_inst_op(Bi)) =:= "l.val.bits") andalso
                                                (is_list(Bas) andalso Bas =/= []) andalso
                                                (xa_air_v_op_tag(al_car(Bas)) =:= var))) of
                                                true -> nil;
                                                false ->
                                                    Vn = xa_air_v_op_arg1(al_car(Bas)),
                                                    Qk = al_div(K, 8),
                                                    case (Cop =:= "l.gt") of
                                                        true -> [hi, Vn, Qk];
                                                        false -> case (Cop =:= "l.ge") of
                                                            true -> [hi, Vn, (Qk - 1)];
                                                            false -> case (Cop =:= "l.lt") of
                                                                true -> [lo, Vn, Qk];
                                                                false -> case (Cop =:= "l.le") of
                                                                    true -> [lo, Vn, (Qk + 1)];
                                                                    false -> case (Cop =:= "l.eq") of
                                                                        true -> Pr = xa_air_opt_kb_param_rng(xa_air_v_val_facts(Vn, Valtbl)),
                                                                        case ((is_list(Pr) andalso Pr =/= []) andalso (al_car(Pr) == Qk)) of
                                                                            true -> [lo, Vn, (Qk + 1)];
                                                                            false -> case ((is_list(Pr) andalso Pr =/= []) andalso (al_cdr(Pr) == Qk)) of
                                                                                true -> [hi, Vn, (Qk - 1)];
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

%% Walk up single-pred chain (up to `left` hops) from block `bid`, accumulating `(lo-m . hi-m)` dominating bounds.
% local
xa_air_opt_l_sl_dom_hi_walk(Bid, Blks, Upred, Valtbl, Left, Bnds) ->
    case ((Left =< 0) orelse (Bid =< 0)) of
        true -> Bnds;
        false ->
            Pb = maps:get(Bid, Upred, nil),
            case ((Pb =:= nil orelse Pb =:= []) orelse (Pb < 0)) of
                true -> Bnds;
                false ->
                    H = xa_air_opt_l_sl_br_false_bnd(
                        al_at(Blks, Pb),
                        al_str(xa_air_blk_name(al_at(Blks, Bid))),
                        Blks,
                        Valtbl
                    ),
                    LoM = al_car(Bnds),
                    HiM = al_cdr(Bnds),
                    Bnds1 = case (H =:= nil orelse H =:= []) of
                        true -> Bnds;
                        false -> case (al_nth(0, H) =:= hi) of
                            true -> Old = maps:get(al_nth(1, H), HiM, nil),
                            al_cons(LoM, case ((Old =:= nil orelse Old =:= []) orelse (al_nth(2, H) < Old)) of
    true -> al_put(HiM, al_nth(1, H), al_nth(2, H));
    false -> HiM
end);
                            false -> Old_1 = maps:get(al_nth(1, H), LoM, nil),
                            al_cons(case ((Old_1 =:= nil orelse Old_1 =:= []) orelse (al_nth(2, H) > Old_1)) of
    true -> al_put(LoM, al_nth(1, H), al_nth(2, H));
    false -> LoM
end, HiM)
                        end
                    end,
                    xa_air_opt_l_sl_dom_hi_walk(Pb, Blks, Upred, Valtbl, al_wrap((Left - 1)), Bnds1)
            end
    end.

%% Verify all instructions in `insts[i..n-1]` are safe `nogc` ALU/mem/FP ops (or optional mutual call to `mut-cal`).
%% Returns `(cons ok-p mut-callee-name-or-nil)` where `mut-callee` is `'none` (no calls), a string (1 target), or `'bad`.
% local
xa_air_opt_l_sl_mem_insts_ok_p(Insts, I, N, AllowMutP, MutTgt) ->
    case (I >= N) of
        true -> al_cons(true, MutTgt);
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            case (al_truthy(xa_air_opt_l_ic_op_ok_p(Op)) orelse al_truthy(xa_air_opt_l_sl_mem_op_p(Op))) of
                true -> xa_air_opt_l_sl_mem_insts_ok_p(Insts, al_wrap((I + 1)), N, AllowMutP, MutTgt);
                false -> case (al_truthy(AllowMutP) andalso
                    ((Op =:= "call") orelse (Op =:= "call.u")) andalso
                    al_pairp(xa_air_inst_args(Ins))) of
                    true -> Cnm = xa_air_v_callee_name(xa_air_inst_args(Ins)),
                    case (is_list(Cnm) andalso ((MutTgt =:= none) orelse (MutTgt =:= Cnm))) of
                        true -> xa_air_opt_l_sl_mem_insts_ok_p(Insts, al_wrap((I + 1)), N, AllowMutP, Cnm);
                        false -> al_cons(nil, bad)
                    end;
                    false -> al_cons(nil, bad)
                end
            end
    end.

%% Verify all blocks `bi..nb-1` of a loop candidate contain only allowed ops, safe param facts, and valid terms.
%% Returns `(cons ok-p mut-tgt)` (`'none` = 0 calls; string = tail-only mutual call target).
% local
xa_air_opt_l_sl_loop_blks_ok_p(Blks, Bi, Nb, Tot, MaxIns, AllowMemP, MutTgt) ->
    case (Bi >= Nb) of
        true -> al_cons((Tot =< MaxIns), MutTgt);
        false ->
            Blk = al_at(Blks, Bi),
            Insts = xa_air_blk_insts(Blk),
            Ni = al_len(Insts),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false ->
                    O = xa_air_term_op(Tm),
                    case is_list(O) of
                        true -> O;
                        false -> al_str(O)
                    end
            end,
            Targs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            Tok = case ((Top =:= "ret") andalso (is_list(Targs) andalso Targs =/= []) andalso al_null(al_cdr(Targs))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case ((Top =:= "jump") andalso
                        (is_list(Targs) andalso Targs =/= []) andalso
                        al_null(al_cdr(Targs)) andalso
                        (xa_air_v_op_tag(al_car(Targs)) =:= 'blk-ref')) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case ((Top =:= "br") andalso
                                (xa_list_len(Targs) =:= 3) andalso
                                (xa_air_v_op_tag(al_nth(1, Targs)) =:= 'blk-ref') andalso
                                (xa_air_v_op_tag(al_nth(2, Targs)) =:= 'blk-ref')) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case al_truthy(AllowMemP) of
                                        true ->
                                            case xa_air_opt_nonuser_trap_p(Top, Targs) of
                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                _ ->
                                                    (Top =:= "unreachable")
                                            end;
                                        false -> nil
                                    end
                            end
                    end
            end,
            Ir = case al_truthy(AllowMemP) of
                true -> xa_air_opt_l_sl_mem_insts_ok_p(Insts, 0, Ni, true, MutTgt);
                false -> al_cons(xa_air_opt_l_ic_arm_ok_p(Insts, 0, Ni), none)
            end,
            case (al_truthy(Tok) andalso
                al_truthy(al_car(Ir)) andalso
                al_truthy(xa_air_opt_l_sl_params_fix_only_p(xa_air_blk_params(Blk))) andalso
                al_truthy(begin
                    Ba = xa_air_blk_attrs(Blk),
                    (not (al_truthy(xa_air_opt_tags_has_p(Ba, "handler")) orelse
                    al_truthy(xa_air_opt_tags_has_p(Ba, "lv-wfh")) orelse
                    al_truthy(xa_air_opt_tags_has_p(Ba, "lv-wdisp"))))
                end)) of
                true ->
                    xa_air_opt_l_sl_loop_blks_ok_p(
                        Blks,
                        al_wrap((Bi + 1)),
                        Nb,
                        al_wrap((Tot + Ni)),
                        MaxIns,
                        AllowMemP,
                        al_cdr(Ir)
                    );
                false -> al_cons(nil, bad)
            end
    end.

%% Increment call-site count for `nm` in `cm`.
% local
xa_air_opt_l_sl_cc_inc(Cm, Nm) ->
    case (not is_list(Nm)) of
        true -> Cm;
        false ->
            V = maps:get(Nm, Cm, nil),
            al_put(Cm, Nm, case (V =:= nil orelse V =:= []) of
    true -> 1;
    false -> al_wrap((V + 1))
end)
    end.

%% Count direct calls across `insts[i..n-1]`.
% local
xa_air_opt_l_sl_cc_insts(Insts, I, N, Cm) ->
    case (I >= N) of
        true -> Cm;
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Cm1 = case ((Op =:= "call") orelse (Op =:= "call.u")) of
                true -> xa_air_opt_l_sl_cc_inc(Cm, xa_air_v_callee_name(xa_air_inst_args(Ins)));
                false -> Cm
            end,
            xa_air_opt_l_sl_cc_insts(Insts, al_wrap((I + 1)), N, Cm1)
    end.

%% Count direct calls and tailcalls across `blks[b..nb-1]`.
% local
xa_air_opt_l_sl_cc_blks(Blks, B, Nb, Cm) ->
    case (B >= Nb) of
        true -> Cm;
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            Cm1 = xa_air_opt_l_sl_cc_insts(Insts, 0, al_len(Insts), Cm),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false ->
                    O = xa_air_term_op(Tm),
                    case is_list(O) of
                        true -> O;
                        false -> al_str(O)
                    end
            end,
            Cm2 = case ((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) of
                true -> xa_air_opt_l_sl_cc_inc(Cm1, xa_air_v_callee_name(xa_air_term_args(Tm)));
                false -> Cm1
            end,
            xa_air_opt_l_sl_cc_blks(Blks, al_wrap((B + 1)), Nb, Cm2)
    end.

%% Count total direct call/tailcall sites per callee across `fns`.
% local
xa_air_opt_l_sl_call_counts(Fns, Cm) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Cm;
        false ->
            Blks = xa_air_fn_blocks(al_car(Fns)),
            xa_air_opt_l_sl_call_counts(al_cdr(Fns), xa_air_opt_l_sl_cc_blks(Blks, 0, al_len(Blks), Cm))
    end.

%% True when `nm` ends in `"__pwf"` (PTW fast twin whose sole extra site is the wrapper tailcall).
% local
xa_air_opt_l_sl_pwf_name_p(Nm) ->
    case is_list(Nm) of
        true ->
            case (al_len(Nm) >= 5) of
                true ->
                    string_eq_at(Nm, al_wrap((al_len(Nm) - 5)), "__pwf");
                false -> nil
            end;
        false -> nil
    end.

%% Structural `nogc` proof for a function `fn` in mutual pair `{self-nm, partner-nm}`:
%% verifies every block contains zero allocations, zero GC runtime calls (only cold `rt_err_*`/`rt_prim_*` before
%% `unreachable`), and zero calls/tailcalls outside `{self-nm, partner-nm}`.
% local
xa_air_opt_l_sl_insts_nogc_p(Insts, I, N, SelfNm, PartnerNm, TermUnreachP) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case (al_truthy(xa_air_opt_l_ic_op_ok_p(Op)) orelse al_truthy(xa_air_opt_l_sl_mem_op_p(Op))) of
                true -> xa_air_opt_l_sl_insts_nogc_p(Insts, al_wrap((I + 1)), N, SelfNm, PartnerNm, TermUnreachP);
                false -> case (((Op =:= "call") orelse (Op =:= "call.u")) andalso (is_list(As) andalso As =/= [])) of
                    true -> Cnm = xa_air_v_callee_name(As),
                    case (is_list(Cnm) andalso ((Cnm =:= SelfNm) orelse (Cnm =:= PartnerNm))) of
                        true -> xa_air_opt_l_sl_insts_nogc_p(Insts, al_wrap((I + 1)), N, SelfNm, PartnerNm, TermUnreachP);
                        false -> nil
                    end;
                    false -> case (al_truthy(TermUnreachP) andalso
                        (Op =:= "call.rt") andalso
                        (al_wrap((I + 1)) =:= N) andalso
                        (is_list(As) andalso As =/= [])) of
                        true -> Rtn = xa_air_v_callee_name(As),
                        case is_list(Rtn) of
                            true ->
                                case string_eq_at(Rtn, 0, "rt_err_") of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        string_eq_at(Rtn, 0, "rt_prim_")
                                end;
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
    end.

% local
xa_air_opt_l_sl_blks_nogc_p(Blks, Bi, Nb, SelfNm, PartnerNm) ->
    case (Bi >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blks, Bi),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Targs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            Tok = case ((Top =:= "ret") orelse
                (Top =:= "jump") orelse
                (Top =:= "br") orelse
                (Top =:= "trap") orelse
                (Top =:= "unreachable")) of
                true -> true;
                false -> case (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                    (is_list(Targs) andalso Targs =/= [])) of
                    true -> Cnm = xa_air_v_callee_name(Targs),
                    (is_list(Cnm) andalso ((Cnm =:= SelfNm) orelse (Cnm =:= PartnerNm)));
                    false -> nil
                end
            end,
            case (al_truthy(Tok) andalso
                (not al_truthy(xa_air_opt_tags_has_p(xa_air_blk_attrs(Blk), "handler"))) andalso
                al_truthy(xa_air_opt_l_sl_insts_nogc_p(Insts, 0, al_len(Insts), SelfNm, PartnerNm, (Top =:= "unreachable")))) of
                true -> xa_air_opt_l_sl_blks_nogc_p(Blks, al_wrap((Bi + 1)), Nb, SelfNm, PartnerNm);
                false -> nil
            end
    end.

% local
xa_air_opt_l_sl_fn_nogc_p(Fn, SelfNm, PartnerNm) ->
    Blks = xa_air_fn_blocks(Fn),
    xa_air_opt_l_sl_blks_nogc_p(Blks, 0, al_len(Blks), SelfNm, PartnerNm).

%% Collect pure-scalar & structurally verified `nogc` memory-loop helpers for tail/single-site splicing.
%% Note: splicing clones the callee without deleting it; `pwf-twin-p` (`__pwf`, `cnt == 2`) keeps the wrapper's tailcall intact.
% local
xa_air_opt_l_sl_loop_collect(Fns, Cc, M) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> M;
        false ->
            F = al_car(Fns),
            Nm = al_str(xa_air_fn_name(F)),
            Blks = xa_air_fn_blocks(F),
            Nb = al_len(Blks),
            At = xa_air_fn_attrs(F),
            Vt = xa_air_fn_valtbl(F),
            Cnt = begin
                V = maps:get(Nm, Cc, nil),
                case (V =:= nil orelse V =:= []) of
                    true -> 0;
                    false -> V
                end
            end,
            SingleP = (Cnt =:= 1),
            PwfTwinP = case al_truthy(xa_air_opt_l_sl_pwf_name_p(Nm)) of true -> (Cnt =:= 2); false -> nil end,
            MemP = case SingleP of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> PwfTwinP end,
            MaxB = case al_truthy(MemP) of
                true -> 20;
                false -> 16
            end,
            MaxI = case al_truthy(MemP) of
                true -> 160;
                false -> 140
            end,
            Bps = case (Nb =< 0) of
                true -> nil;
                false -> xa_air_opt_l_sl_callee_bps(F)
            end,
            GpM = case (Nb >= 2) of
                true -> xa_air_opt_l_sl_seed_param_fix(Bps, #{});
                false -> reject
            end,
            Br = case ((Nb >= 2) andalso
                (Nb =< MaxB) andalso
                is_map(Vt) andalso
                (not (GpM =:= reject)) andalso
                (xa_air_fn_caps(F) =:= 0) andalso
                (not al_truthy(xa_air_opt_h_inline_fn_forbidden_attr_p(F))) andalso
                (not al_truthy(xa_air_v_has_attr_p(At, "ffi-export"))) andalso
                al_truthy(xa_air_opt_h_inline_params_ok_p(xa_air_fn_params(F), Vt)) andalso
                (xa_list_len(xa_air_fn_rets(F)) =:= 1)) of
                true -> xa_air_opt_l_sl_loop_blks_ok_p(Blks, 0, Nb, 0, MaxI, MemP, none);
                false -> al_cons(nil, bad)
            end,
            Ok = case al_truthy(al_car(Br)) of
                true ->
                    ((al_cdr(Br) =:= none) orelse (is_list(al_cdr(Br)) andalso (not (al_cdr(Br) =:= Nm))));
                false -> nil
            end,
            xa_air_opt_l_sl_loop_collect(
                al_cdr(Fns),
                Cc,
                case al_truthy(Ok) of
                    true -> al_put(M, Nm, [F, case al_truthy(MemP) of true -> (al_cdr(Br) =:= none); false -> nil end, Bps, GpM, al_cdr(Br)]);
                    false -> M
                end
            )
    end.

%% Prefix block-ref target names (with disjoint `"b_"` namespace) and SSA var names across an operand for loop splicing.
% local
xa_air_opt_l_sl_ren_op(O, Pfx) ->
    Tg = xa_air_v_op_tag(O),
    case (Tg =:= var) of
        true -> [var, (Pfx ++ xa_air_v_op_arg1(O))];
        false -> case (Tg =:= 'blk-ref') of
            true -> ['blk-ref', (Pfx ++ ("b_" ++ al_nth(1, O))), xa_air_opt_l_sl_ren_ops(al_nth(2, O), Pfx, nil)];
            false -> O
        end
    end.

%% Prefix all operands in `ops` with `pfx`.
% local
xa_air_opt_l_sl_ren_ops(Ops, Pfx, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_l_sl_ren_ops(al_cdr(Ops), Pfx, al_cons(xa_air_opt_l_sl_ren_op(al_car(Ops), Pfx), Acc))
    end.

%% Filter param facts keeping verified `"fix"`, `(len-is K)`, and `(kind T)` (dropping `(range ...)`).
% local
xa_air_opt_l_sl_keep_facts(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fs),
            xa_air_opt_l_sl_keep_facts(
                al_cdr(Fs),
                case ((al_str(F) =:= "fix") orelse
                    ((is_list(F) andalso F =/= []) andalso
                        ((al_str(al_car(F)) =:= "len-is") orelse (al_str(al_car(F)) =:= "kind")))) of
                    true -> al_cons(F, Acc);
                    false -> Acc
                end
            )
    end.

%% Prefix all parameter names in `ps` with `pfx`, preserving only verified `"fix"` / `(len-is K)` / `(kind T)` facts.
% local
xa_air_opt_l_sl_ren_params(Ps, Pfx, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Nnm = (Pfx ++ xa_air_v_param_name(P)),
            Ty = xa_air_v_param_type(P),
            Kfs = xa_air_opt_l_sl_keep_facts(xa_air_v_param_facts(P), nil),
            Np = case (Kfs =:= nil orelse Kfs =:= []) of
                true -> [Nnm, Ty];
                false -> [Nnm, Ty, Kfs]
            end,
            xa_air_opt_l_sl_ren_params(al_cdr(Ps), Pfx, al_cons(Np, Acc))
    end.

%% Prefix every dst descriptor in `ds` (handles 0-dst stores, 1-dst ops, and 2-dst `l.*.ovf`).
% local
xa_air_opt_l_sl_ren_dsts(Ds, Pfx, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Ds),
            xa_air_opt_l_sl_ren_dsts(
                al_cdr(Ds),
                Pfx,
                al_cons([(Pfx ++ xa_air_v_dst_name(D)), xa_air_v_dst_type(D)], Acc)
            )
    end.

%% Prefix dst names and operand names across `insts[i..n-1]`.
% local
xa_air_opt_l_sl_ren_insts(Insts, I, N, Pfx, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            Ndsts = xa_air_opt_l_sl_ren_dsts(xa_air_inst_dsts(Ins), Pfx, nil),
            Nins = xa_air_mk_inst(
                Ndsts,
                xa_air_inst_op(Ins),
                xa_air_opt_l_sl_ren_ops(xa_air_inst_args(Ins), Pfx, nil),
                xa_air_inst_facts(Ins),
                xa_air_inst_src(Ins),
                xa_air_inst_attrs(Ins)
            ),
            xa_air_opt_l_sl_ren_insts(Insts, al_wrap((I + 1)), N, Pfx, al_cons(Nins, Acc))
    end.

%% Clone callee blocks `bi..nb-1` with prefix `pfx` and IDs from `next-id`; if `ret-cont` is non-nil, rewrite `ret v` -> `jump ret-cont v`.
% local
xa_air_opt_l_sl_clone_loop_blks(Cblks, Bi, Nb, Pfx, FnPs, RetCont, NextId, Acc) ->
    case (Bi >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            B = al_at(Cblks, Bi),
            Bps0 = case ((Bi =:= 0) andalso al_null(xa_air_blk_params(B))) of
                true -> FnPs;
                false -> xa_air_blk_params(B)
            end,
            Nbps = xa_air_opt_l_sl_ren_params(Bps0, Pfx, nil),
            Ninsts = xa_air_opt_l_sl_ren_insts(xa_air_blk_insts(B), 0, al_len(xa_air_blk_insts(B)), Pfx, nil),
            Tm = xa_air_blk_term(B),
            Top0 = xa_air_term_op(Tm),
            Top = case is_list(Top0) of
                true -> Top0;
                false -> al_str(Top0)
            end,
            Rargs = xa_air_opt_l_sl_ren_ops(xa_air_term_args(Tm), Pfx, nil),
            Ntm = case (is_list(RetCont) andalso (Top =:= "ret")) of
                true -> xa_air_mk_term("jump", [['blk-ref', RetCont, Rargs]], xa_air_term_src(Tm), nil);
                false -> xa_air_mk_term(Top0, Rargs, xa_air_term_src(Tm), xa_air_term_attrs(Tm))
            end,
            Nb1 = xa_air_mk_blk(NextId, (Pfx ++ ("b_" ++ xa_air_blk_name(B))), Nbps, Ninsts, Ntm, xa_air_blk_attrs(B)),
            xa_air_opt_l_sl_clone_loop_blks(
                Cblks,
                al_wrap((Bi + 1)),
                Nb,
                Pfx,
                FnPs,
                RetCont,
                al_wrap((NextId + 1)),
                al_cons(Nb1, Acc)
            )
    end.

%% Copy slice `insts[i..end-1]` into a vector.
% local
xa_air_opt_l_sl_slice_insts(Insts, I, End, Acc) ->
    case (I >= End) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> xa_air_opt_l_sl_slice_insts(Insts, al_wrap((I + 1)), End, al_cons(al_at(Insts, I), Acc))
    end.

%% True when any instruction in `insts[i..n-1]` opens/closes a catch/arena region or is an `h.case`.
% local
xa_air_opt_l_sl_insts_region_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            O = xa_air_inst_op(al_at(Insts, I)),
            S = case is_list(O) of
                true -> O;
                false -> al_str(O)
            end,
            case (S =:= "h.case") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case string_eq_at(S, 0, "h.catch") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            string_eq_at(S, 0, "h.arena")
                    end
            end
        end) of
            true -> true;
            false -> xa_air_opt_l_sl_insts_region_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% True when any block in `blks[b..nb-1]` contains a catch/arena region or `h.case` instruction.
% local
xa_air_opt_l_sl_has_region_p(Blks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(al_at(Blks, B)),
            case al_truthy(xa_air_opt_l_sl_insts_region_p(Insts, 0, al_len(Insts))) of
                true -> true;
                false -> xa_air_opt_l_sl_has_region_p(Blks, al_wrap((B + 1)), Nb)
            end
    end.

%% Return entry block parameters of `callee`, falling back to function-level parameters when entry block omits them.
% local
xa_air_opt_l_sl_callee_bps(Callee) ->
    Ep = xa_air_blk_params(al_at(xa_air_fn_blocks(Callee), 0)),
    case (Ep =:= nil orelse Ep =:= []) of
        true -> xa_air_fn_params(Callee);
        false -> Ep
    end.

%% Verify every `ret` operand across `cblks[bi..cnb-1]` covers `need` facts after `ren-params` cloning.
% local
xa_air_opt_l_sl_loop_rets_ok_p(Cblks, Bi, Cnb, CalleeVt, Need) ->
    case ((Need =:= nil orelse Need =:= []) orelse (Bi >= Cnb)) of
        true -> true;
        false -> Rv = xa_air_opt_l_ic_ret1(al_at(Cblks, Bi)),
        case (Rv =:= nil orelse Rv =:= []) of
            true -> xa_air_opt_l_sl_loop_rets_ok_p(Cblks, al_wrap((Bi + 1)), Cnb, CalleeVt, Need);
            false -> case (xa_air_v_op_tag(Rv) =:= var) of
                true -> Ve = xa_air_v_val_entry(xa_air_v_op_arg1(Rv), CalleeVt),
                Fs = case (Ve =:= nil orelse Ve =:= []) of
                    true -> nil;
                    false -> al_nth(2, Ve)
                end,
                Idx = case (Ve =:= nil orelse Ve =:= []) of
                    true -> -1;
                    false -> al_nth(4, Ve)
                end,
                Pfs = case (is_number(Idx) andalso (Idx >= 0)) of
                    true -> Fs;
                    false -> xa_air_opt_l_sl_keep_facts(Fs, nil)
                end,
                case al_truthy(xa_air_opt_licm_facts_sub_p(Need, Pfs)) of
                    true -> xa_air_opt_l_sl_loop_rets_ok_p(Cblks, al_wrap((Bi + 1)), Cnb, CalleeVt, Need);
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Find the first non-tail `(call (sym single-site-loop) ...)` in `insts[i..n-1]`; returns `(list i callee dst args facts)` or nil.
% local
xa_air_opt_l_sl_find_nt_loop(Insts, I, N, Lcands, SelfNm, CallerVt, CallerBlks, CallerFm, DomHi) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Dsts = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            case (((Op =:= "call") orelse (Op =:= "call.u")) andalso
                (is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_truthy(xa_air_opt_l_sl_call_attrs_ok_p(Ins, CallerVt))) of
                true ->
                    Cnm = xa_air_v_callee_name(Args),
                    Ent = case (is_list(Cnm) andalso (not (Cnm =:= SelfNm))) of
                        true -> maps:get(Cnm, Lcands, nil);
                        false -> nil
                    end,
                    D0 = al_car(Dsts),
                    case ((is_list(Ent) andalso Ent =/= []) andalso
                        (not al_null(al_nth(1, Ent))) andalso
                        al_truthy(begin
                            Cfn = al_nth(0, Ent),
                            Bps = al_nth(2, Ent),
                            GpM = al_nth(3, Ent),
                            Cblks = xa_air_fn_blocks(Cfn),
                            case (xa_list_len(al_cdr(Args)) =:= xa_list_len(Bps)) of
                                true ->
                                    case (al_str(xa_air_v_dst_type(D0)) =:= al_str(al_car(xa_air_fn_rets(Cfn)))) of
                                        true ->
                                            case al_truthy(xa_air_opt_l_sl_args_ty_ok_p(Bps, al_cdr(Args), CallerVt)) of
                                                true ->
                                                    case al_truthy(xa_air_opt_l_sl_args_fix_p(Bps, al_cdr(Args), GpM, CallerVt, CallerFm)) of
                                                        true ->
                                                            case al_truthy(xa_air_opt_l_sl_args_facts_ok_dh(al_cdr(Args), Bps, CallerVt, CallerBlks, CallerFm, DomHi)) of
                                                                true ->
                                                                    xa_air_opt_l_sl_loop_rets_ok_p(
                                                                        Cblks,
                                                                        0,
                                                                        al_len(Cblks),
                                                                        xa_air_fn_valtbl(Cfn),
                                                                        xa_air_inst_facts(Ins)
                                                                    );
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                        end)) of
                        true -> [I, al_nth(0, Ent), D0, al_cdr(Args), xa_air_inst_facts(Ins)];
                        false ->
                            xa_air_opt_l_sl_find_nt_loop(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Lcands,
                                SelfNm,
                                CallerVt,
                                CallerBlks,
                                CallerFm,
                                DomHi
                            )
                    end;
                false ->
                    xa_air_opt_l_sl_find_nt_loop(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Lcands,
                        SelfNm,
                        CallerVt,
                        CallerBlks,
                        CallerFm,
                        DomHi
                    )
            end
    end.

%% Merge effects of all spliced cyclic callees in `cfns` onto `fn` (including `div` bit 64 unless `fn` is `total`).
% local
xa_air_opt_l_sl_merge_effs(Fn, Cfns) ->
    case (Cfns =:= nil orelse Cfns =:= []) of
        true -> Fn;
        false -> xa_air_opt_l_sl_merge_effs(xa_air_opt_ll_merge_eff(Fn, al_car(Cfns)), al_cdr(Cfns))
    end.

%% Splice pure-scalar / single-site `nogc` memory-loop tailcalls and non-tail loop calls into `fn`.
% local
xa_air_opt_l_sl_tail_loop_fn(Fn, Lcands) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    case ((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "loop-opt"))) orelse
        al_truthy(xa_air_ipa_top_init_p(Fn)) orelse
        (not is_map(xa_air_fn_valtbl(Fn))) orelse
        (not is_map(xa_air_fn_blkidx(Fn))) orelse
        (Nb > 56) orelse
        al_truthy(xa_air_opt_has_handler_p(Blks, 0, Nb)) orelse
        al_truthy(xa_air_opt_l_sl_has_region_p(Blks, 0, Nb))) of
        true -> Fn;
        false ->
            SelfNm = al_str(xa_air_fn_name(Fn)),
            CallerVt = xa_air_fn_valtbl(Fn),
            CallerBi = xa_air_fn_blkidx(Fn),
            CallerFm = xa_air_opt_l_sl_caller_fix_map(Fn, Blks, Nb),
            Upred = xa_air_opt_l_sl_uniq_preds(Blks, 0, Nb, CallerBi, #{}),
            Rets = xa_air_fn_rets(Fn),
            Cret = case ((is_list(Rets) andalso Rets =/= []) andalso al_null(al_cdr(Rets))) of
                true -> al_str(al_car(Rets));
                false -> nil
            end,
            Pfx0 = xa_air_opt_l_sl_fresh_pfx("_lp", maps:keys(CallerVt), maps:keys(CallerBi), 0),
            R = xa_air_opt_l_sl_tl_scan(
                Fn,
                Blks,
                0,
                Nb,
                Lcands,
                SelfNm,
                CallerVt,
                CallerFm,
                Upred,
                Cret,
                Pfx0,
                Nb,
                0,
                nil,
                nil,
                nil,
                nil
            ),
            case al_null(al_nth(2, R)) of
                true -> Fn;
                false ->
                    AllB = xa_air_list_to_vec(xa_append_fast(lists:reverse(al_nth(0, R)), al_nth(1, R))),
                    Fn1 = xa_air_opt_l_sl_merge_effs(xa_air_opt_rebuild_fn(Fn, AllB), al_nth(2, R)),
                    Fn2 = xa_air_opt_l_fn_core(Fn1),
                    Fn3 = case al_truthy(al_nth(3, R)) of
                        true -> Fn2;
                        false -> xa_air_opt_licm_fn(Fn2)
                    end,
                    xa_air_opt_unbox_tag_iv_fn(xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_alg_fold_fn(Fn3)))
            end
    end.

%% Scan blocks `b..nb-1` for single-site non-tail loop calls or plain/mutual tailcall loops; returns `(list upd-rev app-fwd cfns has-mut-call)`.
% local
xa_air_opt_l_sl_tl_scan(CallerFn, Blks, B, Nb, Lcands, SelfNm, CallerVt, CallerFm, Upred, Cret, Pfx0, NextId, Cnt, Bacc, AppAcc, Cfns, HasMut) ->
    case (B >= Nb) of
        true -> [Bacc, AppAcc, Cfns, HasMut];
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            Ni = al_len(Insts),
            DomHi = xa_air_opt_l_sl_dom_hi_walk(B, Blks, Upred, CallerVt, 4, al_cons(#{}, #{})),
            Nt = case (NextId < 60) of
                true -> xa_air_opt_l_sl_find_nt_loop(Insts, 0, Ni, Lcands, SelfNm, CallerVt, Blks, CallerFm, DomHi);
                false -> nil
            end,
            case (not (Nt =:= nil orelse Nt =:= [])) of
                true ->
                    Ci = al_nth(0, Nt),
                    Callee = al_nth(1, Nt),
                    D0 = al_nth(2, Nt),
                    Cargs = al_nth(3, Nt),
                    Dfacts = al_nth(4, Nt),
                    Cblks = xa_air_fn_blocks(Callee),
                    Cnb = al_len(Cblks),
                    Pfx = (Pfx0 ++ (al_str(Cnt) ++ "_")),
                    ContNm = (Pfx ++ "_cont"),
                    Cloned = xa_air_opt_l_sl_clone_loop_blks(Cblks, 0, Cnb, Pfx, xa_air_fn_params(Callee), ContNm, NextId, nil),
                    B0Nm = (Pfx ++ ("b_" ++ xa_air_blk_name(al_at(Cblks, 0)))),
                    BPre = xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        xa_air_opt_l_sl_slice_insts(Insts, 0, Ci, nil),
                        xa_air_mk_term("jump", [['blk-ref', B0Nm, Cargs]], nil, nil),
                        xa_air_blk_attrs(Blk)
                    ),
                    Cparam = case (Dfacts =:= nil orelse Dfacts =:= []) of
                        true -> [xa_air_v_dst_name(D0), xa_air_v_dst_type(D0)];
                        false -> [xa_air_v_dst_name(D0), xa_air_v_dst_type(D0), Dfacts]
                    end,
                    BCont = xa_air_mk_blk(
                        al_wrap((NextId + Cnb)),
                        ContNm,
                        [Cparam],
                        xa_air_opt_l_sl_slice_insts(Insts, al_wrap((Ci + 1)), Ni, nil),
                        xa_air_blk_term(Blk),
                        nil
                    ),
                    xa_air_opt_l_sl_tl_scan(
                        CallerFn,
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Lcands,
                        SelfNm,
                        CallerVt,
                        CallerFm,
                        Upred,
                        Cret,
                        Pfx0,
                        al_wrap((al_wrap((NextId + Cnb)) + 1)),
                        al_wrap((Cnt + 1)),
                        al_cons(BPre, Bacc),
                        xa_append_fast(AppAcc, xa_append_fast(Cloned, [BCont])),
                        al_cons(Callee, Cfns),
                        HasMut
                    );
                false ->
                    Tm = xa_air_blk_term(Blk),
                    Top = case (Tm =:= nil orelse Tm =:= []) of
                        true -> "";
                        false ->
                            O = xa_air_term_op(Tm),
                            case is_list(O) of
                                true -> O;
                                false -> al_str(O)
                            end
                    end,
                    Targs = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Tm)
                    end,
                    CalNm = case (((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) andalso
                        al_null(xa_air_term_attrs(Tm)) andalso
                        (is_list(Targs) andalso Targs =/= []) andalso
                        is_list(Cret)) of
                        true -> xa_air_v_callee_name(Targs);
                        false -> nil
                    end,
                    Ent = case (is_list(CalNm) andalso (not (CalNm =:= SelfNm)) andalso (NextId < 60)) of
                        true -> maps:get(CalNm, Lcands, nil);
                        false -> nil
                    end,
                    Callee_1 = case (is_list(Ent) andalso Ent =/= []) of
                        true -> al_nth(0, Ent);
                        false -> nil
                    end,
                    Bps = case (is_list(Ent) andalso Ent =/= []) of
                        true -> al_nth(2, Ent);
                        false -> nil
                    end,
                    GpM = case (is_list(Ent) andalso Ent =/= []) of
                        true -> al_nth(3, Ent);
                        false -> nil
                    end,
                    MutTgt = case (is_list(Ent) andalso Ent =/= []) of
                        true -> al_nth(4, Ent);
                        false -> bad
                    end,
                    MutOk = case (MutTgt =:= none) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (MutTgt =:= SelfNm) of
                                true ->
                                    case al_truthy(xa_air_opt_l_sl_fn_nogc_p(CallerFn, SelfNm, CalNm)) of
                                        true ->
                                            xa_air_opt_l_sl_fn_nogc_p(Callee_1, CalNm, SelfNm);
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end,
                    case ((not (Callee_1 =:= nil orelse Callee_1 =:= [])) andalso
                        al_truthy(MutOk) andalso
                        (xa_list_len(al_cdr(Targs)) =:= xa_list_len(Bps)) andalso
                        (Cret =:= al_str(al_car(xa_air_fn_rets(Callee_1)))) andalso
                        al_truthy(xa_air_opt_l_sl_args_ty_ok_p(Bps, al_cdr(Targs), CallerVt)) andalso
                        al_truthy(xa_air_opt_l_sl_args_fix_p(Bps, al_cdr(Targs), GpM, CallerVt, CallerFm)) andalso
                        al_truthy(xa_air_opt_l_sl_args_facts_ok_dh(al_cdr(Targs), Bps, CallerVt, Blks, CallerFm, DomHi))) of
                        true ->
                            Cblks_1 = xa_air_fn_blocks(Callee_1),
                            Cnb_1 = al_len(Cblks_1),
                            Pfx_1 = (Pfx0 ++ (al_str(Cnt) ++ "_")),
                            Cloned_1 = xa_air_opt_l_sl_clone_loop_blks(
                                Cblks_1,
                                0,
                                Cnb_1,
                                Pfx_1,
                                xa_air_fn_params(Callee_1),
                                nil,
                                NextId,
                                nil
                            ),
                            B0Nm_1 = (Pfx_1 ++ ("b_" ++ xa_air_blk_name(al_at(Cblks_1, 0)))),
                            Nblk = xa_air_mk_blk(
                                xa_air_blk_id(Blk),
                                xa_air_blk_name(Blk),
                                xa_air_blk_params(Blk),
                                Insts,
                                xa_air_mk_term("jump", [['blk-ref', B0Nm_1, al_cdr(Targs)]], xa_air_term_src(Tm), nil),
                                xa_air_blk_attrs(Blk)
                            ),
                            xa_air_opt_l_sl_tl_scan(
                                CallerFn,
                                Blks,
                                al_wrap((B + 1)),
                                Nb,
                                Lcands,
                                SelfNm,
                                CallerVt,
                                CallerFm,
                                Upred,
                                Cret,
                                Pfx0,
                                al_wrap((NextId + Cnb_1)),
                                al_wrap((Cnt + 1)),
                                al_cons(Nblk, Bacc),
                                xa_append_fast(AppAcc, Cloned_1),
                                al_cons(Callee_1, Cfns),
                                case HasMut of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        (not (MutTgt =:= none))
                                end
                            );
                        false ->
                            xa_air_opt_l_sl_tl_scan(
                                CallerFn,
                                Blks,
                                al_wrap((B + 1)),
                                Nb,
                                Lcands,
                                SelfNm,
                                CallerVt,
                                CallerFm,
                                Upred,
                                Cret,
                                Pfx0,
                                NextId,
                                Cnt,
                                al_cons(Blk, Bacc),
                                AppAcc,
                                Cfns,
                                HasMut
                            )
                    end
            end
    end.

%% One sweep of loop splicing across `fns`.
% local
xa_air_opt_l_sl_tl_sweep(Fns, Lcands, Acc, Chg) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            F0 = al_car(Fns),
            F1 = xa_air_opt_l_sl_tail_loop_fn(F0, Lcands),
            xa_air_opt_l_sl_tl_sweep(
                al_cdr(Fns),
                Lcands,
                al_cons(F1, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (F1 =:= F0)) end
            )
    end.

%% Bounded loop splice fixpoint (up to `rem` sweeps so nested pure loops collapse into their entry export).
% local
xa_air_opt_l_sl_tl_iter(Fns, Rem) ->
    case (Rem =< 0) of
        true -> Fns;
        false ->
            Cc = xa_air_opt_l_sl_call_counts(Fns, #{}),
            Lc = xa_air_opt_l_sl_loop_collect(Fns, Cc, #{}),
            case (al_len(Lc) =:= 0) of
                true -> Fns;
                false ->
                    R = xa_air_opt_l_sl_tl_sweep(Fns, Lc, nil, nil),
                    case al_null(al_cdr(R)) of
                        true -> al_car(R);
                        false -> xa_air_opt_l_sl_tl_iter(al_car(R), al_wrap((Rem - 1)))
                    end
            end
    end.

%% Bounded straight-line inlining fixpoint (up to `rem` sweeps so 3-4 level pure-ALU helper chains collapse completely).
% local
xa_air_opt_l_sl_mod_iter(Fns, Rem) ->
    case (Rem =< 0) of
        true -> Fns;
        false ->
            Cands = xa_air_opt_l_sl_collect(Fns, #{}),
            case (al_len(Cands) =:= 0) of
                true -> Fns;
                false ->
                    S = xa_air_opt_l_sl_mod_sweep(Fns, Cands, nil, nil),
                    case al_null(al_cdr(S)) of
                        true -> al_car(S);
                        false -> xa_air_opt_l_sl_mod_iter(al_car(S), al_wrap((Rem - 1)))
                    end
            end
    end.

%% Post-PTW/loop-versioning/splice algebraic fold + unbox-tag-iv pass over `fns`.
% local
xa_air_opt_l_sl_post_alg(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F0 = al_car(Fns),
            F1 = xa_air_opt_l_alg_fold_fn(F0),
            F2 = xa_air_opt_unbox_tag_iv_fn(F1),
            F3 = case (F2 =:= F1) of
                true -> F2;
                false -> xa_air_opt_l_alg_fold_fn(F2)
            end,
            xa_air_opt_l_sl_post_alg(al_cdr(Fns), al_cons(F3, Acc))
    end.

%% Pre-splice tagged-IV unboxing pass over `fns` so loop callees unbox while retaining IPA `(range ...)` facts.
% local
xa_air_opt_l_sl_pre_uiv(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_l_sl_pre_uiv(al_cdr(Fns), al_cons(xa_air_opt_unbox_tag_iv_fn(al_car(Fns)), Acc))
    end.

%% Module pass: inline pure-ALU straight-line helpers, pre-unbox tagged IVs, splice loops, and run post-LV/PTW algebraic folds.
xa_air_opt_l_inline_straight_mod(Fns) ->
    xa_air_opt_l_sl_post_alg(
        xa_air_opt_l_sl_tl_iter(xa_air_opt_l_sl_pre_uiv(xa_air_opt_l_sl_mod_iter(Fns, 4), nil), 4),
        nil
    ).

%% Whitelist of pure, trap-free, cheap scalar ALU opcodes safe to speculate across a branch into `l.select`.
% local
xa_air_opt_l_ic_op_ok_p(Op) ->
    ((Op =:= "h.const") orelse
        (Op =:= "l.val.bits") orelse
        (Op =:= "l.fix.word") orelse
        (Op =:= "l.select") orelse
        (Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.mul") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.xor") orelse
        (Op =:= "l.shl") orelse
        (Op =:= "l.shr") orelse
        (Op =:= "l.sar") orelse
        (Op =:= "l.neg") orelse
        (Op =:= "l.not") orelse
        (Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.ge") orelse
        (Op =:= "l.ult") orelse
        (Op =:= "l.ule") orelse
        (Op =:= "l.ugt") orelse
        (Op =:= "l.uge") orelse
        (Op =:= "l.zext") orelse
        (Op =:= "l.sext") orelse
        (Op =:= "l.trunc")).

%% Scalar value types accepted by `l.select` across x86-64, AArch64, and Wasm32 backends.
% local
xa_air_opt_l_ic_sel_ty_p(Ty) ->
    Ts = case is_list(Ty) of
        true -> Ty;
        false -> al_str(Ty)
    end,
    ((Ts =:= "i64") orelse
        (Ts =:= "i32") orelse
        (Ts =:= "i16") orelse
        (Ts =:= "i8") orelse
        (Ts =:= "b1") orelse
        (Ts =:= "val") orelse
        (Ts =:= "ptr") orelse
        (Ts =:= "f64") orelse
        (Ts =:= "f32")).

%% True when `op` is an integer comparison whose output fuses with an immediately following `l.select`.
% local
xa_air_opt_l_ic_cmp_op_p(Op) ->
    ((Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.ge") orelse
        (Op =:= "l.ult") orelse
        (Op =:= "l.ule") orelse
        (Op =:= "l.ugt") orelse
        (Op =:= "l.uge")).

%% Verify all instructions `i..n-1` of a candidate arm are pure, single-dst, trap-free scalar ALU ops.
% local
xa_air_opt_l_ic_arm_ok_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Dsts = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            case (not ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts)))) of
                true -> nil;
                false -> case (not al_truthy(xa_air_opt_l_ic_op_ok_p(Op))) of
                    true -> nil;
                    false -> case (Op =:= "h.const") of
                        true -> A0 = case (is_list(Args) andalso Args =/= []) of
                            true -> al_car(Args);
                            false -> nil
                        end,
                        case ((is_list(A0) andalso A0 =/= []) andalso
                            ((al_car(A0) =:= 'imm-i') orelse (al_car(A0) =:= 'imm-nil') orelse (al_car(A0) =:= 'imm-t'))) of
                            true -> xa_air_opt_l_ic_arm_ok_p(Insts, al_wrap((I + 1)), N);
                            false -> nil
                        end;
                        false -> case ((Op =:= "l.shl") orelse (Op =:= "l.shr") orelse (Op =:= "l.sar")) of
                            true -> A1 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                true -> al_nth(1, Args);
                                false -> nil
                            end,
                            case ((is_list(A1) andalso A1 =/= []) andalso
                                (al_car(A1) =:= 'imm-i') andalso
                                al_truthy(xa_air_opt_l_dm_fx_p(al_nth(1, A1))) andalso
                                (al_nth(1, A1) >= 0) andalso
                                (al_nth(1, A1) < 64)) of
                                true -> xa_air_opt_l_ic_arm_ok_p(Insts, al_wrap((I + 1)), N);
                                false -> nil
                            end;
                            false -> xa_air_opt_l_ic_arm_ok_p(Insts, al_wrap((I + 1)), N)
                        end
                    end
                end
            end
    end.

%% Strip branch-predicated facts/attrs from hoisted instructions (except unconditional `h.const` facts).
% local
xa_air_opt_l_ic_strip_inst(Ins) ->
    Op0 = xa_air_inst_op(Ins),
    Op = case is_list(Op0) of
        true -> Op0;
        false -> al_str(Op0)
    end,
    case (Op =:= "h.const") of
        true -> Ins;
        false -> xa_air_mk_inst(xa_air_inst_dsts(Ins), Op0, xa_air_inst_args(Ins), nil, xa_air_inst_src(Ins), nil)
    end.

%% True when any operand in `ops` is `(var nm)`.
% local
xa_air_opt_l_ic_ops_use_p(Ops, Nm) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= var) andalso (xa_air_v_op_arg1(al_car(Ops)) =:= Nm)) of
            true -> true;
            false -> xa_air_opt_l_ic_ops_use_p(al_cdr(Ops), Nm)
        end
    end.

%% True when any instruction in `insts[i..n-1]` uses `(var nm)`.
% local
xa_air_opt_l_ic_vec_uses_p(Insts, I, N, Nm) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_l_ic_ops_use_p(xa_air_inst_args(al_at(Insts, I)), Nm)) of
            true -> true;
            false -> xa_air_opt_l_ic_vec_uses_p(Insts, al_wrap((I + 1)), N, Nm)
        end
    end.

%% Collect single-dst type bindings from an arm instruction vector into `tm`.
% local
xa_air_opt_l_ic_arm_types(Insts, I, N, Tm) ->
    case (I >= N) of
        true -> Tm;
        false ->
            D0 = al_car(xa_air_inst_dsts(al_at(Insts, I))),
            xa_air_opt_l_ic_arm_types(
                Insts,
                al_wrap((I + 1)),
                N,
                al_put(Tm, xa_air_v_dst_name(D0), al_str(xa_air_v_dst_type(D0)))
            )
    end.

%% Resolve type string of `'var` operand `opnd` from `valtbl` or hoisted-arm type map `tm`, else nil.
% local
xa_air_opt_l_ic_var_ty(Opnd, Valtbl, Tm) ->
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> nil;
        false ->
            Nm = xa_air_v_op_arg1(Opnd),
            T0 = maps:get(Nm, Tm, nil),
            case is_list(T0) of
                true -> T0;
                false ->
                    Ty = xa_air_v_op_type(Opnd, Valtbl),
                    case (Ty =:= nil orelse Ty =:= []) of
                        true -> nil;
                        false -> case is_list(Ty) of
                            true -> Ty;
                            false -> al_str(Ty)
                        end
                    end
            end
    end.

%% First fresh SSA name `ic_s_<n>` absent from `valtbl`, `blkidx`, and `used`.
% local
xa_air_opt_l_ic_fresh(N, Valtbl, Blkidx, Used) ->
    Nm = ("ic_s_" ++ al_str(N)),
    case ((not al_null(maps:get(Nm, Valtbl, nil))) orelse
        (not al_null(maps:get(Nm, Blkidx, nil))) orelse
        maps:is_key(Nm, Used)) of
        true -> xa_air_opt_l_ic_fresh(al_wrap((N + 1)), Valtbl, Blkidx, Used);
        false -> al_cons(Nm, al_wrap((N + 1)))
    end.

%% True when `opnd` is proven `fix` in `valtbl` or `fm` (from `l.fix.word` / integer `h.const`).
% local
xa_air_opt_l_ic_fix_p(Opnd, Valtbl, Fm) ->
    case (xa_air_v_op_tag(Opnd) =:= var) of
        true ->
            begin
                Nm = xa_air_v_op_arg1(Opnd),
                case maps:is_key(Nm, Fm) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xa_air_v_has_fact_p(xa_air_v_val_facts(Nm, Valtbl), "fix")
                end
            end;
        false -> nil
    end.

%% Collect proven-`fix` dst names from pure arm instructions `i..n-1` into `fm`.
% local
xa_air_opt_l_ic_arm_fix(Insts, I, N, Valtbl, Fm) ->
    case (I >= N) of
        true -> Fm;
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Dnm = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
            Args = xa_air_inst_args(Ins),
            IsFx = case (Op =:= "l.fix.word") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case (Op =:= "h.const") of
                        true ->
                            case (is_list(Args) andalso Args =/= []) of
                                true ->
                                    case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-i') of
                                        true ->
                                            xa_air_l_fixnum_fits(xa_air_v_op_arg1(al_car(Args)));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (Op =:= "l.select") of
                                true ->
                                    case (is_list(Args) andalso Args =/= []) of
                                        true ->
                                            case al_pairp(al_cdr(Args)) of
                                                true ->
                                                    case al_pairp(al_cdr(al_cdr(Args))) of
                                                        true ->
                                                            case al_truthy(xa_air_opt_l_ic_fix_p(al_nth(1, Args), Valtbl, Fm)) of
                                                                true ->
                                                                    xa_air_opt_l_ic_fix_p(al_nth(2, Args), Valtbl, Fm);
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end,
            xa_air_opt_l_ic_arm_fix(
                Insts,
                al_wrap((I + 1)),
                N,
                Valtbl,
                case al_truthy(IsFx) of
                    true -> al_put(Fm, Dnm, true);
                    false -> Fm
                end
            )
    end.

%% Build select instructions and final arg list for join parameters `jps`, true-args `tas`, false-args `fas`.
%% Returns `(list sel-insts-fwd final-args next-n used1)` or nil if any operand pair is incompatible.
% local
xa_air_opt_l_ic_build_sels(COp, Jps, Tas, Fas, Src, Valtbl, Blkidx, Tm, Fm, N, Used, Sels, Args) ->
    case (Jps =:= nil orelse Jps =:= []) of
        true -> [lists:reverse(Sels), lists:reverse(Args), N, Used];
        false -> case ((Tas =:= nil orelse Tas =:= []) orelse (Fas =:= nil orelse Fas =:= [])) of
            true -> nil;
            false -> Ta = al_car(Tas),
            Fa = al_car(Fas),
            Pty = case is_list(al_car(Jps)) of
                true -> al_car(Jps);
                false -> al_str(xa_air_v_param_type(al_car(Jps)))
            end,
            case (Ta =:= Fa) of
                true ->
                    xa_air_opt_l_ic_build_sels(
                        COp,
                        al_cdr(Jps),
                        al_cdr(Tas),
                        al_cdr(Fas),
                        Src,
                        Valtbl,
                        Blkidx,
                        Tm,
                        Fm,
                        N,
                        Used,
                        Sels,
                        al_cons(Ta, Args)
                    );
                false ->
                    Tt = xa_air_opt_l_ic_var_ty(Ta, Valtbl, Tm),
                    Ft = xa_air_opt_l_ic_var_ty(Fa, Valtbl, Tm),
                    case (is_list(Tt) andalso
                        is_list(Ft) andalso
                        (Tt =:= Pty) andalso
                        (Ft =:= Pty) andalso
                        al_truthy(xa_air_opt_l_ic_sel_ty_p(Pty))) of
                        true ->
                            Fr = xa_air_opt_l_ic_fresh(N, Valtbl, Blkidx, Used),
                            Snm = al_car(Fr),
                            Fcts = case ((Pty =:= "val") andalso
                                al_truthy(xa_air_opt_l_ic_fix_p(Ta, Valtbl, Fm)) andalso
                                al_truthy(xa_air_opt_l_ic_fix_p(Fa, Valtbl, Fm))) of
                                true -> ["fix"];
                                false -> nil
                            end,
                            Si = xa_air_mk_inst([[Snm, Pty]], "l.select", [COp, Ta, Fa], Fcts, Src, nil),
                            xa_air_opt_l_ic_build_sels(
                                COp,
                                al_cdr(Jps),
                                al_cdr(Tas),
                                al_cdr(Fas),
                                Src,
                                Valtbl,
                                Blkidx,
                                Tm,
                                case (is_list(Fcts) andalso Fcts =/= []) of
                                    true -> al_put(Fm, Snm, true);
                                    false -> Fm
                                end,
                                al_cdr(Fr),
                                al_put(Used, Snm, true),
                                al_cons(Si, Sels),
                                al_cons([var, Snm], Args)
                            );
                        false -> nil
                    end
            end
        end
    end.

%% Append stripped instructions from `vec[i..n-1]` onto reversed accumulator `acc`.
% local
xa_air_opt_l_ic_push_arm(V, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_opt_l_ic_push_arm(
                V,
                al_wrap((I + 1)),
                N,
                al_cons(xa_air_opt_l_ic_strip_inst(al_at(V, I)), Acc)
            )
    end.

%% Push list `xs` in order onto reversed accumulator `acc`.
% local
xa_air_opt_l_ic_push_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_air_opt_l_ic_push_list(al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Push vector slice `v[i..n-1]` verbatim onto reversed accumulator `acc`.
xa_air_opt_l_ic_push_vec(V, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> xa_air_opt_l_ic_push_vec(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Acc))
    end.

%% Combine `p-insts` with hoisted `t-insts`/`e-insts` and `sel-insts`, placing arms before a trailing `c = l.<cmp>`
%% when neither arm references `c` so backends fuse `cmp` + `cmovcc`/`csel` directly.
% local
xa_air_opt_l_ic_splice_insts(PInsts, CName, TInsts, EInsts, SelInsts) ->
    Np = al_len(PInsts),
    Nt = case (TInsts =:= nil orelse TInsts =:= []) of
        true -> 0;
        false -> al_len(TInsts)
    end,
    Ne = case (EInsts =:= nil orelse EInsts =:= []) of
        true -> 0;
        false -> al_len(EInsts)
    end,
    LastI = case (Np > 0) of
        true -> al_at(PInsts, al_wrap((Np - 1)));
        false -> nil
    end,
    LDsts = case (LastI =:= nil orelse LastI =:= []) of
        true -> nil;
        false -> xa_air_inst_dsts(LastI)
    end,
    LOp = case (LastI =:= nil orelse LastI =:= []) of
        true -> "";
        false ->
            O = xa_air_inst_op(LastI),
            case is_list(O) of
                true -> O;
                false -> al_str(O)
            end
    end,
    HoistBeforeCmp = case (Np > 0) of
        true ->
            case (is_list(LDsts) andalso LDsts =/= []) of
                true ->
                    case al_null(al_cdr(LDsts)) of
                        true ->
                            case (xa_air_v_dst_name(al_car(LDsts)) =:= CName) of
                                true ->
                                    case al_truthy(xa_air_opt_l_ic_cmp_op_p(LOp)) of
                                        true ->
                                            (((Nt =:= 0) orelse (not al_truthy(xa_air_opt_l_ic_vec_uses_p(TInsts, 0, Nt, CName)))) andalso
                                                ((Ne =:= 0) orelse (not al_truthy(xa_air_opt_l_ic_vec_uses_p(EInsts, 0, Ne, CName)))));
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
    case al_truthy(HoistBeforeCmp) of
        true ->
            A0 = xa_air_opt_l_ic_push_vec(PInsts, 0, al_wrap((Np - 1)), nil),
            A1 = case (Nt =:= 0) of
                true -> A0;
                false -> xa_air_opt_l_ic_push_arm(TInsts, 0, Nt, A0)
            end,
            _Th1 = case (Ne =:= 0) of
                true -> A1;
                false -> xa_air_opt_l_ic_push_arm(EInsts, 0, Ne, A1)
            end,
            _Th2 = al_cons(LastI, _Th1),
            _Th3 = xa_air_opt_l_ic_push_list(SelInsts, _Th2),
            _Th4 = lists:reverse(_Th3),
            xa_air_list_to_vec(_Th4);
        false ->
            A0_1 = xa_air_opt_l_ic_push_vec(PInsts, 0, Np, nil),
            A1_1 = case (Nt =:= 0) of
                true -> A0_1;
                false -> xa_air_opt_l_ic_push_arm(TInsts, 0, Nt, A0_1)
            end,
            _Th1_1 = case (Ne =:= 0) of
                true -> A1_1;
                false -> xa_air_opt_l_ic_push_arm(EInsts, 0, Ne, A1_1)
            end,
            _Th2_1 = xa_air_opt_l_ic_push_list(SelInsts, _Th1_1),
            _Th3_1 = lists:reverse(_Th2_1),
            xa_air_list_to_vec(_Th3_1)
    end.

%% True when block `blk` (id `bid`) is a valid single-predecessor pure-ALU arm (`<= 5` insts, no params/attrs).
% local
xa_air_opt_l_ic_valid_arm_p(Blk, Bid, PId, Ic, Dead, ModM) ->
    case (not (Bid =:= PId)) of
        true ->
            case (not (Bid =:= 0)) of
                true ->
                    case (not maps:is_key(Bid, Dead)) of
                        true ->
                            case (not maps:is_key(Bid, ModM)) of
                                true ->
                                    case (maps:get(Bid, Ic, nil) =:= 1) of
                                        true ->
                                            case al_null(xa_air_blk_params(Blk)) of
                                                true ->
                                                    case al_truthy(xa_air_opt_l_fd_plain_blk_p(Blk)) of
                                                        true ->
                                                            begin
                                                                Ni = al_len(xa_air_blk_insts(Blk)),
                                                                case (Ni =< 18) of
                                                                    true ->
                                                                        xa_air_opt_l_ic_arm_ok_p(xa_air_blk_insts(Blk), 0, Ni);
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

%% If `blk` is a shared (`ic > 1`) plain 0-param block whose sole instruction is `(= (d val) (h.const (i K)))`
%% ending in `(ret d)`, clone that single const instruction with a fresh SSA name; returns `(list insts-vec ret-op next-n used1)` or nil.
% local
xa_air_opt_l_ic_shared_cret(Blk, Bid, PId, Dead, ModM, Valtbl, Blkidx, N, Used) ->
    case ((Bid =:= PId) orelse
        (Bid =:= 0) orelse
        maps:is_key(Bid, Dead) orelse
        maps:is_key(Bid, ModM) orelse
        (not al_null(xa_air_blk_params(Blk))) orelse
        (not al_truthy(xa_air_opt_l_fd_plain_blk_p(Blk)))) of
        true -> nil;
        false ->
            Rv = xa_air_opt_l_ic_ret1(Blk),
            Insts = xa_air_blk_insts(Blk),
            case ((not (Rv =:= nil orelse Rv =:= [])) andalso
                (xa_air_v_op_tag(Rv) =:= var) andalso
                (al_len(Insts) =:= 1)) of
                true ->
                    Ins = al_at(Insts, 0),
                    Dsts = xa_air_inst_dsts(Ins),
                    Op0 = xa_air_inst_op(Ins),
                    Op = case is_list(Op0) of
                        true -> Op0;
                        false -> al_str(Op0)
                    end,
                    Args = xa_air_inst_args(Ins),
                    case ((Op =:= "h.const") andalso
                        (is_list(Dsts) andalso Dsts =/= []) andalso
                        al_null(al_cdr(Dsts)) andalso
                        (xa_air_v_dst_name(al_car(Dsts)) =:= xa_air_v_op_arg1(Rv)) andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        (al_car(al_car(Args)) =:= 'imm-i')) of
                        true ->
                            Fr = xa_air_opt_l_ic_fresh(N, Valtbl, Blkidx, Used),
                            Fnm = al_car(Fr),
                            Nins = xa_air_mk_inst(
                                [[Fnm, xa_air_v_dst_type(al_car(Dsts))]],
                                xa_air_inst_op(Ins),
                                Args,
                                xa_air_inst_facts(Ins),
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            ),
                            [xa_air_list_to_vec([Nins]), [var, Fnm], al_cdr(Fr), al_put(Used, Fnm, true)];
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Handle 2-ret if-conversion where at least one arm is a shared 1-inst `h.const` ret block (cloned with a fresh SSA name).
% local
xa_air_opt_l_ic_try_ret2_shared(Blk, B, Bt, Be, TId, EId, TOk, EOk, COp, CName, Src, Valtbl, Blkidx, Dead, ModM, N, Used) ->
    Vt0 = case al_truthy(TOk) of
        true -> xa_air_opt_l_ic_ret1(Bt);
        false -> nil
    end,
    Ve0 = case al_truthy(EOk) of
        true -> xa_air_opt_l_ic_ret1(Be);
        false -> nil
    end,
    Ct = case (not (Vt0 =:= nil orelse Vt0 =:= [])) of
        true -> nil;
        false -> xa_air_opt_l_ic_shared_cret(Bt, TId, B, Dead, ModM, Valtbl, Blkidx, N, Used)
    end,
    N1 = case (Ct =:= nil orelse Ct =:= []) of
        true -> N;
        false -> al_nth(2, Ct)
    end,
    U1 = case (Ct =:= nil orelse Ct =:= []) of
        true -> Used;
        false -> al_nth(3, Ct)
    end,
    Ce = case (not (Ve0 =:= nil orelse Ve0 =:= [])) of
        true -> nil;
        false -> xa_air_opt_l_ic_shared_cret(Be, EId, B, Dead, ModM, Valtbl, Blkidx, N1, U1)
    end,
    case ((TId =:= EId) orelse
        ((Vt0 =:= nil orelse Vt0 =:= []) andalso (Ct =:= nil orelse Ct =:= [])) orelse
        ((Ve0 =:= nil orelse Ve0 =:= []) andalso (Ce =:= nil orelse Ce =:= []))) of
        true -> nil;
        false ->
            Ti = case (Ct =:= nil orelse Ct =:= []) of
                true -> xa_air_blk_insts(Bt);
                false -> al_nth(0, Ct)
            end,
            Ei = case (Ce =:= nil orelse Ce =:= []) of
                true -> xa_air_blk_insts(Be);
                false -> al_nth(0, Ce)
            end,
            Vt = case (Ct =:= nil orelse Ct =:= []) of
                true -> Vt0;
                false -> al_nth(1, Ct)
            end,
            Ve = case (Ce =:= nil orelse Ce =:= []) of
                true -> Ve0;
                false -> al_nth(1, Ce)
            end,
            N2 = case (Ce =:= nil orelse Ce =:= []) of
                true -> N1;
                false -> al_nth(2, Ce)
            end,
            U2 = case (Ce =:= nil orelse Ce =:= []) of
                true -> U1;
                false -> al_nth(3, Ce)
            end,
            Dids = xa_append_fast(
                case (Ct =:= nil orelse Ct =:= []) of
                    true -> [TId];
                    false -> nil
                end,
                case (Ce =:= nil orelse Ce =:= []) of
                    true -> [EId];
                    false -> nil
                end
            ),
            case (al_wrap((al_len(Ti) + al_len(Ei))) > 28) of
                true -> nil;
                false ->
                    Tm1 = xa_air_opt_l_ic_arm_types(Ei, 0, al_len(Ei), xa_air_opt_l_ic_arm_types(Ti, 0, al_len(Ti), #{})),
                    Fm1 = xa_air_opt_l_ic_arm_fix(
                        Ei,
                        0,
                        al_len(Ei),
                        Valtbl,
                        xa_air_opt_l_ic_arm_fix(Ti, 0, al_len(Ti), Valtbl, #{})
                    ),
                    Rty = xa_air_opt_l_ic_var_ty(Vt, Valtbl, Tm1),
                    Sr = case is_list(Rty) of
                        true -> xa_air_opt_l_ic_build_sels(COp, [Rty], [Vt], [Ve], Src, Valtbl, Blkidx, Tm1, Fm1, N2, U2, nil, nil);
                        false -> nil
                    end,
                    case (Sr =:= nil orelse Sr =:= []) of
                        true -> nil;
                        false ->
                            Ninsts = xa_air_opt_l_ic_splice_insts(xa_air_blk_insts(Blk), CName, Ti, Ei, al_nth(0, Sr)),
                            Nterm = xa_air_mk_term("ret", al_nth(1, Sr), Src, nil),
                            [
                                xa_air_mk_blk(
                                    xa_air_blk_id(Blk),
                                    xa_air_blk_name(Blk),
                                    xa_air_blk_params(Blk),
                                    Ninsts,
                                    Nterm,
                                    xa_air_blk_attrs(Blk)
                                ),
                                Dids,
                                al_nth(2, Sr),
                                al_nth(3, Sr)
                            ]
                    end
            end
    end.

%% Single-value `ret` operand of `blk`, or nil.
% local
xa_air_opt_l_ic_ret1(Blk) ->
    Tm = xa_air_blk_term(Blk),
    Op = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false ->
            O = xa_air_term_op(Tm),
            case is_list(O) of
                true -> O;
                false -> al_str(O)
            end
    end,
    Args = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    case ((Op =:= "ret") andalso (is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
        true -> al_car(Args);
        false -> nil
    end.

%% Attempt to if-convert block `b` into straight-line `l.select` (diamond to J, triangle to J, or 2-ret diamond).
%% Returns `(list new-blk dead-ids next-n used1)` or nil.
% local
xa_air_opt_l_ic_try_blk(Blk, B, Blocks, Blkidx, Valtbl, Ic, Dead, ModM, N, Used) ->
    Tm = xa_air_blk_term(Blk),
    Op = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false ->
            O = xa_air_term_op(Tm),
            case is_list(O) of
                true -> O;
                false -> al_str(O)
            end
    end,
    Targs = case (Op =:= "br") of
        true -> xa_air_term_args(Tm);
        false -> nil
    end,
    case (not ((is_list(Targs) andalso Targs =/= []) andalso
        (xa_list_len(Targs) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(0, Targs)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(1, Targs)) =:= 'blk-ref') andalso
        (xa_air_v_op_tag(al_nth(2, Targs)) =:= 'blk-ref'))) of
        true -> nil;
        false ->
            COp = al_nth(0, Targs),
            CName = xa_air_v_op_arg1(COp),
            TRef = al_nth(1, Targs),
            ERef = al_nth(2, Targs),
            TId = maps:get(al_nth(1, TRef), Blkidx, nil),
            EId = maps:get(al_nth(1, ERef), Blkidx, nil),
            TEa = al_nth(2, TRef),
            EEa = al_nth(2, ERef),
            Src = xa_air_term_src(Tm),
            case ((TId =:= nil orelse TId =:= []) orelse
                (EId =:= nil orelse EId =:= []) orelse
                (TId =:= B) orelse
                (EId =:= B)) of
                true -> nil;
                false ->
                    Bt = al_at(Blocks, TId),
                    Be = al_at(Blocks, EId),
                    TOk = case (TEa =:= nil orelse TEa =:= []) of
                        true ->
                            xa_air_opt_l_ic_valid_arm_p(Bt, TId, B, Ic, Dead, ModM);
                        false -> nil
                    end,
                    EOk = case (EEa =:= nil orelse EEa =:= []) of
                        true ->
                            xa_air_opt_l_ic_valid_arm_p(Be, EId, B, Ic, Dead, ModM);
                        false -> nil
                    end,
                    Tj = case al_truthy(TOk) of
                        true -> xa_air_opt_l_fd_jump(Bt, Blkidx);
                        false -> nil
                    end,
                    Ej = case al_truthy(EOk) of
                        true -> xa_air_opt_l_fd_jump(Be, Blkidx);
                        false -> nil
                    end,
                    case (al_truthy(TOk) andalso
                        al_truthy(EOk) andalso
                        (not (TId =:= EId)) andalso
                        (not (Tj =:= nil orelse Tj =:= [])) andalso
                        (not (Ej =:= nil orelse Ej =:= [])) andalso
                        (al_car(Tj) =:= al_car(Ej))) of
                        true -> JId = al_car(Tj),
                        Bj = al_at(Blocks, JId),
                        Jps = xa_air_blk_params(Bj),
                        Ti = xa_air_blk_insts(Bt),
                        Ei = xa_air_blk_insts(Be),
                        case ((not (JId =:= B)) andalso
                            (not (JId =:= 0)) andalso
                            (not (JId =:= TId)) andalso
                            (not (JId =:= EId)) andalso
                            (is_list(Jps) andalso Jps =/= []) andalso
                            (xa_list_len(Jps) =< 2) andalso
                            (al_wrap((al_len(Ti) + al_len(Ei))) =< 14)) of
                            true ->
                                Tm1 = xa_air_opt_l_ic_arm_types(Ei, 0, al_len(Ei), xa_air_opt_l_ic_arm_types(Ti, 0, al_len(Ti), #{})),
                                Fm1 = xa_air_opt_l_ic_arm_fix(
                                    Ei,
                                    0,
                                    al_len(Ei),
                                    Valtbl,
                                    xa_air_opt_l_ic_arm_fix(Ti, 0, al_len(Ti), Valtbl, #{})
                                ),
                                Sr = xa_air_opt_l_ic_build_sels(
                                    COp,
                                    Jps,
                                    al_cdr(Tj),
                                    al_cdr(Ej),
                                    Src,
                                    Valtbl,
                                    Blkidx,
                                    Tm1,
                                    Fm1,
                                    N,
                                    Used,
                                    nil,
                                    nil
                                ),
                                case (Sr =:= nil orelse Sr =:= []) of
                                    true -> nil;
                                    false ->
                                        Ninsts = xa_air_opt_l_ic_splice_insts(xa_air_blk_insts(Blk), CName, Ti, Ei, al_nth(0, Sr)),
                                        Nterm = xa_air_mk_term("jump", [['blk-ref', xa_air_blk_name(Bj), al_nth(1, Sr)]], Src, nil),
                                        [
                                            xa_air_mk_blk(
                                                xa_air_blk_id(Blk),
                                                xa_air_blk_name(Blk),
                                                xa_air_blk_params(Blk),
                                                Ninsts,
                                                Nterm,
                                                xa_air_blk_attrs(Blk)
                                            ),
                                            [TId, EId],
                                            al_nth(2, Sr),
                                            al_nth(3, Sr)
                                        ]
                                end;
                            false -> nil
                        end;
                        false -> case ((TEa =:= nil orelse TEa =:= []) andalso
                            (EEa =:= nil orelse EEa =:= []) andalso
                            (not (TId =:= EId)) andalso
                            (not al_null(xa_air_opt_l_ic_ret1(Bt))) andalso
                            (not al_null(xa_air_opt_l_ic_ret1(Be)))) of
                            true -> xa_air_opt_l_ic_try_ret2_shared(
                                Blk,
                                B,
                                Bt,
                                Be,
                                TId,
                                EId,
                                TOk,
                                EOk,
                                COp,
                                CName,
                                Src,
                                Valtbl,
                                Blkidx,
                                Dead,
                                ModM,
                                N,
                                Used
                            );
                            false -> case (al_truthy(TOk) andalso
                                (not (Tj =:= nil orelse Tj =:= [])) andalso
                                (al_car(Tj) =:= EId) andalso
                                (not (EId =:= 0))) of
                                true -> Bj_1 = Be,
                                Jps_1 = xa_air_blk_params(Bj_1),
                                Ti_1 = xa_air_blk_insts(Bt),
                                case ((is_list(Jps_1) andalso Jps_1 =/= []) andalso (xa_list_len(Jps_1) =< 2)) of
                                    true ->
                                        Tm1_1 = xa_air_opt_l_ic_arm_types(Ti_1, 0, al_len(Ti_1), #{}),
                                        Fm1_1 = xa_air_opt_l_ic_arm_fix(Ti_1, 0, al_len(Ti_1), Valtbl, #{}),
                                        Sr_1 = xa_air_opt_l_ic_build_sels(
                                            COp,
                                            Jps_1,
                                            al_cdr(Tj),
                                            EEa,
                                            Src,
                                            Valtbl,
                                            Blkidx,
                                            Tm1_1,
                                            Fm1_1,
                                            N,
                                            Used,
                                            nil,
                                            nil
                                        ),
                                        case (Sr_1 =:= nil orelse Sr_1 =:= []) of
                                            true -> nil;
                                            false ->
                                                Ninsts_1 = xa_air_opt_l_ic_splice_insts(xa_air_blk_insts(Blk), CName, Ti_1, nil, al_nth(0, Sr_1)),
                                                Nterm_1 = xa_air_mk_term("jump", [['blk-ref', xa_air_blk_name(Bj_1), al_nth(1, Sr_1)]], Src, nil),
                                                [
                                                    xa_air_mk_blk(
                                                        xa_air_blk_id(Blk),
                                                        xa_air_blk_name(Blk),
                                                        xa_air_blk_params(Blk),
                                                        Ninsts_1,
                                                        Nterm_1,
                                                        xa_air_blk_attrs(Blk)
                                                    ),
                                                    [TId],
                                                    al_nth(2, Sr_1),
                                                    al_nth(3, Sr_1)
                                                ]
                                        end;
                                    false -> nil
                                end;
                                false -> case (al_truthy(EOk) andalso
                                    (not (Ej =:= nil orelse Ej =:= [])) andalso
                                    (al_car(Ej) =:= TId) andalso
                                    (not (TId =:= 0))) of
                                    true -> Bj_2 = Bt,
                                    Jps_2 = xa_air_blk_params(Bj_2),
                                    Ei_1 = xa_air_blk_insts(Be),
                                    case ((is_list(Jps_2) andalso Jps_2 =/= []) andalso (xa_list_len(Jps_2) =< 2)) of
                                        true ->
                                            Tm1_2 = xa_air_opt_l_ic_arm_types(Ei_1, 0, al_len(Ei_1), #{}),
                                            Fm1_2 = xa_air_opt_l_ic_arm_fix(Ei_1, 0, al_len(Ei_1), Valtbl, #{}),
                                            Sr_2 = xa_air_opt_l_ic_build_sels(
                                                COp,
                                                Jps_2,
                                                TEa,
                                                al_cdr(Ej),
                                                Src,
                                                Valtbl,
                                                Blkidx,
                                                Tm1_2,
                                                Fm1_2,
                                                N,
                                                Used,
                                                nil,
                                                nil
                                            ),
                                            case (Sr_2 =:= nil orelse Sr_2 =:= []) of
                                                true -> nil;
                                                false ->
                                                    Ninsts_2 = xa_air_opt_l_ic_splice_insts(xa_air_blk_insts(Blk), CName, nil, Ei_1, al_nth(0, Sr_2)),
                                                    Nterm_2 = xa_air_mk_term("jump", [['blk-ref', xa_air_blk_name(Bj_2), al_nth(1, Sr_2)]], Src, nil),
                                                    [
                                                        xa_air_mk_blk(
                                                            xa_air_blk_id(Blk),
                                                            xa_air_blk_name(Blk),
                                                            xa_air_blk_params(Blk),
                                                            Ninsts_2,
                                                            Nterm_2,
                                                            xa_air_blk_attrs(Blk)
                                                        ),
                                                        [EId],
                                                        al_nth(2, Sr_2),
                                                        al_nth(3, Sr_2)
                                                    ]
                                            end;
                                        false -> nil
                                    end;
                                    false -> case ((TId =:= EId) andalso (not (TId =:= 0))) of
                                        true -> Bj_3 = Bt,
                                        Jps_3 = xa_air_blk_params(Bj_3),
                                        case ((is_list(Jps_3) andalso Jps_3 =/= []) andalso (xa_list_len(Jps_3) =< 2)) of
                                            true ->
                                                Sr_3 = xa_air_opt_l_ic_build_sels(COp, Jps_3, TEa, EEa, Src, Valtbl, Blkidx, #{}, #{}, N, Used, nil, nil),
                                                case (Sr_3 =:= nil orelse Sr_3 =:= []) of
                                                    true -> nil;
                                                    false ->
                                                        Ninsts_3 = xa_air_opt_l_ic_splice_insts(xa_air_blk_insts(Blk), CName, nil, nil, al_nth(0, Sr_3)),
                                                        Nterm_3 = xa_air_mk_term("jump", [['blk-ref', xa_air_blk_name(Bj_3), al_nth(1, Sr_3)]], Src, nil),
                                                        [
                                                            xa_air_mk_blk(
                                                                xa_air_blk_id(Blk),
                                                                xa_air_blk_name(Blk),
                                                                xa_air_blk_params(Blk),
                                                                Ninsts_3,
                                                                Nterm_3,
                                                                xa_air_blk_attrs(Blk)
                                                            ),
                                                            nil,
                                                            al_nth(2, Sr_3),
                                                            al_nth(3, Sr_3)
                                                        ]
                                                end;
                                            false -> nil
                                        end;
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Add block IDs in `ids` to map `m`.
% local
xa_air_opt_l_ic_mark_dead(Ids, M) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> M;
        false -> xa_air_opt_l_ic_mark_dead(al_cdr(Ids), al_put(M, al_car(Ids), true))
    end.

%% Compute incoming edge count map across all blocks `b..nb-1`.
xa_air_opt_l_ic_incnts(Blocks, B, Nb, Blkidx, Ic) ->
    case (B >= Nb) of
        true -> Ic;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, B)),
            xa_air_opt_l_ic_incnts(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> Ic;
                    false -> xa_air_opt_l_fd_incnt_ops(xa_air_term_args(Tm), Blkidx, Ic)
                end
            )
    end.

%% Scan all blocks for one if-conversion pass: `(list blks-m changed)`.
% local
xa_air_opt_l_ic_scan(Blocks, B, Nb, Blkidx, Valtbl, Ic, Dead, ModM, N, Used, Chg) ->
    case (B >= Nb) of
        true -> al_cons(ModM, Chg);
        false -> case maps:is_key(B, Dead) of
            true -> xa_air_opt_l_ic_scan(Blocks, al_wrap((B + 1)), Nb, Blkidx, Valtbl, Ic, Dead, ModM, N, Used, Chg);
            false -> R = xa_air_opt_l_ic_try_blk(al_at(Blocks, B), B, Blocks, Blkidx, Valtbl, Ic, Dead, ModM, N, Used),
            case (R =:= nil orelse R =:= []) of
                true -> xa_air_opt_l_ic_scan(Blocks, al_wrap((B + 1)), Nb, Blkidx, Valtbl, Ic, Dead, ModM, N, Used, Chg);
                false ->
                    xa_air_opt_l_ic_scan(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Blkidx,
                        Valtbl,
                        Ic,
                        xa_air_opt_l_ic_mark_dead(al_nth(1, R), Dead),
                        al_put(ModM, B, al_nth(0, R)),
                        al_nth(2, R),
                        al_nth(3, R),
                        true
                    )
            end
        end
    end.

%% One bounded fixpoint iteration of pure-ALU diamond/triangle/2-ret if-conversion on `fn`.
%% True when any block in `blocks[b..nb-1]` contains an `h.case` body-edge instruction.
% local
xa_air_opt_l_ic_insts_hcase_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            O = xa_air_inst_op(al_at(Insts, I)),
            (case is_list(O) of
            true -> O;
            false -> al_str(O)
        end =:= "h.case")
        end) of
            true -> true;
            false -> xa_air_opt_l_ic_insts_hcase_p(Insts, al_wrap((I + 1)), N)
        end
    end.

xa_air_opt_l_ic_has_hcase_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            case al_truthy(xa_air_opt_l_ic_insts_hcase_p(Insts, 0, al_len(Insts))) of
                true -> true;
                false -> xa_air_opt_l_ic_has_hcase_p(Blocks, al_wrap((B + 1)), Nb)
            end
    end.

% local
xa_air_opt_l_ifconv_iter(Fn, Left) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case ((Left =< 0) orelse
        (Nb < 3) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb)) orelse
        al_truthy(xa_air_opt_l_ic_has_hcase_p(Blocks, 0, Nb))) of
        true -> Fn;
        false ->
            Blkidx = xa_air_fn_blkidx(Fn),
            Valtbl = xa_air_fn_valtbl(Fn),
            Ic = xa_air_opt_l_ic_incnts(Blocks, 0, Nb, Blkidx, #{}),
            R = xa_air_opt_l_ic_scan(Blocks, 0, Nb, Blkidx, Valtbl, Ic, #{}, #{}, 0, #{}, nil),
            case al_null(al_cdr(R)) of
                true -> Fn;
                false ->
                    Nblks = xa_air_opt_l_fd_rebuild(Blocks, 0, Nb, al_car(R), nil),
                    Fn1 = xa_air_opt_l_fn_core(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn_bi(Fn, Nblks, Blkidx))),
                    xa_air_opt_l_ifconv_iter(Fn1, al_wrap((Left - 1)))
            end
    end.

%% Public AIR-L pass: convert small pure-ALU diamonds, triangles, and 2-ret diamonds into branchless `l.select`.
xa_air_opt_l_ifconv_fn(Fn) ->
    case (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "loop-opt"))) of
        true -> Fn;
        false -> xa_air_opt_l_ifconv_iter(Fn, 6)
    end.

%% Self-test Cycle 3 AIR-L straight-line/loop-splice guards: forged `(fix)` param facts and immediate-return identity calls stay sound.
xa_air_opt_l_c3_selftest() ->
    S1 = ("(air-module c3_sl_fix\n" ++ "  (func h_fix ((x val (fix))) -> (val) (attrs loop-opt)\n" ++ "    (block e ((x val (fix))) (= (b i64) (l.val.bits x)) (= (r val) (l.fix.word b) (attr tag0 t)) (ret r)))\n" ++ "  (func id_i ((x i64)) -> (i64) (attrs loop-opt)\n" ++ "    (block e ((x i64)) (ret x)))\n" ++ "  (func lp_fix ((x val (fix)) (n i64)) -> (val) (attrs (effects div) loop-opt)\n" ++ "    (block e ((x val (fix)) (n i64)) (jump (h x n)))\n" ++ "    (block h ((px val (fix)) (pn i64)) (attrs loop-header) (= (c b1) (l.le pn (i 0))) (br c d s))\n" ++ "    (block s () (= (nn i64) (l.sub pn (i 1))) (jump (h px nn)))\n" ++ "    (block d () (ret px)))\n" ++ "  (func caller ((v val) (c b1) (y i64) (n i64)) -> (val) (attrs (effects trap div) loop-opt)\n" ++ "    (block e ((v val) (c b1) (y i64) (n i64))\n" ++ "      (= (a val) (call (sym h_fix) v))\n" ++ "      (= (k i64) (call (sym id_i) (i 42)))\n" ++ "      (= (z i64) (l.select c k y))\n" ++ "      (= (b val) (call (sym lp_fix) a z))\n" ++ "      (ret b))))\n"),
    P1 = xa_air_parse_str(S1),
    Fns1 = case al_truthy(xa_air_err_p(P1)) of
        true -> nil;
        false -> xa_air_opt_l_inline_straight_mod(xa_air_mod_funcs(al_cdr(P1)))
    end,
    Fc = case (Fns1 =:= nil orelse Fns1 =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn_loop(Fns1, "caller")
    end,
    Vr = case (Fns1 =:= nil orelse Fns1 =:= []) of
        true -> nil;
        false -> xa_air_verify_mod(xa_air_mk_mod("c3_sl_fix", nil, Fns1, nil))
    end,
    Ok = ((not (Fc =:= nil orelse Fc =:= [])) andalso
        (not (Vr =:= nil orelse Vr =:= [])) andalso
        (not al_null(al_car(Vr))) andalso
        (xa_air_opt_st_count_callee(Fc, "h_fix") =:= 1) andalso
        (xa_air_opt_st_count_callee(Fc, "id_i") =:= 1) andalso
        (xa_air_opt_st_count_callee(Fc, "lp_fix") =:= 1)),
    (xa_air_opt_licm_st_fails([xa_air_opt_licm_st_check(Ok, "c3-sl-fix-imm-loop-guards")], nil) ++ xa_air_opt_r2_selftest()).

%% True when `v` is a non-negative 60-bit fixnum safe for `fxand`/`fxor` (bitwise OR) without sign/bignum overflow.
% local
xa_air_opt_l_af_u60_p(V) ->
    (is_number(V) andalso (not is_float(V)) andalso (V >= 0) andalso (V =< 1152921504606846975)).

%% True when `v` is a signed 60-bit fixnum.
xa_air_opt_l_af_s60_p(V) ->
    (is_number(V) andalso
        (not is_float(V)) andalso
        (V >= -1152921504606846976) andalso
        (V =< 1152921504606846975)).

%% True when `m` is an exact power of two in `[1, 2^60 - 1]`.
% local
xa_air_opt_l_af_pow2_p(M) ->
    case al_truthy(xa_air_opt_l_af_u60_p(M)) of
        true ->
            ((M > 0) andalso ((M band al_wrap((M - 1))) =:= 0));
        false -> nil
    end.

%% Shift non-negative 60-bit mask `m` left by `sh` bits (`0 < sh < 60`), returning nil on overflow past bit 59.
% local
xa_air_opt_l_af_shl_u60(M, Sh) ->
    case ((not al_truthy(xa_air_opt_l_af_u60_p(M))) orelse
        (not is_number(Sh)) orelse
        is_float(Sh) orelse
        (Sh =< 0) orelse
        (Sh >= 60)) of
        true -> nil;
        false -> case (M =< (1152921504606846975 bsr (Sh band 63))) of
            true -> al_wrap((M bsl (Sh band 63)));
            false -> nil
        end
    end.

%% Allocate a fresh SSA name `_af_<k>` absent from `valtbl` and `used`. Returns `(list name next-k used1)`.
% local
xa_air_opt_l_af_fresh(Pfx, K, Valtbl, Used) ->
    Nm = (Pfx ++ al_str(K)),
    case (maps:is_key(Nm, Valtbl) orelse maps:is_key(Nm, Used)) of
        true -> xa_air_opt_l_af_fresh(Pfx, al_wrap((K + 1)), Valtbl, Used);
        false -> [Nm, al_wrap((K + 1)), al_put(Used, Nm, true)]
    end.

%% Build function-wide single-dst SSA definition map `var-name -> inst` across blocks `b..nb-1`.
% local
xa_air_opt_l_af_fdef_insts(Insts, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            xa_air_opt_l_af_fdef_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                    true -> al_put(M, xa_air_v_dst_name(al_car(Dsts)), Ins);
                    false -> M
                end
            )
    end.

xa_air_opt_l_af_fdef_blks(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Insts = xa_air_blk_insts(al_at(Blks, B)),
            xa_air_opt_l_af_fdef_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                xa_air_opt_l_af_fdef_insts(Insts, 0, al_len(Insts), M)
            )
    end.

%% Match `(var, imm-i)` in either order of binary `args`; returns `(cons var-name imm-val)` or nil.
xa_air_opt_l_af_var_imm(Args) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args))))) of
        true -> nil;
        false ->
            A0 = al_nth(0, Args),
            A1 = al_nth(1, Args),
            case ((xa_air_v_op_tag(A0) =:= var) andalso (xa_air_v_op_tag(A1) =:= 'imm-i')) of
                true -> al_cons(xa_air_v_op_arg1(A0), xa_air_v_op_arg1(A1));
                false -> case ((xa_air_v_op_tag(A1) =:= var) andalso (xa_air_v_op_tag(A0) =:= 'imm-i')) of
                    true -> al_cons(xa_air_v_op_arg1(A1), xa_air_v_op_arg1(A0));
                    false -> nil
                end
            end
    end.

%% Tail-recursively decompose `opnd` into `(list base-var mask-bits const-bits)` over `l.and`/`l.or` with u60 masks.
% local
xa_air_opt_l_af_or_decomp_wl(Wl, Fdef, XAcc, MAcc, KAcc, Rem) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> [XAcc, MAcc, KAcc];
        false -> case (Rem =< 0) of
            true -> nil;
            false -> Opnd = al_car(Wl),
            Rest = al_cdr(Wl),
            Tg = xa_air_v_op_tag(Opnd),
            case (Tg =:= 'imm-i') of
                true -> K = xa_air_v_op_arg1(Opnd),
                case al_truthy(xa_air_opt_l_af_u60_p(K)) of
                    true -> xa_air_opt_l_af_or_decomp_wl(Rest, Fdef, XAcc, MAcc, (KAcc bor K), al_wrap((Rem - 1)));
                    false -> nil
                end;
                false -> case (Tg =:= var) of
                    true -> Di = maps:get(xa_air_v_op_arg1(Opnd), Fdef, nil),
                    case (Di =:= nil orelse Di =:= []) of
                        true -> nil;
                        false ->
                            Op0 = xa_air_inst_op(Di),
                            Op = case is_list(Op0) of
                                true -> Op0;
                                false -> al_str(Op0)
                            end,
                            As = xa_air_inst_args(Di),
                            case (Op =:= "l.and") of
                                true -> Vi = xa_air_opt_l_af_var_imm(As),
                                case ((not (Vi =:= nil orelse Vi =:= [])) andalso
                                    al_truthy(xa_air_opt_l_af_u60_p(al_cdr(Vi))) andalso
                                    ((XAcc =:= nil orelse XAcc =:= []) orelse (XAcc =:= al_car(Vi)))) of
                                    true ->
                                        xa_air_opt_l_af_or_decomp_wl(
                                            Rest,
                                            Fdef,
                                            al_car(Vi),
                                            (MAcc bor al_cdr(Vi)),
                                            KAcc,
                                            al_wrap((Rem - 1))
                                        );
                                    false -> nil
                                end;
                                false -> case ((Op =:= "l.or") andalso (xa_list_len(As) =:= 2)) of
                                    true -> xa_air_opt_l_af_or_decomp_wl(
                                        [al_nth(0, As) | al_cons(al_nth(1, As), Rest)],
                                        Fdef,
                                        XAcc,
                                        MAcc,
                                        KAcc,
                                        al_wrap((Rem - 1))
                                    );
                                    false -> nil
                                end
                            end
                    end;
                    false -> nil
                end
            end
        end
    end.

% local
xa_air_opt_l_af_or_decomp(Opnd, Fdef, Depth) ->
    xa_air_opt_l_af_or_decomp_wl([Opnd], Fdef, nil, 0, 0, al_wrap((Depth * 4))).

%% Try 4A.1 OR-mask merge on `ins`; returns `(list rev-new-insts next-k used1)` or nil.
% local
xa_air_opt_l_af_try_or_mask(Ins, D0, Fdef, Valtbl, K, Used) ->
    As = xa_air_inst_args(Ins),
    case (not ((al_str(xa_air_v_dst_type(D0)) =:= "i64") andalso (xa_list_len(As) =:= 2))) of
        true -> nil;
        false ->
            R0 = xa_air_opt_l_af_or_decomp(al_nth(0, As), Fdef, 10),
            case (R0 =:= nil orelse R0 =:= []) of
                true -> nil;
                false ->
                    R1 = xa_air_opt_l_af_or_decomp(al_nth(1, As), Fdef, 10),
                    case (R1 =:= nil orelse R1 =:= []) of
                        true -> nil;
                        false ->
                            X0 = al_nth(0, R0),
                            X1 = al_nth(0, R1),
                            X = case (X0 =:= nil orelse X0 =:= []) of
                                true -> X1;
                                false -> X0
                            end,
                            case ((X =:= nil orelse X =:= []) orelse
                                ((not (X0 =:= nil orelse X0 =:= [])) andalso
                                    (not (X1 =:= nil orelse X1 =:= [])) andalso
                                    (not (X0 =:= X1)))) of
                                true -> nil;
                                false ->
                                    MRaw = (al_nth(1, R0) bor al_nth(1, R1)),
                                    K0 = al_nth(2, R0),
                                    K1 = al_nth(2, R1),
                                    KRaw = (K0 bor K1),
                                    MEff = al_wrap((MRaw - (MRaw band KRaw))),
                                    Worth = (((not (X0 =:= nil orelse X0 =:= [])) andalso (not (X1 =:= nil orelse X1 =:= []))) orelse
                                        (not ((MRaw band KRaw) =:= 0)) orelse
                                        ((not (K0 =:= 0)) andalso (not (K1 =:= 0)))),
                                    Src = xa_air_inst_src(Ins),
                                    Dsts = xa_air_inst_dsts(Ins),
                                    case (not al_truthy(Worth)) of
                                        true -> nil;
                                        false -> case (MEff =:= 0) of
                                            true -> [[xa_air_mk_inst(Dsts, "l.or", [['imm-i', KRaw], ['imm-i', 0]], nil, Src, nil)], K, Used];
                                            false -> case (KRaw =:= 0) of
                                                true -> [[xa_air_mk_inst(Dsts, "l.and", [[var, X], ['imm-i', MEff]], nil, Src, nil)], K, Used];
                                                false -> Fr = xa_air_opt_l_af_fresh("_af_", K, Valtbl, Used),
                                                I1 = xa_air_mk_inst([[al_nth(0, Fr), "i64"]], "l.and", [[var, X], ['imm-i', MEff]], nil, Src, nil),
                                                I2 = xa_air_mk_inst(Dsts, "l.or", [[var, al_nth(0, Fr)], ['imm-i', KRaw]], nil, Src, nil),
                                                [[I2, I1], al_nth(1, Fr), al_nth(2, Fr)]
                                            end
                                        end
                                    end
                            end
                    end
            end
    end.

%% Try 4A.2 shifted single-bit equality fold `((x >> sh) & m) == {0, m}` -> `(x & (m << sh)) {==, !=} 0`.
% local
xa_air_opt_l_af_try_shbit(Ins, Op, D0, Fdef, Valtbl, K, Used) ->
    Vi = xa_air_opt_l_af_var_imm(xa_air_inst_args(Ins)),
    case ((Vi =:= nil orelse Vi =:= []) orelse (not (al_str(xa_air_v_dst_type(D0)) =:= "b1"))) of
        true -> nil;
        false ->
            Kv = al_cdr(Vi),
            Ai = maps:get(al_car(Vi), Fdef, nil),
            Aop = case (Ai =:= nil orelse Ai =:= []) of
                true -> "";
                false ->
                    O = xa_air_inst_op(Ai),
                    case is_list(O) of
                        true -> O;
                        false -> al_str(O)
                    end
            end,
            case (not (Aop =:= "l.and")) of
                true -> nil;
                false ->
                    Avi = xa_air_opt_l_af_var_imm(xa_air_inst_args(Ai)),
                    case ((Avi =:= nil orelse Avi =:= []) orelse
                        (not al_truthy(xa_air_opt_l_af_pow2_p(al_cdr(Avi)))) orelse
                        (not ((Kv == 0) orelse (Kv == al_cdr(Avi))))) of
                        true -> nil;
                        false ->
                            M = al_cdr(Avi),
                            Si = maps:get(al_car(Avi), Fdef, nil),
                            Sop = case (Si =:= nil orelse Si =:= []) of
                                true -> "";
                                false ->
                                    O_1 = xa_air_inst_op(Si),
                                    case is_list(O_1) of
                                        true -> O_1;
                                        false -> al_str(O_1)
                                    end
                            end,
                            Sas = case (Si =:= nil orelse Si =:= []) of
                                true -> nil;
                                false -> xa_air_inst_args(Si)
                            end,
                            case (not (((Sop =:= "l.sar") orelse (Sop =:= "l.shr")) andalso
                                (xa_list_len(Sas) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, Sas)) =:= var) andalso
                                (xa_air_v_op_tag(al_nth(1, Sas)) =:= 'imm-i'))) of
                                true -> nil;
                                false ->
                                    Xv = xa_air_v_op_arg1(al_nth(0, Sas)),
                                    Sh = xa_air_v_op_arg1(al_nth(1, Sas)),
                                    M2 = case (al_str(xa_air_v_op_type(al_nth(0, Sas), Valtbl)) =:= "i64") of
                                        true -> xa_air_opt_l_af_shl_u60(M, Sh);
                                        false -> nil
                                    end,
                                    case (M2 =:= nil orelse M2 =:= []) of
                                        true -> nil;
                                        false ->
                                            Fr = xa_air_opt_l_af_fresh("_af_", K, Valtbl, Used),
                                            Src = xa_air_inst_src(Ins),
                                            Nop = case (Kv == 0) of
                                                true -> Op;
                                                false -> case (Op =:= "l.eq") of
                                                    true -> "l.ne";
                                                    false -> "l.eq"
                                                end
                                            end,
                                            I1 = xa_air_mk_inst([[al_nth(0, Fr), "i64"]], "l.and", [[var, Xv], ['imm-i', M2]], nil, Src, nil),
                                            I2 = xa_air_mk_inst(xa_air_inst_dsts(Ins), Nop, [[var, al_nth(0, Fr)], ['imm-i', 0]], nil, Src, nil),
                                            [[I2, I1], al_nth(1, Fr), al_nth(2, Fr)]
                                    end
                            end
                    end
            end
    end.

%% Match a constant `0` or `1` operand of type `val` (`h.const (i 0|1)`) or `i64` (`imm-i 0|1`).
% local
xa_air_opt_l_af_const_01(Opnd, Ty, Fdef) ->
    case (Ty =:= "i64") of
        true -> case ((xa_air_v_op_tag(Opnd) =:= 'imm-i') andalso
            ((xa_air_v_op_arg1(Opnd) == 0) orelse (xa_air_v_op_arg1(Opnd) == 1))) of
            true -> xa_air_v_op_arg1(Opnd);
            false -> nil
        end;
        false -> case ((Ty =:= "val") andalso (xa_air_v_op_tag(Opnd) =:= var)) of
            true -> Di = maps:get(xa_air_v_op_arg1(Opnd), Fdef, nil),
            case ((not (Di =:= nil orelse Di =:= [])) andalso
                (al_str(xa_air_inst_op(Di)) =:= "h.const") andalso
                al_pairp(xa_air_inst_args(Di)) andalso
                (xa_air_v_op_tag(al_car(xa_air_inst_args(Di))) =:= 'imm-i')) of
                true ->
                    V = xa_air_v_op_arg1(al_car(xa_air_inst_args(Di))),
                    case ((V == 0) orelse (V == 1)) of
                        true -> V;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Walk a conjunction `l.select` chain rooted at `ins` returning `{1, 0}` of type `ty` (`val` or `i64`).
%% Returns reversed list of `b1` condition var-names (len >= 2) or nil.
% local
xa_air_opt_l_af_sel_chain(Ins, Ty, Bdef, Acc, Depth) ->
    case ((Ins =:= nil orelse Ins =:= []) orelse (Depth =< 0)) of
        true -> nil;
        false ->
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            As = xa_air_inst_args(Ins),
            case (not ((Op =:= "l.select") andalso
                (xa_list_len(As) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var))) of
                true -> nil;
                false ->
                    Cn = xa_air_v_op_arg1(al_nth(0, As)),
                    Ta = al_nth(1, As),
                    Fa = al_nth(2, As),
                    case (not (xa_air_opt_l_af_const_01(Fa, Ty, Bdef) =:= 0)) of
                        true -> nil;
                        false ->
                            Tv = xa_air_opt_l_af_const_01(Ta, Ty, Bdef),
                            case (Tv =:= 1) of
                                true -> case (is_list(Acc) andalso Acc =/= []) of
                                    true -> al_cons(Cn, Acc);
                                    false -> nil
                                end;
                                false -> case (xa_air_v_op_tag(Ta) =:= var) of
                                    true -> xa_air_opt_l_af_sel_chain(
                                        maps:get(xa_air_v_op_arg1(Ta), Bdef, nil),
                                        Ty,
                                        Bdef,
                                        al_cons(Cn, Acc),
                                        al_wrap((Depth - 1))
                                    );
                                    false -> nil
                                end
                            end
                    end
            end
    end.

%% Collect inner `l.select` var names consumed by another `l.select` in the same block so only chain roots rewrite.
% local
xa_air_opt_l_af_sel_inner(Insts, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            As = xa_air_inst_args(Ins),
            xa_air_opt_l_af_sel_inner(
                Insts,
                al_wrap((I + 1)),
                N,
                case ((Op =:= "l.select") andalso
                    (xa_list_len(As) =:= 3) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                    true -> al_put(M, xa_air_v_op_arg1(al_nth(1, As)), true);
                    false -> M
                end
            )
    end.

%% Match `c = (l.ge (var x) (imm-i 0))` or `(l.le (imm-i 0) (var x))` on `i64` `x`; returns `x` or nil.
% local
xa_air_opt_l_af_ge0_var(Cn, Fdef, Valtbl) ->
    Di = maps:get(Cn, Fdef, nil),
    case (Di =:= nil orelse Di =:= []) of
        true -> nil;
        false ->
            Op0 = xa_air_inst_op(Di),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            As = xa_air_inst_args(Di),
            case ((Op =:= "l.ge") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (al_nth(1, As) =:= ['imm-i', 0]) andalso
                (al_str(xa_air_v_op_type(al_nth(0, As), Valtbl)) =:= "i64")) of
                true -> xa_air_v_op_arg1(al_nth(0, As));
                false -> case ((Op =:= "l.le") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (al_nth(0, As) =:= ['imm-i', 0]) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    (al_str(xa_air_v_op_type(al_nth(1, As), Valtbl)) =:= "i64")) of
                    true -> xa_air_v_op_arg1(al_nth(1, As));
                    false -> nil
                end
            end
    end.

%% Partition condition vars `cs` into `(cons ge0-xs other-cs)`.
% local
xa_air_opt_l_af_part_ge0(Cs, Fdef, Valtbl, Gx, Oc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> al_cons(lists:reverse(Gx), lists:reverse(Oc));
        false ->
            X = xa_air_opt_l_af_ge0_var(al_car(Cs), Fdef, Valtbl),
            case (X =:= nil orelse X =:= []) of
                true -> xa_air_opt_l_af_part_ge0(al_cdr(Cs), Fdef, Valtbl, Gx, al_cons(al_car(Cs), Oc));
                false -> xa_air_opt_l_af_part_ge0(al_cdr(Cs), Fdef, Valtbl, al_cons(X, Gx), Oc)
            end
    end.

%% Emit `l.or` chain over `xs` (`len >= 2`) onto `acc`; returns `(list res-var rev-acc next-k used1)`.
% local
xa_air_opt_l_af_emit_or_xs(Cur, Xs, Src, Valtbl, K, Used, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Cur, Acc, K, Used];
        false ->
            Fr = xa_air_opt_l_af_fresh("_af_", K, Valtbl, Used),
            Ni = xa_air_mk_inst([[al_nth(0, Fr), "i64"]], "l.or", [[var, Cur], [var, al_car(Xs)]], nil, Src, nil),
            xa_air_opt_l_af_emit_or_xs(
                al_nth(0, Fr),
                al_cdr(Xs),
                Src,
                Valtbl,
                al_nth(1, Fr),
                al_nth(2, Fr),
                al_cons(Ni, Acc)
            )
    end.

%% Emit `l.zext b1 -> i64` + `l.and` conjunction over `cs` (`len >= 1`); returns `(list res-var rev-acc next-k used1)`.
% local
xa_air_opt_l_af_emit_and_cs(Cur, Cs, Src, Valtbl, K, Used, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> [Cur, Acc, K, Used];
        false ->
            F1 = xa_air_opt_l_af_fresh("_af_", K, Valtbl, Used),
            Iz = xa_air_mk_inst(
                [[al_nth(0, F1), "i64"]],
                "l.zext",
                [['imm-type', "i64"], [var, al_car(Cs)]],
                nil,
                Src,
                nil
            ),
            case (Cur =:= nil orelse Cur =:= []) of
                true ->
                    xa_air_opt_l_af_emit_and_cs(
                        al_nth(0, F1),
                        al_cdr(Cs),
                        Src,
                        Valtbl,
                        al_nth(1, F1),
                        al_nth(2, F1),
                        al_cons(Iz, Acc)
                    );
                false ->
                    F2 = xa_air_opt_l_af_fresh("_af_", al_nth(1, F1), Valtbl, al_nth(2, F1)),
                    Ia = xa_air_mk_inst([[al_nth(0, F2), "i64"]], "l.and", [[var, Cur], [var, al_nth(0, F1)]], nil, Src, nil),
                    xa_air_opt_l_af_emit_and_cs(
                        al_nth(0, F2),
                        al_cdr(Cs),
                        Src,
                        Valtbl,
                        al_nth(1, F2),
                        al_nth(2, F2),
                        [Ia | al_cons(Iz, Acc)]
                    )
            end
    end.

%% Try 4A.4 boolean `l.select` conjunction + sign-bit OR fold on root `ins`.
% local
xa_air_opt_l_af_try_bool_sel(Ins, D0, Bdef, Fdef, Inner, Valtbl, K, Used) ->
    Dn = xa_air_v_dst_name(D0),
    Ty = al_str(xa_air_v_dst_type(D0)),
    case (maps:is_key(Dn, Inner) orelse (not ((Ty =:= "val") orelse (Ty =:= "i64")))) of
        true -> nil;
        false ->
            Cs = xa_air_opt_l_af_sel_chain(Ins, Ty, Bdef, nil, 16),
            case ((Cs =:= nil orelse Cs =:= []) orelse (xa_list_len(Cs) < 2)) of
                true -> nil;
                false ->
                    Pt = xa_air_opt_l_af_part_ge0(Cs, Fdef, Valtbl, nil, nil),
                    Gx = al_car(Pt),
                    Oc = al_cdr(Pt),
                    Src = xa_air_inst_src(Ins),
                    RGe = case (xa_list_len(Gx) >= 2) of
                        true ->
                            Ro = xa_air_opt_l_af_emit_or_xs(al_car(Gx), al_cdr(Gx), Src, Valtbl, K, Used, nil),
                            Fc = xa_air_opt_l_af_fresh("_af_", al_nth(2, Ro), Valtbl, al_nth(3, Ro)),
                            Ic = xa_air_mk_inst([[al_nth(0, Fc), "b1"]], "l.ge", [[var, al_nth(0, Ro)], ['imm-i', 0]], nil, Src, nil),
                            [al_cons(al_nth(0, Fc), Oc), al_cons(Ic, al_nth(1, Ro)), al_nth(1, Fc), al_nth(2, Fc)];
                        false -> [Cs, nil, K, Used]
                    end,
                    Ra = xa_air_opt_l_af_emit_and_cs(
                        nil,
                        al_nth(0, RGe),
                        Src,
                        Valtbl,
                        al_nth(2, RGe),
                        al_nth(3, RGe),
                        al_nth(1, RGe)
                    ),
                    case (Ty =:= "i64") of
                        true ->
                            Icp = xa_air_mk_inst(xa_air_inst_dsts(Ins), "l.or", [[var, al_nth(0, Ra)], ['imm-i', 0]], nil, Src, nil),
                            [al_cons(Icp, al_nth(1, Ra)), al_nth(2, Ra), al_nth(3, Ra)];
                        false ->
                            Fsh = xa_air_opt_l_af_fresh("_af_", al_nth(2, Ra), Valtbl, al_nth(3, Ra)),
                            Ish = xa_air_mk_inst(
                                [[al_nth(0, Fsh), "i64"]],
                                "l.shl",
                                [[var, al_nth(0, Ra)], ['imm-i', 3]],
                                nil,
                                Src,
                                nil
                            ),
                            Ifx = xa_air_mk_inst(
                                xa_air_inst_dsts(Ins),
                                "l.fix.word",
                                [[var, al_nth(0, Fsh)]],
                                ["fix"],
                                Src,
                                [["tag0", true]]
                            ),
                            [[Ifx | al_cons(Ish, al_nth(1, Ra))], al_nth(1, Fsh), al_nth(2, Fsh)]
                    end
            end
    end.

%% Try B2.1 two-constant `l.add.ovf`/`l.sub.ovf` fold (s60 operands guarantee zero 64-bit signed overflow).
% local
xa_air_opt_l_af_try_const_ovf(Ins, Op, Dsts, K, Used) ->
    As = xa_air_inst_args(Ins),
    case (not (((Op =:= "l.add.ovf") orelse (Op =:= "l.sub.ovf")) andalso
        (xa_list_len(Dsts) =:= 2) andalso
        (xa_list_len(As) =:= 2) andalso
        al_null(xa_air_inst_facts(Ins)) andalso
        al_null(xa_air_inst_attrs(Ins)) andalso
        (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-i') andalso
        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
        (al_str(xa_air_v_dst_type(al_nth(0, Dsts))) =:= "i64") andalso
        (al_str(xa_air_v_dst_type(al_nth(1, Dsts))) =:= "b1"))) of
        true -> nil;
        false ->
            A = xa_air_v_op_arg1(al_nth(0, As)),
            B = xa_air_v_op_arg1(al_nth(1, As)),
            case (not (al_truthy(xa_air_opt_l_af_s60_p(A)) andalso al_truthy(xa_air_opt_l_af_s60_p(B)))) of
                true -> nil;
                false ->
                    Res = case (Op =:= "l.add.ovf") of
                        true -> (A + B);
                        false -> (A - B)
                    end,
                    Src = xa_air_inst_src(Ins),
                    I1 = xa_air_mk_inst([al_nth(0, Dsts)], "l.or", [['imm-i', Res], ['imm-i', 0]], nil, Src, nil),
                    I2 = xa_air_mk_inst([al_nth(1, Dsts)], "l.ne", [['imm-i', 0], ['imm-i', 0]], nil, Src, nil),
                    [[I2, I1], K, Used]
            end
    end.

%% True when `vn` is defined by `(l.sext (type i64) i32_var)` (strictly `[-2^31, 2^31-1]`).
% local
xa_air_opt_l_af_sext32_p(Vn, Fdef, Valtbl) ->
    Di = maps:get(Vn, Fdef, nil),
    case (not (Di =:= nil orelse Di =:= [])) of
        true ->
            case (al_str(xa_air_inst_op(Di)) =:= "l.sext") of
                true ->
                    begin
                        As = xa_air_inst_args(Di),
                        ((xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                            (al_str(xa_air_v_op_type(al_nth(1, As), Valtbl)) =:= "i32"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Strictly tail-recursive worklist check that every var in `wl` lies in `[-2^32, 2^32]`
%% (`sext i32`, `add`/`sub` of two `sext i32`, negated, or `l.select` of two).
% local
xa_air_opt_l_af_s32x_wl(Wl, Fdef, Valtbl, Rem) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false -> case (Rem =< 0) of
            true -> nil;
            false -> case al_truthy(xa_air_opt_l_af_sext32_p(al_car(Wl), Fdef, Valtbl)) of
                true -> xa_air_opt_l_af_s32x_wl(al_cdr(Wl), Fdef, Valtbl, al_wrap((Rem - 1)));
                false -> Di = maps:get(al_car(Wl), Fdef, nil),
                case (Di =:= nil orelse Di =:= []) of
                    true -> nil;
                    false ->
                        Op = al_str(xa_air_inst_op(Di)),
                        As = xa_air_inst_args(Di),
                        case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                            al_truthy(xa_air_opt_l_af_sext32_p(xa_air_v_op_arg1(al_nth(0, As)), Fdef, Valtbl)) andalso
                            al_truthy(xa_air_opt_l_af_sext32_p(xa_air_v_op_arg1(al_nth(1, As)), Fdef, Valtbl))) of
                            true -> xa_air_opt_l_af_s32x_wl(al_cdr(Wl), Fdef, Valtbl, al_wrap((Rem - 1)));
                            false -> case ((Op =:= "l.sub") andalso
                                (xa_list_len(As) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(0, As)) == 0) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                                true -> xa_air_opt_l_af_s32x_wl(
                                    al_cons(xa_air_v_op_arg1(al_nth(1, As)), al_cdr(Wl)),
                                    Fdef,
                                    Valtbl,
                                    al_wrap((Rem - 1))
                                );
                                false -> case ((Op =:= "l.select") andalso
                                    (xa_list_len(As) =:= 3) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                    (xa_air_v_op_tag(al_nth(2, As)) =:= var)) of
                                    true -> xa_air_opt_l_af_s32x_wl(
                                        [xa_air_v_op_arg1(al_nth(1, As)) | al_cons(xa_air_v_op_arg1(al_nth(2, As)), al_cdr(Wl))],
                                        Fdef,
                                        Valtbl,
                                        al_wrap((Rem - 1))
                                    );
                                    false -> nil
                                end
                            end
                        end
                end
            end
        end
    end.

% local
xa_air_opt_l_af_s32x_p(Vn, Fdef, Valtbl) ->
    xa_air_opt_l_af_s32x_wl([Vn], Fdef, Valtbl, 16).

%% If `vn` is `(l.shl src (i 3))` with `s32x` `src`, return `src` var name; else nil.
% local
xa_air_opt_l_af_shl3_s32x(Vn, Fdef, Valtbl) ->
    Di = maps:get(Vn, Fdef, nil),
    case (Di =:= nil orelse Di =:= []) of
        true -> nil;
        false ->
            Op = al_str(xa_air_inst_op(Di)),
            As = xa_air_inst_args(Di),
            case ((Op =:= "l.shl") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, As)) == 3) andalso
                al_truthy(xa_air_opt_l_af_s32x_p(xa_air_v_op_arg1(al_nth(0, As)), Fdef, Valtbl))) of
                true -> xa_air_v_op_arg1(al_nth(0, As));
                false -> nil
            end
    end.

%% Try B2.3 `sext i32` + `l.shl _ 3` shift cancellation (`add`/`sub 0`/`select`/`sar`/`cmp`).
% local
xa_air_opt_l_af_try_shl3(Ins, Op, D0, Fdef, Valtbl, K, Used) ->
    As = xa_air_inst_args(Ins),
    Src = xa_air_inst_src(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    case ((Op =:= "l.add") andalso
        (al_str(xa_air_v_dst_type(D0)) =:= "i64") andalso
        (xa_list_len(As) =:= 2) andalso
        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
        true -> A = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(al_nth(0, As)), Fdef, Valtbl),
        B = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(al_nth(1, As)), Fdef, Valtbl),
        case ((not (A =:= nil orelse A =:= [])) andalso
            (not (B =:= nil orelse B =:= [])) andalso
            al_truthy(xa_air_opt_l_af_sext32_p(A, Fdef, Valtbl)) andalso
            al_truthy(xa_air_opt_l_af_sext32_p(B, Fdef, Valtbl))) of
            true ->
                Fr = xa_air_opt_l_af_fresh("_af_", K, Valtbl, Used),
                I1 = xa_air_mk_inst([[al_nth(0, Fr), "i64"]], "l.add", [[var, A], [var, B]], nil, Src, nil),
                I2 = xa_air_mk_inst(Dsts, "l.shl", [[var, al_nth(0, Fr)], ['imm-i', 3]], nil, Src, nil),
                [[I2, I1], al_nth(1, Fr), al_nth(2, Fr)];
            false -> nil
        end;
        false -> case ((Op =:= "l.sub") andalso
            (al_str(xa_air_v_dst_type(D0)) =:= "i64") andalso
            (xa_list_len(As) =:= 2) andalso
            (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-i') andalso
            (xa_air_v_op_arg1(al_nth(0, As)) == 0) andalso
            (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
            true -> A_1 = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(al_nth(1, As)), Fdef, Valtbl),
            case (A_1 =:= nil orelse A_1 =:= []) of
                true -> nil;
                false ->
                    Fr_1 = xa_air_opt_l_af_fresh("_af_", K, Valtbl, Used),
                    I1_1 = xa_air_mk_inst([[al_nth(0, Fr_1), "i64"]], "l.sub", [['imm-i', 0], [var, A_1]], nil, Src, nil),
                    I2_1 = xa_air_mk_inst(Dsts, "l.shl", [[var, al_nth(0, Fr_1)], ['imm-i', 3]], nil, Src, nil),
                    [[I2_1, I1_1], al_nth(1, Fr_1), al_nth(2, Fr_1)]
            end;
            false -> case ((Op =:= "l.select") andalso
                (al_str(xa_air_v_dst_type(D0)) =:= "i64") andalso
                (xa_list_len(As) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= var)) of
                true -> A_2 = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(al_nth(1, As)), Fdef, Valtbl),
                B_1 = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(al_nth(2, As)), Fdef, Valtbl),
                case ((not (A_2 =:= nil orelse A_2 =:= [])) andalso (not (B_1 =:= nil orelse B_1 =:= []))) of
                    true ->
                        Fr_2 = xa_air_opt_l_af_fresh("_af_", K, Valtbl, Used),
                        I1_2 = xa_air_mk_inst(
                            [[al_nth(0, Fr_2), "i64"]],
                            "l.select",
                            [al_nth(0, As), [var, A_2], [var, B_1]],
                            nil,
                            Src,
                            nil
                        ),
                        I2_2 = xa_air_mk_inst(Dsts, "l.shl", [[var, al_nth(0, Fr_2)], ['imm-i', 3]], nil, Src, nil),
                        [[I2_2, I1_2], al_nth(1, Fr_2), al_nth(2, Fr_2)];
                    false -> nil
                end;
                false -> case ((Op =:= "l.sar") andalso
                    (al_str(xa_air_v_dst_type(D0)) =:= "i64") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, As)) == 3)) of
                    true -> A_3 = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(al_nth(0, As)), Fdef, Valtbl),
                    case (A_3 =:= nil orelse A_3 =:= []) of
                        true -> nil;
                        false -> [[xa_air_mk_inst(Dsts, "l.or", [[var, A_3], ['imm-i', 0]], nil, Src, nil)], K, Used]
                    end;
                    false -> case ((al_str(xa_air_v_dst_type(D0)) =:= "b1") andalso
                        (xa_list_len(As) =:= 2) andalso
                        ((Op =:= "l.ge") orelse
                            (Op =:= "l.le") orelse
                            (Op =:= "l.gt") orelse
                            (Op =:= "l.lt") orelse
                            (Op =:= "l.eq") orelse
                            (Op =:= "l.ne") orelse
                            (Op =:= "l.ule") orelse
                            (Op =:= "l.ult")) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                        true -> A_4 = xa_air_opt_l_af_shl3_s32x(xa_air_v_op_arg1(al_nth(0, As)), Fdef, Valtbl),
                        Kv = xa_air_v_op_arg1(al_nth(1, As)),
                        case ((not (A_4 =:= nil orelse A_4 =:= [])) andalso
                            al_truthy(xa_air_opt_l_af_s60_p(Kv)) andalso
                            (al_mod(Kv, 8) == 0) andalso
                            ((not ((Op =:= "l.ule") orelse (Op =:= "l.ult"))) orelse (Kv >= 0))) of
                            true -> [[xa_air_mk_inst(Dsts, Op, [[var, A_4], ['imm-i', al_div(Kv, 8)]], nil, Src, nil)], K, Used];
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Rewrite instructions `i..n-1` of one block with 4A.1 (OR-mask), 4A.2 (shifted bit cmp), 4A.4 (bool select),
%% B2.1 (two-const `l.add.ovf`/`l.sub.ovf`), and B2.3 (`sext i32` + `l.shl 3` cancellation).
% local
xa_air_opt_l_af_rw_insts(Insts, I, N, Bdef, Fdef, Inner, Valtbl, K, Used, Acc, Chg) ->
    case (I >= N) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Fdef, K, Used, Chg];
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            One = ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))),
            D0 = case al_truthy(One) of
                true -> al_car(Dsts);
                false -> nil
            end,
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Rw = case (not al_truthy(One)) of
                true -> xa_air_opt_l_af_try_const_ovf(Ins, Op, Dsts, K, Used);
                false -> case (Op =:= "l.or") of
                    true -> xa_air_opt_l_af_try_or_mask(Ins, D0, Fdef, Valtbl, K, Used);
                    false -> case ((Op =:= "l.eq") orelse (Op =:= "l.ne")) of
                        true -> case xa_air_opt_l_af_try_shbit(Ins, Op, D0, Fdef, Valtbl, K, Used) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_air_opt_l_af_try_shl3(Ins, Op, D0, Fdef, Valtbl, K, Used)
                        end;
                        false -> case (Op =:= "l.select") of
                            true -> case xa_air_opt_l_af_try_bool_sel(Ins, D0, Bdef, Fdef, Inner, Valtbl, K, Used) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    xa_air_opt_l_af_try_shl3(Ins, Op, D0, Fdef, Valtbl, K, Used)
                            end;
                            false -> case ((Op =:= "l.add") orelse
                                (Op =:= "l.sub") orelse
                                (Op =:= "l.sar") orelse
                                (Op =:= "l.ge") orelse
                                (Op =:= "l.le") orelse
                                (Op =:= "l.gt") orelse
                                (Op =:= "l.lt") orelse
                                (Op =:= "l.ule") orelse
                                (Op =:= "l.ult")) of
                                true -> xa_air_opt_l_af_try_shl3(Ins, Op, D0, Fdef, Valtbl, K, Used);
                                false -> nil
                            end
                        end
                    end
                end
            end,
            case (Rw =:= nil orelse Rw =:= []) of
                true ->
                    xa_air_opt_l_af_rw_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Bdef,
                        Fdef,
                        Inner,
                        Valtbl,
                        K,
                        Used,
                        al_cons(Ins, Acc),
                        Chg
                    );
                false ->
                    Rnew = al_nth(0, Rw),
                    Fdef1 = xa_air_opt_l_af_fdef_list(Rnew, Fdef),
                    xa_air_opt_l_af_rw_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Bdef,
                        Fdef1,
                        Inner,
                        Valtbl,
                        al_nth(1, Rw),
                        al_nth(2, Rw),
                        xa_append_fast(Rnew, Acc),
                        true
                    )
            end
    end.

%% Add newly generated instructions in list `xs` to `fdef`.
% local
xa_air_opt_l_af_fdef_list(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            Dsts = xa_air_inst_dsts(Ins),
            xa_air_opt_l_af_fdef_list(
                al_cdr(Xs),
                case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                    true -> al_put(M, xa_air_v_dst_name(al_car(Dsts)), Ins);
                    false -> M
                end
            )
    end.

%% Sweep all blocks `b..nb-1` for algebraic instruction folds (4A.1, 4A.2, 4A.4).
% local
xa_air_opt_l_af_inst_blks(Blks, B, Nb, Fdef, Valtbl, K, Used, Acc, Chg) ->
    case (B >= Nb) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Chg];
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            Ni = al_len(Insts),
            Bdef = xa_air_opt_l_af_fdef_insts(Insts, 0, Ni, #{}),
            Inner = xa_air_opt_l_af_sel_inner(Insts, 0, Ni, #{}),
            R = xa_air_opt_l_af_rw_insts(Insts, 0, Ni, Bdef, Fdef, Inner, Valtbl, K, Used, nil, nil),
            Nblk = case al_truthy(al_nth(4, R)) of
                true ->
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_nth(0, R),
                        xa_air_blk_term(Blk),
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_opt_l_af_inst_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                al_nth(1, R),
                Valtbl,
                al_nth(2, R),
                al_nth(3, R),
                al_cons(Nblk, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(4, R) end
            )
    end.

%% Count references to SSA var names inside operand list `ops` (strictly tail-recursive over `blk-ref`/`sw-arm`).
% local
xa_air_opt_l_af_add_op_uses(Ops, Bid, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> M;
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case (Tg =:= var) of
                true -> Vn = xa_air_v_op_arg1(O),
                Old = maps:get(Vn, M, nil),
                xa_air_opt_l_af_add_op_uses(
                    al_cdr(Ops),
                    Bid,
                    al_put(M, Vn, case (Old =:= nil orelse Old =:= []) of
                        true -> Bid;
                        false -> case (Old =:= Bid) of
                            true -> Bid;
                            false -> -1
                        end
                    end)
                );
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_air_opt_l_af_add_op_uses(xa_append_fast(al_nth(2, O), al_cdr(Ops)), Bid, M);
                    false -> case ((Tg =:= 'sw-arm') andalso al_pairp(al_nth(2, O)) andalso (al_car(al_nth(2, O)) =:= 'blk-ref')) of
                        true -> xa_air_opt_l_af_add_op_uses(xa_append_fast(al_nth(2, al_nth(2, O)), al_cdr(Ops)), Bid, M);
                        false -> xa_air_opt_l_af_add_op_uses(al_cdr(Ops), Bid, M)
                    end
                end
            end
    end.

% local
xa_air_opt_l_af_blk_uses_i(Insts, I, N, Bid, M) ->
    case (I >= N) of
        true -> M;
        false ->
            xa_air_opt_l_af_blk_uses_i(
                Insts,
                al_wrap((I + 1)),
                N,
                Bid,
                xa_air_opt_l_af_add_op_uses(xa_air_inst_args(al_at(Insts, I)), Bid, M)
            )
    end.

%% Map each used var to its sole using block index, or `-1` if used in multiple blocks.
xa_air_opt_l_af_var_ublk(Blks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            M1 = xa_air_opt_l_af_blk_uses_i(Insts, 0, al_len(Insts), B, M),
            M2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> M1;
                false -> xa_air_opt_l_af_add_op_uses(xa_air_term_args(Tm), B, M1)
            end,
            xa_air_opt_l_af_var_ublk(Blks, al_wrap((B + 1)), Nb, M2)
    end.

%% Verify all instructions in block `bid` are pure bit-test ops whose defs are never used outside `bid`.
% local
xa_air_opt_l_af_pure_local_p(Insts, I, N, Bid, Ublk) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Dsts = xa_air_inst_dsts(Ins),
            case (((Op =:= "l.and") orelse (Op =:= "l.eq") orelse (Op =:= "l.ne") orelse (Op =:= "l.val.bits")) andalso
                (is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                al_truthy(begin
                    U = maps:get(xa_air_v_dst_name(al_car(Dsts)), Ublk, nil),
                    ((U =:= nil orelse U =:= []) orelse (U =:= Bid))
                end)) of
                true -> xa_air_opt_l_af_pure_local_p(Insts, al_wrap((I + 1)), N, Bid, Ublk);
                false -> nil
            end
    end.

%% Extract normalized bit-test `(list x m k)` meaning `jump-target iff (x & m) != k`, for condition `cn`
%% with `jump-on-true-p`. Supports `(x & m) != k`, `(x & m) == k` (flipped), and single-bit `(x & m) == 0`.
% local
xa_air_opt_l_af_bittest_of(Cn, JumpOnTrueP, Fdef, Valtbl) ->
    Ci = maps:get(Cn, Fdef, nil),
    case (Ci =:= nil orelse Ci =:= []) of
        true -> nil;
        false ->
            Op0 = xa_air_inst_op(Ci),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Vi = case ((Op =:= "l.eq") orelse (Op =:= "l.ne")) of
                true -> xa_air_opt_l_af_var_imm(xa_air_inst_args(Ci));
                false -> nil
            end,
            case ((Vi =:= nil orelse Vi =:= []) orelse (not al_truthy(xa_air_opt_l_af_u60_p(al_cdr(Vi))))) of
                true -> nil;
                false ->
                    Ai = maps:get(al_car(Vi), Fdef, nil),
                    Aop = case (Ai =:= nil orelse Ai =:= []) of
                        true -> "";
                        false ->
                            O = xa_air_inst_op(Ai),
                            case is_list(O) of
                                true -> O;
                                false -> al_str(O)
                            end
                    end,
                    Avi = case (Aop =:= "l.and") of
                        true -> xa_air_opt_l_af_var_imm(xa_air_inst_args(Ai));
                        false -> nil
                    end,
                    case ((Avi =:= nil orelse Avi =:= []) orelse
                        (not al_truthy(xa_air_opt_l_af_u60_p(al_cdr(Avi)))) orelse
                        (not (al_str(xa_air_v_op_type([var, al_car(Avi)], Valtbl)) =:= "i64"))) of
                        true -> nil;
                        false ->
                            X = al_car(Avi),
                            M = al_cdr(Avi),
                            Kv = al_cdr(Vi),
                            NeJump = case al_truthy(JumpOnTrueP) of
                                true -> (Op =:= "l.ne");
                                false -> (Op =:= "l.eq")
                            end,
                            case (al_truthy(NeJump) andalso ((Kv band M) =:= Kv)) of
                                true -> [X, M, Kv];
                                false -> case ((not al_truthy(NeJump)) andalso (Kv =:= 0) andalso al_truthy(xa_air_opt_l_af_pow2_p(M))) of
                                    true -> [X, M, M];
                                    false -> case ((not al_truthy(NeJump)) andalso (Kv =:= M) andalso al_truthy(xa_air_opt_l_af_pow2_p(M))) of
                                        true -> [X, M, 0];
                                        false -> nil
                                    end
                                end
                            end
                    end
            end
    end.

%% Try 4A.3 disjoint bit-test branch fusion on block `b`. Returns `(list new-blk dead-nid next-k used1)` or nil.
% local
xa_air_opt_l_af_try_btbr(Blk, B, Blks, Blkidx, Ic, Ublk, Fdef, Valtbl, Dead, K, Used) ->
    Tm = xa_air_blk_term(Blk),
    Top = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Tm))
    end,
    Ta = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    case (not ((Top =:= "br") andalso
        (xa_list_len(Ta) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(1, Ta)) =:= 'blk-ref') andalso
        (xa_air_v_op_tag(al_nth(2, Ta)) =:= 'blk-ref'))) of
        true -> nil;
        false ->
            Cn1 = xa_air_v_op_arg1(al_nth(0, Ta)),
            Tref = al_nth(1, Ta),
            Eref = al_nth(2, Ta),
            case xa_air_opt_l_af_btbr_dir(
                Blk,
                B,
                Cn1,
                true,
                Tref,
                Eref,
                Blks,
                Blkidx,
                Ic,
                Ublk,
                Fdef,
                Valtbl,
                Dead,
                K,
                Used
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_opt_l_af_btbr_dir(
                        Blk,
                        B,
                        Cn1,
                        nil,
                        Eref,
                        Tref,
                        Blks,
                        Blkidx,
                        Ic,
                        Ublk,
                        Fdef,
                        Valtbl,
                        Dead,
                        K,
                        Used
                    )
            end
    end.

%% Directional helper for 4A.3: `b` jumps to `tref` when `cn1 == jtrue1`, else falls to single-pred `nref`.
% local
xa_air_opt_l_af_btbr_dir(Blk, B, Cn1, Jtrue1, Tref, Nref, Blks, Blkidx, Ic, Ublk, Fdef, Valtbl, Dead, K, Used) ->
    case (not al_null(al_nth(2, Nref))) of
        true -> nil;
        false ->
            Nid = maps:get(al_nth(1, Nref), Blkidx, nil),
            case ((Nid =:= nil orelse Nid =:= []) orelse
                (Nid =:= B) orelse
                (Nid =:= 0) orelse
                maps:is_key(Nid, Dead) orelse
                (not (maps:get(Nid, Ic, nil) =:= 1))) of
                true -> nil;
                false ->
                    Nb = al_at(Blks, Nid),
                    Ninsts = xa_air_blk_insts(Nb),
                    Ntm = xa_air_blk_term(Nb),
                    Ntop = case (Ntm =:= nil orelse Ntm =:= []) of
                        true -> "";
                        false -> al_str(xa_air_term_op(Ntm))
                    end,
                    Nta = case (Ntm =:= nil orelse Ntm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Ntm)
                    end,
                    case (not (al_null(xa_air_blk_params(Nb)) andalso
                        (Ntop =:= "br") andalso
                        (xa_list_len(Nta) =:= 3) andalso
                        (xa_air_v_op_tag(al_nth(0, Nta)) =:= var) andalso
                        al_truthy(xa_air_opt_l_af_pure_local_p(Ninsts, 0, al_len(Ninsts), Nid, Ublk)))) of
                        true -> nil;
                        false ->
                            Bt1 = xa_air_opt_l_af_bittest_of(Cn1, Jtrue1, Fdef, Valtbl),
                            Nt1 = al_nth(1, Nta),
                            Ne1 = al_nth(2, Nta),
                            MTrue = (Nt1 =:= Tref),
                            MFalse = ((not al_truthy(MTrue)) andalso (Ne1 =:= Tref)),
                            case ((Bt1 =:= nil orelse Bt1 =:= []) orelse
                                ((not al_truthy(MTrue)) andalso (not al_truthy(MFalse)))) of
                                true -> nil;
                                false ->
                                    Bt2 = xa_air_opt_l_af_bittest_of(xa_air_v_op_arg1(al_nth(0, Nta)), MTrue, Fdef, Valtbl),
                                    FinRef = case al_truthy(MTrue) of
                                        true -> Ne1;
                                        false -> Nt1
                                    end,
                                    case ((Bt2 =:= nil orelse Bt2 =:= []) orelse
                                        (not al_null(al_nth(2, FinRef))) orelse
                                        (not al_null(al_nth(2, Tref))) orelse
                                        (not (al_nth(0, Bt1) =:= al_nth(0, Bt2))) orelse
                                        (not ((al_nth(1, Bt1) band al_nth(1, Bt2)) =:= 0)) orelse
                                        (al_nth(1, FinRef) =:= xa_air_blk_name(Nb))) of
                                        true -> nil;
                                        false ->
                                            F1 = xa_air_opt_l_af_fresh("_af_", K, Valtbl, Used),
                                            F2 = xa_air_opt_l_af_fresh("_af_", al_nth(1, F1), Valtbl, al_nth(2, F1)),
                                            Src = xa_air_term_src(xa_air_blk_term(Blk)),
                                            Ia = xa_air_mk_inst(
                                                [[al_nth(0, F1), "i64"]],
                                                "l.and",
                                                [[var, al_nth(0, Bt1)], ['imm-i', (al_nth(1, Bt1) bor al_nth(1, Bt2))]],
                                                nil,
                                                Src,
                                                nil
                                            ),
                                            Icm = xa_air_mk_inst(
                                                [[al_nth(0, F2), "b1"]],
                                                "l.ne",
                                                [[var, al_nth(0, F1)], ['imm-i', (al_nth(2, Bt1) bor al_nth(2, Bt2))]],
                                                nil,
                                                Src,
                                                nil
                                            ),
                                            Bi = xa_air_blk_insts(Blk),
                                            Nvec = xa_air_list_to_vec(lists:reverse([Icm | al_cons(Ia, xa_air_opt_l_ic_push_vec(Bi, 0, al_len(Bi), nil))])),
                                            Nterm = xa_air_mk_term("br", [[var, al_nth(0, F2)], Tref, FinRef], Src, nil),
                                            [
                                                xa_air_mk_blk(
                                                    xa_air_blk_id(Blk),
                                                    xa_air_blk_name(Blk),
                                                    xa_air_blk_params(Blk),
                                                    Nvec,
                                                    Nterm,
                                                    xa_air_blk_attrs(Blk)
                                                ),
                                                Nid,
                                                al_nth(1, F2),
                                                al_nth(2, F2)
                                            ]
                                    end
                            end
                    end
            end
    end.

%% Try B2.2 signed-range unsigned compare fusion `(x >= 0) && (x <= K)` -> `(l.ule x (i K))` (or `< K` -> `l.ult`).
% local
xa_air_opt_l_af_try_rngbr(Blk, B, Blks, Blkidx, Ic, Ublk, Fdef, Valtbl, Dead, K, Used) ->
    Tm = xa_air_blk_term(Blk),
    Top = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Tm))
    end,
    Ta = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    case (not ((Top =:= "br") andalso
        (xa_list_len(Ta) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(1, Ta)) =:= 'blk-ref') andalso
        (xa_air_v_op_tag(al_nth(2, Ta)) =:= 'blk-ref') andalso
        al_null(al_nth(2, al_nth(1, Ta))))) of
        true -> nil;
        false ->
            Cn1 = xa_air_v_op_arg1(al_nth(0, Ta)),
            Nref = al_nth(1, Ta),
            Fref = al_nth(2, Ta),
            Ci1 = maps:get(Cn1, Fdef, nil),
            Nid = maps:get(al_nth(1, Nref), Blkidx, nil),
            case ((Ci1 =:= nil orelse Ci1 =:= []) orelse
                (Nid =:= nil orelse Nid =:= []) orelse
                (Nid =:= B) orelse
                (Nid =:= 0) orelse
                maps:is_key(Nid, Dead) orelse
                (not (maps:get(Nid, Ic, nil) =:= 1))) of
                true -> nil;
                false ->
                    Op1 = al_str(xa_air_inst_op(Ci1)),
                    As1 = xa_air_inst_args(Ci1),
                    X = case ((Op1 =:= "l.ge") andalso
                        (xa_list_len(As1) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As1)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As1)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, As1)) == 0)) of
                        true -> xa_air_v_op_arg1(al_nth(0, As1));
                        false -> case ((Op1 =:= "l.gt") andalso
                            (xa_list_len(As1) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, As1)) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(1, As1)) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(al_nth(1, As1)) == -1)) of
                            true -> xa_air_v_op_arg1(al_nth(0, As1));
                            false -> nil
                        end
                    end,
                    Nb = al_at(Blks, Nid),
                    Ninsts = xa_air_blk_insts(Nb),
                    Ntm = xa_air_blk_term(Nb),
                    Ntop = case (Ntm =:= nil orelse Ntm =:= []) of
                        true -> "";
                        false -> al_str(xa_air_term_op(Ntm))
                    end,
                    Nta = case (Ntm =:= nil orelse Ntm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Ntm)
                    end,
                    case ((X =:= nil orelse X =:= []) orelse
                        (not (al_str(xa_air_v_op_type([var, X], Valtbl)) =:= "i64")) orelse
                        (not al_null(xa_air_blk_params(Nb))) orelse
                        (not al_null(xa_air_blk_attrs(Nb))) orelse
                        (not (al_len(Ninsts) =:= 1)) orelse
                        (not (Ntop =:= "br")) orelse
                        (not (xa_list_len(Nta) =:= 3)) orelse
                        (not (xa_air_v_op_tag(al_nth(0, Nta)) =:= var)) orelse
                        (not (xa_air_v_op_tag(al_nth(1, Nta)) =:= 'blk-ref')) orelse
                        (not al_null(al_nth(2, al_nth(1, Nta)))) orelse
                        (not al_null(al_nth(2, Fref))) orelse
                        (not (al_nth(2, Nta) =:= Fref)) orelse
                        (al_nth(1, al_nth(1, Nta)) =:= xa_air_blk_name(Nb))) of
                        true -> nil;
                        false ->
                            Ci2 = al_at(Ninsts, 0),
                            Ds2 = xa_air_inst_dsts(Ci2),
                            Cn2 = xa_air_v_op_arg1(al_nth(0, Nta)),
                            Op2 = al_str(xa_air_inst_op(Ci2)),
                            As2 = xa_air_inst_args(Ci2),
                            case (not ((is_list(Ds2) andalso Ds2 =/= []) andalso
                                al_null(al_cdr(Ds2)) andalso
                                (xa_air_v_dst_name(al_car(Ds2)) =:= Cn2) andalso
                                al_truthy(begin
                                    U = maps:get(Cn2, Ublk, nil),
                                    ((U =:= nil orelse U =:= []) orelse (U =:= Nid))
                                end) andalso
                                ((Op2 =:= "l.le") orelse (Op2 =:= "l.lt")) andalso
                                (xa_list_len(As2) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, As2)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, As2)) =:= X) andalso
                                (xa_air_v_op_tag(al_nth(1, As2)) =:= 'imm-i'))) of
                                true -> nil;
                                false ->
                                    Kv = xa_air_v_op_arg1(al_nth(1, As2)),
                                    case (not (al_truthy(xa_air_opt_l_af_s60_p(Kv)) andalso
                                        al_truthy(case (Op2 =:= "l.le") of
                                            true -> (Kv >= 0);
                                            false -> (Kv > 0)
                                        end))) of
                                        true -> nil;
                                        false ->
                                            Fr = xa_air_opt_l_af_fresh("_af_", K, Valtbl, Used),
                                            Src = xa_air_term_src(Tm),
                                            Uop = case (Op2 =:= "l.le") of
                                                true -> "l.ule";
                                                false -> "l.ult"
                                            end,
                                            Icm = xa_air_mk_inst([[al_nth(0, Fr), "b1"]], Uop, [[var, X], ['imm-i', Kv]], nil, Src, nil),
                                            Bi = xa_air_blk_insts(Blk),
                                            Nvec = xa_air_list_to_vec(lists:reverse(al_cons(Icm, xa_air_opt_l_ic_push_vec(Bi, 0, al_len(Bi), nil)))),
                                            Nterm = xa_air_mk_term("br", [[var, al_nth(0, Fr)], al_nth(1, Nta), Fref], Src, nil),
                                            [
                                                xa_air_mk_blk(
                                                    xa_air_blk_id(Blk),
                                                    xa_air_blk_name(Blk),
                                                    xa_air_blk_params(Blk),
                                                    Nvec,
                                                    Nterm,
                                                    xa_air_blk_attrs(Blk)
                                                ),
                                                Nid,
                                                al_nth(1, Fr),
                                                al_nth(2, Fr)
                                            ]
                                    end
                            end
                    end
            end
    end.

%% One pass of 4A.3 disjoint bit-test branch fusion + B2.2 signed-range unsigned fusion across `blks[b..nb-1]`.
% local
xa_air_opt_l_af_btbr_scan(Blks, B, Nb, Blkidx, Ic, Ublk, Fdef, Valtbl, Dead, ModM, K, Used, Chg) ->
    case (B >= Nb) of
        true -> al_cons(ModM, Chg);
        false -> case maps:is_key(B, Dead) of
            true -> xa_air_opt_l_af_btbr_scan(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                Ic,
                Ublk,
                Fdef,
                Valtbl,
                Dead,
                ModM,
                K,
                Used,
                Chg
            );
            false -> R = case xa_air_opt_l_af_try_btbr(al_at(Blks, B), B, Blks, Blkidx, Ic, Ublk, Fdef, Valtbl, Dead, K, Used) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_opt_l_af_try_rngbr(al_at(Blks, B), B, Blks, Blkidx, Ic, Ublk, Fdef, Valtbl, Dead, K, Used)
            end,
            case (R =:= nil orelse R =:= []) of
                true ->
                    xa_air_opt_l_af_btbr_scan(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Blkidx,
                        Ic,
                        Ublk,
                        Fdef,
                        Valtbl,
                        Dead,
                        ModM,
                        K,
                        Used,
                        Chg
                    );
                false ->
                    xa_air_opt_l_af_btbr_scan(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Blkidx,
                        Ic,
                        Ublk,
                        Fdef,
                        Valtbl,
                        al_put(Dead, al_nth(1, R), true),
                        al_put(ModM, B, al_nth(0, R)),
                        al_nth(2, R),
                        al_nth(3, R),
                        true
                    )
            end
        end
    end.

% local
xa_air_opt_l_af_btbr_iter(Fn, Left) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    case ((Left =< 0) orelse (Nb < 3)) of
        true -> Fn;
        false ->
            Bi = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            Ic = xa_air_opt_l_ic_incnts(Blks, 0, Nb, Bi, #{}),
            Ub = xa_air_opt_l_af_var_ublk(Blks, 0, Nb, #{}),
            Fdef = xa_air_opt_l_af_fdef_blks(Blks, 0, Nb, #{}),
            R = xa_air_opt_l_af_btbr_scan(Blks, 0, Nb, Bi, Ic, Ub, Fdef, Vt, #{}, #{}, 0, #{}, nil),
            case al_null(al_cdr(R)) of
                true -> Fn;
                false ->
                    Nblks = xa_air_opt_l_fd_rebuild(Blks, 0, Nb, al_car(R), nil),
                    Fn1 = xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn_bi(Fn, Nblks, Bi))),
                    xa_air_opt_l_af_btbr_iter(Fn1, al_wrap((Left - 1)))
            end
    end.

%% Match a block's final `br` as `(list scrut-var key-imm arm-ref next-ref cond-name)` for 4A.5, or nil.
% local
xa_air_opt_l_af_eq_br(Blk, B, Fdef, Valtbl, Ublk, SingleInstP) ->
    Insts = xa_air_blk_insts(Blk),
    Ni = al_len(Insts),
    Tm = xa_air_blk_term(Blk),
    Top = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Tm))
    end,
    Ta = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    case (not ((Top =:= "br") andalso
        (xa_list_len(Ta) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(1, Ta)) =:= 'blk-ref') andalso
        (xa_air_v_op_tag(al_nth(2, Ta)) =:= 'blk-ref') andalso
        al_truthy(case al_truthy(SingleInstP) of
            true -> (Ni =:= 1);
            false -> (Ni >= 1)
        end))) of
        true -> nil;
        false ->
            Cn = xa_air_v_op_arg1(al_nth(0, Ta)),
            Ci = case al_truthy(SingleInstP) of
                true -> al_at(Insts, 0);
                false -> maps:get(Cn, Fdef, nil)
            end,
            Cop = case (Ci =:= nil orelse Ci =:= []) of
                true -> "";
                false ->
                    O = xa_air_inst_op(Ci),
                    case is_list(O) of
                        true -> O;
                        false -> al_str(O)
                    end
            end,
            Vi = case ((Cop =:= "l.eq") orelse (Cop =:= "l.ne")) of
                true -> xa_air_opt_l_af_var_imm(xa_air_inst_args(Ci));
                false -> nil
            end,
            case ((Vi =:= nil orelse Vi =:= []) orelse
                (not al_truthy(xa_air_opt_l_af_s60_p(al_cdr(Vi)))) orelse
                (not (al_str(xa_air_v_op_type([var, al_car(Vi)], Valtbl)) =:= "i64")) orelse
                (al_truthy(SingleInstP) andalso
                    al_truthy(begin
                        Ds = xa_air_inst_dsts(Ci),
                        (not ((is_list(Ds) andalso Ds =/= []) andalso
                        al_null(al_cdr(Ds)) andalso
                        (xa_air_v_dst_name(al_car(Ds)) =:= Cn) andalso
                        al_truthy(begin
                            U = maps:get(Cn, Ublk, nil),
                            ((U =:= nil orelse U =:= []) orelse (U =:= B))
                        end)))
                    end))) of
                true -> nil;
                false -> case (Cop =:= "l.eq") of
                    true -> [al_car(Vi), al_cdr(Vi), al_nth(1, Ta), al_nth(2, Ta), Cn];
                    false -> [al_car(Vi), al_cdr(Vi), al_nth(2, Ta), al_nth(1, Ta), Cn]
                end
            end
    end.

%% Walk linear `l.eq` chain from `nid` collecting `(arms-rev chain-ids-map default-ref)`.
% local
xa_air_opt_l_af_eq_walk(Nid, Scrut, Blks, Blkidx, Ic, Fdef, Valtbl, Ublk, Keys, Arms, Cids) ->
    Blk = al_at(Blks, Nid),
    case ((Nid =:= 0) orelse
        maps:is_key(Nid, Cids) orelse
        (not (maps:get(Nid, Ic, nil) =:= 1)) orelse
        (not al_null(xa_air_blk_params(Blk)))) of
        true -> [Arms, Cids, ['blk-ref', xa_air_blk_name(Blk), nil]];
        false ->
            Eb = xa_air_opt_l_af_eq_br(Blk, Nid, Fdef, Valtbl, Ublk, true),
            case ((Eb =:= nil orelse Eb =:= []) orelse
                (not (al_nth(0, Eb) =:= Scrut)) orelse
                maps:is_key(al_nth(1, Eb), Keys) orelse
                (not al_null(al_nth(2, al_nth(2, Eb)))) orelse
                (not al_null(al_nth(2, al_nth(3, Eb))))) of
                true -> [Arms, Cids, ['blk-ref', xa_air_blk_name(Blk), nil]];
                false ->
                    Nref = al_nth(3, Eb),
                    Arms1 = al_cons(al_cons(al_nth(1, Eb), al_nth(2, Eb)), Arms),
                    Cids1 = al_put(Cids, Nid, true),
                    Keys1 = al_put(Keys, al_nth(1, Eb), true),
                    Nxt = maps:get(al_nth(1, Nref), Blkidx, nil),
                    case (Nxt =:= nil orelse Nxt =:= []) of
                        true -> [Arms1, Cids1, Nref];
                        false -> xa_air_opt_l_af_eq_walk(Nxt, Scrut, Blks, Blkidx, Ic, Fdef, Valtbl, Ublk, Keys1, Arms1, Cids1)
                    end
            end
    end.

%% Tail-recursive insertion-sort for `(key . arm-ref)` pairs in ascending `key` order.
% local
xa_air_opt_l_af_ins_arm(Item, Xs, Pref) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_rev_prepend(Pref, [Item]);
        false -> case (al_car(Item) < al_car(al_car(Xs))) of
            true -> xa_rev_prepend(Pref, al_cons(Item, Xs));
            false -> xa_air_opt_l_af_ins_arm(Item, al_cdr(Xs), al_cons(al_car(Xs), Pref))
        end
    end.

xa_air_opt_l_af_sort_arms(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_air_opt_l_af_sort_arms(al_cdr(Xs), xa_air_opt_l_af_ins_arm(al_car(Xs), Acc, nil))
    end.

%% Verify no arm or default target jumps back into any consumed chain block in `cids`.
xa_air_opt_l_af_targets_safe_p(Arms, Dref, Cids, Blkidx) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> Id = maps:get(al_nth(1, Dref), Blkidx, nil),
        ((Id =:= nil orelse Id =:= []) orelse (not maps:is_key(Id, Cids)));
        false -> Id_1 = maps:get(al_nth(1, al_cdr(al_car(Arms))), Blkidx, nil),
        case ((not (Id_1 =:= nil orelse Id_1 =:= [])) andalso maps:is_key(Id_1, Cids)) of
            true -> nil;
            false -> xa_air_opt_l_af_targets_safe_p(al_cdr(Arms), Dref, Cids, Blkidx)
        end
    end.

%% Allocate a fresh block name `_afb_<k>` absent from `blkidx` and `bused`.
% local
xa_air_opt_l_af_fresh_blk(K, Blkidx, Bused) ->
    Nm = ("_afb_" ++ al_str(K)),
    case (maps:is_key(Nm, Blkidx) orelse maps:is_key(Nm, Bused)) of
        true -> xa_air_opt_l_af_fresh_blk(al_wrap((K + 1)), Blkidx, Bused);
        false -> [Nm, al_wrap((K + 1)), al_put(Bused, Nm, true)]
    end.

%% Split list `xs` at index `n` into `(cons prefix suffix)`.
% local
xa_air_opt_l_af_split_n(Xs, N, Acc) ->
    case ((N =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> al_cons(lists:reverse(Acc), Xs);
        false -> xa_air_opt_l_af_split_n(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Tail-recursive worklist builder for balanced binary decision tree over sorted `arms` (`len >= 1`).
%% Each work item is `(list is-root bid bnm sub-arms)`. Returns `(list root-insts root-term new-blks-rev)`.
% local
xa_air_opt_l_af_bt_wl(Wl, Scrut, Dref, Src, Nbid, Vk, Bk, Vt, Blkidx, Vused, Bused, RInsts, RTerm, BlksAcc) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> [RInsts, RTerm, BlksAcc];
        false ->
            It = al_car(Wl),
            Rest = al_cdr(Wl),
            IsRoot = al_nth(0, It),
            Bid = al_nth(1, It),
            Bnm = al_nth(2, It),
            Arms = al_nth(3, It),
            LenA = xa_list_len(Arms),
            case (LenA =:= 1) of
                true -> Fc = xa_air_opt_l_af_fresh("_af_", Vk, Vt, Vused),
                Ic = xa_air_mk_inst(
                    [[al_nth(0, Fc), "b1"]],
                    "l.eq",
                    [[var, Scrut], ['imm-i', al_car(al_car(Arms))]],
                    nil,
                    Src,
                    nil
                ),
                Tm = xa_air_mk_term("br", [[var, al_nth(0, Fc)], al_cdr(al_car(Arms)), Dref], Src, nil),
                case al_truthy(IsRoot) of
                    true ->
                        xa_air_opt_l_af_bt_wl(
                            Rest,
                            Scrut,
                            Dref,
                            Src,
                            Nbid,
                            al_nth(1, Fc),
                            Bk,
                            Vt,
                            Blkidx,
                            al_nth(2, Fc),
                            Bused,
                            [Ic],
                            Tm,
                            BlksAcc
                        );
                    false ->
                        Nb = xa_air_mk_blk(Bid, Bnm, nil, xa_air_list_to_vec([Ic]), Tm, nil),
                        xa_air_opt_l_af_bt_wl(
                            Rest,
                            Scrut,
                            Dref,
                            Src,
                            Nbid,
                            al_nth(1, Fc),
                            Bk,
                            Vt,
                            Blkidx,
                            al_nth(2, Fc),
                            Bused,
                            RInsts,
                            RTerm,
                            al_cons(Nb, BlksAcc)
                        )
                end;
                false -> case (LenA =:= 2) of
                    true -> Rb = xa_air_opt_l_af_fresh_blk(Bk, Blkidx, Bused),
                    Rnm = al_nth(0, Rb),
                    Rid = Nbid,
                    Fc_1 = xa_air_opt_l_af_fresh("_af_", Vk, Vt, Vused),
                    Ic_1 = xa_air_mk_inst(
                        [[al_nth(0, Fc_1), "b1"]],
                        "l.eq",
                        [[var, Scrut], ['imm-i', al_car(al_car(Arms))]],
                        nil,
                        Src,
                        nil
                    ),
                    Tm_1 = xa_air_mk_term(
                        "br",
                        [[var, al_nth(0, Fc_1)], al_cdr(al_car(Arms)), ['blk-ref', Rnm, nil]],
                        Src,
                        nil
                    ),
                    Wl1 = al_cons([nil, Rid, Rnm, al_cdr(Arms)], Rest),
                    case al_truthy(IsRoot) of
                        true ->
                            xa_air_opt_l_af_bt_wl(
                                Wl1,
                                Scrut,
                                Dref,
                                Src,
                                al_wrap((Nbid + 1)),
                                al_nth(1, Fc_1),
                                al_nth(1, Rb),
                                Vt,
                                Blkidx,
                                al_nth(2, Fc_1),
                                al_nth(2, Rb),
                                [Ic_1],
                                Tm_1,
                                BlksAcc
                            );
                        false ->
                            Nb_1 = xa_air_mk_blk(Bid, Bnm, nil, xa_air_list_to_vec([Ic_1]), Tm_1, nil),
                            xa_air_opt_l_af_bt_wl(
                                Wl1,
                                Scrut,
                                Dref,
                                Src,
                                al_wrap((Nbid + 1)),
                                al_nth(1, Fc_1),
                                al_nth(1, Rb),
                                Vt,
                                Blkidx,
                                al_nth(2, Fc_1),
                                al_nth(2, Rb),
                                RInsts,
                                RTerm,
                                al_cons(Nb_1, BlksAcc)
                            )
                    end;
                    false -> Sp = xa_air_opt_l_af_split_n(Arms, al_wrap(al_div(LenA, 2)), nil),
                    LArms = al_car(Sp),
                    RArms = al_cdr(Sp),
                    Piv = al_car(al_car(RArms)),
                    Lb = xa_air_opt_l_af_fresh_blk(Bk, Blkidx, Bused),
                    Rb_1 = xa_air_opt_l_af_fresh_blk(al_nth(1, Lb), Blkidx, al_nth(2, Lb)),
                    Lnm = al_nth(0, Lb),
                    Rnm_1 = al_nth(0, Rb_1),
                    Lid = Nbid,
                    Rid_1 = al_wrap((Nbid + 1)),
                    Fc_2 = xa_air_opt_l_af_fresh("_af_", Vk, Vt, Vused),
                    Ic_2 = xa_air_mk_inst([[al_nth(0, Fc_2), "b1"]], "l.lt", [[var, Scrut], ['imm-i', Piv]], nil, Src, nil),
                    Tm_2 = xa_air_mk_term(
                        "br",
                        [[var, al_nth(0, Fc_2)], ['blk-ref', Lnm, nil], ['blk-ref', Rnm_1, nil]],
                        Src,
                        nil
                    ),
                    Wl1_1 = [[nil, Lid, Lnm, LArms] | al_cons([nil, Rid_1, Rnm_1, RArms], Rest)],
                    case al_truthy(IsRoot) of
                        true ->
                            xa_air_opt_l_af_bt_wl(
                                Wl1_1,
                                Scrut,
                                Dref,
                                Src,
                                al_wrap((Nbid + 2)),
                                al_nth(1, Fc_2),
                                al_nth(1, Rb_1),
                                Vt,
                                Blkidx,
                                al_nth(2, Fc_2),
                                al_nth(2, Rb_1),
                                [Ic_2],
                                Tm_2,
                                BlksAcc
                            );
                        false ->
                            Nb_2 = xa_air_mk_blk(Bid, Bnm, nil, xa_air_list_to_vec([Ic_2]), Tm_2, nil),
                            xa_air_opt_l_af_bt_wl(
                                Wl1_1,
                                Scrut,
                                Dref,
                                Src,
                                al_wrap((Nbid + 2)),
                                al_nth(1, Fc_2),
                                al_nth(1, Rb_1),
                                Vt,
                                Blkidx,
                                al_nth(2, Fc_2),
                                al_nth(2, Rb_1),
                                RInsts,
                                RTerm,
                                al_cons(Nb_2, BlksAcc)
                            )
                    end
                end
            end
    end.

%% Try 4A.5 balanced binary search tree conversion on linear `>= 5`-arm `l.eq` chain rooted at `b`.
% local
xa_air_opt_l_af_bsearch_scan(Blks, B, Nb, Blkidx, Ic, Fdef, Vt, Ublk) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, B),
            Eb = xa_air_opt_l_af_eq_br(Blk, B, Fdef, Vt, Ublk, nil),
            case ((Eb =:= nil orelse Eb =:= []) orelse
                (not al_null(al_nth(2, al_nth(2, Eb)))) orelse
                (not al_null(al_nth(2, al_nth(3, Eb))))) of
                true -> xa_air_opt_l_af_bsearch_scan(Blks, al_wrap((B + 1)), Nb, Blkidx, Ic, Fdef, Vt, Ublk);
                false ->
                    Nid = maps:get(al_nth(1, al_nth(3, Eb)), Blkidx, nil),
                    case (Nid =:= nil orelse Nid =:= []) of
                        true -> xa_air_opt_l_af_bsearch_scan(Blks, al_wrap((B + 1)), Nb, Blkidx, Ic, Fdef, Vt, Ublk);
                        false ->
                            Wk = xa_air_opt_l_af_eq_walk(
                                Nid,
                                al_nth(0, Eb),
                                Blks,
                                Blkidx,
                                Ic,
                                Fdef,
                                Vt,
                                Ublk,
                                al_put(#{}, al_nth(1, Eb), true),
                                [al_cons(al_nth(1, Eb), al_nth(2, Eb))],
                                al_put(#{}, B, true)
                            ),
                            Arms = al_nth(0, Wk),
                            Cids = al_nth(1, Wk),
                            Dref = al_nth(2, Wk),
                            case ((xa_list_len(Arms) >= 5) andalso
                                al_truthy(xa_air_opt_l_af_targets_safe_p(Arms, Dref, Cids, Blkidx))) of
                                true -> [B, al_nth(0, Eb), xa_air_opt_l_af_sort_arms(Arms, nil), Dref];
                                false -> xa_air_opt_l_af_bsearch_scan(Blks, al_wrap((B + 1)), Nb, Blkidx, Ic, Fdef, Vt, Ublk)
                            end
                    end
            end
    end.

% local
xa_air_opt_l_af_bsearch_fn(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    case (Nb < 6) of
        true -> Fn;
        false ->
            Bi = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            Ic = xa_air_opt_l_ic_incnts(Blks, 0, Nb, Bi, #{}),
            Fdef = xa_air_opt_l_af_fdef_blks(Blks, 0, Nb, #{}),
            Ub = xa_air_opt_l_af_var_ublk(Blks, 0, Nb, #{}),
            Hit = xa_air_opt_l_af_bsearch_scan(Blks, 0, Nb, Bi, Ic, Fdef, Vt, Ub),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Fn;
                false ->
                    B0 = al_nth(0, Hit),
                    Blk = al_at(Blks, B0),
                    Bt = xa_air_opt_l_af_bt_wl(
                        [[true, B0, xa_air_blk_name(Blk), al_nth(2, Hit)]],
                        al_nth(1, Hit),
                        al_nth(3, Hit),
                        xa_air_term_src(xa_air_blk_term(Blk)),
                        Nb,
                        0,
                        0,
                        Vt,
                        Bi,
                        #{},
                        #{},
                        nil,
                        nil,
                        nil
                    ),
                    Bi0 = xa_air_blk_insts(Blk),
                    Ni0 = xa_air_list_to_vec(xa_append_fast(lists:reverse(xa_air_opt_l_ic_push_vec(Bi0, 0, al_len(Bi0), nil)), al_nth(0, Bt))),
                    Nblk0 = xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        Ni0,
                        al_nth(1, Bt),
                        xa_air_blk_attrs(Blk)
                    ),
                    Base = xa_air_opt_l_fd_rebuild(Blks, 0, Nb, al_put(#{}, B0, Nblk0), nil),
                    AllB = xa_air_list_to_vec(
                        xa_append_fast(
                            lists:reverse(xa_air_opt_l_ic_push_vec(Base, 0, al_len(Base), nil)),
                            lists:reverse(al_nth(2, Bt))
                        )
                    ),
                    xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn(Fn, AllB)))
            end
    end.

%% Sink single-use `br` comparison `cn` to the end of `blk` past pure intervening instructions (restores cmp+jcc fusion).
% local
xa_air_opt_l_af_sink_brcmp_blk(Blk) ->
    Insts = xa_air_blk_insts(Blk),
    Ni = al_len(Insts),
    Tm = xa_air_blk_term(Blk),
    Top = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Tm))
    end,
    Ta = case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm)
    end,
    case (not ((Ni >= 2) andalso
        (Top =:= "br") andalso
        (xa_list_len(Ta) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(0, Ta)) =:= var))) of
        true -> nil;
        false ->
            Cn = xa_air_v_op_arg1(al_nth(0, Ta)),
            LastI = al_at(Insts, al_wrap((Ni - 1))),
            Lds = xa_air_inst_dsts(LastI),
            case ((is_list(Lds) andalso Lds =/= []) andalso
                al_null(al_cdr(Lds)) andalso
                (xa_air_v_dst_name(al_car(Lds)) =:= Cn)) of
                true -> nil;
                false ->
                    Ci = xa_air_opt_l_af_find_cmp_idx(Insts, 0, al_wrap((Ni - 1)), Cn),
                    case ((Ci < 0) orelse
                        (not al_truthy(xa_air_opt_l_af_tail_pure_no_use_p(Insts, al_wrap((Ci + 1)), Ni, Cn)))) of
                        true -> nil;
                        false ->
                            Cins = al_at(Insts, Ci),
                            Pre = xa_air_opt_l_ic_push_vec(Insts, 0, Ci, nil),
                            Mid = xa_air_opt_l_ic_push_vec(Insts, al_wrap((Ci + 1)), Ni, Pre),
                            Nvec = xa_air_list_to_vec(lists:reverse(al_cons(Cins, Mid))),
                            xa_air_mk_blk(
                                xa_air_blk_id(Blk),
                                xa_air_blk_name(Blk),
                                xa_air_blk_params(Blk),
                                Nvec,
                                Tm,
                                xa_air_blk_attrs(Blk)
                            )
                    end
            end
    end.

% local
xa_air_opt_l_af_find_cmp_idx(Insts, I, Lim, Cn) ->
    case (I >= Lim) of
        true -> -1;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_air_v_dst_name(al_car(Ds)) =:= Cn) andalso
                al_truthy(xa_air_opt_l_cmp_op_p(al_str(xa_air_inst_op(Ins))))) of
                true -> I;
                false -> xa_air_opt_l_af_find_cmp_idx(Insts, al_wrap((I + 1)), Lim, Cn)
            end
    end.

% local
xa_air_opt_l_af_tail_pure_no_use_p(Insts, I, N, Cn) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            case (al_truthy(xa_air_opt_l_ic_op_ok_p(Op)) andalso
                (not al_truthy(xa_air_uiv_ops_mention_p(xa_air_inst_args(Ins), Cn, "__none__")))) of
                true -> xa_air_opt_l_af_tail_pure_no_use_p(Insts, al_wrap((I + 1)), N, Cn);
                false -> nil
            end
    end.

% local
xa_air_opt_l_af_sink_blks(Blks, B, Nb, Acc, Chg) ->
    case (B >= Nb) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), Chg);
        false ->
            Blk = al_at(Blks, B),
            Nb1 = xa_air_opt_l_af_sink_brcmp_blk(Blk),
            xa_air_opt_l_af_sink_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                al_cons(case (Nb1 =:= nil orelse Nb1 =:= []) of
                    true -> Blk;
                    false -> Nb1
                end, Acc),
                case Chg of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not (Nb1 =:= nil orelse Nb1 =:= []))
                end
            )
    end.

%% Public AIR-L pass: algebraic folds (OR-mask merge, shifted bit-test, bool select + sign-bit OR,
%% two-const `l.*.ovf`, `sext i32` + `l.shl 3` cancellation, disjoint bit-test & signed-range branch fusion,
%% balanced binary search for dense `l.eq` chains, and branch-compare sinking).
xa_air_opt_l_alg_fold_fn(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    case ((not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "loop-opt"))) orelse
        (Nb =< 0) orelse
        al_truthy(xa_air_opt_has_handler_p(Blks, 0, Nb)) orelse
        al_truthy(xa_air_opt_l_ic_has_hcase_p(Blks, 0, Nb))) of
        true -> Fn;
        false ->
            Fdef = xa_air_opt_l_af_fdef_blks(Blks, 0, Nb, #{}),
            Vt = xa_air_fn_valtbl(Fn),
            R1 = xa_air_opt_l_af_inst_blks(Blks, 0, Nb, Fdef, Vt, 0, #{}, nil, nil),
            Fn1 = case al_truthy(al_nth(1, R1)) of
                true -> xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(Fn, al_nth(0, R1), xa_air_fn_blkidx(Fn)));
                false -> Fn
            end,
            Fn2 = xa_air_opt_l_af_btbr_iter(Fn1, 4),
            Fn3 = xa_air_opt_l_af_bsearch_fn(Fn2),
            Fn4 = case ((Fn1 =:= Fn) andalso (Fn2 =:= Fn1) andalso (Fn3 =:= Fn2)) of
                true -> Fn;
                false -> xa_air_opt_l_fn_core(Fn3)
            end,
            B4 = xa_air_fn_blocks(Fn4),
            Sr = xa_air_opt_l_af_sink_blks(B4, 0, al_len(B4), nil, nil),
            case al_truthy(al_cdr(Sr)) of
                true -> xa_air_opt_rebuild_fn_bi(Fn4, al_car(Sr), xa_air_fn_blkidx(Fn4));
                false -> Fn4
            end
    end.

%% Rewrite the cloned `l.eq`/`l.ne` loop guard instruction `cn` to `l.uge`/`l.ult` with IV `xn` on the left.
% local
% -spec xa_air_opt_loop_eq2u_insts(any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_loop_eq2u_insts(Insts, I, N, Cn, Xn, Eop, Nop, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            D0 = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Op = case (D0 =:= Cn) of
                true -> xa_air_opt_licm_opstr(xa_air_inst_op(Ins));
                false -> nil
            end,
            As = case (Op =:= Eop) of
                true -> xa_air_inst_args(Ins);
                false -> nil
            end,
            Nins = case ((xa_list_len(As) =:= 2) andalso
                al_truthy(xa_air_opt_licm_var_p(al_nth(0, As))) andalso
                (al_nth(1, al_nth(0, As)) =:= Xn)) of
                true -> xa_air_mk_inst(Ds, Nop, As, xa_air_inst_facts(Ins), xa_air_inst_src(Ins), nil);
                false -> case ((xa_list_len(As) =:= 2) andalso
                    al_truthy(xa_air_opt_licm_var_p(al_nth(1, As))) andalso
                    (al_nth(1, al_nth(1, As)) =:= Xn)) of
                    true -> xa_air_mk_inst(
                        Ds,
                        Nop,
                        [al_nth(1, As), al_nth(0, As)],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        nil
                    );
                    false -> Ins
                end
            end,
            xa_air_opt_loop_eq2u_insts(Insts, al_wrap((I + 1)), N, Cn, Xn, Eop, Nop, al_cons(Nins, Acc))
    end.

%% Walk fast-clone blocks `blks` to rewrite guard block `gbn`'s `l.eq`/`l.ne` guard to `l.uge`/`l.ult`.
% local
xa_air_opt_loop_eq2u_blks(Blks, Gbn, Cn, Xn, Eop, Nop, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Blks),
            B1 = case (xa_air_blk_name(B) =:= Gbn) of
                true ->
                    Is = xa_air_blk_insts(B),
                    xa_air_mk_blk(
                        xa_air_blk_id(B),
                        xa_air_blk_name(B),
                        xa_air_blk_params(B),
                        xa_air_opt_loop_eq2u_insts(Is, 0, al_len(Is), Cn, Xn, Eop, Nop, nil),
                        xa_air_blk_term(B),
                        xa_air_blk_attrs(B)
                    );
                false -> B
            end,
            xa_air_opt_loop_eq2u_blks(al_cdr(Blks), Gbn, Cn, Xn, Eop, Nop, al_cons(B1, Acc))
    end.

%% Rewrite the cloned `l.eq`/`l.ne` loop guard in `cblks` to `l.uge`/`l.ult` once the BCE dispatch proved
%% `0 <= b0 < lim`, `lim + c > lim`, and `(lim - b0) & (c - 1) = 0`, exposing `0 <=u iv <u lim` to AIR-L/MIR CT checks.
xa_air_opt_loop_eq_to_u(Cblks, Lp, Iv, Dk, Fx, Blocks, Bmap, Vmap) ->
    Gbn = case (al_truthy(al_at(Iv, 15)) andalso al_null(al_at(Iv, 13)) andalso (al_at(Iv, 14) =:= 0)) of
        true -> maps:get(xa_air_blk_name(al_at(Blocks, al_at(Iv, 12))), Bmap, nil);
        false -> nil
    end,
    Cv = case (Gbn =:= nil orelse Gbn =:= []) of
        true -> nil;
        false -> maps:get(al_at(Iv, 10), Vmap, nil)
    end,
    Cn = case al_truthy(xa_air_opt_licm_var_p(Cv)) of
        true -> al_nth(1, Cv);
        false -> nil
    end,
    X = al_at(Iv, 3),
    Xn = case ((not (Cn =:= nil orelse Cn =:= [])) andalso al_truthy(xa_air_opt_licm_var_p(X))) of
        true ->
            Rx = maps:get(al_nth(1, X), Vmap, nil),
            case al_truthy(xa_air_opt_licm_var_p(Rx)) of
                true -> al_nth(1, Rx);
                false -> al_nth(1, X)
            end;
        false -> nil
    end,
    case (Xn =:= nil orelse Xn =:= []) of
        true -> Cblks;
        false ->
            Inv = al_at(Iv, 11),
            xa_air_opt_loop_eq2u_blks(
                Cblks,
                Gbn,
                Cn,
                Xn,
                case al_truthy(Inv) of
                    true -> "l.eq";
                    false -> "l.ne"
                end,
                case al_truthy(Inv) of
                    true -> "l.uge";
                    false -> "l.ult"
                end,
                nil
            )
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

