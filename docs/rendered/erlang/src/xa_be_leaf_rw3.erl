% [Alien pure view (erlang) | 180 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_leaf_rw_av/3, xa_be_leaf_rw_r3_cold_call/2, xa_be_leaf_rw_r3_match/2, xa_be_leaf_rw_r3_match_load/7, xa_be_leaf_rw_ffok_x/3, xa_be_leaf_rw_fits_i64_w/3, xa_be_leaf_rw_load_addr/2, xa_be_leaf_rw_zkey/4, xa_be_leaf_rw_zkey_f/5, xa_be_leaf_rw_addr_safe_p/6, xa_be_leaf_rw_r3_safe_p/3, xa_be_leaf_rw_sum_guard_p/6, xa_be_leaf_rw_sum_guard_ns/7, xa_be_leaf_rw_sum_guard_is/7, xa_be_leaf_rw_int_guards_all/2, xa_be_leaf_rw_iga_ns/4, xa_be_leaf_rw_r3eq_const/2, xa_be_leaf_rw_r3eq_cold/4, xa_be_leaf_rw_r3eq_cold_scan/6, xa_be_leaf_rw_r3eq_fast_cmp/5, xa_be_leaf_rw_r3eq_fc_scan/5, xa_be_leaf_rw_r3eq_ret_sel/2, xa_be_leaf_rw_r3eq_false_eq_p/5, xa_be_leaf_rw_r3eq_at/5, xa_be_leaf_rw_r3eq_all/4, xa_be_leaf_rw_r3eq_all_ns/6, xa_be_leaf_rw_r3eq_cold_p/4, xa_be_leaf_rw_r3eq_at_anyw_p/5, xa_be_leaf_rw_r3eq_apply_all/3, xa_be_leaf_rw_r3_closure/6, xa_be_leaf_rw_r3_closure_t/9, xa_be_leaf_rw_r3eq_tags/2, xa_be_leaf_rw_r3/2, xa_be_leaf_rw_rp_all/3, xa_be_leaf_rw_fold_guards/2, xa_be_leaf_rw_r3_apply/5, xa_be_leaf_rw_r3_chain/3, xa_be_leaf_rw_r3w_cold_call/2, xa_be_leaf_rw_r3w_jmp_p/2, xa_be_leaf_rw_store_addr/2, xa_be_leaf_rw_r3w_only_store/2, xa_be_leaf_rw_r3w_raw/5, xa_be_leaf_rw_r3w_split/4, xa_be_leaf_rw_r3w_match/3, xa_be_leaf_rw_r3w_i64/5, xa_be_leaf_rw_r3w_u64be/6, xa_be_leaf_rw_r3w_tag_br/3, xa_be_leaf_rw_r3w_pre_p/2, xa_be_leaf_rw_r3w/2, xa_be_leaf_rw_r5/2, xa_be_leaf_rw_u64_box_sym_p/1, xa_be_leaf_rw_r5u/2, xa_be_leaf_rw_u64_const/2, xa_be_leaf_rw_r5u64_boxes/3, xa_be_leaf_rw_r5u64_boxes_is/3, xa_be_leaf_rw_r5u64_op/4, xa_be_leaf_rw_r5u64_seed/2, xa_be_leaf_rw_r5u64_grow/3, xa_be_leaf_rw_r5u64_grow_ns/4, xa_be_leaf_rw_r5u64_grow_is/4, xa_be_leaf_rw_r5u64_grow_ps/6, xa_be_leaf_rw_r5u64_args_ok_p/5, xa_be_leaf_rw_u64_lt0_match/3, xa_be_leaf_rw_u64_lt0_cold_p/4, xa_be_leaf_rw_u64_mod_match/4, xa_be_leaf_rw_u64_mod_find_wd/2, xa_be_leaf_rw_u64_mod_arms/8, xa_be_leaf_rw_u64_mod_hop/10, xa_be_leaf_rw_u64_mod_fchain/11, xa_be_leaf_rw_u64_mod_cold/3, xa_be_leaf_rw_u64_mod_fast_ok_p/2, xa_be_leaf_rw_u64_mod_unbox_p/3, xa_be_leaf_rw_u64_mod_div_op_p/4, xa_be_leaf_rw_u64_mod_imm/1, xa_be_leaf_rw_u64_mod_adj_p/5, xa_be_leaf_rw_u64_mod_mask_p/6, xa_be_leaf_rw_u64_mod_unfloor/4, xa_be_leaf_rw_u64_mod_sr_pow2_p/4, xa_be_leaf_rw_u64_mod_sr_gm_p/4, xa_be_leaf_rw_u64_mod_immk_p/3, xa_be_leaf_rw_u64_mod_shlk_q/3, xa_be_leaf_rw_u64_mod_gm_strip_sgn/4, xa_be_leaf_rw_u64_mod_fast_eq/5, xa_be_leaf_rw_r5u64_prune/4, xa_be_leaf_rw_r5u64_ret_ok_p/3, xa_be_leaf_rw_r5u64_keep/6, xa_be_leaf_rw_r5u64_prod_ok_p/4, xa_be_leaf_rw_r5u64_uses_ok_p/6, xa_be_leaf_rw_r5u64_w_ok_p/5, xa_be_leaf_rw_r5u64_sar_ok_p/4, xa_be_leaf_rw_r5u64_mod_blk_p/6, xa_be_leaf_rw_r5u64_lt_ok_p/3, xa_be_leaf_rw_r5u64_tag_ok_p/5, xa_be_leaf_rw_r5u64_tag_ss_p/6, xa_be_leaf_rw_r5u64_eq0_brs_p/5, xa_be_leaf_rw_r5u64_eq6_brs_p/3, xa_be_leaf_rw_r5u64_or_mod_p/4, xa_be_leaf_rw_r5u64_consumers/3, xa_be_leaf_rw_r5u64_cons_v/3, xa_be_leaf_rw_r5u64_words/2, xa_be_leaf_rw_r5u64_guards/3, xa_be_leaf_rw_r5u64_guard_has_p/2, xa_be_leaf_rw_r5u64_lt0s/3, xa_be_leaf_rw_r5u64_mods/4, xa_be_leaf_rw_r5u64_mods_sw/1, xa_be_leaf_rw_r5u64_bare_unbox/3, xa_be_leaf_rw_r5u64_wtags/3, xa_be_leaf_rw_r5u64_wt_sites/2, xa_be_leaf_rw_r5u64_edges/4, xa_be_leaf_rw_r5u64_eops/5, xa_be_leaf_rw_r5u64_eargs/6, xa_be_leaf_rw_r5u64_retype/4, xa_be_leaf_rw_r5u64_del_boxes/4, xa_be_leaf_rw_r5u64_rp/4, xa_be_leaf_rw_r5u64/1, xa_be_leaf_rw_bool_const/2, xa_be_leaf_rw_vb_op/2, xa_be_leaf_rw_r7/2, xa_be_leaf_rw_r7b_op/3, xa_be_leaf_rw_r7b_grow/2, xa_be_leaf_rw_r7b_grow_ns/3, xa_be_leaf_rw_r7b_grow_is/3, xa_be_leaf_rw_r7b_grow_ps/5, xa_be_leaf_rw_r7b_args_ok_p/4, xa_be_leaf_rw_r7b_prune/2, xa_be_leaf_rw_r7b_keep/4, xa_be_leaf_rw_r7b_prod_ok_p/3, xa_be_leaf_rw_r7b_uses_ok_p/4, xa_be_leaf_rw_r7b_words/3, xa_be_leaf_rw_r7b_words_v/3, xa_be_leaf_rw_r7b_edges/3, xa_be_leaf_rw_r7b_eops/4, xa_be_leaf_rw_r7b_eargs/5, xa_be_leaf_rw_r7b_retype/3, xa_be_leaf_rw_r7b/1, xa_be_leaf_rw_uniform_ret/1, xa_be_leaf_rw_ty/2, xa_be_leaf_rw_ret_class/4, xa_be_leaf_rw_r6_plan/2, xa_be_leaf_rw_r6_fx/3, xa_be_leaf_rw_s_in_p/3, xa_be_leaf_rw_r6_raw/3, xa_be_leaf_rw_freshes/3, xa_be_leaf_rw_mk/4, xa_be_leaf_rw_chk_insts/5, xa_be_leaf_rw_r6/2, xa_be_leaf_rw_r6_seed/1, xa_be_leaf_rw_r6_apply/5, xa_be_leaf_rw_r6_chk/5, xa_be_leaf_rw_conv_add/2, xa_be_leaf_rw_ret_blks/2, xa_be_leaf_rw_ret_blks_acc/3, xa_be_leaf_rw_ret_ty_ok_p/3, xa_be_leaf_rw_r6_final/1, xa_be_leaf_rw_all_conv_p/4, xa_be_leaf_rw_attrs_rm/2, xa_be_leaf_rw_attrs_rm_acc/3, xa_be_leaf_rw_swap_cmp/1, xa_be_leaf_rw_w2_slot/2, xa_be_leaf_rw_w2_cmp/1, xa_be_leaf_rw_w2/4, xa_be_leaf_rw_w2_ns/5, xa_be_leaf_rw_w2_at/5, xa_be_leaf_rw_w2_index/2, xa_be_leaf_rw_w2i_ns/5, xa_be_leaf_rw_w2_wm/5, xa_be_leaf_rw_w2i_hit/5, xa_be_leaf_rw_w2_sole_wm/5, xa_be_leaf_rw_w2i_collect/6, xa_be_leaf_rw_div_wit_wm/5, xa_be_leaf_rw_div_wit/4, xa_be_leaf_rw_alias_src/3, xa_be_leaf_rw_single_src/3, xa_be_leaf_rw_r9/2, xa_be_leaf_rw_r9g_split/3, xa_be_leaf_rw_r9g_pre_ok_p/4, xa_be_leaf_rw_r9g_sar_loop_p/4, xa_be_leaf_rw_r9g_w2_doms_sar_p/5, xa_be_leaf_rw_r9g_w2ds_ns/6, xa_be_leaf_rw_r9g/2]).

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

%% Collect EVERY `int` type guard on word w across ref's blocks (unlike `int-guard` which stops at the first).
xa_be_leaf_rw_int_guards_all(Ref, W) ->
    xa_be_leaf_rw_iga_ns(Ref, maps:get("order", Ref, nil), W, nil).

xa_be_leaf_rw_iga_ns(Ref, Ns, W, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            M = xa_be_leaf_rw_int_guard_at(Ref, al_car(Ns), W),
            xa_be_leaf_rw_iga_ns(
                Ref,
                al_cdr(Ns),
                W,
                case al_truthy(M) of
                    true -> al_cons(M, Acc);
                    false -> Acc
                end
            )
    end.

%% Exact constant operand key for R3-eq false-arm equivalence: `('imm . k)` for `(imm-i k)` or `(h.const (imm-i k))`,
%% `'nil` for `(h.const (imm-nil))`, else nil.
xa_be_leaf_rw_r3eq_const(Ref, O) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'imm-i') andalso is_number(al_nth(1, O))) of
        true -> al_cons(imm, al_nth(1, O));
        false -> case al_truthy(xa_be_leaf_rw_vname(O)) of
            true -> Hi = xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(O), "h.const"),
            A0 = case al_truthy(Hi) of
                true -> xa_be_leaf_rw_arg(Hi, 0);
                false -> nil
            end,
            case ((is_list(A0) andalso A0 =/= []) andalso
                (al_car(A0) =:= 'imm-i') andalso
                is_number(al_nth(1, A0)) andalso
                al_truthy(xa_be_leaf_iv_fix_p(al_nth(1, A0)))) of
                true -> al_cons(imm, al_nth(1, A0));
                false -> case ((is_list(A0) andalso A0 =/= []) andalso (al_car(A0) =:= 'imm-nil')) of
                    true -> nil;
                    false -> nil
                end
            end;
            false -> nil
        end
    end.

%% Match the `rt_b_num_eq` cold arm `cb` of an R3-eq diamond on carrier `r`: returns `(k ne-nm)` or nil.
xa_be_leaf_rw_r3eq_cold(Ref, Cb, R, SignedP) ->
    Hit = xa_be_leaf_rw_r3eq_cold_scan(Ref, xa_be_leaf_rb_insts(Cb), R, nil, nil, nil),
    case ((Hit =:= nil orelse Hit =:= []) orelse (Hit =:= fail)) of
        true -> nil;
        false ->
            K = al_nth(0, Hit),
            Ne = al_nth(1, Hit),
            case (is_number(K) andalso
                al_truthy(xa_be_leaf_iv_fix_p(K)) andalso
                (al_truthy(SignedP) orelse (K >= 0)) andalso
                al_truthy(Ne)) of
                true -> [K, Ne];
                false -> nil
            end
    end.

xa_be_leaf_rw_r3eq_cold_scan(Ref, Is, R, Call, Rb, Ne) ->
    case (Is =:= nil orelse Is =:= []) of
        true ->
            case (al_truthy(Call) andalso al_truthy(Rb) andalso al_truthy(Ne)) of
                true -> [al_car(Call), Ne];
                false -> nil
            end;
        false ->
            I = al_car(Is),
            Op = xa_be_leaf_rw_op(I),
            Rs = xa_be_leaf_rw_rt_sym(I),
            case ((Call =:= nil orelse Call =:= []) andalso
                (Rs =:= "rt_b_num_eq") andalso
                (xa_list_len(xa_air_inst_args(I)) =:= 3)) of
                true -> A1 = xa_be_leaf_rw_arg(I, 1),
                A2 = xa_be_leaf_rw_arg(I, 2),
                Ko = case al_truthy(xa_be_leaf_rw_var_p(A1, R)) of
                    true -> A2;
                    false -> case al_truthy(xa_be_leaf_rw_var_p(A2, R)) of
                        true -> A1;
                        false -> nil
                    end
                end,
                Kc = case al_truthy(Ko) of
                    true -> xa_be_leaf_rw_r3eq_const(Ref, Ko);
                    false -> nil
                end,
                case ((is_list(Kc) andalso Kc =/= []) andalso (al_car(Kc) =:= imm)) of
                    true -> xa_be_leaf_rw_r3eq_cold_scan(Ref, al_cdr(Is), R, al_cons(al_cdr(Kc), xa_be_leaf_rw_d0(I)), Rb, Ne);
                    false -> fail
                end;
                false -> case (not al_truthy(xa_be_leaf_rw_pure_p(I))) of
                    true -> fail;
                    false -> case (al_truthy(Call) andalso
                        (Rb =:= nil orelse Rb =:= []) andalso
                        (Op =:= "l.val.bits") andalso
                        al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), al_cdr(Call)))) of
                        true -> xa_be_leaf_rw_r3eq_cold_scan(Ref, al_cdr(Is), R, Call, xa_be_leaf_rw_d0(I), Ne);
                        false -> case (al_truthy(Rb) andalso
                            (Ne =:= nil orelse Ne =:= []) andalso
                            (Op =:= "l.ne") andalso
                            ((al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), Rb)) andalso
                                    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 7))) orelse
                                (al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 1), Rb)) andalso
                                    al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 0), 7))))) of
                            true -> xa_be_leaf_rw_r3eq_cold_scan(Ref, al_cdr(Is), R, Call, Rb, xa_be_leaf_rw_d0(I));
                            false -> xa_be_leaf_rw_r3eq_cold_scan(Ref, al_cdr(Is), R, Call, Rb, Ne)
                        end
                    end
                end
            end
    end.

%% Match `cmp = (l.eq w (imm-i 8*k))` (either order) in fast arm `fb` with NO other reads of `w` or `r`: returns `cmp-ins` or nil.
xa_be_leaf_rw_r3eq_fast_cmp(Ref, Fb, R, W, K) ->
    Hit = xa_be_leaf_rw_r3eq_fc_scan(xa_be_leaf_rb_insts(Fb), R, W, (8 * K), nil),
    case (al_truthy(Hit) andalso
        (not (Hit =:= fail)) andalso
        (xa_be_leaf_rw_count_ops(xa_air_term_args(xa_be_leaf_rb_term(Fb)), R, 0) =:= 0) andalso
        (xa_be_leaf_rw_count_ops(xa_air_term_args(xa_be_leaf_rb_term(Fb)), W, 0) =:= 0)) of
        true -> Hit;
        false -> nil
    end.

