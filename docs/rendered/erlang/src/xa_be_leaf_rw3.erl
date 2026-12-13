% [Alien pure view (erlang) | 93 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_leaf_rw_av/3, xa_be_leaf_rw_r3_cold_call/2, xa_be_leaf_rw_r3_match/2, xa_be_leaf_rw_r3_match_load/7, xa_be_leaf_rw_ffok_x/3, xa_be_leaf_rw_fits_i64_w/3, xa_be_leaf_rw_load_addr/2, xa_be_leaf_rw_zkey/4, xa_be_leaf_rw_zkey_f/5, xa_be_leaf_rw_addr_safe_p/6, xa_be_leaf_rw_r3_safe_p/3, xa_be_leaf_rw_sum_guard_p/6, xa_be_leaf_rw_sum_guard_ns/7, xa_be_leaf_rw_sum_guard_is/7, xa_be_leaf_rw_r3_closure/6, xa_be_leaf_rw_r3_closure_t/7, xa_be_leaf_rw_r3/2, xa_be_leaf_rw_rp_all/3, xa_be_leaf_rw_fold_guards/2, xa_be_leaf_rw_r3_apply/5, xa_be_leaf_rw_r3_chain/3, xa_be_leaf_rw_r3w_cold_call/2, xa_be_leaf_rw_r3w_jmp_p/2, xa_be_leaf_rw_store_addr/2, xa_be_leaf_rw_r3w_only_store/2, xa_be_leaf_rw_r3w_raw/5, xa_be_leaf_rw_r3w_split/4, xa_be_leaf_rw_r3w_match/3, xa_be_leaf_rw_r3w_i64/5, xa_be_leaf_rw_r3w_u64be/6, xa_be_leaf_rw_r3w_tag_br/3, xa_be_leaf_rw_r3w_pre_p/2, xa_be_leaf_rw_r3w/2, xa_be_leaf_rw_r5/2, xa_be_leaf_rw_r5u/2, xa_be_leaf_rw_bool_const/2, xa_be_leaf_rw_vb_op/2, xa_be_leaf_rw_r7/2, xa_be_leaf_rw_r7b_op/3, xa_be_leaf_rw_r7b_grow/2, xa_be_leaf_rw_r7b_grow_ns/3, xa_be_leaf_rw_r7b_grow_is/3, xa_be_leaf_rw_r7b_grow_ps/5, xa_be_leaf_rw_r7b_args_ok_p/4, xa_be_leaf_rw_r7b_prune/2, xa_be_leaf_rw_r7b_keep/4, xa_be_leaf_rw_r7b_prod_ok_p/3, xa_be_leaf_rw_r7b_uses_ok_p/4, xa_be_leaf_rw_r7b_words/3, xa_be_leaf_rw_r7b_words_v/3, xa_be_leaf_rw_r7b_edges/3, xa_be_leaf_rw_r7b_eops/4, xa_be_leaf_rw_r7b_eargs/5, xa_be_leaf_rw_r7b_retype/3, xa_be_leaf_rw_r7b/1, xa_be_leaf_rw_uniform_ret/1, xa_be_leaf_rw_ty/2, xa_be_leaf_rw_ret_class/4, xa_be_leaf_rw_r6_plan/2, xa_be_leaf_rw_r6_fx/3, xa_be_leaf_rw_s_in_p/3, xa_be_leaf_rw_r6_raw/3, xa_be_leaf_rw_freshes/3, xa_be_leaf_rw_mk/4, xa_be_leaf_rw_chk_insts/5, xa_be_leaf_rw_r6/2, xa_be_leaf_rw_r6_apply/5, xa_be_leaf_rw_r6_chk/5, xa_be_leaf_rw_conv_add/2, xa_be_leaf_rw_ret_blks/2, xa_be_leaf_rw_ret_blks_acc/3, xa_be_leaf_rw_ret_ty_ok_p/3, xa_be_leaf_rw_r6_final/1, xa_be_leaf_rw_all_conv_p/4, xa_be_leaf_rw_attrs_rm/2, xa_be_leaf_rw_attrs_rm_acc/3, xa_be_leaf_rw_swap_cmp/1, xa_be_leaf_rw_w2_slot/2, xa_be_leaf_rw_w2_cmp/1, xa_be_leaf_rw_w2/4, xa_be_leaf_rw_w2_ns/5, xa_be_leaf_rw_w2_at/5, xa_be_leaf_rw_w2_index/2, xa_be_leaf_rw_w2i_ns/5, xa_be_leaf_rw_w2_wm/5, xa_be_leaf_rw_w2i_hit/5, xa_be_leaf_rw_w2_sole_wm/5, xa_be_leaf_rw_w2i_collect/6, xa_be_leaf_rw_div_wit_wm/5, xa_be_leaf_rw_div_wit/4, xa_be_leaf_rw_alias_src/3, xa_be_leaf_rw_single_src/3, xa_be_leaf_rw_r9/2]).

%% Analysis AV of operand o at the block defining-or-using name bn (via the current ref analysis an).
xa_be_leaf_rw_av(An, Bn, O) ->
    Bi = xa_be_leaf_iv_bidx(An, Bn),
    case (Bi =:= nil orelse Bi =:= []) of
        true -> xa_be_leaf_iv_top();
        false -> xa_be_leaf_iv_at(An, Bi, O)
    end.

%% Cold reread instruction of an R3 cold block `cb`: either `((call.rt ...))` or `((= c (h.const (i k))) (call.rt ... c))`
%% where the cold-sunk pure fixnum offset constant `c` is used solely as the call's offset operand.
xa_be_leaf_rw_r3_cold_call(Ref, Cb) ->
    Ci = case (al_truthy(Cb) andalso al_truthy(xa_be_leaf_rw_cold_p(Cb))) of
        true -> xa_be_leaf_rb_insts(Cb);
        false -> nil
    end,
    case ((is_list(Ci) andalso Ci =/= []) andalso
        al_null(al_cdr(Ci)) andalso
        (xa_list_len(xa_air_inst_args(al_car(Ci))) =:= 3)) of
        true -> al_car(Ci);
        false -> case ((is_list(Ci) andalso Ci =/= []) andalso
            al_pairp(al_cdr(Ci)) andalso
            al_null(al_cdr(al_cdr(Ci)))) of
            true -> C0 = al_car(Ci),
            Call = al_nth(1, Ci),
            Ds = xa_air_inst_dsts(C0),
            Cn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            A0 = case (xa_be_leaf_rw_op(C0) =:= "h.const") of
                true -> xa_be_leaf_rw_arg(C0, 0);
                false -> nil
            end,
            case (al_truthy(Cn) andalso
                (xa_list_len(xa_air_inst_args(C0)) =:= 1) andalso
                (is_list(A0) andalso A0 =/= []) andalso
                (al_car(A0) =:= 'imm-i') andalso
                is_number(al_nth(1, A0)) andalso
                al_truthy(xa_be_leaf_iv_fix_p(al_nth(1, A0))) andalso
                (xa_list_len(xa_air_inst_args(Call)) =:= 3) andalso
                al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Call, 2), Cn)) andalso
                (xa_be_leaf_rw_nuses(Ref, Cn) =:= 1)) of
                true -> Call;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Match the R3 transaction at join block jn: `(L O C sym w ld lb fits-names pv offv)` or nil.
xa_be_leaf_rw_r3_match(Ref, Jn) ->
    Jb = xa_be_leaf_rw_blk(Ref, Jn),
    Rs = case al_truthy(Jb) of
        true -> xa_be_leaf_rw_refs_to(Ref, Jn);
        false -> nil
    end,
    Two = case al_truthy(Jb) of
        true ->
            ((xa_list_len(xa_be_leaf_rb_params(Jb)) =:= 1) andalso (xa_list_len(Rs) =:= 2));
        false -> nil
    end,
    C1 = case al_truthy(Two) of
        true -> xa_be_leaf_rw_blk(Ref, al_nth(0, al_car(Rs)));
        false -> nil
    end,
    ColdFirst = case al_truthy(C1) of true -> xa_be_leaf_rw_cold_p(C1); false -> nil end,
    Cn = case al_truthy(Two) of
        true ->
            al_nth(0, case al_truthy(ColdFirst) of
    true -> al_car(Rs);
    false -> al_nth(1, Rs)
end);
        false -> nil
    end,
    On = case al_truthy(Two) of
        true ->
            al_nth(0, case al_truthy(ColdFirst) of
    true -> al_nth(1, Rs);
    false -> al_car(Rs)
end);
        false -> nil
    end,
    Cb = case al_truthy(Cn) of
        true -> xa_be_leaf_rw_blk(Ref, Cn);
        false -> nil
    end,
    Call = xa_be_leaf_rw_r3_cold_call(Ref, Cb),
    Sym = case al_truthy(Call) of
        true -> xa_be_leaf_rw_rt_sym(Call);
        false -> ""
    end,
    Crs = case al_truthy(Cn) of
        true -> xa_be_leaf_rw_refs_to(Ref, Cn);
        false -> nil
    end,
    Ln = case ((is_list(Crs) andalso Crs =/= []) andalso
        al_null(al_cdr(Crs)) andalso
        (al_nth(1, al_car(Crs)) =:= 2)) of
        true -> al_nth(0, al_car(Crs));
        false -> nil
    end,
    case (al_truthy(Ln) andalso
        al_truthy(Call) andalso
        ((Sym =:= "rt_ffi_read_i64") orelse (Sym =:= "rt_ffi_read_u64_be")) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, On, Ln, 1)) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Cn, Ln, 2)) andalso
        (xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(Cb), xa_be_leaf_rw_d0(Call)) =:= Jn)) of
        true -> xa_be_leaf_rw_r3_match_load(Ref, Jn, Ln, On, Cn, Sym, Call);
        false -> nil
    end.

%% Match the load block ln, the exact pure `ffok_` arm on, the fits test and the load/address/endian flow.
xa_be_leaf_rw_r3_match_load(Ref, Jn, Ln, On, Cn, Sym, Call) ->
    SignedP = (Sym =:= "rt_ffi_read_i64"),
    Lb = xa_be_leaf_rw_blk(Ref, Ln),
    Lta = xa_air_term_args(xa_be_leaf_rb_term(Lb)),
    Fits = case (xa_be_leaf_rw_top(Lb) =:= "br") of
        true -> xa_be_leaf_rw_vname(al_car(Lta));
        false -> nil
    end,
    Fi = case al_truthy(Fits) of
        true -> xa_be_leaf_rw_dinst(Ref, Fits);
        false -> nil
    end,
    Ob = xa_be_leaf_rw_blk(Ref, On),
    Oi = xa_be_leaf_rb_insts(Ob),
    X = xa_be_leaf_rw_ffok_x(Ref, Oi, SignedP),
    W = case (Fi =:= nil orelse Fi =:= []) of
        true -> nil;
        false -> case al_truthy(SignedP) of
            true -> xa_be_leaf_rw_fits_i64_w(Ref, Fi, al_car(Oi));
            false -> case ((xa_be_leaf_rw_op(Fi) =:= "l.ult") andalso
                al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Fi, 1), 1152921504606846976))) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Fi, 0));
                false -> nil
            end
        end
    end,
    Ld = case (W =:= nil orelse W =:= []) of
        true -> nil;
        false -> case al_truthy(SignedP) of
            true -> W;
            false -> Bs = xa_be_leaf_rw_dop(Ref, W, "l.bswap"),
            case al_truthy(Bs) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Bs, 0));
                false -> nil
            end
        end
    end,
    U64ArmOk = case SignedP of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(X) of
                true ->
                    xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_car(Oi), 0), W);
                false -> nil
            end
    end,
    case (al_truthy(X) andalso
        al_truthy(W) andalso
        al_truthy(Ld) andalso
        al_truthy(U64ArmOk) andalso
        al_truthy(xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(Ob), X)) andalso
        (xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(Ob), X) =:= Jn) andalso
        al_null(al_nth(2, al_nth(1, Lta))) andalso
        al_null(al_nth(2, al_nth(2, Lta)))) of
        true -> [Ln, On, Cn, Sym, W, Ld, Fits, xa_be_leaf_rw_arg(Call, 1), xa_be_leaf_rw_arg(Call, 2)];
        false -> nil
    end.

%% The `ffok_` arm body is EXACTLY `(= x (l.fix.word h))` (i64) or `(= h' (l.shl w 3)) (= x (l.fix.word h'))` (u64-be);
%% returns x or nil (the `tag0` attribute is never trusted).
xa_be_leaf_rw_ffok_x(Ref, Oi, SignedP) ->
    case (al_truthy(SignedP) andalso
        (is_list(Oi) andalso Oi =/= []) andalso
        al_null(al_cdr(Oi)) andalso
        (xa_be_leaf_rw_op(al_car(Oi)) =:= "l.fix.word")) of
        true -> xa_be_leaf_rw_d0(al_car(Oi));
        false -> case ((not al_truthy(SignedP)) andalso
            (is_list(Oi) andalso Oi =/= []) andalso
            al_pairp(al_cdr(Oi)) andalso
            al_null(al_cdr(al_cdr(Oi))) andalso
            (xa_be_leaf_rw_op(al_car(Oi)) =:= "l.shl") andalso
            al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_car(Oi), 1), 3)) andalso
            (xa_be_leaf_rw_op(al_nth(1, Oi)) =:= "l.fix.word") andalso
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_nth(1, Oi), 0), xa_be_leaf_rw_d0(al_car(Oi))))) of
            true -> xa_be_leaf_rw_d0(al_nth(1, Oi));
            false -> nil
        end
    end.

%% `rt_ffi_read_i64` fits test `(l.eq (l.sar h 3) w)` with `h = (l.shl w 3)` that the `ffok_` fix.word boxes; returns w.
xa_be_leaf_rw_fits_i64_w(Ref, Fi, Fx) ->
    S = case (xa_be_leaf_rw_op(Fi) =:= "l.eq") of
        true -> xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Fi, 0)), "l.sar");
        false -> nil
    end,
    H = case (al_truthy(S) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(S, 1), 3))) of
        true -> xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(S, 0)), "l.shl");
        false -> nil
    end,
    W = case (al_truthy(H) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(H, 1), 3))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(H, 0));
        false -> nil
    end,
    case (al_truthy(W) andalso
        al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Fi, 1), W)) andalso
        al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Fx, 0), xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(S, 0))))) of
        true -> W;
        false -> nil
    end.

