% [Alien pure view (erlang) | 146 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_h2l_resolve_var/3, xa_air_h2l_subst_blkref/2, xa_air_h2l_subst_op/2, xa_air_h2l_subst_ops/2, xa_air_h2l_rt_op_name/2, xa_air_h2l_emit_cons/6, xa_air_h2l_emit_car_cdr/6, xa_air_h2l_emit_list_field/4, xa_air_h2l_lower_car_cdr/8, xa_air_h2l_emit_at_fast/6, xa_air_h2l_emit_subtag_guard/5, xa_air_h2l_emit_fix_guard/4, xa_air_h2l_guard/5, xa_air_h2l_ffi_f64_read_p/3, xa_air_h2l_ffi_f64_write_p/3, xa_air_h2l_ffi_f64_dot_p/4, xa_air_h2l_emit_const_len/3, xa_air_h2l_emit_tvec_len/6, xa_air_h2l_arg_kind_p/6, xa_air_h2l_tlen_subtag/1, xa_air_h2l_arg_tlen_kind/5, xa_air_h2l_emit_nth/4, xa_air_h2l_nth_steps/5, xa_air_h2l_store_vec_elems/4, xa_air_h2l_emit_vec_new/5, xa_air_h2l_emit_numberp/3, xa_air_h2l_emit_vec_len/5, xa_air_h2l_box_i64_idx/2, xa_air_h2l_emit_vec_ref/12, xa_air_h2l_emit_str_len/4, xa_air_h2l_emit_str_byte/8, xa_air_h2l_eqv_imm_bits/3, xa_air_h2l_short_str_const/4, xa_air_h2l_ascii_p/3, xa_air_h2l_str_word/6, xa_air_h2l_emit_equal_str/4, xa_air_h2l_equal_str_words/8, xa_air_h2l_emit_skip_ws/6, xa_air_h2l_emit_map_get_raw/4, xa_air_h2l_emit_map_get_fix/4, xa_air_h2l_emit_map_get_str/4, xa_air_h2l_emit_map_get/5, xa_air_h2l_emit_map_has/6, xa_air_h2l_emit_get_or/9, xa_air_h2l_drop_attr/2, xa_air_h2l_drop_attr_loop/3, xa_air_h2l_getor_callee/6, xa_air_h2l_lower_get_or/5, xa_air_h2l_f64_bin_lop/1, xa_air_h2l_contract_mul/3, xa_air_h2l_contract_inst/3, xa_air_h2l_contract_insts/6, xa_air_h2l_contract_blks/6, xa_air_h2l_contract_fn/1, xa_air_h2l_fma_inline_p/4, xa_air_h2l_fma_known_p/3, xa_air_h2l_mark_fma_args/7, xa_air_h2l_f64_cmp_pred/1, xa_air_h2l_lookup_unboxed_f64/2, xa_air_h2l_unbox_f64_chk/5, xa_air_h2l_box_f64_to/5, xa_air_h2l_emit_f64_from_fix/6, xa_air_h2l_f2i_p/4, xa_air_h2l_emit_f64_to_int/5, xa_air_h2l_emit_f64_num/5, xa_air_h2l_emit_f64_dyn_unboxed_ex/4, xa_air_h2l_emit_f64_dyn_unboxed/3, xa_air_h2l_emit_f64_bin/10, xa_air_h2l_f64_un_lop/1, xa_air_h2l_emit_f64_unop/8, xa_air_h2l_emit_f64_cmp/8, xa_air_h2l_emit_f64_unbox/4, xa_air_h2l_box_i64_idx_op/4, xa_air_h2l_reuse_attrs/2, xa_air_h2l_const_nonneg_idx/4, xa_air_h2l_emit_f64_to_str/11, xa_air_h2l_check_known_p/3, xa_air_h2l_inst/4, xa_air_h2l_f64_const_raw/3, xa_air_h2l_arg_fix_p/7, xa_air_h2l_f64v_red_p/4, xa_air_h2l_emit_f64v_red/6, xa_air_h2l_f64v_sc_site/4, xa_air_h2l_all_val_ops_p/2, xa_air_h2l_f64v_sc_idx/1, xa_air_h2l_f64v_sc_rest/2, xa_air_h2l_emit_f64v_sc/10, xa_air_h2l_inst_slow/11, xa_air_h2l_maybe_fxuse_inst/7]).

%% Chase the `h.refine`/`h.check` substitution map up to 64 hops to find the underlying SSA value name.
xa_air_h2l_resolve_var(Vn, Subst, Steps) ->
    case (Steps >= 64) of
        true -> Vn;
        false ->
            Nv = xa_sb_get_val(Vn, Subst),
            case (Nv =:= nil orelse Nv =:= []) of
                true -> Vn;
                false -> xa_air_h2l_resolve_var(Nv, Subst, al_wrap((Steps + 1)))
            end
    end.

%% Rewrite SSA variable arguments inside a `blk-ref` operand through the substitution map.
xa_air_h2l_subst_blkref(Opnd, Subst) ->
    case ((is_list(Opnd) andalso Opnd =/= []) andalso (al_car(Opnd) =:= 'blk-ref')) of
        true ->
            Args = al_nth(2, Opnd),
            Next = xa_air_h2l_subst_ops(Args, Subst),
            case (Args =:= Next) of
                true -> Opnd;
                false -> ['blk-ref', al_nth(1, Opnd), Next]
            end;
        false -> Opnd
    end.

%% Rewrite a single AIR operand, keeping the original record when an alias does not change it.
xa_air_h2l_subst_op(Opnd, Subst) ->
    case (not (is_list(Opnd) andalso Opnd =/= [])) of
        true -> Opnd;
        false ->
            Tag = al_car(Opnd),
            case (Tag =:= var) of
                true -> V = al_car(al_cdr(Opnd)),
                Root = xa_air_h2l_resolve_var(V, Subst, 0),
                case (V =:= Root) of
                    true -> Opnd;
                    false -> [var, Root]
                end;
                false -> case (Tag =:= 'blk-ref') of
                    true -> xa_air_h2l_subst_blkref(Opnd, Subst);
                    false -> case (Tag =:= 'sw-arm') of
                        true -> Ref = al_nth(2, Opnd),
                        Next = xa_air_h2l_subst_blkref(Ref, Subst),
                        case (Ref =:= Next) of
                            true -> Opnd;
                            false -> ['sw-arm', al_nth(1, Opnd), Next]
                        end;
                        false -> Opnd
                    end
                end
            end
    end.

%% Copy the checked prefix only after finding a changed operand.
% local
xa_air_h2l_subst_prefix(Ops, Stop, Acc) ->
    case (Ops =:= Stop) of
        true -> Acc;
        false -> xa_air_h2l_subst_prefix(al_cdr(Ops), Stop, al_cons(al_car(Ops), Acc))
    end.

%% Rewrite the suffix once the first alias is found.
% local
xa_air_h2l_subst_tail(Ops, Subst, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_h2l_subst_tail(al_cdr(Ops), Subst, al_cons(xa_air_h2l_subst_op(al_car(Ops), Subst), Acc))
    end.

%% Find the first changed operand, returning the input list without allocation if nothing changes.
% local
xa_air_h2l_subst_scan(Ops, Orig, Subst) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Orig;
        false ->
            Next = xa_air_h2l_subst_op(al_car(Ops), Subst),
            case (Next =:= al_car(Ops)) of
                true -> xa_air_h2l_subst_scan(al_cdr(Ops), Orig, Subst);
                false -> xa_air_h2l_subst_tail(al_cdr(Ops), Subst, al_cons(Next, xa_air_h2l_subst_prefix(Orig, Ops, nil)))
            end
    end.

%% Reuse the original operand list unless the refine/check map actually rewrites it.
xa_air_h2l_subst_ops(Ops, Subst) ->
    case ((Ops =:= nil orelse Ops =:= []) orelse (al_len(Subst) =:= 0)) of
        true -> Ops;
        false -> xa_air_h2l_subst_scan(Ops, Ops, Subst)
    end.

%% Direct runtime-mapped H ops (fallback for larger vec.new or ops without inline fast paths)
xa_air_h2l_rt_op_name(Op, Args) ->
    case (Op =:= "h.div") of
        true -> "rt_div2";
        false -> case (Op =:= "h.mod") of
            true -> "rt_mod2";
            false -> case (Op =:= "h.vec.len") of
                true -> "rt_b_vec_len";
                false -> case (Op =:= "h.vec.new") of
                    true -> "rt_b_vec";
                    false -> case (Op =:= "h.vec.ref") of
                        true -> "rt_b_vec_ref";
                        false -> case (Op =:= "h.vec.set") of
                            true -> "rt_b_vec_set";
                            false -> case (Op =:= "h.vec.set.reuse") of
                                true -> "rt_fbip_vec_set";
                                false -> case (Op =:= "h.str.len") of
                                    true -> "rt_b_string_length";
                                    false -> case (Op =:= "h.str.byte") of
                                        true -> "rt_b_char_code_at";
                                        false -> case (Op =:= "h.str.cat") of
                                            true -> case (xa_list_len(Args) =:= 2) of
                                                true -> "rt_str_append2";
                                                false -> "rt_b_string_append"
                                            end;
                                            false -> case (Op =:= "h.map.get") of
                                                true -> "rt_b_map_get";
                                                false -> case (Op =:= "h.map.put") of
                                                    true -> "rt_b_map_put";
                                                    false -> case (Op =:= "h.map.put.reuse") of
                                                        true -> "rt_fbip_map_put";
                                                        false -> case (Op =:= "h.rev.reuse") of
                                                            true -> "rt_fbip_reverse";
                                                            false -> case (Op =:= "h.f64.box") of
                                                                true -> "rt_f64_box";
                                                                false -> case (Op =:= "h.f64.unbox") of
                                                                    true -> "rt_f64_unbox";
                                                                    false -> case (Op =:= "h.fuel") of
                                                                        true -> "rt_sandbox_tick";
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
            end
        end
    end.

%% Pair alloc / car / cdr
%% Lower `h.cons` into a 24-byte `l.alloc` (header 6152), car/cdr stores at offsets 8 and 16, and tag-1
%% pointer tagging.
xa_air_h2l_emit_cons(AOp, BOp, Dst, Facts, Attrs, St) ->
    Pr = xa_air_h2l_emit_fresh("ptr", "l.alloc", [['imm-i', 24], ['imm-i', 6152]], St),
    P = al_car(Pr),
    _Th1 = xa_air_h2l_emit(nil, "l.store", [['imm-type', "val"], [var, P], ['imm-i', 8], AOp], nil, al_cdr(Pr)),
    _Th2 = xa_air_h2l_emit(nil, "l.store", [['imm-type', "val"], [var, P], ['imm-i', 16], BOp], nil, _Th1),
    xa_air_h2l_emit_facts([[Dst, "val"]], "l.tag", [[var, P], ['imm-i', 1]], Facts, Attrs, _Th2).

%% Lower `h.car`/`h.cdr` into a direct `l.load` when known-pair, a tag-1 trap-pair check when proven
%% non-nil, otherwise check tag 1, return `nil` on `nil` (word 7), or trap `pair`.
xa_air_h2l_emit_car_cdr(Off, XOp, Dst, KnownPair, NonNilP, St) ->
    case al_truthy(KnownPair) of
        true -> xa_air_h2l_emit_dst(Dst, "val", "l.load", [['imm-type', "val"], XOp, ['imm-i', Off]], nil, St);
        false -> case al_truthy(NonNilP) of
            true -> Src = xa_air_h2l_st_src(St),
            Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [XOp], St),
            Tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wr)], ['imm-i', 7]], al_cdr(Wr)),
            Ipr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tgr)], ['imm-i', 1]], al_cdr(Tgr)),
            Brp = xa_air_h2l_fresh_blk(al_cdr(Ipr)),
            Pblk = al_car(Brp),
            Brt = xa_air_h2l_ensure_type_trap_blk("pair", Src, al_cdr(Brp)),
            Tblk = al_car(Brt),
            _Th1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Ipr), Pblk, nil, Tblk, nil, Src), al_cdr(Brt)),
            _Th2 = xa_air_h2l_finish_local_trap_blk("pair", Tblk, Src, _Th1),
            _Th3 = xa_air_h2l_open_blk(Pblk, nil, nil, _Th2),
            xa_air_h2l_emit_dst(Dst, "val", "l.load", [['imm-type', "val"], XOp, ['imm-i', Off]], nil, _Th3);
            false -> Src_1 = xa_air_h2l_st_src(St),
            Wr_1 = xa_air_h2l_emit_fresh("i64", "l.val.bits", [XOp], St),
            W = al_car(Wr_1),
            Tgr_1 = xa_air_h2l_emit_fresh("i64", "l.and", [[var, W], ['imm-i', 7]], al_cdr(Wr_1)),
            Ipr_1 = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tgr_1)], ['imm-i', 1]], al_cdr(Tgr_1)),
            Brp_1 = xa_air_h2l_fresh_blk(al_cdr(Ipr_1)),
            Pblk_1 = al_car(Brp_1),
            Brc = xa_air_h2l_fresh_blk(al_cdr(Brp_1)),
            Cblk = al_car(Brc),
            Brn = xa_air_h2l_fresh_blk(al_cdr(Brc)),
            Nblk = al_car(Brn),
            Brt_1 = xa_air_h2l_ensure_type_trap_blk("pair", Src_1, al_cdr(Brn)),
            Tblk_1 = al_car(Brt_1),
            Brj = xa_air_h2l_fresh_blk(al_cdr(Brt_1)),
            Jblk = al_car(Brj),
            St1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Ipr_1), Pblk_1, nil, Cblk, nil, Src_1), al_cdr(Brj)),
            St2 = xa_air_h2l_open_blk(Pblk_1, nil, nil, St1),
            Lr = xa_air_h2l_emit_fresh("val", "l.load", [['imm-type', "val"], XOp, ['imm-i', Off]], St2),
            St3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Lr)], Src_1), al_cdr(Lr)),
            St4 = xa_air_h2l_open_blk(Cblk, nil, ["cold"], St3),
            Inr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, W], ['imm-i', 7]], St4),
            St5 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Inr), Nblk, nil, Tblk_1, nil, Src_1), al_cdr(Inr)),
            St5b = xa_air_h2l_finish_local_trap_blk("pair", Tblk_1, Src_1, St5),
            St6 = xa_air_h2l_open_blk(Nblk, nil, ["cold"], St5b),
            Rnr = xa_air_h2l_emit_fresh("val", "h.const", [['imm-nil']], St6),
            _Th1_1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Rnr)], Src_1), al_cdr(Rnr)),
            xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, _Th1_1)
        end
    end.

%% For a proven pair-or-nil, branch on nil alone and retain the nil result without touching memory.
xa_air_h2l_emit_list_field(Off, XOp, Dst, St) ->
    Src = xa_air_h2l_st_src(St),
    Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [XOp], St),
    Nr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Wr)], ['imm-i', 7]], al_cdr(Wr)),
    P = xa_air_h2l_fresh_blk(al_cdr(Nr)),
    N = xa_air_h2l_fresh_blk(al_cdr(P)),
    J = xa_air_h2l_fresh_blk(al_cdr(N)),
    Ps = begin
        _Th1 = al_cdr(J),
        _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Nr), al_car(N), nil, al_car(P), nil, Src), _Th1),
        xa_air_h2l_open_blk(al_car(P), nil, nil, _Th2)
    end,
    Lr = xa_air_h2l_emit_fresh("val", "l.load", [['imm-type', "val"], XOp, ['imm-i', Off]], Ps),
    Ns = begin
        _Th1_1 = al_cdr(Lr),
        _Th2_1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(al_car(J), [al_car(Lr)], Src), _Th1_1),
        xa_air_h2l_open_blk(al_car(N), nil, ["cold"], _Th2_1)
    end,
    Nv = xa_air_h2l_emit_fresh("val", "h.const", [['imm-nil']], Ns),
    _Th1_2 = al_cdr(Nv),
    _Th2_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(al_car(J), [al_car(Nv)], Src), _Th1_2),
    xa_air_h2l_open_blk(al_car(J), [[Dst, "val", nil]], nil, _Th2_2).

%% Lower pair access without computing arithmetic metadata, selecting the weakest check needed by the operand facts.
xa_air_h2l_lower_car_cdr(Op, Dsts, OrigArgs, Args, Attrs, Valtbl, Blocks, St) ->
    X = al_car(Args),
    O = al_car(OrigArgs),
    Kmap = xa_air_h2l_st_kmap(St),
    K = xa_air_v_get_attr(Attrs, "k0"),
    Nn = (not al_null(xa_air_v_get_attr(Attrs, "non-nil"))),
    Dst = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> al_car(al_car(Dsts));
        false -> nil
    end,
    Off = case (Op =:= "h.car") of
        true -> 7;
        false -> 15
    end,
    Xk = xa_air_h2l_op_known_kind(X, Kmap, Valtbl, Blocks),
    Kp = case (al_cdr(K) =:= "pair") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_h2l_op_is_kind_p(O, Kmap, "pair") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_air_h2l_op_is_kind_p(X, Kmap, "pair")
            end
    end,
    Kl = case (not al_truthy(Kp)) of
        true ->
            case (al_cdr(K) =:= "list") of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    case xa_air_h2l_op_is_kind_p(O, Kmap, "list") of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            xa_air_h2l_op_is_kind_p(X, Kmap, "list")
                    end
            end;
        false -> nil
    end,
    case ((not al_truthy(Kp)) andalso
        (not al_truthy(Kl)) andalso
        (not al_truthy(xa_air_h2l_kind_may_be_p(Xk, "pair")))) of
        true -> case (Xk =:= "nil") of
            true -> xa_air_h2l_emit_dst(Dst, "val", "h.const", [['imm-nil']], nil, St);
            false ->
                xa_air_h2l_emit_facts(
                    Dsts,
                    "call.rt",
                    [
                        [
                            'imm-sym',
                            case (Op =:= "h.car") of
                                true -> "rt_b_car";
                                false -> "rt_b_cdr"
                            end
                        ],
                        X
                    ],
                    nil,
                    Attrs,
                    St
                )
        end;
        false -> case (al_truthy(Kl) andalso (not al_truthy(Nn))) of
            true -> xa_air_h2l_emit_list_field(Off, X, Dst, St);
            false -> xa_air_h2l_emit_car_cdr(
                Off,
                X,
                Dst,
                case Kp of
                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                    _ ->
                        case al_truthy(Kl) of true -> Nn; false -> nil end
                end,
                Nn,
                St
            )
        end
    end.

%% Lower `(at x i)` of unknown kind: a plain vector (tag 5, subtag 104) with a fixnum 0 <= i < len loads inline; any
%% other value or index takes a cold `rt_b_at` call, so results and errors are unchanged.
xa_air_h2l_emit_at_fast(XOp, IOp, ConstK, KnownFix, Dst, St) ->
    Src = xa_air_h2l_st_src(St),
    Brs = xa_air_h2l_fresh_blk(St),
    Sblk = al_car(Brs),
    Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
    Jblk = al_car(Brj),
    Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [XOp], al_cdr(Brj)),
    Tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wr)], ['imm-i', 7]], al_cdr(Wr)),
    I5r = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tgr)], ['imm-i', 5]], al_cdr(Tgr)),
    Brh = xa_air_h2l_fresh_blk(al_cdr(I5r)),
    St1 = begin
        _Th1 = al_cdr(Brh),
        _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(I5r), al_car(Brh), nil, Sblk, nil, Src), _Th1),
        xa_air_h2l_open_blk(al_car(Brh), nil, nil, _Th2)
    end,
    Hdrr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], XOp, ['imm-i', -5]], St1),
    Subr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Hdrr)], ['imm-i', 248]], al_cdr(Hdrr)),
    Isr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Subr)], ['imm-i', 104]], al_cdr(Subr)),
    Brl = xa_air_h2l_fresh_blk(al_cdr(Isr)),
    St2 = begin
        _Th1_1 = al_cdr(Brl),
        _Th2_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Isr), al_car(Brl), nil, Sblk, nil, Src), _Th1_1),
        xa_air_h2l_open_blk(al_car(Brl), nil, nil, _Th2_1)
    end,
    St3 = case ((not (ConstK =:= nil orelse ConstK =:= [])) orelse al_truthy(KnownFix)) of
        true -> St2;
        false ->
            Wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", [IOp], St2),
            Itr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wir)], ['imm-i', 7]], al_cdr(Wir)),
            Ifr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Itr)], ['imm-i', 0]], al_cdr(Itr)),
            Bri = xa_air_h2l_fresh_blk(al_cdr(Ifr)),
            _Th1_2 = al_cdr(Bri),
            _Th2_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Ifr), al_car(Bri), nil, Sblk, nil, Src), _Th1_2),
            xa_air_h2l_open_blk(al_car(Bri), nil, nil, _Th2_2)
    end,
    Uir = case (not (ConstK =:= nil orelse ConstK =:= [])) of
        true -> al_cons(['imm-i', ConstK], St3);
        false ->
            Wir_1 = xa_air_h2l_emit_fresh("i64", "l.val.bits", [IOp], St3),
            Sr = xa_air_h2l_emit_fresh("i64", "l.sar", [[var, al_car(Wir_1)], ['imm-i', 3]], al_cdr(Wir_1)),
            al_cons([var, al_car(Sr)], al_cdr(Sr))
    end,
    UiOp = al_car(Uir),
    Lr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], XOp, ['imm-i', 3]], al_cdr(Uir)),
    Bndr = xa_air_h2l_emit_fresh("b1", "l.ult", [UiOp, [var, al_car(Lr)]], al_cdr(Lr)),
    Brf = xa_air_h2l_fresh_blk(al_cdr(Bndr)),
    St4 = begin
        _Th1_3 = al_cdr(Brf),
        _Th2_3 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Bndr), al_car(Brf), nil, Sblk, nil, Src), _Th1_3),
        xa_air_h2l_open_blk(al_car(Brf), nil, nil, _Th2_3)
    end,
    Er = case (not (ConstK =:= nil orelse ConstK =:= [])) of
        true ->
            xa_air_h2l_emit_fresh(
                "val",
                "l.load",
                [['imm-type', "val"], XOp, ['imm-i', (11 + (8 * ConstK))]],
                St4
            );
        false ->
            xa_air_h2l_emit_fresh(
                "val",
                "l.loadx",
                [['imm-type', "val"], XOp, UiOp, ['imm-i', 8], ['imm-i', 11]],
                St4
            )
    end,
    St5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Er)], Src), al_cdr(Er)),
    St6 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St5),
    Svr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', "rt_b_at"], XOp, IOp], St6),
    St7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Svr)], Src), al_cdr(Svr)),
    xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St7).

%% Emit the tag-5 and header-subtag `sub` checks on `x-op`, branching to `fail-blk` on a mismatch; returns the state
%% positioned in the block where both checks passed.
xa_air_h2l_emit_subtag_guard(XOp, Sub, FailBlk, Src, St) ->
    Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [XOp], St),
    Tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wr)], ['imm-i', 7]], al_cdr(Wr)),
    I5r = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tgr)], ['imm-i', 5]], al_cdr(Tgr)),
    Brh = xa_air_h2l_fresh_blk(al_cdr(I5r)),
    St1 = begin
        _Th1 = al_cdr(Brh),
        _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(I5r), al_car(Brh), nil, FailBlk, nil, Src), _Th1),
        xa_air_h2l_open_blk(al_car(Brh), nil, nil, _Th2)
    end,
    Hdrr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], XOp, ['imm-i', -5]], St1),
    Subr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Hdrr)], ['imm-i', 248]], al_cdr(Hdrr)),
    Isr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Subr)], ['imm-i', Sub]], al_cdr(Subr)),
    Brl = xa_air_h2l_fresh_blk(al_cdr(Isr)),
    _Th1_1 = al_cdr(Brl),
    _Th2_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Isr), al_car(Brl), nil, FailBlk, nil, Src), _Th1_1),
    xa_air_h2l_open_blk(al_car(Brl), nil, nil, _Th2_1).

%% Emit the fixnum-tag check on `i-op`, branching to `fail-blk` otherwise; returns the state positioned in the block
%% where it passed.
xa_air_h2l_emit_fix_guard(IOp, FailBlk, Src, St) ->
    Wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", [IOp], St),
    Itr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wir)], ['imm-i', 7]], al_cdr(Wir)),
    Ifr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Itr)], ['imm-i', 0]], al_cdr(Itr)),
    Bri = xa_air_h2l_fresh_blk(al_cdr(Ifr)),
    _Th1 = al_cdr(Bri),
    _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Ifr), al_car(Bri), nil, FailBlk, nil, Src), _Th1),
    xa_air_h2l_open_blk(al_car(Bri), nil, nil, _Th2).

%% Continue in a fresh block after a successful runtime guard, or branch to the shared fallback.
xa_air_h2l_guard(Cmp, Args, Fail, Src, St) ->
    Test = xa_air_h2l_emit_fresh("b1", Cmp, Args, St),
    Next = xa_air_h2l_fresh_blk(al_cdr(Test)),
    _Th1 = al_cdr(Next),
    _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Test), al_car(Next), nil, Fail, nil, Src), _Th1),
    xa_air_h2l_open_blk(al_car(Next), nil, nil, _Th2).

%% Guard an inline FFI base pointer (and optional byte offset) as fixnums with `wp > 0` (and `wp + wo > 0`),
%% branching to `fail` on any edge case and returning `(cons ptr-var st)` in the open fast block.
% local
xa_air_h2l_emit_ffi_ptr_guard(POp, OffOp, Kp, Koff, Fail, Src, St) ->
    S0 = case al_truthy(Kp) of
        true -> St;
        false -> xa_air_h2l_emit_fix_guard(POp, Fail, Src, St)
    end,
    Wpr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [POp], S0),
    S1 = xa_air_h2l_guard("l.gt", [[var, al_car(Wpr)], ['imm-i', 0]], Fail, Src, al_cdr(Wpr)),
    case (OffOp =:= nil orelse OffOp =:= []) of
        true ->
            Sr = xa_air_h2l_emit_fresh("i64", "l.shr", [[var, al_car(Wpr)], ['imm-i', 3]], S1),
            xa_air_h2l_emit_fresh_attrs(
                "ptr",
                "l.i64.to.ptr",
                [[var, al_car(Sr)]],
                [["cap", "ffi"]],
                al_cdr(Sr)
            );
        false ->
            S2 = case al_truthy(Koff) of
                true -> S1;
                false -> xa_air_h2l_emit_fix_guard(OffOp, Fail, Src, S1)
            end,
            Wor = xa_air_h2l_emit_fresh("i64", "l.val.bits", [OffOp], S2),
            Sumr = xa_air_h2l_emit_fresh("i64", "l.add", [[var, al_car(Wpr)], [var, al_car(Wor)]], al_cdr(Wor)),
            S3 = xa_air_h2l_guard("l.gt", [[var, al_car(Sumr)], ['imm-i', 0]], Fail, Src, al_cdr(Sumr)),
            Sr_1 = xa_air_h2l_emit_fresh("i64", "l.shr", [[var, al_car(Sumr)], ['imm-i', 3]], S3),
            xa_air_h2l_emit_fresh_attrs(
                "ptr",
                "l.i64.to.ptr",
                [[var, al_car(Sr_1)]],
                [["cap", "ffi"]],
                al_cdr(Sr_1)
            )
    end.

%% Guard inline FFI base pointer and byte offset as fixnums with `wp > 0` and `wp + wo > 0`, returning
%% `(list base-ptr off-i64 st)` in the open fast block so LICM hoists `base-ptr` and `l.loadx`/`l.storex` fold constants.
% local
xa_air_h2l_emit_ffi_base_off(POp, OffOp, Kp, Koff, Fail, Src, St) ->
    S0 = case al_truthy(Kp) of
        true -> St;
        false -> xa_air_h2l_emit_fix_guard(POp, Fail, Src, St)
    end,
    Wpr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [POp], S0),
    S1 = xa_air_h2l_guard("l.gt", [[var, al_car(Wpr)], ['imm-i', 0]], Fail, Src, al_cdr(Wpr)),
    S2 = case al_truthy(Koff) of
        true -> S1;
        false -> xa_air_h2l_emit_fix_guard(OffOp, Fail, Src, S1)
    end,
    Wor = xa_air_h2l_emit_fresh("i64", "l.val.bits", [OffOp], S2),
    Sumr = xa_air_h2l_emit_fresh("i64", "l.add", [[var, al_car(Wpr)], [var, al_car(Wor)]], al_cdr(Wor)),
    S3 = xa_air_h2l_guard("l.gt", [[var, al_car(Sumr)], ['imm-i', 0]], Fail, Src, al_cdr(Sumr)),
    Br = xa_air_h2l_emit_fresh("i64", "l.shr", [[var, al_car(Wpr)], ['imm-i', 3]], S3),
    Pr = xa_air_h2l_emit_fresh_attrs(
        "ptr",
        "l.i64.to.ptr",
        [[var, al_car(Br)]],
        [["cap", "ffi"]],
        al_cdr(Br)
    ),
    Or1 = xa_air_h2l_emit_fresh("i64", "l.sar", [[var, al_car(Wor)], ['imm-i', 3]], al_cdr(Pr)),
    [al_car(Pr), al_car(Or1), al_cdr(Or1)].

%% True for an `ffi-read-f64` / `ffi-read-f32` call lowered inline to an unboxed `f64` join.
xa_air_h2l_ffi_f64_read_p(Cname, Args, Valtbl) ->
    (((Cname =:= "rt_ffi_read_f64") orelse (Cname =:= "rt_ffi_read_f32")) andalso
        (xa_list_len(Args) =:= 3) andalso
        (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
        (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val")).

%% True for an `ffi-write-f64` / `ffi-write-f32` call lowered inline as an unboxed `f64` consumer.
xa_air_h2l_ffi_f64_write_p(Cname, Args, Valtbl) ->
    (((Cname =:= "rt_ffi_write_f64") orelse (Cname =:= "rt_ffi_write_f32")) andalso
        (xa_list_len(Args) =:= 4) andalso
        (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
        (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val") andalso
        (xa_air_v_op_type(al_nth(3, Args), Valtbl) =:= "val")).

%% True for an `ffi-f64-dot-ptr` call lowered through `rt_ffi_f64_dot_ptr_u` to an unboxed `f64`.
xa_air_h2l_ffi_f64_dot_p(Cname, Args, Dst, Valtbl) ->
    ((not (Dst =:= nil orelse Dst =:= [])) andalso
        (Cname =:= "rt_ffi_f64_dot_ptr") andalso
        (xa_list_len(Args) =:= 4) andalso
        (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
        (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val") andalso
        (xa_air_v_op_type(al_nth(3, Args), Valtbl) =:= "val")).

%% Lower `(ffi-read-f64 p off)` / `(ffi-read-f32 p off)` inline with canonical sandbox/address guards into an
%% unboxed `f64` join (`cvtss2sd`/`fcvt` widens f32), eliding heap boxing for f64 consumers.
% local
xa_air_h2l_emit_ffi_f64_read(F32P, Args, OrigArgs, Valtbl, Blocks, Kmap, Dst, Facts, Attrs, St0) ->
    Src = xa_air_h2l_st_src(St0),
    Slow = xa_air_h2l_fresh_blk(St0),
    Fail = al_car(Slow),
    Join = xa_air_h2l_fresh_blk(al_cdr(Slow)),
    Sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        [['imm-type', "i64"], ['imm-sym', "sandbox"]],
        al_cdr(Join)
    ),
    Sbc = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Sbm)], ['imm-i', 2]], al_cdr(Sbm)),
    Sbo = xa_air_h2l_fresh_blk(al_cdr(Sbc)),
    S0 = begin
        _Th1 = al_cdr(Sbo),
        _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Sbc), Fail, nil, al_car(Sbo), nil, Src), _Th1),
        xa_air_h2l_open_blk(al_car(Sbo), nil, nil, _Th2)
    end,
    Kp = xa_air_h2l_arg_fix_p(1, nil, OrigArgs, Args, Kmap, Valtbl, Blocks),
    Koff = xa_air_h2l_arg_fix_p(2, nil, OrigArgs, Args, Kmap, Valtbl, Blocks),
    Bo = xa_air_h2l_emit_ffi_base_off(al_nth(1, Args), al_nth(2, Args), Kp, Koff, Fail, Src, S0),
    Mty = case al_truthy(F32P) of
        true -> "f32";
        false -> "f64"
    end,
    Lr = xa_air_h2l_emit_fresh(
        Mty,
        "l.loadx",
        [['imm-type', Mty], [var, al_nth(0, Bo)], [var, al_nth(1, Bo)], ['imm-i', 1], ['imm-i', 0]],
        al_nth(2, Bo)
    ),
    Fr = case al_truthy(F32P) of
        true -> xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", [[var, al_car(Lr)]], al_cdr(Lr));
        false -> Lr
    end,
    S1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(al_car(Join), [al_car(Fr)], Src), al_cdr(Fr)),
    S2 = xa_air_h2l_open_blk(Fail, nil, ["cold"], S1),
    Cattrs = case (Attrs =:= nil orelse Attrs =:= []) of
        true -> [["cap", "ffi"]];
        false -> Attrs
    end,
    Cv = xa_air_h2l_emit_fresh_attrs("val", "call.rt", Args, Cattrs, S2),
    Uv = xa_air_h2l_emit_fresh(
        "f64",
        "call.rt",
        [['imm-sym', "rt_f64_unbox"], [var, al_car(Cv)]],
        al_cdr(Cv)
    ),
    S3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(al_car(Join), [al_car(Uv)], Src), al_cdr(Uv)),
    Fvr = xa_air_h2l_fresh_val(S3),
    S4 = xa_air_h2l_open_blk(al_car(Join), [[al_car(Fvr), "f64", nil]], nil, al_cdr(Fvr)),
    al_cdr(xa_air_h2l_box_f64_to(al_car(Fvr), Dst, Facts, nil, S4)).

%% Lower `(ffi-write-f64 p off v)` / `(ffi-write-f32 p off v)` inline, reading unboxed `f64` directly from
%% `f64-unbox-map` (re-boxing only on the cold fallback for sandbox/OOB/BigInt/non-f64 values).
% local
xa_air_h2l_emit_ffi_f64_write(F32P, Args, OrigArgs, Valtbl, Blocks, Kmap, Dst, Attrs, St0) ->
    XOp = al_nth(3, Args),
    UvX = xa_air_h2l_lookup_unboxed_f64(XOp, St0),
    Src = xa_air_h2l_st_src(St0),
    Slow = xa_air_h2l_fresh_blk(St0),
    Fail = al_car(Slow),
    Join = xa_air_h2l_fresh_blk(al_cdr(Slow)),
    Sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        [['imm-type', "i64"], ['imm-sym', "sandbox"]],
        al_cdr(Join)
    ),
    Sbc = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Sbm)], ['imm-i', 2]], al_cdr(Sbm)),
    Sbo = xa_air_h2l_fresh_blk(al_cdr(Sbc)),
    S0 = begin
        _Th1 = al_cdr(Sbo),
        _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Sbc), Fail, nil, al_car(Sbo), nil, Src), _Th1),
        xa_air_h2l_open_blk(al_car(Sbo), nil, nil, _Th2)
    end,
    Kp = xa_air_h2l_arg_fix_p(1, nil, OrigArgs, Args, Kmap, Valtbl, Blocks),
    Koff = xa_air_h2l_arg_fix_p(2, nil, OrigArgs, Args, Kmap, Valtbl, Blocks),
    Bo = xa_air_h2l_emit_ffi_base_off(al_nth(1, Args), al_nth(2, Args), Kp, Koff, Fail, Src, S0),
    Kx = case (not (UvX =:= nil orelse UvX =:= [])) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_h2l_arg_kind_p(3, nil, OrigArgs, Args, Kmap, "f64")
    end,
    Fr = xa_air_h2l_unbox_f64_chk(XOp, Kx, Fail, Src, al_nth(2, Bo)),
    Lane = case al_truthy(F32P) of
        true -> xa_air_h2l_emit_fresh("f32", "l.cvt.f32.f64", [[var, al_car(Fr)]], al_cdr(Fr));
        false -> Fr
    end,
    Mty = case al_truthy(F32P) of
        true -> "f32";
        false -> "f64"
    end,
    S1 = xa_air_h2l_emit_facts(
        nil,
        "l.storex",
        [
            ['imm-type', Mty],
            [var, al_nth(0, Bo)],
            [var, al_nth(1, Bo)],
            ['imm-i', 1],
            ['imm-i', 0],
            [var, al_car(Lane)]
        ],
        nil,
        nil,
        al_cdr(Lane)
    ),
    Nr = xa_air_h2l_emit_fresh("val", "h.const", [['imm-nil']], S1),
    S2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(al_car(Join), [al_car(Nr)], Src), al_cdr(Nr)),
    S3 = xa_air_h2l_open_blk(Fail, nil, ["cold"], S2),
    Cattrs = case (Attrs =:= nil orelse Attrs =:= []) of
        true -> [["cap", "ffi"]];
        false -> Attrs
    end,
    Ret = case (not (UvX =:= nil orelse UvX =:= [])) of
        true ->
            Bx = xa_air_h2l_box_f64_to(UvX, nil, nil, nil, S3),
            xa_air_h2l_emit_fresh_attrs(
                "val",
                "call.rt",
                [al_nth(0, Args), al_nth(1, Args), al_nth(2, Args), [var, al_car(Bx)]],
                Cattrs,
                al_cdr(Bx)
            );
        false -> xa_air_h2l_emit_fresh_attrs("val", "call.rt", Args, Cattrs, S3)
    end,
    S4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(al_car(Join), [al_car(Ret)], Src), al_cdr(Ret)),
    xa_air_h2l_open_blk(al_car(Join), [[Dst, "val", nil]], nil, S4).