xa_be_leaf_rw_r3eq_fc_scan(Is, R, W, K8, Found) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Found;
        false ->
            I = al_car(Is),
            Op = xa_be_leaf_rw_op(I),
            As = xa_air_inst_args(I),
            case (not al_truthy(xa_be_leaf_rw_pure_p(I))) of
                true -> fail;
                false -> case ((Found =:= nil orelse Found =:= []) andalso
                    (Op =:= "l.eq") andalso
                    (xa_list_len(As) =:= 2) andalso
                    ((al_truthy(xa_be_leaf_rw_var_p(al_car(As), W)) andalso
                            al_truthy(xa_be_leaf_rw_imm_p(al_nth(1, As), K8))) orelse
                        (al_truthy(xa_be_leaf_rw_var_p(al_nth(1, As), W)) andalso
                            al_truthy(xa_be_leaf_rw_imm_p(al_car(As), K8))))) of
                    true -> xa_be_leaf_rw_r3eq_fc_scan(al_cdr(Is), R, W, K8, I);
                    false -> case ((xa_be_leaf_rw_count_ops(As, R, 0) > 0) orelse (xa_be_leaf_rw_count_ops(As, W, 0) > 0)) of
                        true -> fail;
                        false -> xa_be_leaf_rw_r3eq_fc_scan(al_cdr(Is), R, W, K8, Found)
                    end
                end
            end
    end.

%% Unwrap optional `(l.fix.word (l.shl sel 3))` around a `l.select` return value for R3-eq `"ret"` arm matching.
xa_be_leaf_rw_r3eq_ret_sel(Ref, O) ->
    Vn = xa_be_leaf_rw_vname(O),
    I0 = case al_truthy(Vn) of
        true -> xa_be_leaf_rw_dinst(Ref, Vn);
        false -> nil
    end,
    case (I0 =:= nil orelse I0 =:= []) of
        true -> nil;
        false -> case (xa_be_leaf_rw_op(I0) =:= "l.select") of
            true -> I0;
            false -> case (xa_be_leaf_rw_op(I0) =:= "l.fix.word") of
                true -> S1 = xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I0, 0)), "l.shl"),
                V2 = case (al_truthy(S1) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(S1, 1), 3))) of
                    true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(S1, 0));
                    false -> nil
                end,
                case al_truthy(V2) of
                    true -> xa_be_leaf_rw_dop(Ref, V2, "l.select");
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Verify false-case equivalence between fast arm `fb` (condition `fc`) and cold arm `cb` (condition `cc`).
xa_be_leaf_rw_r3eq_false_eq_p(Ref, Fb, Fc, Cb, Cc) ->
    Ft = xa_be_leaf_rw_top(Fb),
    Ct = xa_be_leaf_rw_top(Cb),
    Fta = xa_air_term_args(xa_be_leaf_rb_term(Fb)),
    Cta = xa_air_term_args(xa_be_leaf_rb_term(Cb)),
    case ((Ft =:= "br") andalso
        (Ct =:= "br") andalso
        al_truthy(xa_be_leaf_rw_var_p(al_car(Fta), Fc)) andalso
        al_truthy(xa_be_leaf_rw_var_p(al_car(Cta), Cc)) andalso
        (al_nth(2, Fta) =:= al_nth(2, Cta))) of
        true -> true;
        false -> case ((Ft =:= "jump") andalso
            (Ct =:= "jump") andalso
            (is_list(Fta) andalso Fta =/= []) andalso
            (is_list(Cta) andalso Cta =/= []) andalso
            (al_nth(1, al_car(Fta)) =:= al_nth(1, al_car(Cta))) andalso
            (xa_list_len(al_nth(2, al_car(Fta))) =:= 1) andalso
            (xa_list_len(al_nth(2, al_car(Cta))) =:= 1)) of
            true -> Sf = xa_be_leaf_rw_r3eq_ret_sel(Ref, al_car(al_nth(2, al_car(Fta)))),
            Sc = xa_be_leaf_rw_r3eq_ret_sel(Ref, al_car(al_nth(2, al_car(Cta)))),
            Fv = case (al_truthy(Sf) andalso al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Sf, 0), Fc))) of
                true -> xa_be_leaf_rw_r3eq_const(Ref, xa_be_leaf_rw_arg(Sf, 2));
                false -> nil
            end,
            Cv = case (al_truthy(Sc) andalso al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Sc, 0), Cc))) of
                true -> xa_be_leaf_rw_r3eq_const(Ref, xa_be_leaf_rw_arg(Sc, 2));
                false -> nil
            end,
            ((not (Fv =:= nil orelse Fv =:= [])) andalso (Fv =:= Cv));
            false -> case ((Ft =:= "ret") andalso
                (Ct =:= "ret") andalso
                (is_list(Fta) andalso Fta =/= []) andalso
                (is_list(Cta) andalso Cta =/= []) andalso
                al_null(al_cdr(Fta)) andalso
                al_null(al_cdr(Cta))) of
                true -> Sf_1 = xa_be_leaf_rw_r3eq_ret_sel(Ref, al_car(Fta)),
                Sc_1 = xa_be_leaf_rw_r3eq_ret_sel(Ref, al_car(Cta)),
                Fv_1 = case (al_truthy(Sf_1) andalso al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Sf_1, 0), Fc))) of
                    true -> xa_be_leaf_rw_r3eq_const(Ref, xa_be_leaf_rw_arg(Sf_1, 2));
                    false -> nil
                end,
                Cv_1 = case (al_truthy(Sc_1) andalso al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Sc_1, 0), Cc))) of
                    true -> xa_be_leaf_rw_r3eq_const(Ref, xa_be_leaf_rw_arg(Sc_1, 2));
                    false -> nil
                end,
                ((not (Fv_1 =:= nil orelse Fv_1 =:= [])) andalso (Fv_1 =:= Cv_1));
                false -> nil
            end
        end
    end.

%% Match a tag-guarded fixnum-constant equality diamond headed by `hn` on wide-read carrier `r` (word `w`):
%% returns `(hn fn cn n1 tr cmp-ins k tn c0 g1)` or nil.
xa_be_leaf_rw_r3eq_at(Ref, Hn, R, W, SignedP) ->
    H = xa_be_leaf_rw_blk(Ref, Hn),
    Ta = case (al_truthy(H) andalso (xa_be_leaf_rw_top(H) =:= "br")) of
        true -> xa_air_term_args(xa_be_leaf_rb_term(H));
        false -> nil
    end,
    C0 = case al_truthy(Ta) of
        true -> xa_be_leaf_rw_vname(al_car(Ta));
        false -> nil
    end,
    Ci = xa_be_leaf_rw_dop(Ref, C0, "l.eq"),
    Tn = case (al_truthy(Ci) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ci, 1), 0))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ci, 0));
        false -> nil
    end,
    Ti = xa_be_leaf_rw_dop(Ref, Tn, "l.and"),
    Fn = case (al_truthy(Ti) andalso
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ti, 1), 7)) andalso
        al_truthy(xa_be_leaf_rw_word_eq_p(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ti, 0)), W))) of
        true -> al_nth(1, al_nth(1, Ta));
        false -> nil
    end,
    N1c = case al_truthy(Fn) of
        true -> al_nth(1, al_nth(2, Ta));
        false -> nil
    end,
    Fb = case al_truthy(Fn) of
        true -> xa_be_leaf_rw_blk(Ref, Fn);
        false -> nil
    end,
    Nb = case al_truthy(N1c) of
        true -> xa_be_leaf_rw_blk(Ref, N1c);
        false -> nil
    end,
    case (not (al_truthy(Fb) andalso
        al_truthy(Nb) andalso
        (not (Fn =:= N1c)) andalso
        al_null(al_nth(2, al_nth(1, Ta))) andalso
        al_null(al_nth(2, al_nth(2, Ta))) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Fn, Hn, 1)) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, N1c, Hn, 2)))) of
        true -> nil;
        false ->
            DirectCold = xa_be_leaf_rw_cold_p(Nb),
            Nta = case ((not al_truthy(DirectCold)) andalso (xa_be_leaf_rw_top(Nb) =:= "br")) of
                true -> xa_air_term_args(xa_be_leaf_rb_term(Nb));
                false -> nil
            end,
            G1 = case al_truthy(Nta) of
                true -> xa_be_leaf_rw_vname(al_car(Nta));
                false -> nil
            end,
            G1i = xa_be_leaf_rw_dop(Ref, G1, "l.eq"),
            N1Ok = case (not al_truthy(DirectCold)) of
                true ->
                    case al_truthy(G1i) of
                        true ->
                            case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(G1i, 0), Tn)) of
                                true ->
                                    case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(G1i, 1), 6)) of
                                        true ->
                                            ((xa_be_leaf_rb_insts(Nb) =:= [G1i]) andalso
                                                (xa_be_leaf_rw_nuses(Ref, G1) =:= 1) andalso
                                                al_null(al_nth(2, al_nth(1, Nta))) andalso
                                                al_null(al_nth(2, al_nth(2, Nta))));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Cn = case al_truthy(DirectCold) of
                true -> N1c;
                false -> case al_truthy(N1Ok) of
                    true -> al_nth(1, al_nth(1, Nta));
                    false -> nil
                end
            end,
            Tr = case al_truthy(N1Ok) of
                true -> al_nth(1, al_nth(2, Nta));
                false -> nil
            end,
            Cb = case al_truthy(Cn) of
                true -> xa_be_leaf_rw_blk(Ref, Cn);
                false -> nil
            end,
            Trb = case al_truthy(Tr) of
                true -> xa_be_leaf_rw_blk(Ref, Tr);
                false -> nil
            end,
            TrOk = case DirectCold of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(Trb) of
                        true ->
                            case al_truthy(xa_be_leaf_rw_cold_p(Trb)) of
                                true ->
                                    case al_null(xa_be_leaf_rb_insts(Trb)) of
                                        true ->
                                            case al_truthy(xa_be_leaf_rw_type_trap_p(xa_be_leaf_rb_term(Trb))) of
                                                true ->
                                                    case al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Tr, N1c, 2)) of
                                                        true ->
                                                            xa_be_leaf_rw_single_entry_p(Ref, Cn, N1c, 1);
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
            end,
            Cm = case (al_truthy(Cb) andalso
                al_truthy(TrOk) andalso
                al_truthy(xa_be_leaf_rw_cold_p(Cb)) andalso
                al_truthy(xa_be_leaf_rw_local_defs_p(Ref, Cb))) of
                true -> xa_be_leaf_rw_r3eq_cold(Ref, Cb, R, SignedP);
                false -> nil
            end,
            Cmp = case al_truthy(Cm) of
                true -> xa_be_leaf_rw_r3eq_fast_cmp(Ref, Fb, R, W, al_nth(0, Cm));
                false -> nil
            end,
            case (al_truthy(Cmp) andalso
                al_truthy(xa_be_leaf_rw_r3eq_false_eq_p(Ref, Fb, xa_be_leaf_rw_d0(Cmp), Cb, al_nth(1, Cm)))) of
                true ->
                    [
                        Hn,
                        Fn,
                        Cn,
                        case al_truthy(DirectCold) of
                            true -> nil;
                            false -> N1c
                        end,
                        Tr,
                        Cmp,
                        al_nth(0, Cm),
                        Tn,
                        C0,
                        G1
                    ];
                false -> nil
            end
    end.

%% Collect all matched R3-eq diamonds on `(r, w)` across ref's blocks.
xa_be_leaf_rw_r3eq_all(Ref, R, W, SignedP) ->
    xa_be_leaf_rw_r3eq_all_ns(Ref, maps:get("order", Ref, nil), R, W, SignedP, nil).

xa_be_leaf_rw_r3eq_all_ns(Ref, Ns, R, W, SignedP, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            M = xa_be_leaf_rw_r3eq_at(Ref, al_car(Ns), R, W, SignedP),
            xa_be_leaf_rw_r3eq_all_ns(
                Ref,
                al_cdr(Ns),
                R,
                W,
                SignedP,
                case al_truthy(M) of
                    true -> al_cons(M, Acc);
                    false -> Acc
                end
            )
    end.

%% True when cold block `cbn` is the cold arm of a matched R3-eq diamond on `r`.
xa_be_leaf_rw_r3eq_cold_p(Ref, Cbn, R, SignedP) ->
    Prs = xa_be_leaf_rw_refs_to(Ref, Cbn),
    case (is_list(Prs) andalso Prs =/= []) of
        true ->
            case al_null(al_cdr(Prs)) of
                true ->
                    begin
                        P0 = al_nth(0, al_car(Prs)),
                        Prs2 = xa_be_leaf_rw_refs_to(Ref, P0),
                        case xa_be_leaf_rw_r3eq_at_anyw_p(Ref, P0, R, Cbn, SignedP) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case (is_list(Prs2) andalso Prs2 =/= []) of
                                    true ->
                                        case al_null(al_cdr(Prs2)) of
                                            true ->
                                                xa_be_leaf_rw_r3eq_at_anyw_p(Ref, al_nth(0, al_car(Prs2)), R, Cbn, SignedP);
                                            false -> nil
                                        end;
                                    false -> nil
                                end
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

xa_be_leaf_rw_r3eq_at_anyw_p(Ref, Hn, R, Cbn, SignedP) ->
    H = xa_be_leaf_rw_blk(Ref, Hn),
    Ta = case (al_truthy(H) andalso (xa_be_leaf_rw_top(H) =:= "br")) of
        true -> xa_air_term_args(xa_be_leaf_rb_term(H));
        false -> nil
    end,
    C0 = case al_truthy(Ta) of
        true -> xa_be_leaf_rw_vname(al_car(Ta));
        false -> nil
    end,
    Ci = xa_be_leaf_rw_dop(Ref, C0, "l.eq"),
    Tn = case (al_truthy(Ci) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ci, 1), 0))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ci, 0));
        false -> nil
    end,
    Ti = xa_be_leaf_rw_dop(Ref, Tn, "l.and"),
    W = case (al_truthy(Ti) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ti, 1), 7))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ti, 0));
        false -> nil
    end,
    M = case (al_truthy(W) andalso al_truthy(xa_be_leaf_rw_word_of_p(Ref, W, R))) of
        true -> xa_be_leaf_rw_r3eq_at(Ref, Hn, R, W, SignedP);
        false -> nil
    end,
    case al_truthy(M) of true -> (al_nth(2, M) =:= Cbn); false -> nil end.

%% Apply all matched R3-eq diamonds `(hn fn cn n1 tr cmp k tn c0 g1)` using raw loaded word `raw-w`.
xa_be_leaf_rw_r3eq_apply_all(Ref, Eqs, RawW) ->
    case (Eqs =:= nil orelse Eqs =:= []) of
        true -> Ref;
        false ->
            E = al_car(Eqs),
            Hn = al_nth(0, E),
            Fn = al_nth(1, E),
            Cn = al_nth(2, E),
            N1 = al_nth(3, E),
            Tr = al_nth(4, E),
            Cmp = al_nth(5, E),
            K = al_nth(6, E),
            Dead = xa_append_fast(
                [Cn],
                case al_truthy(N1) of
                    true -> [N1, Tr];
                    false -> nil
                end
            ),
            R1 = case al_truthy(xa_be_leaf_rw_blk(Ref, Hn)) of
                true ->
                    Ni = xa_air_mk_inst(
                        xa_air_inst_dsts(Cmp),
                        "l.eq",
                        [[var, RawW], ['imm-i', K]],
                        xa_air_inst_facts(Cmp),
                        xa_air_inst_src(Cmp),
                        xa_air_inst_attrs(Cmp)
                    ),
                    Ra = xa_be_leaf_rw_repl_inst(Ref, Fn, Cmp, Ni),
                    Rb = xa_be_leaf_rw_set_term(Ra, Hn, xa_air_mk_term("jump", [['blk-ref', Fn, nil]], nil, nil)),
                    xa_be_leaf_rw_prune(xa_be_leaf_rw_rm_blks(Rb, Dead));
                false -> Ref
            end,
            xa_be_leaf_rw_r3eq_apply_all(R1, al_cdr(Eqs), RawW)
    end.

%% Classify the reads of the join parameter r: `ret`, edge arguments into pass-through parameters, the exact
%% `-> int` return-guard exemption, R3-eq fixnum-constant equality diamonds, an R4 diamond head, or the cold
%% `rt_w1d_val_to_low_u64` arm of an R4 diamond. Returns `(guards words tags eqs)` or 'fail.
xa_be_leaf_rw_r3_closure(Ref, Pset, R, Ss, Gs, Ws) ->
    xa_be_leaf_rw_r3_closure_t(Ref, Pset, R, Ss, Gs, Ws, nil, nil, true).