%% Address flow of load ld: `(base-word offset-word-or-nil disp-n)` for `(l.load i64 ptr d)` / `(l.loadx i64 ptr off 1 0)`
%% with `ptr = (l.i64.to.ptr (l.shr wp 3))` carrying `("cap" "ffi")`, or nil.
xa_be_leaf_rw_load_addr(Ref, Ld) ->
    Li = xa_be_leaf_rw_dinst(Ref, Ld),
    Op = case al_truthy(Li) of
        true -> xa_be_leaf_rw_op(Li);
        false -> ""
    end,
    Pi = case (al_truthy(Li) andalso
        al_truthy(xa_be_leaf_op_ty_p(xa_be_leaf_rw_arg(Li, 0), "i64")) andalso
        (xa_be_leaf_rw_dty(Li) =:= "i64")) of
        true -> xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Li, 1)), "l.i64.to.ptr");
        false -> nil
    end,
    Cap = case al_truthy(Pi) of
        true -> xa_air_v_get_attr(xa_air_inst_attrs(Pi), "cap");
        false -> nil
    end,
    Bi = case (al_truthy(Pi) andalso al_truthy(Cap) andalso (al_str(al_cdr(Cap)) =:= "ffi")) of
        true -> xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Pi, 0)), "l.shr");
        false -> nil
    end,
    Wp = case (al_truthy(Bi) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Bi, 1), 3))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Bi, 0));
        false -> nil
    end,
    case (Wp =:= nil orelse Wp =:= []) of
        true -> nil;
        false -> case ((Op =:= "l.load") andalso
            (xa_list_len(xa_air_inst_args(Li)) =:= 3) andalso
            al_pairp(xa_be_leaf_rw_arg(Li, 2)) andalso
            (al_car(xa_be_leaf_rw_arg(Li, 2)) =:= 'imm-i')) of
            true -> [Wp, nil, al_nth(1, xa_be_leaf_rw_arg(Li, 2))];
            false -> case ((Op =:= "l.loadx") andalso
                (xa_list_len(xa_air_inst_args(Li)) =:= 5) andalso
                al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Li, 3), 1)) andalso
                al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Li, 4), 0))) of
                true -> Oi = xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Li, 2)), "l.sar"),
                case (al_truthy(Oi) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Oi, 1), 3))) of
                    true -> [Wp, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Oi, 0)), nil];
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Proven-Z congruence key for R3/R3w address matching: unwraps `(l.fix.word w)` strictly when `Z(w)` holds at `lbn`.
xa_be_leaf_rw_zkey(Cfg, An, Lbn, Nm) ->
    xa_be_leaf_rw_zkey_f(Cfg, An, Lbn, Nm, 16).

xa_be_leaf_rw_zkey_f(Cfg, An, Lbn, Nm, Fuel) ->
    K = xa_be_leaf_iv_ckey(Cfg, Nm),
    Ins = case (Fuel > 0) of
        true -> xa_be_leaf_iv_def(Cfg, K);
        false -> nil
    end,
    W = case (al_truthy(Ins) andalso (al_str(xa_air_inst_op(Ins)) =:= "l.fix.word")) of
        true -> xa_be_leaf_iv_a0var(Ins);
        false -> nil
    end,
    case (al_truthy(W) andalso al_truthy(xa_be_leaf_iv_z(xa_be_leaf_rw_av(An, Lbn, [var, W])))) of
        true -> xa_be_leaf_rw_zkey_f(Cfg, An, Lbn, W, al_wrap((Fuel - 1)));
        false -> K
    end.

%% Nontrapping address proof (N1)-(N3) at block lbn for address tuple `(wp wo disp)` against cold call `(pv ov)`:
%% tag-0 base and offset words, base `lo >= 8`, and exact sum in `[8, 2^63 - 8]` or a dominating positive `l.add`.
xa_be_leaf_rw_addr_safe_p(Ref, An, Lbn, Ad, Pv, Ov) ->
    Cfg = maps:get("cfg", An, nil),
    Pvn = xa_be_leaf_rw_vname(Pv),
    Ovn = xa_be_leaf_rw_vname(Ov),
    Oc = case al_truthy(Ovn) of
        true -> xa_be_leaf_rw_dop(Ref, Ovn, "h.const");
        false -> nil
    end,
    Cn = case (al_truthy(Oc) andalso
        al_pairp(xa_be_leaf_rw_arg(Oc, 0)) andalso
        (al_car(xa_be_leaf_rw_arg(Oc, 0)) =:= 'imm-i')) of
        true -> al_nth(1, xa_be_leaf_rw_arg(Oc, 0));
        false -> nil
    end,
    AddrOk = case al_truthy(Ad) of
        true ->
            case al_truthy(Pvn) of
                true ->
                    case al_truthy(Ovn) of
                        true ->
                            case (xa_be_leaf_rw_zkey(Cfg, An, Lbn, al_nth(0, Ad)) =:= xa_be_leaf_rw_zkey(Cfg, An, Lbn, Pvn)) of
                                true ->
                                    case al_null(al_nth(1, Ad)) of
                                        true ->
                                            case al_truthy(Cn) of
                                                true ->
                                                    case al_truthy(xa_be_leaf_iv_fix_p(Cn)) of true -> (Cn == al_nth(2, Ad)); false -> nil end;
                                                false -> nil
                                            end;
                                        false -> (xa_be_leaf_rw_zkey(Cfg, An, Lbn, al_nth(1, Ad)) =:= xa_be_leaf_rw_zkey(Cfg, An, Lbn, Ovn))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Awp = case al_truthy(AddrOk) of
        true -> xa_be_leaf_rw_av(An, Lbn, [var, al_nth(0, Ad)]);
        false -> nil
    end,
    Awo = case (not al_truthy(AddrOk)) of
        true -> nil;
        false -> case al_null(al_nth(1, Ad)) of
            true -> xa_be_leaf_iv_const((8 * Cn));
            false -> xa_be_leaf_rw_av(An, Lbn, [var, al_nth(1, Ad)])
        end
    end,
    case al_truthy(AddrOk) of
        true ->
            case al_truthy(xa_be_leaf_iv_z(Awp)) of
                true ->
                    case al_truthy(xa_be_leaf_iv_z(Awo)) of
                        true ->
                            case (xa_be_leaf_iv_lo(Awp) >= 8) of
                                true ->
                                    case (((xa_be_leaf_iv_lo(Awp) + xa_be_leaf_iv_lo(Awo)) >= 8) andalso
                                        ((xa_be_leaf_iv_hi(Awp) + xa_be_leaf_iv_hi(Awo)) =< (xa_be_leaf_iv_p63() - 8))) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xa_be_leaf_rw_sum_guard_p(
                                                Ref,
                                                An,
                                                Lbn,
                                                al_nth(0, Ad),
                                                al_nth(1, Ad),
                                                case al_null(al_nth(1, Ad)) of
                                                    true -> (8 * Cn);
                                                    false -> nil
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
    end.

%% Nontrapping-read proof (N1)-(N3) at the load block (N0 is Invariant I1).
xa_be_leaf_rw_r3_safe_p(Ref, An, M) ->
    Ld = al_nth(5, M),
    Lbn = al_car(xa_be_leaf_rw_def(Ref, Ld)),
    xa_be_leaf_rw_addr_safe_p(
        Ref,
        An,
        Lbn,
        xa_be_leaf_rw_load_addr(Ref, Ld),
        al_nth(7, M),
        al_nth(8, M)
    ).

%% True when some `(= s (l.add a b))` with a congruent to the base word and b congruent to the offset word (or the
%% immediate 8n), defined in a block that DOMINATES the load block, has `S(s) lo > 0` at the load block (a surviving
%% dominating `(l.gt sum 0)` true edge). A sum computed in a sibling block carries that block's path refinement (for
%% example `off > 0`), which never holds at a load the sibling does not dominate (Neon R1 CRITICAL-4).
xa_be_leaf_rw_sum_guard_p(Ref, An, Lbn, Wp, Wo, K) ->
    xa_be_leaf_rw_sum_guard_ns(Ref, An, Lbn, Wp, Wo, K, maps:get("order", Ref, nil)).

xa_be_leaf_rw_sum_guard_ns(Ref, An, Lbn, Wp, Wo, K, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false -> case (al_truthy(begin
                Bidx = xa_be_leaf_iv_bidx(An, al_car(Ns)),
                Lidx = xa_be_leaf_iv_bidx(An, Lbn),
                case al_truthy(Bidx) of
                    true ->
                        case al_truthy(Lidx) of
                            true ->
                                xa_be_leaf_iv_dom_p(maps:get("idom", An, nil), Bidx, Lidx);
                            false -> nil
                        end;
                    false -> nil
                end
            end) andalso
            al_truthy(xa_be_leaf_rw_sum_guard_is(
                Ref,
                An,
                Lbn,
                Wp,
                Wo,
                K,
                xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns)))
            ))) of
            true -> true;
            false -> xa_be_leaf_rw_sum_guard_ns(Ref, An, Lbn, Wp, Wo, K, al_cdr(Ns))
        end
    end.

xa_be_leaf_rw_sum_guard_is(Ref, An, Lbn, Wp, Wo, K, Is) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            I = al_car(Is),
            Cfg = maps:get("cfg", An, nil),
            A = xa_be_leaf_rw_arg(I, 0),
            B = xa_be_leaf_rw_arg(I, 1),
            case (xa_be_leaf_rw_op(I) =:= "l.add") of
                true ->
                    case al_truthy(xa_be_leaf_rw_vname(A)) of
                        true ->
                            case (xa_be_leaf_rw_zkey(Cfg, An, Lbn, xa_be_leaf_rw_vname(A)) =:= xa_be_leaf_rw_zkey(Cfg, An, Lbn, Wp)) of
                                true ->
                                    case al_truthy(case (Wo =:= nil orelse Wo =:= []) of
                                        true -> xa_be_leaf_rw_imm_p(B, K);
                                        false ->
                                            case al_truthy(xa_be_leaf_rw_vname(B)) of
                                                true ->
                                                    (xa_be_leaf_rw_zkey(Cfg, An, Lbn, xa_be_leaf_rw_vname(B)) =:= xa_be_leaf_rw_zkey(Cfg, An, Lbn, Wo));
                                                false -> nil
                                            end
                                    end) of
                                        true ->
                                            (xa_be_leaf_iv_lo(xa_be_leaf_rw_av(An, Lbn, [var, xa_be_leaf_rw_d0(I)])) > 0);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_be_leaf_rw_sum_guard_is(Ref, An, Lbn, Wp, Wo, K, al_cdr(Is))
        end
    end.

%% Classify the reads of the join parameter r: `ret`, edge arguments into pass-through parameters, the exact
%% `-> int` return-guard exemption, an R4 diamond head, or the cold `rt_w1d_val_to_low_u64` arm of an R4 diamond (each
%% head is then re-matched exactly by the collapse, and the empty-closure check rejects any arm left uncollapsed).
%% Returns `(guards words tags)` (the R4 heads' tags, swept with their compares after the collapse) or 'fail.
xa_be_leaf_rw_r3_closure(Ref, Pset, R, Ss, Gs, Ws) ->
    xa_be_leaf_rw_r3_closure_t(Ref, Pset, R, Ss, Gs, Ws, nil).

xa_be_leaf_rw_r3_closure_t(Ref, Pset, R, Ss, Gs, Ws, Ts) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> [Gs, Ws, Ts];
        false ->
            S = al_car(Ss),
            I = al_nth(2, S),
            case al_truthy(xa_be_leaf_rw_edge_site_p(Ref, S, R, Pset)) of
                true -> xa_be_leaf_rw_r3_closure_t(Ref, Pset, R, al_cdr(Ss), Gs, Ws, Ts);
                false -> case ((al_nth(1, S) =:= term) andalso (al_str(xa_air_term_op(I)) =:= "ret")) of
                    true -> xa_be_leaf_rw_r3_closure_t(Ref, Pset, R, al_cdr(Ss), Gs, Ws, Ts);
                    false -> case ((al_nth(1, S) =:= inst) andalso
                        (xa_be_leaf_rw_op(I) =:= "call.rt") andalso
                        (xa_be_leaf_rw_rt_sym(I) =:= "rt_w1d_val_to_low_u64")) of
                        true -> xa_be_leaf_rw_r3_closure_t(Ref, Pset, R, al_cdr(Ss), Gs, Ws, Ts);
                        false -> case ((al_nth(1, S) =:= inst) andalso (xa_be_leaf_rw_op(I) =:= "l.val.bits")) of
                            true -> W = xa_be_leaf_rw_d0(I),
                            G = xa_be_leaf_rw_int_guard(Ref, W),
                            Wt = xa_be_leaf_rw_u64_w(Ref, W, xa_be_leaf_rw_sites(Ref, W), nil),
                            case ((G =:= nil orelse G =:= []) andalso (Wt =:= fail)) of
                                true -> fail;
                                false ->
                                    xa_be_leaf_rw_r3_closure_t(
                                        Ref,
                                        Pset,
                                        R,
                                        al_cdr(Ss),
                                        case al_truthy(G) of
                                            true -> al_cons(G, Gs);
                                            false -> Gs
                                        end,
                                        al_cons(W, Ws),
                                        case (Wt =:= fail) of
                                            true -> Ts;
                                            false -> xa_append_fast(Wt, Ts)
                                        end
                                    )
                            end;
                            false -> fail
                        end
                    end
                end
            end
    end.

%% (R3) Wide-read collapse at join jn: replace the join parameter by the raw loaded word (sort `i64-raw`, return
%% provenance signed for `rt_ffi_read_i64`, unsigned for `rt_ffi_read_u64_be`), delete the pure `ffok_` arm and the
%% cold reread (unobservable under the stable-storage precondition and the nontrapping-read proof), and consume every
%% use of the parameter in the same transaction.
xa_be_leaf_rw_r3(Ref, Jn) ->
    M = xa_be_leaf_rw_r3_match(Ref, Jn),
    case (M =:= nil orelse M =:= []) of
        true -> fail;
        false ->
            Ra = xa_be_leaf_rw_an(Ref),
            Ref1 = al_car(Ra),
            An = al_cdr(Ra),
            R = case (An =:= fail) of
                true -> nil;
                false -> al_car(al_car(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(Ref1, Jn))))
            end,
            Pset = case al_truthy(R) of
                true -> xa_be_leaf_rw_pass_closure(Ref1, [R]);
                false -> nil
            end,
            Cl = case (al_truthy(R) andalso al_truthy(xa_be_leaf_rw_r3_safe_p(Ref1, An, M))) of
                true -> xa_be_leaf_rw_r3_closure(Ref1, Pset, R, xa_be_leaf_rw_sites(Ref1, R), nil, nil);
                false -> fail
            end,
            case (Cl =:= fail) of
                true -> fail;
                false ->
                    W = al_nth(4, M),
                    R1 = xa_be_leaf_rw_fold_guards(Ref1, al_nth(0, Cl)),
                    R2 = xa_be_leaf_rw_collapse_q(
                        R1,
                        R,
                        xa_be_leaf_rw_diamond_heads(R1, R, maps:get("order", R1, nil), nil, nil)
                    ),
                    Sw = xa_append_fast(
                        xa_be_leaf_rw_tag_eqs(Ref1, al_nth(2, Cl), nil),
                        xa_append_fast(al_nth(2, Cl), al_nth(1, Cl))
                    ),
                    R3 = case (R2 =:= fail) of
                        true -> fail;
                        false -> xa_be_leaf_rw_sweep(xa_be_leaf_rw_r3_apply(R2, Jn, M, R, W), Sw)
                    end,
                    case ((R3 =:= fail) orelse
                        (not al_truthy(xa_be_leaf_rw_closure_empty_p(R3, al_cons(W, xa_be_leaf_rw_list_rm(Pset, R)))))) of
                        true -> fail;
                        false ->
                            xa_be_leaf_rw_dirty(
                                xa_be_leaf_rw_log(
                                    al_put(xa_be_leaf_rw_retype_all(R3, xa_be_leaf_rw_list_rm(Pset, R), "i64"), "rp", xa_be_leaf_rw_rp_all(
                                        maps:get("rp", R3, nil),
                                        al_cons(W, xa_be_leaf_rw_list_rm(Pset, R)),
                                        case (al_nth(3, M) =:= "rt_ffi_read_i64") of
                                            true -> signed;
                                            false -> unsigned
                                        end
                                    )),
                                    [r3, Jn, al_nth(3, M)]
                                )
                            )
                    end
            end
    end.