%% Lower `(ffi-f64-dot-ptr a b n)` through its zero-alloc raw-f64 entry `rt_ffi_f64_dot_ptr_u`.
% local
xa_air_h2l_emit_ffi_f64_dot(Args, Dst, Facts, Attrs, St) ->
    Cattrs = case (Attrs =:= nil orelse Attrs =:= []) of
        true -> [["cap", "ffi"]];
        false -> Attrs
    end,
    Ur = xa_air_h2l_emit_fresh_attrs(
        "f64",
        "call.rt",
        al_cons(['imm-sym', "rt_ffi_f64_dot_ptr_u"], al_cdr(Args)),
        Cattrs,
        St
    ),
    al_cdr(xa_air_h2l_box_f64_to(al_car(Ur), Dst, Facts, nil, al_cdr(Ur))).

%% Inline constant-length (`0 <= klen <= 64`) `ffi-memcpy` / `ffi-copy-at` into `l.memcpy` with canonical
%% `(tc.load sandbox == 2)` and address guards, falling back to the cold runtime routine on edge cases.
% local
xa_air_h2l_emit_ffi_copy(CopyAtP, Args, OrigArgs, Klen, Valtbl, Blocks, Kmap, Dst, Attrs, St0) ->
    Src = xa_air_h2l_st_src(St0),
    Slow = xa_air_h2l_fresh_blk(St0),
    Fail = al_car(Slow),
    Join = xa_air_h2l_fresh_blk(al_cdr(Slow)),
    Sbm = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        [['imm-type', "i64"], ['imm-sym', "sandbox"]],
        al_cdr(Join)
    ),
    Sbc = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Sbm)], ['imm-i', 2]], al_cdr(Sbm)),
    Sbo = xa_air_h2l_fresh_blk(al_cdr(Sbc)),
    S0 = begin
        _Th1 = al_cdr(Sbo),
        _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Sbc), Fail, nil, al_car(Sbo), nil, Src), _Th1),
        xa_air_h2l_open_blk(al_car(Sbo), nil, nil, _Th2)
    end,
    Kd = xa_air_h2l_arg_fix_p(1, nil, OrigArgs, Args, Kmap, Valtbl, Blocks),
    Kdo = case al_truthy(CopyAtP) of
        true -> xa_air_h2l_arg_fix_p(2, nil, OrigArgs, Args, Kmap, Valtbl, Blocks);
        false -> nil
    end,
    Ks = xa_air_h2l_arg_fix_p(
        case al_truthy(CopyAtP) of
            true -> 3;
            false -> 2
        end,
        nil,
        OrigArgs,
        Args,
        Kmap,
        Valtbl,
        Blocks
    ),
    Kso = case al_truthy(CopyAtP) of
        true -> xa_air_h2l_arg_fix_p(4, nil, OrigArgs, Args, Kmap, Valtbl, Blocks);
        false -> nil
    end,
    Dr = xa_air_h2l_emit_ffi_ptr_guard(
        al_nth(1, Args),
        case al_truthy(CopyAtP) of
            true -> al_nth(2, Args);
            false -> nil
        end,
        Kd,
        Kdo,
        Fail,
        Src,
        S0
    ),
    Sr = xa_air_h2l_emit_ffi_ptr_guard(
        al_nth(case al_truthy(CopyAtP) of
            true -> 3;
            false -> 2
        end, Args),
        case al_truthy(CopyAtP) of
            true -> al_nth(4, Args);
            false -> nil
        end,
        Ks,
        Kso,
        Fail,
        Src,
        al_cdr(Dr)
    ),
    S1 = case (Klen > 0) of
        true ->
            xa_air_h2l_emit_facts(
                nil,
                "l.memcpy",
                [[var, al_car(Dr)], [var, al_car(Sr)], ['imm-i', Klen]],
                nil,
                nil,
                al_cdr(Sr)
            );
        false -> al_cdr(Sr)
    end,
    Res = xa_air_h2l_emit_fresh("val", "h.const", [['imm-i', Klen]], S1),
    S2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(al_car(Join), [al_car(Res)], Src), al_cdr(Res)),
    S3 = xa_air_h2l_open_blk(Fail, nil, ["cold"], S2),
    Ret = xa_air_h2l_emit_fresh_attrs(
        "val",
        "call.rt",
        Args,
        case (Attrs =:= nil orelse Attrs =:= []) of
            true -> [["cap", "ffi"]];
            false -> Attrs
        end,
        S3
    ),
    S4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(al_car(Join), [al_car(Ret)], Src), al_cdr(Ret)),
    xa_air_h2l_open_blk(al_car(Join), [[Dst, "val", nil]], nil, S4).

%% Inline certified affine `strbuf-push-byte!` updates for writable builders with spare capacity (the nursery or
%% current arena, or old space outside arenas: `xa-air-h2l-word-owner-guard`, the test the runtime appends apply).
%% Frozen, full, sandboxed, and ill-typed calls branch to the cold `rt_fbip_strbuf_push_byte` slow path. The byte's
%% fixnum check (skipped when `kf` proves it) comes first and the builder's tag and subtag guards are skipped when
%% `ksb` proves it a builder, so the sandbox check heads the checks the writable-flag pass (xa-air-opt-pwf-fn) elides.
% local
xa_air_h2l_emit_strbuf_push_byte(Args, Kf, Ksb, Dst, St) ->
    SbOp = al_nth(1, Args),
    BOp = al_nth(2, Args),
    Src = xa_air_h2l_st_src(St),
    Slow = xa_air_h2l_fresh_blk(St),
    Fail = al_car(Slow),
    Join = xa_air_h2l_fresh_blk(al_cdr(Slow)),
    Sf = case al_truthy(Kf) of
        true -> al_cdr(Join);
        false -> xa_air_h2l_emit_fix_guard(BOp, Fail, Src, al_cdr(Join))
    end,
    Sbm = xa_air_h2l_emit_fresh("i64", "l.tc.load", [['imm-type', "i64"], ['imm-sym', "sandbox"]], Sf),
    S0 = xa_air_h2l_guard("l.ne", [[var, al_car(Sbm)], ['imm-i', 2]], Fail, Src, al_cdr(Sbm)),
    S2 = case al_truthy(Ksb) of
        true -> S0;
        false -> xa_air_h2l_emit_subtag_guard(SbOp, 208, Fail, Src, S0)
    end,
    S3 = xa_air_h2l_word_owner_guard(SbOp, Fail, Src, S2),
    Nr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], SbOp, ['imm-i', 3]], S3),
    Capr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], SbOp, ['imm-i', 11]], al_cdr(Nr)),
    S4 = xa_air_h2l_guard("l.ult", [[var, al_car(Nr)], [var, al_car(Capr)]], Fail, Src, al_cdr(Capr)),
    Bw = xa_air_h2l_emit_fresh("i64", "l.val.bits", [BOp], S4),
    Raw = xa_air_h2l_emit_fresh("i64", "l.sar", [[var, al_car(Bw)], ['imm-i', 3]], al_cdr(Bw)),
    B8 = xa_air_h2l_emit_fresh("i8", "l.trunc", [['imm-type', "i8"], [var, al_car(Raw)]], al_cdr(Raw)),
    S5 = xa_air_h2l_emit_facts(
        nil,
        "l.storex",
        [['imm-type', "i8"], SbOp, [var, al_car(Nr)], ['imm-i', 1], ['imm-i', 19], [var, al_car(B8)]],
        nil,
        nil,
        al_cdr(B8)
    ),
    N1 = xa_air_h2l_emit_fresh("i64", "l.add", [[var, al_car(Nr)], ['imm-i', 1]], S5),
    S6 = xa_air_h2l_emit_facts(
        nil,
        "l.store",
        [['imm-type', "i64"], SbOp, ['imm-i', 3], [var, al_car(N1)]],
        nil,
        nil,
        al_cdr(N1)
    ),
    S7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(al_car(Join), [xa_air_v_op_arg1(SbOp)], Src), S6),
    S8 = xa_air_h2l_open_blk(Fail, nil, ["cold"], S7),
    Ret = xa_air_h2l_emit_fresh("val", "call.rt", Args, S8),
    S9 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(al_car(Join), [al_car(Ret)], Src), al_cdr(Ret)),
    xa_air_h2l_open_blk(al_car(Join), [[Dst, "val", nil]], nil, S9).

%% Lower a length read whose exact value a dominating fact proved (a `len == N` guard edge, or an
%% `h.vec.new` of `N` elements) as that fixnum constant: no header load at all. Alien vectors never change
%% length, so the fact holds for every later read of the same value.
xa_air_h2l_emit_const_len(Nlen, Dst, St) ->
    xa_air_h2l_emit_dst(Dst, "val", "h.const", [['imm-i', Nlen]], nil, St).

%% Lower the length of a typed vector or map (`rt_b_len` on a known one, `rt_b_i64_vec_len`, `rt_b_f64_vec_len`) inline
%% as the element count at +3, the runtime's own formula. Unless `known`, the tag-5/subtag-`sub` check comes first and a
%% mismatch calls `rtn` (cold) for its result or error.
xa_air_h2l_emit_tvec_len(XOp, Sub, Known, Rtn, Dst, St) ->
    case al_truthy(Known) of
        true ->
            Lr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], XOp, ['imm-i', 3]], St),
            Shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Lr)], ['imm-i', 3]], al_cdr(Lr)),
            xa_air_h2l_emit_dst(Dst, "val", "l.fix.word", [[var, al_car(Shr)]], [["tag0", true]], al_cdr(Shr));
        false ->
            Src = xa_air_h2l_st_src(St),
            Brs = xa_air_h2l_fresh_blk(St),
            Sblk = al_car(Brs),
            Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
            Jblk = al_car(Brj),
            St1 = xa_air_h2l_emit_subtag_guard(XOp, Sub, Sblk, Src, al_cdr(Brj)),
            Lr_1 = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], XOp, ['imm-i', 3]], St1),
            Shr_1 = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Lr_1)], ['imm-i', 3]], al_cdr(Lr_1)),
            Fwr = xa_air_h2l_emit_fresh_attrs(
                "val",
                "l.fix.word",
                [[var, al_car(Shr_1)]],
                [["tag0", true]],
                al_cdr(Shr_1)
            ),
            St2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Fwr)], Src), al_cdr(Fwr)),
            St3 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St2),
            Svr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', Rtn], XOp], St3),
            St4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Svr)], Src), al_cdr(Svr)),
            xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St4)
    end.

%% True when argument `j` of an instruction is known to have `kind`: its `kJ` attribute value `ak`, or the kind map
%% entry of the operand before or after substitution.
xa_air_h2l_arg_kind_p(J, Ak, OrigArgs, Args, Kmap, Kind) ->
    case (Ak =:= Kind) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case (J < xa_list_len(OrigArgs)) of
                true ->
                    xa_air_h2l_op_is_kind_p(al_nth(J, OrigArgs), Kmap, Kind);
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (J < xa_list_len(Args)) of
                        true ->
                            xa_air_h2l_op_is_kind_p(al_nth(J, Args), Kmap, Kind);
                        false -> nil
                    end
            end
    end.

%% Header subtag of a typed vector or map kind whose length `rt_b_len` reads at +3, else nil.
xa_air_h2l_tlen_subtag(K) ->
    case (K =:= "i64-vec") of
        true -> 136;
        false -> case (K =:= "f64-vec") of
            true -> 56;
            false -> case (K =:= "f32-vec") of
                true -> 88;
                false -> case (K =:= "i32-vec") of
                    true -> 184;
                    false -> case (K =:= "u8-vec") of
                        true -> 248;
                        false -> case (K =:= "map") of
                            true -> 168;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Proven typed vector or map kind (`xa-air-h2l-tlen-subtag`) of argument `j`, else nil.
xa_air_h2l_arg_tlen_kind(J, Ak, OrigArgs, Args, Kmap) ->
    Oa = case (J < xa_list_len(OrigArgs)) of
        true -> al_nth(J, OrigArgs);
        false -> nil
    end,
    A = case (J < xa_list_len(Args)) of
        true -> al_nth(J, Args);
        false -> nil
    end,
    Ko = case ((not (Oa =:= nil orelse Oa =:= [])) andalso (xa_air_v_op_tag(Oa) =:= var)) of
        true -> xa_sb_get_val(xa_air_v_op_arg1(Oa), Kmap);
        false -> nil
    end,
    Ka = case ((not (A =:= nil orelse A =:= [])) andalso (xa_air_v_op_tag(A) =:= var)) of
        true -> xa_sb_get_val(xa_air_v_op_arg1(A), Kmap);
        false -> nil
    end,
    case (not al_null(xa_air_h2l_tlen_subtag(Ak))) of
        true -> Ak;
        false -> case (not al_null(xa_air_h2l_tlen_subtag(Ko))) of
            true -> Ko;
            false -> case (not al_null(xa_air_h2l_tlen_subtag(Ka))) of
                true -> Ka;
                false -> nil
            end
        end
    end.

%% Lower `(nth k lst)` for a constant 0 <= k <= 3 inline: k pair-guarded cdr steps then a pair-guarded car, any
%% non-pair yielding nil, exactly rt_b_nth's walk for a non-negative fixnum index; no allocation or call.
xa_air_h2l_emit_nth(K, LstOp, Dst, St) ->
    Src = xa_air_h2l_st_src(St),
    Brn = xa_air_h2l_fresh_blk(St),
    Nblk = al_car(Brn),
    Brj = xa_air_h2l_fresh_blk(al_cdr(Brn)),
    Jblk = al_car(Brj),
    R = xa_air_h2l_nth_steps(K, LstOp, Nblk, Src, al_cdr(Brj)),
    Lr = xa_air_h2l_emit_fresh("val", "l.load", [['imm-type', "val"], al_car(R), ['imm-i', 7]], al_cdr(R)),
    St1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Lr)], Src), al_cdr(Lr)),
    St2 = xa_air_h2l_open_blk(Nblk, nil, nil, St1),
    Rnr = xa_air_h2l_emit_fresh("val", "h.const", [['imm-nil']], St2),
    _Th1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Rnr)], Src), al_cdr(Rnr)),
    xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, _Th1).

%% Emit the pair guard on `cur-op` (a non-pair jumps to `nblk`) and, while `k` > 0, a cdr step; returns the operand
%% known to be a pair, with the state positioned after its guard.
xa_air_h2l_nth_steps(K, CurOp, Nblk, Src, St) ->
    Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [CurOp], St),
    Tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wr)], ['imm-i', 7]], al_cdr(Wr)),
    Ipr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tgr)], ['imm-i', 1]], al_cdr(Tgr)),
    Brp = xa_air_h2l_fresh_blk(al_cdr(Ipr)),
    St1 = begin
        _Th1 = al_cdr(Brp),
        _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Ipr), al_car(Brp), nil, Nblk, nil, Src), _Th1),
        xa_air_h2l_open_blk(al_car(Brp), nil, nil, _Th2)
    end,
    case (K =:= 0) of
        true -> al_cons(CurOp, St1);
        false ->
            Dr = xa_air_h2l_emit_fresh("val", "l.load", [['imm-type', "val"], CurOp, ['imm-i', 15]], St1),
            xa_air_h2l_nth_steps(al_wrap((K - 1)), [var, al_car(Dr)], Nblk, Src, al_cdr(Dr))
    end.

%% Inline vec.new / vec.len / vec.ref / str.len / str.byte
%% Emit sequential `l.store` instructions writing vector element operands at byte offsets `16 + 8*i`.
xa_air_h2l_store_vec_elems(P, Elems, Idx, St) ->
    case (Elems =:= nil orelse Elems =:= []) of
        true -> St;
        false ->
            St1 = xa_air_h2l_emit(
                nil,
                "l.store",
                [['imm-type', "val"], [var, P], ['imm-i', al_wrap((16 + al_wrap((Idx * 8))))], al_car(Elems)],
                nil,
                St
            ),
            xa_air_h2l_store_vec_elems(P, al_cdr(Elems), al_wrap((Idx + 1)), St1)
    end.

%% Lower small `h.vec.new` (<= 12 elems) inline via `l.alloc` (subtag 104), length store at offset 8,
%% element stores, and tag 5.
xa_air_h2l_emit_vec_new(Args, Dst, Facts, Attrs, St) ->
    N = xa_list_len(Args),
    Totb = al_wrap((16 + al_wrap((N * 8)))),
    Hdr = al_wrap((al_wrap((Totb * 256)) + 104)),
    Pr = xa_air_h2l_emit_fresh("ptr", "l.alloc", [['imm-i', Totb], ['imm-i', Hdr]], St),
    P = al_car(Pr),
    _Th1 = xa_air_h2l_emit(
        nil,
        "l.store",
        [['imm-type', "i64"], [var, P], ['imm-i', 8], ['imm-i', N]],
        nil,
        al_cdr(Pr)
    ),
    _Th2 = xa_air_h2l_store_vec_elems(P, Args, 0, _Th1),
    xa_air_h2l_emit_facts([[Dst, "val"]], "l.tag", [[var, P], ['imm-i', 5]], Facts, Attrs, _Th2).

%% Lower `rt_b_numberp` inline as `(tag == 0 || tag == 6)` (fixnum or bigint, excluding f64) into a
%% boolean `val` via `l.select` so AIR-L jump-threading eliminates the select in branch positions.
xa_air_h2l_emit_numberp(XOp, Dst, St) ->
    Src = xa_air_h2l_st_src(St),
    Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [XOp], St),
    Tr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wr)], ['imm-i', 7]], al_cdr(Wr)),
    Tg = al_car(Tr),
    F0r = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, Tg], ['imm-i', 0]], al_cdr(Tr)),
    Is0 = al_car(F0r),
    Br6 = xa_air_h2l_fresh_blk(al_cdr(F0r)),
    B6 = al_car(Br6),
    Brj = xa_air_h2l_fresh_blk(al_cdr(Br6)),
    Jblk = al_car(Brj),
    St1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(Is0, Jblk, [Is0], B6, nil, Src), al_cdr(Brj)),
    St2 = xa_air_h2l_open_blk(B6, nil, nil, St1),
    F6r = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, Tg], ['imm-i', 6]], St2),
    St3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(F6r)], Src), al_cdr(F6r)),
    Vr = xa_air_h2l_fresh_val(St3),
    Rv = al_car(Vr),
    St4 = xa_air_h2l_open_blk(Jblk, [[Rv, "b1", nil]], nil, al_cdr(Vr)),
    Tvr = xa_air_h2l_emit_fresh("val", "h.const", [['imm-t']], St4),
    Nvr = xa_air_h2l_emit_fresh("val", "h.const", [['imm-nil']], al_cdr(Tvr)),
    xa_air_h2l_emit_dst(
        Dst,
        "val",
        "l.select",
        [[var, Rv], [var, al_car(Tvr)], [var, al_car(Nvr)]],
        nil,
        al_cdr(Nvr)
    ).

%% Lower `h.vec.len` inline for known `h.vec.new` (direct load), known `vec` (subtag 104 vs raw-struct
%% 120/152 with zero runtime fallback), or general values falling back to `rt_b_vec_len`. A raw struct's length is its
%% header size minus 8 (a multiple of 8, so already the tagged fixnum), but only the backend's `and -8` of an untagged
%% `l.fix.word` shows that to the MIR verifier (no `tag0`): kept in a callee-saved GC root across a call, a
%% `tag0`-trusted size fails R1 there (a newtype over a vector reaches these paths).
xa_air_h2l_emit_vec_len(VOp, Dst, KnownVecNew, KnownVec, St) ->
    case al_truthy(KnownVecNew) of
        true -> Lr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], VOp, ['imm-i', 3]], St),
        Shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Lr)], ['imm-i', 3]], al_cdr(Lr)),
        xa_air_h2l_emit_dst(Dst, "val", "l.fix.word", [[var, al_car(Shr)]], [["tag0", true]], al_cdr(Shr));
        false -> case al_truthy(KnownVec) of
            true -> Src = xa_air_h2l_st_src(St),
            Hr = xa_air_h2l_vs_hdr(VOp, St),
            Isr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Hr)], ['imm-i', 104]], al_cdr(Hr)),
            Brf = xa_air_h2l_fresh_blk(al_cdr(Isr)),
            Fblk = al_car(Brf),
            Brrb = xa_air_h2l_fresh_blk(al_cdr(Brf)),
            Rblk = al_car(Brrb),
            Brj = xa_air_h2l_fresh_blk(al_cdr(Brrb)),
            Jblk = al_car(Brj),
            St1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Isr), Fblk, nil, Rblk, nil, Src), al_cdr(Brj)),
            St2 = xa_air_h2l_open_blk(Fblk, nil, nil, St1),
            Lr_1 = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], VOp, ['imm-i', 3]], St2),
            Shr_1 = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Lr_1)], ['imm-i', 3]], al_cdr(Lr_1)),
            Fwr = xa_air_h2l_emit_fresh_attrs(
                "val",
                "l.fix.word",
                [[var, al_car(Shr_1)]],
                [["tag0", true]],
                al_cdr(Shr_1)
            ),
            St3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Fwr)], Src), al_cdr(Fwr)),
            St4 = xa_air_h2l_open_blk(Rblk, nil, ["cold"], St3),
            Hdrr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], VOp, ['imm-i', -5]], St4),
            Szr = xa_air_h2l_emit_fresh("i64", "l.shr", [[var, al_car(Hdrr)], ['imm-i', 8]], al_cdr(Hdrr)),
            Sub8 = xa_air_h2l_emit_fresh("i64", "l.sub", [[var, al_car(Szr)], ['imm-i', 8]], al_cdr(Szr)),
            Fwr0 = xa_air_h2l_emit_fresh("val", "l.fix.word", [[var, al_car(Sub8)]], al_cdr(Sub8)),
            St5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Fwr0)], Src), al_cdr(Fwr0)),
            xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St5);
            false -> Src_1 = xa_air_h2l_st_src(St),
            Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [VOp], St),
            Tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wr)], ['imm-i', 7]], al_cdr(Wr)),
            I5r = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tgr)], ['imm-i', 5]], al_cdr(Tgr)),
            Brh = xa_air_h2l_fresh_blk(al_cdr(I5r)),
            Hblk = al_car(Brh),
            Brr = xa_air_h2l_fresh_blk(al_cdr(Brh)),
            Rcblk = al_car(Brr),
            Brr2 = xa_air_h2l_fresh_blk(al_cdr(Brr)),
            Rc2blk = al_car(Brr2),
            Brrb_1 = xa_air_h2l_fresh_blk(al_cdr(Brr2)),
            Rblk_1 = al_car(Brrb_1),
            Brf_1 = xa_air_h2l_fresh_blk(al_cdr(Brrb_1)),
            Fblk_1 = al_car(Brf_1),
            Brs = xa_air_h2l_fresh_blk(al_cdr(Brf_1)),
            Sblk = al_car(Brs),
            Brj_1 = xa_air_h2l_fresh_blk(al_cdr(Brs)),
            Jblk_1 = al_car(Brj_1),
            St1_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(I5r), Hblk, nil, Sblk, nil, Src_1), al_cdr(Brj_1)),
            St2_1 = xa_air_h2l_open_blk(Hblk, nil, nil, St1_1),
            Hdrr_1 = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], VOp, ['imm-i', -5]], St2_1),
            Subr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Hdrr_1)], ['imm-i', 248]], al_cdr(Hdrr_1)),
            Isr_1 = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Subr)], ['imm-i', 104]], al_cdr(Subr)),
            St2a = xa_air_h2l_close_blk(
                xa_air_h2l_br_term(al_car(Isr_1), Fblk_1, nil, Rcblk, nil, Src_1),
                al_cdr(Isr_1)
            ),
            St2b = xa_air_h2l_open_blk(Rcblk, nil, nil, St2a),
            I120r = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Subr)], ['imm-i', 120]], St2b),
            St2b2 = xa_air_h2l_close_blk(
                xa_air_h2l_br_term(al_car(I120r), Rblk_1, nil, Rc2blk, nil, Src_1),
                al_cdr(I120r)
            ),
            St2b3 = xa_air_h2l_open_blk(Rc2blk, nil, nil, St2b2),
            I152r = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Subr)], ['imm-i', 152]], St2b3),
            St2c = xa_air_h2l_close_blk(
                xa_air_h2l_br_term(al_car(I152r), Rblk_1, nil, Sblk, nil, Src_1),
                al_cdr(I152r)
            ),
            St2d = xa_air_h2l_open_blk(Rblk_1, nil, nil, St2c),
            Szr_1 = xa_air_h2l_emit_fresh("i64", "l.shr", [[var, al_car(Hdrr_1)], ['imm-i', 8]], St2d),
            Sub8_1 = xa_air_h2l_emit_fresh("i64", "l.sub", [[var, al_car(Szr_1)], ['imm-i', 8]], al_cdr(Szr_1)),
            Fwr0_1 = xa_air_h2l_emit_fresh("val", "l.fix.word", [[var, al_car(Sub8_1)]], al_cdr(Sub8_1)),
            St3_1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk_1, [al_car(Fwr0_1)], Src_1), al_cdr(Fwr0_1)),
            St4_1 = xa_air_h2l_open_blk(Fblk_1, nil, nil, St3_1),
            Lr_2 = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], VOp, ['imm-i', 3]], St4_1),
            Shr_2 = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Lr_2)], ['imm-i', 3]], al_cdr(Lr_2)),
            Fwr_1 = xa_air_h2l_emit_fresh_attrs(
                "val",
                "l.fix.word",
                [[var, al_car(Shr_2)]],
                [["tag0", true]],
                al_cdr(Shr_2)
            ),
            St5_1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk_1, [al_car(Fwr_1)], Src_1), al_cdr(Fwr_1)),
            St6 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St5_1),
            Svr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', "rt_b_vec_len"], VOp], St6),
            St7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk_1, [al_car(Svr)], Src_1), al_cdr(Svr)),
            xa_air_h2l_open_blk(Jblk_1, [[Dst, "val", nil]], nil, St7)
        end
    end.

%% Re-box an unboxed `i64` index operand as a tagged fixnum `val` for slow-path runtime calls, clamping
%% overflowing indices out of bounds.
xa_air_h2l_box_i64_idx(IdxOp, St) ->
    case (xa_air_v_op_tag(IdxOp) =:= 'imm-i') of
        true ->
            N = xa_air_v_op_arg1(IdxOp),
            Sn = case (is_number(N) andalso (not is_float(N)) andalso al_truthy(xa_air_l_fixnum_fits(N))) of
                true -> N;
                false -> 1152921504606846975
            end,
            Cr = xa_air_h2l_emit_fresh("val", "h.const", [['imm-i', Sn]], St),
            al_cons([var, al_car(Cr)], al_cdr(Cr));
        false ->
            Shvr = xa_air_h2l_fresh_val(St),
            Ovvr = xa_air_h2l_fresh_val(al_cdr(Shvr)),
            St1 = xa_air_h2l_emit(
                [[al_car(Shvr), "i64"], [al_car(Ovvr), "b1"]],
                "l.mul.ovf",
                [IdxOp, ['imm-i', 8]],
                nil,
                al_cdr(Ovvr)
            ),
            Selr = xa_air_h2l_emit_fresh(
                "i64",
                "l.select",
                [[var, al_car(Ovvr)], ['imm-i', 9223372036854775800], [var, al_car(Shvr)]],
                St1
            ),
            Fwr = xa_air_h2l_emit_fresh_attrs(
                "val",
                "l.fix.word",
                [[var, al_car(Selr)]],
                [["tag0", true]],
                al_cdr(Selr)
            ),
            al_cons([var, al_car(Fwr)], al_cdr(Fwr))
    end.

%% True when `idx-op` is a proven non-negative fixnum (constant `>= 0` or `(range lo hi)` fact with `lo >= 0`),
%% so any OOB `vec-ref` on plain subtag-104 `vec` is always a fatal `bounds` trap with zero `rt_b_vec_ref` call.
% local
xa_air_h2l_facts_nonneg_p(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "range") andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            is_number(al_nth(1, al_car(Fs))) andalso
            (not is_float(al_nth(1, al_car(Fs)))) andalso
            (al_nth(1, al_car(Fs)) >= 0)) of
            true -> true;
            false -> xa_air_h2l_facts_nonneg_p(al_cdr(Fs))
        end
    end.

%% If `v-op` is defined by `(h.const (data NAME))` referencing a static subtag-104 `vec` literal in `data-map`,
%% returns `(cons vlen all-fix-p)`, else nil.
% local
xa_air_h2l_const_vec_info(VOp, Valtbl, Blocks, St) ->
    case (not (xa_air_v_op_tag(VOp) =:= var)) of
        true -> nil;
        false ->
            Ve = xa_air_v_val_entry(xa_air_v_op_arg1(VOp), Valtbl),
            case ((Ve =:= nil orelse Ve =:= []) orelse (not (al_str(al_nth(5, Ve)) =:= "h.const"))) of
                true -> nil;
                false ->
                    Ins = xa_air_v_inst_at(xa_air_blk_insts(al_at(Blocks, al_nth(3, Ve))), al_nth(4, Ve)),
                    Args = xa_air_inst_args(Ins),
                    case (not ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-data'))) of
                        true -> nil;
                        false ->
                            Dn = al_str(xa_air_v_op_arg1(al_car(Args))),
                            Dm = xa_air_h2l_st_dkmap(St),
                            Vl = xa_sb_get_val(("$vl:" ++ Dn), Dm),
                            case (Vl =:= nil orelse Vl =:= []) of
                                true -> nil;
                                false -> al_cons(Vl, (not al_null(xa_sb_get_val(("$vf:" ++ Dn), Dm))))
                            end
                    end
            end
    end.

%% True when `idx-op` is produced by `h.str.byte` (always a fixnum byte in `0..255`).
% local
xa_air_h2l_str_byte_idx_p(IdxOp, Valtbl) ->
    case (xa_air_v_op_tag(IdxOp) =:= var) of
        true ->
            begin
                Ve = xa_air_v_val_entry(xa_air_v_op_arg1(IdxOp), Valtbl),
                ((not (Ve =:= nil orelse Ve =:= [])) andalso (al_str(al_nth(5, Ve)) =:= "h.str.byte"))
            end;
        false -> nil
    end.

%% True when `idx-op` carries a proven non-negative range fact, is produced by `h.str.byte`, or is a non-negative const.
% local
xa_air_h2l_idx_nonneg_p(IdxOp, ConstK, Valtbl) ->
    case (not (ConstK =:= nil orelse ConstK =:= [])) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_h2l_str_byte_idx_p(IdxOp, Valtbl) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (xa_air_v_op_tag(IdxOp) =:= var) of
                        true ->
                            xa_air_h2l_facts_nonneg_p(xa_air_v_val_facts(xa_air_v_op_arg1(IdxOp), Valtbl));
                        false -> nil
                    end
            end
    end.

%% Lower `h.vec.ref` into inline tag/subtag/bounds checks and `l.load`/`l.loadx` (emitting a single `l.load`/`l.loadx`
%% with zero extra blocks when known plain subtag-104 vec + proven in-bounds index, skipping tag-5 checks when
%% `known-vec`, trapping `bounds` directly for proven non-negative OOB, and omitting cold `rt_b_vec_ref` when unreachable).
xa_air_h2l_emit_vec_ref(VOp, IdxOp, IsI64Idx, KnownFixIdx, NonnegIdx, KnownVecNew, KnownVec, ConstK, CviInb, CviFix, Dst, St) ->
    Inb = case CviInb of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case ((not (ConstK =:= nil orelse ConstK =:= [])) orelse (not al_truthy(IsI64Idx))) of
                true ->
                    xa_air_h2l_vs_inb_p(Dst, St);
                false -> nil
            end
    end,
    Efacts = case al_truthy(CviFix) of
        true -> ["fix"];
        false -> nil
    end,
    case (al_truthy(KnownVecNew) andalso
        al_truthy(Inb) andalso
        (not (ConstK =:= nil orelse ConstK =:= []))) of
        true -> xa_air_h2l_emit_facts(
            [[Dst, "val"]],
            "l.load",
            [['imm-type', "val"], VOp, ['imm-i', (11 + (8 * ConstK))]],
            Efacts,
            nil,
            St
        );
        false -> case (al_truthy(KnownVecNew) andalso
            al_truthy(Inb) andalso
            (al_truthy(IsI64Idx) orelse al_truthy(KnownFixIdx))) of
            true -> Uir = case al_truthy(IsI64Idx) of
                true -> al_cons(IdxOp, St);
                false ->
                    Wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", [IdxOp], St),
                    al_cons([var, al_car(Wir)], al_cdr(Wir))
            end,
            xa_air_h2l_emit_facts(
                [[Dst, "val"]],
                "l.loadx",
                [
                    ['imm-type', "val"],
                    VOp,
                    al_car(Uir),
                    [
                        'imm-i',
                        case al_truthy(IsI64Idx) of
                            true -> 8;
                            false -> 1
                        end
                    ],
                    ['imm-i', 11]
                ],
                Efacts,
                nil,
                al_cdr(Uir)
            );
            false -> Src = xa_air_h2l_st_src(St),
            HasConstK = (not (ConstK =:= nil orelse ConstK =:= [])),
            IdxKnown = case IsI64Idx of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case KnownFixIdx of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> HasConstK end
            end,
            NnTrap = case al_truthy(NonnegIdx) of true -> IdxKnown; false -> nil end,
            NoSblk = case case al_truthy(KnownVecNew) of true -> NnTrap; false -> nil end of
                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                _ ->
                    case al_truthy(KnownVec) of
                        true ->
                            case al_truthy(HasConstK) of true -> (ConstK =:= 0); false -> nil end;
                        false -> nil
                    end
            end,
            Brf = xa_air_h2l_fresh_blk(St),
            Fblk = al_car(Brf),
            Brs = case al_truthy(NoSblk) of
                true -> al_cons(nil, al_cdr(Brf));
                false -> xa_air_h2l_fresh_blk(al_cdr(Brf))
            end,
            Sblk = al_car(Brs),
            Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
            Jblk = al_car(Brj),
            St1 = al_cdr(Brj),
            St4 = case al_truthy(KnownVecNew) of
                true -> case al_truthy(IdxKnown) of
                    true -> St1;
                    false ->
                        Brl = xa_air_h2l_fresh_blk(St1),
                        Lblk = al_car(Brl),
                        Wir_1 = xa_air_h2l_emit_fresh("i64", "l.val.bits", [IdxOp], al_cdr(Brl)),
                        Itr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wir_1)], ['imm-i', 7]], al_cdr(Wir_1)),
                        Ifr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Itr)], ['imm-i', 0]], al_cdr(Itr)),
                        S0 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Ifr), Lblk, nil, Sblk, nil, Src), al_cdr(Ifr)),
                        xa_air_h2l_open_blk(Lblk, nil, nil, S0)
                end;
                false -> case al_truthy(KnownVec) of
                    true -> Brl_1 = xa_air_h2l_fresh_blk(St1),
                    Lblk_1 = al_car(Brl_1),
                    Hr = xa_air_h2l_vs_hdr(VOp, al_cdr(Brl_1)),
                    Isr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Hr)], ['imm-i', 104]], al_cdr(Hr)),
                    S2 = case (al_truthy(HasConstK) andalso (ConstK =:= 0)) of
                        true -> Br0 = xa_air_h2l_fresh_blk(al_cdr(Isr)),
                        R0blk = al_car(Br0),
                        S2a = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Isr), Lblk_1, nil, R0blk, nil, Src), al_cdr(Br0)),
                        S2d = xa_air_h2l_open_blk(R0blk, nil, ["cold"], S2a),
                        Er0 = xa_air_h2l_emit_fresh("val", "l.load", [['imm-type', "val"], VOp, ['imm-i', 3]], S2d),
                        xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Er0)], Src), al_cdr(Er0));
                        false -> case al_truthy(IdxKnown) of
                            true -> xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Isr), Lblk_1, nil, Sblk, nil, Src), al_cdr(Isr));
                            false -> Brix = xa_air_h2l_fresh_blk(al_cdr(Isr)),
                            Ixblk = al_car(Brix),
                            S2a_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Isr), Ixblk, nil, Sblk, nil, Src), al_cdr(Brix)),
                            S2b = xa_air_h2l_open_blk(Ixblk, nil, nil, S2a_1),
                            Wir_2 = xa_air_h2l_emit_fresh("i64", "l.val.bits", [IdxOp], S2b),
                            Itr_1 = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wir_2)], ['imm-i', 7]], al_cdr(Wir_2)),
                            Ifr_1 = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Itr_1)], ['imm-i', 0]], al_cdr(Itr_1)),
                            xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Ifr_1), Lblk_1, nil, Sblk, nil, Src), al_cdr(Ifr_1))
                        end
                    end,
                    xa_air_h2l_open_blk(Lblk_1, nil, nil, S2);
                    false -> Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [VOp], St1),
                    Tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wr)], ['imm-i', 7]], al_cdr(Wr)),
                    I5r = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tgr)], ['imm-i', 5]], al_cdr(Tgr)),
                    Brh = xa_air_h2l_fresh_blk(al_cdr(I5r)),
                    Hblk = al_car(Brh),
                    Brl_2 = xa_air_h2l_fresh_blk(al_cdr(Brh)),
                    Lblk_2 = al_car(Brl_2),
                    S0_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(I5r), Hblk, nil, Sblk, nil, Src), al_cdr(Brl_2)),
                    S1 = xa_air_h2l_open_blk(Hblk, nil, nil, S0_1),
                    Hdrr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], VOp, ['imm-i', -5]], S1),
                    Subr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Hdrr)], ['imm-i', 248]], al_cdr(Hdrr)),
                    Isr_1 = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Subr)], ['imm-i', 104]], al_cdr(Subr)),
                    S2_1 = case (al_truthy(HasConstK) andalso (ConstK =:= 0)) of
                        true -> Brr = xa_air_h2l_fresh_blk(al_cdr(Isr_1)),
                        RchkBlk = al_car(Brr),
                        Brr2 = xa_air_h2l_fresh_blk(al_cdr(Brr)),
                        Rchk2Blk = al_car(Brr2),
                        Br0_1 = xa_air_h2l_fresh_blk(al_cdr(Brr2)),
                        R0blk_1 = al_car(Br0_1),
                        S2a_2 = xa_air_h2l_close_blk(
                            xa_air_h2l_br_term(al_car(Isr_1), Lblk_2, nil, RchkBlk, nil, Src),
                            al_cdr(Br0_1)
                        ),
                        S2b_1 = xa_air_h2l_open_blk(RchkBlk, nil, nil, S2a_2),
                        I120r = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Subr)], ['imm-i', 120]], S2b_1),
                        S2b2 = xa_air_h2l_close_blk(
                            xa_air_h2l_br_term(al_car(I120r), R0blk_1, nil, Rchk2Blk, nil, Src),
                            al_cdr(I120r)
                        ),
                        S2b3 = xa_air_h2l_open_blk(Rchk2Blk, nil, nil, S2b2),
                        I152r = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Subr)], ['imm-i', 152]], S2b3),
                        S2c = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(I152r), R0blk_1, nil, Sblk, nil, Src), al_cdr(I152r)),
                        S2d_1 = xa_air_h2l_open_blk(R0blk_1, nil, nil, S2c),
                        Er0_1 = xa_air_h2l_emit_fresh("val", "l.load", [['imm-type', "val"], VOp, ['imm-i', 3]], S2d_1),
                        xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Er0_1)], Src), al_cdr(Er0_1));
                        false -> case al_truthy(IdxKnown) of
                            true -> xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Isr_1), Lblk_2, nil, Sblk, nil, Src), al_cdr(Isr_1));
                            false -> Brix_1 = xa_air_h2l_fresh_blk(al_cdr(Isr_1)),
                            Ixblk_1 = al_car(Brix_1),
                            S2a_3 = xa_air_h2l_close_blk(
                                xa_air_h2l_br_term(al_car(Isr_1), Ixblk_1, nil, Sblk, nil, Src),
                                al_cdr(Brix_1)
                            ),
                            S2b_2 = xa_air_h2l_open_blk(Ixblk_1, nil, nil, S2a_3),
                            Wir_3 = xa_air_h2l_emit_fresh("i64", "l.val.bits", [IdxOp], S2b_2),
                            Itr_2 = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wir_3)], ['imm-i', 7]], al_cdr(Wir_3)),
                            Ifr_2 = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Itr_2)], ['imm-i', 0]], al_cdr(Itr_2)),
                            xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Ifr_2), Lblk_2, nil, Sblk, nil, Src), al_cdr(Ifr_2))
                        end
                    end,
                    xa_air_h2l_open_blk(Lblk_2, nil, nil, S2_1)
                end
            end,
            Uir_1 = case al_truthy(HasConstK) of
                true -> al_cons(['imm-i', ConstK], St4);
                false -> case al_truthy(IsI64Idx) of
                    true -> al_cons(IdxOp, St4);
                    false -> Wir_4 = xa_air_h2l_emit_fresh("i64", "l.val.bits", [IdxOp], St4),
                    al_cons([var, al_car(Wir_4)], al_cdr(Wir_4))
                end
            end,
            UiOp = al_car(Uir_1),
            BitsP = (not (al_truthy(HasConstK) orelse al_truthy(IsI64Idx))),
            St6 = case al_truthy(Inb) of
                true -> al_cdr(Uir_1);
                false ->
                    Lr0 = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], VOp, ['imm-i', 3]], al_cdr(Uir_1)),
                    Lr = case al_truthy(BitsP) of
                        true -> xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Lr0)], ['imm-i', 3]], al_cdr(Lr0));
                        false -> Lr0
                    end,
                    Bndr = xa_air_h2l_emit_fresh("b1", "l.ult", [UiOp, [var, al_car(Lr)]], al_cdr(Lr)),
                    St5 = case al_truthy(NnTrap) of
                        true ->
                            Brt = xa_air_h2l_ensure_type_trap_blk("bounds", Src, al_cdr(Bndr)),
                            Tblk = al_car(Brt),
                            _Th1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Bndr), Fblk, nil, Tblk, nil, Src), al_cdr(Brt)),
                            xa_air_h2l_finish_local_trap_blk("bounds", Tblk, Src, _Th1);
                        false -> xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Bndr), Fblk, nil, Sblk, nil, Src), al_cdr(Bndr))
                    end,
                    xa_air_h2l_open_blk(Fblk, nil, nil, St5)
            end,
            Er = case al_truthy(HasConstK) of
                true ->
                    xa_air_h2l_emit_fresh(
                        "val",
                        "l.load",
                        [['imm-type', "val"], VOp, ['imm-i', (11 + (8 * ConstK))]],
                        St6
                    );
                false ->
                    xa_air_h2l_emit_fresh(
                        "val",
                        "l.loadx",
                        [
                            ['imm-type', "val"],
                            VOp,
                            UiOp,
                            [
                                'imm-i',
                                case al_truthy(BitsP) of
                                    true -> 1;
                                    false -> 8
                                end
                            ],
                            ['imm-i', 11]
                        ],
                        St6
                    )
            end,
            St7 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Er)], Src), al_cdr(Er)),
            St9 = case al_truthy(NoSblk) of
                true -> St7;
                false ->
                    St8 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St7),
                    Boxr = case al_truthy(IsI64Idx) of
                        true -> xa_air_h2l_box_i64_idx(IdxOp, St8);
                        false -> al_cons(IdxOp, St8)
                    end,
                    Svr = xa_air_h2l_emit_fresh(
                        "val",
                        "call.rt",
                        [['imm-sym', "rt_b_vec_ref"], VOp, al_car(Boxr)],
                        al_cdr(Boxr)
                    ),
                    xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Svr)], Src), al_cdr(Svr))
            end,
            xa_air_h2l_open_blk(Jblk, [[Dst, "val", Efacts]], nil, St9)
        end
    end.