xa_be_leaf_rw_r3_closure_t(Ref, Pset, R, Ss, Gs, Ws, Ts, Eqs, SignedP) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> [Gs, Ws, Ts, Eqs];
        false ->
            S = al_car(Ss),
            I = al_nth(2, S),
            case al_truthy(xa_be_leaf_rw_edge_site_p(Ref, S, R, Pset)) of
                true -> xa_be_leaf_rw_r3_closure_t(Ref, Pset, R, al_cdr(Ss), Gs, Ws, Ts, Eqs, SignedP);
                false -> case ((al_nth(1, S) =:= term) andalso (al_str(xa_air_term_op(I)) =:= "ret")) of
                    true -> xa_be_leaf_rw_r3_closure_t(Ref, Pset, R, al_cdr(Ss), Gs, Ws, Ts, Eqs, SignedP);
                    false -> case ((al_nth(1, S) =:= inst) andalso
                        (xa_be_leaf_rw_op(I) =:= "call.rt") andalso
                        (xa_be_leaf_rw_rt_sym(I) =:= "rt_w1d_val_to_low_u64")) of
                        true -> xa_be_leaf_rw_r3_closure_t(Ref, Pset, R, al_cdr(Ss), Gs, Ws, Ts, Eqs, SignedP);
                        false -> case ((al_nth(1, S) =:= inst) andalso
                            (xa_be_leaf_rw_op(I) =:= "call.rt") andalso
                            (xa_be_leaf_rw_rt_sym(I) =:= "rt_b_num_eq") andalso
                            al_truthy(xa_be_leaf_rw_r3eq_cold_p(Ref, al_nth(0, S), R, SignedP))) of
                            true -> xa_be_leaf_rw_r3_closure_t(Ref, Pset, R, al_cdr(Ss), Gs, Ws, Ts, Eqs, SignedP);
                            false -> case ((al_nth(1, S) =:= inst) andalso (xa_be_leaf_rw_op(I) =:= "l.val.bits")) of
                                true -> W = xa_be_leaf_rw_d0(I),
                                Gs1 = xa_be_leaf_rw_int_guards_all(Ref, W),
                                Eqs1 = xa_be_leaf_rw_r3eq_all(Ref, R, W, SignedP),
                                Wt = xa_be_leaf_rw_u64_w(Ref, W, xa_be_leaf_rw_sites(Ref, W), nil),
                                case ((Gs1 =:= nil orelse Gs1 =:= []) andalso
                                    (Eqs1 =:= nil orelse Eqs1 =:= []) andalso
                                    (Wt =:= fail)) of
                                    true -> fail;
                                    false ->
                                        xa_be_leaf_rw_r3_closure_t(
                                            Ref,
                                            Pset,
                                            R,
                                            al_cdr(Ss),
                                            xa_append_fast(Gs1, Gs),
                                            al_cons(W, Ws),
                                            xa_append_fast(
                                                case (Wt =:= fail) of
                                                    true -> nil;
                                                    false -> Wt
                                                end,
                                                xa_append_fast(xa_be_leaf_rw_r3eq_tags(Eqs1, nil), Ts)
                                            ),
                                            xa_append_fast(Eqs1, Eqs),
                                            SignedP
                                        )
                                end;
                                false -> fail
                            end
                        end
                    end
                end
            end
    end.

xa_be_leaf_rw_r3eq_tags(Eqs, Acc) ->
    case (Eqs =:= nil orelse Eqs =:= []) of
        true -> Acc;
        false -> xa_be_leaf_rw_r3eq_tags(al_cdr(Eqs), al_cons(al_nth(7, al_car(Eqs)), Acc))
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
            SignedP = (al_nth(3, M) =:= "rt_ffi_read_i64"),
            Pset = case al_truthy(R) of
                true -> xa_be_leaf_rw_pass_closure(Ref1, [R]);
                false -> nil
            end,
            Cl = case (al_truthy(R) andalso al_truthy(xa_be_leaf_rw_r3_safe_p(Ref1, An, M))) of
                true -> xa_be_leaf_rw_r3_closure_t(Ref1, Pset, R, xa_be_leaf_rw_sites(Ref1, R), nil, nil, nil, nil, SignedP);
                false -> fail
            end,
            case (Cl =:= fail) of
                true -> fail;
                false ->
                    W = al_nth(4, M),
                    R0 = xa_be_leaf_rw_r3eq_apply_all(Ref1, al_nth(3, Cl), W),
                    R1 = xa_be_leaf_rw_fold_guards(R0, al_nth(0, Cl)),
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
                                        case al_truthy(SignedP) of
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
        false ->
            G = al_car(Gs),
            xa_be_leaf_rw_fold_guards(
                case (al_truthy(xa_be_leaf_rw_blk(Ref, al_nth(0, G))) andalso
                    al_truthy(xa_be_leaf_rw_blk(Ref, al_nth(1, G)))) of
                    true -> xa_be_leaf_rw_guard_fold_keep(Ref, G);
                    false -> Ref
                end,
                al_cdr(Gs)
            )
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
%% return r (sort `i64-raw`, `rp = unsigned`), declining if r already carries conflicting `'signed` provenance.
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
    X = case (al_truthy(Ci) andalso
        (maps:get("cret", Ref, nil) =:= "u64") andalso
        (xa_be_leaf_rw_rt_sym(Ci) =:= "rt_w1d_u64_to_val") andalso
        (xa_list_len(xa_air_inst_args(Ci)) =:= 2) andalso
        (xa_be_leaf_rw_nuses(Ref, V) =:= 1)) of
        true -> xa_be_leaf_rw_arg(Ci, 1);
        false -> nil
    end,
    Xn = case al_truthy(X) of
        true -> xa_be_leaf_rw_vname(X);
        false -> nil
    end,
    Rp = maps:get("rp", Ref, nil),
    case ((Xn =:= nil orelse Xn =:= []) orelse
        (maps:is_key(Xn, Rp) andalso (not (maps:get(Xn, Rp, nil) =:= unsigned)))) of
        true -> fail;
        false ->
            xa_be_leaf_rw_dirty(
                xa_be_leaf_rw_log(
                    al_put(xa_be_leaf_rw_del_def(xa_be_leaf_rw_set_term(Ref, Bn, xa_air_mk_term("ret", [X], nil, nil)), V, r5), "rp", al_put(Rp, Xn, unsigned)),
                    [r5, Bn]
                )
            )
    end.

%% (R5u) Interval-proved fixnum lowering of `(= (dn val) (call.rt (sym rt_w1d_u64_to_val|rt_u64_to_val) x))`:
%% when `U(x) <= 2^60 - 1`, the fast path ALWAYS returns `(l.fix.word (l.shl x 3))` (or `(h.const (i u))` for an
%% immediate operand) without allocating (`rt_w1d_i64_to_val` stays hot per Section 3.4 / Test #5).
xa_be_leaf_rw_u64_box_sym_p(S) ->
    ((S =:= "rt_w1d_u64_to_val") orelse (S =:= "rt_u64_to_val")).

xa_be_leaf_rw_r5u(Ref, Dn) ->
    D = xa_be_leaf_rw_def(Ref, Dn),
    Ci = case (al_truthy(D) andalso (not (al_cdr(D) =:= param))) of
        true -> al_cdr(D);
        false -> nil
    end,
    Xo = case (al_truthy(Ci) andalso
        al_truthy(xa_be_leaf_rw_u64_box_sym_p(xa_be_leaf_rw_rt_sym(Ci))) andalso
        (xa_list_len(xa_air_inst_args(Ci)) =:= 2)) of
        true -> xa_be_leaf_rw_arg(Ci, 1);
        false -> nil
    end,
    Xn = case al_truthy(Xo) of
        true -> xa_be_leaf_rw_vname(Xo);
        false -> nil
    end,
    ImmU = case (al_truthy(Xo) andalso
        (is_list(Xo) andalso Xo =/= []) andalso
        (al_car(Xo) =:= 'imm-i') andalso
        is_number(al_nth(1, Xo))) of
        true -> al_cdr(xa_be_leaf_iv_word(al_nth(1, Xo)));
        false -> nil
    end,
    case ((not (ImmU =:= nil orelse ImmU =:= [])) andalso (ImmU =< 1152921504606846975)) of
        true -> R1 = xa_be_leaf_rw_repl_inst(
            Ref,
            al_car(D),
            Ci,
            xa_be_leaf_rw_mk(Dn, "val", "h.const", [['imm-i', ImmU]])
        ),
        xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(R1, [r5u, al_car(D), Dn, "call.rt"]));
        false -> case (not (al_truthy(Xn) andalso (xa_be_leaf_rw_ty(Ref, Xn) =:= "i64"))) of
            true -> fail;
            false -> Ra = xa_be_leaf_rw_an(Ref),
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
                    R1_1 = xa_be_leaf_rw_repl_inst_many(al_cdr(Fr), al_car(D), Ci, [I1, I2]),
                    xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(R1_1, [r5u, al_car(D), Dn, "call.rt"]))
            end
        end
    end.

%% Non-negative fixnum constant operand `(h.const (i k))` with `0 <= k <= 2^60 - 1` -> `(imm-i k)`, else nil.
xa_be_leaf_rw_u64_const(Ref, N) ->
    I = xa_be_leaf_rw_dop(Ref, N, "h.const"),
    A0 = case (al_truthy(I) andalso (xa_be_leaf_rw_dty(I) =:= "val")) of
        true -> xa_be_leaf_rw_arg(I, 0);
        false -> nil
    end,
    case ((is_list(A0) andalso A0 =/= []) andalso
        (al_car(A0) =:= 'imm-i') andalso
        is_number(al_nth(1, A0)) andalso
        (al_nth(1, A0) >= 0) andalso
        (al_nth(1, A0) =< 1152921504606846975)) of
        true -> ['imm-i', al_nth(1, A0)];
        false -> nil
    end.

%% Collect all fresh `u64` box calls `dn = (call.rt rt_w1d_u64_to_val|rt_u64_to_val xo)` into map `dn -> xo`.
xa_be_leaf_rw_r5u64_boxes(Ref, Ns, M) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> M;
        false ->
            xa_be_leaf_rw_r5u64_boxes(
                Ref,
                al_cdr(Ns),
                xa_be_leaf_rw_r5u64_boxes_is(Ref, xa_be_leaf_rb_insts(xa_be_leaf_rw_blk(Ref, al_car(Ns))), M)
            )
    end.

xa_be_leaf_rw_r5u64_boxes_is(Ref, Is, M) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> M;
        false ->
            I = al_car(Is),
            Xo = case (al_truthy(xa_be_leaf_rw_u64_box_sym_p(xa_be_leaf_rw_rt_sym(I))) andalso
                (xa_be_leaf_rw_dty(I) =:= "val") andalso
                (xa_list_len(xa_air_inst_args(I)) =:= 2)) of
                true -> xa_be_leaf_rw_arg(I, 1);
                false -> nil
            end,
            Ok = case al_truthy(Xo) of
                true ->
                    case al_truthy(xa_be_leaf_rw_vname(Xo)) of
                        true ->
                            (xa_be_leaf_rw_ty(Ref, xa_be_leaf_rw_vname(Xo)) =:= "i64");
                        false -> nil
                    end;
                false -> nil
            end,
            xa_be_leaf_rw_r5u64_boxes_is(
                Ref,
                al_cdr(Is),
                case al_truthy(Ok) of
                    true -> al_put(M, xa_be_leaf_rw_d0(I), Xo);
                    false -> M
                end
            )
    end.

%% Canonical raw `i64` operand of an admitted `u64` value relative to network `cm` and box map `bm`, or nil.
xa_be_leaf_rw_r5u64_op(Ref, Cm, Bm, O) ->
    N = xa_be_leaf_rw_vname(O),
    case (N =:= nil orelse N =:= []) of
        true -> nil;
        false -> case (maps:is_key(N, Cm) andalso maps:is_key(N, Bm)) of
            true -> maps:get(N, Bm, nil);
            false -> case maps:is_key(N, Cm) of
                true -> O;
                false -> xa_be_leaf_rw_u64_const(Ref, N)
            end
        end
    end.

%% Grow candidate `u64` network `cm` from boxes `bm`: adds `val` `l.select`s and non-entry `val` block params whose
%% every incoming value is in `cm` or a non-negative fixnum constant.
xa_be_leaf_rw_r5u64_seed(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> xa_be_leaf_rw_r5u64_seed(al_cdr(Ks), al_put(M, al_car(Ks), box))
    end.

xa_be_leaf_rw_r5u64_grow(Ref, Bm, Cm) ->
    Cm1 = xa_be_leaf_rw_r5u64_grow_ns(Ref, Bm, maps:get("order", Ref, nil), Cm),
    case (al_len(Cm1) =:= al_len(Cm)) of
        true -> Cm;
        false -> xa_be_leaf_rw_r5u64_grow(Ref, Bm, Cm1)
    end.

xa_be_leaf_rw_r5u64_grow_ns(Ref, Bm, Ns, Cm) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Cm;
        false ->
            Bn = al_car(Ns),
            B = xa_be_leaf_rw_blk(Ref, Bn),
            C1 = xa_be_leaf_rw_r5u64_grow_is(Ref, Bm, xa_be_leaf_rb_insts(B), Cm),
            C2 = case (Bn =:= al_car(maps:get("order", Ref, nil))) of
                true -> C1;
                false -> xa_be_leaf_rw_r5u64_grow_ps(Ref, Bm, xa_be_leaf_rb_params(B), 0, xa_be_leaf_rw_refs_to(Ref, Bn), C1)
            end,
            xa_be_leaf_rw_r5u64_grow_ns(Ref, Bm, al_cdr(Ns), C2)
    end.

xa_be_leaf_rw_r5u64_grow_is(Ref, Bm, Is, Cm) ->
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
                                    case al_truthy(xa_be_leaf_rw_r5u64_op(Ref, Cm, Bm, xa_be_leaf_rw_arg(I, 1))) of
                                        true ->
                                            xa_be_leaf_rw_r5u64_op(Ref, Cm, Bm, xa_be_leaf_rw_arg(I, 2));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> xa_be_leaf_rw_r5u64_grow_is(Ref, Bm, al_cdr(Is), al_put(Cm, xa_be_leaf_rw_d0(al_car(Is)), sel));
            false -> xa_be_leaf_rw_r5u64_grow_is(Ref, Bm, al_cdr(Is), Cm)
        end
    end.

xa_be_leaf_rw_r5u64_grow_ps(Ref, Bm, Ps, J, Rs, Cm) ->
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
                                            xa_be_leaf_rw_r5u64_args_ok_p(Ref, Cm, Bm, Rs, J);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> xa_be_leaf_rw_r5u64_grow_ps(
                Ref,
                Bm,
                al_cdr(Ps),
                al_wrap((J + 1)),
                Rs,
                al_put(Cm, al_car(al_car(Ps)), param)
            );
            false -> xa_be_leaf_rw_r5u64_grow_ps(Ref, Bm, al_cdr(Ps), al_wrap((J + 1)), Rs, Cm)
        end
    end.

xa_be_leaf_rw_r5u64_args_ok_p(Ref, Cm, Bm, Rs, J) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_rw_r5u64_op(Ref, Cm, Bm, al_nth(J, al_nth(2, al_car(Rs))))) of
            true -> xa_be_leaf_rw_r5u64_args_ok_p(Ref, Cm, Bm, al_cdr(Rs), J);
            false -> nil
        end
    end.