xa_be_leaf_rw_rp_all(M, Ns, V) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> M;
        false -> xa_be_leaf_rw_rp_all(al_put(M, al_car(Ns), V), al_cdr(Ns), V)
    end.

xa_be_leaf_rw_fold_guards(Ref, Gs) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> Ref;
        false -> xa_be_leaf_rw_fold_guards(xa_be_leaf_rw_guard_fold_keep(Ref, al_car(Gs)), al_cdr(Gs))
    end.

%% Apply the matched R3 footprint: L jumps to J, O and C are deleted, J's parameter becomes the word w, and the dead
%% fits chain and the parameter's dead words are swept.
xa_be_leaf_rw_r3_apply(Ref, Jn, M, R, W) ->
    Jb = xa_be_leaf_rw_blk(Ref, Jn),
    R1 = xa_be_leaf_rw_put_blk(
        Ref,
        xa_be_leaf_rb_mk(Jn, nil, xa_be_leaf_rb_insts(Jb), xa_be_leaf_rb_term(Jb), xa_be_leaf_rb_attrs(Jb))
    ),
    R2 = xa_be_leaf_rw_set_term(R1, al_nth(0, M), xa_air_mk_term("jump", [['blk-ref', Jn, nil]], nil, nil)),
    R3 = xa_be_leaf_rw_rm_blks(R2, [al_nth(1, M), al_nth(2, M)]),
    R4 = xa_be_leaf_rw_subst(R3, R, [var, W]),
    xa_be_leaf_rw_sweep(R4, xa_be_leaf_rw_r3_chain(R4, al_nth(6, M), nil)).

%% The fits compare and its pure operand chain (sar/shl of w), collected by name.
xa_be_leaf_rw_r3_chain(Ref, Fits, Acc) ->
    I = case al_truthy(Fits) of
        true -> xa_be_leaf_rw_dinst(Ref, Fits);
        false -> nil
    end,
    case ((I =:= nil orelse I =:= []) orelse
        (not al_truthy(xa_be_leaf_rw_pure_p(I))) orelse
        al_truthy(member(Fits, Acc)) orelse
        (xa_list_len(Acc) > 4)) of
        true -> Acc;
        false -> xa_be_leaf_rw_r3_chain(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I, 0)), al_cons(Fits, Acc))
    end.

%% Cold write call of an R3w cold block `cb`: either `((call.rt ...))` (4 args) or `((= c (h.const (i k))) (call.rt ... c ...))`
%% where the cold-sunk pure fixnum offset constant c is used solely as arg 2 (offv).
xa_be_leaf_rw_r3w_cold_call(Ref, Cb) ->
    Ci = case (al_truthy(Cb) andalso al_truthy(xa_be_leaf_rw_cold_p(Cb))) of
        true -> xa_be_leaf_rb_insts(Cb);
        false -> nil
    end,
    case ((is_list(Ci) andalso Ci =/= []) andalso
        al_null(al_cdr(Ci)) andalso
        (xa_list_len(xa_air_inst_args(al_car(Ci))) =:= 4)) of
        true -> al_car(Ci);
        false -> case ((is_list(Ci) andalso Ci =/= []) andalso
            al_pairp(al_cdr(Ci)) andalso
            al_null(al_cdr(al_cdr(Ci)))) of
            true -> C0 = al_car(Ci),
            Call = al_nth(1, Ci),
            Ds = xa_air_inst_dsts(C0),
            Cn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            A0 = case (xa_be_leaf_rw_op(C0) =:= "h.const") of
                true -> xa_be_leaf_rw_arg(C0, 0);
                false -> nil
            end,
            case (al_truthy(Cn) andalso
                (xa_list_len(xa_air_inst_args(C0)) =:= 1) andalso
                (is_list(A0) andalso A0 =/= []) andalso
                (al_car(A0) =:= 'imm-i') andalso
                is_number(al_nth(1, A0)) andalso
                al_truthy(xa_be_leaf_iv_fix_p(al_nth(1, A0))) andalso
                (xa_list_len(xa_air_inst_args(Call)) =:= 4) andalso
                al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Call, 2), Cn)) andalso
                (xa_be_leaf_rw_nuses(Ref, Cn) =:= 1)) of
                true -> Call;
                false -> nil
            end;
            false -> nil
        end
    end.

%% True when terminator tm is `(jump jn)` (0 args) or `(jump jn x)` (1 arg).
xa_be_leaf_rw_r3w_jmp_p(Tm, Jn) ->
    Ta = xa_air_term_args(Tm),
    ((al_str(xa_air_term_op(Tm)) =:= "jump") andalso
        (is_list(Ta) andalso Ta =/= []) andalso
        (al_nth(1, al_car(Ta)) =:= Jn) andalso
        (xa_list_len(al_nth(2, al_car(Ta))) =< 1)).

%% Address and value operand of an `i64` `l.store`/`l.storex` instruction: `(wp wo-or-nil disp val-op)` or nil.
xa_be_leaf_rw_store_addr(Ref, St) ->
    Op = xa_be_leaf_rw_op(St),
    As = xa_air_inst_args(St),
    Pi = case (((Op =:= "l.store") orelse (Op =:= "l.storex")) andalso
        al_truthy(xa_be_leaf_op_ty_p(al_nth(0, As), "i64"))) of
        true -> xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(al_nth(1, As)), "l.i64.to.ptr");
        false -> nil
    end,
    Cap = case al_truthy(Pi) of
        true -> xa_air_v_get_attr(xa_air_inst_attrs(Pi), "cap");
        false -> nil
    end,
    Bi = case (al_truthy(Pi) andalso al_truthy(Cap) andalso (al_str(al_cdr(Cap)) =:= "ffi")) of
        true -> xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Pi, 0)), "l.shr");
        false -> nil
    end,
    Wp = case (al_truthy(Bi) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Bi, 1), 3))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Bi, 0));
        false -> nil
    end,
    case (Wp =:= nil orelse Wp =:= []) of
        true -> nil;
        false -> case ((Op =:= "l.store") andalso
            (xa_list_len(As) =:= 4) andalso
            al_pairp(al_nth(2, As)) andalso
            (al_car(al_nth(2, As)) =:= 'imm-i')) of
            true -> [Wp, nil, al_nth(1, al_nth(2, As)), al_nth(3, As)];
            false -> case ((Op =:= "l.storex") andalso
                (xa_list_len(As) =:= 6) andalso
                al_truthy(xa_be_leaf_rw_imm_p(al_nth(3, As), 1)) andalso
                al_truthy(xa_be_leaf_rw_imm_p(al_nth(4, As), 0))) of
                true -> Oi = xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(al_nth(2, As)), "l.sar"),
                case (al_truthy(Oi) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Oi, 1), 3))) of
                    true -> [Wp, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Oi, 0)), nil, al_nth(5, As)];
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Single effect instruction of block sb (must be an `l.store`/`l.storex`, all other instructions pure), else nil.
xa_be_leaf_rw_r3w_only_store(Is, Found) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Found;
        false -> case ((xa_be_leaf_rw_op(al_car(Is)) =:= "l.store") orelse
            (xa_be_leaf_rw_op(al_car(Is)) =:= "l.storex")) of
            true -> case al_truthy(Found) of
                true -> nil;
                false -> xa_be_leaf_rw_r3w_only_store(al_cdr(Is), al_car(Is))
            end;
            false -> case al_truthy(xa_be_leaf_rw_pure_p(al_car(Is))) of
                true -> xa_be_leaf_rw_r3w_only_store(al_cdr(Is), Found);
                false -> nil
            end
        end
    end.

%% Unboxed word `(raw-name . rp)` of a boxed value `val-v` (`rt_w1d_u64_to_val` -> 'unsigned, `rt_w1d_i64_to_val` ->
%% 'signed), verified within the value domain of write builtin sym at block ffo; nil when unprovable.
xa_be_leaf_rw_r3w_raw(Ref, An, Ffo, Sym, ValV) ->
    Vn = xa_be_leaf_rw_vname(ValV),
    Vi = case al_truthy(Vn) of
        true -> xa_be_leaf_rw_dinst(Ref, Vn);
        false -> nil
    end,
    Rs = case al_truthy(Vi) of
        true -> xa_be_leaf_rw_rt_sym(Vi);
        false -> ""
    end,
    Rw = case (al_truthy(Vi) andalso (xa_list_len(xa_air_inst_args(Vi)) =:= 2)) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Vi, 1));
        false -> nil
    end,
    Av = case (al_truthy(Rw) andalso (xa_be_leaf_rw_ty(Ref, Rw) =:= "i64")) of
        true -> xa_be_leaf_rw_av(An, Ffo, [var, Rw]);
        false -> nil
    end,
    case (Av =:= nil orelse Av =:= []) of
        true -> nil;
        false -> case ((Sym =:= "rt_ffi_write_i64") andalso (Rs =:= "rt_w1d_i64_to_val")) of
            true -> al_cons(Rw, Vn);
            false -> case ((Sym =:= "rt_ffi_write_i64") andalso
                (Rs =:= "rt_w1d_u64_to_val") andalso
                (xa_be_leaf_iv_uhi(Av) =< xa_be_leaf_iv_smax())) of
                true -> al_cons(Rw, Vn);
                false -> case ((Sym =:= "rt_ffi_write_u64_be") andalso (Rs =:= "rt_w1d_u64_to_val")) of
                    true -> al_cons(Rw, Vn);
                    false -> case ((Sym =:= "rt_ffi_write_u64_be") andalso
                        (Rs =:= "rt_w1d_i64_to_val") andalso
                        (xa_be_leaf_iv_lo(Av) >= 0)) of
                        true -> al_cons(Rw, Vn);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Split predecessors rs of join jn into `(non-cold-list . cold-list)`.
xa_be_leaf_rw_r3w_split(Ref, Rs, Nc, Cl) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> al_cons(lists:reverse(Nc), lists:reverse(Cl));
        false ->
            Bn = al_nth(0, al_car(Rs)),
            B = xa_be_leaf_rw_blk(Ref, Bn),
            case al_truthy(xa_be_leaf_rw_cold_p(B)) of
                true -> xa_be_leaf_rw_r3w_split(Ref, al_cdr(Rs), Nc, al_cons(Bn, Cl));
                false -> xa_be_leaf_rw_r3w_split(Ref, al_cdr(Rs), al_cons(Bn, Nc), Cl)
            end
    end.

%% Match the `rt_ffi_write_i64` or `rt_ffi_write_u64_be` value-tag diamond at join jn:
%% `(ffo store-blk st-ins shift-name bswap-ins-or-nil raw-name box-name sweep-names)` or nil.
xa_be_leaf_rw_r3w_match(Ref, An, Jn) ->
    Jb = xa_be_leaf_rw_blk(Ref, Jn),
    Ps = case al_truthy(Jb) of
        true -> xa_be_leaf_rb_params(Jb);
        false -> nil
    end,
    POk = case al_truthy(Jb) of
        true ->
            ((Ps =:= nil orelse Ps =:= []) orelse
                (al_null(al_cdr(Ps)) andalso (xa_be_leaf_rw_nuses(Ref, al_car(al_car(Ps))) =:= 0)));
        false -> nil
    end,
    Sp = case al_truthy(POk) of
        true -> xa_be_leaf_rw_r3w_split(Ref, xa_be_leaf_rw_refs_to(Ref, Jn), nil, nil);
        false -> nil
    end,
    Nc = case al_truthy(Sp) of
        true -> al_car(Sp);
        false -> nil
    end,
    Cl = case al_truthy(Sp) of
        true -> al_cdr(Sp);
        false -> nil
    end,
    Sbn = case ((is_list(Nc) andalso Nc =/= []) andalso al_null(al_cdr(Nc))) of
        true -> al_car(Nc);
        false -> nil
    end,
    Ncl = xa_list_len(Cl),
    case ((Sbn =:= nil orelse Sbn =:= []) orelse (not ((Ncl =:= 1) orelse (Ncl =:= 2)))) of
        true -> nil;
        false -> case (Ncl =:= 1) of
            true -> xa_be_leaf_rw_r3w_i64(Ref, An, Jn, Sbn, al_car(Cl));
            false -> xa_be_leaf_rw_r3w_u64be(Ref, An, Jn, Sbn, al_nth(0, Cl), al_nth(1, Cl))
        end
    end.

%% Match `rt_ffi_write_i64` shape: `ffo -(fvf)-> sbn, cn -> jn`.
xa_be_leaf_rw_r3w_i64(Ref, An, Jn, Sbn, Cn) ->
    Cb = xa_be_leaf_rw_blk(Ref, Cn),
    Call = xa_be_leaf_rw_r3w_cold_call(Ref, Cb),
    Crs = xa_be_leaf_rw_refs_to(Ref, Cn),
    Ffo = case (al_truthy(Call) andalso
        (xa_be_leaf_rw_rt_sym(Call) =:= "rt_ffi_write_i64") andalso
        (is_list(Crs) andalso Crs =/= []) andalso
        al_null(al_cdr(Crs)) andalso
        (al_nth(1, al_car(Crs)) =:= 2)) of
        true -> al_nth(0, al_car(Crs));
        false -> nil
    end,
    Sb = xa_be_leaf_rw_blk(Ref, Sbn),
    St = case (al_truthy(Ffo) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Sbn, Ffo, 1)) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Cn, Ffo, 2)) andalso
        al_truthy(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(Sb), Jn)) andalso
        al_truthy(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(Cb), Jn))) of
        true -> xa_be_leaf_rw_r3w_only_store(xa_be_leaf_rb_insts(Sb), nil);
        false -> nil
    end,
    Ad = case al_truthy(St) of
        true -> xa_be_leaf_rw_store_addr(Ref, St);
        false -> nil
    end,
    ValV = case al_truthy(Call) of
        true -> xa_be_leaf_rw_arg(Call, 3);
        false -> nil
    end,
    Fvf = case al_truthy(Ffo) of
        true -> xa_be_leaf_rw_r3w_tag_br(Ref, Ffo, xa_be_leaf_rw_vname(ValV));
        false -> nil
    end,
    Shi = case al_truthy(Ad) of
        true -> xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(al_nth(3, Ad)), "l.sar");
        false -> nil
    end,
    ShOk = case al_truthy(Shi) of
        true ->
            case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Shi, 1), 3)) of
                true ->
                    xa_be_leaf_rw_word_of_p(
                        Ref,
                        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Shi, 0)),
                        xa_be_leaf_rw_vname(ValV)
                    );
                false -> nil
            end;
        false -> nil
    end,
    Raw = case (al_truthy(Fvf) andalso
        al_truthy(ShOk) andalso
        al_truthy(xa_be_leaf_rw_addr_safe_p(Ref, An, Sbn, Ad, xa_be_leaf_rw_arg(Call, 1), xa_be_leaf_rw_arg(Call, 2)))) of
        true -> xa_be_leaf_rw_r3w_raw(Ref, An, Ffo, "rt_ffi_write_i64", ValV);
        false -> nil
    end,
    case al_truthy(Raw) of
        true -> [Ffo, Sbn, St, xa_be_leaf_rw_d0(Shi), nil, al_car(Raw), al_cdr(Raw), Fvf];
        false -> nil
    end.