%% Lower `h.str.len` into a direct offset-6 length load shifted to fixnum when known-string, or tag-2
%% check with cold `rt_b_string_length` fallback.
xa_air_h2l_emit_str_len(SOp, Dst, KnownStr, St) ->
    case al_truthy(KnownStr) of
        true ->
            Lr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], SOp, ['imm-i', 6]], St),
            Shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Lr)], ['imm-i', 3]], al_cdr(Lr)),
            xa_air_h2l_emit_dst(Dst, "val", "l.fix.word", [[var, al_car(Shr)]], [["tag0", true]], al_cdr(Shr));
        false ->
            Src = xa_air_h2l_st_src(St),
            Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [SOp], St),
            Tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wr)], ['imm-i', 7]], al_cdr(Wr)),
            I2r = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tgr)], ['imm-i', 2]], al_cdr(Tgr)),
            Brf = xa_air_h2l_fresh_blk(al_cdr(I2r)),
            Fblk = al_car(Brf),
            Brs = xa_air_h2l_fresh_blk(al_cdr(Brf)),
            Sblk = al_car(Brs),
            Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
            Jblk = al_car(Brj),
            St1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(I2r), Fblk, nil, Sblk, nil, Src), al_cdr(Brj)),
            St2 = xa_air_h2l_open_blk(Fblk, nil, nil, St1),
            Lr_1 = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], SOp, ['imm-i', 6]], St2),
            Shr_1 = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Lr_1)], ['imm-i', 3]], al_cdr(Lr_1)),
            Fwr = xa_air_h2l_emit_fresh_attrs(
                "val",
                "l.fix.word",
                [[var, al_car(Shr_1)]],
                [["tag0", true]],
                al_cdr(Shr_1)
            ),
            St3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Fwr)], Src), al_cdr(Fwr)),
            St4 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St3),
            Svr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', "rt_b_string_length"], SOp], St4),
            St5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Svr)], Src), al_cdr(Svr)),
            xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St5)
    end.

%% Inline a checked byte read, preserving char-code-at as the cold fallback.
xa_air_h2l_emit_str_byte(SOp, IdxOp, IsI64Idx, KnownStr, KnownFixIdx, ConstK, Dst, St) ->
    xa_air_h2l_emit_str_word(
        SOp,
        IdxOp,
        IsI64Idx,
        KnownStr,
        KnownFixIdx,
        ConstK,
        "i8",
        "rt_b_char_code_at",
        Dst,
        St
    ).

%% Tagged bits of an `h.const` fixnum or nil operand, or nil: `equal` against such a value is word identity, since
%% rt_equal_bool treats equal words as equal for these kinds and differing words (any tag) as unequal.
xa_air_h2l_eqv_imm_bits(Opnd, Valtbl, Blocks) ->
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> nil;
        false ->
            C = xa_air_h2l_const_fixnum(Opnd, Valtbl, Blocks),
            case (is_list(C) andalso C =/= []) of
                true -> (al_cdr(C) * 8);
                false ->
                    Ve = xa_air_v_val_entry(xa_air_v_op_arg1(Opnd), Valtbl),
                    case ((Ve =:= nil orelse Ve =:= []) orelse
                        (not (al_str(al_nth(5, Ve)) =:= "h.const")) orelse
                        (not is_number(al_nth(3, Ve))) orelse
                        (not is_number(al_nth(4, Ve))) orelse
                        (al_nth(3, Ve) < 0) orelse
                        (al_nth(4, Ve) < 0)) of
                        true -> nil;
                        false ->
                            Iargs = xa_air_inst_args(xa_air_v_inst_at(xa_air_blk_insts(xa_air_v_blk_at(Blocks, al_nth(3, Ve))), al_nth(4, Ve))),
                            case ((is_list(Iargs) andalso Iargs =/= []) andalso (xa_air_v_op_tag(al_car(Iargs)) =:= 'imm-nil')) of
                                true -> 7;
                                false -> nil
                            end
                    end
            end
    end.

%% The payload of a short ASCII string constant operand (a var defined by `h.const` of string data kept in the
%% data-kind map, see xa-air-h2l-build-data-kinds), or nil.
xa_air_h2l_short_str_const(Opnd, Valtbl, Blocks, Dkmap) ->
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> nil;
        false ->
            Ve = xa_air_v_val_entry(xa_air_v_op_arg1(Opnd), Valtbl),
            case ((Ve =:= nil orelse Ve =:= []) orelse
                (not (al_str(al_nth(5, Ve)) =:= "h.const")) orelse
                (not is_number(al_nth(3, Ve))) orelse
                (not is_number(al_nth(4, Ve))) orelse
                (al_nth(3, Ve) < 0) orelse
                (al_nth(4, Ve) < 0)) of
                true -> nil;
                false ->
                    Inst = xa_air_v_inst_at(xa_air_blk_insts(xa_air_v_blk_at(Blocks, al_nth(3, Ve))), al_nth(4, Ve)),
                    Iargs = xa_air_inst_args(Inst),
                    S = case ((is_list(Iargs) andalso Iargs =/= []) andalso (xa_air_v_op_tag(al_car(Iargs)) =:= 'imm-data')) of
                        true -> xa_sb_get_val(("$s:" ++ al_str(xa_air_v_op_arg1(al_car(Iargs)))), Dkmap);
                        false -> nil
                    end,
                    case (is_list(S) andalso al_truthy(xa_air_h2l_ascii_p(S, 0, al_len(S)))) of
                        true -> S;
                        false -> nil
                    end
            end
    end.

%% True when every byte of `s` from index `i` is 7-bit ASCII.
xa_air_h2l_ascii_p(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case (al_at(S, I) >= 128) of
            true -> nil;
            false -> xa_air_h2l_ascii_p(S, al_wrap((I + 1)), N)
        end
    end.

%% Little-endian word of the bytes of `s` from `off` (at most 8, fewer at the end; `mul` = 256^k); ASCII keeps it
%% below 2^63.
xa_air_h2l_str_word(S, Off, K, N, Mul, Acc) ->
    case ((K >= 8) orelse (al_wrap((Off + K)) >= N)) of
        true -> Acc;
        false ->
            xa_air_h2l_str_word(
                S,
                Off,
                al_wrap((K + 1)),
                N,
                (Mul * 256),
                (Acc + (al_at(S, al_wrap((Off + K))) * Mul))
            )
    end.

%% Lower `(equal x "lit")` (short ASCII literal) inline as rt_equal_bool's string case: tag 2, equal length, equal data
%% words (last one masked); each failing check passes its false condition to the join. No allocation or call.
xa_air_h2l_emit_equal_str(XOp, S, Dst, St) ->
    Src = xa_air_h2l_st_src(St),
    Brj = xa_air_h2l_fresh_blk(St),
    Jblk = al_car(Brj),
    Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [XOp], al_cdr(Brj)),
    Tr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wr)], ['imm-i', 7]], al_cdr(Wr)),
    Cr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tr)], ['imm-i', 2]], al_cdr(Tr)),
    Brl = xa_air_h2l_fresh_blk(al_cdr(Cr)),
    St1 = begin
        _Th1 = al_cdr(Brl),
        _Th2 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(al_car(Cr), al_car(Brl), nil, Jblk, [al_car(Cr)], Src),
            _Th1
        ),
        xa_air_h2l_open_blk(al_car(Brl), nil, nil, _Th2)
    end,
    Lr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], XOp, ['imm-i', 6]], St1),
    N = al_len(S),
    Er = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Lr)], ['imm-i', N]], al_cdr(Lr)),
    St2 = xa_air_h2l_equal_str_words(XOp, S, 0, N, al_car(Er), Jblk, Src, al_cdr(Er)),
    xa_air_h2l_open_blk(Jblk, [[Dst, "b1", nil]], nil, St2).

%% Emit the word compares of xa-air-h2l-emit-equal-str from byte `off`; `cv` is the previous check's condition.
xa_air_h2l_equal_str_words(XOp, S, Off, N, Cv, Jblk, Src, St) ->
    case (Off >= N) of
        true -> xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [Cv], Src), St);
        false ->
            Brw = xa_air_h2l_fresh_blk(St),
            St1 = begin
                _Th1 = al_cdr(Brw),
                _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(Cv, al_car(Brw), nil, Jblk, [Cv], Src), _Th1),
                xa_air_h2l_open_blk(al_car(Brw), nil, nil, _Th2)
            end,
            Rem = al_wrap((N - Off)),
            Wr = xa_air_h2l_emit_fresh(
                "i64",
                "l.load",
                [['imm-type', "i64"], XOp, ['imm-i', al_wrap((14 + Off))]],
                St1
            ),
            Mr = case (Rem >= 8) of
                true -> Wr;
                false ->
                    xa_air_h2l_emit_fresh(
                        "i64",
                        "l.and",
                        [[var, al_car(Wr)], ['imm-i', al_wrap((al_wrap((1 bsl (al_wrap((8 * Rem)) band 63))) - 1))]],
                        al_cdr(Wr)
                    )
            end,
            Er = xa_air_h2l_emit_fresh(
                "b1",
                "l.eq",
                [[var, al_car(Mr)], ['imm-i', xa_air_h2l_str_word(S, Off, 0, N, 1, 0)]],
                al_cdr(Mr)
            ),
            xa_air_h2l_equal_str_words(XOp, S, al_wrap((Off + 8)), N, al_car(Er), Jblk, Src, al_cdr(Er))
    end.

%% Lower `bytes-skip-ws` inline for token boundaries (byte at idx > 32 -> idx; one space then > 32 -> idx + 1).
%% In sandbox mode 2 use the cold runtime call even at a token boundary; it accounts for fuel as well as scanning.
xa_air_h2l_emit_skip_ws(SOp, IOp, KnownStr, KnownFix, Dst, St) ->
    Src = xa_air_h2l_st_src(St),
    INm = xa_air_v_op_arg1(IOp),
    Brs = xa_air_h2l_fresh_blk(St),
    Sblk = al_car(Brs),
    Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
    Jblk = al_car(Brj),
    Brf = xa_air_h2l_fresh_blk(al_cdr(Brj)),
    Fblk = al_car(Brf),
    Sbr = xa_air_h2l_emit_fresh(
        "i64",
        "l.tc.load",
        [['imm-type', "i64"], ['imm-sym', "sandbox"]],
        al_cdr(Brf)
    ),
    Scr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Sbr)], ['imm-i', 2]], al_cdr(Sbr)),
    Stf = begin
        _Th1 = al_cdr(Scr),
        _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Scr), Sblk, nil, Fblk, nil, Src), _Th1),
        xa_air_h2l_open_blk(Fblk, nil, nil, _Th2)
    end,
    St1 = case al_truthy(KnownStr) of
        true -> Stf;
        false ->
            Brn = xa_air_h2l_fresh_blk(Stf),
            Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [SOp], al_cdr(Brn)),
            Tr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wr)], ['imm-i', 7]], al_cdr(Wr)),
            Cr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tr)], ['imm-i', 2]], al_cdr(Tr)),
            _Th1_1 = al_cdr(Cr),
            _Th2_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Cr), al_car(Brn), nil, Sblk, nil, Src), _Th1_1),
            xa_air_h2l_open_blk(al_car(Brn), nil, nil, _Th2_1)
    end,
    Wir = xa_air_h2l_emit_fresh("i64", "l.val.bits", [IOp], St1),
    WiOp = [var, al_car(Wir)],
    St2 = case al_truthy(KnownFix) of
        true -> al_cdr(Wir);
        false ->
            Brn_1 = xa_air_h2l_fresh_blk(al_cdr(Wir)),
            Tr_1 = xa_air_h2l_emit_fresh("i64", "l.and", [WiOp, ['imm-i', 7]], al_cdr(Brn_1)),
            Cr_1 = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tr_1)], ['imm-i', 0]], al_cdr(Tr_1)),
            _Th1_2 = al_cdr(Cr_1),
            _Th2_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Cr_1), al_car(Brn_1), nil, Sblk, nil, Src), _Th1_2),
            xa_air_h2l_open_blk(al_car(Brn_1), nil, nil, _Th2_2)
    end,
    Posr = xa_air_h2l_emit_fresh("i64", "l.sar", [WiOp, ['imm-i', 3]], St2),
    PosOp = [var, al_car(Posr)],
    Lenr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], SOp, ['imm-i', 6]], al_cdr(Posr)),
    LenOp = [var, al_car(Lenr)],
    In0r = xa_air_h2l_emit_fresh("b1", "l.ult", [PosOp, LenOp], al_cdr(Lenr)),
    Br0 = xa_air_h2l_fresh_blk(al_cdr(In0r)),
    B0blk = al_car(Br0),
    St3 = begin
        _Th1_3 = al_cdr(Br0),
        _Th2_3 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(In0r), B0blk, nil, Sblk, nil, Src), _Th1_3),
        xa_air_h2l_open_blk(B0blk, nil, nil, _Th2_3)
    end,
    C0r = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        [['imm-type', "i8"], SOp, PosOp, ['imm-i', 1], ['imm-i', 14]],
        St3
    ),
    Z0r = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(C0r)]], al_cdr(C0r)),
    Z0Op = [var, al_car(Z0r)],
    G0r = xa_air_h2l_emit_fresh("b1", "l.gt", [Z0Op, ['imm-i', 32]], al_cdr(Z0r)),
    Brsp = xa_air_h2l_fresh_blk(al_cdr(G0r)),
    Spblk = al_car(Brsp),
    St4 = begin
        _Th1_4 = al_cdr(Brsp),
        _Th2_4 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(G0r), Jblk, [INm], Spblk, nil, Src), _Th1_4),
        xa_air_h2l_open_blk(Spblk, nil, nil, _Th2_4)
    end,
    E0r = xa_air_h2l_emit_fresh("b1", "l.eq", [Z0Op, ['imm-i', 32]], St4),
    Brn1 = xa_air_h2l_fresh_blk(al_cdr(E0r)),
    N1blk = al_car(Brn1),
    St5 = begin
        _Th1_5 = al_cdr(Brn1),
        _Th2_5 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(E0r), N1blk, nil, Sblk, nil, Src), _Th1_5),
        xa_air_h2l_open_blk(N1blk, nil, nil, _Th2_5)
    end,
    P1r = xa_air_h2l_emit_fresh("i64", "l.add", [PosOp, ['imm-i', 1]], St5),
    P1Op = [var, al_car(P1r)],
    In1r = xa_air_h2l_emit_fresh("b1", "l.ult", [P1Op, LenOp], al_cdr(P1r)),
    Br1 = xa_air_h2l_fresh_blk(al_cdr(In1r)),
    B1blk = al_car(Br1),
    St6 = begin
        _Th1_6 = al_cdr(Br1),
        _Th2_6 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(In1r), B1blk, nil, Sblk, nil, Src), _Th1_6),
        xa_air_h2l_open_blk(B1blk, nil, nil, _Th2_6)
    end,
    C1r = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        [['imm-type', "i8"], SOp, P1Op, ['imm-i', 1], ['imm-i', 14]],
        St6
    ),
    Z1r = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(C1r)]], al_cdr(C1r)),
    G1r = xa_air_h2l_emit_fresh("b1", "l.gt", [[var, al_car(Z1r)], ['imm-i', 32]], al_cdr(Z1r)),
    Bra = xa_air_h2l_fresh_blk(al_cdr(G1r)),
    Ablk = al_car(Bra),
    St7 = begin
        _Th1_7 = al_cdr(Bra),
        _Th2_7 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(G1r), Ablk, nil, Sblk, nil, Src), _Th1_7),
        xa_air_h2l_open_blk(Ablk, nil, nil, _Th2_7)
    end,
    W8r = xa_air_h2l_emit_fresh("i64", "l.add", [WiOp, ['imm-i', 8]], St7),
    Fwr = xa_air_h2l_emit_fresh_attrs(
        "val",
        "l.fix.word",
        [[var, al_car(W8r)]],
        [["tag0", true]],
        al_cdr(W8r)
    ),
    St8 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Fwr)], Src), al_cdr(Fwr)),
    St9 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St8),
    Svr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', "rt_b_bytes_skip_ws"], SOp, IOp], St9),
    St10 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Svr)], Src), al_cdr(Svr)),
    xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St10).

%% Inline empty-root fast path for h.map.get when map kind is known and key is statically known non-symbol.
xa_air_h2l_emit_map_get_raw(MOp, KOp, Dst, St) ->
    Src = xa_air_h2l_st_src(St),
    Bre = xa_air_h2l_fresh_blk(St),
    Eblk = al_car(Bre),
    Brs = xa_air_h2l_fresh_blk(al_cdr(Bre)),
    Sblk = al_car(Brs),
    Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
    Jblk = al_car(Brj),
    Rootr = xa_air_h2l_emit_fresh("val", "l.load", [['imm-type', "val"], MOp, ['imm-i', 11]], al_cdr(Brj)),
    Rwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, al_car(Rootr)]], al_cdr(Rootr)),
    Ier = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Rwr)], ['imm-i', 7]], al_cdr(Rwr)),
    St1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Ier), Eblk, nil, Sblk, nil, Src), al_cdr(Ier)),
    St2 = xa_air_h2l_open_blk(Eblk, nil, nil, St1),
    Nilr = xa_air_h2l_emit_fresh("val", "h.const", [['imm-nil']], St2),
    St3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Nilr)], Src), al_cdr(Nilr)),
    St4 = xa_air_h2l_open_blk(Sblk, nil, nil, St3),
    Rvr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', "rt_b_map_get_raw"], MOp, KOp], St4),
    St5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Rvr)], Src), al_cdr(Rvr)),
    xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St5).

%% Keyed splitmix64 hash of tagged immediate/fixnum key `k-op` matching `rt_w1d_mix_i64`: `(h-var . st)`.
% local
xa_air_h2l_emit_fix_hash(KOp, St) ->
    Kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [KOp], St),
    Sr = xa_air_h2l_emit_fresh("i64", "call.rt", [['imm-sym', "rt_w1d_hash_seed"]], al_cdr(Kwr)),
    Xr = xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(Kwr)], [var, al_car(Sr)]], al_cdr(Sr)),
    X1 = xa_air_h2l_emit_fresh("i64", "l.shr", [[var, al_car(Xr)], ['imm-i', 30]], al_cdr(Xr)),
    X2 = xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(Xr)], [var, al_car(X1)]], al_cdr(X1)),
    Yr = xa_air_h2l_emit_fresh(
        "i64",
        "l.mul",
        [[var, al_car(X2)], ['imm-i', -4658895280553007687]],
        al_cdr(X2)
    ),
    Y1 = xa_air_h2l_emit_fresh("i64", "l.shr", [[var, al_car(Yr)], ['imm-i', 27]], al_cdr(Yr)),
    Y2 = xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(Yr)], [var, al_car(Y1)]], al_cdr(Y1)),
    Zr = xa_air_h2l_emit_fresh(
        "i64",
        "l.mul",
        [[var, al_car(Y2)], ['imm-i', -7723592293110705685]],
        al_cdr(Y2)
    ),
    Z1 = xa_air_h2l_emit_fresh("i64", "l.shr", [[var, al_car(Zr)], ['imm-i', 31]], al_cdr(Zr)),
    xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(Zr)], [var, al_car(Z1)]], al_cdr(Z1)).

%% 128-bit wymix step `(a * b) ^ umulh(a, b)` matching `rt_w1d_map_get_str`: `(h-var . st)`.
% local
xa_air_h2l_emit_wymix(AOp, BOp, St) ->
    Lo = xa_air_h2l_emit_fresh("i64", "l.mul", [AOp, BOp], St),
    Hi = xa_air_h2l_emit_fresh("i64", "l.umulh", [AOp, BOp], al_cdr(Lo)),
    xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(Lo)], [var, al_car(Hi)]], al_cdr(Hi)).

%% Keyed wymix hash of string key `k-op` of length `slen` in `0..16` (matching `rt_w1d_map_get_str`), opening a join
%% block carrying `(h-var i64)` and returning `(h-var . st)`.
% local
xa_air_h2l_emit_str_hash16(KOp, Slen, Src, St) ->
    Br8 = xa_air_h2l_fresh_blk(St),
    Brlt8 = xa_air_h2l_fresh_blk(al_cdr(Br8)),
    Br4 = xa_air_h2l_fresh_blk(al_cdr(Brlt8)),
    Brlt4 = xa_air_h2l_fresh_blk(al_cdr(Br4)),
    Br1 = xa_air_h2l_fresh_blk(al_cdr(Brlt4)),
    Br0 = xa_air_h2l_fresh_blk(al_cdr(Br1)),
    Brhj = xa_air_h2l_fresh_blk(al_cdr(Br0)),
    Hvr = xa_air_h2l_fresh_val(al_cdr(Brhj)),
    Hj = al_car(Brhj),
    Sdr = xa_air_h2l_emit_fresh("i64", "call.rt", [['imm-sym', "rt_w1d_hash_seed"]], al_cdr(Hvr)),
    Sd = [var, al_car(Sdr)],
    Sx = xa_air_h2l_emit_fresh("i64", "l.xor", [Sd, [var, Slen]], al_cdr(Sdr)),
    Snr = xa_air_h2l_emit_fresh(
        "i64",
        "l.mul",
        [[var, al_car(Sx)], ['imm-i', -1800455987208640293]],
        al_cdr(Sx)
    ),
    Sn = [var, al_car(Snr)],
    C8 = xa_air_h2l_emit_fresh("b1", "l.ge", [[var, Slen], ['imm-i', 8]], al_cdr(Snr)),
    S0 = begin
        _Th1 = al_cdr(C8),
        _Th2 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(al_car(C8), al_car(Br8), nil, al_car(Brlt8), nil, Src),
            _Th1
        ),
        xa_air_h2l_open_blk(al_car(Br8), nil, nil, _Th2)
    end,
    L8a = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], KOp, ['imm-i', 14]], S0),
    A8 = xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(L8a)], Sd], al_cdr(L8a)),
    L8b = xa_air_h2l_emit_fresh(
        "i64",
        "l.loadx",
        [['imm-type', "i64"], KOp, [var, Slen], ['imm-i', 1], ['imm-i', 6]],
        al_cdr(A8)
    ),
    B8 = xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(L8b)], Sn], al_cdr(L8b)),
    H8 = xa_air_h2l_emit_wymix([var, al_car(A8)], [var, al_car(B8)], al_cdr(B8)),
    S1 = begin
        _Th1_1 = al_cdr(H8),
        _Th2_1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Hj, [al_car(H8)], Src), _Th1_1),
        xa_air_h2l_open_blk(al_car(Brlt8), nil, nil, _Th2_1)
    end,
    C4 = xa_air_h2l_emit_fresh("b1", "l.ge", [[var, Slen], ['imm-i', 4]], S1),
    S2 = begin
        _Th1_2 = al_cdr(C4),
        _Th2_2 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(al_car(C4), al_car(Br4), nil, al_car(Brlt4), nil, Src),
            _Th1_2
        ),
        xa_air_h2l_open_blk(al_car(Br4), nil, nil, _Th2_2)
    end,
    L4a = xa_air_h2l_emit_fresh("i32", "l.load", [['imm-type', "i32"], KOp, ['imm-i', 14]], S2),
    Z4a = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(L4a)]], al_cdr(L4a)),
    A4 = xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(Z4a)], Sd], al_cdr(Z4a)),
    L4b = xa_air_h2l_emit_fresh(
        "i32",
        "l.loadx",
        [['imm-type', "i32"], KOp, [var, Slen], ['imm-i', 1], ['imm-i', 10]],
        al_cdr(A4)
    ),
    Z4b = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(L4b)]], al_cdr(L4b)),
    B4 = xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(Z4b)], Sn], al_cdr(Z4b)),
    H4 = xa_air_h2l_emit_wymix([var, al_car(A4)], [var, al_car(B4)], al_cdr(B4)),
    S3 = begin
        _Th1_3 = al_cdr(H4),
        _Th2_3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Hj, [al_car(H4)], Src), _Th1_3),
        xa_air_h2l_open_blk(al_car(Brlt4), nil, nil, _Th2_3)
    end,
    C1 = xa_air_h2l_emit_fresh("b1", "l.gt", [[var, Slen], ['imm-i', 0]], S3),
    S4 = begin
        _Th1_4 = al_cdr(C1),
        _Th2_4 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(al_car(C1), al_car(Br1), nil, al_car(Br0), nil, Src),
            _Th1_4
        ),
        xa_air_h2l_open_blk(al_car(Br1), nil, nil, _Th2_4)
    end,
    B0r = xa_air_h2l_emit_fresh("i8", "l.load", [['imm-type', "i8"], KOp, ['imm-i', 14]], S4),
    Z0r = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(B0r)]], al_cdr(B0r)),
    Mdr = xa_air_h2l_emit_fresh("i64", "l.shr", [[var, Slen], ['imm-i', 1]], al_cdr(Z0r)),
    Bmr = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        [['imm-type', "i8"], KOp, [var, al_car(Mdr)], ['imm-i', 1], ['imm-i', 14]],
        al_cdr(Mdr)
    ),
    Zmr = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(Bmr)]], al_cdr(Bmr)),
    Smr = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Zmr)], ['imm-i', 8]], al_cdr(Zmr)),
    Blr = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        [['imm-type', "i8"], KOp, [var, Slen], ['imm-i', 1], ['imm-i', 13]],
        al_cdr(Smr)
    ),
    Zlr = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(Blr)]], al_cdr(Blr)),
    Slr = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Zlr)], ['imm-i', 16]], al_cdr(Zlr)),
    W1r = xa_air_h2l_emit_fresh("i64", "l.or", [[var, al_car(Smr)], [var, al_car(Slr)]], al_cdr(Slr)),
    W2r = xa_air_h2l_emit_fresh("i64", "l.or", [[var, al_car(Z0r)], [var, al_car(W1r)]], al_cdr(W1r)),
    A1 = xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(W2r)], Sd], al_cdr(W2r)),
    H1 = xa_air_h2l_emit_wymix([var, al_car(A1)], Sn, al_cdr(A1)),
    S5 = begin
        _Th1_5 = al_cdr(H1),
        _Th2_5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Hj, [al_car(H1)], Src), _Th1_5),
        xa_air_h2l_open_blk(al_car(Br0), nil, nil, _Th2_5)
    end,
    H0 = xa_air_h2l_emit_wymix(Sd, Sn, S5),
    S6 = begin
        _Th1_6 = al_cdr(H0),
        _Th2_6 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Hj, [al_car(H0)], Src), _Th1_6),
        xa_air_h2l_open_blk(Hj, [[al_car(Hvr), "i64", nil]], nil, _Th2_6)
    end,
    al_cons(al_car(Hvr), S6).