%% Match unsigned `< 0` comparison diamond headed by `hn` on `u64` carrier `v`: returns `(F C F_ref c tt w)` or nil.
xa_be_leaf_rw_u64_lt0_match(Ref, Hn, V) ->
    H = xa_be_leaf_rw_blk(Ref, Hn),
    Ta = case (al_truthy(H) andalso (xa_be_leaf_rw_top(H) =:= "br")) of
        true -> xa_air_term_args(xa_be_leaf_rb_term(H));
        false -> nil
    end,
    C = case al_truthy(Ta) of
        true -> xa_be_leaf_rw_vname(al_car(Ta));
        false -> nil
    end,
    Ci = xa_be_leaf_rw_dop(Ref, C, "l.eq"),
    Tt = case (al_truthy(Ci) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ci, 1), 0))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ci, 0));
        false -> nil
    end,
    Ti = xa_be_leaf_rw_dop(Ref, Tt, "l.and"),
    W = case (al_truthy(Ti) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ti, 1), 7))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ti, 0));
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
    case (not (al_truthy(W) andalso
        al_truthy(xa_be_leaf_rw_word_of_p(Ref, W, V)) andalso
        al_truthy(Fb) andalso
        al_truthy(Cb) andalso
        (not (Fn =:= Cn)) andalso
        al_null(al_nth(2, al_nth(1, Ta))) andalso
        al_null(al_nth(2, al_nth(2, Ta))) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Fn, Hn, 1)) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Cn, Hn, 2)) andalso
        al_truthy(xa_be_leaf_rw_cold_p(Cb)) andalso
        al_truthy(xa_be_leaf_rw_local_defs_p(Ref, Fb)) andalso
        al_truthy(xa_be_leaf_rw_local_defs_p(Ref, Cb)) andalso
        (xa_be_leaf_rw_top(Fb) =:= "br") andalso
        (xa_be_leaf_rw_top(Cb) =:= "br"))) of
        true -> nil;
        false ->
            Fis = xa_be_leaf_rb_insts(Fb),
            Fta = xa_air_term_args(xa_be_leaf_rb_term(Fb)),
            Cis = xa_be_leaf_rb_insts(Cb),
            Cta = xa_air_term_args(xa_be_leaf_rb_term(Cb)),
            FOk = case (is_list(Fis) andalso Fis =/= []) of
                true ->
                    case al_null(al_cdr(Fis)) of
                        true ->
                            case (xa_be_leaf_rw_op(al_car(Fis)) =:= "l.lt") of
                                true ->
                                    case al_truthy(xa_be_leaf_rw_word_of_p(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(al_car(Fis), 0)), V)) of
                                        true ->
                                            case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_car(Fis), 1), 0)) of
                                                true ->
                                                    xa_be_leaf_rw_var_p(al_car(Fta), xa_be_leaf_rw_d0(al_car(Fis)));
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
            COk = case al_truthy(FOk) of
                true ->
                    case (al_nth(1, Fta) =:= al_nth(1, Cta)) of
                        true ->
                            case (al_nth(2, Fta) =:= al_nth(2, Cta)) of
                                true ->
                                    xa_be_leaf_rw_u64_lt0_cold_p(Ref, Cis, Cta, V);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case al_truthy(COk) of
                true -> [Fn, Cn, al_nth(2, Fta), C, Tt, W];
                false -> nil
            end
    end.

xa_be_leaf_rw_u64_lt0_cold_p(Ref, Cis, Cta, V) ->
    N = xa_list_len(Cis),
    I0 = case (N =:= 3) of
        true -> al_nth(0, Cis);
        false -> case (N =:= 4) of
            true -> al_nth(1, Cis);
            false -> nil
        end
    end,
    I1 = case (N =:= 3) of
        true -> al_nth(1, Cis);
        false -> case (N =:= 4) of
            true -> al_nth(2, Cis);
            false -> nil
        end
    end,
    I2 = case (N =:= 3) of
        true -> al_nth(2, Cis);
        false -> case (N =:= 4) of
            true -> al_nth(3, Cis);
            false -> nil
        end
    end,
    Z = case (al_truthy(I0) andalso
        (xa_be_leaf_rw_rt_sym(I0) =:= "rt_b_lt") andalso
        (xa_list_len(xa_air_inst_args(I0)) =:= 3) andalso
        al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I0, 1), V))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(I0, 2));
        false -> nil
    end,
    Zc = case al_truthy(Z) of
        true -> xa_be_leaf_rw_u64_const(Ref, Z);
        false -> nil
    end,
    C0Ok = ((N =:= 3) orelse ((N =:= 4) andalso (xa_be_leaf_rw_d0(al_nth(0, Cis)) =:= Z))),
    case al_truthy(Zc) of
        true ->
            case (al_nth(1, Zc) == 0) of
                true ->
                    case al_truthy(C0Ok) of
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
    end.

%% Match positive-fixnum `rt_mod2` diamond headed by `hn` on `u64` carrier `v` under analysis `an`:
%% `hn` tests `((w_v | w_d) & 7) == 0` -> `(fn, cn)` where `fn` is either the fast `l.srem` block jumping to `jn`
%% (2-arm) OR a zero-test block `(br (l.ne wd 0) fn2 cn2)` preserved by `keep-w2` (3-arm, both `fn2` and cold `cn2`
%% jumping to `jn`), `d` proven positive fixnum (`Z(d) && lo(d) >= 8`) with W1 constant or W2 witness.
%% Returns `(dead-blks jn d k-or-nil c tt mv wv)` or nil.
xa_be_leaf_rw_u64_mod_match(Ref, An, Hn, V) ->
    H = xa_be_leaf_rw_blk(Ref, Hn),
    Ta = case (al_truthy(H) andalso (xa_be_leaf_rw_top(H) =:= "br")) of
        true -> xa_air_term_args(xa_be_leaf_rb_term(H));
        false -> nil
    end,
    C = case al_truthy(Ta) of
        true -> xa_be_leaf_rw_vname(al_car(Ta));
        false -> nil
    end,
    Ci = xa_be_leaf_rw_dop(Ref, C, "l.eq"),
    Tt = case (al_truthy(Ci) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ci, 1), 0))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ci, 0));
        false -> nil
    end,
    Ti = xa_be_leaf_rw_dop(Ref, Tt, "l.and"),
    Mv = case (al_truthy(Ti) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ti, 1), 7))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ti, 0));
        false -> nil
    end,
    Oi = xa_be_leaf_rw_dop(Ref, Mv, "l.or"),
    DirectP = case (Oi =:= nil orelse Oi =:= []) of
        true ->
            case al_truthy(Mv) of true -> xa_be_leaf_rw_word_of_p(Ref, Mv, V); false -> nil end;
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
    case (not ((al_truthy(Oi) orelse al_truthy(DirectP)) andalso
        al_truthy(Fb) andalso
        al_truthy(Cb) andalso
        (not (Fn =:= Cn)) andalso
        al_null(al_nth(2, al_nth(1, Ta))) andalso
        al_null(al_nth(2, al_nth(2, Ta))) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Fn, Hn, 1)) andalso
        al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Cn, Hn, 2)) andalso
        al_truthy(xa_be_leaf_rw_cold_p(Cb)) andalso
        al_truthy(xa_be_leaf_rw_local_defs_p(Ref, Fb)) andalso
        al_truthy(xa_be_leaf_rw_local_defs_p(Ref, Cb)))) of
        true -> nil;
        false ->
            Call = xa_be_leaf_rw_u64_mod_cold(Ref, Cb, V),
            Dn = case al_truthy(Call) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Call, 2));
                false -> nil
            end,
            Jn = case al_truthy(Call) of
                true -> xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(Cb), xa_be_leaf_rw_d0(Call));
                false -> nil
            end,
            Jb = case al_truthy(Jn) of
                true -> xa_be_leaf_rw_blk(Ref, Jn);
                false -> nil
            end,
            O0 = case al_truthy(Oi) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Oi, 0));
                false -> nil
            end,
            O1 = case al_truthy(Oi) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Oi, 1));
                false -> nil
            end,
            Wv = case al_truthy(DirectP) of
                true -> Mv;
                false -> case (al_truthy(xa_be_leaf_rw_word_of_p(Ref, O0, V)) andalso
                    al_truthy(xa_be_leaf_rw_word_of_p(Ref, O1, Dn))) of
                    true -> O0;
                    false -> case (al_truthy(xa_be_leaf_rw_word_of_p(Ref, O1, V)) andalso
                        al_truthy(xa_be_leaf_rw_word_of_p(Ref, O0, Dn))) of
                        true -> O1;
                        false -> nil
                    end
                end
            end,
            Wd = case (not al_truthy(Wv)) of
                true -> nil;
                false -> case al_truthy(DirectP) of
                    true -> xa_be_leaf_rw_u64_mod_find_wd(xa_be_leaf_rb_insts(H), Dn);
                    false -> case (Wv =:= O0) of
                        true -> O1;
                        false -> O0
                    end
                end
            end,
            Avd = case (al_truthy(Dn) andalso (not (An =:= fail))) of
                true -> xa_be_leaf_rw_av(An, Hn, [var, Dn]);
                false -> nil
            end,
            Dc = case al_truthy(Dn) of
                true -> xa_be_leaf_rw_u64_const(Ref, Dn);
                false -> nil
            end,
            Dk = case (al_truthy(Dc) andalso (al_nth(1, Dc) >= 1)) of
                true -> al_nth(1, Dc);
                false -> nil
            end,
            WitOk = case al_truthy(Avd) of
                true ->
                    case al_truthy(xa_be_leaf_iv_z(Avd)) of
                        true ->
                            case (xa_be_leaf_iv_lo(Avd) >= 8) of
                                true ->
                                    case (not (Dk =:= nil orelse Dk =:= [])) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case al_truthy(Wd) of true -> (not al_null(xa_be_leaf_rw_w2(Ref, An, Hn, Wd))); false -> nil end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Arms = case (al_truthy(Wv) andalso
                al_truthy(WitOk) andalso
                al_truthy(Jb) andalso
                (xa_list_len(xa_be_leaf_rb_params(Jb)) =:= 1)) of
                true -> xa_be_leaf_rw_u64_mod_arms(Ref, Fn, Fb, Cn, Jn, V, Dn, Dk);
                false -> nil
            end,
            case al_truthy(Arms) of
                true ->
                    [
                        Arms,
                        Jn,
                        Dn,
                        Dk,
                        C,
                        Tt,
                        case al_truthy(DirectP) of
                            true -> nil;
                            false -> Mv
                        end,
                        Wv
                    ];
                false -> nil
            end
    end.

xa_be_leaf_rw_u64_mod_find_wd(Is, Dn) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case ((xa_be_leaf_rw_op(al_car(Is)) =:= "l.val.bits") andalso
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_car(Is), 0), Dn))) of
            true -> xa_be_leaf_rw_d0(al_car(Is));
            false -> xa_be_leaf_rw_u64_mod_find_wd(al_cdr(Is), Dn)
        end
    end.

%% Follow up to `fuel` single-entry pure 0-arg `jump` hops from `(cur . acc)` before matching the fast `l.srem` arm.
xa_be_leaf_rw_u64_mod_arms(Ref, Fn, Fb, Cn, Jn, V, Dn, Dk) ->
    xa_be_leaf_rw_u64_mod_hop(Ref, Fn, Fb, Cn, Jn, V, Dn, Dk, nil, 4).

xa_be_leaf_rw_u64_mod_hop(Ref, Fn, Fb, Cn, Jn, V, Dn, Dk, Trail, Fuel) ->
    Top = xa_be_leaf_rw_top(Fb),
    Jrefs = xa_list_len(xa_be_leaf_rw_refs_to(Ref, Jn)),
    case ((Top =:= "jump") andalso (Jrefs =:= 2)) of
        true -> Fta = xa_air_term_args(xa_be_leaf_rb_term(Fb)),
        Tgt = case ((is_list(Fta) andalso Fta =/= []) andalso
            al_pairp(al_car(Fta)) andalso
            (al_car(al_car(Fta)) =:= 'blk-ref')) of
            true -> al_nth(1, al_car(Fta));
            false -> nil
        end,
        Targs = case al_truthy(Tgt) of
            true -> al_nth(2, al_car(Fta));
            false -> nil
        end,
        case ((Tgt =:= Jn) andalso (xa_list_len(Targs) =:= 1)) of
            true -> Fm = xa_be_leaf_rw_u64_mod_fast_eq(Ref, al_car(Targs), V, Dn, Dk),
            case (al_truthy(Fm) andalso
                al_truthy(xa_be_leaf_rw_u64_mod_fast_ok_p(xa_be_leaf_rb_insts(Fb), al_cdr(Fm)))) of
                true -> xa_append_fast(lists:reverse(al_cons(Fn, Trail)), [Cn]);
                false -> nil
            end;
            false -> case (al_truthy(Tgt) andalso
                (Targs =:= nil orelse Targs =:= []) andalso
                (Fuel > 0) andalso
                (not (Tgt =:= Cn)) andalso
                (not al_truthy(member(Tgt, Trail))) andalso
                al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Tgt, Fn, 0)) andalso
                al_truthy(xa_be_leaf_rw_all_pure_p(xa_be_leaf_rb_insts(Fb))) andalso
                al_truthy(xa_be_leaf_rw_local_defs_p(Ref, Fb))) of
                true -> Tb = xa_be_leaf_rw_blk(Ref, Tgt),
                case (al_truthy(Tb) andalso
                    (not al_truthy(xa_be_leaf_rw_cold_p(Tb))) andalso
                    al_truthy(xa_be_leaf_rw_local_defs_p(Ref, Tb))) of
                    true -> xa_be_leaf_rw_u64_mod_hop(Ref, Tgt, Tb, Cn, Jn, V, Dn, Dk, al_cons(Fn, Trail), al_wrap((Fuel - 1)));
                    false -> nil
                end;
                false -> nil
            end
        end;
        false -> case ((Top =:= "br") andalso
            (Jrefs =:= 3) andalso
            al_truthy(xa_be_leaf_rw_all_pure_p(xa_be_leaf_rb_insts(Fb)))) of
            true -> Fta_1 = xa_air_term_args(xa_be_leaf_rb_term(Fb)),
            C2v = case (is_list(Fta_1) andalso Fta_1 =/= []) of
                true -> xa_be_leaf_rw_vname(al_car(Fta_1));
                false -> nil
            end,
            C2i = xa_be_leaf_rw_dop(Ref, C2v, "l.ne"),
            NzOk = case al_truthy(C2i) of
                true ->
                    case case al_truthy(xa_be_leaf_rw_word_of_p(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(C2i, 0)), Dn)) of
                        true ->
                            xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(C2i, 1), 0);
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(xa_be_leaf_rw_word_of_p(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(C2i, 1)), Dn)) of
                                true ->
                                    xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(C2i, 0), 0);
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            F2 = al_nth(1, al_nth(1, Fta_1)),
            C2 = al_nth(1, al_nth(2, Fta_1)),
            Fb2 = xa_be_leaf_rw_blk(Ref, F2),
            Cb2 = xa_be_leaf_rw_blk(Ref, C2),
            K2 = case (al_truthy(NzOk) andalso al_truthy(Cb2) andalso al_truthy(xa_be_leaf_rw_cold_p(Cb2))) of
                true -> xa_be_leaf_rw_u64_mod_cold(Ref, Cb2, V);
                false -> nil
            end,
            Fchain = case (al_truthy(K2) andalso
                al_truthy(Fb2) andalso
                (not al_truthy(xa_be_leaf_rw_cold_p(Fb2))) andalso
                (not (F2 =:= C2)) andalso
                (not (C2 =:= Cn)) andalso
                al_null(al_nth(2, al_nth(1, Fta_1))) andalso
                al_null(al_nth(2, al_nth(2, Fta_1))) andalso
                al_truthy(xa_be_leaf_rw_single_entry_p(Ref, F2, Fn, 1)) andalso
                al_truthy(xa_be_leaf_rw_single_entry_p(Ref, C2, Fn, 2)) andalso
                al_truthy(xa_be_leaf_rw_local_defs_p(Ref, Fb2)) andalso
                al_truthy(xa_be_leaf_rw_local_defs_p(Ref, Cb2)) andalso
                (xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(K2, 2)) =:= Dn) andalso
                (xa_be_leaf_rw_jump_tgt(xa_be_leaf_rb_term(Cb2), xa_be_leaf_rw_d0(K2)) =:= Jn)) of
                true -> xa_be_leaf_rw_u64_mod_fchain(Ref, F2, Fb2, Cn, C2, Jn, V, Dn, Dk, nil, 4);
                false -> nil
            end,
            case al_truthy(Fchain) of
                true -> xa_append_fast(lists:reverse(al_cons(Fn, Trail)), xa_append_fast(Fchain, [Cn, C2]));
                false -> nil
            end;
            false -> nil
        end
    end.

%% Follow up to `fuel` single-entry pure 0-arg jump hops on the 3-arm inner fast branch and verify exact mod equivalence.
xa_be_leaf_rw_u64_mod_fchain(Ref, Fn, Fb, Cn, C2, Jn, V, Dn, Dk, Trail, Fuel) ->
    case (not (xa_be_leaf_rw_top(Fb) =:= "jump")) of
        true -> nil;
        false ->
            Fta = xa_air_term_args(xa_be_leaf_rb_term(Fb)),
            Tgt = case ((is_list(Fta) andalso Fta =/= []) andalso
                al_pairp(al_car(Fta)) andalso
                (al_car(al_car(Fta)) =:= 'blk-ref')) of
                true -> al_nth(1, al_car(Fta));
                false -> nil
            end,
            Targs = case al_truthy(Tgt) of
                true -> al_nth(2, al_car(Fta));
                false -> nil
            end,
            case ((Tgt =:= Jn) andalso (xa_list_len(Targs) =:= 1)) of
                true -> Fm = xa_be_leaf_rw_u64_mod_fast_eq(Ref, al_car(Targs), V, Dn, Dk),
                case (al_truthy(Fm) andalso
                    al_truthy(xa_be_leaf_rw_u64_mod_fast_ok_p(xa_be_leaf_rb_insts(Fb), al_cdr(Fm)))) of
                    true -> lists:reverse(al_cons(Fn, Trail));
                    false -> nil
                end;
                false -> case (al_truthy(Tgt) andalso
                    (Targs =:= nil orelse Targs =:= []) andalso
                    (Fuel > 0) andalso
                    (not (Tgt =:= Cn)) andalso
                    (not (Tgt =:= C2)) andalso
                    (not al_truthy(member(Tgt, Trail))) andalso
                    al_truthy(xa_be_leaf_rw_single_entry_p(Ref, Tgt, Fn, 0)) andalso
                    al_truthy(xa_be_leaf_rw_all_pure_p(xa_be_leaf_rb_insts(Fb))) andalso
                    al_truthy(xa_be_leaf_rw_local_defs_p(Ref, Fb))) of
                    true -> Tb = xa_be_leaf_rw_blk(Ref, Tgt),
                    case (al_truthy(Tb) andalso
                        (not al_truthy(xa_be_leaf_rw_cold_p(Tb))) andalso
                        al_truthy(xa_be_leaf_rw_local_defs_p(Ref, Tb))) of
                        true ->
                            xa_be_leaf_rw_u64_mod_fchain(
                                Ref,
                                Tgt,
                                Tb,
                                Cn,
                                C2,
                                Jn,
                                V,
                                Dn,
                                Dk,
                                al_cons(Fn, Trail),
                                al_wrap((Fuel - 1))
                            );
                        false -> nil
                    end;
                    false -> nil
                end
            end
    end.