%% Match `rt_ffi_write_u64_be` shape: `ffo -(fvf)-> ffv, c0; ffv -(ffq: fvw >= 0)-> sbn, c1 -> jn`.
xa_be_leaf_rw_r3w_u64be(Ref, An, Jn, Sbn, Ca, Cb0) ->
    Sbrs = xa_be_leaf_rw_refs_to(Ref, Sbn),
    Ffv = case ((is_list(Sbrs) andalso Sbrs =/= []) andalso
        al_null(al_cdr(Sbrs)) andalso
        (al_nth(1, al_car(Sbrs)) =:= 1)) of
        true -> al_nth(0, al_car(Sbrs));
        false -> nil
    end,
    C1 = case (al_truthy(Ffv) andalso al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Ca, Ffv, 2))) of
        true -> Ca;
        false -> case (al_truthy(Ffv) andalso al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Cb0, Ffv, 2))) of
            true -> Cb0;
            false -> nil
        end
    end,
    C0 = case al_truthy(C1) of
        true ->
            case (C1 =:= Ca) of
                true -> Cb0;
                false -> Ca
            end;
        false -> nil
    end,
    Vrs = case al_truthy(Ffv) of
        true -> xa_be_leaf_rw_refs_to(Ref, Ffv);
        false -> nil
    end,
    Ffo = case (al_truthy(C0) andalso
        (is_list(Vrs) andalso Vrs =/= []) andalso
        al_null(al_cdr(Vrs)) andalso
        (al_nth(1, al_car(Vrs)) =:= 1) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, C0, al_nth(0, al_car(Vrs)), 2))) of
        true -> al_nth(0, al_car(Vrs));
        false -> nil
    end,
    B0 = case al_truthy(C0) of
        true -> xa_be_leaf_rw_blk(Ref, C0);
        false -> nil
    end,
    B1 = case al_truthy(C1) of
        true -> xa_be_leaf_rw_blk(Ref, C1);
        false -> nil
    end,
    K0 = xa_be_leaf_rw_r3w_cold_call(Ref, B0),
    K1 = xa_be_leaf_rw_r3w_cold_call(Ref, B1),
    ValV = case (al_truthy(K0) andalso
        al_truthy(K1) andalso
        (xa_be_leaf_rw_rt_sym(K0) =:= "rt_ffi_write_u64_be") andalso
        (xa_be_leaf_rw_rt_sym(K1) =:= "rt_ffi_write_u64_be") andalso
        (xa_be_leaf_rw_arg(K0, 1) =:= xa_be_leaf_rw_arg(K1, 1)) andalso
        (xa_be_leaf_rw_arg(K0, 3) =:= xa_be_leaf_rw_arg(K1, 3))) of
        true -> xa_be_leaf_rw_arg(K0, 3);
        false -> nil
    end,
    Vb = case al_truthy(Ffv) of
        true -> xa_be_leaf_rw_blk(Ref, Ffv);
        false -> nil
    end,
    Vi = case al_truthy(Vb) of
        true -> xa_be_leaf_rb_insts(Vb);
        false -> nil
    end,
    Ffq = case (al_truthy(ValV) andalso
        (is_list(Vi) andalso Vi =/= []) andalso
        al_null(al_cdr(Vi)) andalso
        (xa_be_leaf_rw_op(al_car(Vi)) =:= "l.ge") andalso
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_car(Vi), 1), 0)) andalso
        al_truthy(xa_be_leaf_rw_word_of_p(
            Ref,
            xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_car(Vi), 0)),
            xa_be_leaf_rw_vname(ValV)
        )) andalso
        (xa_be_leaf_rw_top(Vb) =:= "br") andalso
        al_truthy(xa_be_leaf_rw_var_p(al_car(xa_air_term_args(xa_be_leaf_rb_term(Vb))), xa_be_leaf_rw_d0(al_car(Vi))))) of
        true -> xa_be_leaf_rw_d0(al_car(Vi));
        false -> nil
    end,
    Sb = xa_be_leaf_rw_blk(Ref, Sbn),
    St = case (al_truthy(Ffo) andalso
        al_truthy(Ffq) andalso
        al_truthy(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(Sb), Jn)) andalso
        al_truthy(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(B0), Jn)) andalso
        al_truthy(xa_be_leaf_rw_r3w_jmp_p(xa_be_leaf_rb_term(B1), Jn))) of
        true -> xa_be_leaf_rw_r3w_only_store(xa_be_leaf_rb_insts(Sb), nil);
        false -> nil
    end,
    Ad = case al_truthy(St) of
        true -> xa_be_leaf_rw_store_addr(Ref, St);
        false -> nil
    end,
    Bsi = case al_truthy(Ad) of
        true -> xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(al_nth(3, Ad)), "l.bswap");
        false -> nil
    end,
    Shi = case al_truthy(Bsi) of
        true -> xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Bsi, 0)), "l.shr");
        false -> nil
    end,
    ShOk = case al_truthy(Shi) of
        true ->
            case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Shi, 1), 3)) of
                true ->
                    xa_be_leaf_rw_word_of_p(
                        Ref,
                        xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Shi, 0)),
                        xa_be_leaf_rw_vname(ValV)
                    );
                false -> nil
            end;
        false -> nil
    end,
    Fvf = case al_truthy(Ffo) of
        true -> xa_be_leaf_rw_r3w_tag_br(Ref, Ffo, xa_be_leaf_rw_vname(ValV));
        false -> nil
    end,
    Raw = case (al_truthy(Fvf) andalso
        al_truthy(ShOk) andalso
        al_truthy(xa_be_leaf_rw_addr_safe_p(Ref, An, Sbn, Ad, xa_be_leaf_rw_arg(K0, 1), xa_be_leaf_rw_arg(K0, 2))) andalso
        al_truthy(xa_be_leaf_rw_addr_safe_p(Ref, An, Sbn, Ad, xa_be_leaf_rw_arg(K1, 1), xa_be_leaf_rw_arg(K1, 2)))) of
        true -> xa_be_leaf_rw_r3w_raw(Ref, An, Ffo, "rt_ffi_write_u64_be", ValV);
        false -> nil
    end,
    case al_truthy(Raw) of
        true -> [Ffo, Sbn, St, xa_be_leaf_rw_d0(Shi), Bsi, al_car(Raw), al_cdr(Raw), al_cons(Ffq, Fvf)];
        false -> nil
    end.

%% Match `br (l.eq (l.and (l.val.bits vn) 7) 0)` at block ffo; returns `(fvf fvt fvw)` or nil.
xa_be_leaf_rw_r3w_tag_br(Ref, Ffo, Vn) ->
    B = xa_be_leaf_rw_blk(Ref, Ffo),
    Ta = case (al_truthy(B) andalso (xa_be_leaf_rw_top(B) =:= "br")) of
        true -> xa_air_term_args(xa_be_leaf_rb_term(B));
        false -> nil
    end,
    C = case al_truthy(Ta) of
        true -> xa_be_leaf_rw_vname(al_car(Ta));
        false -> nil
    end,
    Ci = xa_be_leaf_rw_dop(Ref, C, "l.eq"),
    T1 = case (al_truthy(Ci) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ci, 1), 0))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ci, 0));
        false -> nil
    end,
    Ti = xa_be_leaf_rw_dop(Ref, T1, "l.and"),
    W = case (al_truthy(Ti) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ti, 1), 7))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ti, 0));
        false -> nil
    end,
    case (al_truthy(Vn) andalso al_truthy(W) andalso al_truthy(xa_be_leaf_rw_word_of_p(Ref, W, Vn))) of
        true -> [C, T1, W];
        false -> nil
    end.

%% Fast structural pre-check for R3w candidate join jn (avoids running `iv-analyze` on non-join blocks).
xa_be_leaf_rw_r3w_pre_p(Ref, Jn) ->
    Jb = xa_be_leaf_rw_blk(Ref, Jn),
    Ps = case al_truthy(Jb) of
        true -> xa_be_leaf_rb_params(Jb);
        false -> nil
    end,
    POk = case al_truthy(Jb) of
        true ->
            ((Ps =:= nil orelse Ps =:= []) orelse
                (al_null(al_cdr(Ps)) andalso (xa_be_leaf_rw_nuses(Ref, al_car(al_car(Ps))) =:= 0)));
        false -> nil
    end,
    Sp = case al_truthy(POk) of
        true -> xa_be_leaf_rw_r3w_split(Ref, xa_be_leaf_rw_refs_to(Ref, Jn), nil, nil);
        false -> nil
    end,
    case al_truthy(Sp) of
        true ->
            (al_pairp(al_car(Sp)) andalso
                al_null(al_cdr(al_car(Sp))) andalso
                ((xa_list_len(al_cdr(Sp)) =:= 1) orelse (xa_list_len(al_cdr(Sp)) =:= 2)));
        false -> nil
    end.

%% (R3w) Wide-write collapse at join jn: replace the stored word directly by raw_w, fold `ffo` to `(jump store-blk)`,
%% prune the cold write copy(s) and dead value checks, and delete/log the now-dead `rt_w1d_u64_to_val`/`i64_to_val` box.
xa_be_leaf_rw_r3w(Ref, Jn) ->
    case (not al_truthy(xa_be_leaf_rw_r3w_pre_p(Ref, Jn))) of
        true -> fail;
        false ->
            Ra = xa_be_leaf_rw_an(Ref),
            Ref1 = al_car(Ra),
            An = al_cdr(Ra),
            M = case (An =:= fail) of
                true -> nil;
                false -> xa_be_leaf_rw_r3w_match(Ref1, An, Jn)
            end,
            case (M =:= nil orelse M =:= []) of
                true -> fail;
                false ->
                    Ffo = al_nth(0, M),
                    Sbn = al_nth(1, M),
                    St = al_nth(2, M),
                    Shn = al_nth(3, M),
                    Bsi = al_nth(4, M),
                    Rw = al_nth(5, M),
                    Boxn = al_nth(6, M),
                    Sw = al_nth(7, M),
                    R1 = case al_truthy(Bsi) of
                        true ->
                            xa_be_leaf_rw_repl_inst(
                                Ref1,
                                Sbn,
                                Bsi,
                                xa_air_mk_inst(
                                    xa_air_inst_dsts(Bsi),
                                    xa_air_inst_op(Bsi),
                                    [[var, Rw]],
                                    nil,
                                    xa_air_inst_src(Bsi),
                                    xa_air_inst_attrs(Bsi)
                                )
                            );
                        false ->
                            xa_be_leaf_rw_repl_inst(
                                Ref1,
                                Sbn,
                                St,
                                xa_air_mk_inst(
                                    xa_air_inst_dsts(St),
                                    xa_air_inst_op(St),
                                    xa_be_leaf_rw_subst_ops(xa_air_inst_args(St), Shn, [var, Rw]),
                                    nil,
                                    xa_air_inst_src(St),
                                    xa_air_inst_attrs(St)
                                )
                            )
                    end,
                    R2 = xa_be_leaf_rw_prune(xa_be_leaf_rw_set_term(R1, Ffo, xa_air_mk_term("jump", [['blk-ref', Sbn, nil]], nil, nil))),
                    R3 = xa_be_leaf_rw_sweep(R2, al_cons(Shn, Sw)),
                    R4 = case (xa_be_leaf_rw_nuses(R3, Boxn) =:= 0) of
                        true -> xa_be_leaf_rw_del_def(R3, Boxn, r3w);
                        false -> R3
                    end,
                    xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(R4, [r3w, Jn]))
            end
    end.

%% (R5) `(ret (call.rt (sym rt_w1d_u64_to_val) r))` whose box is read only by that `ret` of a C `-> u64` export:
%% return r (sort `i64-raw`, `rp = unsigned`).
xa_be_leaf_rw_r5(Ref, Bn) ->
    B = xa_be_leaf_rw_blk(Ref, Bn),
    Ta = case (al_truthy(B) andalso (xa_be_leaf_rw_top(B) =:= "ret")) of
        true -> xa_air_term_args(xa_be_leaf_rb_term(B));
        false -> nil
    end,
    V = case (al_truthy(Ta) andalso al_null(al_cdr(Ta))) of
        true -> xa_be_leaf_rw_vname(al_car(Ta));
        false -> nil
    end,
    Ci = case al_truthy(V) of
        true -> xa_be_leaf_rw_dinst(Ref, V);
        false -> nil
    end,
    case ((Ci =:= nil orelse Ci =:= []) orelse
        (not (maps:get("cret", Ref, nil) =:= "u64")) orelse
        (not (xa_be_leaf_rw_rt_sym(Ci) =:= "rt_w1d_u64_to_val")) orelse
        (not (xa_list_len(xa_air_inst_args(Ci)) =:= 2)) orelse
        (not (xa_be_leaf_rw_nuses(Ref, V) =:= 1)) orelse
        al_null(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ci, 1)))) of
        true -> fail;
        false ->
            X = xa_be_leaf_rw_arg(Ci, 1),
            xa_be_leaf_rw_dirty(
                xa_be_leaf_rw_log(
                    al_put(xa_be_leaf_rw_del_def(xa_be_leaf_rw_set_term(Ref, Bn, xa_air_mk_term("ret", [X], nil, nil)), V, r5), "rp", al_put(maps:get("rp", Ref, nil), xa_be_leaf_rw_vname(X), unsigned)),
                    [r5, Bn]
                )
            )
    end.

%% (R5u) Interval-proved fixnum lowering of `(= (dn val) (call.rt (sym rt_w1d_u64_to_val) x))`:
%% when `U(x) <= 2^60 - 1`, `rt_w1d_u64_to_val`'s fast path ALWAYS returns `(l.fix.word (l.shl x 3))` without
%% allocating (`rt_w1d_i64_to_val` stays hot per Section 3.4 / Test #5). Replaces the call in place and logs `call.rt`.
xa_be_leaf_rw_r5u(Ref, Dn) ->
    D = xa_be_leaf_rw_def(Ref, Dn),
    Ci = case (al_truthy(D) andalso (not (al_cdr(D) =:= param))) of
        true -> al_cdr(D);
        false -> nil
    end,
    Xo = case (al_truthy(Ci) andalso
        (xa_be_leaf_rw_rt_sym(Ci) =:= "rt_w1d_u64_to_val") andalso
        (xa_list_len(xa_air_inst_args(Ci)) =:= 2)) of
        true -> xa_be_leaf_rw_arg(Ci, 1);
        false -> nil
    end,
    Xn = case al_truthy(Xo) of
        true -> xa_be_leaf_rw_vname(Xo);
        false -> nil
    end,
    case (not (al_truthy(Xn) andalso (xa_be_leaf_rw_ty(Ref, Xn) =:= "i64"))) of
        true -> fail;
        false ->
            Ra = xa_be_leaf_rw_an(Ref),
            Ref1 = al_car(Ra),
            An = al_cdr(Ra),
            Av = case (An =:= fail) of
                true -> nil;
                false -> xa_be_leaf_rw_av(An, al_car(D), Xo)
            end,
            case ((Av =:= nil orelse Av =:= []) orelse (xa_be_leaf_iv_uhi(Av) > 1152921504606846975)) of
                true -> fail;
                false ->
                    Fr = xa_be_leaf_rw_fresh(Ref1, (Dn ++ "_fx")),
                    Sh = al_car(Fr),
                    I1 = xa_be_leaf_rw_mk(Sh, "i64", "l.shl", [Xo, ['imm-i', 3]]),
                    I2 = xa_be_leaf_rw_mk(Dn, "val", "l.fix.word", [[var, Sh]]),
                    R1 = xa_be_leaf_rw_repl_inst_many(al_cdr(Fr), al_car(D), Ci, [I1, I2]),
                    xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(R1, [r5u, al_car(D), Dn, "call.rt"]))
            end
    end.