%% Compare leaf key `ek` against string `k-op` of length `slen` (0..16), branching to `hit` or `miss`.
% local
xa_air_h2l_emit_str_eq16(Ek, KOp, Slen, Hit, Miss, Src, St) ->
    Brt = xa_air_h2l_fresh_blk(St),
    Br8 = xa_air_h2l_fresh_blk(al_cdr(Brt)),
    Brlt8 = xa_air_h2l_fresh_blk(al_cdr(Br8)),
    Br4 = xa_air_h2l_fresh_blk(al_cdr(Brlt8)),
    Brlt4 = xa_air_h2l_fresh_blk(al_cdr(Br4)),
    Br1 = xa_air_h2l_fresh_blk(al_cdr(Brlt4)),
    Ekwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, Ek]], al_cdr(Br1)),
    Kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [KOp], al_cdr(Ekwr)),
    Peq = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Ekwr)], [var, al_car(Kwr)]], al_cdr(Kwr)),
    S0 = begin
        _Th1 = al_cdr(Peq),
        _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Peq), Hit, nil, al_car(Brt), nil, Src), _Th1),
        xa_air_h2l_open_blk(al_car(Brt), nil, nil, _Th2)
    end,
    Etg = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Ekwr)], ['imm-i', 7]], S0),
    S1 = xa_air_h2l_guard("l.eq", [[var, al_car(Etg)], ['imm-i', 2]], Miss, Src, al_cdr(Etg)),
    Elr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], [var, Ek], ['imm-i', 6]], S1),
    S2 = xa_air_h2l_guard("l.eq", [[var, al_car(Elr)], [var, Slen]], Miss, Src, al_cdr(Elr)),
    C8 = xa_air_h2l_emit_fresh("b1", "l.ge", [[var, Slen], ['imm-i', 8]], S2),
    S3 = begin
        _Th1_1 = al_cdr(C8),
        _Th2_1 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(al_car(C8), al_car(Br8), nil, al_car(Brlt8), nil, Src),
            _Th1_1
        ),
        xa_air_h2l_open_blk(al_car(Br8), nil, nil, _Th2_1)
    end,
    A0 = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], [var, Ek], ['imm-i', 14]], S3),
    B0 = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], KOp, ['imm-i', 14]], al_cdr(A0)),
    X0 = xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(A0)], [var, al_car(B0)]], al_cdr(B0)),
    A1 = xa_air_h2l_emit_fresh(
        "i64",
        "l.loadx",
        [['imm-type', "i64"], [var, Ek], [var, Slen], ['imm-i', 1], ['imm-i', 6]],
        al_cdr(X0)
    ),
    B1 = xa_air_h2l_emit_fresh(
        "i64",
        "l.loadx",
        [['imm-type', "i64"], KOp, [var, Slen], ['imm-i', 1], ['imm-i', 6]],
        al_cdr(A1)
    ),
    X1 = xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(A1)], [var, al_car(B1)]], al_cdr(B1)),
    D8 = xa_air_h2l_emit_fresh("i64", "l.or", [[var, al_car(X0)], [var, al_car(X1)]], al_cdr(X1)),
    Q8 = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(D8)], ['imm-i', 0]], al_cdr(D8)),
    S4 = begin
        _Th1_2 = al_cdr(Q8),
        _Th2_2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Q8), Hit, nil, Miss, nil, Src), _Th1_2),
        xa_air_h2l_open_blk(al_car(Brlt8), nil, nil, _Th2_2)
    end,
    C4 = xa_air_h2l_emit_fresh("b1", "l.ge", [[var, Slen], ['imm-i', 4]], S4),
    S5 = begin
        _Th1_3 = al_cdr(C4),
        _Th2_3 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(al_car(C4), al_car(Br4), nil, al_car(Brlt4), nil, Src),
            _Th1_3
        ),
        xa_air_h2l_open_blk(al_car(Br4), nil, nil, _Th2_3)
    end,
    P0 = xa_air_h2l_emit_fresh("i32", "l.load", [['imm-type', "i32"], [var, Ek], ['imm-i', 14]], S5),
    P0z = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(P0)]], al_cdr(P0)),
    Q0 = xa_air_h2l_emit_fresh("i32", "l.load", [['imm-type', "i32"], KOp, ['imm-i', 14]], al_cdr(P0z)),
    Q0z = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(Q0)]], al_cdr(Q0)),
    Y0 = xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(P0z)], [var, al_car(Q0z)]], al_cdr(Q0z)),
    P1 = xa_air_h2l_emit_fresh(
        "i32",
        "l.loadx",
        [['imm-type', "i32"], [var, Ek], [var, Slen], ['imm-i', 1], ['imm-i', 10]],
        al_cdr(Y0)
    ),
    P1z = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(P1)]], al_cdr(P1)),
    Q1 = xa_air_h2l_emit_fresh(
        "i32",
        "l.loadx",
        [['imm-type', "i32"], KOp, [var, Slen], ['imm-i', 1], ['imm-i', 10]],
        al_cdr(P1z)
    ),
    Q1z = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(Q1)]], al_cdr(Q1)),
    Y1 = xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(P1z)], [var, al_car(Q1z)]], al_cdr(Q1z)),
    D4 = xa_air_h2l_emit_fresh("i64", "l.or", [[var, al_car(Y0)], [var, al_car(Y1)]], al_cdr(Y1)),
    Eq4 = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(D4)], ['imm-i', 0]], al_cdr(D4)),
    S6 = begin
        _Th1_4 = al_cdr(Eq4),
        _Th2_4 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Eq4), Hit, nil, Miss, nil, Src), _Th1_4),
        xa_air_h2l_open_blk(al_car(Brlt4), nil, nil, _Th2_4)
    end,
    C0 = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, Slen], ['imm-i', 0]], S6),
    S7 = begin
        _Th1_5 = al_cdr(C0),
        _Th2_5 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(C0), Hit, nil, al_car(Br1), nil, Src), _Th1_5),
        xa_air_h2l_open_blk(al_car(Br1), nil, nil, _Th2_5)
    end,
    E0 = xa_air_h2l_emit_fresh("i8", "l.load", [['imm-type', "i8"], [var, Ek], ['imm-i', 14]], S7),
    E0z = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(E0)]], al_cdr(E0)),
    K0 = xa_air_h2l_emit_fresh("i8", "l.load", [['imm-type', "i8"], KOp, ['imm-i', 14]], al_cdr(E0z)),
    K0z = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(K0)]], al_cdr(K0)),
    U0 = xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(E0z)], [var, al_car(K0z)]], al_cdr(K0z)),
    E1 = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        [['imm-type', "i8"], [var, Ek], [var, Slen], ['imm-i', 1], ['imm-i', 13]],
        al_cdr(U0)
    ),
    E1z = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(E1)]], al_cdr(E1)),
    K1 = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        [['imm-type', "i8"], KOp, [var, Slen], ['imm-i', 1], ['imm-i', 13]],
        al_cdr(E1z)
    ),
    K1z = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(K1)]], al_cdr(K1)),
    U1 = xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(E1z)], [var, al_car(K1z)]], al_cdr(K1z)),
    Mr = xa_air_h2l_emit_fresh("i64", "l.shr", [[var, Slen], ['imm-i', 1]], al_cdr(U1)),
    Em = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        [['imm-type', "i8"], [var, Ek], [var, al_car(Mr)], ['imm-i', 1], ['imm-i', 14]],
        al_cdr(Mr)
    ),
    Emz = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(Em)]], al_cdr(Em)),
    Km = xa_air_h2l_emit_fresh(
        "i8",
        "l.loadx",
        [['imm-type', "i8"], KOp, [var, al_car(Mr)], ['imm-i', 1], ['imm-i', 14]],
        al_cdr(Emz)
    ),
    Kmz = xa_air_h2l_emit_fresh("i64", "l.zext", [['imm-type', "i64"], [var, al_car(Km)]], al_cdr(Km)),
    Um = xa_air_h2l_emit_fresh("i64", "l.xor", [[var, al_car(Emz)], [var, al_car(Kmz)]], al_cdr(Kmz)),
    D1a = xa_air_h2l_emit_fresh("i64", "l.or", [[var, al_car(U0)], [var, al_car(U1)]], al_cdr(Um)),
    D1b = xa_air_h2l_emit_fresh("i64", "l.or", [[var, al_car(D1a)], [var, al_car(Um)]], al_cdr(D1a)),
    Eq1 = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(D1b)], ['imm-i', 0]], al_cdr(D1b)),
    xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Eq1), Hit, nil, Miss, nil, Src), al_cdr(Eq1)).

%% Probe one HAMT root slot for hash `h-var` in `root`, with a direct full-node fast path (`bm == 0xffffffff`):
%% branches to `miss` on absent bit, `cold` on root collision, and `sub` (carrying `(subnode val)`) directly from
%% both full and sparse arms when bit 2 is set; returns `(leaf-entry-var . st)` in an open leaf block (tag-1 pair).
% local
xa_air_h2l_hamt_probe_slot(Root, HVar, Miss, Sub, Cold, Src, St) ->
    Brfl = xa_air_h2l_fresh_blk(St),
    Brsp = xa_air_h2l_fresh_blk(al_cdr(Brfl)),
    Brlf = xa_air_h2l_fresh_blk(al_cdr(Brsp)),
    Evr = xa_air_h2l_fresh_val(al_cdr(Brlf)),
    Flblk = al_car(Brfl),
    Spblk = al_car(Brsp),
    Lfblk = al_car(Brlf),
    Ev = al_car(Evr),
    Bmr = xa_air_h2l_emit_fresh(
        "i64",
        "l.load",
        [['imm-type', "i64"], [var, Root], ['imm-i', 3]],
        al_cdr(Evr)
    ),
    Idx5 = xa_air_h2l_emit_fresh("i64", "l.and", [[var, HVar], ['imm-i', 31]], al_cdr(Bmr)),
    Fulp = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Bmr)], ['imm-i', 4294967295]], al_cdr(Idx5)),
    S0 = begin
        _Th1 = al_cdr(Fulp),
        _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Fulp), Flblk, nil, Spblk, nil, Src), _Th1),
        xa_air_h2l_open_blk(Flblk, nil, nil, _Th2)
    end,
    Fent = xa_air_h2l_emit_fresh(
        "val",
        "l.loadx",
        [['imm-type', "val"], [var, Root], [var, al_car(Idx5)], ['imm-i', 8], ['imm-i', 11]],
        S0
    ),
    Few = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, al_car(Fent)]], al_cdr(Fent)),
    Fsub = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Few)], ['imm-i', 4]], al_cdr(Few)),
    Fiss = xa_air_h2l_emit_fresh("b1", "l.ne", [[var, al_car(Fsub)], ['imm-i', 0]], al_cdr(Fsub)),
    S1 = begin
        _Th1_1 = al_cdr(Fiss),
        _Th2_1 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(al_car(Fiss), Sub, [al_car(Fent)], Lfblk, [al_car(Fent)], Src),
            _Th1_1
        ),
        xa_air_h2l_open_blk(Spblk, nil, nil, _Th2_1)
    end,
    Colr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Bmr)], ['imm-i', 4294967296]], S1),
    S2 = xa_air_h2l_guard("l.eq", [[var, al_car(Colr)], ['imm-i', 0]], Cold, Src, al_cdr(Colr)),
    Bitr = xa_air_h2l_emit_fresh("i64", "l.shl", [['imm-i', 1], [var, al_car(Idx5)]], S2),
    Pres = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Bmr)], [var, al_car(Bitr)]], al_cdr(Bitr)),
    S3 = xa_air_h2l_guard("l.ne", [[var, al_car(Pres)], ['imm-i', 0]], Miss, Src, al_cdr(Pres)),
    Msk = xa_air_h2l_emit_fresh("i64", "l.sub", [[var, al_car(Bitr)], ['imm-i', 1]], S3),
    Msd = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Bmr)], [var, al_car(Msk)]], al_cdr(Msk)),
    Slr = xa_air_h2l_emit_fresh("i64", "l.popcnt", [[var, al_car(Msd)]], al_cdr(Msd)),
    Sent = xa_air_h2l_emit_fresh(
        "val",
        "l.loadx",
        [['imm-type', "val"], [var, Root], [var, al_car(Slr)], ['imm-i', 8], ['imm-i', 11]],
        al_cdr(Slr)
    ),
    Sew = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, al_car(Sent)]], al_cdr(Sent)),
    Ssub = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Sew)], ['imm-i', 4]], al_cdr(Sew)),
    Sislf = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Ssub)], ['imm-i', 0]], al_cdr(Ssub)),
    S4 = begin
        _Th1_2 = al_cdr(Sislf),
        _Th2_2 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(al_car(Sislf), Lfblk, [al_car(Sent)], Sub, [al_car(Sent)], Src),
            _Th1_2
        ),
        xa_air_h2l_open_blk(Lfblk, [[Ev, "val", nil]], nil, _Th2_2)
    end,
    al_cons(Ev, S4).

%% Close block `blk` with a runtime call `rtn args...` (cold when `cold-p`) rejoining `jblk` with its result.
% local
xa_air_h2l_call_join(Blk, Rtn, Args, ColdP, Jblk, Src, St) ->
    Cr = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        al_cons(['imm-sym', Rtn], Args),
        xa_air_h2l_open_blk(
            Blk,
            nil,
            case al_truthy(ColdP) of
                true -> ["cold"];
                false -> nil
            end,
            St
        )
    ),
    xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Cr)], Src), al_cdr(Cr)).

%% Close a non-cold sub-node continuation block `blk` (taking one `val` sub-node parameter) calling `rtn` with
%% `(subnode k-op h-var)` and jumping to `jblk` with its result.
% local
xa_air_h2l_sub_call_join(Blk, Rtn, KOp, HVar, Jblk, Src, St) ->
    Nvr = xa_air_h2l_fresh_val(St),
    Nv = al_car(Nvr),
    S0 = xa_air_h2l_open_blk(Blk, [[Nv, "val", nil]], nil, al_cdr(Nvr)),
    Cr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', Rtn], [var, Nv], KOp, [var, HVar]], S0),
    xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Cr)], Src), al_cdr(Cr)).

%% Inline 1-level HAMT root lookup for `h.map.get` with statically proven fixnum (`i64`) key, handing sub-nodes
%% directly to non-cold `rt_b_map_get_id_sub` with the already-computed hash.
xa_air_h2l_emit_map_get_fix(MOp, KOp, Dst, St) ->
    Src = xa_air_h2l_st_src(St),
    Bre = xa_air_h2l_fresh_blk(St),
    Brsub = xa_air_h2l_fresh_blk(al_cdr(Bre)),
    Brs = xa_air_h2l_fresh_blk(al_cdr(Brsub)),
    Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
    Eblk = al_car(Bre),
    Subblk = al_car(Brsub),
    Sblk = al_car(Brs),
    Jblk = al_car(Brj),
    Rootr = xa_air_h2l_emit_fresh("val", "l.load", [['imm-type', "val"], MOp, ['imm-i', 11]], al_cdr(Brj)),
    Rwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, al_car(Rootr)]], al_cdr(Rootr)),
    S0 = xa_air_h2l_guard("l.ne", [[var, al_car(Rwr)], ['imm-i', 7]], Eblk, Src, al_cdr(Rwr)),
    Hr = xa_air_h2l_emit_fix_hash(KOp, S0),
    Pr = xa_air_h2l_hamt_probe_slot(al_car(Rootr), al_car(Hr), Eblk, Subblk, Sblk, Src, al_cdr(Hr)),
    Ekr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [['imm-type', "val"], [var, al_car(Pr)], ['imm-i', 7]],
        al_cdr(Pr)
    ),
    Ekwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, al_car(Ekr)]], al_cdr(Ekr)),
    Kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [KOp], al_cdr(Ekwr)),
    S1 = xa_air_h2l_guard("l.eq", [[var, al_car(Ekwr)], [var, al_car(Kwr)]], Eblk, Src, al_cdr(Kwr)),
    Vr = xa_air_h2l_emit_fresh("val", "l.load", [['imm-type', "val"], [var, al_car(Pr)], ['imm-i', 15]], S1),
    S2 = begin
        _Th1 = al_cdr(Vr),
        _Th2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Vr)], Src), _Th1),
        _Th3 = xa_air_h2l_const_join(Eblk, ['imm-nil'], Jblk, Src, _Th2),
        _Th4 = xa_air_h2l_sub_call_join(Subblk, "rt_b_map_get_id_sub", KOp, al_car(Hr), Jblk, Src, _Th3),
        xa_air_h2l_cold_call_join(Sblk, "rt_b_map_get_raw", [MOp, KOp], Jblk, Src, _Th4)
    end,
    xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, S2).

%% Inline 1-level HAMT root lookup for `h.map.get` with statically proven string key (short strings `<= 16B`,
%% unsandboxed); sub-nodes continue non-cold via `rt_b_map_get_str_sub` reusing the computed hash, while `> 16B`,
%% sandbox mode 2 and root collisions delegate cold to `rt_b_map_get_raw`.
xa_air_h2l_emit_map_get_str(MOp, KOp, Dst, St) ->
    Src = xa_air_h2l_st_src(St),
    Bre = xa_air_h2l_fresh_blk(St),
    Brsub = xa_air_h2l_fresh_blk(al_cdr(Bre)),
    Brs = xa_air_h2l_fresh_blk(al_cdr(Brsub)),
    Brv = xa_air_h2l_fresh_blk(al_cdr(Brs)),
    Brj = xa_air_h2l_fresh_blk(al_cdr(Brv)),
    Eblk = al_car(Bre),
    Subblk = al_car(Brsub),
    Sblk = al_car(Brs),
    Vblk = al_car(Brv),
    Jblk = al_car(Brj),
    Rootr = xa_air_h2l_emit_fresh("val", "l.load", [['imm-type', "val"], MOp, ['imm-i', 11]], al_cdr(Brj)),
    Rwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, al_car(Rootr)]], al_cdr(Rootr)),
    S0 = xa_air_h2l_guard("l.ne", [[var, al_car(Rwr)], ['imm-i', 7]], Eblk, Src, al_cdr(Rwr)),
    Sbm = xa_air_h2l_emit_fresh("i64", "l.tc.load", [['imm-type', "i64"], ['imm-sym', "sandbox"]], S0),
    S1 = xa_air_h2l_guard("l.ne", [[var, al_car(Sbm)], ['imm-i', 2]], Sblk, Src, al_cdr(Sbm)),
    Slr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], KOp, ['imm-i', 6]], S1),
    S2 = xa_air_h2l_guard("l.ule", [[var, al_car(Slr)], ['imm-i', 16]], Sblk, Src, al_cdr(Slr)),
    Hr = xa_air_h2l_emit_str_hash16(KOp, al_car(Slr), Src, S2),
    Pr = xa_air_h2l_hamt_probe_slot(al_car(Rootr), al_car(Hr), Eblk, Subblk, Sblk, Src, al_cdr(Hr)),
    Ekr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [['imm-type', "val"], [var, al_car(Pr)], ['imm-i', 7]],
        al_cdr(Pr)
    ),
    S3 = xa_air_h2l_emit_str_eq16(al_car(Ekr), KOp, al_car(Slr), Vblk, Eblk, Src, al_cdr(Ekr)),
    S4 = xa_air_h2l_open_blk(Vblk, nil, nil, S3),
    Vr = xa_air_h2l_emit_fresh("val", "l.load", [['imm-type', "val"], [var, al_car(Pr)], ['imm-i', 15]], S4),
    S5 = begin
        _Th1 = al_cdr(Vr),
        _Th2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Vr)], Src), _Th1),
        _Th3 = xa_air_h2l_const_join(Eblk, ['imm-nil'], Jblk, Src, _Th2),
        _Th4 = xa_air_h2l_sub_call_join(Subblk, "rt_b_map_get_str_sub", KOp, al_car(Hr), Jblk, Src, _Th3),
        xa_air_h2l_cold_call_join(Sblk, "rt_b_map_get_raw", [MOp, KOp], Jblk, Src, _Th4)
    end,
    xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, S5).

%% Inline 1-level HAMT root lookup for `h.map.get` when map kind is known: symbol-only when `known-sym`, else
%% dispatches both tag-3 symbol and tag-0 fixnum keys into the shared 1-level probe; sub-nodes continue non-cold
%% via `rt_b_map_get_id_sub` reusing the computed hash.
xa_air_h2l_emit_map_get(MOp, KOp, KnownSym, Dst, St) ->
    Src = xa_air_h2l_st_src(St),
    Bre = xa_air_h2l_fresh_blk(St),
    Brh = xa_air_h2l_fresh_blk(al_cdr(Bre)),
    Brsub = xa_air_h2l_fresh_blk(al_cdr(Brh)),
    Brs = xa_air_h2l_fresh_blk(al_cdr(Brsub)),
    Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
    Eblk = al_car(Bre),
    Hblk = al_car(Brh),
    Subblk = al_car(Brsub),
    Sblk = al_car(Brs),
    Jblk = al_car(Brj),
    Hvr = case al_truthy(KnownSym) of
        true -> al_cons(nil, al_cdr(Brj));
        false -> xa_air_h2l_fresh_val(al_cdr(Brj))
    end,
    Rootr = xa_air_h2l_emit_fresh("val", "l.load", [['imm-type', "val"], MOp, ['imm-i', 11]], al_cdr(Hvr)),
    Root = al_car(Rootr),
    Rwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, Root]], al_cdr(Rootr)),
    Ier = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Rwr)], ['imm-i', 7]], al_cdr(Rwr)),
    St1 = case al_truthy(KnownSym) of
        true -> xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Ier), Eblk, nil, Hblk, nil, Src), al_cdr(Ier));
        false ->
            Brc = xa_air_h2l_fresh_blk(al_cdr(Ier)),
            Brsy = xa_air_h2l_fresh_blk(al_cdr(Brc)),
            Brf = xa_air_h2l_fresh_blk(al_cdr(Brsy)),
            Brf2 = xa_air_h2l_fresh_blk(al_cdr(Brf)),
            S0 = begin
                _Th1 = al_cdr(Brf2),
                _Th2 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Ier), Eblk, nil, al_car(Brc), nil, Src), _Th1),
                xa_air_h2l_open_blk(al_car(Brc), nil, nil, _Th2)
            end,
            Kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [KOp], S0),
            Ktg = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Kwr)], ['imm-i', 7]], al_cdr(Kwr)),
            Isr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Ktg)], ['imm-i', 3]], al_cdr(Ktg)),
            S1 = begin
                _Th1_1 = al_cdr(Isr),
                _Th2_1 = xa_air_h2l_close_blk(
                    xa_air_h2l_br_term(al_car(Isr), al_car(Brsy), nil, al_car(Brf), nil, Src),
                    _Th1_1
                ),
                xa_air_h2l_open_blk(al_car(Brsy), nil, nil, _Th2_1)
            end,
            Sh = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], KOp, ['imm-i', 13]], S1),
            S2 = begin
                _Th1_2 = al_cdr(Sh),
                _Th2_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Hblk, [al_car(Sh)], Src), _Th1_2),
                xa_air_h2l_open_blk(al_car(Brf), nil, nil, _Th2_2)
            end,
            Ifr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Ktg)], ['imm-i', 0]], S2),
            S3 = begin
                _Th1_3 = al_cdr(Ifr),
                _Th2_3 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Ifr), al_car(Brf2), nil, Sblk, nil, Src), _Th1_3),
                xa_air_h2l_open_blk(al_car(Brf2), nil, nil, _Th2_3)
            end,
            Fh = xa_air_h2l_emit_fix_hash(KOp, S3),
            xa_air_h2l_close_blk(xa_air_h2l_jump_term(Hblk, [al_car(Fh)], Src), al_cdr(Fh))
    end,
    St2 = xa_air_h2l_open_blk(
        Hblk,
        case al_truthy(KnownSym) of
            true -> nil;
            false -> [[al_car(Hvr), "i64", nil]]
        end,
        nil,
        St1
    ),
    Hr = case al_truthy(KnownSym) of
        true -> xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], KOp, ['imm-i', 13]], St2);
        false -> al_cons(al_car(Hvr), St2)
    end,
    Pr = xa_air_h2l_hamt_probe_slot(Root, al_car(Hr), Eblk, Subblk, Sblk, Src, al_cdr(Hr)),
    Ekr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [['imm-type', "val"], [var, al_car(Pr)], ['imm-i', 7]],
        al_cdr(Pr)
    ),
    Ekwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, al_car(Ekr)]], al_cdr(Ekr)),
    Kwr2 = xa_air_h2l_emit_fresh("i64", "l.val.bits", [KOp], al_cdr(Ekwr)),
    St3 = xa_air_h2l_guard("l.eq", [[var, al_car(Ekwr)], [var, al_car(Kwr2)]], Eblk, Src, al_cdr(Kwr2)),
    Vr = xa_air_h2l_emit_fresh("val", "l.load", [['imm-type', "val"], [var, al_car(Pr)], ['imm-i', 15]], St3),
    St4 = begin
        _Th1_4 = al_cdr(Vr),
        _Th2_4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Vr)], Src), _Th1_4),
        _Th3 = xa_air_h2l_const_join(Eblk, ['imm-nil'], Jblk, Src, _Th2_4),
        _Th4 = xa_air_h2l_sub_call_join(Subblk, "rt_b_map_get_id_sub", KOp, al_car(Hr), Jblk, Src, _Th3),
        xa_air_h2l_call_join(
            Sblk,
            case al_truthy(KnownSym) of
                true -> "rt_b_map_get_sym_raw";
                false -> "rt_b_map_get_raw"
            end,
            [MOp, KOp],
            KnownSym,
            Jblk,
            Src,
            _Th4
        )
    end,
    xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St4).

%% Probe one HAMT level inline for symbol key `k-op` in the non-empty root node `root` (the `h.map.get` fast path): a
%% collision node or a sub-node entry branches to `cold`, an absent bitmap bit or a different leaf key to `miss`. On a
%% hit the block stays open and the result is `(leaf-entry-var . st)`.
% local
xa_air_h2l_hamt_probe1(Root, KOp, Miss, Cold, Src, St) ->
    Hr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], KOp, ['imm-i', 13]], St),
    Bmr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], [var, Root], ['imm-i', 3]], al_cdr(Hr)),
    Colr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Bmr)], ['imm-i', 4294967296]], al_cdr(Bmr)),
    S1 = xa_air_h2l_guard("l.eq", [[var, al_car(Colr)], ['imm-i', 0]], Cold, Src, al_cdr(Colr)),
    Idx5r = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Hr)], ['imm-i', 31]], S1),
    Bitr = xa_air_h2l_emit_fresh("i64", "l.shl", [['imm-i', 1], [var, al_car(Idx5r)]], al_cdr(Idx5r)),
    Presr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Bmr)], [var, al_car(Bitr)]], al_cdr(Bitr)),
    S2 = xa_air_h2l_guard("l.ne", [[var, al_car(Presr)], ['imm-i', 0]], Miss, Src, al_cdr(Presr)),
    Maskr = xa_air_h2l_emit_fresh("i64", "l.sub", [[var, al_car(Bitr)], ['imm-i', 1]], S2),
    Maskedr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Bmr)], [var, al_car(Maskr)]], al_cdr(Maskr)),
    Slotr = xa_air_h2l_emit_fresh("i64", "l.popcnt", [[var, al_car(Maskedr)]], al_cdr(Maskedr)),
    Entr = xa_air_h2l_emit_fresh(
        "val",
        "l.loadx",
        [['imm-type', "val"], [var, Root], [var, al_car(Slotr)], ['imm-i', 8], ['imm-i', 11]],
        al_cdr(Slotr)
    ),
    Ewr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, al_car(Entr)]], al_cdr(Entr)),
    Etgr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Ewr)], ['imm-i', 7]], al_cdr(Ewr)),
    S3 = xa_air_h2l_guard("l.eq", [[var, al_car(Etgr)], ['imm-i', 1]], Cold, Src, al_cdr(Etgr)),
    Ekr = xa_air_h2l_emit_fresh("val", "l.load", [['imm-type', "val"], [var, al_car(Entr)], ['imm-i', 7]], S3),
    Ekwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, al_car(Ekr)]], al_cdr(Ekr)),
    Kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [KOp], al_cdr(Ekwr)),
    S4 = xa_air_h2l_guard("l.eq", [[var, al_car(Ekwr)], [var, al_car(Kwr)]], Miss, Src, al_cdr(Kwr)),
    al_cons(al_car(Entr), S4).

%% Enter the inline map probe: unless proven, guard the map receiver (tag 5, subtag 168) and the symbol key (tag 3)
%% into `full`; an empty root goes to `miss`. Returns `(root-var . st)` with the probe block open.
% local
xa_air_h2l_hamt_enter(MOp, KOp, KnownMap, KnownSym, Miss, Full, Src, St) ->
    S1 = case al_truthy(KnownMap) of
        true -> St;
        false -> xa_air_h2l_emit_subtag_guard(MOp, 168, Full, Src, St)
    end,
    S2 = case al_truthy(KnownSym) of
        true -> S1;
        false ->
            Kwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [KOp], S1),
            Ktr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Kwr)], ['imm-i', 7]], al_cdr(Kwr)),
            xa_air_h2l_guard("l.eq", [[var, al_car(Ktr)], ['imm-i', 3]], Full, Src, al_cdr(Ktr))
    end,
    Rootr = xa_air_h2l_emit_fresh("val", "l.load", [['imm-type', "val"], MOp, ['imm-i', 11]], S2),
    Rwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, al_car(Rootr)]], al_cdr(Rootr)),
    S3 = xa_air_h2l_guard("l.ne", [[var, al_car(Rwr)], ['imm-i', 7]], Miss, Src, al_cdr(Rwr)),
    al_cons(al_car(Rootr), S3).

%% Close the open block with a cold runtime call `rtn args...` that rejoins `jblk` with its result.
% local
xa_air_h2l_cold_call_join(Blk, Rtn, Args, Jblk, Src, St) ->
    Cr = xa_air_h2l_emit_fresh(
        "val",
        "call.rt",
        al_cons(['imm-sym', Rtn], Args),
        xa_air_h2l_open_blk(Blk, nil, ["cold"], St)
    ),
    xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Cr)], Src), al_cdr(Cr)).

%% Open `blk`, emit `h.const` operand `cop` and jump to `jblk` with it.
% local
xa_air_h2l_const_join(Blk, Cop, Jblk, Src, St) ->
    Cr = xa_air_h2l_emit_fresh("val", "h.const", [Cop], xa_air_h2l_open_blk(Blk, nil, nil, St)),
    xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Cr)], Src), al_cdr(Cr)).

%% Lower `has`/`map-has` (`call.rt rt_b_map_has m k`) inline with the one-level HAMT probe of `h.map.get`: t on a leaf
%% hit, nil for an empty map, an absent bit or another leaf key. An unproven non-map receiver or non-symbol key re-runs
%% `rt_b_map_has` cold (its exact result or error); a collision node or deeper level takes `rt_b_map_has_sym_raw`.
xa_air_h2l_emit_map_has(MOp, KOp, KnownMap, KnownSym, Dst, St) ->
    Src = xa_air_h2l_st_src(St),
    Brn = xa_air_h2l_fresh_blk(St),
    Brc = xa_air_h2l_fresh_blk(al_cdr(Brn)),
    Brf = case (al_truthy(KnownMap) andalso al_truthy(KnownSym)) of
        true -> al_cons(nil, al_cdr(Brc));
        false -> xa_air_h2l_fresh_blk(al_cdr(Brc))
    end,
    Brj = xa_air_h2l_fresh_blk(al_cdr(Brf)),
    Jblk = al_car(Brj),
    Er = xa_air_h2l_hamt_enter(MOp, KOp, KnownMap, KnownSym, al_car(Brn), al_car(Brf), Src, al_cdr(Brj)),
    Pr = xa_air_h2l_hamt_probe1(al_car(Er), KOp, al_car(Brn), al_car(Brc), Src, al_cdr(Er)),
    Tr = xa_air_h2l_emit_fresh("val", "h.const", [['imm-t']], al_cdr(Pr)),
    St1 = begin
        _Th1 = al_cdr(Tr),
        _Th2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Tr)], Src), _Th1),
        _Th3 = xa_air_h2l_const_join(al_car(Brn), ['imm-nil'], Jblk, Src, _Th2),
        xa_air_h2l_cold_call_join(al_car(Brc), "rt_b_map_has_sym_raw", [MOp, KOp], Jblk, Src, _Th3)
    end,
    St2 = case al_null(al_car(Brf)) of
        true -> St1;
        false -> xa_air_h2l_cold_call_join(al_car(Brf), "rt_b_map_has", [MOp, KOp], Jblk, Src, St1)
    end,
    xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St2).

%% Lower a call to the embedded stdlib `get-or`/`map-get-or` (marked `std-getor` by `xa-air-l-std-getor-p`) inline: the
%% default is already evaluated, a one-level leaf hit returns its stored value (a present nil stays nil) and an empty
%% map, absent bit or other leaf key returns the default. A collision node or deeper level takes the cold
%% `rt_b_map_get_sym_raw` and keeps a non-nil result; an unproven receiver or key, or a nil deep result (absent or
%% present-nil), re-runs the original call, so errors keep the callee's exact behavior.
xa_air_h2l_emit_get_or(Callee, MOp, KOp, DOp, KnownMap, KnownSym, Dst, Attrs, St) ->
    Src = xa_air_h2l_st_src(St),
    Brm = xa_air_h2l_fresh_blk(St),
    Brd = xa_air_h2l_fresh_blk(al_cdr(Brm)),
    Brc = xa_air_h2l_fresh_blk(al_cdr(Brd)),
    Brj = xa_air_h2l_fresh_blk(al_cdr(Brc)),
    Jblk = al_car(Brj),
    Er = xa_air_h2l_hamt_enter(MOp, KOp, KnownMap, KnownSym, al_car(Brm), al_car(Brc), Src, al_cdr(Brj)),
    Pr = xa_air_h2l_hamt_probe1(al_car(Er), KOp, al_car(Brm), al_car(Brd), Src, al_cdr(Er)),
    Vr = xa_air_h2l_emit_fresh(
        "val",
        "l.load",
        [['imm-type', "val"], [var, al_car(Pr)], ['imm-i', 15]],
        al_cdr(Pr)
    ),
    St1 = begin
        _Th1 = al_cdr(Vr),
        _Th2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Vr)], Src), _Th1),
        _Th3 = xa_air_h2l_open_blk(al_car(Brm), nil, nil, _Th2),
        _Th4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [xa_air_v_op_arg1(DOp)], Src), _Th3),
        xa_air_h2l_open_blk(al_car(Brd), nil, ["cold"], _Th4)
    end,
    Dr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', "rt_b_map_get_sym_raw"], MOp, KOp], St1),
    Dwr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, al_car(Dr)]], al_cdr(Dr)),
    Dnr = xa_air_h2l_emit_fresh("b1", "l.ne", [[var, al_car(Dwr)], ['imm-i', 7]], al_cdr(Dwr)),
    St2 = begin
        _Th1_1 = al_cdr(Dnr),
        _Th2_1 = xa_air_h2l_close_blk(
            xa_air_h2l_br_term(al_car(Dnr), Jblk, [al_car(Dr)], al_car(Brc), nil, Src),
            _Th1_1
        ),
        xa_air_h2l_open_blk(al_car(Brc), nil, ["cold"], _Th2_1)
    end,
    Cv = xa_air_h2l_fresh_val(St2),
    _Th1_2 = xa_air_h2l_emit(
        [[al_car(Cv), "val"]],
        "call",
        [['imm-sym', Callee], MOp, KOp, DOp],
        xa_air_h2l_drop_attr(Attrs, "std-getor"),
        al_cdr(Cv)
    ),
    _Th2_2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Cv)], Src), _Th1_2),
    xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, _Th2_2).

%% `attrs` without the entries keyed `k` (order kept).
xa_air_h2l_drop_attr(Attrs, K) ->
    xa_air_h2l_drop_attr_loop(Attrs, K, nil).

%% Tail-recursive worker of `xa-air-h2l-drop-attr`, accumulating kept entries in reverse.
xa_air_h2l_drop_attr_loop(Attrs, K, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Attrs)) andalso (al_car(al_car(Attrs)) =:= K)) of
            true -> xa_air_h2l_drop_attr_loop(al_cdr(Attrs), K, Acc);
            false -> xa_air_h2l_drop_attr_loop(al_cdr(Attrs), K, al_cons(al_car(Attrs), Acc))
        end
    end.

%% Callee name of a `call` the stdlib `get-or` fast path can lower (three variable `val` arguments, one `val` result,
%% the `std-getor` attribute AST lowering puts on calls to the unshadowed stdlib body, a receiver/key that may be a
%% map/symbol), else nil.
xa_air_h2l_getor_callee(Args, Dsts, Attrs, Valtbl, Blocks, St) ->
    Cn = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
        true -> al_str(xa_air_v_op_arg1(al_car(Args)));
        false -> ""
    end,
    case (((Cn =:= "get-or") orelse (Cn =:= "map-get-or")) andalso
        (xa_list_len(Args) =:= 4) andalso
        (is_list(Dsts) andalso Dsts =/= []) andalso
        al_null(al_cdr(Dsts)) andalso
        (al_null(xa_air_v_dst_type(al_car(Dsts))) orelse (xa_air_v_dst_type(al_car(Dsts)) =:= "val")) andalso
        (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(2, Args)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(3, Args)) =:= var) andalso
        (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
        (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val") andalso
        (xa_air_v_op_type(al_nth(3, Args), Valtbl) =:= "val") andalso
        (not al_null(xa_air_v_get_attr(Attrs, "std-getor"))) andalso
        al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(1, Args), xa_air_h2l_st_kmap(St), Valtbl, Blocks, "map")) andalso
        al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(2, Args), xa_air_h2l_st_kmap(St), Valtbl, Blocks, "symbol"))) of
        true -> Cn;
        false -> nil
    end.

%% Resolve receiver/key facts for a stdlib `get-or` call and lower it with `xa-air-h2l-emit-get-or`.
xa_air_h2l_lower_get_or(Cn, Dsts, Args, Attrs, St) ->
    Kmap = xa_air_h2l_st_kmap(St),
    Km = xa_air_h2l_op_is_kind_p(al_nth(1, Args), Kmap, "map"),
    Ks = case xa_air_h2l_op_is_kind_p(al_nth(2, Args), Kmap, "symbol") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_h2l_op_is_kind_p(al_nth(2, Args), Kmap, "sym")
    end,
    xa_air_h2l_emit_get_or(
        Cn,
        al_nth(1, Args),
        al_nth(2, Args),
        al_nth(3, Args),
        Km,
        Ks,
        al_nth(0, al_car(Dsts)),
        Attrs,
        St
    ).

%% Inline f64 math, comparisons & box/unbox
%% Map binary f64 runtime builtin names (`rt_b_f64_{add,sub,mul,div}`) to their AIR-L floating-point opcodes.
xa_air_h2l_f64_bin_lop(Rtn) ->
    case (Rtn =:= "rt_b_f64_add") of
        true -> "l.fadd";
        false -> case (Rtn =:= "rt_b_f64_sub") of
            true -> "l.fsub";
            false -> case (Rtn =:= "rt_b_f64_mul") of
                true -> "l.fmul";
                false -> case (Rtn =:= "rt_b_f64_div") of
                    true -> "l.fdiv";
                    false -> nil
                end
            end
        end
    end.