xa_be_leaf_rw_u64_mod_cold(Ref, Cb, V) ->
    Cis = xa_be_leaf_rb_insts(Cb),
    case ((is_list(Cis) andalso Cis =/= []) andalso
        al_null(al_cdr(Cis)) andalso
        (xa_be_leaf_rw_rt_sym(al_car(Cis)) =:= "rt_mod2") andalso
        (xa_list_len(xa_air_inst_args(al_car(Cis))) =:= 3) andalso
        al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_car(Cis), 1), V))) of
        true -> al_car(Cis);
        false -> case ((is_list(Cis) andalso Cis =/= []) andalso
            al_pairp(al_cdr(Cis)) andalso
            al_null(al_cdr(al_cdr(Cis))) andalso
            (xa_be_leaf_rw_rt_sym(al_nth(1, Cis)) =:= "rt_mod2") andalso
            (xa_list_len(xa_air_inst_args(al_nth(1, Cis))) =:= 3) andalso
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_nth(1, Cis), 1), V)) andalso
            al_truthy(xa_be_leaf_rw_u64_const(Ref, xa_be_leaf_rw_d0(al_car(Cis)))) andalso
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(al_nth(1, Cis), 2), xa_be_leaf_rw_d0(al_car(Cis))))) of
            true -> al_nth(1, Cis);
            false -> nil
        end
    end.

%% Verify every instruction in the fast mod arm is pure or the single matched `l.srem` destination `srem-nm`.
xa_be_leaf_rw_u64_mod_fast_ok_p(Is, SremNm) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_leaf_rw_pure_p(al_car(Is))) of
            true -> xa_be_leaf_rw_u64_mod_fast_ok_p(al_cdr(Is), SremNm);
            false -> case (al_truthy(SremNm) andalso
                (xa_be_leaf_rw_op(al_car(Is)) =:= "l.srem") andalso
                (xa_be_leaf_rw_d0(al_car(Is)) =:= SremNm)) of
                true -> xa_be_leaf_rw_u64_mod_fast_ok_p(al_cdr(Is), SremNm);
                false -> nil
            end
        end
    end.

%% True when operand o unboxes fixnum carrier nm via `(l.sar w 3)` on a word of nm.
xa_be_leaf_rw_u64_mod_unbox_p(Ref, O, Nm) ->
    Si = xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(O), "l.sar"),
    case al_truthy(Si) of
        true ->
            case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Si, 1), 3)) of
                true ->
                    xa_be_leaf_rw_word_of_p(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Si, 0)), Nm);
                false -> nil
            end;
        false -> nil
    end.

%% True when operand o is the exact unboxed divisor for `(dn, dk)`: `(l.sar wd 3)` or constant `dk`.
xa_be_leaf_rw_u64_mod_div_op_p(Ref, O, Dn, Dk) ->
    case xa_be_leaf_rw_u64_mod_unbox_p(Ref, O, Dn) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not (Dk =:= nil orelse Dk =:= [])) of
                true ->
                    xa_be_leaf_rw_u64_mod_immk_p(Ref, O, Dk);
                false -> nil
            end
    end.

%% Return the signed 64-bit immediate value of operand o, or nil.
xa_be_leaf_rw_u64_mod_imm(O) ->
    W = xa_be_leaf_iv_immw(O),
    case al_truthy(W) of
        true -> al_car(W);
        false -> nil
    end.

%% True when `flr` matches `rem + adj` for constant or variable positive-divisor floored-mod sign adjustment.
xa_be_leaf_rw_u64_mod_adj_p(Ref, Rem, Adj, Dn, Dk) ->
    Ai = xa_be_leaf_rw_dop(Ref, Adj, "l.and"),
    A0 = case al_truthy(Ai) of
        true -> xa_be_leaf_rw_arg(Ai, 0);
        false -> nil
    end,
    A1 = case al_truthy(Ai) of
        true -> xa_be_leaf_rw_arg(Ai, 1);
        false -> nil
    end,
    case (Ai =:= nil orelse Ai =:= []) of
        true -> nil;
        false ->
            case case al_truthy(xa_be_leaf_rw_u64_mod_div_op_p(Ref, A1, Dn, Dk)) of
                true ->
                    xa_be_leaf_rw_u64_mod_mask_p(Ref, xa_be_leaf_rw_vname(A0), Rem, A1, Dn, Dk);
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(xa_be_leaf_rw_u64_mod_div_op_p(Ref, A0, Dn, Dk)) of
                        true ->
                            xa_be_leaf_rw_u64_mod_mask_p(Ref, xa_be_leaf_rw_vname(A1), Rem, A0, Dn, Dk);
                        false -> nil
                    end
            end
    end.

%% True when `mn` is the constant-divisor mask `(l.sar rem 63)` or variable-divisor mask `(((rem ^ sign) - sign) >> 63)`
%% (accepting both `(l.sar bu 63)` and `-O2`-folded `(l.sar wd 63)` since `sign(wd >> 3) == sign(wd)`).
xa_be_leaf_rw_u64_mod_mask_p(Ref, Mn, Rem, Bu, Dn, Dk) ->
    Mi = xa_be_leaf_rw_dop(Ref, Mn, "l.sar"),
    case (not (al_truthy(Mi) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Mi, 1), 63)))) of
        true -> nil;
        false ->
            Src = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Mi, 0)),
            Di = xa_be_leaf_rw_dop(Ref, Src, "l.sub"),
            Flp = case al_truthy(Di) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Di, 0));
                false -> nil
            end,
            Sgn = case al_truthy(Di) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Di, 1));
                false -> nil
            end,
            Fi = xa_be_leaf_rw_dop(Ref, Flp, "l.xor"),
            Si = xa_be_leaf_rw_dop(Ref, Sgn, "l.sar"),
            case ((not (Dk =:= nil orelse Dk =:= [])) andalso (Src =:= Rem)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(Fi) of
                        true ->
                            case al_truthy(Si) of
                                true ->
                                    case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Si, 1), 63)) of
                                        true ->
                                            case ((xa_be_leaf_rw_arg(Si, 0) =:= Bu) orelse
                                                al_truthy(xa_be_leaf_rw_word_of_p(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Si, 0)), Dn))) of
                                                true ->
                                                    case case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Fi, 0), Rem)) of
                                                        true ->
                                                            xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Fi, 1), Sgn);
                                                        false -> nil
                                                    end of
                                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                        _ ->
                                                            case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Fi, 1), Rem)) of
                                                                true ->
                                                                    xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Fi, 0), Sgn);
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
                    end
            end
    end.

%% Strip optional floored-mod sign adjustment from `flrn`, returning the underlying truncated-remainder SSA name.
xa_be_leaf_rw_u64_mod_unfloor(Ref, Flrn, Dn, Dk) ->
    Ai = xa_be_leaf_rw_dop(Ref, Flrn, "l.add"),
    case (Ai =:= nil orelse Ai =:= []) of
        true -> Flrn;
        false ->
            N0 = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ai, 0)),
            N1 = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ai, 1)),
            case (al_truthy(N0) andalso
                al_truthy(N1) andalso
                al_truthy(xa_be_leaf_rw_u64_mod_adj_p(Ref, N0, N1, Dn, Dk))) of
                true -> N0;
                false -> case (al_truthy(N0) andalso
                    al_truthy(N1) andalso
                    al_truthy(xa_be_leaf_rw_u64_mod_adj_p(Ref, N1, N0, Dn, Dk))) of
                    true -> N1;
                    false -> Flrn
                end
            end
    end.

%% True when `qd` matches the `-O2` power-of-2 strength-reduced quotient `q << p` for `au srem dk` (`dk = 2^p >= 2`).
xa_be_leaf_rw_u64_mod_sr_pow2_p(Ref, Qd, Au, Dk) ->
    Sh = xa_be_leaf_rw_dop(Ref, Qd, "l.shl"),
    P = case al_truthy(Sh) of
        true -> xa_be_leaf_iv_shcnt(xa_be_leaf_rw_arg(Sh, 1));
        false -> nil
    end,
    Qi = case (al_truthy(P) andalso (P >= 1) andalso (P =< 59) andalso (Dk == xa_be_leaf_iv_pow2(P))) of
        true -> xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Sh, 0)), "l.sar");
        false -> nil
    end,
    Ai = case (al_truthy(Qi) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Qi, 1), P))) of
        true -> xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Qi, 0)), "l.add");
        false -> nil
    end,
    Bias = case (Ai =:= nil orelse Ai =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Ai, 0), Au)) of
            true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ai, 1));
            false -> case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Ai, 1), Au)) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ai, 0));
                false -> nil
            end
        end
    end,
    Bi = xa_be_leaf_rw_dop(Ref, Bias, "l.shr"),
    case (Bi =:= nil orelse Bi =:= []) of
        true -> nil;
        false -> case (P =:= 1) of
            true -> case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Bi, 0), Au)) of
                true ->
                    xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Bi, 1), 63);
                false -> nil
            end;
            false -> Si = xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Bi, 0)), "l.sar"),
            case al_truthy(Si) of
                true ->
                    case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Bi, 1), al_wrap((64 - P)))) of
                        true ->
                            case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Si, 0), Au)) of
                                true ->
                                    xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Si, 1), 63);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% True when `qd` matches the `-O2` signed Granlund-Montgomery strength-reduced `q * dk` for `0 <= au <= 2^60 - 1`.
xa_be_leaf_rw_u64_mod_sr_gm_p(Ref, Qd, Au, Dk) ->
    Mi = xa_be_leaf_rw_dop(Ref, Qd, "l.mul"),
    Q = case (Mi =:= nil orelse Mi =:= []) of
        true -> xa_be_leaf_rw_u64_mod_shlk_q(Ref, Qd, Dk);
        false -> case al_truthy(xa_be_leaf_rw_u64_mod_immk_p(Ref, xa_be_leaf_rw_arg(Mi, 1), Dk)) of
            true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Mi, 0));
            false -> case al_truthy(xa_be_leaf_rw_u64_mod_immk_p(Ref, xa_be_leaf_rw_arg(Mi, 0), Dk)) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Mi, 1));
                false -> nil
            end
        end
    end,
    Qi = xa_be_leaf_rw_dop(Ref, Q, "l.add"),
    V2 = case al_truthy(Qi) of
        true -> xa_be_leaf_rw_u64_mod_gm_strip_sgn(Ref, xa_be_leaf_rw_arg(Qi, 0), xa_be_leaf_rw_arg(Qi, 1), Au);
        false -> nil
    end,
    Si = xa_be_leaf_rw_dop(Ref, V2, "l.sar"),
    S = case al_truthy(Si) of
        true -> xa_be_leaf_iv_shcnt(xa_be_leaf_rw_arg(Si, 1));
        false -> 0
    end,
    V1 = case (al_truthy(Si) andalso (not (S =:= nil orelse S =:= [])) andalso (S >= 1)) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Si, 0));
        false -> V2
    end,
    Shn = case (al_truthy(Si) andalso (not (S =:= nil orelse S =:= [])) andalso (S >= 1)) of
        true -> S;
        false -> 0
    end,
    Ai = xa_be_leaf_rw_dop(Ref, V1, "l.add"),
    T0 = case (Ai =:= nil orelse Ai =:= []) of
        true -> V1;
        false -> case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Ai, 1), Au)) of
            true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ai, 0));
            false -> case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Ai, 0), Au)) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ai, 1));
                false -> nil
            end
        end
    end,
    AddP = ((not (Ai =:= nil orelse Ai =:= [])) andalso (not (T0 =:= nil orelse T0 =:= []))),
    Hi = xa_be_leaf_rw_dop(Ref, T0, "l.mulh"),
    Ms = case (Hi =:= nil orelse Hi =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Hi, 0), Au)) of
            true -> xa_be_leaf_rw_u64_mod_imm(xa_be_leaf_rw_arg(Hi, 1));
            false -> case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Hi, 1), Au)) of
                true -> xa_be_leaf_rw_u64_mod_imm(xa_be_leaf_rw_arg(Hi, 0));
                false -> nil
            end
        end
    end,
    case ((not (Ms =:= nil orelse Ms =:= [])) andalso (AddP =:= (Ms < 0))) of
        true ->
            M = case al_truthy(AddP) of
                true -> (Ms + xa_be_leaf_iv_p64());
                false -> Ms
            end,
            P = xa_be_leaf_iv_pow2(al_wrap((64 + Shn))),
            Md = (M * Dk),
            ((M > 0) andalso
                (Md >= P) andalso
                (((xa_be_leaf_iv_fdiv(1152921504606846975, Dk) * (Md - P)) + ((Dk - 1) * M)) < P));
        false -> nil
    end.

%% True when operand o is the constant dk: `(imm-i dk)` or an `-O2` wide-constant materialization `(l.add (i dk) (i 0))`.
xa_be_leaf_rw_u64_mod_immk_p(Ref, O, Dk) ->
    case xa_be_leaf_rw_imm_p(O, Dk) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Ci = xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(O), "l.add"),
                case al_truthy(Ci) of
                    true ->
                        case case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ci, 0), Dk)) of
                            true ->
                                xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ci, 1), 0);
                            false -> nil
                        end of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ci, 1), Dk)) of
                                    true ->
                                        xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Ci, 0), 0);
                                    false -> nil
                                end
                        end;
                    false -> nil
                end
            end
    end.

%% Quotient q of `-O2` strength-reduced `q * dk`: `(l.sub (l.shl q k) q)` for `dk = 2^k - 1` or `(l.add (l.shl q k) q)` for `dk = 2^k + 1`.
xa_be_leaf_rw_u64_mod_shlk_q(Ref, Qd, Dk) ->
    Si = xa_be_leaf_rw_dop(Ref, Qd, "l.sub"),
    Ai = case al_truthy(Si) of
        true -> nil;
        false -> xa_be_leaf_rw_dop(Ref, Qd, "l.add")
    end,
    case al_truthy(Si) of
        true -> Sh = xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Si, 0)), "l.shl"),
        K = case al_truthy(Sh) of
            true -> xa_be_leaf_iv_shcnt(xa_be_leaf_rw_arg(Sh, 1));
            false -> nil
        end,
        Q = case al_truthy(Sh) of
            true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Sh, 0));
            false -> nil
        end,
        case (al_truthy(K) andalso
            al_truthy(Q) andalso
            (K >= 2) andalso
            (K =< 60) andalso
            (Dk == (xa_be_leaf_iv_pow2(K) - 1)) andalso
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(Si, 1), Q))) of
            true -> Q;
            false -> nil
        end;
        false -> case al_truthy(Ai) of
            true -> S0 = xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ai, 0)), "l.shl"),
            S1 = xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ai, 1)), "l.shl"),
            Sh_1 = case al_truthy(S0) of
                true -> S0;
                false -> S1
            end,
            Oth = case al_truthy(S0) of
                true -> xa_be_leaf_rw_arg(Ai, 1);
                false -> xa_be_leaf_rw_arg(Ai, 0)
            end,
            K_1 = case al_truthy(Sh_1) of
                true -> xa_be_leaf_iv_shcnt(xa_be_leaf_rw_arg(Sh_1, 1));
                false -> nil
            end,
            Q_1 = case al_truthy(Sh_1) of
                true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Sh_1, 0));
                false -> nil
            end,
            case (al_truthy(K_1) andalso
                al_truthy(Q_1) andalso
                (K_1 >= 1) andalso
                (K_1 =< 59) andalso
                (Dk == (xa_be_leaf_iv_pow2(K_1) + 1)) andalso
                al_truthy(xa_be_leaf_rw_var_p(Oth, Q_1))) of
                true -> Q_1;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Strip `+ (l.shr au 63)` from `(l.add o0 o1)` (either order), returning the sibling var name or nil.