%% Canonical `val-bool` immediate of a `h.const t` / `h.const nil` value name, or nil.
xa_be_leaf_rw_bool_const(Ref, N) ->
    I = xa_be_leaf_rw_dop(Ref, N, "h.const"),
    case (I =:= nil orelse I =:= []) of
        true -> nil;
        false -> case (xa_be_leaf_rw_arg(I, 0) =:= ['imm-t']) of
            true -> ['imm-i', 1];
            false -> case (xa_be_leaf_rw_arg(I, 0) =:= ['imm-nil']) of
                true -> ['imm-i', 0];
                false -> nil
            end
        end
    end.

%% Canonical operand of a `val-bool` producer operand o (constant or member of the `val-bool` set), or nil.
xa_be_leaf_rw_vb_op(Ref, O) ->
    N = xa_be_leaf_rw_vname(O),
    case (N =:= nil orelse N =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_bool_const(Ref, N)) of
            true -> xa_be_leaf_rw_bool_const(Ref, N);
            false -> case maps:is_key(N, case al_null(maps:get("vb", Ref, nil)) of
                true -> #{};
                false -> maps:get("vb", Ref, nil)
            end) of
                true -> O;
                false -> nil
            end
        end
    end.

%% (R7) Canonicalize the `val` select sn of two `val-bool` operands to an `i64` select of `{0, 1}` words, rewriting its
%% whole consumer closure (`ret`, truthiness tests) in the same transaction.
xa_be_leaf_rw_r7(Ref, Sn) ->
    Si = xa_be_leaf_rw_dop(Ref, Sn, "l.select"),
    O1 = case al_truthy(Si) of
        true -> xa_be_leaf_rw_vb_op(Ref, xa_be_leaf_rw_arg(Si, 1));
        false -> nil
    end,
    O2 = case al_truthy(Si) of
        true -> xa_be_leaf_rw_vb_op(Ref, xa_be_leaf_rw_arg(Si, 2));
        false -> nil
    end,
    Ws = case (al_truthy(O1) andalso al_truthy(O2) andalso (xa_be_leaf_rw_dty(Si) =:= "val")) of
        true -> xa_be_leaf_rw_bool_closure(Ref, [Sn], [Sn], nil);
        false -> fail
    end,
    case (Ws =:= fail) of
        true -> fail;
        false ->
            R1 = xa_be_leaf_rw_retype_dst(Ref, Sn, "i64", [xa_be_leaf_rw_arg(Si, 0), O1, O2]),
            R2 = xa_be_leaf_rw_truthy_rewrite(R1, Ws),
            case (not al_truthy(xa_be_leaf_rw_closure_empty_p(R2, [Sn]))) of
                true -> fail;
                false -> xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(al_put(R2, "vb", xa_be_leaf_rw_set_add(maps:get("vb", R2, nil), [Sn])), [r7, Sn]))
            end
    end.

%% Canonical `val-bool` operand relative to candidate set C (`h.const t`/`nil`, `vb`, or in C), or nil.
xa_be_leaf_rw_r7b_op(Ref, Cm, O) ->
    N = xa_be_leaf_rw_vname(O),
    case (N =:= nil orelse N =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_bool_const(Ref, N)) of
            true -> xa_be_leaf_rw_bool_const(Ref, N);
            false -> case maps:is_key(N, Cm) of
                true -> O;
                false -> case maps:is_key(N, case al_null(maps:get("vb", Ref, nil)) of
                    true -> #{};
                    false -> maps:get("vb", Ref, nil)
                end) of
                    true -> O;
                    false -> nil
                end
            end
        end
    end.

%% Grow candidate `val-bool` set C: `val` `l.select` of two `val-bool` operands, and non-entry `val` block parameters
%% with `>= 1` use whose EVERY incoming reference passes a `val-bool` operand.
xa_be_leaf_rw_r7b_grow(Ref, Cm) ->
    Cm1 = xa_be_leaf_rw_r7b_grow_ns(Ref, maps:get("order", Ref, nil), Cm),
    case (al_len(Cm1) =:= al_len(Cm)) of
        true -> Cm;
        false -> xa_be_leaf_rw_r7b_grow(Ref, Cm1)
    end.

xa_be_leaf_rw_r7b_grow_ns(Ref, Ns, Cm) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Cm;
        false ->
            Bn = al_car(Ns),
            B = xa_be_leaf_rw_blk(Ref, Bn),
            C1 = xa_be_leaf_rw_r7b_grow_is(Ref, xa_be_leaf_rb_insts(B), Cm),
            C2 = case (Bn =:= al_car(maps:get("order", Ref, nil))) of
                true -> C1;
                false -> xa_be_leaf_rw_r7b_grow_ps(Ref, xa_be_leaf_rb_params(B), 0, xa_be_leaf_rw_refs_to(Ref, Bn), C1)
            end,
            xa_be_leaf_rw_r7b_grow_ns(Ref, al_cdr(Ns), C2)
    end.

xa_be_leaf_rw_r7b_grow_is(Ref, Is, Cm) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Cm;
        false -> case al_truthy(begin
            I = al_car(Is),
            case (xa_be_leaf_rw_op(I) =:= "l.select") of
                true ->
                    case (xa_be_leaf_rw_dty(I) =:= "val") of
                        true ->
                            case (not maps:is_key(xa_be_leaf_rw_d0(I), Cm)) of
                                true ->
                                    case al_truthy(xa_be_leaf_rw_r7b_op(Ref, Cm, xa_be_leaf_rw_arg(I, 1))) of
                                        true ->
                                            xa_be_leaf_rw_r7b_op(Ref, Cm, xa_be_leaf_rw_arg(I, 2));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> xa_be_leaf_rw_r7b_grow_is(Ref, al_cdr(Is), al_put(Cm, xa_be_leaf_rw_d0(al_car(Is)), sel));
            false -> xa_be_leaf_rw_r7b_grow_is(Ref, al_cdr(Is), Cm)
        end
    end.

xa_be_leaf_rw_r7b_grow_ps(Ref, Ps, J, Rs, Cm) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Cm;
        false -> case al_truthy(begin
            Pn = al_car(al_car(Ps)),
            case (is_list(Rs) andalso Rs =/= []) of
                true ->
                    case (al_str(xa_air_v_param_type(al_car(Ps))) =:= "val") of
                        true ->
                            case (not maps:is_key(Pn, Cm)) of
                                true ->
                                    case (xa_be_leaf_rw_nuses(Ref, Pn) > 0) of
                                        true ->
                                            xa_be_leaf_rw_r7b_args_ok_p(Ref, Cm, Rs, J);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> xa_be_leaf_rw_r7b_grow_ps(
                Ref,
                al_cdr(Ps),
                al_wrap((J + 1)),
                Rs,
                al_put(Cm, al_car(al_car(Ps)), param)
            );
            false -> xa_be_leaf_rw_r7b_grow_ps(Ref, al_cdr(Ps), al_wrap((J + 1)), Rs, Cm)
        end
    end.

xa_be_leaf_rw_r7b_args_ok_p(Ref, Cm, Rs, J) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_rw_r7b_op(Ref, Cm, al_nth(J, al_nth(2, al_car(Rs))))) of
            true -> xa_be_leaf_rw_r7b_args_ok_p(Ref, Cm, al_cdr(Rs), J);
            false -> nil
        end
    end.

%% Prune C to the greatest closed subset whose every member has ONLY admitted `val-bool` producers and consumers.
xa_be_leaf_rw_r7b_prune(Ref, Cm) ->
    Cm1 = xa_be_leaf_rw_r7b_keep(Ref, Cm, maps:keys(Cm), #{}),
    case (al_len(Cm1) =:= al_len(Cm)) of
        true -> Cm;
        false -> xa_be_leaf_rw_r7b_prune(Ref, Cm1)
    end.

xa_be_leaf_rw_r7b_keep(Ref, Cm, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            V = al_car(Ks),
            xa_be_leaf_rw_r7b_keep(
                Ref,
                Cm,
                al_cdr(Ks),
                case (al_truthy(xa_be_leaf_rw_r7b_prod_ok_p(Ref, Cm, V)) andalso
                    al_truthy(xa_be_leaf_rw_r7b_uses_ok_p(Ref, Cm, V, xa_be_leaf_rw_sites(Ref, V)))) of
                    true -> al_put(Acc, V, maps:get(V, Cm, nil));
                    false -> Acc
                end
            )
    end.

xa_be_leaf_rw_r7b_prod_ok_p(Ref, Cm, V) ->
    D = xa_be_leaf_rw_def(Ref, V),
    case (D =:= nil orelse D =:= []) of
        true -> nil;
        false -> case (al_cdr(D) =:= param) of
            true -> B = xa_be_leaf_rw_blk(Ref, al_car(D)),
            J = xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(B), V, 0),
            case al_truthy(J) of
                true ->
                    xa_be_leaf_rw_r7b_args_ok_p(Ref, Cm, xa_be_leaf_rw_refs_to(Ref, al_car(D)), J);
                false -> nil
            end;
            false -> case al_truthy(xa_be_leaf_rw_r7b_op(Ref, Cm, xa_be_leaf_rw_arg(al_cdr(D), 1))) of
                true ->
                    xa_be_leaf_rw_r7b_op(Ref, Cm, xa_be_leaf_rw_arg(al_cdr(D), 2));
                false -> nil
            end
        end
    end.

xa_be_leaf_rw_r7b_uses_ok_p(Ref, Cm, V, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false ->
            S = al_car(Ss),
            I = al_nth(2, S),
            Op = case (al_nth(1, S) =:= inst) of
                true -> xa_be_leaf_rw_op(I);
                false -> ""
            end,
            Ks = maps:keys(Cm),
            case al_truthy(case al_truthy(xa_be_leaf_rw_edge_site_p(Ref, S, V, Ks)) of
                true -> true;
                false -> case ((Op =:= "l.select") andalso
                    maps:is_key(xa_be_leaf_rw_d0(I), Cm) andalso
                    (not al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), V)))) of
                    true -> true;
                    false -> case ((al_nth(1, S) =:= term) andalso
                        (al_str(xa_air_term_op(I)) =:= "ret") andalso
                        ((maps:get("cret", Ref, nil) =:= "bool") orelse (maps:get("cret", Ref, nil) =:= "void"))) of
                        true -> true;
                        false -> case ((Op =:= "l.val.bits") andalso
                            al_truthy(xa_be_leaf_rw_bool_word_ok_p(
                                Ref,
                                Ks,
                                xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(I)),
                                xa_be_leaf_rw_d0(I)
                            ))) of
                            true -> true;
                            false -> nil
                        end
                    end
                end
            end) of
                true ->
                    xa_be_leaf_rw_r7b_uses_ok_p(Ref, Cm, V, al_cdr(Ss));
                false -> nil
            end
    end.

%% Collect `(v . w)` for every `l.val.bits` word reading any v in ks.
xa_be_leaf_rw_r7b_words(Ref, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xa_be_leaf_rw_r7b_words(
                Ref,
                al_cdr(Ks),
                xa_be_leaf_rw_r7b_words_v(al_car(Ks), xa_be_leaf_rw_sites(Ref, al_car(Ks)), Acc)
            )
    end.

xa_be_leaf_rw_r7b_words_v(V, Ss, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false -> case ((al_nth(1, al_car(Ss)) =:= inst) andalso
            (xa_be_leaf_rw_op(al_nth(2, al_car(Ss))) =:= "l.val.bits")) of
            true -> xa_be_leaf_rw_r7b_words_v(
                V,
                al_cdr(Ss),
                al_cons(al_cons(V, xa_be_leaf_rw_d0(al_nth(2, al_car(Ss)))), Acc)
            );
            false -> xa_be_leaf_rw_r7b_words_v(V, al_cdr(Ss), Acc)
        end
    end.

%% Rewrite `h.const t` / `h.const nil` edge arguments targeting block parameters in cm across all terminators.
xa_be_leaf_rw_r7b_edges(Ref, Cm, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Ref;
        false ->
            Bn = al_car(Ns),
            Tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, Bn)),
            Ntm = xa_air_mk_term(
                xa_air_term_op(Tm),
                xa_be_leaf_rw_r7b_eops(Ref, Cm, xa_air_term_args(Tm), nil),
                xa_air_term_src(Tm),
                xa_air_term_attrs(Tm)
            ),
            xa_be_leaf_rw_r7b_edges(xa_be_leaf_rw_set_term(Ref, Bn, Ntm), Cm, al_cdr(Ns))
    end.

xa_be_leaf_rw_r7b_eops(Ref, Cm, Os, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Os)) andalso (al_car(al_car(Os)) =:= 'blk-ref')) of
            true -> B = xa_be_leaf_rw_blk(Ref, al_nth(1, al_car(Os))),
            xa_be_leaf_rw_r7b_eops(
                Ref,
                Cm,
                al_cdr(Os),
                al_cons([
                    'blk-ref',
                    al_nth(1, al_car(Os)),
                    xa_be_leaf_rw_r7b_eargs(Ref, Cm, al_nth(2, al_car(Os)), xa_be_leaf_rb_params(B), nil)
                ], Acc)
            );
            false -> case (al_pairp(al_car(Os)) andalso
                (al_car(al_car(Os)) =:= 'sw-arm') andalso
                al_pairp(al_nth(2, al_car(Os))) andalso
                (al_car(al_nth(2, al_car(Os))) =:= 'blk-ref')) of
                true -> Br = al_nth(2, al_car(Os)),
                B_1 = xa_be_leaf_rw_blk(Ref, al_nth(1, Br)),
                xa_be_leaf_rw_r7b_eops(
                    Ref,
                    Cm,
                    al_cdr(Os),
                    al_cons([
                        'sw-arm',
                        al_nth(1, al_car(Os)),
                        [
                            'blk-ref',
                            al_nth(1, Br),
                            xa_be_leaf_rw_r7b_eargs(Ref, Cm, al_nth(2, Br), xa_be_leaf_rb_params(B_1), nil)
                        ]
                    ], Acc)
                );
                false -> xa_be_leaf_rw_r7b_eops(Ref, Cm, al_cdr(Os), al_cons(al_car(Os), Acc))
            end
        end
    end.