%% Find a contractible product used exactly once, counting edge arguments and terminators too.
xa_air_h2l_contract_mul(A, Uses, Fn) ->
    case ((xa_air_v_op_tag(A) =:= var) andalso (maps:get(al_nth(1, A), Uses, nil) =:= 1)) of
        true ->
            Site = xa_air_opt_licm_site(al_nth(1, A), xa_air_fn_valtbl(Fn), xa_air_fn_blocks(Fn)),
            Ins = al_nth(1, Site),
            case (al_truthy(Ins) andalso (al_str(xa_air_inst_op(Ins)) =:= "l.fmul")) of
                true -> xa_air_inst_args(Ins);
                false -> nil
            end;
        false -> nil
    end.

%% Replace only add or subtract of a single-use product. FMSUB is c - a*b, never a*b - c.
xa_air_h2l_contract_inst(Ins, Uses, Fn) ->
    Op = al_str(xa_air_inst_op(Ins)),
    case ((Op =:= "l.fadd") orelse (Op =:= "l.fsub")) of
        true ->
            As = xa_air_inst_args(Ins),
            A = al_car(As),
            B = al_nth(1, As),
            Left = case (Op =:= "l.fadd") of
                true -> xa_air_h2l_contract_mul(A, Uses, Fn);
                false -> nil
            end,
            Right = case al_truthy(Left) of
                true -> nil;
                false -> xa_air_h2l_contract_mul(B, Uses, Fn)
            end,
            Mp = case al_truthy(Left) of
                true -> Left;
                false -> Right
            end,
            case al_truthy(Mp) of
                true ->
                    xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        case (Op =:= "l.fadd") of
                            true -> "l.fma";
                            false -> "l.fmsub"
                        end,
                        [
                            al_nth(0, Mp),
                            al_nth(1, Mp),
                            case al_truthy(Left) of
                                true -> B;
                                false -> A
                            end
                        ],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    );
                false -> Ins
            end;
        false -> Ins
    end.

%% Rewrite arithmetic sites in one block using the original SSA graph and use counts.
% -spec xa_air_h2l_contract_insts(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_h2l_contract_insts(Is, I, N, Uses, Fn, Acc) ->
    case (I =:= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_h2l_contract_insts(
                Is,
                al_wrap((I + 1)),
                N,
                Uses,
                Fn,
                al_cons(xa_air_h2l_contract_inst(al_at(Is, I), Uses, Fn), Acc)
            )
    end.

%% Keep CFG and block parameters unchanged while contracting arithmetic sites.
% -spec xa_air_h2l_contract_blks(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_h2l_contract_blks(Bs, I, N, Uses, Fn, Acc) ->
    case (I =:= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            B = al_at(Bs, I),
            Is = xa_air_blk_insts(B),
            xa_air_h2l_contract_blks(
                Bs,
                al_wrap((I + 1)),
                N,
                Uses,
                Fn,
                al_cons(xa_air_mk_blk(
                    I,
                    xa_air_blk_name(B),
                    xa_air_blk_params(B),
                    xa_air_h2l_contract_insts(Is, 0, al_len(Is), Uses, Fn, nil),
                    xa_air_blk_term(B),
                    xa_air_blk_attrs(B)
                ), Acc)
            )
    end.

%% Contract before AIR-L optimization, so the scalar remainder and optimized vector lanes agree.
xa_air_h2l_contract_fn(Fn) ->
    case al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "fp-contract-fast")) of
        true ->
            Bs = xa_air_fn_blocks(Fn),
            N = al_len(Bs),
            Uses = xa_air_opt_count_uses_blks(Bs, 0, N, #{}),
            xa_air_opt_rebuild_fn_bi(
                Fn,
                xa_air_h2l_contract_blks(Bs, 0, N, Uses, Fn, nil),
                xa_air_fn_blkidx(Fn)
            );
        false -> Fn
    end.

%% A typed FMA call can inline without changing runtime coercions or type errors.
xa_air_h2l_fma_inline_p(Cname, Args, Orig, Kmap) ->
    case ((Cname =:= "rt_b_f64_fma") orelse (Cname =:= "rt_b_f32_fma")) of
        true ->
            case (xa_list_len(Args) =:= 4) of
                true ->
                    xa_air_h2l_fma_known_p(al_cdr(Args), al_cdr(Orig), Kmap);
                false -> nil
            end;
        false -> nil
    end.

%% Check both the original and substituted names for the f64 proofs used by the raw FMA path.
xa_air_h2l_fma_known_p(Args, Orig, Kmap) ->
    case (Args =:= nil orelse Args =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (al_truthy(xa_air_h2l_op_is_kind_p(al_car(Orig), Kmap, "f64")) orelse
                al_truthy(xa_air_h2l_op_is_kind_p(al_car(Args), Kmap, "f64"))) of
                true ->
                    xa_air_h2l_fma_known_p(al_cdr(Args), al_cdr(Orig), Kmap);
                false -> nil
            end
    end.

%% Let each proven float input reach an inline FMA unboxed where its raw definition dominates.
xa_air_h2l_mark_fma_args(Args, Orig, B, DefBlk, Kmap, Pbox, MustBox) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> MustBox;
        false ->
            xa_air_h2l_mark_fma_args(
                al_cdr(Args),
                al_cdr(Orig),
                B,
                DefBlk,
                Kmap,
                Pbox,
                xa_air_h2l_mark_f64_arg(al_car(Args), al_car(Orig), B, nil, nil, nil, DefBlk, Kmap, Pbox, MustBox)
            )
    end.

%% Map f64 comparison runtime builtin names (`rt_b_f64_{lt,gt,eq}`) to ordered `l.fcmp` predicates
%% (`olt`/`ogt`/`oeq`).
xa_air_h2l_f64_cmp_pred(Rtn) ->
    case (Rtn =:= "rt_b_f64_lt") of
        true -> "olt";
        false -> case (Rtn =:= "rt_b_f64_gt") of
            true -> "ogt";
            false -> case (Rtn =:= "rt_b_f64_eq") of
                true -> "oeq";
                false -> nil
            end
        end
    end.

%% Look up whether a boxed `val` operand has an already-live unboxed `f64` SSA register in the current
%% block's `f64-unbox-map`.
xa_air_h2l_lookup_unboxed_f64(XOp, St) ->
    case (xa_air_v_op_tag(XOp) =:= var) of
        true -> xa_sb_get_val(xa_air_v_op_arg1(XOp), xa_air_h2l_st_f64map(St));
        false -> nil
    end.

%% Obtain an unboxed `f64` SSA value by reusing `f64-unbox-map`, directly loading offset 3 if known-f64,
%% or checking tag 5 / subtag 216 before loading.
xa_air_h2l_unbox_f64_chk(XOp, KnownF64, FailBlk, Src, St) ->
    Uv = xa_air_h2l_lookup_unboxed_f64(XOp, St),
    case (not (Uv =:= nil orelse Uv =:= [])) of
        true -> al_cons(Uv, St);
        false -> case al_truthy(KnownF64) of
            true -> xa_air_h2l_emit_fresh("f64", "l.load", [['imm-type', "f64"], XOp, ['imm-i', 3]], St);
            false -> Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [XOp], St),
            Tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Wr)], ['imm-i', 7]], al_cdr(Wr)),
            I5r = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tgr)], ['imm-i', 5]], al_cdr(Tgr)),
            Brh = xa_air_h2l_fresh_blk(al_cdr(I5r)),
            Hblk = al_car(Brh),
            Bro = xa_air_h2l_fresh_blk(al_cdr(Brh)),
            Oblk = al_car(Bro),
            St1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(I5r), Hblk, nil, FailBlk, nil, Src), al_cdr(Bro)),
            St2 = xa_air_h2l_open_blk(Hblk, nil, nil, St1),
            Hdrr = xa_air_h2l_emit_fresh("i64", "l.load", [['imm-type', "i64"], XOp, ['imm-i', -5]], St2),
            Subr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, al_car(Hdrr)], ['imm-i', 248]], al_cdr(Hdrr)),
            Isr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Subr)], ['imm-i', 216]], al_cdr(Subr)),
            _Th1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Isr), Oblk, nil, FailBlk, nil, Src), al_cdr(Isr)),
            _Th2 = xa_air_h2l_open_blk(Oblk, nil, nil, _Th1),
            xa_air_h2l_emit_fresh("f64", "l.load", [['imm-type', "f64"], XOp, ['imm-i', 3]], _Th2)
        end
    end.

%% Box an `f64` SSA value into a 16-byte tag-5/header-4312 heap object, recording it in `f64-unbox-map`
%% and skipping allocation when in `elide-box-set`.
xa_air_h2l_box_f64_to(Fvar, Dst, Facts, Attrs, St) ->
    case (Dst =:= nil orelse Dst =:= []) of
        true ->
            Pr = xa_air_h2l_emit_fresh("ptr", "l.alloc", [['imm-i', 16], ['imm-i', 4312]], St),
            P = al_car(Pr),
            St1 = xa_air_h2l_emit(
                nil,
                "l.store",
                [['imm-type', "f64"], [var, P], ['imm-i', 8], [var, Fvar]],
                nil,
                al_cdr(Pr)
            ),
            xa_air_h2l_emit_fresh("val", "l.tag", [[var, P], ['imm-i', 5]], St1);
        false ->
            StRec = xa_air_h2l_st_set_f64map(St, xa_sb_put(Dst, Fvar, xa_air_h2l_st_f64map(St))),
            case al_truthy(xa_sb_has_p(Dst, xa_air_h2l_st_elidebox(StRec))) of
                true -> al_cons(Dst, StRec);
                false ->
                    Pr_1 = xa_air_h2l_emit_fresh("ptr", "l.alloc", [['imm-i', 16], ['imm-i', 4312]], StRec),
                    P_1 = al_car(Pr_1),
                    St1_1 = xa_air_h2l_emit(
                        nil,
                        "l.store",
                        [['imm-type', "f64"], [var, P_1], ['imm-i', 8], [var, Fvar]],
                        nil,
                        al_cdr(Pr_1)
                    ),
                    al_cons(Dst, xa_air_h2l_emit_facts([[Dst, "val"]], "l.tag", [[var, P_1], ['imm-i', 5]], Facts, Attrs, St1_1))
            end
    end.

%% Lower `(f64 x)` on a known fixnum via `l.cvt.f64.i64` followed by (potentially elided) f64 boxing.
xa_air_h2l_emit_f64_from_fix(XOp, AConst, Dst, Facts, Attrs, St) ->
    Fr = case (not (AConst =:= nil orelse AConst =:= [])) of
        true -> xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", [['imm-i', al_cdr(AConst)]], St);
        false ->
            Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [XOp], St),
            Sr = xa_air_h2l_emit_fresh("i64", "l.sar", [[var, al_car(Wr)], ['imm-i', 3]], al_cdr(Wr)),
            xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", [[var, al_car(Sr)]], al_cdr(Sr))
    end,
    al_cdr(xa_air_h2l_box_f64_to(al_car(Fr), Dst, Facts, Attrs, al_cdr(Fr))).

%% Selects the `f64->int` (`rt_b_f64_to_int`) and `int` (`rt_b_int`) sites the H-to-L lowering may take inline (one
%% tagged operand and a destination). The box-elision scan applies the same test, so such a site reads its operand
%% from `f64-unbox-map` when the producer's box was elided (`int` inlines only a proven or unboxed f64 operand).
xa_air_h2l_f2i_p(Cname, Args, Valtbl, Dst) ->
    (((Cname =:= "rt_b_f64_to_int") orelse (Cname =:= "rt_b_int")) andalso
        (xa_list_len(Args) =:= 2) andalso
        (not (Dst =:= nil orelse Dst =:= [])) andalso
        (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val")).

%% Lowers `(f64->int x)` (or `(int x)` on an f64) inline with no allocation: the unboxed f64 (an elided box's value,
%% a proven f64's payload or a checked box) truncated by `l.cvt.i64.f64` and tagged in place when it round-trips the
%% 3-bit tag shift (|x| < 2^60; NaN, infinities and |x| >= 2^63 truncate to INT64_MIN, which never does). Anything
%% else joins from a cold `rtn` call on the original operand or a re-box of an elided one, so a BigInt from 2^60 up,
%% the range error and a non-f64 operand stay exactly the runtime's.
xa_air_h2l_emit_f64_to_int(Rtn, XOp, Kf, Dst, St) ->
    Uv = xa_air_h2l_lookup_unboxed_f64(XOp, St),
    Src = xa_air_h2l_st_src(St),
    Brs = xa_air_h2l_fresh_blk(St),
    Sblk = al_car(Brs),
    Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
    Jblk = al_car(Brj),
    Fr = xa_air_h2l_unbox_f64_chk(XOp, Kf, Sblk, Src, al_cdr(Brj)),
    Ir = xa_air_h2l_emit_fresh("i64", "l.cvt.i64.f64", [[var, al_car(Fr)]], al_cdr(Fr)),
    Shr = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(Ir)], ['imm-i', 3]], al_cdr(Ir)),
    Bkr = xa_air_h2l_emit_fresh("i64", "l.sar", [[var, al_car(Shr)], ['imm-i', 3]], al_cdr(Shr)),
    St1 = xa_air_h2l_word_guard("l.eq", [[var, al_car(Bkr)], [var, al_car(Ir)]], Sblk, Src, al_cdr(Bkr)),
    Wr = xa_air_h2l_emit_fresh_attrs("val", "l.fix.word", [[var, al_car(Shr)]], [["tag0", true]], St1),
    St2 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Wr)], Src), al_cdr(Wr)),
    St3 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St2),
    Ar = case (Uv =:= nil orelse Uv =:= []) of
        true -> al_cons(XOp, St3);
        false ->
            Bx = xa_air_h2l_box_f64_to(Uv, nil, nil, nil, St3),
            al_cons([var, al_car(Bx)], al_cdr(Bx))
    end,
    Cr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', Rtn], al_car(Ar)], al_cdr(Ar)),
    St4 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Cr)], Src), al_cdr(Cr)),
    xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St4).

%% Lower `(f64 x)` on a value proven non-string (`int`, `bigint`, `f64`, `number`, etc.) via inline fixnum
%% conversion + cold `rt_b_f64_i64` (preserving `eq` on existing `f64` boxes with zero string-parser pull-in),
%% delegating to unboxed lowering when `elidebox` hits.
xa_air_h2l_emit_f64_num(NumOp, Dst, Facts, Attrs, St) ->
    case ((not (Dst =:= nil orelse Dst =:= [])) andalso
        al_truthy(xa_sb_has_p(Dst, xa_air_h2l_st_elidebox(St)))) of
        true -> xa_air_h2l_emit_f64_dyn_unboxed_ex(NumOp, Dst, true, St);
        false ->
            Src = xa_air_h2l_st_src(St),
            Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [NumOp], St),
            W = al_car(Wr),
            Tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, W], ['imm-i', 7]], al_cdr(Wr)),
            Ifr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tgr)], ['imm-i', 0]], al_cdr(Tgr)),
            Brf = xa_air_h2l_fresh_blk(al_cdr(Ifr)),
            Fblk = al_car(Brf),
            Brs = xa_air_h2l_fresh_blk(al_cdr(Brf)),
            Sblk = al_car(Brs),
            Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
            Jblk = al_car(Brj),
            Rvr = case (Dst =:= nil orelse Dst =:= []) of
                true -> xa_air_h2l_fresh_val(al_cdr(Brj));
                false -> al_cons(Dst, al_cdr(Brj))
            end,
            RDst = al_car(Rvr),
            St1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Ifr), Fblk, nil, Sblk, nil, Src), al_cdr(Rvr)),
            St2 = xa_air_h2l_open_blk(Fblk, nil, nil, St1),
            Sr = xa_air_h2l_emit_fresh("i64", "l.sar", [[var, W], ['imm-i', 3]], St2),
            Cvr = xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", [[var, al_car(Sr)]], al_cdr(Sr)),
            Bxr = xa_air_h2l_box_f64_to(al_car(Cvr), nil, nil, nil, al_cdr(Cvr)),
            St3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Bxr)], Src), al_cdr(Bxr)),
            St4 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St3),
            Cr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', "rt_b_f64_i64"], NumOp], St4),
            St5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Cr)], Src), al_cdr(Cr)),
            xa_air_h2l_open_blk(Jblk, [[RDst, "val", nil]], nil, St5)
    end.

%% Lower an elided-box `(f64 x)` on a dynamic value directly into an unboxed `f64` join value (inline
%% fixnum convert or cold `rt_f64_from_i64_u` when `num-only-p`, else cold `rt_b_f64` + `rt_f64_unbox`).
xa_air_h2l_emit_f64_dyn_unboxed_ex(NumOp, Dst, NumOnlyP, St) ->
    Src = xa_air_h2l_st_src(St),
    Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [NumOp], St),
    W = al_car(Wr),
    Tgr = xa_air_h2l_emit_fresh("i64", "l.and", [[var, W], ['imm-i', 7]], al_cdr(Wr)),
    Ifr = xa_air_h2l_emit_fresh("b1", "l.eq", [[var, al_car(Tgr)], ['imm-i', 0]], al_cdr(Tgr)),
    Brf = xa_air_h2l_fresh_blk(al_cdr(Ifr)),
    Fblk = al_car(Brf),
    Brs = xa_air_h2l_fresh_blk(al_cdr(Brf)),
    Sblk = al_car(Brs),
    Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
    Jblk = al_car(Brj),
    Fvr = xa_air_h2l_fresh_val(al_cdr(Brj)),
    FRes = al_car(Fvr),
    St1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(al_car(Ifr), Fblk, nil, Sblk, nil, Src), al_cdr(Fvr)),
    St2 = xa_air_h2l_open_blk(Fblk, nil, nil, St1),
    Sr = xa_air_h2l_emit_fresh("i64", "l.sar", [[var, W], ['imm-i', 3]], St2),
    Cvr = xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", [[var, al_car(Sr)]], al_cdr(Sr)),
    St3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Cvr)], Src), al_cdr(Cvr)),
    St4 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St3),
    Uvr = case al_truthy(NumOnlyP) of
        true -> xa_air_h2l_emit_fresh("f64", "call.rt", [['imm-sym', "rt_f64_from_i64_u"], NumOp], St4);
        false ->
            Bvr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', "rt_b_f64"], NumOp], St4),
            xa_air_h2l_emit_fresh(
                "f64",
                "call.rt",
                [['imm-sym', "rt_f64_unbox"], [var, al_car(Bvr)]],
                al_cdr(Bvr)
            )
    end,
    St5 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Uvr)], Src), al_cdr(Uvr)),
    St6 = xa_air_h2l_open_blk(Jblk, [[FRes, "f64", nil]], nil, St5),
    xa_air_h2l_st_set_f64map(St6, xa_sb_put(Dst, FRes, xa_air_h2l_st_f64map(St6))).

%% Legacy wrapper for `xa-air-h2l-emit-f64-dyn-unboxed-ex` using general `rt_b_f64`.
xa_air_h2l_emit_f64_dyn_unboxed(NumOp, Dst, St) ->
    xa_air_h2l_emit_f64_dyn_unboxed_ex(NumOp, Dst, nil, St).

%% True when `call.rt` target `rtn` always produces an integer or f64 value (never a string), so `(f64 x)` can use
%% `rt_b_f64_i64` / `rt_f64_from_i64_u` without pulling `rt_f64_parse_str` into the binary.
% local
xa_air_h2l_rt_num_ret_p(Rtn) ->
    case (Rtn =:= "rt_add2") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Rtn =:= "rt_sub2") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Rtn =:= "rt_mul2") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Rtn =:= "rt_div2") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Rtn =:= "rt_mod2") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Rtn =:= "rt_neg") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Rtn =:= "rt_i64_to_val") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Rtn =:= "rt_u64_to_val") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Rtn =:= "rt_w1d_i64_to_val") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Rtn =:= "rt_w1d_u64_to_val") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (Rtn =:= "rt_b_i64_vec_ref") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (Rtn =:= "rt_b_i32_vec_ref") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (Rtn =:= "rt_b_u8_vec_ref") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (Rtn =:= "rt_b_f64_vec_ref") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (Rtn =:= "rt_b_f32_vec_ref") of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case (Rtn =:= "rt_b_int") of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    case (Rtn =:= "rt_b_f64_to_int") of
                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                        _ ->
                                                                                                                                            case (Rtn =:= "rt_b_f64") of
                                                                                                                                                AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                _ ->
                                                                                                                                                    case (Rtn =:= "rt_b_f64_i64") of
                                                                                                                                                        AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                        _ ->
                                                                                                                                                            case (Rtn =:= "rt_b_f64_add") of
                                                                                                                                                                AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                _ ->
                                                                                                                                                                    case (Rtn =:= "rt_b_f64_sub") of
                                                                                                                                                                        AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                        _ ->
                                                                                                                                                                            case (Rtn =:= "rt_b_f64_mul") of
                                                                                                                                                                                AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                                                                                                                _ ->
                                                                                                                                                                                    case (Rtn =:= "rt_b_f64_div") of
                                                                                                                                                                                        AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                                                                                                                        _ ->
                                                                                                                                                                                            case (Rtn =:= "rt_b_f64_sqrt") of
                                                                                                                                                                                                AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                                                                                                                                _ ->
                                                                                                                                                                                                    case (Rtn =:= "rt_b_f64_floor") of
                                                                                                                                                                                                        AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                            case (Rtn =:= "rt_b_f64_ceil") of
                                                                                                                                                                                                                AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                    case (Rtn =:= "rt_b_f64_trunc") of
                                                                                                                                                                                                                        AlOr_27 when AlOr_27 =/= nil, AlOr_27 =/= false -> AlOr_27;
                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                            case (Rtn =:= "rt_b_f64_vec_sum") of
                                                                                                                                                                                                                                AlOr_28 when AlOr_28 =/= nil, AlOr_28 =/= false -> AlOr_28;
                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                    case (Rtn =:= "rt_b_f64_vec_dot") of
                                                                                                                                                                                                                                        AlOr_29 when AlOr_29 =/= nil, AlOr_29 =/= false -> AlOr_29;
                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                            case (Rtn =:= "rt_b_i64_vec_sum") of
                                                                                                                                                                                                                                                AlOr_30 when AlOr_30 =/= nil, AlOr_30 =/= false -> AlOr_30;
                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                    case (Rtn =:= "rt_b_i32_vec_sum") of
                                                                                                                                                                                                                                                        AlOr_31 when AlOr_31 =/= nil, AlOr_31 =/= false -> AlOr_31;
                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                            case (Rtn =:= "rt_b_u8_vec_sum") of
                                                                                                                                                                                                                                                                AlOr_32 when AlOr_32 =/= nil, AlOr_32 =/= false -> AlOr_32;
                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                    case (Rtn =:= "rt_b_bytes_byte") of
                                                                                                                                                                                                                                                                        AlOr_33 when AlOr_33 =/= nil, AlOr_33 =/= false -> AlOr_33;
                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                            case (Rtn =:= "rt_b_bytes_u16_at") of
                                                                                                                                                                                                                                                                                AlOr_34 when AlOr_34 =/= nil, AlOr_34 =/= false -> AlOr_34;
                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                    case (Rtn =:= "rt_b_bytes_u32_at") of
                                                                                                                                                                                                                                                                                        AlOr_35 when AlOr_35 =/= nil, AlOr_35 =/= false -> AlOr_35;
                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                            case (Rtn =:= "rt_b_bytes_u56_at") of
                                                                                                                                                                                                                                                                                                AlOr_36 when AlOr_36 =/= nil, AlOr_36 =/= false -> AlOr_36;
                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                    case (Rtn =:= "rt_b_bytes_u64_at") of
                                                                                                                                                                                                                                                                                                        AlOr_37 when AlOr_37 =/= nil, AlOr_37 =/= false -> AlOr_37;
                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                            case (Rtn =:= "rt_b_bytes_i64_at") of
                                                                                                                                                                                                                                                                                                                AlOr_38 when AlOr_38 =/= nil, AlOr_38 =/= false -> AlOr_38;
                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                    case (Rtn =:= "rt_b_length") of
                                                                                                                                                                                                                                                                                                                        AlOr_39 when AlOr_39 =/= nil, AlOr_39 =/= false -> AlOr_39;
                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                            case (Rtn =:= "rt_b_len") of
                                                                                                                                                                                                                                                                                                                                AlOr_40 when AlOr_40 =/= nil, AlOr_40 =/= false -> AlOr_40;
                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                    case (Rtn =:= "rt_b_string_length") of
                                                                                                                                                                                                                                                                                                                                        AlOr_41 when AlOr_41 =/= nil, AlOr_41 =/= false -> AlOr_41;
                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                            case (Rtn =:= "rt_b_vec_len") of
                                                                                                                                                                                                                                                                                                                                                AlOr_42 when AlOr_42 =/= nil, AlOr_42 =/= false -> AlOr_42;
                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                    case (Rtn =:= "rt_b_map_len") of
                                                                                                                                                                                                                                                                                                                                                        AlOr_43 when AlOr_43 =/= nil, AlOr_43 =/= false -> AlOr_43;
                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                            case (Rtn =:= "rt_b_slice_len") of
                                                                                                                                                                                                                                                                                                                                                                AlOr_44 when AlOr_44 =/= nil, AlOr_44 =/= false -> AlOr_44;
                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                    case (Rtn =:= "rt_b_char_code") of
                                                                                                                                                                                                                                                                                                                                                                        AlOr_45 when AlOr_45 =/= nil, AlOr_45 =/= false -> AlOr_45;
                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                            case (Rtn =:= "rt_b_char_code_at") of
                                                                                                                                                                                                                                                                                                                                                                                AlOr_46 when AlOr_46 =/= nil, AlOr_46 =/= false -> AlOr_46;
                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                    case (Rtn =:= "rt_b_i64_popcnt") of
                                                                                                                                                                                                                                                                                                                                                                                        AlOr_47 when AlOr_47 =/= nil, AlOr_47 =/= false -> AlOr_47;
                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                            case (Rtn =:= "rt_b_i64_ctz") of
                                                                                                                                                                                                                                                                                                                                                                                                AlOr_48 when AlOr_48 =/= nil, AlOr_48 =/= false -> AlOr_48;
                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                    case (Rtn =:= "rt_b_i64_clz") of
                                                                                                                                                                                                                                                                                                                                                                                                        AlOr_49 when AlOr_49 =/= nil, AlOr_49 =/= false -> AlOr_49;
                                                                                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                                                                                            case string_eq_at(Rtn, 0, "rt_b_fx") of
                                                                                                                                                                                                                                                                                                                                                                                                                AlOr_50 when AlOr_50 =/= nil, AlOr_50 =/= false -> AlOr_50;
                                                                                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                                                                                    string_eq_at(Rtn, 0, "rt_b_u64")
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
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Check whether every incoming edge argument at parameter index `pos` of block `bname` is numeric (`xa-air-h2l-op-is-num-p`).
% local
xa_air_h2l_phi_edges_num_p(Ops, Bname, Pos, Valtbl, Blocks, Kmap, Fuel, SeenAny) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> SeenAny;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= 'blk-ref') andalso (xa_air_v_op_arg1(al_car(Ops)) =:= Bname)) of
            true -> Ea = xa_air_v_op_arg2(al_car(Ops)),
            case ((Pos < xa_list_len(Ea)) andalso
                al_truthy(xa_air_h2l_op_is_num_p(al_nth(Pos, Ea), Valtbl, Blocks, Kmap, Fuel))) of
                true -> xa_air_h2l_phi_edges_num_p(al_cdr(Ops), Bname, Pos, Valtbl, Blocks, Kmap, Fuel, true);
                false -> fail
            end;
            false -> case (xa_air_v_op_tag(al_car(Ops)) =:= 'sw-arm') of
                true -> xa_air_h2l_phi_edges_num_p(
                    al_cons(al_nth(2, al_car(Ops)), al_cdr(Ops)),
                    Bname,
                    Pos,
                    Valtbl,
                    Blocks,
                    Kmap,
                    Fuel,
                    SeenAny
                );
                false -> xa_air_h2l_phi_edges_num_p(al_cdr(Ops), Bname, Pos, Valtbl, Blocks, Kmap, Fuel, SeenAny)
            end
        end
    end.

%% Scan blocks `b..nb-1` checking that every incoming edge to block `bname` passes a numeric arg at `pos`.
% local
xa_air_h2l_phi_blks_num_p(Blocks, B, Nb, Bname, Pos, Valtbl, Kmap, Fuel, SeenAny) ->
    case (B >= Nb) of
        true -> SeenAny;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, B)),
            R = case (Tm =:= nil orelse Tm =:= []) of
                true -> SeenAny;
                false -> xa_air_h2l_phi_edges_num_p(xa_air_term_args(Tm), Bname, Pos, Valtbl, Blocks, Kmap, Fuel, SeenAny)
            end,
            case (R =:= fail) of
                true -> nil;
                false -> xa_air_h2l_phi_blks_num_p(Blocks, al_wrap((B + 1)), Nb, Bname, Pos, Valtbl, Kmap, Fuel, R)
            end
    end.

%% Return 0-based index of parameter `vn` in `bparams`, or -1 if absent.
% local
xa_air_h2l_bparam_pos(Bparams, Vn, I) ->
    case (Bparams =:= nil orelse Bparams =:= []) of
        true -> -1;
        false -> case (xa_air_v_param_name(al_car(Bparams)) =:= Vn) of
            true -> I;
            false -> xa_air_h2l_bparam_pos(al_cdr(Bparams), Vn, al_wrap((I + 1)))
        end
    end.

%% True when AIR-H operand `opnd` is statically guaranteed to be an integer or f64 (never a string).
% local
xa_air_h2l_op_is_num_p(Opnd, Valtbl, Blocks, Kmap, Fuel) ->
    Tg = xa_air_v_op_tag(Opnd),
    case ((Tg =:= 'imm-i') orelse (Tg =:= 'imm-f')) of
        true -> true;
        false -> case (not (Tg =:= var)) of
            true -> nil;
            false -> Vn = xa_air_v_op_arg1(Opnd),
            Km = case (Kmap =:= nil orelse Kmap =:= []) of
                true -> nil;
                false -> maps:get(Vn, Kmap, nil)
            end,
            Ve = xa_air_v_val_entry(Vn, Valtbl),
            case ((Km =:= "fix") orelse (Km =:= "f64") orelse (Km =:= "bigint")) of
                true -> true;
                false -> case (Ve =:= nil orelse Ve =:= []) of
                    true -> nil;
                    false -> case al_truthy(begin
                        Kk = xa_air_h2l_op_known_kind(Opnd, Kmap, Valtbl, Blocks),
                        case (Kk =:= "fix") of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case (Kk =:= "f64") of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case (Kk =:= "bigint") of
                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                            _ ->
                                                xa_air_v_has_fact_p(al_nth(2, Ve), "fix")
                                        end
                                end
                        end
                    end) of
                        true -> true;
                        false -> case (is_number(al_nth(3, Ve)) andalso
                            (al_nth(3, Ve) >= 0) andalso
                            is_number(al_nth(4, Ve)) andalso
                            (al_nth(4, Ve) >= 0) andalso
                            (not (Blocks =:= nil orelse Blocks =:= [])) andalso
                            (al_nth(3, Ve) < al_len(Blocks))) of
                            true -> Ins = al_at(xa_air_blk_insts(al_at(Blocks, al_nth(3, Ve))), al_nth(4, Ve)),
                            Op = al_str(xa_air_inst_op(Ins)),
                            Ias = xa_air_inst_args(Ins),
                            case ((Op =:= "h.add") orelse
                                (Op =:= "h.sub") orelse
                                (Op =:= "h.mul") orelse
                                (Op =:= "h.div") orelse
                                (Op =:= "h.mod") orelse
                                (Op =:= "h.f64.box") orelse
                                (Op =:= "l.fix.word") orelse
                                al_truthy(string_eq_at(Op, 0, "h.fx."))) of
                                true -> true;
                                false -> case ((Op =:= "h.const") andalso
                                    (is_list(Ias) andalso Ias =/= []) andalso
                                    ((xa_air_v_op_tag(al_car(Ias)) =:= 'imm-i') orelse (xa_air_v_op_tag(al_car(Ias)) =:= 'imm-f'))) of
                                    true -> true;
                                    false -> case ((Op =:= "call.rt") andalso
                                        (is_list(Ias) andalso Ias =/= []) andalso
                                        (xa_air_v_op_tag(al_car(Ias)) =:= 'imm-sym')) of
                                        true -> xa_air_h2l_rt_num_ret_p(al_str(xa_air_v_op_arg1(al_car(Ias))));
                                        false -> case ((Op =:= "l.select") andalso (Fuel > 0) andalso (xa_list_len(Ias) =:= 3)) of
                                            true -> xa_air_h2l_select_num_p(al_nth(1, Ias), al_nth(2, Ias), Valtbl, Blocks, Kmap, al_wrap((Fuel - 1)));
                                            false -> case (((Op =:= "h.refine") orelse (Op =:= "h.check")) andalso
                                                (Fuel > 0) andalso
                                                (is_list(Ias) andalso Ias =/= [])) of
                                                true -> xa_air_h2l_op_is_num_p(
                                                    case (Op =:= "h.check") of
                                                        true -> al_nth(1, Ias);
                                                        false -> al_nth(0, Ias)
                                                    end,
                                                    Valtbl,
                                                    Blocks,
                                                    Kmap,
                                                    al_wrap((Fuel - 1))
                                                );
                                                false -> nil
                                            end
                                        end
                                    end
                                end
                            end;
                            false -> case ((Fuel > 0) andalso
                                is_number(al_nth(3, Ve)) andalso
                                (al_nth(3, Ve) > 0) andalso
                                (al_nth(4, Ve) < 0) andalso
                                (not (Blocks =:= nil orelse Blocks =:= [])) andalso
                                (al_nth(3, Ve) < al_len(Blocks))) of
                                true -> Blk = al_at(Blocks, al_nth(3, Ve)),
                                Pos = xa_air_h2l_bparam_pos(xa_air_blk_params(Blk), Vn, 0),
                                case (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) of
                                    true ->
                                        case (Pos >= 0) of
                                            true ->
                                                xa_air_h2l_phi_blks_num_p(
                                                    Blocks,
                                                    0,
                                                    al_len(Blocks),
                                                    xa_air_blk_name(Blk),
                                                    Pos,
                                                    Valtbl,
                                                    Kmap,
                                                    al_wrap((Fuel - 1)),
                                                    nil
                                                );
                                            false -> nil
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

%% Non-self-recursive helper checking both arms of `l.select` are numeric (keeps `xa-air-h2l-op-is-num-p` Stage-0 tail-only).
% local
xa_air_h2l_select_num_p(A, B, Valtbl, Blocks, Kmap, Fuel) ->
    case al_truthy(xa_air_h2l_op_is_num_p(A, Valtbl, Blocks, Kmap, Fuel)) of
        true ->
            xa_air_h2l_op_is_num_p(B, Valtbl, Blocks, Kmap, Fuel);
        false -> nil
    end.

%% Lower `rt_b_f64_{add,sub,mul,div}` into inline unbox + `l.fadd/fsub/fmul/fdiv` + box (eliding
%% guards/boxing when proven safe), with cold runtime fallback.
xa_air_h2l_emit_f64_bin(Lop, Rtn, AOp, BOp, Ka, Kb, Dst, Facts, Attrs, St) ->
    Ka1 = case Ka of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not al_null(xa_air_h2l_lookup_unboxed_f64(AOp, St)))
    end,
    Kb1 = case Kb of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            (not al_null(xa_air_h2l_lookup_unboxed_f64(BOp, St)))
    end,
    case (al_truthy(Ka1) andalso al_truthy(Kb1)) of
        true ->
            Src = xa_air_h2l_st_src(St),
            Ar = xa_air_h2l_unbox_f64_chk(AOp, true, nil, Src, St),
            Br = xa_air_h2l_unbox_f64_chk(BOp, true, nil, Src, al_cdr(Ar)),
            Vr = xa_air_h2l_emit_fresh("f64", Lop, [[var, al_car(Ar)], [var, al_car(Br)]], al_cdr(Br)),
            al_cdr(xa_air_h2l_box_f64_to(al_car(Vr), Dst, Facts, Attrs, al_cdr(Vr)));
        false ->
            Src_1 = xa_air_h2l_st_src(St),
            Brs = xa_air_h2l_fresh_blk(St),
            Sblk = al_car(Brs),
            Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
            Jblk = al_car(Brj),
            Ar_1 = xa_air_h2l_unbox_f64_chk(AOp, Ka1, Sblk, Src_1, al_cdr(Brj)),
            Br_1 = xa_air_h2l_unbox_f64_chk(BOp, Kb1, Sblk, Src_1, al_cdr(Ar_1)),
            Vr_1 = xa_air_h2l_emit_fresh("f64", Lop, [[var, al_car(Ar_1)], [var, al_car(Br_1)]], al_cdr(Br_1)),
            Bxr = xa_air_h2l_box_f64_to(al_car(Vr_1), nil, nil, nil, al_cdr(Vr_1)),
            St1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Bxr)], Src_1), al_cdr(Bxr)),
            St2 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St1),
            Svr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', Rtn], AOp, BOp], St2),
            St3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Svr)], Src_1), al_cdr(Svr)),
            xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St3)
    end.