xa_be_leaf_rw_u64_mod_gm_strip_sgn(Ref, O0, O1, Au) ->
    I0 = xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(O0), "l.shr"),
    I1 = xa_be_leaf_rw_dop(Ref, xa_be_leaf_rw_vname(O1), "l.shr"),
    case (al_truthy(I1) andalso
        al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I1, 0), Au)) andalso
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I1, 1), 63))) of
        true -> xa_be_leaf_rw_vname(O0);
        false -> case (al_truthy(I0) andalso
            al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I0, 0), Au)) andalso
            al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I0, 1), 63))) of
            true -> xa_be_leaf_rw_vname(O1);
            false -> nil
        end
    end.

%% Strictly verify fast-arm join operand `arg0` computes exact reboxed `(v mod d)` for non-negative fixnum `v` and
%% positive fixnum `(dn, dk)`: returns `(t . srem-name-or-nil)` or nil.
xa_be_leaf_rw_u64_mod_fast_eq(Ref, Arg0, V, Dn, Dk) ->
    Rv = xa_be_leaf_rw_vname(Arg0),
    Fwi = xa_be_leaf_rw_dop(Ref, Rv, "l.fix.word"),
    Hc = case al_truthy(Fwi) of
        true -> nil;
        false -> xa_be_leaf_rw_u64_const(Ref, Rv)
    end,
    case (Rv =:= nil orelse Rv =:= []) of
        true -> nil;
        false -> case ((not (Dk =:= nil orelse Dk =:= [])) andalso
            (Dk == 1) andalso
            ((al_truthy(Fwi) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Fwi, 0), 0))) orelse
                (al_truthy(Hc) andalso (al_nth(1, Hc) == 0)))) of
            true -> [true];
            false -> case (Fwi =:= nil orelse Fwi =:= []) of
                true -> nil;
                false -> Fwn = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Fwi, 0)),
                P2Ok = case (not (Dk =:= nil orelse Dk =:= [])) of
                    true ->
                        case (Dk >= 2) of
                            true ->
                                case (xa_be_leaf_iv_bcm((Dk - 1), 0) == (Dk - 1)) of
                                    true ->
                                        begin
                                            Andi = xa_be_leaf_rw_dop(Ref, Fwn, "l.and"),
                                            Msk = (8 * (Dk - 1)),
                                            case al_truthy(Andi) of
                                                true ->
                                                    case case al_truthy(xa_be_leaf_rw_word_of_p(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Andi, 0)), V)) of
                                                        true ->
                                                            xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Andi, 1), Msk);
                                                        false -> nil
                                                    end of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            case al_truthy(xa_be_leaf_rw_word_of_p(Ref, xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Andi, 1)), V)) of
                                                                true ->
                                                                    xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Andi, 0), Msk);
                                                                false -> nil
                                                            end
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
                Shi = case al_truthy(P2Ok) of
                    true -> nil;
                    false -> xa_be_leaf_rw_dop(Ref, Fwn, "l.shl")
                end,
                Flrn = case (al_truthy(Shi) andalso al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Shi, 1), 3))) of
                    true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Shi, 0));
                    false -> nil
                end,
                Remn = case al_truthy(Flrn) of
                    true -> xa_be_leaf_rw_u64_mod_unfloor(Ref, Flrn, Dn, Dk);
                    false -> nil
                end,
                Sri = xa_be_leaf_rw_dop(Ref, Remn, "l.srem"),
                Subi = case al_truthy(Sri) of
                    true -> nil;
                    false -> xa_be_leaf_rw_dop(Ref, Remn, "l.sub")
                end,
                case al_truthy(P2Ok) of
                    true -> [true];
                    false -> case (al_truthy(Sri) andalso
                        al_truthy(xa_be_leaf_rw_u64_mod_unbox_p(Ref, xa_be_leaf_rw_arg(Sri, 0), V)) andalso
                        al_truthy(xa_be_leaf_rw_u64_mod_div_op_p(Ref, xa_be_leaf_rw_arg(Sri, 1), Dn, Dk))) of
                        true -> al_cons(true, Remn);
                        false -> case (al_truthy(Subi) andalso
                            (not (Dk =:= nil orelse Dk =:= [])) andalso
                            (Dk >= 2) andalso
                            al_truthy(xa_be_leaf_rw_u64_mod_unbox_p(Ref, xa_be_leaf_rw_arg(Subi, 0), V)) andalso
                            al_truthy(begin
                                Au = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Subi, 0)),
                                Qd = xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Subi, 1)),
                                case al_truthy(Au) of
                                    true ->
                                        case al_truthy(Qd) of
                                            true ->
                                                case xa_be_leaf_rw_u64_mod_sr_pow2_p(Ref, Qd, Au, Dk) of
                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                    _ ->
                                                        xa_be_leaf_rw_u64_mod_sr_gm_p(Ref, Qd, Au, Dk)
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end
                            end)) of
                            true -> [true];
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Prune candidate `u64` network `cm` to the greatest closed subset whose every member has only admitted producers and
%% consumers (R4, bare `rt_w1d_val_to_low_u64`, exempt `int` guard, unsigned `< 0`, positive `rt_mod2`, `ret -> u64`,
%% admitted params/selects).
xa_be_leaf_rw_r5u64_prune(Ref, An, Bm, Cm) ->
    Cm1 = xa_be_leaf_rw_r5u64_keep(Ref, An, Bm, Cm, maps:keys(Cm), #{}),
    case (al_len(Cm1) =:= al_len(Cm)) of
        true -> Cm;
        false -> xa_be_leaf_rw_r5u64_prune(Ref, An, Bm, Cm1)
    end.

%% True when returning `u64` carrier `v` under C `-> u64` does not conflict with an existing `'signed` `rp` on its raw word.
xa_be_leaf_rw_r5u64_ret_ok_p(Ref, Bm, V) ->
    Rp = maps:get("rp", Ref, nil),
    Rn = case maps:is_key(V, Bm) of
        true -> xa_be_leaf_rw_vname(maps:get(V, Bm, nil));
        false -> V
    end,
    ((maps:get("cret", Ref, nil) =:= "u64") andalso
        ((Rn =:= nil orelse Rn =:= []) orelse
            (not maps:is_key(Rn, Rp)) orelse
            (maps:get(Rn, Rp, nil) =:= unsigned))).

xa_be_leaf_rw_r5u64_keep(Ref, An, Bm, Cm, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            V = al_car(Ks),
            xa_be_leaf_rw_r5u64_keep(
                Ref,
                An,
                Bm,
                Cm,
                al_cdr(Ks),
                case (al_truthy(xa_be_leaf_rw_r5u64_prod_ok_p(Ref, Bm, Cm, V)) andalso
                    al_truthy(xa_be_leaf_rw_r5u64_uses_ok_p(Ref, An, Bm, Cm, V, xa_be_leaf_rw_sites(Ref, V)))) of
                    true -> al_put(Acc, V, maps:get(V, Cm, nil));
                    false -> Acc
                end
            )
    end.

xa_be_leaf_rw_r5u64_prod_ok_p(Ref, Bm, Cm, V) ->
    K = maps:get(V, Cm, nil),
    D = xa_be_leaf_rw_def(Ref, V),
    case (K =:= box) of
        true -> case al_truthy(D) of true -> maps:is_key(V, Bm); false -> nil end;
        false -> case (D =:= nil orelse D =:= []) of
            true -> nil;
            false -> case (K =:= param) of
                true -> B = xa_be_leaf_rw_blk(Ref, al_car(D)),
                J = xa_be_leaf_rw_pidx(xa_be_leaf_rb_params(B), V, 0),
                case al_truthy(J) of
                    true ->
                        xa_be_leaf_rw_r5u64_args_ok_p(Ref, Cm, Bm, xa_be_leaf_rw_refs_to(Ref, al_car(D)), J);
                    false -> nil
                end;
                false -> case al_truthy(xa_be_leaf_rw_r5u64_op(Ref, Cm, Bm, xa_be_leaf_rw_arg(al_cdr(D), 1))) of
                    true ->
                        xa_be_leaf_rw_r5u64_op(Ref, Cm, Bm, xa_be_leaf_rw_arg(al_cdr(D), 2));
                    false -> nil
                end
            end
        end
    end.

xa_be_leaf_rw_r5u64_uses_ok_p(Ref, An, Bm, Cm, V, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false ->
            S = al_car(Ss),
            Bn = al_nth(0, S),
            I = al_nth(2, S),
            Op = case (al_nth(1, S) =:= inst) of
                true -> xa_be_leaf_rw_op(I);
                false -> ""
            end,
            Rsym = case (al_nth(1, S) =:= inst) of
                true -> xa_be_leaf_rw_rt_sym(I);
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
                        al_truthy(xa_be_leaf_rw_r5u64_ret_ok_p(Ref, Bm, V))) of
                        true -> true;
                        false -> case (Rsym =:= "rt_w1d_val_to_low_u64") of
                            true -> true;
                            false -> case (Rsym =:= "rt_b_lt") of
                                true -> Prs = xa_be_leaf_rw_refs_to(Ref, Bn),
                                ((is_list(Prs) andalso Prs =/= []) andalso
                                    al_null(al_cdr(Prs)) andalso
                                    (not al_null(xa_be_leaf_rw_u64_lt0_match(Ref, al_nth(0, al_car(Prs)), V))));
                                false -> case (Rsym =:= "rt_mod2") of
                                    true -> Prs_1 = xa_be_leaf_rw_refs_to(Ref, Bn),
                                    case (is_list(Prs_1) andalso Prs_1 =/= []) of
                                        true ->
                                            case al_null(al_cdr(Prs_1)) of
                                                true ->
                                                    begin
                                                        P0 = al_nth(0, al_car(Prs_1)),
                                                        Prs2 = xa_be_leaf_rw_refs_to(Ref, P0),
                                                        ((not al_null(xa_be_leaf_rw_u64_mod_match(Ref, An, P0, V))) orelse
                                                            ((is_list(Prs2) andalso Prs2 =/= []) andalso
                                                                al_null(al_cdr(Prs2)) andalso
                                                                (not al_null(xa_be_leaf_rw_u64_mod_match(Ref, An, al_nth(0, al_car(Prs2)), V)))))
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                    false -> case (Op =:= "l.val.bits") of
                                        true -> xa_be_leaf_rw_r5u64_w_ok_p(
                                            Ref,
                                            An,
                                            V,
                                            xa_be_leaf_rw_d0(I),
                                            xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(I))
                                        );
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end) of
                true ->
                    xa_be_leaf_rw_r5u64_uses_ok_p(Ref, An, Bm, Cm, V, al_cdr(Ss));
                false -> nil
            end
    end.

%% Verify every use of `w = (l.val.bits v)` is strictly consumed by a matched R4, lt0, mod, or `int`-guard rewrite.
xa_be_leaf_rw_r5u64_w_ok_p(Ref, An, V, W, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case al_truthy(begin
            S = al_car(Ss),
            Bn = al_nth(0, S),
            I = al_nth(2, S),
            Op = case (al_nth(1, S) =:= inst) of
                true -> xa_be_leaf_rw_op(I);
                false -> ""
            end,
            case case (Op =:= "l.sar") of
                true ->
                    case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), W)) of
                        true ->
                            case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 3)) of
                                true ->
                                    xa_be_leaf_rw_r5u64_sar_ok_p(Ref, An, V, Bn);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case (Op =:= "l.lt") of
                        true ->
                            case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), W)) of
                                true ->
                                    case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 0)) of
                                        true ->
                                            xa_be_leaf_rw_r5u64_lt_ok_p(Ref, V, Bn);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case case (Op =:= "l.and") of
                                true ->
                                    case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), W)) of
                                        true ->
                                            case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 7)) of
                                                true ->
                                                    xa_be_leaf_rw_r5u64_tag_ok_p(Ref, An, V, W, xa_be_leaf_rw_d0(I));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case case (Op =:= "l.and") of
                                        true ->
                                            case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), W)) of
                                                true ->
                                                    xa_be_leaf_rw_r5u64_mod_blk_p(Ref, An, V, Bn, Bn, 5);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case (Op =:= "l.or") of
                                                true ->
                                                    xa_be_leaf_rw_r5u64_or_mod_p(Ref, An, V, xa_be_leaf_rw_d0(I));
                                                false -> nil
                                            end
                                    end
                            end
                    end
            end
        end) of
            true -> xa_be_leaf_rw_r5u64_w_ok_p(Ref, An, V, W, al_cdr(Ss));
            false -> nil
        end
    end.

%% True when `bn` sits inside the fast arm of a matched R4 diamond or positive-divisor `u64-mod-match` on `v`.
xa_be_leaf_rw_r5u64_sar_ok_p(Ref, An, V, Bn) ->
    Prs = xa_be_leaf_rw_refs_to(Ref, Bn),
    case (is_list(Prs) andalso Prs =/= []) of
        true ->
            case al_null(al_cdr(Prs)) of
                true ->
                    begin
                        M4 = xa_be_leaf_rw_r4_match(Ref, al_nth(0, al_car(Prs)), V),
                        case case al_truthy(M4) of true -> (al_nth(0, M4) =:= Bn); false -> nil end of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_be_leaf_rw_r5u64_mod_blk_p(Ref, An, V, Bn, Bn, 5)
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Walk up to `fuel` single-predecessor hops from `cur` to confirm `bn` is in `dead-blks` of a matched `u64-mod-match`.
xa_be_leaf_rw_r5u64_mod_blk_p(Ref, An, V, Bn, Cur, Fuel) ->
    case (Fuel =< 0) of
        true -> nil;
        false ->
            Prs = xa_be_leaf_rw_refs_to(Ref, Cur),
            case (not ((is_list(Prs) andalso Prs =/= []) andalso al_null(al_cdr(Prs)))) of
                true -> nil;
                false ->
                    P0 = al_nth(0, al_car(Prs)),
                    Mm = xa_be_leaf_rw_u64_mod_match(Ref, An, P0, V),
                    case (al_truthy(Mm) andalso al_truthy(member(Bn, al_nth(0, Mm)))) of
                        true -> true;
                        false -> xa_be_leaf_rw_r5u64_mod_blk_p(Ref, An, V, Bn, P0, al_wrap((Fuel - 1)))
                    end
            end
    end.

%% True when `bn` is the fast arm of a matched `u64-lt0-match` on `v`.
xa_be_leaf_rw_r5u64_lt_ok_p(Ref, V, Bn) ->
    Prs = xa_be_leaf_rw_refs_to(Ref, Bn),
    case (is_list(Prs) andalso Prs =/= []) of
        true ->
            case al_null(al_cdr(Prs)) of
                true ->
                    begin
                        M = xa_be_leaf_rw_u64_lt0_match(Ref, al_nth(0, al_car(Prs)), V),
                        case al_truthy(M) of true -> (al_nth(0, M) =:= Bn); false -> nil end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when every use of tag `tn = (l.and w 7)` is `(l.eq tn 0|6)` feeding ONLY matched guard / lt0 / mod / R4 `br`s.
xa_be_leaf_rw_r5u64_tag_ok_p(Ref, An, V, W, Tn) ->
    xa_be_leaf_rw_r5u64_tag_ss_p(Ref, An, V, W, Tn, xa_be_leaf_rw_sites(Ref, Tn)).

xa_be_leaf_rw_r5u64_tag_ss_p(Ref, An, V, W, Tn, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false ->
            S = al_car(Ss),
            I = al_nth(2, S),
            Ok = case (al_nth(1, S) =:= inst) of
                true ->
                    case (xa_be_leaf_rw_op(I) =:= "l.eq") of
                        true ->
                            case al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 0), Tn)) of
                                true ->
                                    case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 0)) of
                                        true -> xa_be_leaf_rw_r5u64_eq0_brs_p(Ref, An, V, W, xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(I)));
                                        false -> case al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(I, 1), 6)) of
                                            true -> xa_be_leaf_rw_r5u64_eq6_brs_p(Ref, W, xa_be_leaf_rw_sites(Ref, xa_be_leaf_rw_d0(I)));
                                            false -> nil
                                        end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            case al_truthy(Ok) of
                true ->
                    xa_be_leaf_rw_r5u64_tag_ss_p(Ref, An, V, W, Tn, al_cdr(Ss));
                false -> nil
            end
    end.