xa_be_leaf_rw_r7b_eargs(Ref, Cm, As, Ps, Acc) ->
    case ((As =:= nil orelse As =:= []) orelse (Ps =:= nil orelse Ps =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(As),
            Pn = al_car(al_car(Ps)),
            Na = case maps:is_key(Pn, Cm) of
                true ->
                    C = xa_be_leaf_rw_r7b_op(Ref, Cm, A),
                    case al_truthy(C) of
                        true -> C;
                        false -> A
                    end;
                false -> A
            end,
            xa_be_leaf_rw_r7b_eargs(Ref, Cm, al_cdr(As), al_cdr(Ps), al_cons(Na, Acc))
    end.

%% Retype every `l.select` and block parameter in cm to `i64` (rewriting select const operands to 0/1).
xa_be_leaf_rw_r7b_retype(Ref, Cm, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ref;
        false ->
            V = al_car(Ks),
            K = maps:get(al_car(Ks), Cm, nil),
            xa_be_leaf_rw_r7b_retype(
                case (K =:= param) of
                    true -> xa_be_leaf_rw_retype_param(Ref, V, "i64");
                    false ->
                        Si = xa_be_leaf_rw_dinst(Ref, V),
                        xa_be_leaf_rw_retype_dst(
                            Ref,
                            V,
                            "i64",
                            [
                                xa_be_leaf_rw_arg(Si, 0),
                                xa_be_leaf_rw_r7b_op(Ref, Cm, xa_be_leaf_rw_arg(Si, 1)),
                                xa_be_leaf_rw_r7b_op(Ref, Cm, xa_be_leaf_rw_arg(Si, 2))
                            ]
                        )
                end,
                Cm,
                al_cdr(Ks)
            )
    end.

%% (R7b) Promote the maximal closed `val-bool` network of `val` `l.select`s and non-entry `val` block parameters to
%% canonical `{0, 1}` `i64` words (unlocking `-> bool` joins, boolean helpers, and `eq` of booleans without `rt_val_t`).
xa_be_leaf_rw_r7b(Ref) ->
    Cm = xa_be_leaf_rw_r7b_prune(Ref, xa_be_leaf_rw_r7b_grow(Ref, #{})),
    case (al_len(Cm) =:= 0) of
        true -> fail;
        false ->
            Ks = maps:keys(Cm),
            Ws = xa_be_leaf_rw_r7b_words(Ref, Ks, nil),
            R1 = xa_be_leaf_rw_r7b_edges(Ref, Cm, maps:get("order", Ref, nil)),
            R2 = xa_be_leaf_rw_r7b_retype(R1, Cm, Ks),
            R3 = xa_be_leaf_rw_bool_words_rw(R2, Ks, Ws),
            case (not al_truthy(xa_be_leaf_rw_closure_empty_p(R3, Ks))) of
                true -> fail;
                false -> xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(al_put(R3, "vb", xa_be_leaf_rw_set_add(maps:get("vb", R3, nil), Ks)), [r7b, Ks]))
            end
    end.

%% Uniform AIR return type of C return type cret: `"f64"` for `f64`, `"i64"` for every other admitted type.
xa_be_leaf_rw_uniform_ret(Cret) ->
    case (Cret =:= "f64") of
        true -> "f64";
        false -> "i64"
    end.

%% AIR type of SSA name n in ref ("" when unknown).
xa_be_leaf_rw_ty(Ref, N) ->
    D = xa_be_leaf_rw_def(Ref, N),
    case (D =:= nil orelse D =:= []) of
        true -> "";
        false -> case (al_cdr(D) =:= param) of
            true -> al_str(xa_air_v_param_type(xa_be_leaf_rw_find_param(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(Ref, al_car(D))), N)));
            false -> xa_be_leaf_rw_dty(al_cdr(D))
        end
    end.

%% Sort class of the `ret` operand name v at block bn: `('fx n-or-nil av)` (`val-fx`, with the constant n of an
%% in-range `h.const`), `('vb)`, `('bool k)` (a `t`/`nil` constant), `('raw rp av)` (`i64-raw` with provenance),
%% `('f64)`, or nil (no sort: declines).
xa_be_leaf_rw_ret_class(Ref, An, Bn, V) ->
    Ty = xa_be_leaf_rw_ty(Ref, V),
    Hc = xa_be_leaf_rw_dop(Ref, V, "h.const"),
    Av = xa_be_leaf_rw_av(An, Bn, [var, V]),
    case (Ty =:= "f64") of
        true -> [f64];
        false -> case ((Ty =:= "i64") andalso
            maps:is_key(V, case al_null(maps:get("vb", Ref, nil)) of
                true -> #{};
                false -> maps:get("vb", Ref, nil)
            end)) of
            true -> [vb];
            false -> case (Ty =:= "i64") of
                true -> case maps:is_key(V, maps:get("rp", Ref, nil)) of
                    true -> [raw, maps:get(V, maps:get("rp", Ref, nil), nil), Av];
                    false -> nil
                end;
                false -> case ((Ty =:= "val") andalso al_truthy(Hc) andalso al_truthy(xa_be_leaf_rw_bool_const(Ref, V))) of
                    true -> [bool, al_nth(1, xa_be_leaf_rw_bool_const(Ref, V))];
                    false -> case ((Ty =:= "val") andalso
                        al_truthy(Hc) andalso
                        al_pairp(xa_be_leaf_rw_arg(Hc, 0)) andalso
                        (al_car(xa_be_leaf_rw_arg(Hc, 0)) =:= 'imm-i') andalso
                        al_truthy(xa_be_leaf_iv_fix_p(al_nth(1, xa_be_leaf_rw_arg(Hc, 0))))) of
                        true -> [fx, al_nth(1, xa_be_leaf_rw_arg(Hc, 0)), Av];
                        false -> case ((Ty =:= "val") andalso al_truthy(xa_be_leaf_iv_z(Av))) of
                            true -> [fx, nil, Av];
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Conversion plan of class cl for C return type cret: `('imm n)`, `('var)`, `('sar)`, `('chk-sar lo hi)` (tagged
%% word range then `sar 3`), `('chk-s lo hi)` / `('chk-u hi)` (raw word range), or nil (declines).
xa_be_leaf_rw_r6_plan(Cl, Cret) ->
    K = case (is_list(Cl) andalso Cl =/= []) of
        true -> al_car(Cl);
        false -> nil
    end,
    case (K =:= nil orelse K =:= []) of
        true -> case (Cret =:= "void") of
            true -> [imm, 0];
            false -> nil
        end;
        false -> case (Cret =:= "void") of
            true -> [imm, 0];
            false -> case (Cret =:= "f64") of
                true -> case (K =:= f64) of
                    true -> [var];
                    false -> nil
                end;
                false -> case (Cret =:= "bool") of
                    true -> case (K =:= vb) of
                        true -> [var];
                        false -> case (K =:= fx) of
                            true -> [imm, 1];
                            false -> case (K =:= bool) of
                                true -> [imm, al_nth(1, Cl)];
                                false -> nil
                            end
                        end
                    end;
                    false -> case (K =:= fx) of
                        true -> xa_be_leaf_rw_r6_fx(al_nth(1, Cl), al_nth(2, Cl), Cret);
                        false -> case (K =:= raw) of
                            true -> xa_be_leaf_rw_r6_raw(al_nth(1, Cl), al_nth(2, Cl), Cret);
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

xa_be_leaf_rw_r6_fx(N, Av, Cret) ->
    Rng = case ((Cret =:= "i64") orelse (Cret =:= "int")) of
        true -> [xa_be_leaf_iv_smin(), xa_be_leaf_iv_smax()];
        false -> case (Cret =:= "u64") of
            true -> [0, xa_be_leaf_iv_smax()];
            false -> case (Cret =:= "i32") of
                true -> [(0 - xa_be_leaf_iv_pow2(34)), (xa_be_leaf_iv_pow2(34) - 8)];
                false -> case (Cret =:= "u32") of
                    true -> [0, (xa_be_leaf_iv_pow2(35) - 8)];
                    false -> nil
                end
            end
        end
    end,
    Lo = case al_truthy(Rng) of
        true -> al_nth(0, Rng);
        false -> 0
    end,
    Hi = case al_truthy(Rng) of
        true -> al_nth(1, Rng);
        false -> 0
    end,
    case (Rng =:= nil orelse Rng =:= []) of
        true -> nil;
        false -> case (al_truthy(N) andalso ((8 * N) >= Lo) andalso ((8 * N) =< Hi)) of
            true -> [imm, N];
            false -> case ((xa_be_leaf_iv_lo(Av) >= Lo) andalso (xa_be_leaf_iv_hi(Av) =< Hi)) of
                true -> [sar];
                false -> ['chk-sar', Lo, Hi]
            end
        end
    end.

xa_be_leaf_rw_s_in_p(Av, Lo, Hi) ->
    ((xa_be_leaf_iv_lo(Av) >= Lo) andalso (xa_be_leaf_iv_hi(Av) =< Hi)).

xa_be_leaf_rw_r6_raw(Rp, Av, Cret) ->
    M63 = xa_be_leaf_iv_smax(),
    M31 = (xa_be_leaf_iv_pow2(31) - 1),
    M32 = (xa_be_leaf_iv_pow2(32) - 1),
    N31 = (0 - xa_be_leaf_iv_pow2(31)),
    case ((Cret =:= "i64") orelse (Cret =:= "int")) of
        true -> case (Rp =:= signed) of
            true -> [var];
            false -> case (xa_be_leaf_iv_uhi(Av) =< M63) of
                true -> [var];
                false -> ['chk-u', M63]
            end
        end;
        false -> case (Cret =:= "u64") of
            true -> case (Rp =:= unsigned) of
                true -> [var];
                false -> case (xa_be_leaf_iv_lo(Av) >= 0) of
                    true -> [var];
                    false -> ['chk-u', M63]
                end
            end;
            false -> case (Cret =:= "i32") of
                true -> case (Rp =:= signed) of
                    true -> case al_truthy(xa_be_leaf_rw_s_in_p(Av, N31, M31)) of
                        true -> [var];
                        false -> ['chk-s', N31, M31]
                    end;
                    false -> case (xa_be_leaf_iv_uhi(Av) =< M31) of
                        true -> [var];
                        false -> ['chk-u', M31]
                    end
                end;
                false -> case (Cret =:= "u32") of
                    true -> case al_truthy(case (Rp =:= signed) of
                        true -> xa_be_leaf_rw_s_in_p(Av, 0, M32);
                        false -> (xa_be_leaf_iv_uhi(Av) =< M32)
                    end) of
                        true -> [var];
                        false -> ['chk-u', M32]
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Fresh names `(n1 n2 ...)` from bases, threading ref: returns `(names . ref)`.
xa_be_leaf_rw_freshes(Ref, Bases, Acc) ->
    case (Bases =:= nil orelse Bases =:= []) of
        true -> al_cons(lists:reverse(Acc), Ref);
        false ->
            R = xa_be_leaf_rw_fresh(Ref, al_car(Bases)),
            xa_be_leaf_rw_freshes(al_cdr(R), al_cdr(Bases), al_cons(al_car(R), Acc))
    end.

%% Instruction `(= (d ty) (op args...))`.
xa_be_leaf_rw_mk(D, Ty, Op, Args) ->
    xa_air_mk_inst([[D, Ty]], Op, Args, nil, nil, nil).

%% Range-check instructions on word operand x for `x in [lo, hi]` (signed view; `lo = 0` folds to one unsigned
%% compare) or unsigned `x <= hi` (lo nil): `(insts . ck-name)`, threading fresh names from base.
xa_be_leaf_rw_chk_insts(Ref, Base, X, Lo, Hi) ->
    Fr = xa_be_leaf_rw_freshes(Ref, [(Base ++ "_rca"), (Base ++ "_rck")], nil),
    A = al_nth(0, al_car(Fr)),
    Ck = al_nth(1, al_car(Fr)),
    case ((Lo =:= nil orelse Lo =:= []) orelse (Lo == 0)) of
        true -> [al_cdr(Fr), [xa_be_leaf_rw_mk(Ck, "b1", "l.ule", [X, ['imm-i', Hi]])], Ck];
        false ->
            [
                al_cdr(Fr),
                [
                    xa_be_leaf_rw_mk(A, "i64", "l.sub", [X, ['imm-i', Lo]]),
                    xa_be_leaf_rw_mk(Ck, "b1", "l.ule", [[var, A], ['imm-i', (Hi - Lo)]])
                ],
                Ck
            ]
    end.

%% (R6) Lower the C-ABI return conversion of the reachable `ret` of block bn in that block (Section 3.4 return matrix);
%% an unproven range inserts a `PRE` range check whose failure edge enters a fresh cold `(trap "leaf_bail")` block
%% (the R0 bail block), legal only at `touched-effect == false`.
xa_be_leaf_rw_r6(Ref, Bn) ->
    Ra = xa_be_leaf_rw_an(Ref),
    Ref1 = al_car(Ra),
    An = al_cdr(Ra),
    B = xa_be_leaf_rw_blk(Ref1, Bn),
    Ta = case (al_truthy(B) andalso (xa_be_leaf_rw_top(B) =:= "ret")) of
        true -> xa_air_term_args(xa_be_leaf_rb_term(B));
        false -> nil
    end,
    V = case (al_truthy(Ta) andalso al_null(al_cdr(Ta))) of
        true -> xa_be_leaf_rw_vname(al_car(Ta));
        false -> nil
    end,
    Done = maps:is_key(Bn, case al_null(maps:get("conv", Ref1, nil)) of
    true -> #{};
    false -> maps:get("conv", Ref1, nil)
end),
    Cret = maps:get("cret", Ref1, nil),
    Plan = case (al_truthy(V) andalso (not al_truthy(Done)) andalso (not (An =:= fail))) of
        true -> xa_be_leaf_rw_r6_plan(xa_be_leaf_rw_ret_class(Ref1, An, Bn, V), Cret);
        false -> case (al_truthy(Ta) andalso (not al_truthy(Done)) andalso (Cret =:= "void")) of
            true -> [imm, 0];
            false -> nil
        end
    end,
    case (Plan =:= nil orelse Plan =:= []) of
        true -> fail;
        false -> case ((al_len(al_str(al_car(Plan))) >= 3) andalso
            (al_sub(al_str(al_car(Plan)), 0, 3) =:= "chk") andalso
            (maps:is_key(Bn, xa_be_leaf_rw_touched(Ref1)) orelse
                al_truthy(xa_be_leaf_rw_nonpre_blk_at_p(Ref1, An, Bn, B)))) of
            true -> fail;
            false -> xa_be_leaf_rw_dirty(
                xa_be_leaf_rw_log(
                    xa_be_leaf_rw_conv_add(xa_be_leaf_rw_r6_apply(Ref1, Bn, B, V, Plan), Bn),
                    [r6, Bn, al_car(Plan)]
                )
            )
        end
    end.

%% Apply conversion plan to ret block bn returning v.
xa_be_leaf_rw_r6_apply(Ref, Bn, B, V, Plan) ->
    K = al_car(Plan),
    Is = xa_be_leaf_rb_insts(B),
    case (K =:= imm) of
        true -> xa_be_leaf_rw_set_term(Ref, Bn, xa_air_mk_term("ret", [['imm-i', al_nth(1, Plan)]], nil, nil));
        false -> case (K =:= var) of
            true -> Ref;
            false -> case (K =:= sar) of
                true -> Fr = xa_be_leaf_rw_freshes(Ref, [(Bn ++ "_rcw"), (Bn ++ "_rcd")], nil),
                W = al_nth(0, al_car(Fr)),
                D = al_nth(1, al_car(Fr)),
                xa_be_leaf_rw_put_blk(
                    al_cdr(Fr),
                    xa_be_leaf_rb_mk(
                        Bn,
                        xa_be_leaf_rb_params(B),
                        xa_append_fast(
                            Is,
                            [
                                xa_be_leaf_rw_mk(W, "i64", "l.val.bits", [[var, V]]),
                                xa_be_leaf_rw_mk(D, "i64", "l.sar", [[var, W], ['imm-i', 3]])
                            ]
                        ),
                        xa_air_mk_term("ret", [[var, D]], nil, nil),
                        xa_be_leaf_rb_attrs(B)
                    )
                );
                false -> xa_be_leaf_rw_r6_chk(Ref, Bn, B, V, Plan)
            end
        end
    end.

%% Range-checked conversion: block bn ends `br ck ok bail`, `ok` returns the converted word, `bail` is cold
%% `(trap "leaf_bail")`.
xa_be_leaf_rw_r6_chk(Ref, Bn, B, V, Plan) ->
    SarP = (al_car(Plan) =:= 'chk-sar'),
    Fr = xa_be_leaf_rw_freshes(Ref, [(Bn ++ "_rcw"), (Bn ++ "_rcd"), (Bn ++ "_rok"), (Bn ++ "_rbail")], nil),
    W = al_nth(0, al_car(Fr)),
    D = al_nth(1, al_car(Fr)),
    Okn = al_nth(2, al_car(Fr)),
    Bln = al_nth(3, al_car(Fr)),
    X = case al_truthy(SarP) of
        true -> [var, W];
        false -> [var, V]
    end,
    Ci = xa_be_leaf_rw_chk_insts(
        al_cdr(Fr),
        Bn,
        X,
        case (al_car(Plan) =:= 'chk-u') of
            true -> nil;
            false -> al_nth(1, Plan)
        end,
        case (al_car(Plan) =:= 'chk-u') of
            true -> al_nth(1, Plan);
            false -> al_nth(2, Plan)
        end
    ),
    Pre = case al_truthy(SarP) of
        true -> [xa_be_leaf_rw_mk(W, "i64", "l.val.bits", [[var, V]])];
        false -> nil
    end,
    R1 = xa_be_leaf_rw_put_blk(
        al_nth(0, Ci),
        xa_be_leaf_rb_mk(
            Bn,
            xa_be_leaf_rb_params(B),
            xa_append_fast(xa_be_leaf_rb_insts(B), xa_append_fast(Pre, al_nth(1, Ci))),
            xa_air_mk_term("br", [[var, al_nth(2, Ci)], ['blk-ref', Okn, nil], ['blk-ref', Bln, nil]], nil, nil),
            xa_be_leaf_rb_attrs(B)
        )
    ),
    R2 = xa_be_leaf_rw_put_blk(
        R1,
        xa_be_leaf_rb_mk(
            Okn,
            nil,
            case al_truthy(SarP) of
                true -> [xa_be_leaf_rw_mk(D, "i64", "l.sar", [[var, W], ['imm-i', 3]])];
                false -> nil
            end,
            xa_air_mk_term(
                "ret",
                [
                    case al_truthy(SarP) of
                        true -> [var, D];
                        false -> [var, V]
                    end
                ],
                nil,
                nil
            ),
            nil
        )
    ),
    R3 = xa_be_leaf_rw_put_blk(R2, xa_be_leaf_rb_mk(Bln, nil, nil, xa_be_leaf_rw_bail_term(), ["cold"])),
    xa_be_leaf_rw_conv_add(
        xa_be_leaf_rw_log(
            xa_be_leaf_rw_log(
                al_put(R3, "order", xa_be_leaf_rw_splice(maps:get("order", R3, nil), Bn, [Bn, Okn, Bln])),
                [r0, Bln, bail]
            ),
            [r6ok, Okn]
        ),
        Okn
    ).

%% Mark ret block bn converted.
xa_be_leaf_rw_conv_add(Ref, Bn) ->
    al_put(Ref, "conv", al_put(case al_null(maps:get("conv", Ref, nil)) of
    true -> #{};
    false -> maps:get("conv", Ref, nil)
end, Bn, true)).

%% Ret blocks of ref, in order.
xa_be_leaf_rw_ret_blks(Ref, Ns) ->
    xa_be_leaf_rw_ret_blks_acc(Ref, Ns, nil).

xa_be_leaf_rw_ret_blks_acc(Ref, Ns, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false -> case (xa_be_leaf_rw_top(xa_be_leaf_rw_blk(Ref, al_car(Ns))) =:= "ret") of
            true -> xa_be_leaf_rw_ret_blks_acc(Ref, al_cdr(Ns), al_cons(al_car(Ns), Acc));
            false -> xa_be_leaf_rw_ret_blks_acc(Ref, al_cdr(Ns), Acc)
        end
    end.

%% True when the ret operand of block bn has the uniform type ty.
xa_be_leaf_rw_ret_ty_ok_p(Ref, Bn, Ty) ->
    Ta = xa_air_term_args(xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, Bn))),
    O = case (is_list(Ta) andalso Ta =/= []) of
        true -> al_car(Ta);
        false -> nil
    end,
    case (is_list(Ta) andalso Ta =/= []) of
        true ->
            case al_null(al_cdr(Ta)) of
                true ->
                    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'imm-i')) of
                        true -> (Ty =:= "i64");
                        false -> case al_truthy(xa_be_leaf_rw_vname(O)) of
                            true -> (xa_be_leaf_rw_ty(Ref, xa_be_leaf_rw_vname(O)) =:= Ty);
                            false -> nil
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% (R6, final) Once every reachable `ret` is converted, the function return type becomes the uniform type.
xa_be_leaf_rw_r6_final(Ref) ->
    Ty = xa_be_leaf_rw_uniform_ret(maps:get("cret", Ref, nil)),
    Rb = xa_be_leaf_rw_ret_blks(Ref, maps:get("order", Ref, nil)),
    Conv = case al_null(maps:get("conv", Ref, nil)) of
        true -> #{};
        false -> maps:get("conv", Ref, nil)
    end,
    case ((is_list(Rb) andalso Rb =/= []) andalso al_truthy(xa_be_leaf_rw_all_conv_p(Ref, Rb, Conv, Ty))) of
        true -> xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(al_put(Ref, "rets", [Ty]), [r6, final, Ty]));
        false -> fail
    end.