%% Map unary boxed f64 runtime builtin name to its AIR-L opcode, or nil.
xa_air_h2l_f64_un_lop(Rtn) ->
    case (Rtn =:= "rt_b_f64_sqrt") of
        true -> "l.fsqrt";
        false -> case (Rtn =:= "rt_b_f64_floor") of
            true -> "l.ffloor";
            false -> case (Rtn =:= "rt_b_f64_ceil") of
                true -> "l.fceil";
                false -> case (Rtn =:= "rt_b_f64_trunc") of
                    true -> "l.ftrunc";
                    false -> nil
                end
            end
        end
    end.

%% Lower unary f64 builtins (`rt_b_f64_{sqrt,floor,ceil,trunc}`) into inline unbox + AIR-L op + box with fallback.
xa_air_h2l_emit_f64_unop(Lop, Rtn, AOp, Ka, Dst, Facts, Attrs, St) ->
    Ka1 = case Ka of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not al_null(xa_air_h2l_lookup_unboxed_f64(AOp, St)))
    end,
    case al_truthy(Ka1) of
        true ->
            Ar = xa_air_h2l_unbox_f64_chk(AOp, true, nil, xa_air_h2l_st_src(St), St),
            Vr = xa_air_h2l_emit_fresh("f64", Lop, [[var, al_car(Ar)]], al_cdr(Ar)),
            al_cdr(xa_air_h2l_box_f64_to(al_car(Vr), Dst, Facts, Attrs, al_cdr(Vr)));
        false ->
            Src = xa_air_h2l_st_src(St),
            Brs = xa_air_h2l_fresh_blk(St),
            Sblk = al_car(Brs),
            Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
            Jblk = al_car(Brj),
            Ar_1 = xa_air_h2l_unbox_f64_chk(AOp, nil, Sblk, Src, al_cdr(Brj)),
            Vr_1 = xa_air_h2l_emit_fresh("f64", Lop, [[var, al_car(Ar_1)]], al_cdr(Ar_1)),
            Bxr = xa_air_h2l_box_f64_to(al_car(Vr_1), nil, nil, nil, al_cdr(Vr_1)),
            St1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Bxr)], Src), al_cdr(Bxr)),
            St2 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St1),
            Svr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', Rtn], AOp], St2),
            St3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Svr)], Src), al_cdr(Svr)),
            xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St3)
    end.

%% Lower `rt_b_f64_{lt,gt,eq}` into inline unbox + `l.fcmp` + `l.select` of `t`/`nil`, with cold runtime
%% fallback on non-f64 inputs.
xa_air_h2l_emit_f64_cmp(Pred, Rtn, AOp, BOp, Ka, Kb, Dst, St) ->
    Ka1 = case Ka of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not al_null(xa_air_h2l_lookup_unboxed_f64(AOp, St)))
    end,
    Kb1 = case Kb of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            (not al_null(xa_air_h2l_lookup_unboxed_f64(BOp, St)))
    end,
    case (al_truthy(Ka1) andalso al_truthy(Kb1)) of
        true ->
            Src = xa_air_h2l_st_src(St),
            Ar = xa_air_h2l_unbox_f64_chk(AOp, true, nil, Src, St),
            Br = xa_air_h2l_unbox_f64_chk(BOp, true, nil, Src, al_cdr(Ar)),
            Cr = xa_air_h2l_emit_fresh(
                "b1",
                "l.fcmp",
                [['imm-sym', Pred], [var, al_car(Ar)], [var, al_car(Br)]],
                al_cdr(Br)
            ),
            Tvr = xa_air_h2l_emit_fresh("val", "h.const", [['imm-t']], al_cdr(Cr)),
            Nvr = xa_air_h2l_emit_fresh("val", "h.const", [['imm-nil']], al_cdr(Tvr)),
            xa_air_h2l_emit_dst(
                Dst,
                "val",
                "l.select",
                [[var, al_car(Cr)], [var, al_car(Tvr)], [var, al_car(Nvr)]],
                nil,
                al_cdr(Nvr)
            );
        false ->
            Src_1 = xa_air_h2l_st_src(St),
            Brs = xa_air_h2l_fresh_blk(St),
            Sblk = al_car(Brs),
            Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
            Jblk = al_car(Brj),
            Ar_1 = xa_air_h2l_unbox_f64_chk(AOp, Ka1, Sblk, Src_1, al_cdr(Brj)),
            Br_1 = xa_air_h2l_unbox_f64_chk(BOp, Kb1, Sblk, Src_1, al_cdr(Ar_1)),
            Cr_1 = xa_air_h2l_emit_fresh(
                "b1",
                "l.fcmp",
                [['imm-sym', Pred], [var, al_car(Ar_1)], [var, al_car(Br_1)]],
                al_cdr(Br_1)
            ),
            Tvr_1 = xa_air_h2l_emit_fresh("val", "h.const", [['imm-t']], al_cdr(Cr_1)),
            Nvr_1 = xa_air_h2l_emit_fresh("val", "h.const", [['imm-nil']], al_cdr(Tvr_1)),
            Selr = xa_air_h2l_emit_fresh(
                "val",
                "l.select",
                [[var, al_car(Cr_1)], [var, al_car(Tvr_1)], [var, al_car(Nvr_1)]],
                al_cdr(Nvr_1)
            ),
            St1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Selr)], Src_1), al_cdr(Selr)),
            St2 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St1),
            Svr = xa_air_h2l_emit_fresh("val", "call.rt", [['imm-sym', Rtn], AOp, BOp], St2),
            St3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Svr)], Src_1), al_cdr(Svr)),
            xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St3)
    end.

%% Lower `h.f64.unbox` by forwarding a cached unboxed `f64`, loading offset 3 for known f64, or guarding
%% with cold `rt_f64_unbox` fallback.
xa_air_h2l_emit_f64_unbox(XOp, KnownF64, Dst, St) ->
    Uv = xa_air_h2l_lookup_unboxed_f64(XOp, St),
    case ((not (Uv =:= nil orelse Uv =:= [])) andalso
        (not (Dst =:= nil orelse Dst =:= [])) andalso
        al_truthy(xa_sb_has_p(Dst, xa_air_h2l_st_localf(St)))) of
        true -> xa_air_h2l_st_set_subst(St, xa_sb_put(Dst, Uv, xa_air_h2l_st_subst(St)));
        false -> case (not (Uv =:= nil orelse Uv =:= [])) of
            true -> xa_air_h2l_emit_dst(Dst, "f64", "l.fsub", [[var, Uv], ['imm-f', "0.0"]], nil, St);
            false -> case al_truthy(KnownF64) of
                true -> xa_air_h2l_emit_dst(Dst, "f64", "l.load", [['imm-type', "f64"], XOp, ['imm-i', 3]], nil, St);
                false -> Src = xa_air_h2l_st_src(St),
                Brs = xa_air_h2l_fresh_blk(St),
                Sblk = al_car(Brs),
                Brj = xa_air_h2l_fresh_blk(al_cdr(Brs)),
                Jblk = al_car(Brj),
                Fr = xa_air_h2l_unbox_f64_chk(XOp, nil, Sblk, Src, al_cdr(Brj)),
                St1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Fr)], Src), al_cdr(Fr)),
                St2 = xa_air_h2l_open_blk(Sblk, nil, ["cold"], St1),
                Svr = xa_air_h2l_emit_fresh("f64", "call.rt", [['imm-sym', "rt_f64_unbox"], XOp], St2),
                St3 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [al_car(Svr)], Src), al_cdr(Svr)),
                xa_air_h2l_open_blk(Jblk, [[Dst, "f64", nil]], nil, St3)
            end
        end
    end.

%% Re-box an `i64` index operand back to `val` before lowering container ops (`h.vec.ref`/`set`,
%% `h.str.byte`) to runtime fallback calls.
xa_air_h2l_box_i64_idx_op(Op, Args, Valtbl, St) ->
    case (((Op =:= "h.vec.ref") orelse
            (Op =:= "h.vec.set") orelse
            (Op =:= "h.vec.set.reuse") orelse
            (Op =:= "h.str.byte")) andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "i64")) of
        true ->
            Br = xa_air_h2l_box_i64_idx(al_nth(1, Args), St),
            Vop = al_car(Br),
            Nargs = case al_pairp(al_cdr(al_cdr(Args))) of
                true -> [al_nth(0, Args) | al_cons(Vop, al_cdr(al_cdr(Args)))];
                false -> [al_nth(0, Args), Vop]
            end,
            al_cons(Nargs, al_cdr(Br));
        false -> al_cons(Args, St)
    end.

%% Ensure FBIP in-place reuse ops (`*.reuse`) retain a `("reuse" t)` attribute when lowered to `call.rt`.
xa_air_h2l_reuse_attrs(Op, Attrs) ->
    case (((Op =:= "h.vec.set.reuse") orelse (Op =:= "h.map.put.reuse") orelse (Op =:= "h.rev.reuse")) andalso
        al_null(xa_air_v_get_attr(Attrs, "reuse")) andalso
        (not al_truthy(xa_air_v_in_list_p("reuse", Attrs)))) of
        true -> al_cons(["reuse", true], Attrs);
        false -> Attrs
    end.

%% Extract a compile-time non-negative index within `[0, max-k]` from an `i64` immediate or constant
%% fixnum for direct-offset loads.
xa_air_h2l_const_nonneg_idx(IdxOp, IsI64, BConst, MaxK) ->
    case al_truthy(IsI64) of
        true -> case (xa_air_v_op_tag(IdxOp) =:= 'imm-i') of
            true ->
                K = xa_air_v_op_arg1(IdxOp),
                case (is_number(K) andalso (not is_float(K)) andalso (K >= 0) andalso (K =< MaxK)) of
                    true -> K;
                    false -> nil
                end;
            false -> nil
        end;
        false -> case ((not (BConst =:= nil orelse BConst =:= [])) andalso
            (al_cdr(BConst) >= 0) andalso
            (al_cdr(BConst) =< MaxK)) of
            true -> al_cdr(BConst);
            false -> nil
        end
    end.

%% Lower `rt_b_f64_to_str` to `rt_f64_to_str_raw` when the input is an unboxed/known f64 or known fixnum,
%% avoiding intermediate boxing.
xa_air_h2l_emit_f64_to_str(Ins, Args, OrigArgs, Dsts, Facts, Attrs, Kmap, Kfix1, BConst, Src, St) ->
    A0 = al_nth(1, Args),
    Oa0 = case ((is_list(OrigArgs) andalso OrigArgs =/= []) andalso al_pairp(al_cdr(OrigArgs))) of
        true -> al_nth(1, OrigArgs);
        false -> A0
    end,
    Uv = xa_air_h2l_lookup_unboxed_f64(A0, St),
    Kf = case xa_air_h2l_op_is_kind_p(Oa0, Kmap, "f64") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_h2l_op_is_kind_p(A0, Kmap, "f64")
    end,
    case (not (Uv =:= nil orelse Uv =:= [])) of
        true -> xa_air_h2l_emit_facts(
            Dsts,
            "call.rt",
            [['imm-sym', "rt_f64_to_str_raw"], [var, Uv]],
            Facts,
            Attrs,
            St
        );
        false -> case al_truthy(Kf) of
            true -> Fr = xa_air_h2l_emit_fresh("f64", "l.load", [['imm-type', "f64"], A0, ['imm-i', 3]], St),
            xa_air_h2l_emit_facts(
                Dsts,
                "call.rt",
                [['imm-sym', "rt_f64_to_str_raw"], [var, al_car(Fr)]],
                Facts,
                Attrs,
                al_cdr(Fr)
            );
            false -> case al_truthy(Kfix1) of
                true -> Fr_1 = case (not (BConst =:= nil orelse BConst =:= [])) of
                    true -> xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", [['imm-i', al_cdr(BConst)]], St);
                    false ->
                        Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [A0], St),
                        Sr = xa_air_h2l_emit_fresh("i64", "l.sar", [[var, al_car(Wr)], ['imm-i', 3]], al_cdr(Wr)),
                        xa_air_h2l_emit_fresh("f64", "l.cvt.f64.i64", [[var, al_car(Sr)]], al_cdr(Sr))
                end,
                xa_air_h2l_emit_facts(
                    Dsts,
                    "call.rt",
                    [['imm-sym', "rt_f64_to_str_raw"], [var, al_car(Fr_1)]],
                    Facts,
                    Attrs,
                    al_cdr(Fr_1)
                );
                false -> xa_air_h2l_emit_inst(xa_air_mk_inst(Dsts, xa_air_inst_op(Ins), Args, Facts, Src, Attrs), St)
            end
        end
    end.

%% True when the H->L kind map proves variable `x-op` is an `f64` or a fixnum, the exact kinds a `h.check` of that kind
%% tests (its result is already substituted by its source): the same map licenses every consumer's unchecked fast path,
%% and an inlined `f64` helper's parameter guard on a typed-vector element read is the case AIR-H facts cannot see.
xa_air_h2l_check_known_p(Kind, XOp, Kmap) ->
    ((xa_air_v_op_tag(XOp) =:= var) andalso
        ((Kind =:= "f64") orelse (Kind =:= "fix")) andalso
        (xa_sb_get_val(xa_air_v_op_arg1(XOp), Kmap) =:= Kind)).

%% Dispatch one AIR-H instruction via O(1) flat-vector field reads; forward unchanged instructions verbatim.
xa_air_h2l_inst(Ins, Valtbl, Blocks, St) ->
    Isv = (is_tuple(Ins) andalso element(1, Ins) =:= al_vec),
    Dsts = case al_truthy(Isv) of
        true -> al_at(Ins, 1);
        false -> xa_air_inst_dsts(Ins)
    end,
    Op0 = case al_truthy(Isv) of
        true -> al_at(Ins, 2);
        false -> xa_air_inst_op(Ins)
    end,
    Op = case is_list(Op0) of
        true -> Op0;
        false -> al_str(Op0)
    end,
    Src = case al_truthy(Isv) of
        true -> al_at(Ins, 5);
        false -> xa_air_inst_src(Ins)
    end,
    C0st = al_at(St, 5),
    St0 = case (al_at(C0st, 3) =:= Src) of
        true -> St;
        false -> xa_air_h2l_st_set_src(St, Src)
    end,
    Vs = xa_air_h2l_st_vs(St0),
    Action = case (Vs =:= nil orelse Vs =:= []) of
        true -> nil;
        false -> xa_air_h2l_vs_action(Dsts, Vs)
    end,
    case (Action =:= skip) of
        true -> St0;
        false -> case (not (Action =:= nil orelse Action =:= [])) of
            true -> xa_air_h2l_emit_dst(
                al_car(al_car(Dsts)),
                "b1",
                "l.eq",
                [
                    ['imm-i', 0],
                    [
                        'imm-i',
                        case (Action =:= true) of
                            true -> 0;
                            false -> 1
                        end
                    ]
                ],
                nil,
                St0
            );
            false -> OrigArgs = case al_truthy(Isv) of
                true -> al_at(Ins, 3);
                false -> xa_air_inst_args(Ins)
            end,
            Subst = al_at(al_at(St0, 5), 2),
            Args = case ((OrigArgs =:= nil orelse OrigArgs =:= []) orelse (al_len(Subst) =:= 0)) of
                true -> OrigArgs;
                false -> xa_air_h2l_subst_scan(OrigArgs, OrigArgs, Subst)
            end,
            C0 = case (al_len(Op) > 0) of
                true -> al_at(Op, 0);
                false -> 0
            end,
            case ((C0 =:= 104) andalso (Op =:= "h.const")) of
                true -> St1 = xa_air_h2l_emit_inst(Ins, St0),
                case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-data')) of
                    true -> xa_air_h2l_f64_const_raw(Dsts, Args, St1);
                    false -> St1
                end;
                false -> case ((C0 =:= 99) andalso (Op =:= "call")) of
                    true -> A0 = case al_truthy(Isv) of
                        true -> al_at(Ins, 6);
                        false -> xa_air_inst_attrs(Ins)
                    end,
                    Gc = xa_air_h2l_getor_callee(Args, Dsts, A0, Valtbl, Blocks, St0),
                    case (not (Gc =:= nil orelse Gc =:= [])) of
                        true -> xa_air_h2l_lower_get_or(Gc, Dsts, Args, A0, St0);
                        false ->
                            A1 = case ((not (A0 =:= nil orelse A0 =:= [])) andalso (not al_null(xa_air_v_get_attr(A0, "bmask")))) of
                                true -> xa_air_h2l_drop_attr(A0, "bmask");
                                false -> A0
                            end,
                            xa_air_h2l_emit_inst(
                                case ((Args =:= OrigArgs) andalso (A1 =:= A0)) of
                                    true -> Ins;
                                    false ->
                                        xa_air_mk_inst(
                                            Dsts,
                                            Op0,
                                            Args,
                                            case al_truthy(Isv) of
                                                true -> al_at(Ins, 4);
                                                false -> xa_air_inst_facts(Ins)
                                            end,
                                            Src,
                                            A1
                                        )
                                end,
                                St0
                            )
                    end;
                    false -> case (((C0 =:= 108) andalso al_truthy(string_eq_at(Op, 0, "l."))) orelse
                        ((C0 =:= 99) andalso (Op =:= "call.clo"))) of
                        true -> xa_air_h2l_emit_inst(
                            case (Args =:= OrigArgs) of
                                true -> Ins;
                                false ->
                                    xa_air_mk_inst(
                                        Dsts,
                                        Op0,
                                        Args,
                                        case al_truthy(Isv) of
                                            true -> al_at(Ins, 4);
                                            false -> xa_air_inst_facts(Ins)
                                        end,
                                        Src,
                                        case al_truthy(Isv) of
                                            true -> al_at(Ins, 6);
                                            false -> xa_air_inst_attrs(Ins)
                                        end
                                    )
                            end,
                            St0
                        );
                        false -> xa_air_h2l_inst_h(
                            Ins,
                            Op0,
                            Op,
                            Dsts,
                            OrigArgs,
                            Args,
                            case al_truthy(Isv) of
                                true -> al_at(Ins, 4);
                                false -> xa_air_inst_facts(Ins)
                            end,
                            Src,
                            case al_truthy(Isv) of
                                true -> al_at(Ins, 6);
                                false -> xa_air_inst_attrs(Ins)
                            end,
                            Subst,
                            Valtbl,
                            Blocks,
                            St0
                        )
                    end
                end
            end
        end
    end.

%% After an `h.const` of an interned `f64` datum, materialize its raw IEEE-754 bits once with an `l.bitcast` of the
%% exact pattern (`-0.0` keeps its sign bit; a NaN keeps the load) and record them in `f64-unbox-map`: every inline f64
%% consumer the definition dominates uses that register instead of loading through the boxed constant, which DCE then
%% drops when nothing needs the box.
xa_air_h2l_f64_const_raw(Dsts, Args, St) ->
    A = case (is_list(Args) andalso Args =/= []) of
        true -> al_car(Args);
        false -> nil
    end,
    Fv = case ((xa_air_v_op_tag(A) =:= 'imm-data') andalso
        (is_list(Dsts) andalso Dsts =/= []) andalso
        al_null(al_cdr(Dsts))) of
        true -> xa_sb_get_val(("$f:" ++ al_str(xa_air_v_op_arg1(A))), xa_air_h2l_st_dkmap(St));
        false -> nil
    end,
    case ((not is_float(Fv)) orelse (not (Fv == Fv))) of
        true -> St;
        false ->
            R = xa_air_h2l_emit_fresh(
                "f64",
                "l.bitcast",
                [['imm-type', "f64"], ['imm-i', xa_be_a64_f64_to_bits(Fv)]],
                St
            ),
            xa_air_h2l_st_set_f64map(
                al_cdr(R),
                xa_sb_put(al_car(al_car(Dsts)), al_car(R), xa_air_h2l_st_f64map(al_cdr(R)))
            )
    end.

%% Lower simple H-ops before handing arithmetic and runtime specializations to the slow dispatch.
% local
xa_air_h2l_inst_h(Ins, Op0, Op, Dsts, OrigArgs, Args, Facts, Src, Attrs, Subst, Valtbl, Blocks, St0) ->
    case (Op =:= "h.refine") of
        true -> A0 = al_nth(0, Args),
        case ((xa_air_v_op_tag(A0) =:= var) andalso
            (is_list(Dsts) andalso Dsts =/= []) andalso
            al_null(xa_sb_get_val(al_car(al_car(Dsts)), Subst))) of
            true -> xa_air_h2l_emit_inst(
                case (Args =:= OrigArgs) of
                    true -> Ins;
                    false -> xa_air_mk_inst(Dsts, Op0, Args, Facts, Src, Attrs)
                end,
                St0
            );
            false -> case (xa_air_v_op_tag(A0) =:= var) of
                true -> St0;
                false -> D0ty = case (is_list(Dsts) andalso Dsts =/= []) of
                    true -> xa_air_v_dst_type(al_car(Dsts));
                    false -> nil
                end,
                Ty = case (D0ty =:= nil orelse D0ty =:= []) of
                    true -> "val";
                    false -> D0ty
                end,
                case (Ty =:= "i64") of
                    true -> xa_air_h2l_emit_facts(Dsts, "l.add", [A0, ['imm-i', 0]], Facts, Attrs, St0);
                    false -> xa_air_h2l_emit_facts(Dsts, "h.const", [A0], Facts, Attrs, St0)
                end
            end
        end;
        false -> case ((Op =:= "h.check") andalso
            al_truthy(xa_air_h2l_check_known_p(
                xa_air_v_op_arg1(al_nth(0, Args)),
                al_nth(1, Args),
                xa_air_h2l_st_kmap(St0)
            ))) of
            true -> St0;
            false -> case (Op =:= "h.check") of
                true -> Kind = xa_air_v_op_arg1(al_nth(0, Args)),
                XOp = al_nth(1, Args),
                IsVar = (xa_air_v_op_tag(XOp) =:= var),
                Imr = case al_truthy(IsVar) of
                    true -> al_cons(nil, St0);
                    false -> xa_air_h2l_emit_fresh("val", "h.const", [XOp], St0)
                end,
                ChkOp = case al_truthy(IsVar) of
                    true -> XOp;
                    false -> [var, al_car(Imr)]
                end,
                Ir = xa_air_h2l_emit_is(Kind, ChkOp, nil, al_cdr(Imr)),
                Cvar = al_car(Ir),
                Bro = xa_air_h2l_fresh_blk(al_cdr(Ir)),
                Oblk = al_car(Bro),
                I64P = (Kind =:= "fix"),
                Brt = case al_truthy(I64P) of
                    true -> xa_air_h2l_fresh_blk(al_cdr(Bro));
                    false -> xa_air_h2l_ensure_type_trap_blk("type", Src, al_cdr(Bro))
                end,
                Tblk = al_car(Brt),
                St1 = case al_truthy(I64P) of
                    true ->
                        _Th1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(Cvar, Oblk, nil, Tblk, nil, Src), al_cdr(Brt)),
                        _Th2 = xa_air_h2l_emit_trap_blk_val(Tblk, "i64", ChkOp, Src, _Th1),
                        xa_air_h2l_open_blk(Oblk, nil, nil, _Th2);
                    false ->
                        _Th1_1 = xa_air_h2l_close_blk(xa_air_h2l_br_term(Cvar, Oblk, nil, Tblk, nil, Src), al_cdr(Brt)),
                        _Th2_1 = xa_air_h2l_finish_local_trap_blk("type", Tblk, Src, _Th1_1),
                        xa_air_h2l_open_blk(Oblk, nil, nil, _Th2_1)
                end,
                case al_truthy(IsVar) of
                    true -> St1;
                    false -> xa_air_h2l_emit_facts(Dsts, "h.const", [XOp], Facts, Attrs, St1)
                end;
                false -> case (Op =:= "h.null?") of
                    true -> Dst = case (is_list(Dsts) andalso Dsts =/= []) of
                        true -> al_nth(0, al_car(Dsts));
                        false -> nil
                    end,
                    Wr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [al_nth(0, Args)], St0),
                    xa_air_h2l_emit_dst(Dst, "b1", "l.eq", [[var, al_car(Wr)], ['imm-i', 7]], Attrs, al_cdr(Wr));
                    false -> case ((Op =:= "h.eq") orelse (Op =:= "h.ne")) of
                        true -> Dst_1 = case (is_list(Dsts) andalso Dsts =/= []) of
                            true -> al_nth(0, al_car(Dsts));
                            false -> nil
                        end,
                        Lcmp = case (Op =:= "h.eq") of
                            true -> "l.eq";
                            false -> "l.ne"
                        end,
                        Ar = xa_air_h2l_emit_fresh("i64", "l.val.bits", [al_nth(0, Args)], St0),
                        Br = xa_air_h2l_emit_fresh("i64", "l.val.bits", [al_nth(1, Args)], al_cdr(Ar)),
                        xa_air_h2l_emit_dst(Dst_1, "b1", Lcmp, [[var, al_car(Ar)], [var, al_car(Br)]], Attrs, al_cdr(Br));
                        false -> case (Op =:= "h.is") of
                            true -> Dst_2 = case (is_list(Dsts) andalso Dsts =/= []) of
                                true -> al_nth(0, al_car(Dsts));
                                false -> nil
                            end,
                            Kind_1 = xa_air_v_op_arg1(al_nth(0, Args)),
                            XOp_1 = al_nth(1, Args),
                            al_cdr(xa_air_h2l_emit_is(Kind_1, XOp_1, Dst_2, St0));
                            false -> case (Op =:= "h.cons") of
                                true -> xa_air_h2l_emit_cons(
                                    al_nth(0, Args),
                                    al_nth(1, Args),
                                    case (is_list(Dsts) andalso Dsts =/= []) of
                                        true -> al_nth(0, al_car(Dsts));
                                        false -> nil
                                    end,
                                    Facts,
                                    Attrs,
                                    St0
                                );
                                false -> case (Op =:= "h.equal") of
                                    true -> Dst_3 = case (is_list(Dsts) andalso Dsts =/= []) of
                                        true -> al_nth(0, al_car(Dsts));
                                        false -> nil
                                    end,
                                    HasA0 = (is_list(Args) andalso Args =/= []),
                                    HasA1 = case al_truthy(HasA0) of true -> al_pairp(al_cdr(Args)); false -> nil end,
                                    Dkm = xa_air_h2l_st_dkmap(St0),
                                    Kb1 = case al_truthy(HasA1) of
                                        true -> xa_air_h2l_eqv_imm_bits(al_nth(1, Args), Valtbl, Blocks);
                                        false -> nil
                                    end,
                                    Kb0 = case ((Kb1 =:= nil orelse Kb1 =:= []) andalso al_truthy(HasA0)) of
                                        true -> xa_air_h2l_eqv_imm_bits(al_nth(0, Args), Valtbl, Blocks);
                                        false -> nil
                                    end,
                                    S1 = case al_truthy(HasA1) of
                                        true -> xa_air_h2l_short_str_const(al_nth(1, Args), Valtbl, Blocks, Dkm);
                                        false -> nil
                                    end,
                                    S0 = case ((S1 =:= nil orelse S1 =:= []) andalso al_truthy(HasA0)) of
                                        true -> xa_air_h2l_short_str_const(al_nth(0, Args), Valtbl, Blocks, Dkm);
                                        false -> nil
                                    end,
                                    case ((not (Kb1 =:= nil orelse Kb1 =:= [])) andalso
                                        al_truthy(HasA0) andalso
                                        (xa_air_v_op_tag(al_nth(0, Args)) =:= var)) of
                                        true -> Wr_1 = xa_air_h2l_emit_fresh("i64", "l.val.bits", [al_nth(0, Args)], St0),
                                        xa_air_h2l_emit_dst(Dst_3, "b1", "l.eq", [[var, al_car(Wr_1)], ['imm-i', Kb1]], Attrs, al_cdr(Wr_1));
                                        false -> case ((not (Kb0 =:= nil orelse Kb0 =:= [])) andalso
                                            al_truthy(HasA1) andalso
                                            (xa_air_v_op_tag(al_nth(1, Args)) =:= var)) of
                                            true -> Wr_2 = xa_air_h2l_emit_fresh("i64", "l.val.bits", [al_nth(1, Args)], St0),
                                            xa_air_h2l_emit_dst(Dst_3, "b1", "l.eq", [[var, al_car(Wr_2)], ['imm-i', Kb0]], Attrs, al_cdr(Wr_2));
                                            false -> case ((not (S1 =:= nil orelse S1 =:= [])) andalso
                                                al_truthy(HasA0) andalso
                                                (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                                                al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(0, Args), xa_air_h2l_st_kmap(St0), Valtbl, Blocks, "string"))) of
                                                true -> xa_air_h2l_emit_equal_str(al_nth(0, Args), S1, Dst_3, St0);
                                                false -> case ((not (S0 =:= nil orelse S0 =:= [])) andalso
                                                    al_truthy(HasA1) andalso
                                                    (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                                                    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(1, Args), xa_air_h2l_st_kmap(St0), Valtbl, Blocks, "string"))) of
                                                    true -> xa_air_h2l_emit_equal_str(al_nth(1, Args), S0, Dst_3, St0);
                                                    false -> Srr = xa_air_h2l_emit_fresh("val", "call.rt", al_cons(['imm-sym', "rt_b_equal"], Args), St0),
                                                    Swr = xa_air_h2l_emit_fresh("i64", "l.val.bits", [[var, al_car(Srr)]], al_cdr(Srr)),
                                                    xa_air_h2l_emit_dst(Dst_3, "b1", "l.ne", [[var, al_car(Swr)], ['imm-i', 7]], Attrs, al_cdr(Swr))
                                                end
                                            end
                                        end
                                    end;
                                    false -> case ((Op =:= "h.car") orelse (Op =:= "h.cdr")) of
                                        true -> xa_air_h2l_lower_car_cdr(Op, Dsts, OrigArgs, Args, Attrs, Valtbl, Blocks, St0);
                                        false -> case ((Op =:= "h.vec.new") andalso (xa_list_len(Args) =< 12)) of
                                            true -> xa_air_h2l_emit_vec_new(
                                                Args,
                                                case (is_list(Dsts) andalso Dsts =/= []) of
                                                    true -> al_nth(0, al_car(Dsts));
                                                    false -> nil
                                                end,
                                                Facts,
                                                Attrs,
                                                St0
                                            );
                                            false -> xa_air_h2l_inst_slow(Ins, Op, Dsts, OrigArgs, Args, Facts, Src, Attrs, Valtbl, Blocks, St0)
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

%% Check the kind attribute and the operand's aliases before looking up its defining AIR instruction.
xa_air_h2l_arg_fix_p(J, Ak, OrigArgs, Args, Kmap, Valtbl, Blocks) ->
    case (Ak =:= "fix") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_h2l_op_is_kind_p(al_nth(J, OrigArgs), Kmap, "fix") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    begin
                        A = al_nth(J, Args),
                        case xa_air_h2l_op_is_kind_p(A, Kmap, "fix") of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                xa_air_h2l_op_known_fix_p(A, Valtbl, Blocks)
                        end
                    end
            end
    end.

%% Choose the vector length fast path from known allocation, kind, or a published header.
% local
xa_air_h2l_lower_vec_len_op(OrigArgs, Args, Valtbl, St0, Kmap, Dst, HasA0, Ak0) ->
    Kvn = case xa_air_h2l_known_vec_new_p(al_nth(0, Args), Valtbl) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_h2l_vs_plain_p(Dst, St0)
    end,
    Kv = case Kvn of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            case (Ak0 =:= "vec") of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    case case (is_list(OrigArgs) andalso OrigArgs =/= []) of
                        true ->
                            xa_air_h2l_op_is_kind_p(al_nth(0, OrigArgs), Kmap, "vec");
                        false -> nil
                    end of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            case case al_truthy(HasA0) of
                                true ->
                                    xa_air_h2l_op_is_kind_p(al_nth(0, Args), Kmap, "vec");
                                false -> nil
                            end of
                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                _ ->
                                    case al_truthy(HasA0) of
                                        true ->
                                            (not al_null(xa_air_h2l_vs_hdr_get(al_nth(0, Args), St0)));
                                        false -> nil
                                    end
                            end
                    end
            end
    end,
    xa_air_h2l_emit_vec_len(al_nth(0, Args), Dst, Kvn, Kv, St0).

%% Resolve the vector and index facts, including normalized negative constant indices.
% local
xa_air_h2l_lower_vec_ref_op(OrigArgs, Args, Valtbl, Blocks, St0, Kmap, Dst, HasA0, Ak0, Ak1) ->
    IsI64 = (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "i64"),
    BConst = case al_truthy(IsI64) of
        true -> nil;
        false -> xa_air_h2l_const_fixnum(al_nth(1, Args), Valtbl, Blocks)
    end,
    Kfix1 = case (not (BConst =:= nil orelse BConst =:= [])) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_h2l_arg_fix_p(1, Ak1, OrigArgs, Args, Kmap, Valtbl, Blocks)
    end,
    Cvi = xa_air_h2l_const_vec_info(al_nth(0, Args), Valtbl, Blocks, St0),
    Kvn = case (not (Cvi =:= nil orelse Cvi =:= [])) of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            case xa_air_h2l_known_vec_new_p(al_nth(0, Args), Valtbl) of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    xa_air_h2l_vs_plain_p(Dst, St0)
            end
    end,
    Kv = case Kvn of
        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
        _ ->
            case (Ak0 =:= "vec") of
                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                _ ->
                    case case (is_list(OrigArgs) andalso OrigArgs =/= []) of
                        true ->
                            xa_air_h2l_op_is_kind_p(al_nth(0, OrigArgs), Kmap, "vec");
                        false -> nil
                    end of
                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                        _ ->
                            case case al_truthy(HasA0) of
                                true ->
                                    xa_air_h2l_op_is_kind_p(al_nth(0, Args), Kmap, "vec");
                                false -> nil
                            end of
                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                _ ->
                                    case al_truthy(HasA0) of
                                        true ->
                                            (not al_null(xa_air_h2l_vs_hdr_get(al_nth(0, Args), St0)));
                                        false -> nil
                                    end
                            end
                    end
            end
    end,
    Ck0 = xa_air_h2l_const_nonneg_idx(al_nth(1, Args), IsI64, BConst, 268435454),
    Ck = case (Ck0 =:= nil orelse Ck0 =:= []) of
        true -> xa_air_h2l_vs_negk(Dst, St0);
        false -> Ck0
    end,
    Nn = xa_air_h2l_idx_nonneg_p(al_nth(1, Args), Ck, Valtbl),
    CviInb = case (not (Cvi =:= nil orelse Cvi =:= [])) of
        true ->
            case ((not (Ck =:= nil orelse Ck =:= [])) andalso (Ck < al_car(Cvi))) of
                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                _ ->
                    case al_truthy(xa_air_h2l_str_byte_idx_p(al_nth(1, Args), Valtbl)) of
                        true ->
                            (al_car(Cvi) >= 256);
                        false -> nil
                    end
            end;
        false -> nil
    end,
    CviFix = case (not (Cvi =:= nil orelse Cvi =:= [])) of true -> al_cdr(Cvi); false -> nil end,
    xa_air_h2l_emit_vec_ref(
        al_nth(0, Args),
        al_nth(1, Args),
        IsI64,
        Kfix1,
        Nn,
        Kvn,
        Kv,
        Ck,
        CviInb,
        CviFix,
        Dst,
        St0
    ).

%% Use a known string kind to omit the redundant length guard.
% local
xa_air_h2l_lower_str_len_op(OrigArgs, Args, St0, Kmap, Dst, HasA0, Ak0) ->
    Ks = case (Ak0 =:= "string") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case (is_list(OrigArgs) andalso OrigArgs =/= []) of
                true ->
                    xa_air_h2l_op_is_kind_p(al_nth(0, OrigArgs), Kmap, "string");
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case al_truthy(HasA0) of
                        true ->
                            xa_air_h2l_op_is_kind_p(al_nth(0, Args), Kmap, "string");
                        false -> nil
                    end
            end
    end,
    xa_air_h2l_emit_str_len(al_nth(0, Args), Dst, Ks, St0).

%% Resolve string and byte-index facts before emitting the guarded byte load.
% local
xa_air_h2l_lower_str_byte_op(OrigArgs, Args, Valtbl, Blocks, St0, Kmap, Dst, HasA0, Ak0, Ak1) ->
    Ks = case (Ak0 =:= "string") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case (is_list(OrigArgs) andalso OrigArgs =/= []) of
                true ->
                    xa_air_h2l_op_is_kind_p(al_nth(0, OrigArgs), Kmap, "string");
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case al_truthy(HasA0) of
                        true ->
                            xa_air_h2l_op_is_kind_p(al_nth(0, Args), Kmap, "string");
                        false -> nil
                    end
            end
    end,
    IsI64 = (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "i64"),
    BConst = case al_truthy(IsI64) of
        true -> nil;
        false -> xa_air_h2l_const_fixnum(al_nth(1, Args), Valtbl, Blocks)
    end,
    Kfix1 = case (not (BConst =:= nil orelse BConst =:= [])) of
        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
        _ ->
            xa_air_h2l_arg_fix_p(1, Ak1, OrigArgs, Args, Kmap, Valtbl, Blocks)
    end,
    Ck = xa_air_h2l_const_nonneg_idx(al_nth(1, Args), IsI64, BConst, 2147483600),
    xa_air_h2l_emit_str_byte(al_nth(0, Args), al_nth(1, Args), IsI64, Ks, Kfix1, Ck, Dst, St0).