xa_be_leaf_rw_r5u64_eq0_brs_p(Ref, An, V, W, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false ->
            S = al_car(Ss),
            Hn = al_nth(0, S),
            Tm = al_nth(2, S),
            case (al_nth(1, S) =:= term) of
                true ->
                    case (al_str(xa_air_term_op(Tm)) =:= "br") of
                        true ->
                            case ((not al_null(xa_be_leaf_rw_int_guard_at(Ref, Hn, W))) orelse
                                (not al_null(xa_be_leaf_rw_u64_lt0_match(Ref, Hn, V))) orelse
                                (not al_null(xa_be_leaf_rw_u64_mod_match(Ref, An, Hn, V))) orelse
                                (not al_null(xa_be_leaf_rw_r4_match(Ref, Hn, V)))) of
                                true ->
                                    xa_be_leaf_rw_r5u64_eq0_brs_p(Ref, An, V, W, al_cdr(Ss));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

xa_be_leaf_rw_r5u64_eq6_brs_p(Ref, W, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false ->
            S = al_car(Ss),
            N1 = al_nth(0, S),
            Tm = al_nth(2, S),
            Prs = xa_be_leaf_rw_refs_to(Ref, N1),
            G = case ((is_list(Prs) andalso Prs =/= []) andalso al_null(al_cdr(Prs))) of
                true -> xa_be_leaf_rw_int_guard_at(Ref, al_nth(0, al_car(Prs)), W);
                false -> nil
            end,
            case (al_nth(1, S) =:= term) of
                true ->
                    case (al_str(xa_air_term_op(Tm)) =:= "br") of
                        true ->
                            case al_truthy(G) of
                                true ->
                                    case (al_nth(1, G) =:= N1) of
                                        true ->
                                            xa_be_leaf_rw_r5u64_eq6_brs_p(Ref, W, al_cdr(Ss));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

xa_be_leaf_rw_r5u64_or_mod_p(Ref, An, V, Ov) ->
    Ss = xa_be_leaf_rw_sites(Ref, Ov),
    Ti = case ((is_list(Ss) andalso Ss =/= []) andalso
        al_null(al_cdr(Ss)) andalso
        (al_nth(1, al_car(Ss)) =:= inst) andalso
        (xa_be_leaf_rw_op(al_nth(2, al_car(Ss))) =:= "l.and") andalso
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_nth(2, al_car(Ss)), 1), 7))) of
        true -> xa_be_leaf_rw_d0(al_nth(2, al_car(Ss)));
        false -> nil
    end,
    Cs = case al_truthy(Ti) of
        true -> xa_be_leaf_rw_sites(Ref, Ti);
        false -> nil
    end,
    Ci = case ((is_list(Cs) andalso Cs =/= []) andalso
        al_null(al_cdr(Cs)) andalso
        (al_nth(1, al_car(Cs)) =:= inst) andalso
        (xa_be_leaf_rw_op(al_nth(2, al_car(Cs))) =:= "l.eq") andalso
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(al_nth(2, al_car(Cs)), 1), 0))) of
        true -> xa_be_leaf_rw_d0(al_nth(2, al_car(Cs)));
        false -> nil
    end,
    Bs = case al_truthy(Ci) of
        true -> xa_be_leaf_rw_sites(Ref, Ci);
        false -> nil
    end,
    ((is_list(Bs) andalso Bs =/= []) andalso
        al_null(al_cdr(Bs)) andalso
        (al_nth(1, al_car(Bs)) =:= term) andalso
        (not al_null(xa_be_leaf_rw_u64_mod_match(Ref, An, al_nth(0, al_car(Bs)), V)))).