xa_be_leaf_rw_all_conv_p(Ref, Rb, Conv, Ty) ->
    case (Rb =:= nil orelse Rb =:= []) of
        true -> true;
        false -> case (maps:is_key(al_car(Rb), Conv) andalso
            al_truthy(xa_be_leaf_rw_ret_ty_ok_p(Ref, al_car(Rb), Ty))) of
            true -> xa_be_leaf_rw_all_conv_p(Ref, al_cdr(Rb), Conv, Ty);
            false -> nil
        end
    end.

%% Instruction attrs without keys ks.
xa_be_leaf_rw_attrs_rm(As, Ks) ->
    xa_be_leaf_rw_attrs_rm_acc(As, Ks, nil).

xa_be_leaf_rw_attrs_rm_acc(As, Ks, Acc) ->
    case (As =:= nil orelse As =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(As)) andalso al_truthy(member(al_str(al_car(al_car(As))), Ks))) of
            true -> xa_be_leaf_rw_attrs_rm_acc(al_cdr(As), Ks, Acc);
            false -> case al_truthy(member(al_str(al_car(As)), Ks)) of
                true -> xa_be_leaf_rw_attrs_rm_acc(al_cdr(As), Ks, Acc);
                false -> xa_be_leaf_rw_attrs_rm_acc(al_cdr(As), Ks, al_cons(al_car(As), Acc))
            end
        end
    end.

%% Flip an integer compare opcode when swapping operands `(imm op x) -> (x op' imm)`.
xa_be_leaf_rw_swap_cmp(Op) ->
    case (Op =:= "l.eq") of
        true -> "l.eq";
        false -> case (Op =:= "l.ne") of
            true -> "l.ne";
            false -> case (Op =:= "l.lt") of
                true -> "l.gt";
                false -> case (Op =:= "l.le") of
                    true -> "l.ge";
                    false -> case (Op =:= "l.gt") of
                        true -> "l.lt";
                        false -> case (Op =:= "l.ge") of
                            true -> "l.le";
                            false -> case (Op =:= "l.ult") of
                                true -> "l.ugt";
                                false -> case (Op =:= "l.ule") of
                                    true -> "l.uge";
                                    false -> case (Op =:= "l.ugt") of
                                        true -> "l.ult";
                                        false -> case (Op =:= "l.uge") of
                                            true -> "l.ule";
                                            false -> ""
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

%% Branch slot (`1` true edge, `2` false edge, or nil) of `(op x (imm-i k))` that proves 64-bit `x != 0`, restricted
%% to immediate bounds lowered directly by x86-64 `cmp r, i32` / `test r, r` and AArch64 `cmp-i`/`cmn-i`/`cbz`/`tbz`.
%% For `l.ne`/`l.eq` against 0, matches full-width zero tests; for ordered compares against small signed 32-bit
%% immediates, matches exact sign/range proofs (`x > c >= 0`, `x >= c >= 1`, `x < c <= 0`, `x <= c <= -1`, `u(x) > u`,
%% `u(x) >= u >= 1`) that both MIR verifiers independently re-verify on the final post-peephole machine stream.
xa_be_leaf_rw_w2_slot(Op, K) ->
    W = xa_be_leaf_iv_word(K),
    S = al_car(W),
    U = al_cdr(W),
    I32P = ((S >= -2147483648) andalso (S =< 2147483647)),
    case ((Op =:= "l.ne") andalso (U == 0)) of
        true -> 1;
        false -> case ((Op =:= "l.eq") andalso (U == 0)) of
            true -> 2;
            false -> case (not al_truthy(I32P)) of
                true -> nil;
                false -> case ((Op =:= "l.gt") andalso (S >= 0)) of
                    true -> 1;
                    false -> case ((Op =:= "l.gt") andalso (S =< -1)) of
                        true -> 2;
                        false -> case ((Op =:= "l.le") andalso (S >= 0)) of
                            true -> 2;
                            false -> case ((Op =:= "l.le") andalso (S =< -1)) of
                                true -> 1;
                                false -> case ((Op =:= "l.ge") andalso (S >= 1)) of
                                    true -> 1;
                                    false -> case ((Op =:= "l.ge") andalso (S =< 0)) of
                                        true -> 2;
                                        false -> case ((Op =:= "l.lt") andalso (S =< 0)) of
                                            true -> 1;
                                            false -> case ((Op =:= "l.lt") andalso (S >= 1)) of
                                                true -> 2;
                                                false -> case (Op =:= "l.ugt") of
                                                    true -> 1;
                                                    false -> case (Op =:= "l.ule") of
                                                        true -> 2;
                                                        false -> case ((Op =:= "l.uge") andalso (U >= 1)) of
                                                            true -> 1;
                                                            false -> case ((Op =:= "l.ult") andalso (U >= 1)) of
                                                                true -> 2;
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
            end
        end
    end.

%% Extract `(x-name . nz-slot)` from a 64-bit compare instruction ci against an immediate proving `x != 0`, or nil.
xa_be_leaf_rw_w2_cmp(Ci) ->
    Op = case al_truthy(Ci) of
        true -> xa_be_leaf_rw_op(Ci);
        false -> ""
    end,
    As = case al_truthy(Ci) of
        true -> xa_air_inst_args(Ci);
        false -> nil
    end,
    A0 = case (is_list(As) andalso As =/= []) of
        true -> al_car(As);
        false -> nil
    end,
    A1 = case ((is_list(As) andalso As =/= []) andalso al_pairp(al_cdr(As))) of
        true -> al_nth(1, As);
        false -> nil
    end,
    case (al_truthy(xa_be_leaf_rw_vname(A0)) andalso
        (is_list(A1) andalso A1 =/= []) andalso
        (al_car(A1) =:= 'imm-i') andalso
        is_number(al_nth(1, A1))) of
        true -> Sl = xa_be_leaf_rw_w2_slot(Op, al_nth(1, A1)),
        case al_truthy(Sl) of
            true -> al_cons(xa_be_leaf_rw_vname(A0), Sl);
            false -> nil
        end;
        false -> case (al_truthy(xa_be_leaf_rw_vname(A1)) andalso
            (is_list(A0) andalso A0 =/= []) andalso
            (al_car(A0) =:= 'imm-i') andalso
            is_number(al_nth(1, A0))) of
            true -> Sl_1 = xa_be_leaf_rw_w2_slot(xa_be_leaf_rw_swap_cmp(Op), al_nth(1, A0)),
            case al_truthy(Sl_1) of
                true -> al_cons(xa_be_leaf_rw_vname(A1), Sl_1);
                false -> nil
            end;
            false -> nil
        end
    end.

%% W2 witness of divisor dv at block dbn: a surviving nonzero compare (`l.ne`/`l.eq` 0, or ordered nonzero compare
%% `l.gt`/`l.le`/`l.ge`/`l.lt`/`l.ugt`/`l.ule`/`l.uge`/`l.ult` against a signed 32-bit immediate) on a word congruent
%% to dv itself, or on a word w with `Z(w)` and `dv = (l.sar w' 3)` (w, w' congruent), whose nonzero-edge target has
%% that single incoming reference and dominates dbn. Returns `('w2 . sar-p)` or nil.
xa_be_leaf_rw_w2(Ref, An, Dbn, Dv) ->
    xa_be_leaf_rw_w2_ns(Ref, An, Dbn, Dv, maps:get("order", Ref, nil)).

xa_be_leaf_rw_w2_ns(Ref, An, Dbn, Dv, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false ->
            R = xa_be_leaf_rw_w2_at(Ref, An, Dbn, Dv, al_car(Ns)),
            case al_truthy(R) of
                true -> R;
                false -> xa_be_leaf_rw_w2_ns(Ref, An, Dbn, Dv, al_cdr(Ns))
            end
    end.

xa_be_leaf_rw_w2_at(Ref, An, Dbn, Dv, Tn) ->
    B = xa_be_leaf_rw_blk(Ref, Tn),
    Ta = case (xa_be_leaf_rw_top(B) =:= "br") of
        true -> xa_air_term_args(xa_be_leaf_rb_term(B));
        false -> nil
    end,
    Ci = case al_truthy(Ta) of
        true -> xa_be_leaf_rw_dinst(Ref, xa_be_leaf_rw_vname(al_car(Ta)));
        false -> nil
    end,
    Cm = xa_be_leaf_rw_w2_cmp(Ci),
    X = case al_truthy(Cm) of
        true -> al_car(Cm);
        false -> nil
    end,
    Sl = case al_truthy(Cm) of
        true -> al_cdr(Cm);
        false -> nil
    end,
    Nz = case al_truthy(Sl) of
        true -> al_nth(1, al_nth(Sl, Ta));
        false -> nil
    end,
    Cfg = case (An =:= fail) of
        true -> nil;
        false -> maps:get("cfg", An, nil)
    end,
    DirP = case al_truthy(X) of
        true ->
            case al_truthy(Cfg) of
                true ->
                    ((X =:= Dv) orelse (xa_be_leaf_iv_ckey(Cfg, X) =:= xa_be_leaf_iv_ckey(Cfg, Dv)));
                false -> nil
            end;
        false -> nil
    end,
    Si = case al_truthy(DirP) of
        true -> nil;
        false -> xa_be_leaf_rw_dop(Ref, Dv, "l.sar")
    end,
    SarP = case al_truthy(X) of
        true ->
            case al_truthy(Cfg) of
                true ->
                    case al_truthy(Si) of
                        true ->
                            case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Si, 1), 3)) of
                                true ->
                                    case al_truthy(xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Si, 0))) of
                                        true ->
                                            case (xa_be_leaf_iv_ckey(Cfg, X) =:= xa_be_leaf_iv_ckey(Cfg, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Si, 0)))) of
                                                true ->
                                                    xa_be_leaf_iv_z(xa_be_leaf_rw_av(An, Tn, [var, X]));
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
    case (al_truthy(Nz) andalso
        al_truthy(Cfg) andalso
        (al_truthy(DirP) orelse al_truthy(SarP)) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Nz, Tn, Sl)) andalso
        al_truthy(xa_be_leaf_iv_bidx(An, Nz)) andalso
        al_truthy(xa_be_leaf_iv_bidx(An, Dbn)) andalso
        al_truthy(xa_be_leaf_iv_dom_p(
            maps:get("idom", An, nil),
            xa_be_leaf_iv_bidx(An, Nz),
            xa_be_leaf_iv_bidx(An, Dbn)
        ))) of
        true -> al_cons(w2, SarP);
        false -> nil
    end.