%% Dispatch `h.map.get` to its specialized 1-level inline HAMT fast path (`-O2` non-compact: symbol, fixnum,
%% short-string, or dynamic; `-O1`/`--wasm-compact`: symbol-only inline, delegating other keys to `rt_b_map_get_raw`).
% local
xa_air_h2l_lower_map_get_op(OrigArgs, Args, Valtbl, Blocks, St0, Kmap, Dst, HasA1, Ak1) ->
    A1 = case al_truthy(HasA1) of
        true -> al_nth(1, Args);
        false -> nil
    end,
    Oa1 = case ((is_list(OrigArgs) andalso OrigArgs =/= []) andalso al_pairp(al_cdr(OrigArgs))) of
        true -> al_nth(1, OrigArgs);
        false -> nil
    end,
    O2P = xa_air_h2l_st_o2_p(St0),
    Ksym = case (Ak1 =:= "symbol") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Ak1 =:= "sym") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case case (not (Oa1 =:= nil orelse Oa1 =:= [])) of
                        true ->
                            case xa_air_h2l_op_is_kind_p(Oa1, Kmap, "symbol") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    xa_air_h2l_op_is_kind_p(Oa1, Kmap, "sym")
                            end;
                        false -> nil
                    end of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            case al_truthy(HasA1) of
                                true ->
                                    case xa_air_h2l_op_is_kind_p(A1, Kmap, "symbol") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            xa_air_h2l_op_is_kind_p(A1, Kmap, "sym")
                                    end;
                                false -> nil
                            end
                    end
            end
    end,
    Kfix = case al_truthy(O2P) of
        true ->
            case (not al_truthy(Ksym)) of
                true ->
                    case al_truthy(HasA1) of
                        true ->
                            case (Ak1 =:= "fix") of
                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                _ ->
                                    case (not al_null(xa_air_h2l_const_fixnum(A1, Valtbl, Blocks))) of
                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                        _ ->
                                            xa_air_h2l_arg_fix_p(1, Ak1, OrigArgs, Args, Kmap, Valtbl, Blocks)
                                    end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Kstr = case al_truthy(O2P) of
        true ->
            case (not al_truthy(Ksym)) of
                true ->
                    case (not al_truthy(Kfix)) of
                        true ->
                            case al_truthy(HasA1) of
                                true ->
                                    case (Ak1 =:= "string") of
                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                        _ ->
                                            case (Ak1 =:= "str") of
                                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                _ ->
                                                    case case (not (Oa1 =:= nil orelse Oa1 =:= [])) of
                                                        true ->
                                                            case xa_air_h2l_op_is_kind_p(Oa1, Kmap, "string") of
                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                _ ->
                                                                    xa_air_h2l_op_is_kind_p(Oa1, Kmap, "str")
                                                            end;
                                                        false -> nil
                                                    end of
                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                        _ ->
                                                            case xa_air_h2l_op_is_kind_p(A1, Kmap, "string") of
                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                _ ->
                                                                    xa_air_h2l_op_is_kind_p(A1, Kmap, "str")
                                                            end
                                                    end
                                            end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    MayId = case al_truthy(O2P) of
        true ->
            case (not al_truthy(HasA1)) of
                AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                _ ->
                    case xa_air_h2l_op_may_be_kind_p(A1, Kmap, Valtbl, Blocks, "symbol") of
                        AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                        _ ->
                            xa_air_h2l_op_may_be_kind_p(A1, Kmap, Valtbl, Blocks, "fix")
                    end
            end;
        false -> nil
    end,
    case al_truthy(Ksym) of
        true -> xa_air_h2l_emit_map_get(al_nth(0, Args), A1, true, Dst, St0);
        false -> case al_truthy(Kfix) of
            true -> xa_air_h2l_emit_map_get_fix(al_nth(0, Args), A1, Dst, St0);
            false -> case al_truthy(Kstr) of
                true -> xa_air_h2l_emit_map_get_str(al_nth(0, Args), A1, Dst, St0);
                false -> case al_truthy(MayId) of
                    true -> xa_air_h2l_emit_map_get(al_nth(0, Args), A1, nil, Dst, St0);
                    false -> xa_air_h2l_emit_map_get_raw(al_nth(0, Args), A1, Dst, St0)
                end
            end
        end
    end.

%% Resolve the map receiver and symbol key facts of a runtime `has` call and lower it inline.
% local
xa_air_h2l_lower_map_has_op(OrigArgs, Args, St0, Kmap, Dst, Ak1, Ak2) ->
    Oa = case ((is_list(OrigArgs) andalso OrigArgs =/= []) andalso (xa_list_len(OrigArgs) =:= 3)) of
        true -> OrigArgs;
        false -> Args
    end,
    Km = case (Ak1 =:= "map") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_h2l_op_is_kind_p(al_nth(1, Oa), Kmap, "map") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_air_h2l_op_is_kind_p(al_nth(1, Args), Kmap, "map")
            end
    end,
    Ks = case (Ak2 =:= "symbol") of
        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
        _ ->
            case (Ak2 =:= "sym") of
                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                _ ->
                    case xa_air_h2l_op_is_kind_p(al_nth(2, Oa), Kmap, "symbol") of
                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                        _ ->
                            case xa_air_h2l_op_is_kind_p(al_nth(2, Oa), Kmap, "sym") of
                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                _ ->
                                    case xa_air_h2l_op_is_kind_p(al_nth(2, Args), Kmap, "symbol") of
                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                        _ ->
                                            xa_air_h2l_op_is_kind_p(al_nth(2, Args), Kmap, "sym")
                                    end
                            end
                    end
            end
    end,
    xa_air_h2l_emit_map_has(al_nth(1, Args), al_nth(2, Args), Km, Ks, Dst, St0).

%% Reuse the raw f64 SSA value when it is a variable, otherwise call the boxer.
% local
xa_air_h2l_lower_f64_box_op(Dsts, Args, Facts, Attrs, St0, Dst) ->
    Fv = case (xa_air_v_op_tag(al_nth(0, Args)) =:= var) of
        true -> xa_air_v_op_arg1(al_nth(0, Args));
        false -> nil
    end,
    case (Fv =:= nil orelse Fv =:= []) of
        true -> xa_air_h2l_emit_facts(Dsts, "call.rt", al_cons(['imm-sym', "rt_f64_box"], Args), Facts, Attrs, St0);
        false -> al_cdr(xa_air_h2l_box_f64_to(Fv, Dst, Facts, Attrs, St0))
    end.

%% Pass the proven f64 kind to the unbox emitter when a redundant check can be skipped.
% local
xa_air_h2l_lower_f64_unbox_op(OrigArgs, Args, St0, Kmap, Dst, HasA0, Ak0) ->
    Kf = case (Ak0 =:= "f64") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case (is_list(OrigArgs) andalso OrigArgs =/= []) of
                true ->
                    xa_air_h2l_op_is_kind_p(al_nth(0, OrigArgs), Kmap, "f64");
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case al_truthy(HasA0) of
                        true ->
                            xa_air_h2l_op_is_kind_p(al_nth(0, Args), Kmap, "f64");
                        false -> nil
                    end
            end
    end,
    xa_air_h2l_emit_f64_unbox(al_nth(0, Args), Kf, Dst, St0).

%% Resolve an exact typed vector kind and lower its runtime length call.
% local
xa_air_h2l_lower_rt_tvec_len(OrigArgs, Args, St0, Kmap, Dst, Ak1, Cname) ->
    Kd = xa_air_h2l_tvec_len_kind(Cname),
    xa_air_h2l_emit_tvec_len(
        al_nth(1, Args),
        xa_air_h2l_tlen_subtag(Kd),
        xa_air_h2l_arg_kind_p(1, Ak1, OrigArgs, Args, Kmap, Kd),
        Cname,
        Dst,
        St0
    ).

%% Use kind, index, and bounds facts to lower a runtime typed vector read.
% local
xa_air_h2l_lower_rt_tvec_ref(OrigArgs, Args, Facts, Attrs, Valtbl, Blocks, St0, Kmap, Dst, Ak1, Ak2, Cname, Tvk, Tvk0) ->
    A1 = al_nth(2, Args),
    C2 = xa_air_h2l_const_fixnum(A1, Valtbl, Blocks),
    Kf2 = case (Ak2 =:= "fix") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not (C2 =:= nil orelse C2 =:= [])) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_air_h2l_op_is_kind_p(A1, Kmap, "fix") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xa_air_h2l_op_known_fix_p(A1, Valtbl, Blocks)
                    end
            end
    end,
    Ck1 = xa_air_h2l_const_nonneg_idx(A1, nil, C2, 268435454),
    Ck = case (Ck1 =:= nil orelse Ck1 =:= []) of
        true -> xa_air_h2l_vs_negk(Dst, St0);
        false -> Ck1
    end,
    Known = case (Cname =:= "rt_b_at") of
        true -> (not (Tvk0 =:= nil orelse Tvk0 =:= []));
        false -> xa_air_h2l_arg_kind_p(1, Ak1, OrigArgs, Args, Kmap, xa_air_h2l_tvec_kind_str(Tvk))
    end,
    Vinb = xa_air_h2l_vs_inb_p(Dst, St0),
    Inb = case (not (Ck =:= nil orelse Ck =:= [])) of
        true -> Vinb;
        false -> case al_truthy(Vinb) of
            true -> var;
            false -> nil
        end
    end,
    xa_air_h2l_emit_tvec_ref(
        Tvk,
        Cname,
        al_nth(1, Args),
        A1,
        Known,
        Ck,
        Kf2,
        Inb,
        Dst,
        Facts,
        Attrs,
        St0
    ).

%% Dispatch polymorphic len using known string, vector, or typed-vector facts.
% local
xa_air_h2l_lower_rt_len(Ins, Dsts, OrigArgs, Args, Facts, Src, Attrs, Valtbl, St0, Kmap, Dst, Ak1, Cname) ->
    A0 = al_nth(1, Args),
    Oa0 = case ((is_list(OrigArgs) andalso OrigArgs =/= []) andalso al_pairp(al_cdr(OrigArgs))) of
        true -> al_nth(1, OrigArgs);
        false -> A0
    end,
    Ks = case (Ak1 =:= "string") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_h2l_op_is_kind_p(Oa0, Kmap, "string") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_air_h2l_op_is_kind_p(Oa0, Kmap, "str") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_air_h2l_op_is_kind_p(A0, Kmap, "string") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xa_air_h2l_op_is_kind_p(A0, Kmap, "str")
                            end
                    end
            end
    end,
    Kvn = case xa_air_h2l_known_vec_new_p(A0, Valtbl) of
        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
        _ ->
            xa_air_h2l_vs_plain_p(Dst, St0)
    end,
    Kv = case Kvn of
        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
        _ ->
            case (Ak1 =:= "vec") of
                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                _ ->
                    case xa_air_h2l_op_is_kind_p(Oa0, Kmap, "vec") of
                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                        _ ->
                            case xa_air_h2l_op_is_kind_p(A0, Kmap, "vec") of
                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                _ ->
                                    (not al_null(xa_air_h2l_vs_hdr_get(A0, St0)))
                            end
                    end
            end
    end,
    Tl = xa_air_h2l_arg_tlen_kind(1, Ak1, OrigArgs, Args, Kmap),
    case al_truthy(Ks) of
        true -> xa_air_h2l_emit_str_len(A0, Dst, true, St0);
        false -> case al_truthy(Kv) of
            true -> xa_air_h2l_emit_vec_len(A0, Dst, Kvn, true, St0);
            false -> case ((not (Tl =:= nil orelse Tl =:= [])) andalso (not (Dst =:= nil orelse Dst =:= []))) of
                true -> xa_air_h2l_emit_tvec_len(A0, xa_air_h2l_tlen_subtag(Tl), true, Cname, Dst, St0);
                false -> xa_air_h2l_emit_inst(xa_air_mk_inst(Dsts, xa_air_inst_op(Ins), Args, Facts, Src, Attrs), St0)
            end
        end
    end.

%% Dispatch polymorphic at to the best known string or vector path, or keep the call.
% local
xa_air_h2l_lower_rt_at(Ins, Dsts, OrigArgs, Args, Facts, Src, Attrs, Valtbl, Blocks, St0, Kmap, Dst, Ak1, Ak2) ->
    A0 = al_nth(1, Args),
    A1 = al_nth(2, Args),
    Oa0 = case ((is_list(OrigArgs) andalso OrigArgs =/= []) andalso al_pairp(al_cdr(OrigArgs))) of
        true -> al_nth(1, OrigArgs);
        false -> A0
    end,
    Ks = case (Ak1 =:= "string") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_h2l_op_is_kind_p(Oa0, Kmap, "string") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_air_h2l_op_is_kind_p(Oa0, Kmap, "str") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_air_h2l_op_is_kind_p(A0, Kmap, "string") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xa_air_h2l_op_is_kind_p(A0, Kmap, "str")
                            end
                    end
            end
    end,
    Kvn = case xa_air_h2l_known_vec_new_p(A0, Valtbl) of
        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
        _ ->
            xa_air_h2l_vs_plain_p(Dst, St0)
    end,
    Kv = case Kvn of
        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
        _ ->
            case (Ak1 =:= "vec") of
                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                _ ->
                    case xa_air_h2l_op_is_kind_p(Oa0, Kmap, "vec") of
                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                        _ ->
                            case xa_air_h2l_op_is_kind_p(A0, Kmap, "vec") of
                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                _ ->
                                    (not al_null(xa_air_h2l_vs_hdr_get(A0, St0)))
                            end
                    end
            end
    end,
    C2 = xa_air_h2l_const_fixnum(A1, Valtbl, Blocks),
    Kf2 = case (Ak2 =:= "fix") of
        AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
        _ ->
            case (not (C2 =:= nil orelse C2 =:= [])) of
                AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                _ ->
                    case xa_air_h2l_op_is_kind_p(A1, Kmap, "fix") of
                        AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                        _ ->
                            xa_air_h2l_op_known_fix_p(A1, Valtbl, Blocks)
                    end
            end
    end,
    Ck = xa_air_h2l_const_nonneg_idx(A1, nil, C2, 268435454),
    case al_truthy(Ks) of
        true -> xa_air_h2l_emit_str_byte(A0, A1, nil, true, Kf2, Ck, Dst, St0);
        false -> case al_truthy(Kv) of
            true -> Cvi = xa_air_h2l_const_vec_info(A0, Valtbl, Blocks, St0),
            Kvn1 = case Kvn of
                AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                _ ->
                    (not (Cvi =:= nil orelse Cvi =:= []))
            end,
            CviInb = case (not (Cvi =:= nil orelse Cvi =:= [])) of
                true ->
                    case ((not (Ck =:= nil orelse Ck =:= [])) andalso (Ck < al_car(Cvi))) of
                        AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                        _ ->
                            case al_truthy(xa_air_h2l_str_byte_idx_p(A1, Valtbl)) of
                                true ->
                                    (al_car(Cvi) >= 256);
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            CviFix = case (not (Cvi =:= nil orelse Cvi =:= [])) of true -> al_cdr(Cvi); false -> nil end,
            xa_air_h2l_emit_vec_ref(
                A0,
                A1,
                nil,
                Kf2,
                xa_air_h2l_idx_nonneg_p(A1, Ck, Valtbl),
                Kvn1,
                true,
                Ck,
                CviInb,
                CviFix,
                Dst,
                St0
            );
            false -> case ((xa_air_v_op_tag(A0) =:= var) andalso
                (xa_air_v_op_tag(A1) =:= var) andalso
                (not (Dst =:= nil orelse Dst =:= [])) andalso
                al_truthy(xa_air_h2l_op_may_be_kind_p(A0, Kmap, Valtbl, Blocks, "vec"))) of
                true -> xa_air_h2l_emit_at_fast(A0, A1, Ck, Kf2, Dst, St0);
                false -> xa_air_h2l_emit_inst(xa_air_mk_inst(Dsts, xa_air_inst_op(Ins), Args, Facts, Src, Attrs), St0)
            end
        end
    end.

%% Skip integer validation for the buffer mutation when the byte is a known fixnum, and the builder guards when a
%% dominating fact proves the builder.
% local
xa_air_h2l_lower_rt_push_byte(OrigArgs, Args, Valtbl, Blocks, St0, Kmap, Dst, Ak1, Ak2) ->
    BOp = al_nth(2, Args),
    Kf = case (Ak2 =:= "fix") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_h2l_op_is_kind_p(BOp, Kmap, "fix") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_air_h2l_op_known_fix_p(BOp, Valtbl, Blocks)
            end
    end,
    xa_air_h2l_emit_strbuf_push_byte(
        Args,
        Kf,
        xa_air_h2l_arg_kind_p(1, Ak1, OrigArgs, Args, Kmap, "strbuf"),
        Dst,
        St0
    ).

%% Resolve string and fixnum kind facts before entering the inline whitespace scan.
% local
xa_air_h2l_lower_rt_skip_ws(OrigArgs, Args, Valtbl, Blocks, St0, Kmap, Dst, Ak1, Ak2) ->
    A0 = al_nth(1, Args),
    A1 = al_nth(2, Args),
    Oa0 = case ((is_list(OrigArgs) andalso OrigArgs =/= []) andalso al_pairp(al_cdr(OrigArgs))) of
        true -> al_nth(1, OrigArgs);
        false -> A0
    end,
    Oa1 = case ((is_list(OrigArgs) andalso OrigArgs =/= []) andalso
        al_pairp(al_cdr(OrigArgs)) andalso
        al_pairp(al_cdr(al_cdr(OrigArgs)))) of
        true -> al_nth(2, OrigArgs);
        false -> A1
    end,
    Ks = case (Ak1 =:= "string") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_h2l_op_is_kind_p(Oa0, Kmap, "string") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_air_h2l_op_is_kind_p(Oa0, Kmap, "str") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_air_h2l_op_is_kind_p(A0, Kmap, "string") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xa_air_h2l_op_is_kind_p(A0, Kmap, "str")
                            end
                    end
            end
    end,
    Kf = case (Ak2 =:= "fix") of
        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
        _ ->
            case xa_air_h2l_op_is_kind_p(Oa1, Kmap, "fix") of
                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                _ ->
                    case xa_air_h2l_op_is_kind_p(A1, Kmap, "fix") of
                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                        _ ->
                            xa_air_h2l_op_known_fix_p(A1, Valtbl, Blocks)
                    end
            end
    end,
    xa_air_h2l_emit_skip_ws(A0, A1, Ks, Kf, Dst, St0).

%% Unbox an explicit FP operation's operand, retaining the checked runtime conversion for unknown numeric values.
% local
xa_air_h2l_fpx_arg(Op, Single, Orig, Kmap, St) ->
    Known = case xa_air_h2l_op_is_kind_p(Op, Kmap, "f64") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_h2l_op_is_kind_p(Orig, Kmap, "f64") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (not al_null(xa_air_h2l_lookup_unboxed_f64(Op, St)))
            end
    end,
    Raw = case al_truthy(Known) of
        true -> xa_air_h2l_unbox_f64_chk(Op, true, nil, xa_air_h2l_st_src(St), St);
        false -> xa_air_h2l_emit_fresh("f64", "call.rt", [['imm-sym', "rt_f64_unbox"], Op], St)
    end,
    case al_truthy(Single) of
        true -> xa_air_h2l_emit_fresh("f32", "l.cvt.f32.f64", [[var, al_car(Raw)]], al_cdr(Raw));
        false -> Raw
    end.

%% Emit one explicitly fused operation; binary32 rounds operands first and widens only the result for boxing.
% local
xa_air_h2l_fpx_fma(Single, Args, Orig, Kmap, Dst, Facts, Attrs, St) ->
    A = xa_air_h2l_fpx_arg(al_nth(1, Args), Single, al_nth(1, Orig), Kmap, St),
    B = xa_air_h2l_fpx_arg(al_nth(2, Args), Single, al_nth(2, Orig), Kmap, al_cdr(A)),
    C = xa_air_h2l_fpx_arg(al_nth(3, Args), Single, al_nth(3, Orig), Kmap, al_cdr(B)),
    F = xa_air_h2l_emit_fresh(
        case al_truthy(Single) of
            true -> "f32";
            false -> "f64"
        end,
        "l.fma",
        [[var, al_car(A)], [var, al_car(B)], [var, al_car(C)]],
        al_cdr(C)
    ),
    R = case al_truthy(Single) of
        true -> xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", [[var, al_car(F)]], al_cdr(F));
        false -> F
    end,
    al_cdr(xa_air_h2l_box_f64_to(al_car(R), Dst, Facts, Attrs, al_cdr(R))).

%% Convert a checked integer's low 16 bits and box the widened result without intervening arithmetic.
% local
xa_air_h2l_fpx_widen(Op, Known, Dst, Facts, Attrs, St) ->
    W = case al_truthy(Known) of
        true -> xa_air_h2l_emit_fresh("i64", "l.val.bits", [Op], St);
        false -> xa_air_h2l_emit_fresh("i64", "call.rt", [['imm-sym', "rt_val_to_i64"], Op], St)
    end,
    I = case al_truthy(Known) of
        true -> xa_air_h2l_emit_fresh("i64", "l.sar", [[var, al_car(W)], ['imm-i', 3]], al_cdr(W));
        false -> W
    end,
    F = xa_air_h2l_emit_fresh("f32", "l.f16.widen", [[var, al_car(I)]], al_cdr(I)),
    R = xa_air_h2l_emit_fresh("f64", "l.cvt.f64.f32", [[var, al_car(F)]], al_cdr(F)),
    al_cdr(xa_air_h2l_box_f64_to(al_car(R), Dst, Facts, Attrs, al_cdr(R))).

%% The narrowed unsigned 16-bit pattern always fits in a fixnum, so no integer allocation is needed.
% local
xa_air_h2l_fpx_narrow(Op, Orig, Kmap, Dst, St) ->
    F = xa_air_h2l_fpx_arg(Op, true, Orig, Kmap, St),
    H = xa_air_h2l_emit_fresh("i64", "l.f16.narrow", [[var, al_car(F)]], al_cdr(F)),
    W = xa_air_h2l_emit_fresh("i64", "l.shl", [[var, al_car(H)], ['imm-i', 3]], al_cdr(H)),
    xa_air_h2l_emit_dst(Dst, "val", "l.fix.word", [[var, al_car(W)]], [["tag0", true]], al_cdr(W)).

%% Specialize numeric runtime calls when operand facts justify a fast path.
%% Otherwise preserve the original call with its rewritten operands.
% local
xa_air_h2l_lower_rt_number(Ins, Dsts, OrigArgs, Args, Facts, Src, Attrs, Valtbl, Blocks, St0, Kmap, Dst, Ak1, Cname, Blop, Cpred) ->
    case (al_truthy(Dst) andalso
        ((Cname =:= "rt_b_f64_fma") orelse (Cname =:= "rt_b_f32_fma")) andalso
        (xa_list_len(Args) =:= 4)) of
        true -> xa_air_h2l_fpx_fma((Cname =:= "rt_b_f32_fma"), Args, OrigArgs, Kmap, Dst, Facts, Attrs, St0);
        false -> case (al_truthy(Dst) andalso (Cname =:= "rt_b_f16_bits_to_f32") andalso (xa_list_len(Args) =:= 2)) of
            true -> xa_air_h2l_fpx_widen(
                al_nth(1, Args),
                xa_air_h2l_arg_fix_p(1, Ak1, OrigArgs, Args, Kmap, Valtbl, Blocks),
                Dst,
                Facts,
                Attrs,
                St0
            );
            false -> case (al_truthy(Dst) andalso (Cname =:= "rt_b_f32_to_f16_bits") andalso (xa_list_len(Args) =:= 2)) of
                true -> xa_air_h2l_fpx_narrow(al_nth(1, Args), al_nth(1, OrigArgs), Kmap, Dst, St0);
                false -> case (al_truthy(xa_air_h2l_f2i_p(Cname, Args, Valtbl, Dst)) andalso
                    ((Cname =:= "rt_b_f64_to_int") orelse
                        (not al_null(xa_air_h2l_lookup_unboxed_f64(al_nth(1, Args), St0))) orelse
                        al_truthy(xa_air_h2l_arg_kind_p(1, Ak1, OrigArgs, Args, Kmap, "f64")))) of
                    true -> xa_air_h2l_emit_f64_to_int(
                        Cname,
                        al_nth(1, Args),
                        xa_air_h2l_arg_kind_p(1, Ak1, OrigArgs, Args, Kmap, "f64"),
                        Dst,
                        St0
                    );
                    false -> case (((Cname =:= "rt_b_f64") orelse (Cname =:= "rt_b_f64_i64")) andalso
                        (xa_list_len(Args) =:= 2) andalso
                        (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val")) of
                        true -> BConst = xa_air_h2l_const_fixnum(al_nth(1, Args), Valtbl, Blocks),
                        Kfix1 = case (not (BConst =:= nil orelse BConst =:= [])) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_air_h2l_arg_fix_p(1, Ak1, OrigArgs, Args, Kmap, Valtbl, Blocks)
                        end,
                        Uvf = xa_air_h2l_lookup_unboxed_f64(al_nth(1, Args), St0),
                        Kf64 = case (not (Uvf =:= nil orelse Uvf =:= [])) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                xa_air_h2l_arg_kind_p(1, Ak1, OrigArgs, Args, Kmap, "f64")
                        end,
                        NonStr = ((not al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(1, OrigArgs), Kmap, Valtbl, Blocks, "string"))) orelse
                            (not al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(1, Args), Kmap, Valtbl, Blocks, "string")))),
                        NumP = case (Cname =:= "rt_b_f64_i64") of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                case NonStr of
                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                    _ ->
                                        case xa_air_h2l_op_is_num_p(al_nth(1, OrigArgs), Valtbl, Blocks, Kmap, 3) of
                                            AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                            _ ->
                                                xa_air_h2l_op_is_num_p(al_nth(1, Args), Valtbl, Blocks, Kmap, 3)
                                        end
                                end
                        end,
                        case al_truthy(Kfix1) of
                            true -> xa_air_h2l_emit_f64_from_fix(al_nth(1, Args), BConst, Dst, Facts, Attrs, St0);
                            false -> case al_truthy(Kf64) of
                                true -> A1 = al_nth(1, Args),
                                ElideD = case (not (Dst =:= nil orelse Dst =:= [])) of
                                    true ->
                                        xa_sb_has_p(Dst, xa_air_h2l_st_elidebox(St0));
                                    false -> nil
                                end,
                                IsVar = (xa_air_v_op_tag(A1) =:= var),
                                ElideS = case al_truthy(IsVar) of
                                    true ->
                                        xa_sb_has_p(xa_air_v_op_arg1(A1), xa_air_h2l_st_elidebox(St0));
                                    false -> nil
                                end,
                                case (Dst =:= nil orelse Dst =:= []) of
                                    true -> St0;
                                    false -> case (al_truthy(IsVar) andalso (not al_truthy(ElideD)) andalso (not al_truthy(ElideS))) of
                                        true -> Brj = xa_air_h2l_fresh_blk(St0),
                                        Jblk = al_car(Brj),
                                        St1 = xa_air_h2l_close_blk(xa_air_h2l_jump_term(Jblk, [xa_air_v_op_arg1(A1)], Src), al_cdr(Brj)),
                                        St2 = xa_air_h2l_open_blk(Jblk, [[Dst, "val", nil]], nil, St1),
                                        case (Uvf =:= nil orelse Uvf =:= []) of
                                            true -> St2;
                                            false -> xa_air_h2l_st_set_f64map(St2, xa_sb_put(Dst, Uvf, xa_air_h2l_st_f64map(St2)))
                                        end;
                                        false -> Fr = xa_air_h2l_unbox_f64_chk(A1, true, nil, Src, St0),
                                        al_cdr(xa_air_h2l_box_f64_to(al_car(Fr), Dst, Facts, Attrs, al_cdr(Fr)))
                                    end
                                end;
                                false -> case ((not (Dst =:= nil orelse Dst =:= [])) andalso
                                    al_truthy(xa_sb_has_p(Dst, xa_air_h2l_st_elidebox(St0)))) of
                                    true -> xa_air_h2l_emit_f64_dyn_unboxed_ex(al_nth(1, Args), Dst, NumP, St0);
                                    false -> case al_truthy(NumP) of
                                        true -> xa_air_h2l_emit_f64_num(al_nth(1, Args), Dst, Facts, Attrs, St0);
                                        false -> xa_air_h2l_emit_inst(xa_air_mk_inst(Dsts, xa_air_inst_op(Ins), Args, Facts, Src, Attrs), St0)
                                    end
                                end
                            end
                        end;
                        false -> case ((Cname =:= "rt_b_f64_to_str") andalso
                            (xa_list_len(Args) =:= 2) andalso
                            (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val")) of
                            true -> BConst_1 = xa_air_h2l_const_fixnum(al_nth(1, Args), Valtbl, Blocks),
                            Kfix1_1 = case (not (BConst_1 =:= nil orelse BConst_1 =:= [])) of
                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                _ ->
                                    xa_air_h2l_arg_fix_p(1, Ak1, OrigArgs, Args, Kmap, Valtbl, Blocks)
                            end,
                            xa_air_h2l_emit_f64_to_str(
                                Ins,
                                Args,
                                OrigArgs,
                                Dsts,
                                Facts,
                                Attrs,
                                Kmap,
                                Kfix1_1,
                                BConst_1,
                                Src,
                                St0
                            );
                            false -> case ((not (Blop =:= nil orelse Blop =:= [])) andalso
                                (xa_list_len(Args) =:= 3) andalso
                                (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
                                (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val") andalso
                                al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(1, Args), Kmap, Valtbl, Blocks, "f64")) andalso
                                al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(2, Args), Kmap, Valtbl, Blocks, "f64"))) of
                                true -> Ka = case xa_air_h2l_op_is_kind_p(al_nth(1, OrigArgs), Kmap, "f64") of
                                    AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                    _ ->
                                        xa_air_h2l_op_is_kind_p(al_nth(1, Args), Kmap, "f64")
                                end,
                                Kb = case xa_air_h2l_op_is_kind_p(al_nth(2, OrigArgs), Kmap, "f64") of
                                    AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                    _ ->
                                        xa_air_h2l_op_is_kind_p(al_nth(2, Args), Kmap, "f64")
                                end,
                                xa_air_h2l_emit_f64_bin(
                                    Blop,
                                    Cname,
                                    al_nth(1, Args),
                                    al_nth(2, Args),
                                    Ka,
                                    Kb,
                                    Dst,
                                    Facts,
                                    Attrs,
                                    St0
                                );
                                false -> case ((not al_null(xa_air_h2l_f64_un_lop(Cname))) andalso
                                    (xa_list_len(Args) =:= 2) andalso
                                    (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
                                    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(1, Args), Kmap, Valtbl, Blocks, "f64"))) of
                                    true -> Ka_1 = case xa_air_h2l_op_is_kind_p(al_nth(1, OrigArgs), Kmap, "f64") of
                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                        _ ->
                                            xa_air_h2l_op_is_kind_p(al_nth(1, Args), Kmap, "f64")
                                    end,
                                    xa_air_h2l_emit_f64_unop(
                                        xa_air_h2l_f64_un_lop(Cname),
                                        Cname,
                                        al_nth(1, Args),
                                        Ka_1,
                                        Dst,
                                        Facts,
                                        Attrs,
                                        St0
                                    );
                                    false -> case ((not (Cpred =:= nil orelse Cpred =:= [])) andalso
                                        (xa_list_len(Args) =:= 3) andalso
                                        (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
                                        (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val") andalso
                                        al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(1, Args), Kmap, Valtbl, Blocks, "f64")) andalso
                                        al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(2, Args), Kmap, Valtbl, Blocks, "f64"))) of
                                        true -> Ka_2 = case xa_air_h2l_op_is_kind_p(al_nth(1, OrigArgs), Kmap, "f64") of
                                            AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                            _ ->
                                                xa_air_h2l_op_is_kind_p(al_nth(1, Args), Kmap, "f64")
                                        end,
                                        Kb_1 = case xa_air_h2l_op_is_kind_p(al_nth(2, OrigArgs), Kmap, "f64") of
                                            AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                            _ ->
                                                xa_air_h2l_op_is_kind_p(al_nth(2, Args), Kmap, "f64")
                                        end,
                                        xa_air_h2l_emit_f64_cmp(Cpred, Cname, al_nth(1, Args), al_nth(2, Args), Ka_2, Kb_1, Dst, St0);
                                        false -> xa_air_h2l_emit_inst(xa_air_mk_inst(Dsts, xa_air_inst_op(Ins), Args, Facts, Src, Attrs), St0)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True for an `f64-vec-sum` / `f64-vec-dot` runtime call with a destination and val operands: it lowers through the