%% Apply all consumer rewrites for `v` in `cm`: exempt `int` guards, unsigned `< 0` diamonds, positive `rt_mod2`
%% diamonds, R4 `rt_w1d_val_to_low_u64` diamonds, and bare `rt_w1d_val_to_low_u64` calls.
xa_be_leaf_rw_r5u64_consumers(Ref, An, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ref;
        false ->
            R1 = xa_be_leaf_rw_r5u64_cons_v(Ref, An, al_car(Ks)),
            case (R1 =:= fail) of
                true -> fail;
                false -> xa_be_leaf_rw_r5u64_consumers(R1, An, al_cdr(Ks))
            end
    end.

xa_be_leaf_rw_r5u64_cons_v(Ref, An, V) ->
    Ws = xa_be_leaf_rw_r5u64_words(xa_be_leaf_rw_sites(Ref, V), nil),
    Gs = xa_be_leaf_rw_r5u64_guards(Ref, Ws, nil),
    R1 = xa_be_leaf_rw_fold_guards(Ref, Gs),
    R2 = xa_be_leaf_rw_r5u64_lt0s(R1, V, maps:get("order", R1, nil)),
    R3 = xa_be_leaf_rw_r5u64_mods(R2, An, V, maps:get("order", R2, nil)),
    R4 = case (R3 =:= fail) of
        true -> fail;
        false ->
            xa_be_leaf_rw_collapse_q(
                R3,
                V,
                xa_be_leaf_rw_diamond_heads(R3, V, maps:get("order", R3, nil), nil, nil)
            )
    end,
    R5 = case (R4 =:= fail) of
        true -> fail;
        false -> xa_be_leaf_rw_r5u64_bare_unbox(R4, V, xa_be_leaf_rw_sites(R4, V))
    end,
    case (R5 =:= fail) of
        true -> fail;
        false ->
            Ts = xa_be_leaf_rw_r5u64_wtags(R5, Ws, nil),
            Sw = xa_append_fast(xa_be_leaf_rw_tag_eqs(R5, Ts, nil), xa_append_fast(Ts, Ws)),
            xa_be_leaf_rw_sweep(R5, Sw)
    end.

xa_be_leaf_rw_r5u64_words(Ss, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false -> case ((al_nth(1, al_car(Ss)) =:= inst) andalso
            (xa_be_leaf_rw_op(al_nth(2, al_car(Ss))) =:= "l.val.bits")) of
            true -> xa_be_leaf_rw_r5u64_words(al_cdr(Ss), al_cons(xa_be_leaf_rw_d0(al_nth(2, al_car(Ss))), Acc));
            false -> xa_be_leaf_rw_r5u64_words(al_cdr(Ss), Acc)
        end
    end.

xa_be_leaf_rw_r5u64_guards(Ref, Ws, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Acc;
        false ->
            G = xa_be_leaf_rw_int_guard(Ref, al_car(Ws)),
            xa_be_leaf_rw_r5u64_guards(
                Ref,
                al_cdr(Ws),
                case (al_truthy(G) andalso (not al_truthy(xa_be_leaf_rw_r5u64_guard_has_p(Acc, al_nth(0, G))))) of
                    true -> al_cons(G, Acc);
                    false -> Acc
                end
            )
    end.

xa_be_leaf_rw_r5u64_guard_has_p(Gs, Hn) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> nil;
        false -> case (al_nth(0, al_car(Gs)) =:= Hn) of
            true -> true;
            false -> xa_be_leaf_rw_r5u64_guard_has_p(al_cdr(Gs), Hn)
        end
    end.

xa_be_leaf_rw_r5u64_lt0s(Ref, V, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Ref;
        false ->
            M = xa_be_leaf_rw_u64_lt0_match(Ref, al_car(Ns), V),
            case (M =:= nil orelse M =:= []) of
                true -> xa_be_leaf_rw_r5u64_lt0s(Ref, V, al_cdr(Ns));
                false ->
                    R1 = xa_be_leaf_rw_set_term(Ref, al_car(Ns), xa_air_mk_term("jump", [al_nth(2, M)], nil, nil)),
                    R2 = xa_be_leaf_rw_sweep(xa_be_leaf_rw_prune(R1), [al_nth(3, M), al_nth(4, M), al_nth(5, M)]),
                    xa_be_leaf_rw_r5u64_lt0s(xa_be_leaf_rw_log(R2, [r5u64lt0, al_car(Ns)]), V, al_cdr(Ns))
            end
    end.

xa_be_leaf_rw_r5u64_mods(Ref, An, V, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Ref;
        false ->
            M = xa_be_leaf_rw_u64_mod_match(Ref, An, al_car(Ns), V),
            case (M =:= nil orelse M =:= []) of
                true -> xa_be_leaf_rw_r5u64_mods(Ref, An, V, al_cdr(Ns));
                false ->
                    Hn = al_car(Ns),
                    Hb = xa_be_leaf_rw_blk(Ref, Hn),
                    Dblks = al_nth(0, M),
                    Jn = al_nth(1, M),
                    Dn = al_nth(2, M),
                    Dk = al_nth(3, M),
                    Fr = xa_be_leaf_rw_freshes(
                        Ref,
                        [(Hn ++ "_umw"), (Hn ++ "_umd"), (Hn ++ "_umr"), (Hn ++ "_ums"), (Hn ++ "_umf")],
                        nil
                    ),
                    Dw = al_nth(0, al_car(Fr)),
                    Di = al_nth(1, al_car(Fr)),
                    Rm = al_nth(2, al_car(Fr)),
                    Sh = al_nth(3, al_car(Fr)),
                    Fx = al_nth(4, al_car(Fr)),
                    AddIs = case (not (Dk =:= nil orelse Dk =:= [])) of
                        true ->
                            [
                                xa_be_leaf_rw_mk(Rm, "i64", "l.urem", [[var, V], ['imm-i', Dk]]),
                                xa_be_leaf_rw_mk(Sh, "i64", "l.shl", [[var, Rm], ['imm-i', 3]]),
                                xa_be_leaf_rw_mk(Fx, "val", "l.fix.word", [[var, Sh]])
                            ];
                        false ->
                            [
                                xa_be_leaf_rw_mk(Dw, "i64", "l.val.bits", [[var, Dn]]),
                                xa_be_leaf_rw_mk(Di, "i64", "l.sar", [[var, Dw], ['imm-i', 3]]),
                                xa_be_leaf_rw_mk(Rm, "i64", "l.urem", [[var, V], [var, Di]]),
                                xa_be_leaf_rw_mk(Sh, "i64", "l.shl", [[var, Rm], ['imm-i', 3]]),
                                xa_be_leaf_rw_mk(Fx, "val", "l.fix.word", [[var, Sh]])
                            ]
                    end,
                    R1 = xa_be_leaf_rw_put_blk(
                        al_cdr(Fr),
                        xa_be_leaf_rb_mk(
                            Hn,
                            xa_be_leaf_rb_params(Hb),
                            xa_append_fast(xa_be_leaf_rb_insts(Hb), AddIs),
                            xa_air_mk_term("jump", [['blk-ref', Jn, [[var, Fx]]]], nil, nil),
                            xa_be_leaf_rb_attrs(Hb)
                        )
                    ),
                    R2 = xa_be_leaf_rw_sweep(xa_be_leaf_rw_rm_blks(R1, Dblks), xa_be_leaf_rw_r5u64_mods_sw(M)),
                    xa_be_leaf_rw_r5u64_mods(
                        xa_be_leaf_rw_log(R2, [r5u64add, Hn, Rm, "l.urem", add]),
                        An,
                        V,
                        al_cdr(Ns)
                    )
            end
    end.

xa_be_leaf_rw_r5u64_mods_sw(M) ->
    Base = [al_nth(4, M), al_nth(5, M), al_nth(7, M)],
    case al_truthy(al_nth(6, M)) of
        true -> al_cons(al_nth(6, M), Base);
        false -> Base
    end.

xa_be_leaf_rw_r5u64_bare_unbox(Ref, V, Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Ref;
        false ->
            S = al_car(Ss),
            I = al_nth(2, S),
            case ((al_nth(1, S) =:= inst) andalso
                (xa_be_leaf_rw_rt_sym(I) =:= "rt_w1d_val_to_low_u64") andalso
                (xa_list_len(xa_air_inst_args(I)) =:= 2) andalso
                al_truthy(xa_be_leaf_rw_var_p(xa_be_leaf_rw_arg(I, 1), V))) of
                true ->
                    Dn = xa_be_leaf_rw_d0(I),
                    xa_be_leaf_rw_r5u64_bare_unbox(
                        xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(Ref, Dn, [var, V]), Dn, r5u64),
                        V,
                        al_cdr(Ss)
                    );
                false -> xa_be_leaf_rw_r5u64_bare_unbox(Ref, V, al_cdr(Ss))
            end
    end.

xa_be_leaf_rw_r5u64_wtags(Ref, Ws, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Acc;
        false ->
            xa_be_leaf_rw_r5u64_wtags(
                Ref,
                al_cdr(Ws),
                xa_be_leaf_rw_r5u64_wt_sites(xa_be_leaf_rw_sites(Ref, al_car(Ws)), Acc)
            )
    end.

xa_be_leaf_rw_r5u64_wt_sites(Ss, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false -> case ((al_nth(1, al_car(Ss)) =:= inst) andalso
            ((xa_be_leaf_rw_op(al_nth(2, al_car(Ss))) =:= "l.and") orelse
                (xa_be_leaf_rw_op(al_nth(2, al_car(Ss))) =:= "l.or"))) of
            true -> xa_be_leaf_rw_r5u64_wt_sites(al_cdr(Ss), al_cons(xa_be_leaf_rw_d0(al_nth(2, al_car(Ss))), Acc));
            false -> xa_be_leaf_rw_r5u64_wt_sites(al_cdr(Ss), Acc)
        end
    end.

%% Rewrite non-negative `h.const` edge args into `cm` params, retype `cm` params/selects to `i64`, and substitute/delete boxes.
xa_be_leaf_rw_r5u64_edges(Ref, Cm, Bm, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Ref;
        false ->
            Bn = al_car(Ns),
            Tm = xa_be_leaf_rb_term(xa_be_leaf_rw_blk(Ref, Bn)),
            Ntm = xa_air_mk_term(
                xa_air_term_op(Tm),
                xa_be_leaf_rw_r5u64_eops(Ref, Cm, Bm, xa_air_term_args(Tm), nil),
                xa_air_term_src(Tm),
                xa_air_term_attrs(Tm)
            ),
            xa_be_leaf_rw_r5u64_edges(xa_be_leaf_rw_set_term(Ref, Bn, Ntm), Cm, Bm, al_cdr(Ns))
    end.

xa_be_leaf_rw_r5u64_eops(Ref, Cm, Bm, Os, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Os)) andalso (al_car(al_car(Os)) =:= 'blk-ref')) of
            true -> B = xa_be_leaf_rw_blk(Ref, al_nth(1, al_car(Os))),
            xa_be_leaf_rw_r5u64_eops(
                Ref,
                Cm,
                Bm,
                al_cdr(Os),
                al_cons([
                    'blk-ref',
                    al_nth(1, al_car(Os)),
                    xa_be_leaf_rw_r5u64_eargs(Ref, Cm, Bm, al_nth(2, al_car(Os)), xa_be_leaf_rb_params(B), nil)
                ], Acc)
            );
            false -> case (al_pairp(al_car(Os)) andalso
                (al_car(al_car(Os)) =:= 'sw-arm') andalso
                al_pairp(al_nth(2, al_car(Os))) andalso
                (al_car(al_nth(2, al_car(Os))) =:= 'blk-ref')) of
                true -> Br = al_nth(2, al_car(Os)),
                B_1 = xa_be_leaf_rw_blk(Ref, al_nth(1, Br)),
                xa_be_leaf_rw_r5u64_eops(
                    Ref,
                    Cm,
                    Bm,
                    al_cdr(Os),
                    al_cons([
                        'sw-arm',
                        al_nth(1, al_car(Os)),
                        [
                            'blk-ref',
                            al_nth(1, Br),
                            xa_be_leaf_rw_r5u64_eargs(Ref, Cm, Bm, al_nth(2, Br), xa_be_leaf_rb_params(B_1), nil)
                        ]
                    ], Acc)
                );
                false -> xa_be_leaf_rw_r5u64_eops(Ref, Cm, Bm, al_cdr(Os), al_cons(al_car(Os), Acc))
            end
        end
    end.

xa_be_leaf_rw_r5u64_eargs(Ref, Cm, Bm, As, Ps, Acc) ->
    case ((As =:= nil orelse As =:= []) orelse (Ps =:= nil orelse Ps =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(As),
            Pn = al_car(al_car(Ps)),
            Na = case maps:is_key(Pn, Cm) of
                true ->
                    C = xa_be_leaf_rw_r5u64_op(Ref, Cm, Bm, A),
                    case al_truthy(C) of
                        true -> C;
                        false -> A
                    end;
                false -> A
            end,
            xa_be_leaf_rw_r5u64_eargs(Ref, Cm, Bm, al_cdr(As), al_cdr(Ps), al_cons(Na, Acc))
    end.

xa_be_leaf_rw_r5u64_retype(Ref, Cm, Bm, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ref;
        false ->
            V = al_car(Ks),
            K = maps:get(al_car(Ks), Cm, nil),
            xa_be_leaf_rw_r5u64_retype(
                case (K =:= param) of
                    true -> xa_be_leaf_rw_retype_param(Ref, V, "i64");
                    false -> case (K =:= sel) of
                        true -> Si = xa_be_leaf_rw_dinst(Ref, V),
                        xa_be_leaf_rw_retype_dst(
                            Ref,
                            V,
                            "i64",
                            [
                                xa_be_leaf_rw_arg(Si, 0),
                                xa_be_leaf_rw_r5u64_op(Ref, Cm, Bm, xa_be_leaf_rw_arg(Si, 1)),
                                xa_be_leaf_rw_r5u64_op(Ref, Cm, Bm, xa_be_leaf_rw_arg(Si, 2))
                            ]
                        );
                        false -> Ref
                    end
                end,
                Cm,
                Bm,
                al_cdr(Ks)
            )
    end.

xa_be_leaf_rw_r5u64_del_boxes(Ref, Cm, Bm, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ref;
        false ->
            V = al_car(Ks),
            case ((maps:get(V, Cm, nil) =:= box) andalso al_truthy(xa_be_leaf_rw_dinst(Ref, V))) of
                true ->
                    xa_be_leaf_rw_r5u64_del_boxes(
                        xa_be_leaf_rw_del_def(xa_be_leaf_rw_subst(Ref, V, maps:get(V, Bm, nil)), V, r5u64),
                        Cm,
                        Bm,
                        al_cdr(Ks)
                    );
                false -> xa_be_leaf_rw_r5u64_del_boxes(Ref, Cm, Bm, al_cdr(Ks))
            end
    end.

xa_be_leaf_rw_r5u64_rp(Rp, Cm, Bm, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Rp;
        false ->
            V = al_car(Ks),
            K = maps:get(V, Cm, nil),
            Rn = case (K =:= box) of
                true -> xa_be_leaf_rw_vname(maps:get(V, Bm, nil));
                false -> V
            end,
            xa_be_leaf_rw_r5u64_rp(
                case (al_truthy(Rn) andalso (not maps:is_key(Rn, Rp))) of
                    true -> al_put(Rp, Rn, unsigned);
                    false -> Rp
                end,
                Cm,
                Bm,
                al_cdr(Ks)
            )
    end.

%% (R5u64) Promote the maximal closed network of `rt_w1d_u64_to_val`/`rt_u64_to_val` boxes, `val` block parameters,
%% and `val` selects whose every use is an R4 `rt_w1d_val_to_low_u64` diamond, bare `rt_w1d_val_to_low_u64`, exempt
%% `int` guard, unsigned `< 0` diamond, positive-fixnum `rt_mod2` diamond (with W1/W2 witness), or C `-> u64` `ret`.
xa_be_leaf_rw_r5u64(Ref) ->
    Bm = xa_be_leaf_rw_r5u64_boxes(Ref, maps:get("order", Ref, nil), #{}),
    case (al_len(Bm) =:= 0) of
        true -> fail;
        false ->
            Ra = xa_be_leaf_rw_an(Ref),
            Ref1 = al_car(Ra),
            An = al_cdr(Ra),
            Cm0 = xa_be_leaf_rw_r5u64_grow(Ref1, Bm, xa_be_leaf_rw_r5u64_seed(maps:keys(Bm), #{})),
            Cm = case (An =:= fail) of
                true -> #{};
                false -> xa_be_leaf_rw_r5u64_prune(Ref1, An, Bm, Cm0)
            end,
            case (al_len(Cm) =:= 0) of
                true -> fail;
                false ->
                    Ks = maps:keys(Cm),
                    R1 = xa_be_leaf_rw_r5u64_consumers(Ref1, An, Ks),
                    R2 = case (R1 =:= fail) of
                        true -> fail;
                        false -> xa_be_leaf_rw_r5u64_edges(R1, Cm, Bm, maps:get("order", R1, nil))
                    end,
                    R3 = case (R2 =:= fail) of
                        true -> fail;
                        false -> xa_be_leaf_rw_r5u64_retype(R2, Cm, Bm, Ks)
                    end,
                    C3 = case (not (R3 =:= fail)) of true -> xa_be_leaf_rw_closure_empty_p(R3, Ks); false -> nil end,
                    R4 = case al_truthy(C3) of
                        true -> xa_be_leaf_rw_r5u64_del_boxes(R3, Cm, Bm, Ks);
                        false -> fail
                    end,
                    case ((R4 =:= fail) orelse
                        (not al_truthy(xa_be_leaf_rw_closure_empty_p(R4, xa_be_leaf_rw_f64_live(R4, Ks))))) of
                        true -> fail;
                        false ->
                            xa_be_leaf_rw_dirty(
                                xa_be_leaf_rw_log(
                                    al_put(R4, "rp", xa_be_leaf_rw_r5u64_rp(maps:get("rp", R4, nil), Cm, Bm, Ks)),
                                    [r5u64, Ks]
                                )
                            )
                    end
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
    Cached = maps:get("r6-an", Ref, nil),
    Ctch = case (not (Cached =:= nil orelse Cached =:= [])) of
        true -> maps:get("r6-tch", Ref, nil);
        false -> nil
    end,
    Ra = case (not (Cached =:= nil orelse Cached =:= [])) of
        true -> al_cons(Ref, Cached);
        false -> xa_be_leaf_rw_an(Ref)
    end,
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
    ChkP = case al_truthy(Plan) of
        true ->
            ((al_len(al_str(al_car(Plan))) >= 3) andalso (al_sub(al_str(al_car(Plan)), 0, 3) =:= "chk"));
        false -> nil
    end,
    Tm = case (not al_truthy(ChkP)) of
        true -> nil;
        false -> case (not (Ctch =:= nil orelse Ctch =:= [])) of
            true -> Ctch;
            false -> xa_be_leaf_rw_touched(Ref1)
        end
    end,
    case (Plan =:= nil orelse Plan =:= []) of
        true -> fail;
        false -> case (al_truthy(ChkP) andalso
            (maps:is_key(Bn, Tm) orelse al_truthy(xa_be_leaf_rw_nonpre_blk_at_p(Ref1, An, Bn, B)))) of
            true -> fail;
            false -> R2 = xa_be_leaf_rw_dirty(
                xa_be_leaf_rw_log(
                    xa_be_leaf_rw_conv_add(xa_be_leaf_rw_r6_apply(Ref1, Bn, B, V, Plan), Bn),
                    [r6, Bn, al_car(Plan)]
                )
            ),
            case (An =:= fail) of
                true -> R2;
                false ->
                    al_put(al_put(R2, "r6-an", An), "r6-tch", case (Tm =:= nil orelse Tm =:= []) of
    true -> Ctch;
    false -> Tm
end)
            end
        end
    end.

%% Seed the R6 caches of ref once before a run of R6 attempts: the interval analysis and the touched-effect map of the
%% current CFG, so attempts the gate rejects (which keep the previous state) do not recompute them.
xa_be_leaf_rw_r6_seed(Ref) ->
    Ra = xa_be_leaf_rw_an(Ref),
    R1 = al_car(Ra),
    An = al_cdr(Ra),
    case (An =:= fail) of
        true -> R1;
        false ->
            Tr = xa_be_leaf_rw_touched_res(R1),
            al_put(al_put(al_car(Tr), "r6-an", An), "r6-tch", al_cdr(Tr))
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

%% Split instruction list `is` at target instruction `ins`: returns `(pre . post)` with `(car post) == ins`, or nil.
xa_be_leaf_rw_r9g_split(Is, Ins, Pre) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> nil;
        false -> case (al_car(Is) =:= Ins) of
            true -> al_cons(lists:reverse(Pre), Is);
            false -> xa_be_leaf_rw_r9g_split(al_cdr(Is), Ins, al_cons(al_car(Is), Pre))
        end
    end.

%% True when every instruction in `pre` is replayable in PRE under `ref` and `an` (PRE_OPS, `bigs`, or witnessed division).
xa_be_leaf_rw_r9g_pre_ok_p(Ref, An, Dbn, Pre) ->
    case (Pre =:= nil orelse Pre =:= []) of
        true -> true;
        false -> case (al_truthy(xa_be_leaf_rw_pre_inst_p(al_car(Pre))) orelse
            al_truthy(xa_be_leaf_rw_pre_big_p(Ref, al_car(Pre))) orelse
            ((not (An =:= fail)) andalso (not al_null(xa_be_leaf_rw_div_wit(Ref, An, Dbn, al_car(Pre)))))) of
            true -> xa_be_leaf_rw_r9g_pre_ok_p(Ref, An, Dbn, al_cdr(Pre));
            false -> nil
        end
    end.

%% True when a `('w2 . t)` witness on `dv = (l.sar w 3)` either comes from a loop-header parameter (where MIR `zwalk`
%% fails closed on revisited loop labels) OR its `l.sar` is defined in a block NOT dominated by the W2 branch (so the
%% `sar` is hoisted above the zero-test and MIR `wwalk` walks past the test on the shifted register).
xa_be_leaf_rw_r9g_sar_loop_p(Ref, An, Dbn, Dv) ->
    Dv0 = xa_be_leaf_rw_alias_src(Ref, Dv, 8),
    Sd = xa_be_leaf_rw_def(Ref, Dv0),
    Si = case (al_truthy(Sd) andalso (not (al_cdr(Sd) =:= param))) of
        true -> al_cdr(Sd);
        false -> nil
    end,
    W = case (al_truthy(Si) andalso
        (xa_be_leaf_rw_op(Si) =:= "l.sar") andalso
        al_truthy(xa_be_leaf_rw_imm_p(xa_be_leaf_rw_arg(Si, 1), 3))) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Si, 0));
        false -> nil
    end,
    Cfg = case (al_truthy(W) andalso (not (An =:= fail))) of
        true -> maps:get("cfg", An, nil);
        false -> nil
    end,
    K = case al_truthy(Cfg) of
        true -> xa_be_leaf_iv_ckey(Cfg, W);
        false -> nil
    end,
    D = case al_truthy(K) of
        true -> xa_be_leaf_rw_def(Ref, K);
        false -> nil
    end,
    Bi = case (al_truthy(D) andalso (al_cdr(D) =:= param)) of
        true -> xa_be_leaf_iv_bidx(An, al_car(D));
        false -> nil
    end,
    Sbi = case (al_truthy(Cfg) andalso al_truthy(Sd)) of
        true -> xa_be_leaf_iv_bidx(An, al_car(Sd));
        false -> nil
    end,
    W2Ok = case al_truthy(Sbi) of
        true ->
            xa_be_leaf_rw_r9g_w2_doms_sar_p(Ref, An, Sbi, Dbn, Dv0);
        false -> nil
    end,
    case case al_truthy(Bi) of true -> maps:is_key(Bi, maps:get("loops", An, nil)); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not al_truthy(W2Ok))
    end.

xa_be_leaf_rw_r9g_w2_doms_sar_p(Ref, An, Sbi, Dbn, Dv0) ->
    xa_be_leaf_rw_r9g_w2ds_ns(Ref, An, Sbi, Dbn, Dv0, maps:get("order", Ref, nil)).

xa_be_leaf_rw_r9g_w2ds_ns(Ref, An, Sbi, Dbn, Dv0, Ns) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> nil;
        false ->
            Tn = al_car(Ns),
            M = xa_be_leaf_rw_w2_at(Ref, An, Dbn, Dv0, Tn),
            Tbi = case al_truthy(M) of
                true -> xa_be_leaf_iv_bidx(An, Tn);
                false -> nil
            end,
            case (al_truthy(M) andalso
                al_truthy(Tbi) andalso
                al_truthy(xa_be_leaf_iv_dom_p(maps:get("idom", An, nil), Tbi, Sbi))) of
                true -> true;
                false -> xa_be_leaf_rw_r9g_w2ds_ns(Ref, An, Sbi, Dbn, Dv0, al_cdr(Ns))
            end
    end.

%% (R9g) Guarded division W2 injection at `touched-effect == false` for 64-bit `l.sdiv`/`l.srem`/`l.udiv`/`l.urem` `dn`
%% whose variable divisor `dv` has no W1/W2 witness (or a loop-header / hoisted-sar `('w2 . t)` witness whose MIR
%% `wwalk`/`zwalk` fails closed): splits block `dbn` right before `dn` into `(br (l.ne dv 0) ok bail)` where `bail` is
%% cold `(trap "leaf_bail")` and `ok` holds `dn` and the block's tail, giving both AIR `R9` and the independent
%% x86-64/AArch64 MIR verifiers a textbook dominating `('w2 . nil)` nonzero witness with zero `#DE` risk.
xa_be_leaf_rw_r9g(Ref, Dn) ->
    Ra = xa_be_leaf_rw_an(Ref),
    Ref1 = al_car(Ra),
    An = al_cdr(Ra),
    D = xa_be_leaf_rw_def(Ref1, Dn),
    Dbn = case (al_truthy(D) andalso (not (al_cdr(D) =:= param))) of
        true -> al_car(D);
        false -> nil
    end,
    Ins = case al_truthy(Dbn) of
        true -> al_cdr(D);
        false -> nil
    end,
    Op = case al_truthy(Ins) of
        true -> xa_be_leaf_rw_op(Ins);
        false -> ""
    end,
    Dv = case (al_truthy(Ins) andalso
        al_truthy(xa_be_x64_leaf_in_p(Op, ["l.sdiv", "l.srem", "l.udiv", "l.urem"])) andalso
        (xa_be_leaf_rw_dty(Ins) =:= "i64")) of
        true -> xa_be_leaf_rw_vname(xa_be_leaf_rw_arg(Ins, 1));
        false -> nil
    end,
    Wit = case al_truthy(Dv) of
        true -> xa_be_leaf_rw_div_wit(Ref1, An, Dbn, Ins);
        false -> nil
    end,
    Need = case al_truthy(Dv) of
        true ->
            case (Wit =:= nil orelse Wit =:= []) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (al_car(Wit) =:= w2) of
                        true ->
                            case al_truthy(al_cdr(Wit)) of
                                true ->
                                    xa_be_leaf_rw_r9g_sar_loop_p(Ref1, An, Dbn, Dv);
                                false -> nil
                            end;
                        false -> nil
                    end
            end;
        false -> nil
    end,
    B = case al_truthy(Need) of
        true -> xa_be_leaf_rw_blk(Ref1, Dbn);
        false -> nil
    end,
    Sp = case al_truthy(B) of
        true -> xa_be_leaf_rw_r9g_split(xa_be_leaf_rb_insts(B), Ins, nil);
        false -> nil
    end,
    case ((Sp =:= nil orelse Sp =:= []) orelse
        maps:is_key(Dbn, xa_be_leaf_rw_touched(Ref1)) orelse
        (not al_truthy(xa_be_leaf_rw_r9g_pre_ok_p(Ref1, An, Dbn, al_car(Sp))))) of
        true -> fail;
        false ->
            Fr = xa_be_leaf_rw_freshes(Ref1, [(Dn ++ "_r9gc"), (Dn ++ "_r9go"), (Dn ++ "_r9gb")], nil),
            Cn = al_nth(0, al_car(Fr)),
            Okn = al_nth(1, al_car(Fr)),
            Bln = al_nth(2, al_car(Fr)),
            Ci = xa_be_leaf_rw_mk(Cn, "b1", "l.ne", [[var, Dv], ['imm-i', 0]]),
            R1 = xa_be_leaf_rw_put_blk(
                al_cdr(Fr),
                xa_be_leaf_rb_mk(
                    Dbn,
                    xa_be_leaf_rb_params(B),
                    xa_append_fast(al_car(Sp), [Ci]),
                    xa_air_mk_term("br", [[var, Cn], ['blk-ref', Okn, nil], ['blk-ref', Bln, nil]], nil, nil),
                    xa_be_leaf_rb_attrs(B)
                )
            ),
            R2 = xa_be_leaf_rw_put_blk(R1, xa_be_leaf_rb_mk(Okn, nil, al_cdr(Sp), xa_be_leaf_rb_term(B), nil)),
            R3 = xa_be_leaf_rw_put_blk(R2, xa_be_leaf_rb_mk(Bln, nil, nil, xa_be_leaf_rw_bail_term(), ["cold"])),
            R4 = al_put(R3, "order", xa_be_leaf_rw_splice(maps:get("order", R3, nil), Dbn, [Dbn, Okn, Bln])),
            xa_be_leaf_rw_dirty(xa_be_leaf_rw_log(R4, [r9g, Dbn, Okn, Bln, Dn]))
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