%% Index of candidate W2 nonzero-branch witnesses `ckey(x) -> list of (tn nz-bidx x sl)` under analysis an:
%% walks `order` checking `single-entry-p` (constant for 0/1 pred at this two-edge `br` site; in general `refs-to`
%% avoids an `order` scan for 0/1 distinct pred while inspecting terminator edges, and scans `order` on multi-pred joins).
xa_be_leaf_rw_w2_index(Ref, An) ->
    case (An =:= fail) of
        true -> #{};
        false -> xa_be_leaf_rw_w2i_ns(Ref, An, maps:get("cfg", An, nil), maps:get("order", Ref, nil), #{})
    end.

xa_be_leaf_rw_w2i_ns(Ref, An, Cfg, Ns, Wm) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Wm;
        false ->
            Tn = al_car(Ns),
            B = xa_be_leaf_rw_blk(Ref, Tn),
            Ta = case (al_truthy(B) andalso (xa_be_leaf_rw_top(B) =:= "br")) of
                true -> xa_air_term_args(xa_be_leaf_rb_term(B));
                false -> nil
            end,
            Ci = case al_truthy(Ta) of
                true -> xa_be_leaf_rw_dinst(Ref, xa_be_leaf_rw_vname(al_car(Ta)));
                false -> nil
            end,
            Cm = xa_be_leaf_rw_w2_cmp(Ci),
            X = case al_truthy(Cm) of
                true -> al_car(Cm);
                false -> nil
            end,
            Sl = case al_truthy(Cm) of
                true -> al_cdr(Cm);
                false -> nil
            end,
            Nz = case al_truthy(Sl) of
                true -> al_nth(1, al_nth(Sl, Ta));
                false -> nil
            end,
            Nzbi = case (al_truthy(Nz) andalso al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Nz, Tn, Sl))) of
                true -> xa_be_leaf_iv_bidx(An, Nz);
                false -> nil
            end,
            case al_truthy(Nzbi) of
                true ->
                    K = xa_be_leaf_iv_ckey(Cfg, X),
                    E = [Tn, Nzbi, X, Sl],
                    Wm1 = al_put(Wm, K, al_cons(E, case maps:is_key(K, Wm) of
    true -> maps:get(K, Wm, nil);
    false -> nil
end)),
                    xa_be_leaf_rw_w2i_ns(Ref, An, Cfg, al_cdr(Ns), Wm1);
                false -> xa_be_leaf_rw_w2i_ns(Ref, An, Cfg, al_cdr(Ns), Wm)
            end
    end.

%% Indexed W2 lookup for divisor dv at block dbn via `wm` (walks `idom` in `xa-be-leaf-iv-dom-p` per candidate): returns `('w2 . sar-p)` or nil.
xa_be_leaf_rw_w2_wm(Ref, An, Wm, Dbn, Dv) ->
    Dbi = case (An =:= fail) of
        true -> nil;
        false -> xa_be_leaf_iv_bidx(An, Dbn)
    end,
    case (Dbi =:= nil orelse Dbi =:= []) of
        true -> nil;
        false ->
            Cfg = maps:get("cfg", An, nil),
            Idom = maps:get("idom", An, nil),
            Dk = xa_be_leaf_iv_ckey(Cfg, Dv),
            DHit = case maps:is_key(Dk, Wm) of
                true -> xa_be_leaf_rw_w2i_hit(An, Idom, Dbi, maps:get(Dk, Wm, nil), nil);
                false -> nil
            end,
            case al_truthy(DHit) of
                true -> [w2];
                false ->
                    Si = xa_be_leaf_rw_dop(Ref, Dv, "l.sar"),
                    V0 = case (al_truthy(Si) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Si, 1), 3))) of
                        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Si, 0));
                        false -> nil
                    end,
                    Sk = case al_truthy(V0) of
                        true -> xa_be_leaf_iv_ckey(Cfg, V0);
                        false -> nil
                    end,
                    case (al_truthy(Sk) andalso
                        maps:is_key(Sk, Wm) andalso
                        al_truthy(xa_be_leaf_rw_w2i_hit(An, Idom, Dbi, maps:get(Sk, Wm, nil), true))) of
                        true -> al_cons(w2, true);
                        false -> nil
                    end
            end
    end.

xa_be_leaf_rw_w2i_hit(An, Idom, Dbi, Es, NeedZ) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            E = al_car(Es),
            case al_truthy(xa_be_leaf_iv_dom_p(Idom, al_nth(1, E), Dbi)) of
                true ->
                    case (not al_truthy(NeedZ)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_be_leaf_iv_z(xa_be_leaf_rw_av(An, al_nth(0, E), [var, al_nth(2, E)]))
                    end;
                false -> nil
            end
        end) of
            true -> al_nth(0, al_car(Es));
            false -> xa_be_leaf_rw_w2i_hit(An, Idom, Dbi, al_cdr(Es), NeedZ)
        end
    end.

%% Return the SOLE W2 witness block name `tn` for divisor dv at block dbn via `wm` (walks `idom` per candidate), or nil when 0 or >= 2.
xa_be_leaf_rw_w2_sole_wm(Ref, An, Wm, Dbn, Dv) ->
    Dbi = case (An =:= fail) of
        true -> nil;
        false -> xa_be_leaf_iv_bidx(An, Dbn)
    end,
    case (Dbi =:= nil orelse Dbi =:= []) of
        true -> nil;
        false ->
            Cfg = maps:get("cfg", An, nil),
            Idom = maps:get("idom", An, nil),
            Dk = xa_be_leaf_iv_ckey(Cfg, Dv),
            Acc1 = case maps:is_key(Dk, Wm) of
                true -> xa_be_leaf_rw_w2i_collect(An, Idom, Dbi, maps:get(Dk, Wm, nil), nil, nil);
                false -> nil
            end,
            case ((is_list(Acc1) andalso Acc1 =/= []) andalso al_pairp(al_cdr(Acc1))) of
                true -> nil;
                false ->
                    Si = xa_be_leaf_rw_dop(Ref, Dv, "l.sar"),
                    V0 = case (al_truthy(Si) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Si, 1), 3))) of
                        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Si, 0));
                        false -> nil
                    end,
                    Sk = case al_truthy(V0) of
                        true -> xa_be_leaf_iv_ckey(Cfg, V0);
                        false -> nil
                    end,
                    Acc2 = case (al_truthy(Sk) andalso maps:is_key(Sk, Wm)) of
                        true -> xa_be_leaf_rw_w2i_collect(An, Idom, Dbi, maps:get(Sk, Wm, nil), true, Acc1);
                        false -> Acc1
                    end,
                    case ((is_list(Acc2) andalso Acc2 =/= []) andalso al_null(al_cdr(Acc2))) of
                        true -> al_car(Acc2);
                        false -> nil
                    end
            end
    end.

xa_be_leaf_rw_w2i_collect(An, Idom, Dbi, Es, NeedZ, Acc) ->
    case ((Es =:= nil orelse Es =:= []) orelse
        ((is_list(Acc) andalso Acc =/= []) andalso al_pairp(al_cdr(Acc)))) of
        true -> Acc;
        false -> case al_truthy(begin
            E = al_car(Es),
            case (not al_truthy(member(al_nth(0, E), Acc))) of
                true ->
                    case al_truthy(xa_be_leaf_iv_dom_p(Idom, al_nth(1, E), Dbi)) of
                        true ->
                            case (not al_truthy(NeedZ)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_be_leaf_iv_z(xa_be_leaf_rw_av(An, al_nth(0, E), [var, al_nth(2, E)]))
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> xa_be_leaf_rw_w2i_collect(An, Idom, Dbi, al_cdr(Es), NeedZ, al_cons(al_nth(0, al_car(Es)), Acc));
            false -> xa_be_leaf_rw_w2i_collect(An, Idom, Dbi, al_cdr(Es), NeedZ, Acc)
        end
    end.

%% Indexed W1/W2 divisor witness derivation using precomputed `wm`.
xa_be_leaf_rw_div_wit_wm(Ref, An, Wm, Dbn, I) ->
    Op = case al_truthy(I) of
        true -> xa_be_leaf_rw_op(I);
        false -> ""
    end,
    case (not (al_truthy(I) andalso
        al_truthy(xa_be_x64_leaf_in_p(Op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) andalso
        (xa_be_leaf_rw_dty(I) =:= "i64"))) of
        true -> nil;
        false ->
            Dvo = xa_be_leaf_rw_arg(I, 1),
            W1 = ((is_list(Dvo) andalso Dvo =/= []) andalso
                (al_car(Dvo) =:= 'imm-i') andalso
                is_number(al_nth(1, Dvo)) andalso
                (not (al_cdr(xa_be_leaf_iv_word(al_nth(1, Dvo))) == 0))),
            case al_truthy(W1) of
                true -> al_cons(w1, al_cdr(xa_be_leaf_iv_word(al_nth(1, Dvo))));
                false -> case ((not (An =:= fail)) andalso al_truthy(xa_be_leaf_rw_vname(Dvo))) of
                    true -> xa_be_leaf_rw_w2_wm(Ref, An, Wm, Dbn, xa_be_leaf_rw_alias_src(Ref, xa_be_leaf_rw_vname(Dvo), 8));
                    false -> nil
                end
            end
    end.

%% Shared W1/W2 divisor witness derivation for a 64-bit integer division instruction `i` in block `dbn` of `ref`:
%% returns `('w1 . u)` (u nonzero normalized word), `('w2 . sar-p)`, or nil.
xa_be_leaf_rw_div_wit(Ref, An, Dbn, I) ->
    Op = case al_truthy(I) of
        true -> xa_be_leaf_rw_op(I);
        false -> ""
    end,
    case (not (al_truthy(I) andalso
        al_truthy(xa_be_x64_leaf_in_p(Op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) andalso
        (xa_be_leaf_rw_dty(I) =:= "i64"))) of
        true -> nil;
        false ->
            Dvo = xa_be_leaf_rw_arg(I, 1),
            W1 = ((is_list(Dvo) andalso Dvo =/= []) andalso
                (al_car(Dvo) =:= 'imm-i') andalso
                is_number(al_nth(1, Dvo)) andalso
                (not (al_cdr(xa_be_leaf_iv_word(al_nth(1, Dvo))) == 0))),
            case al_truthy(W1) of
                true -> al_cons(w1, al_cdr(xa_be_leaf_iv_word(al_nth(1, Dvo))));
                false -> case ((not (An =:= fail)) andalso al_truthy(xa_be_leaf_rw_vname(Dvo))) of
                    true -> xa_be_leaf_rw_w2(Ref, An, Dbn, xa_be_leaf_rw_alias_src(Ref, xa_be_leaf_rw_vname(Dvo), 8));
                    false -> nil
                end
            end
    end.

%% The divisor value itself through single-source block parameters (a non-entry parameter every incoming reference
%% of which passes the same SSA value is that value).
xa_be_leaf_rw_alias_src(Ref, Nm, Fuel) ->
    D = xa_be_leaf_rw_def(Ref, Nm),
    Src = case (al_truthy(D) andalso
        (al_cdr(D) =:= param) andalso
        (not (al_car(D) =:= al_car(maps:get("order", Ref, nil)))) andalso
        (Fuel > 0)) of
        true ->
            xa_be_leaf_rw_single_src(
                xa_be_leaf_rw_refs_to(Ref, al_car(D)),
                xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(xa_be_leaf_rw_blk(Ref, al_car(D))), Nm, 0),
                nil
            );
        false -> nil
    end,
    case al_truthy(Src) of
        true -> xa_be_leaf_rw_alias_src(Ref, Src, al_wrap((Fuel - 1)));
        false -> Nm
    end.

xa_be_leaf_rw_single_src(Rs, J, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false -> case al_truthy(begin
            A = xa_be_leaf_rw_vname(al_nth(J, al_nth(2, al_car(Rs)))),
            case al_truthy(A) of
                true ->
                    ((Acc =:= nil orelse Acc =:= []) orelse (A =:= Acc));
                false -> nil
            end
        end) of
            true -> xa_be_leaf_rw_single_src(al_cdr(Rs), J, xa_be_leaf_rw_vname(al_nth(J, al_nth(2, al_car(Rs)))));
            false -> nil
        end
    end.

%% (R9) Strip every `"u32"` attribute from division dn and attach `(attr nz t)` only with a re-derived full-width
%% witness (inherited `"nz"` is never trusted). Records the witness for the MIR verifier: `('w1 . u)` with u the
%% normalized nonzero divisor word, or `('w2 . sar-p)`.
xa_be_leaf_rw_r9(Ref, Dn) ->
    Ra = xa_be_leaf_rw_an(Ref),
    Ref1 = al_car(Ra),
    An = al_cdr(Ra),
    D = xa_be_leaf_rw_def(Ref1, Dn),
    I = case (al_truthy(D) andalso (not (al_cdr(D) =:= param))) of
        true -> al_cdr(D);
        false -> nil
    end,
    Op = case al_truthy(I) of
        true -> xa_be_leaf_rw_op(I);
        false -> ""
    end,
    case ((I =:= nil orelse I =:= []) orelse
        (not al_truthy(xa_be_x64_leaf_in_p(Op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"]))) orelse
        (not (xa_be_leaf_rw_dty(I) =:= "i64"))) of
        true -> fail;
        false ->
            Wit = xa_be_leaf_rw_div_wit(Ref1, An, al_car(D), I),
            As = xa_be_leaf_rw_attrs_rm(xa_air_inst_attrs(I), ["u32", "nz"]),
            Ni = xa_air_mk_inst(
                xa_air_inst_dsts(I),
                xa_air_inst_op(I),
                xa_air_inst_args(I),
                xa_air_inst_facts(I),
                xa_air_inst_src(I),
                case al_truthy(Wit) of
                    true -> xa_append_fast(As, [["nz", true]]);
                    false -> As
                end
            ),
            xa_be_leaf_rw_log(
                al_put(xa_be_leaf_rw_repl_inst(Ref1, al_car(D), I, Ni), "nz", al_put(case al_null(maps:get("nz", Ref1, nil)) of
                    true -> #{};
                    false -> maps:get("nz", Ref1, nil)
                end, Dn, case al_truthy(Wit) of
                    true -> Wit;
                    false -> none
                end)),
                [
                    r9,
                    Dn,
                    case al_truthy(Wit) of
                        true -> al_car(Wit);
                        false -> none
                    end
                ]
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