%% raw-f64 entry (`xa-air-h2l-emit-f64v-red`), and the box-elision scan treats its result as an f64 box candidate.
xa_air_h2l_f64v_red_p(Cname, Args, Dst, Valtbl) ->
    case (not (Dst =:= nil orelse Dst =:= [])) of
        true ->
            case ((Cname =:= "rt_b_f64_vec_sum") andalso
                (xa_list_len(Args) =:= 2) andalso
                (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val")) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case ((Cname =:= "rt_b_f64_vec_dot") andalso
                        (xa_list_len(Args) =:= 3) andalso
                        (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
                        (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val")) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case ((Cname =:= "rt_ext_bytes_f32_dot_at") orelse (Cname =:= "rt_ext_bytes_f32_l2_at")) of
                                true ->
                                    case (xa_list_len(Args) =:= 5) of
                                        true ->
                                            xa_air_h2l_all_val_ops_p(al_cdr(Args), Valtbl);
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end;
        false -> nil
    end.

%% Lower `f64-vec-sum` / `f64-vec-dot` through its raw-f64 runtime entry (`rt_b_f64_vec_sum_u` / `_dot_u`, the same
%% checks and charges): the result joins `f64-unbox-map`, and its box is built only when a boxed use remains.
xa_air_h2l_emit_f64v_red(Cname, Args, Dst, Facts, Attrs, St) ->
    Ur = xa_air_h2l_emit_fresh("f64", "call.rt", al_cons(['imm-sym', (Cname ++ "_u")], al_cdr(Args)), St),
    al_cdr(xa_air_h2l_box_f64_to(al_car(Ur), Dst, Facts, Attrs, al_cdr(Ur))).

%% `(kind . entry)` for an `f64-vec-axpy` (allocating or in-place) or `f64-vec-scale` runtime call with a destination
%% and val operands: kind 'f64-sc1 (the scalar is operand 1, axpy) or 'f64-sc2 (operand 2, scale) and the raw-scalar
%% runtime entry `xa-air-h2l-emit-f64v-sc` lowers it through, else nil. The box-elision scans treat the scalar
%% operand as an unboxed f64 consumer and the vector operands as boxed uses.
xa_air_h2l_f64v_sc_site(Cname, Args, Dst, Valtbl) ->
    N = xa_list_len(Args),
    case ((Dst =:= nil orelse Dst =:= []) orelse
        (N < 3) orelse
        (N > 4) orelse
        (not al_truthy(xa_air_h2l_all_val_ops_p(al_cdr(Args), Valtbl)))) of
        true -> nil;
        false -> case ((N =:= 4) andalso (Cname =:= "rt_b_f64_vec_axpy")) of
            true -> al_cons('f64-sc1', "rt_b_f64_vec_axpy_u");
            false -> case ((N =:= 4) andalso (Cname =:= "rt_fbip_f64_vec_axpy")) of
                true -> al_cons('f64-sc1', "rt_fbip_f64_vec_axpy_u");
                false -> case ((N =:= 3) andalso (Cname =:= "rt_b_f64_vec_scale")) of
                    true -> al_cons('f64-sc2', "rt_b_f64_vec_scale_u");
                    false -> nil
                end
            end
        end
    end.

%% True when every operand in `ops` has type `val`.
xa_air_h2l_all_val_ops_p(Ops, Valtbl) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false -> case (not (xa_air_v_op_type(al_car(Ops), Valtbl) =:= "val")) of
            true -> nil;
            false -> xa_air_h2l_all_val_ops_p(al_cdr(Ops), Valtbl)
        end
    end.

%% Operand index of the f64 scalar of an `xa-air-h2l-f64v-sc-site` kind.
xa_air_h2l_f64v_sc_idx(Kind) ->
    case (Kind =:= 'f64-sc1') of
        true -> 1;
        false -> 2
    end.

%% The vector operands (all but the callee symbol and the scalar) of an `xa-air-h2l-f64v-sc-site` call.
xa_air_h2l_f64v_sc_rest(Kind, Args) ->
    case (Kind =:= 'f64-sc1') of
        true -> [al_nth(2, Args), al_nth(3, Args)];
        false -> [al_nth(1, Args)]
    end.

%% Lower an `xa-air-h2l-f64v-sc-site` call through its raw-scalar entry when the scalar is unboxed in `f64-unbox-map`
%% (its box may be elided) or proven `f64` (its payload is read directly), so neither the caller nor the runtime boxes
%% or re-checks it; any other scalar keeps the boxed call, whose scalar check raises "expected an f64 value".
xa_air_h2l_emit_f64v_sc(Site, Ins, Dsts, OrigArgs, Args, Facts, Src, Attrs, Kmap, St) ->
    Si = xa_air_h2l_f64v_sc_idx(al_car(Site)),
    ScOp = al_nth(Si, Args),
    Uv = xa_air_h2l_lookup_unboxed_f64(ScOp, St),
    case ((Uv =:= nil orelse Uv =:= []) andalso
        (not al_truthy(xa_air_h2l_arg_kind_p(Si, nil, OrigArgs, Args, Kmap, "f64")))) of
        true -> xa_air_h2l_emit_inst(xa_air_mk_inst(Dsts, xa_air_inst_op(Ins), Args, Facts, Src, Attrs), St);
        false ->
            Fr = case (Uv =:= nil orelse Uv =:= []) of
                true -> xa_air_h2l_emit_fresh("f64", "l.load", [['imm-type', "f64"], ScOp, ['imm-i', 3]], St);
                false -> al_cons(Uv, St)
            end,
            Rv = [var, al_car(Fr)],
            Uargs = case (Si =:= 1) of
                true -> [['imm-sym', al_cdr(Site)], Rv, al_nth(2, Args), al_nth(3, Args)];
                false -> [['imm-sym', al_cdr(Site)], al_nth(1, Args), Rv]
            end,
            xa_air_h2l_emit_inst(xa_air_mk_inst(Dsts, "call.rt", Uargs, Facts, Src, Attrs), al_cdr(Fr))
    end.

%% Specialize runtime container and byte operations before trying the numeric paths.
% local
xa_air_h2l_lower_rt_access(Ins, Dsts, OrigArgs, Args, Facts, Src, Attrs, Valtbl, Blocks, St0, Kmap, Dst, Ak1, Ak2, Cname, Tvk, Tvk0, Blop, Cpred) ->
    case al_truthy(xa_air_h2l_f64v_red_p(Cname, Args, Dst, Valtbl)) of
        true -> xa_air_h2l_emit_f64v_red(Cname, Args, Dst, Facts, Attrs, St0);
        false -> case (not al_null(xa_air_h2l_f64v_sc_site(Cname, Args, Dst, Valtbl))) of
            true -> xa_air_h2l_emit_f64v_sc(
                xa_air_h2l_f64v_sc_site(Cname, Args, Dst, Valtbl),
                Ins,
                Dsts,
                OrigArgs,
                Args,
                Facts,
                Src,
                Attrs,
                Kmap,
                St0
            );
            false -> case ((Cname =:= "rt_b_map_has") andalso
                (xa_list_len(Args) =:= 3) andalso
                (not (Dst =:= nil orelse Dst =:= [])) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, Args)) =:= var) andalso
                (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
                (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val") andalso
                al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(1, Args), Kmap, Valtbl, Blocks, "map")) andalso
                al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(2, Args), Kmap, Valtbl, Blocks, "symbol"))) of
                true -> xa_air_h2l_lower_map_has_op(OrigArgs, Args, St0, Kmap, Dst, Ak1, Ak2);
                false -> case ((Cname =:= "rt_b_numberp") andalso
                    (xa_list_len(Args) =:= 2) andalso
                    (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val")) of
                    true -> case al_truthy(xa_air_h2l_arg_fix_p(1, Ak1, OrigArgs, Args, Kmap, Valtbl, Blocks)) of
                        true -> xa_air_h2l_emit_dst(Dst, "val", "h.const", [['imm-t']], nil, St0);
                        false -> xa_air_h2l_emit_numberp(al_nth(1, Args), Dst, St0)
                    end;
                    false -> case ((not (Dst =:= nil orelse Dst =:= [])) andalso
                        (not al_null(xa_air_h2l_vs_len_known(Dst, St0))) andalso
                        (al_truthy(xa_air_h2l_vs_tlen_rt_p(Cname)) orelse (Cname =:= "rt_b_len")) andalso
                        (xa_list_len(Args) =:= 2)) of
                        true -> xa_air_h2l_emit_const_len(xa_air_h2l_vs_len_known(Dst, St0), Dst, St0);
                        false -> case ((not al_null(xa_air_h2l_tvec_len_kind(Cname))) andalso
                            (xa_list_len(Args) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                            (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
                            (not (Dst =:= nil orelse Dst =:= [])) andalso
                            al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(1, Args), Kmap, Valtbl, Blocks, xa_air_h2l_tvec_len_kind(Cname)))) of
                            true -> xa_air_h2l_lower_rt_tvec_len(OrigArgs, Args, St0, Kmap, Dst, Ak1, Cname);
                            false -> case ((not (Tvk =:= nil orelse Tvk =:= [])) andalso
                                (((not (Dst =:= nil orelse Dst =:= [])) andalso
                                        al_truthy(xa_sb_has_p(Dst, xa_air_h2l_st_elidebox(St0)))) orelse
                                    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(1, Args), Kmap, Valtbl, Blocks, xa_air_h2l_tvec_kind_str(Tvk))))) of
                                true -> xa_air_h2l_lower_rt_tvec_ref(
                                    OrigArgs,
                                    Args,
                                    Facts,
                                    Attrs,
                                    Valtbl,
                                    Blocks,
                                    St0,
                                    Kmap,
                                    Dst,
                                    Ak1,
                                    Ak2,
                                    Cname,
                                    Tvk,
                                    Tvk0
                                );
                                false -> case ((Cname =:= "rt_b_len") andalso
                                    (xa_list_len(Args) =:= 2) andalso
                                    (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val")) of
                                    true -> xa_air_h2l_lower_rt_len(
                                        Ins,
                                        Dsts,
                                        OrigArgs,
                                        Args,
                                        Facts,
                                        Src,
                                        Attrs,
                                        Valtbl,
                                        St0,
                                        Kmap,
                                        Dst,
                                        Ak1,
                                        Cname
                                    );
                                    false -> case ((Cname =:= "rt_b_nth") andalso
                                        (xa_list_len(Args) =:= 3) andalso
                                        (xa_air_v_op_tag(al_nth(2, Args)) =:= var) andalso
                                        (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val") andalso
                                        al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(2, Args), Kmap, Valtbl, Blocks, "pair")) andalso
                                        al_truthy(begin
                                            C = xa_air_h2l_const_fixnum(al_nth(1, Args), Valtbl, Blocks),
                                            ((is_list(C) andalso C =/= []) andalso (al_cdr(C) >= 0) andalso (al_cdr(C) =< 3))
                                        end)) of
                                        true -> xa_air_h2l_emit_nth(
                                            al_cdr(xa_air_h2l_const_fixnum(al_nth(1, Args), Valtbl, Blocks)),
                                            al_nth(2, Args),
                                            Dst,
                                            St0
                                        );
                                        false -> case ((Cname =:= "rt_b_at") andalso
                                            (xa_list_len(Args) =:= 3) andalso
                                            (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
                                            (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val")) of
                                            true -> xa_air_h2l_lower_rt_at(
                                                Ins,
                                                Dsts,
                                                OrigArgs,
                                                Args,
                                                Facts,
                                                Src,
                                                Attrs,
                                                Valtbl,
                                                Blocks,
                                                St0,
                                                Kmap,
                                                Dst,
                                                Ak1,
                                                Ak2
                                            );
                                            false -> case ((not (Dst =:= nil orelse Dst =:= [])) andalso
                                                (not al_null(xa_air_h2l_packed_set_kind(Cname))) andalso
                                                (xa_list_len(Args) =:= 4) andalso
                                                (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                                                (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
                                                (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val") andalso
                                                (xa_air_v_op_type(al_nth(3, Args), Valtbl) =:= "val")) of
                                                true -> Ek = xa_air_h2l_packed_set_kind(Cname),
                                                Kv = xa_air_h2l_arg_kind_p(1, Ak1, OrigArgs, Args, Kmap, xa_air_h2l_tvec_kind_str(Ek)),
                                                Ki = xa_air_h2l_arg_fix_p(2, Ak2, OrigArgs, Args, Kmap, Valtbl, Blocks),
                                                Kx = case al_truthy(xa_air_h2l_tvec_float_p(Ek)) of
                                                    true -> xa_air_h2l_arg_kind_p(3, nil, OrigArgs, Args, Kmap, "f64");
                                                    false -> xa_air_h2l_arg_fix_p(3, nil, OrigArgs, Args, Kmap, Valtbl, Blocks)
                                                end,
                                                xa_air_h2l_emit_packed_set(Ek, Args, Kv, Ki, Kx, Dst, St0);
                                                false -> case ((not (Dst =:= nil orelse Dst =:= [])) andalso
                                                    (xa_word_u8set_width(Cname) > 0) andalso
                                                    (xa_list_len(Args) =:= 4) andalso
                                                    (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                                                    (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
                                                    (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val") andalso
                                                    (xa_air_v_op_type(al_nth(3, Args), Valtbl) =:= "val")) of
                                                    true -> W = xa_word_u8set_width(Cname),
                                                    Kv_1 = xa_air_h2l_arg_kind_p(1, Ak1, OrigArgs, Args, Kmap, "u8-vec"),
                                                    Ck = xa_air_h2l_const_nonneg_idx(
                                                        al_nth(2, Args),
                                                        nil,
                                                        xa_air_h2l_const_fixnum(al_nth(2, Args), Valtbl, Blocks),
                                                        268435450
                                                    ),
                                                    Ki_1 = case (not (Ck =:= nil orelse Ck =:= [])) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            xa_air_h2l_arg_fix_p(2, Ak2, OrigArgs, Args, Kmap, Valtbl, Blocks)
                                                    end,
                                                    Kx_1 = xa_air_h2l_arg_fix_p(3, nil, OrigArgs, Args, Kmap, Valtbl, Blocks),
                                                    xa_air_h2l_word_emit_u8set(W, Args, Kv_1, Ki_1, Kx_1, Ck, Dst, St0);
                                                    false -> case ((Cname =:= "rt_fbip_strbuf_push_byte") andalso
                                                        (not (Dst =:= nil orelse Dst =:= [])) andalso
                                                        (xa_list_len(Args) =:= 3) andalso
                                                        (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                                                        (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
                                                        (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val")) of
                                                        true -> xa_air_h2l_lower_rt_push_byte(OrigArgs, Args, Valtbl, Blocks, St0, Kmap, Dst, Ak1, Ak2);
                                                        false -> case al_truthy(xa_air_h2l_word_f2b_p(Cname, Args, Valtbl, Dst)) of
                                                            true -> xa_air_h2l_word_emit_f2b(
                                                                al_nth(1, Args),
                                                                xa_air_h2l_arg_kind_p(1, Ak1, OrigArgs, Args, Kmap, "f64"),
                                                                Dst,
                                                                St0
                                                            );
                                                            false -> case al_truthy(xa_air_h2l_word_bitop_p(Cname, Args, Valtbl, Dst)) of
                                                                true -> xa_air_h2l_word_emit_bitop(
                                                                    Cname,
                                                                    al_nth(1, Args),
                                                                    xa_air_h2l_arg_fix_p(1, Ak1, OrigArgs, Args, Kmap, Valtbl, Blocks),
                                                                    Dst,
                                                                    St0
                                                                );
                                                                false -> case al_truthy(xa_air_h2l_word_b2f_p(Cname, Args, Valtbl)) of
                                                                    true -> xa_air_h2l_word_emit_b2f(
                                                                        al_nth(1, Args),
                                                                        xa_air_h2l_arg_fix_p(1, Ak1, OrigArgs, Args, Kmap, Valtbl, Blocks),
                                                                        Dst,
                                                                        Facts,
                                                                        Attrs,
                                                                        St0
                                                                    );
                                                                    false -> case al_truthy(xa_air_h2l_word_f64_p(Cname, Args, Valtbl)) of
                                                                        true -> xa_air_h2l_word_emit_f64(
                                                                            Cname,
                                                                            Args,
                                                                            OrigArgs,
                                                                            Ak1,
                                                                            Ak2,
                                                                            Kmap,
                                                                            Valtbl,
                                                                            Blocks,
                                                                            Dst,
                                                                            Facts,
                                                                            Attrs,
                                                                            St0
                                                                        );
                                                                        false -> case al_truthy(xa_air_h2l_word_p(Cname, Args, OrigArgs, Ak1, Kmap, Valtbl, Dst)) of
                                                                            true -> xa_air_h2l_word_emit(Cname, Args, OrigArgs, Ak1, Ak2, Kmap, Valtbl, Blocks, Dst, St0);
                                                                            false -> case al_truthy(xa_word_u64_call_p(Cname, Args, Dst, Valtbl)) of
                                                                                true -> xa_word_u64_emit(Cname, Args, OrigArgs, Kmap, Valtbl, Blocks, Dst, St0);
                                                                                false -> case ((Cname =:= "rt_b_bytes_skip_ws") andalso
                                                                                    (xa_list_len(Args) =:= 3) andalso
                                                                                    (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                                                                                    (xa_air_v_op_tag(al_nth(2, Args)) =:= var) andalso
                                                                                    (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
                                                                                    (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val") andalso
                                                                                    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(1, Args), Kmap, Valtbl, Blocks, "string"))) of
                                                                                    true -> xa_air_h2l_lower_rt_skip_ws(OrigArgs, Args, Valtbl, Blocks, St0, Kmap, Dst, Ak1, Ak2);
                                                                                    false -> xa_air_h2l_lower_rt_number(
                                                                                        Ins,
                                                                                        Dsts,
                                                                                        OrigArgs,
                                                                                        Args,
                                                                                        Facts,
                                                                                        Src,
                                                                                        Attrs,
                                                                                        Valtbl,
                                                                                        Blocks,
                                                                                        St0,
                                                                                        Kmap,
                                                                                        Dst,
                                                                                        Ak1,
                                                                                        Cname,
                                                                                        Blop,
                                                                                        Cpred
                                                                                    )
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
                        end
                    end
                end
            end
        end
    end.

%% Resolve the eligible runtime callee and carry its kind and unboxed-f64 hints into specialization.
% local
xa_air_h2l_lower_rt_call(Ins, Dsts, OrigArgs, Args, Facts, Src, Attrs, Valtbl, Blocks, St0, Kmap, Dst, Ak1, Ak2) ->
    Cname = al_str(xa_air_v_op_arg1(al_nth(0, Args))),
    F64Name = string_eq_at(Cname, 0, "rt_b_f64_"),
    Blop = case al_truthy(F64Name) of
        true -> xa_air_h2l_f64_bin_lop(Cname);
        false -> nil
    end,
    Cpred = case al_truthy(F64Name) of
        true -> xa_air_h2l_f64_cmp_pred(Cname);
        false -> nil
    end,
    Tvk0 = xa_air_h2l_tvec_ref_kind(Cname, Args, OrigArgs, Dsts, Attrs, Kmap, Valtbl),
    Tvk = case ((Tvk0 =:= nil orelse Tvk0 =:= []) andalso
        (not (Dst =:= nil orelse Dst =:= [])) andalso
        (xa_list_len(Args) =:= 3) andalso
        ((Cname =:= "rt_b_at") orelse (Cname =:= "rt_b_f64_vec_ref")) andalso
        al_truthy(xa_sb_has_p(Dst, xa_air_h2l_st_elidebox(St0)))) of
        true -> f64;
        false -> Tvk0
    end,
    xa_air_h2l_lower_rt_access(
        Ins,
        Dsts,
        OrigArgs,
        Args,
        Facts,
        Src,
        Attrs,
        Valtbl,
        Blocks,
        St0,
        Kmap,
        Dst,
        Ak1,
        Ak2,
        Cname,
        Tvk,
        Tvk0,
        Blop,
        Cpred
    ).

%% Specialize arithmetic and comparisons, or emit the runtime or unchanged instruction fallback.
% local
xa_air_h2l_lower_arith_or_rt(Ins, Op, Dsts, OrigArgs, Args, Facts, Src, Attrs, Valtbl, Blocks, St0, Kmap, Dst, HasA0, HasA1, Ak0, Ak1) ->
    FxP = string_eq_at(Op, 0, "h.fx."),
    Gai = case al_truthy(FxP) of
        true -> nil;
        false -> xa_air_h2l_gen_arith_info_attrs(Op, Attrs)
    end,
    Gci = case al_truthy(FxP) of
        true -> nil;
        false -> xa_air_h2l_gen_cmp_info(Op)
    end,
    case ((al_truthy(FxP) andalso
            ((not al_null(xa_air_h2l_fx_bin_l_op(Op))) orelse
                (not al_null(xa_air_h2l_fx_cmp_l_op(Op))) orelse
                (Op =:= "h.fx.mul") orelse
                (Op =:= "h.fx.shl") orelse
                (Op =:= "h.fx.shr") orelse
                (Op =:= "h.fx.div") orelse
                (Op =:= "h.fx.mod"))) orelse
        (not (Gai =:= nil orelse Gai =:= [])) orelse
        (not (Gci =:= nil orelse Gci =:= [])) orelse
        (Op =:= "h.div") orelse
        (Op =:= "h.mod")) of
        true -> AConst = case al_truthy(HasA0) of
            true -> xa_air_h2l_const_fixnum(al_nth(0, Args), Valtbl, Blocks);
            false -> nil
        end,
        BConst = case al_truthy(HasA1) of
            true -> xa_air_h2l_const_fixnum(al_nth(1, Args), Valtbl, Blocks);
            false -> nil
        end,
        Kfix0 = case (not (AConst =:= nil orelse AConst =:= [])) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xa_air_h2l_arg_fix_p(0, Ak0, OrigArgs, Args, Kmap, Valtbl, Blocks)
        end,
        Kfix1 = case (not (BConst =:= nil orelse BConst =:= [])) of
            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
            _ ->
                xa_air_h2l_arg_fix_p(1, Ak1, OrigArgs, Args, Kmap, Valtbl, Blocks)
        end,
        Dvp = case ((Op =:= "h.fx.eq") andalso (not (Dst =:= nil orelse Dst =:= []))) of
            true -> xa_air_h2l_fx_eq0_mod(OrigArgs, Args, AConst, BConst, Valtbl, Blocks, xa_air_h2l_st_subst(St0));
            false -> nil
        end,
        case (not (Dvp =:= nil orelse Dvp =:= [])) of
            true -> xa_air_h2l_emit_fx_divisible(al_car(Dvp), al_cdr(Dvp), Dst, St0);
            false -> case (not (Gai =:= nil orelse Gai =:= [])) of
                true -> xa_air_h2l_emit_gen_arith(
                    Gai,
                    al_nth(0, Args),
                    al_nth(1, Args),
                    Dst,
                    Kfix0,
                    Kfix1,
                    AConst,
                    BConst,
                    St0
                );
                false -> case (not (Gci =:= nil orelse Gci =:= [])) of
                    true -> xa_air_h2l_emit_gen_cmp(
                        Gci,
                        al_nth(0, Args),
                        al_nth(1, Args),
                        Dst,
                        Kfix0,
                        Kfix1,
                        AConst,
                        BConst,
                        St0
                    );
                    false -> case ((Op =:= "h.div") orelse (Op =:= "h.mod")) of
                        true -> xa_air_h2l_emit_gen_divmod(
                            (Op =:= "h.div"),
                            al_nth(0, Args),
                            al_nth(1, Args),
                            Dst,
                            Kfix0,
                            Kfix1,
                            AConst,
                            BConst,
                            St0
                        );
                        false -> xa_air_h2l_emit_fx(
                            Op,
                            al_nth(0, Args),
                            al_nth(1, Args),
                            Dst,
                            Attrs,
                            Kfix0,
                            Kfix1,
                            AConst,
                            BConst,
                            St0
                        )
                    end
                end
            end
        end;
        false -> Rtn = xa_air_h2l_rt_op_name(Op, Args),
        case (Rtn =:= nil orelse Rtn =:= []) of
            true ->
                xa_air_h2l_emit_inst(
                    case (Args =:= OrigArgs) of
                        true -> Ins;
                        false -> xa_air_mk_inst(Dsts, xa_air_inst_op(Ins), Args, Facts, Src, Attrs)
                    end,
                    St0
                );
            false ->
                Br = xa_air_h2l_box_i64_idx_op(Op, Args, Valtbl, St0),
                Rargs = al_car(Br),
                St1 = al_cdr(Br),
                Rattrs = xa_air_h2l_reuse_attrs(Op, Attrs),
                xa_air_h2l_emit_facts(Dsts, "call.rt", al_cons(['imm-sym', Rtn], Rargs), Facts, Rattrs, St1)
        end
    end.

%% Legalize container reads and f64 boxing, then dispatch runtime calls and arithmetic.
xa_air_h2l_inst_slow(Ins, Op, Dsts, OrigArgs, Args, Facts, Src, Attrs, Valtbl, Blocks, St0) ->
    Kmap = xa_air_h2l_st_kmap(St0),
    Dst = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> al_nth(0, al_car(Dsts));
        false -> nil
    end,
    D0ty = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> xa_air_v_dst_type(al_car(Dsts));
        false -> nil
    end,
    HasA0 = (is_list(Args) andalso Args =/= []),
    HasA1 = case al_truthy(HasA0) of true -> al_pairp(al_cdr(Args)); false -> nil end,
    Ak0 = case (Attrs =:= nil orelse Attrs =:= []) of
        true -> nil;
        false -> al_cdr(xa_air_v_get_attr(Attrs, "k0"))
    end,
    Ak1 = case (Attrs =:= nil orelse Attrs =:= []) of
        true -> nil;
        false -> al_cdr(xa_air_v_get_attr(Attrs, "k1"))
    end,
    Ak2 = case (Attrs =:= nil orelse Attrs =:= []) of
        true -> nil;
        false -> al_cdr(xa_air_v_get_attr(Attrs, "k2"))
    end,
    case ((Op =:= "h.vec.len") andalso (not al_null(xa_air_h2l_vs_len_known(Dst, St0)))) of
        true -> xa_air_h2l_emit_const_len(xa_air_h2l_vs_len_known(Dst, St0), Dst, St0);
        false -> case ((Op =:= "h.vec.len") andalso
            al_truthy(HasA0) andalso
            al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(0, Args), Kmap, Valtbl, Blocks, "vec"))) of
            true -> xa_air_h2l_lower_vec_len_op(OrigArgs, Args, Valtbl, St0, Kmap, Dst, HasA0, Ak0);
            false -> case ((Op =:= "h.vec.ref") andalso
                al_truthy(HasA0) andalso
                al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(0, Args), Kmap, Valtbl, Blocks, "vec"))) of
                true -> xa_air_h2l_lower_vec_ref_op(OrigArgs, Args, Valtbl, Blocks, St0, Kmap, Dst, HasA0, Ak0, Ak1);
                false -> case ((Op =:= "h.str.len") andalso
                    al_truthy(HasA0) andalso
                    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(0, Args), Kmap, Valtbl, Blocks, "string"))) of
                    true -> xa_air_h2l_lower_str_len_op(OrigArgs, Args, St0, Kmap, Dst, HasA0, Ak0);
                    false -> case ((Op =:= "h.str.byte") andalso
                        al_truthy(HasA0) andalso
                        al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(0, Args), Kmap, Valtbl, Blocks, "string"))) of
                        true -> xa_air_h2l_lower_str_byte_op(OrigArgs, Args, Valtbl, Blocks, St0, Kmap, Dst, HasA0, Ak0, Ak1);
                        false -> case ((Op =:= "h.map.get") andalso
                            ((Ak0 =:= "map") orelse
                                ((is_list(OrigArgs) andalso OrigArgs =/= []) andalso
                                    al_truthy(xa_air_h2l_op_is_kind_p(al_nth(0, OrigArgs), Kmap, "map"))) orelse
                                (al_truthy(HasA0) andalso al_truthy(xa_air_h2l_op_is_kind_p(al_nth(0, Args), Kmap, "map"))))) of
                            true -> xa_air_h2l_lower_map_get_op(OrigArgs, Args, Valtbl, Blocks, St0, Kmap, Dst, HasA1, Ak1);
                            false -> case ((Op =:= "h.f64.box") andalso
                                (xa_list_len(Args) =:= 1) andalso
                                (xa_air_v_op_type(al_nth(0, Args), Valtbl) =:= "f64") andalso
                                ((D0ty =:= nil orelse D0ty =:= []) orelse (D0ty =:= "val"))) of
                                true -> xa_air_h2l_lower_f64_box_op(Dsts, Args, Facts, Attrs, St0, Dst);
                                false -> case ((Op =:= "h.f64.unbox") andalso
                                    (xa_list_len(Args) =:= 1) andalso
                                    (xa_air_v_op_type(al_nth(0, Args), Valtbl) =:= "val") andalso
                                    (D0ty =:= "f64") andalso
                                    al_truthy(xa_air_h2l_op_may_be_kind_p(al_nth(0, Args), Kmap, Valtbl, Blocks, "f64"))) of
                                    true -> xa_air_h2l_lower_f64_unbox_op(OrigArgs, Args, St0, Kmap, Dst, HasA0, Ak0);
                                    false -> case ((Op =:= "call.rt") andalso
                                        (is_list(Dsts) andalso Dsts =/= []) andalso
                                        al_null(al_cdr(Dsts)) andalso
                                        ((D0ty =:= nil orelse D0ty =:= []) orelse (D0ty =:= "val")) andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-sym') andalso
                                        al_truthy(begin
                                            Cn = al_str(xa_air_v_op_arg1(al_nth(0, Args))),
                                            Ca = xa_air_v_get_attr(Attrs, "cap"),
                                            case ((Ca =:= nil orelse Ca =:= []) orelse (al_str(al_cdr(Ca)) =:= "ffi")) of
                                                true ->
                                                    case xa_air_h2l_ffi_f64_read_p(Cn, Args, Valtbl) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            case xa_air_h2l_ffi_f64_write_p(Cn, Args, Valtbl) of
                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                _ ->
                                                                    xa_air_h2l_ffi_f64_dot_p(Cn, Args, Dst, Valtbl)
                                                            end
                                                    end;
                                                false -> nil
                                            end
                                        end)) of
                                        true -> Cn_1 = al_str(xa_air_v_op_arg1(al_nth(0, Args))),
                                        case al_truthy(xa_air_h2l_ffi_f64_read_p(Cn_1, Args, Valtbl)) of
                                            true -> xa_air_h2l_emit_ffi_f64_read(
                                                (Cn_1 =:= "rt_ffi_read_f32"),
                                                Args,
                                                OrigArgs,
                                                Valtbl,
                                                Blocks,
                                                Kmap,
                                                Dst,
                                                Facts,
                                                Attrs,
                                                St0
                                            );
                                            false -> case al_truthy(xa_air_h2l_ffi_f64_write_p(Cn_1, Args, Valtbl)) of
                                                true -> xa_air_h2l_emit_ffi_f64_write(
                                                    (Cn_1 =:= "rt_ffi_write_f32"),
                                                    Args,
                                                    OrigArgs,
                                                    Valtbl,
                                                    Blocks,
                                                    Kmap,
                                                    Dst,
                                                    Attrs,
                                                    St0
                                                );
                                                false -> xa_air_h2l_emit_ffi_f64_dot(Args, Dst, Facts, Attrs, St0)
                                            end
                                        end;
                                        false -> case ((Op =:= "call.rt") andalso
                                            (is_list(Dsts) andalso Dsts =/= []) andalso
                                            al_null(al_cdr(Dsts)) andalso
                                            ((D0ty =:= nil orelse D0ty =:= []) orelse (D0ty =:= "val")) andalso
                                            (is_list(Args) andalso Args =/= []) andalso
                                            (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-sym') andalso
                                            al_truthy(begin
                                                Cn_2 = al_str(xa_air_v_op_arg1(al_nth(0, Args))),
                                                case case (Cn_2 =:= "rt_ffi_memcpy") of
                                                    true ->
                                                        case (xa_list_len(Args) =:= 4) of
                                                            true ->
                                                                begin
                                                                    Kc = xa_air_h2l_const_fixnum(al_nth(3, Args), Valtbl, Blocks),
                                                                    ((not (Kc =:= nil orelse Kc =:= [])) andalso (al_cdr(Kc) >= 0) andalso (al_cdr(Kc) =< 64))
                                                                end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end of
                                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                    _ ->
                                                        case (Cn_2 =:= "rt_ffi_copy_at") of
                                                            true ->
                                                                case (xa_list_len(Args) =:= 6) of
                                                                    true ->
                                                                        begin
                                                                            Kc_1 = xa_air_h2l_const_fixnum(al_nth(5, Args), Valtbl, Blocks),
                                                                            ((not (Kc_1 =:= nil orelse Kc_1 =:= [])) andalso
                                                                                (al_cdr(Kc_1) >= 0) andalso
                                                                                (al_cdr(Kc_1) =< 64))
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end
                                                end
                                            end)) of
                                            true -> CatP = (al_str(xa_air_v_op_arg1(al_nth(0, Args))) =:= "rt_ffi_copy_at"),
                                            xa_air_h2l_emit_ffi_copy(
                                                CatP,
                                                Args,
                                                OrigArgs,
                                                al_cdr(xa_air_h2l_const_fixnum(
                                                    al_nth(case al_truthy(CatP) of
                                                        true -> 5;
                                                        false -> 3
                                                    end, Args),
                                                    Valtbl,
                                                    Blocks
                                                )),
                                                Valtbl,
                                                Blocks,
                                                Kmap,
                                                Dst,
                                                Attrs,
                                                St0
                                            );
                                            false -> case ((Op =:= "call.rt") andalso
                                                ((Dsts =:= nil orelse Dsts =:= []) orelse
                                                    (al_null(al_cdr(Dsts)) andalso ((D0ty =:= nil orelse D0ty =:= []) orelse (D0ty =:= "val")))) andalso
                                                (is_list(Args) andalso Args =/= []) andalso
                                                (xa_list_len(Args) =:= 2) andalso
                                                (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-sym') andalso
                                                al_truthy(begin
                                                    Cn_3 = al_str(xa_air_v_op_arg1(al_nth(0, Args))),
                                                    ((Cn_3 =:= "rt_b_print") orelse (Cn_3 =:= "rt_b_print_err"))
                                                end) andalso
                                                al_truthy(xa_air_h2l_arg_kind_p(1, Ak1, OrigArgs, Args, Kmap, "string"))) of
                                                true -> Cn_4 = case (al_str(xa_air_v_op_arg1(al_nth(0, Args))) =:= "rt_b_print") of
                                                    true -> "rt_b_print_str";
                                                    false -> "rt_b_print_err_str"
                                                end,
                                                xa_air_h2l_emit_inst(
                                                    xa_air_mk_inst(Dsts, "call.rt", [['imm-sym', Cn_4], al_nth(1, Args)], Facts, Src, Attrs),
                                                    St0
                                                );
                                                false -> case ((Op =:= "call.rt") andalso
                                                    (is_list(Dsts) andalso Dsts =/= []) andalso
                                                    al_null(al_cdr(Dsts)) andalso
                                                    ((D0ty =:= nil orelse D0ty =:= []) orelse (D0ty =:= "val")) andalso
                                                    al_null(xa_air_v_get_attr(Attrs, "cap")) andalso
                                                    (is_list(Args) andalso Args =/= []) andalso
                                                    (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-sym')) of
                                                    true -> xa_air_h2l_lower_rt_call(
                                                        Ins,
                                                        Dsts,
                                                        OrigArgs,
                                                        Args,
                                                        Facts,
                                                        Src,
                                                        Attrs,
                                                        Valtbl,
                                                        Blocks,
                                                        St0,
                                                        Kmap,
                                                        Dst,
                                                        Ak1,
                                                        Ak2
                                                    );
                                                    false -> xa_air_h2l_lower_arith_or_rt(
                                                        Ins,
                                                        Op,
                                                        Dsts,
                                                        OrigArgs,
                                                        Args,
                                                        Facts,
                                                        Src,
                                                        Attrs,
                                                        Valtbl,
                                                        Blocks,
                                                        St0,
                                                        Kmap,
                                                        Dst,
                                                        HasA0,
                                                        HasA1,
                                                        Ak0,
                                                        Ak1
                                                    )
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

%% Skip a read replaced by a dominating one, fold a decided length comparison ('t / 'f), or lower normally (nil).
% local
xa_air_h2l_vs_action(Dsts, Vs) ->
    case ((not (Vs =:= nil orelse Vs =:= [])) andalso
        (is_list(Dsts) andalso Dsts =/= []) andalso
        al_null(al_cdr(Dsts))) of
        true ->
            Dst = al_car(al_car(Dsts)),
            case al_truthy(xa_sb_has_p(Dst, al_at(Vs, 0))) of
                true -> skip;
                false -> xa_sb_get_val(Dst, al_at(Vs, 5))
            end;
        false -> nil
    end.

%% True when operand list `args` references SSA variable `vn`.
% local
xa_air_h2l_args_has_var_p(Args, Vn) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Args)) =:= var) andalso (xa_air_v_op_arg1(al_car(Args)) =:= Vn)) of
            true -> true;
            false -> xa_air_h2l_args_has_var_p(al_cdr(Args), Vn)
        end
    end.

%% True when `insts[j..lim)` reaches an `h.fx.*` instruction consuming `dst` after only pure non-trapping `h.const`/`copy` ops.
% local
xa_air_h2l_fx_next_p(Insts, J, Lim, Dst) ->
    case (J >= Lim) of
        true -> nil;
        false ->
            Ni = al_at(Insts, J),
            Nop = al_str(xa_air_inst_op(Ni)),
            case ((Nop =:= "h.const") orelse (Nop =:= "h.copy") orelse (Nop =:= "l.copy")) of
                true -> xa_air_h2l_fx_next_p(Insts, al_wrap((J + 1)), Lim, Dst);
                false -> case (al_truthy(string_eq_at(Nop, 0, "h.fx.")) andalso
                    ((not al_null(xa_air_h2l_fx_bin_l_op(Nop))) orelse
                        (not al_null(xa_air_h2l_fx_cmp_l_op(Nop))) orelse
                        (Nop =:= "h.fx.mul") orelse
                        (Nop =:= "h.fx.shl") orelse
                        (Nop =:= "h.fx.shr") orelse
                        (Nop =:= "h.fx.div") orelse
                        (Nop =:= "h.fx.mod")) andalso
                    al_truthy(xa_air_h2l_args_has_var_p(xa_air_inst_args(Ni), Dst))) of
                    true -> true;
                    false -> nil
                end
            end
    end.

%% Tag an `rt_b_i64_vec_ref` call with transient `fxuse` when its result is immediately consumed by `h.fx.*`
%% (after only pure constants/copies) and the receiver may be an `i64-vec`, so out-of-range lanes trap `int` directly.
xa_air_h2l_maybe_fxuse_inst(Ins, Insts, I, N, Valtbl, Blocks, St) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Dsts = xa_air_inst_dsts(Ins),
    Args = xa_air_inst_args(Ins),
    case ((Op =:= "call.rt") andalso
        (is_list(Dsts) andalso Dsts =/= []) andalso
        al_null(al_cdr(Dsts)) andalso
        (not al_null(al_nth(0, al_car(Dsts)))) andalso
        (xa_list_len(Args) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-sym') andalso
        (al_str(xa_air_v_op_arg1(al_nth(0, Args))) =:= "rt_b_i64_vec_ref") andalso
        (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
        (xa_air_v_op_type(al_nth(1, Args), Valtbl) =:= "val") andalso
        (xa_air_v_op_type(al_nth(2, Args), Valtbl) =:= "val") andalso
        al_truthy(xa_air_h2l_op_may_be_kind_p(
            xa_air_h2l_subst_op(al_nth(1, Args), xa_air_h2l_st_subst(St)),
            xa_air_h2l_st_kmap(St),
            Valtbl,
            Blocks,
            "i64-vec"
        )) andalso
        al_truthy(xa_air_h2l_fx_next_p(
            Insts,
            al_wrap((I + 1)),
            case (al_wrap((I + 6)) < N) of
                true -> al_wrap((I + 6));
                false -> N
            end,
            al_nth(0, al_car(Dsts))
        ))) of
        true ->
            xa_air_mk_inst(
                Dsts,
                xa_air_inst_op(Ins),
                Args,
                xa_air_inst_facts(Ins),
                xa_air_inst_src(Ins),
                al_cons(["fxuse", true], xa_air_inst_attrs(Ins))
            );
        false -> Ins
    end.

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

