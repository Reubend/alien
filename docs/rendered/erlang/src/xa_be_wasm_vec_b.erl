% [Alien pure view (erlang) | 138 fns, 0 structs | 3 effectful]
-module(alien_mod).
-export([xa_be_wasm_push_cmp/6, xa_be_wasm_push_br_cond/5, xa_be_wasm_emit_tree/5, xa_be_wasm_diet_stub_specs/0, xa_be_wasm_slot_fidx_map/5, xa_be_wasm_diet_stub_body/2, xa_be_wasm_divrem_norm/4, xa_be_wasm_divrem_diet/5, xa_be_wasm_emit_loadx_diet/4, xa_be_wasm_fcmp_diet/4, xa_be_wasm_emit_storex_diet/4, xa_be_wasm_w256_fn/2, xa_be_wasm_vpair_plan/7, xa_be_wasm_emit_vpair/7, xa_be_wasm_nloops/4, xa_be_wasm_emit_nloop_br/5, xa_be_wasm_emit_nloop_back/5, xa_be_wasm_w256_selftest/0, xa_be_wasm_w256_selftest_cli/0, xa_be_wasm_gd_scan_blks/5, xa_be_wasm_gd_dst/1, xa_be_wasm_gd_tag_tail/2, xa_be_wasm_gd_err_str/1, xa_be_wasm_gd_prefix_rev/4, xa_be_wasm_gd_keep_tail/7, xa_be_wasm_gd_fresh/4, xa_be_wasm_diet_guards_mod/3, xa_be_wasm_verify_bin_opts/2, xa_be_wasm_verify_bin/1, xa_be_wasm_v_max_slots/1, xa_be_wasm_v_avail_bytes/1, xa_be_wasm_verify_ir_mod/3, xa_be_wasm_verify_bin_selftest_cli/0, xa_be_wasm_adj_peers/3, xa_be_wasm_adj_set/3, xa_be_wasm_build_adj/3, xa_be_wasm_used_colors/3, xa_be_wasm_first_free_color/2, xa_be_wasm_color_loop/5, xa_be_wasm_ssync_owners/3, xa_be_wasm_ssync_kill_clob/4, xa_be_wasm_slot_compact_selftest_cli/0]).

%% Push a pure unary op expression onto the Wasm stack; returns `(list acc mc valtype)`.
% local
xa_be_wasm_push_unary(Ins, Op, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Ty = xa_be_wasm_imm_type(Args),
    Src = case (Ty =:= nil orelse Ty =:= []) of
        true -> al_car(Args);
        false -> al_nth(1, Args)
    end,
    D = al_car(xa_air_inst_dsts(Ins)),
    Dt = xa_be_wasm_tyname(xa_air_v_dst_type(D)),
    Sty = xa_be_wasm_opty(Src, Fx),
    xa_be_wasm_str_case(
        Op,
        ("l.zext")(case (Sty =:= "b1") of
            true ->
                R = xa_be_wasm_op(Src, 127, nil, Fx, Mc, Acc),
                [al_cons(173, al_car(R)), al_cdr(R), 126];
            false ->
                R_1 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
                Zm = xa_be_wasm_zmask(Sty),
                [
                    case (Zm =:= nil orelse Zm =:= []) of
                        true -> al_car(R_1);
                        false -> case (Zm == 4294967295) of
                            true -> [173 | al_cons(167, al_car(R_1))];
                            false -> al_cons(131, xa_obj_wasm_i64_const(Zm, al_car(R_1)))
                        end
                    end,
                    al_cdr(R_1),
                    126
                ]
        end),
        ("l.sext")(case (Sty =:= "b1") of
            true ->
                R_2 = xa_be_wasm_op(Src, 127, nil, Fx, Mc, xa_obj_wasm_i64_const(0, Acc)),
                [[125 | al_cons(173, al_car(R_2))], al_cdr(R_2), 126];
            false ->
                R_3 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
                [xa_be_wasm_wrap(Dt, xa_be_wasm_wrap(Sty, al_car(R_3))), al_cdr(R_3), 126]
        end),
        ("l.trunc")(case (Dt =:= "b1") of
            true ->
                R_4 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
                [al_cons(113, xa_obj_wasm_i32_const(1, al_cons(167, al_car(R_4)))), al_cdr(R_4), 127];
            false ->
                R_5 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
                [xa_be_wasm_wrap(Dt, al_car(R_5)), al_cdr(R_5), 126]
        end),
        ("l.bitcast")(begin
            Svt = xa_be_wasm_vt(Sty),
            Dvt = xa_be_wasm_vt(Dt),
            case ((xa_air_v_op_tag(Src) =:= 'imm-i') andalso (Dvt =:= 124)) of
                true -> [xa_obj_wasm_f64_const_bits(xa_air_v_op_arg1(Src), Acc), Mc, 124];
                false -> case ((xa_air_v_op_tag(Src) =:= 'imm-i') andalso (Dvt =:= 125)) of
                    true -> [xa_obj_wasm_f32_const_bits(xa_air_v_op_arg1(Src), Acc), Mc, 125];
                    false -> R_6 = xa_be_wasm_op(Src, Svt, nil, Fx, Mc, Acc),
                    A1 = case ((Svt =:= 125) andalso (Dvt =:= 126)) of
                        true -> [172 | al_cons(188, al_car(R_6))];
                        false -> case ((Svt =:= 126) andalso (Dvt =:= 125)) of
                            true -> [190 | al_cons(167, al_car(R_6))];
                            false -> xa_be_wasm_conv(Svt, Dvt, al_car(R_6))
                        end
                    end,
                    A2 = case ((Dvt =:= 126) andalso (Dt =:= "i32") andalso (not (Svt =:= 125))) of
                        true -> al_cons(196, A1);
                        false -> A1
                    end,
                    [A2, al_cdr(R_6), Dvt]
                end
            end
        end),
        ("l.not")(case (Dt =:= "b1") of
            true ->
                R_7 = xa_be_wasm_op(Src, 127, nil, Fx, Mc, Acc),
                [al_cons(69, al_car(R_7)), al_cdr(R_7), 127];
            false ->
                R_8 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
                [xa_be_wasm_wrap(Dt, al_cons(133, xa_obj_wasm_i64_const(-1, al_car(R_8)))), al_cdr(R_8), 126]
        end),
        ("l.neg")(begin
            R_9 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, xa_obj_wasm_i64_const(0, Acc)),
            [xa_be_wasm_wrap(Dt, al_cons(125, al_car(R_9))), al_cdr(R_9), 126]
        end),
        ("l.clz")(begin
            R_10 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
            [al_cons(121, al_car(R_10)), al_cdr(R_10), 126]
        end),
        ("l.ctz")(begin
            R_11 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
            [al_cons(122, al_car(R_11)), al_cdr(R_11), 126]
        end),
        ("l.popcnt")(begin
            R_12 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
            Zm_1 = xa_be_wasm_zmask(Dt),
            A1_1 = case (Zm_1 =:= nil orelse Zm_1 =:= []) of
                true -> al_car(R_12);
                false -> al_cons(131, xa_obj_wasm_i64_const(Zm_1, al_car(R_12)))
            end,
            [al_cons(123, A1_1), al_cdr(R_12), 126]
        end),
        ("l.fsqrt")(begin
            F32p = (Dt =:= "f32"),
            R_13 = xa_be_wasm_op(
                Src,
                case al_truthy(F32p) of
                    true -> 125;
                    false -> 124
                end,
                nil,
                Fx,
                Mc,
                Acc
            ),
            [
                al_cons(case al_truthy(F32p) of
                    true -> 145;
                    false -> 159
                end, al_car(R_13)),
                al_cdr(R_13),
                case al_truthy(F32p) of
                    true -> 125;
                    false -> 124
                end
            ]
        end),
        (("l.ffloor")("l.fceil", "l.ftrunc"))(begin
            R_14 = xa_be_wasm_op(Src, 124, nil, Fx, Mc, Acc),
            Wop = case (Op =:= "l.fceil") of
                true -> 155;
                false -> case (Op =:= "l.ffloor") of
                    true -> 156;
                    false -> 157
                end
            end,
            [al_cons(Wop, al_car(R_14)), al_cdr(R_14), 124]
        end),
        ("l.cvt.f64.i64")(begin
            F32p_1 = (Dt =:= "f32"),
            R_15 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
            [
                al_cons(case al_truthy(F32p_1) of
                    true -> 180;
                    false -> 185
                end, al_car(R_15)),
                al_cdr(R_15),
                case al_truthy(F32p_1) of
                    true -> 125;
                    false -> 124
                end
            ]
        end),
        ("l.cvt.f32.f64")(begin
            R_16 = xa_be_wasm_op(Src, 124, nil, Fx, Mc, Acc),
            [al_cons(182, al_car(R_16)), al_cdr(R_16), 125]
        end),
        ("l.cvt.f64.f32")(begin
            R_17 = xa_be_wasm_op(Src, 125, nil, Fx, Mc, Acc),
            [al_cons(187, al_car(R_17)), al_cdr(R_17), 124]
        end),
        else_(error(("xa-be-wasm-push-unary: unexpected op " ++ Op)))
    ).

%% Push an integer comparison (`l.eq`..`l.uge`, optionally inverted for `br`), emitting 1-byte `i64.eqz`/`i32.eqz` for `== 0`.
xa_be_wasm_push_cmp(Op, Args, InvertP, Fx, Mc, Acc) ->
    Eff = case (not al_truthy(InvertP)) of
        true -> Op;
        false ->
            xa_be_wasm_str_case(
                Op,
                ("l.eq")("l.ne"),
                ("l.ne")("l.eq"),
                ("l.lt")("l.ge"),
                ("l.ge")("l.lt"),
                ("l.le")("l.gt"),
                ("l.gt")("l.le"),
                ("l.ult")("l.uge"),
                ("l.uge")("l.ult"),
                ("l.ule")("l.ugt"),
                ("l.ugt")("l.ule"),
                else_(Op)
            )
    end,
    Vt = xa_be_wasm_cmp_vt(Args, Fx),
    A0 = al_nth(0, Args),
    A1 = al_nth(1, Args),
    case ((Eff =:= "l.eq") andalso (xa_air_v_op_tag(A1) =:= 'imm-i') andalso (xa_air_v_op_arg1(A1) == 0)) of
        true -> R = xa_be_wasm_op(A0, Vt, nil, Fx, Mc, Acc),
        al_cons(al_cons(case (Vt =:= 127) of
    true -> 69;
    false -> 80
end, al_car(R)), al_cdr(R));
        false -> case ((Eff =:= "l.eq") andalso (xa_air_v_op_tag(A0) =:= 'imm-i') andalso (xa_air_v_op_arg1(A0) == 0)) of
            true -> R_1 = xa_be_wasm_op(A1, Vt, nil, Fx, Mc, Acc),
            al_cons(al_cons(case (Vt =:= 127) of
    true -> 69;
    false -> 80
end, al_car(R_1)), al_cdr(R_1));
            false -> R_2 = xa_be_wasm_op2(Args, Vt, Fx, Mc, Acc),
            O64 = xa_be_wasm_str_case(
                Eff,
                ("l.eq")(81),
                ("l.ne")(82),
                ("l.lt")(83),
                ("l.le")(87),
                ("l.gt")(85),
                ("l.ge")(89),
                ("l.ult")(84),
                ("l.ule")(88),
                ("l.ugt")(86),
                else_(90)
            ),
            O32 = xa_be_wasm_str_case(
                Eff,
                ("l.eq")(70),
                ("l.ne")(71),
                ("l.lt")(72),
                ("l.le")(76),
                ("l.gt")(74),
                ("l.ge")(78),
                ("l.ult")(73),
                ("l.ule")(77),
                ("l.ugt")(75),
                else_(79)
            ),
            al_cons(al_cons(case (Vt =:= 127) of
    true -> O32;
    false -> O64
end, al_car(R_2)), al_cdr(R_2))
        end
    end.

%% Push a branch condition (optionally inverted), folding negated treed comparisons and `l.not` directly.
xa_be_wasm_push_br_cond(CondOp, InvertP, Fx, Mc, Acc) ->
    Tr = case (xa_air_v_op_tag(CondOp) =:= var) of
        true -> xa_be_wasm_tree_of(xa_air_v_op_arg1(CondOp), Fx);
        false -> nil
    end,
    Top = case (Tr =:= nil orelse Tr =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(Tr))
    end,
    case ((Top =:= "l.not") andalso
        (xa_be_wasm_tyname(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Tr)))) =:= "b1")) of
        true -> xa_be_wasm_push_br_cond(al_car(xa_air_inst_args(Tr)), (not al_truthy(InvertP)), Fx, Mc, Acc);
        false -> case ((Top =:= "l.eq") orelse
            (Top =:= "l.ne") orelse
            (Top =:= "l.lt") orelse
            (Top =:= "l.le") orelse
            (Top =:= "l.gt") orelse
            (Top =:= "l.ge") orelse
            (Top =:= "l.ult") orelse
            (Top =:= "l.ule") orelse
            (Top =:= "l.ugt") orelse
            (Top =:= "l.uge")) of
            true -> xa_be_wasm_push_cmp(Top, xa_air_inst_args(Tr), InvertP, Fx, Mc, Acc);
            false -> R = xa_be_wasm_op(CondOp, 127, nil, Fx, Mc, Acc),
            al_cons(case al_truthy(InvertP) of
    true -> al_cons(69, al_car(R));
    false -> al_car(R)
end, al_cdr(R))
        end
    end.

%% Emit a treed single-use pure instruction inline onto the Wasm stack, converted to valtype `want`.
xa_be_wasm_emit_tree(Ins, Want, Fx, Mc, Acc) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    D = al_car(xa_air_inst_dsts(Ins)),
    Dn = xa_air_v_dst_name(D),
    Dt = xa_be_wasm_tyname(xa_air_v_dst_type(D)),
    Res = xa_be_wasm_str_case(
        Op,
        ("l.add")(xa_be_wasm_push_alu(Ins, 124, 106, Fx, Mc, Acc)),
        ("l.sub")(xa_be_wasm_push_alu(Ins, 125, 107, Fx, Mc, Acc)),
        ("l.mul")(xa_be_wasm_push_alu(Ins, 126, 108, Fx, Mc, Acc)),
        ("l.and")(xa_be_wasm_push_alu(Ins, 131, 113, Fx, Mc, Acc)),
        ("l.or")(xa_be_wasm_push_alu(Ins, 132, 114, Fx, Mc, Acc)),
        ("l.xor")(xa_be_wasm_push_alu(Ins, 133, 115, Fx, Mc, Acc)),
        (("l.eq")("l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge"))(begin
            R = xa_be_wasm_push_cmp(Op, Args, nil, Fx, Mc, Acc),
            [al_car(R), al_cdr(R), 127]
        end),
        (("l.shl")("l.shr", "l.sar"))(begin
            R0 = xa_be_wasm_op(al_nth(0, Args), 126, nil, Fx, Mc, Acc),
            Zm = xa_be_wasm_zmask(Dt),
            A1 = case ((Op =:= "l.shr") andalso (not (Zm =:= nil orelse Zm =:= []))) of
                true -> case (Zm == 4294967295) of
                    true -> [173 | al_cons(167, al_car(R0))];
                    false -> al_cons(131, xa_obj_wasm_i64_const(Zm, al_car(R0)))
                end;
                false -> case ((Op =:= "l.sar") andalso (not (Zm =:= nil orelse Zm =:= []))) of
                    true -> xa_be_wasm_wrap(Dt, al_car(R0));
                    false -> al_car(R0)
                end
            end,
            R1 = xa_be_wasm_op(al_nth(1, Args), 126, nil, Fx, al_cdr(R0), A1),
            Opc = case (Op =:= "l.shl") of
                true -> 134;
                false -> case (Op =:= "l.shr") of
                    true -> 136;
                    false -> 135
                end
            end,
            [xa_be_wasm_wrap(Dt, al_cons(Opc, al_car(R1))), al_cdr(R1), 126]
        end),
        (("l.fadd")("l.fsub", "l.fmul", "l.fdiv"))(begin
            F32p = (Dt =:= "f32"),
            Vt = case al_truthy(F32p) of
                true -> 125;
                false -> 124
            end,
            R_1 = xa_be_wasm_op2(Args, Vt, Fx, Mc, Acc),
            Opc_1 = xa_be_wasm_str_case(
                Op,
                ("l.fadd")(case al_truthy(F32p) of
                    true -> 146;
                    false -> 160
                end),
                ("l.fsub")(case al_truthy(F32p) of
                    true -> 147;
                    false -> 161
                end),
                ("l.fmul")(case al_truthy(F32p) of
                    true -> 148;
                    false -> 162
                end),
                else_(
                    case al_truthy(F32p) of
                        true -> 149;
                        false -> 163
                    end
                )
            ),
            [al_cons(Opc_1, al_car(R_1)), al_cdr(R_1), Vt]
        end),
        (("l.val.bits")("l.ptr.to.i64", "l.i64.to.ptr", "l.val.from.i64", "h.refine"))(begin
            Vt_1 = xa_be_wasm_vt(Dt),
            R_2 = xa_be_wasm_op(al_car(Args), Vt_1, nil, Fx, Mc, Acc),
            [al_car(R_2), al_cdr(R_2), Vt_1]
        end),
        ("l.fix.word")(begin
            R_3 = xa_be_wasm_op(al_car(Args), 126, nil, Fx, Mc, Acc),
            [
                case (not al_null(xa_air_v_get_attr(xa_air_inst_attrs(Ins), "tag0"))) of
                    true -> al_car(R_3);
                    false -> al_cons(131, xa_obj_wasm_i64_const(-8, al_car(R_3)))
                end,
                al_cdr(R_3),
                126
            ]
        end),
        ("l.tag")(begin
            R_4 = xa_be_wasm_op(al_car(Args), 126, nil, Fx, Mc, Acc),
            [
                al_cons(124, xa_obj_wasm_i64_const(xa_air_v_op_arg1(al_nth(1, Args)), al_car(R_4))),
                al_cdr(R_4),
                126
            ]
        end),
        ("l.addr")(begin
            R_5 = xa_be_wasm_op(al_car(Args), 126, nil, Fx, Mc, Acc),
            [al_cons(131, xa_obj_wasm_i64_const(-8, al_car(R_5))), al_cdr(R_5), 126]
        end),
        ("l.select")(begin
            Vt_2 = xa_be_wasm_vt(Dt),
            R0_1 = xa_be_wasm_op(al_nth(1, Args), Vt_2, nil, Fx, Mc, Acc),
            R1_1 = xa_be_wasm_op(al_nth(2, Args), Vt_2, nil, Fx, al_cdr(R0_1), al_car(R0_1)),
            R2 = xa_be_wasm_op(al_nth(0, Args), 127, nil, Fx, al_cdr(R1_1), al_car(R1_1)),
            [xa_obj_wasm_select(al_car(R2)), al_cdr(R2), Vt_2]
        end),
        ("l.rotr32")(begin
            R0_2 = xa_be_wasm_op(al_nth(0, Args), 127, nil, Fx, Mc, Acc),
            R1_2 = xa_be_wasm_op(al_nth(1, Args), 127, nil, Fx, al_cdr(R0_2), al_car(R0_2)),
            [
                [case (Dt =:= "i32") of
                    true -> 172;
                    false -> 173
                end | al_cons(120, al_car(R1_2))],
                al_cdr(R1_2),
                126
            ]
        end),
        ("l.alloca")(begin
            Off = maps:get(Dn, maps:get("alloca", Fx, nil), nil),
            [
                case (Off == 0) of
                    true -> xa_be_wasm_asm(Acc, lget(maps:get("tlow", Fx, nil)), Op(173));
                    false -> xa_be_wasm_asm(Acc, lget(maps:get("tlow", Fx, nil)), Op(173), i64(Off), Op(124))
                end,
                Mc,
                126
            ]
        end),
        ("l.sym.addr")(begin
            Lbl = al_str(xa_air_v_op_arg1(al_car(Args))),
            Fnm = xa_be_wasm_code_lbl_name(Lbl, Mc),
            [
                case (Fnm =:= nil orelse Fnm =:= []) of
                    true -> xa_be_wasm_addr64(Lbl, 0, Acc);
                    false -> al_cons([tslot, Fnm], Acc)
                end,
                Mc,
                126
            ]
        end),
        (("v.add")("v.sub", "v.mul", "v.div", "v.min", "v.max", "v.and", "v.or", "v.xor", "v.cmpeq", "v.cmpgt"))(begin
            R_6 = xa_be_wasm_push_vbin(Ins, Op, Fx, Mc, Acc),
            [al_car(R_6), al_cdr(R_6), 123]
        end),
        ("v.sqrt")(begin
            R_7 = xa_be_wasm_push_vsqrt(Ins, Fx, Mc, Acc),
            [al_car(R_7), al_cdr(R_7), 123]
        end),
        else_(xa_be_wasm_push_unary(Ins, Op, Fx, Mc, Acc))
    ),
    al_cons(xa_be_wasm_conv(al_nth(2, Res), Want, al_nth(0, Res)), al_nth(1, Res)).

%% Count `local.get` (32), `local.set` (33), and `local.tee` (34) occurrences per local in a resolved body.
% local
xa_be_wasm_peep_count(Xs, Gc, Sc, Tc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Gc, Sc, Tc];
        false -> case al_pairp(al_car(Xs)) of
            true -> xa_be_wasm_peep_count(al_cdr(Xs), Gc, Sc, Tc);
            false -> case (al_car(Xs) =:= 32) of
                true -> R = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                Idx = al_car(R),
                C = maps:get(Idx, Gc, nil),
                xa_be_wasm_peep_count(
                    al_cdr(R),
                    al_put(Gc, Idx, case (C =:= nil orelse C =:= []) of
                        true -> 1;
                        false -> al_wrap((C + 1))
                    end),
                    Sc,
                    Tc
                );
                false -> case (al_car(Xs) =:= 33) of
                    true -> R_1 = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                    Idx_1 = al_car(R_1),
                    C_1 = maps:get(Idx_1, Sc, nil),
                    xa_be_wasm_peep_count(
                        al_cdr(R_1),
                        Gc,
                        al_put(Sc, Idx_1, case (C_1 =:= nil orelse C_1 =:= []) of
                            true -> 1;
                            false -> al_wrap((C_1 + 1))
                        end),
                        Tc
                    );
                    false -> case (al_car(Xs) =:= 34) of
                        true -> R_2 = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                        Idx_2 = al_car(R_2),
                        C_2 = maps:get(Idx_2, Tc, nil),
                        xa_be_wasm_peep_count(
                            al_cdr(R_2),
                            Gc,
                            Sc,
                            al_put(Tc, Idx_2, case (C_2 =:= nil orelse C_2 =:= []) of
                                true -> 1;
                                false -> al_wrap((C_2 + 1))
                            end)
                        );
                        false -> xa_be_wasm_peep_count(al_car(xa_obj_wasm_pp_copy_imm(al_car(Xs), al_cdr(Xs), nil)), Gc, Sc, Tc)
                    end
                end
            end
        end
    end.

%% Wave 2 outlined compact helper stub specs (registered at low indices < 128 for 2-byte calls).
xa_be_wasm_diet_stub_specs() ->
    [
        ["__wasm_pro_nat", ["i32"], nil, [127], nil],
        ["__wasm_pro_nat_ng", ["i32"], nil, [127], nil],
        ["__wasm_epi_ssp", ["i32"], nil, [127], nil],
        ["__wasm_pro_ssp384", nil, nil, nil, nil],
        ["__wasm_pro_ssp384_ng", nil, nil, nil, nil],
        ["__wasm_epi_ssp384", nil, nil, nil, nil],
        ["__wasm_ld32", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld32_o", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_st32", ["i64", "i64"], nil, [126, 126], nil],
        ["__wasm_st32_o", ["i64", "i64", "i64"], nil, [126, 126, 126], nil],
        ["__wasm_ld64_x8", ["i64", "i64", "i64"], ["i64"], [126, 126, 126], [126]],
        ["__wasm_st64_x8", ["i64", "i64", "i64", "i64"], nil, [126, 126, 126, 126], nil],
        ["__wasm_ld64_x8_11", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_st64_x8_11", ["i64", "i64", "i64"], nil, [126, 126, 126], nil],
        ["__wasm_ld32_x4", ["i64", "i64", "i64"], ["i64"], [126, 126, 126], [126]],
        ["__wasm_st32_x4", ["i64", "i64", "i64", "i64"], nil, [126, 126, 126, 126], nil],
        ["__wasm_ld32_x4_11", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_st32_x4_11", ["i64", "i64", "i64"], nil, [126, 126, 126], nil],
        ["__wasm_ld8u", ["i64"], ["i64"], [126], [126]],
        ["__wasm_ld8u_o", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_ld8_x1_14", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_ld8u_x1_14", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_ld8_x1_11", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_ld8u_x1_11", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_st8_x1_11", ["i64", "i64", "i64"], nil, [126, 126, 126], nil],
        ["__wasm_st8_x1_19", ["i64", "i64", "i64"], nil, [126, 126, 126], nil],
        ["__wasm_tag1_ne", ["i64"], ["i32"], [126], [127]],
        ["__wasm_tag1_eq", ["i64"], ["i32"], [126], [127]],
        ["__wasm_tag5_ne", ["i64"], ["i32"], [126], [127]],
        ["__wasm_tag5_eq", ["i64"], ["i32"], [126], [127]],
        ["__wasm_tag2_ne", ["i64"], ["i32"], [126], [127]],
        ["__wasm_tag2_eq", ["i64"], ["i32"], [126], [127]],
        ["__wasm_vec_wr", ["i64"], ["i64"], [126], [126]],
        ["__wasm_shl3_ovf", ["i64"], ["i32", "i64"], [126], [127, 126]],
        ["__wasm_shl3_ok", ["i64"], ["i32", "i64"], [126], [127, 126]],
        ["__wasm_sdiv", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_udiv", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_srem", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_urem", ["i64", "i64"], ["i64"], [126, 126], [126]],
        ["__wasm_f64_to_i64", ["f64"], ["i64"], [124], [126]],
        ["__wasm_memcpy", ["i64", "i64", "i64"], nil, [126, 126, 126], nil],
        ["__wasm_memset", ["i64", "i32", "i64"], nil, [126, 127, 126], nil],
        ["__wasm_chk32", ["i64"], ["i32"], [126], [127]],
        ["__wasm_chk32_off", ["i64", "i64"], ["i32"], [126, 126], [127]],
        [
            "rt_wasm_qs_unpack",
            ["i32", "i32", "i32", "i32", "i32", "i32"],
            nil,
            [127, 127, 127, 127, 127, 127],
            nil
        ],
        ["__wasm_r0", nil, ["i64"], nil, [126]],
        ["__wasm_r1", nil, ["i64"], nil, [126]],
        ["__wasm_r2", nil, ["i64"], nil, [126]],
        ["__wasm_r3", nil, ["i64"], nil, [126]],
        ["__wasm_r4", nil, ["i64"], nil, [126]],
        ["__wasm_r5", nil, ["i64"], nil, [126]],
        ["__wasm_r6", nil, ["i64"], nil, [126]],
        ["__wasm_r7", nil, ["i64"], nil, [126]],
        ["__wasm_r8", nil, ["i64"], nil, [126]],
        ["__wasm_r9", nil, ["i64"], nil, [126]],
        ["__wasm_r10", nil, ["i64"], nil, [126]],
        ["__wasm_r11", nil, ["i64"], nil, [126]],
        ["__wasm_r12", nil, ["i64"], nil, [126]],
        ["__wasm_r13", nil, ["i64"], nil, [126]],
        ["__wasm_r14", nil, ["i64"], nil, [126]],
        ["__wasm_r15", nil, ["i64"], nil, [126]],
        ["__wasm_w0", ["i64"], nil, [126], nil],
        ["__wasm_w1", ["i64"], nil, [126], nil],
        ["__wasm_w2", ["i64"], nil, [126], nil],
        ["__wasm_w3", ["i64"], nil, [126], nil],
        ["__wasm_w4", ["i64"], nil, [126], nil],
        ["__wasm_w5", ["i64"], nil, [126], nil],
        ["__wasm_w6", ["i64"], nil, [126], nil],
        ["__wasm_w7", ["i64"], nil, [126], nil],
        ["__wasm_w8", ["i64"], nil, [126], nil],
        ["__wasm_w9", ["i64"], nil, [126], nil],
        ["__wasm_w10", ["i64"], nil, [126], nil],
        ["__wasm_w11", ["i64"], nil, [126], nil],
        ["__wasm_w12", ["i64"], nil, [126], nil],
        ["__wasm_w13", ["i64"], nil, [126], nil],
        ["__wasm_w14", ["i64"], nil, [126], nil],
        ["__wasm_w15", ["i64"], nil, [126], nil],
        ["__wasm_r01", nil, ["i64", "i64"], nil, [126, 126]],
        ["__wasm_r012", nil, ["i64", "i64", "i64"], nil, [126, 126, 126]],
        ["__wasm_r23", nil, ["i64", "i64"], nil, [126, 126]],
        ["__wasm_w01", ["i64", "i64"], nil, [126, 126], nil],
        ["__wasm_w012", ["i64", "i64", "i64"], nil, [126, 126, 126], nil],
        ["__wasm_w23", ["i64", "i64"], nil, [126, 126], nil]
    ].

%% Body of outlined shadow-stack root load `__wasm_r<k>` `() -> (i64)`: loads `[$g_tsb + 8*k]`.
% local
xa_be_wasm_rslot_body(K) ->
    [nil, xa_be_wasm_asm(nil, gget(xa_be_wasm_g_tsb()), mem(41, 3, al_wrap((8 * K))))].

%% Body of outlined shadow-stack root store `__wasm_w<k>` `(i64) -> ()`: stores `arg0` to `[$g_tsb + 8*k]`.
% local
xa_be_wasm_wslot_body(K) ->
    [nil, xa_be_wasm_asm(nil, gget(xa_be_wasm_g_tsb()), lget(0), mem(55, 3, al_wrap((8 * K))))].

%% Build map `k -> fidx` for outlined shadow-stack load/store helpers (`__wasm_r0..15` / `__wasm_w0..11`).
xa_be_wasm_slot_fidx_map(Pfx, K, Lim, Mc, M) ->
    case (K >= Lim) of
        true -> M;
        false ->
            Info = xa_be_wasm_fn_info((Pfx ++ al_str(K)), Mc),
            xa_be_wasm_slot_fidx_map(
                Pfx,
                al_wrap((K + 1)),
                Lim,
                Mc,
                case (Info =:= nil orelse Info =:= []) of
                    true -> M;
                    false -> al_put(M, K, al_nth(0, Info))
                end
            )
    end.

%% Body of `__wasm_pro_nat` / `__wasm_pro_nat_ng`: `$ssp`-only stack reserve for `N=0, alloca=0, !fp.get` fns.
% local
xa_be_wasm_pro_nat_body(Ng, Mc) ->
    Lim = case al_truthy(Ng) of
        true -> xa_be_wasm_shadow_lo_mc(Mc);
        false -> xa_be_wasm_shadow_soft_mc(Mc)
    end,
    Err = case (al_truthy(Ng) orelse al_null(xa_be_wasm_fn_info("rt_sb_stack_err", Mc))) of
        true -> "rt_wasm_stack_trap";
        false -> "rt_sb_stack_err"
    end,
    [
        [126],
        xa_be_wasm_asm(
            nil,
            gget(xa_be_wasm_g_ssp()),
            lget(0),
            op(173),
            op(125),
            ltee(1),
            i64(Lim),
            op(83),
            trap_if(Err, Mc),
            lget(1),
            gset(xa_be_wasm_g_ssp())
        )
    ].

%% Body of 0-arg `__wasm_pro_ssp384` / `__wasm_pro_ssp384_ng`: fixed 384-byte `$ssp` reserve for small `N=0` fns.
% local
xa_be_wasm_pro_ssp384_body(Ng, Mc) ->
    Lim = case al_truthy(Ng) of
        true -> xa_be_wasm_shadow_lo_mc(Mc);
        false -> xa_be_wasm_shadow_soft_mc(Mc)
    end,
    Err = case (al_truthy(Ng) orelse al_null(xa_be_wasm_fn_info("rt_sb_stack_err", Mc))) of
        true -> "rt_wasm_stack_trap";
        false -> "rt_sb_stack_err"
    end,
    [
        [126],
        xa_be_wasm_asm(
            nil,
            gget(xa_be_wasm_g_ssp()),
            i64(384),
            op(125),
            ltee(0),
            i64(Lim),
            op(83),
            trap_if(Err, Mc),
            lget(0),
            gset(xa_be_wasm_g_ssp())
        )
    ].

%% Bodies of Wave 2 outlined compact helper stubs (`pro_nat`, `ld32`/`st32`, `x8`/`x4`, `div`/`rem`, `f64_to_i64`, `memcpy`/`memset`).
xa_be_wasm_diet_stub_body(Nm, Mc) ->
    xa_be_wasm_str_case(
        Nm,
        ("rt_wasm_qs_unpack")(xa_be_wasm_qs_unpack_body()),
        ("__wasm_r0")(xa_be_wasm_rslot_body(0)),
        ("__wasm_r1")(xa_be_wasm_rslot_body(1)),
        ("__wasm_r2")(xa_be_wasm_rslot_body(2)),
        ("__wasm_r3")(xa_be_wasm_rslot_body(3)),
        ("__wasm_r4")(xa_be_wasm_rslot_body(4)),
        ("__wasm_r5")(xa_be_wasm_rslot_body(5)),
        ("__wasm_r6")(xa_be_wasm_rslot_body(6)),
        ("__wasm_r7")(xa_be_wasm_rslot_body(7)),
        ("__wasm_r8")(xa_be_wasm_rslot_body(8)),
        ("__wasm_r9")(xa_be_wasm_rslot_body(9)),
        ("__wasm_r10")(xa_be_wasm_rslot_body(10)),
        ("__wasm_r11")(xa_be_wasm_rslot_body(11)),
        ("__wasm_r12")(xa_be_wasm_rslot_body(12)),
        ("__wasm_r13")(xa_be_wasm_rslot_body(13)),
        ("__wasm_r14")(xa_be_wasm_rslot_body(14)),
        ("__wasm_r15")(xa_be_wasm_rslot_body(15)),
        ("__wasm_w0")(xa_be_wasm_wslot_body(0)),
        ("__wasm_w1")(xa_be_wasm_wslot_body(1)),
        ("__wasm_w2")(xa_be_wasm_wslot_body(2)),
        ("__wasm_w3")(xa_be_wasm_wslot_body(3)),
        ("__wasm_w4")(xa_be_wasm_wslot_body(4)),
        ("__wasm_w5")(xa_be_wasm_wslot_body(5)),
        ("__wasm_w6")(xa_be_wasm_wslot_body(6)),
        ("__wasm_w7")(xa_be_wasm_wslot_body(7)),
        ("__wasm_w8")(xa_be_wasm_wslot_body(8)),
        ("__wasm_w9")(xa_be_wasm_wslot_body(9)),
        ("__wasm_w10")(xa_be_wasm_wslot_body(10)),
        ("__wasm_w11")(xa_be_wasm_wslot_body(11)),
        ("__wasm_w12")(xa_be_wasm_wslot_body(12)),
        ("__wasm_w13")(xa_be_wasm_wslot_body(13)),
        ("__wasm_w14")(xa_be_wasm_wslot_body(14)),
        ("__wasm_w15")(xa_be_wasm_wslot_body(15)),
        ("__wasm_r01")(xa_be_wasm_rslot2_body(0, 1)),
        ("__wasm_r012")(xa_be_wasm_rslot3_body(0, 1, 2)),
        ("__wasm_r23")(xa_be_wasm_rslot2_body(2, 3)),
        ("__wasm_w01")(xa_be_wasm_wslot2_body(0, 1)),
        ("__wasm_w012")(xa_be_wasm_wslot3_body(0, 1, 2)),
        ("__wasm_w23")(xa_be_wasm_wslot2_body(2, 3)),
        ("__wasm_pro_nat")(xa_be_wasm_pro_nat_body(nil, Mc)),
        ("__wasm_pro_nat_ng")(xa_be_wasm_pro_nat_body(true, Mc)),
        ("__wasm_epi_ssp")([
            nil,
            xa_be_wasm_asm(nil, gget(xa_be_wasm_g_ssp()), lget(0), op(173), op(124), gset(xa_be_wasm_g_ssp()))
        ]),
        ("__wasm_pro_ssp384")(xa_be_wasm_pro_ssp384_body(nil, Mc)),
        ("__wasm_pro_ssp384_ng")(xa_be_wasm_pro_ssp384_body(true, Mc)),
        ("__wasm_epi_ssp384")([nil, xa_be_wasm_asm(nil, gget(xa_be_wasm_g_ssp()), i64(384), op(124), gset(xa_be_wasm_g_ssp()))]),
        ("__wasm_ld32")(xa_be_wasm_ld_k_body(0, 4, 52, 2, Mc)),
        ("__wasm_ld32_o")(xa_be_wasm_ld_o_body(4, 52, 2, Mc)),
        ("__wasm_st32")(xa_be_wasm_st_k_body(0, 4, 62, 2, Mc)),
        ("__wasm_st32_o")(xa_be_wasm_st_o_body(4, 62, 2, Mc)),
        ("__wasm_ld64_x8")(xa_be_wasm_ldx_o_body(3, 8, 41, 3, Mc)),
        ("__wasm_st64_x8")(xa_be_wasm_stx_o_body(3, 8, 55, 3, Mc)),
        ("__wasm_ld64_x8_11")(xa_be_wasm_ldx_k_body(3, 11, 8, 41, 3, Mc)),
        ("__wasm_st64_x8_11")(xa_be_wasm_stx_k_body(3, 11, 8, 55, 3, Mc)),
        ("__wasm_ld32_x4")(xa_be_wasm_ldx_o_body(2, 4, 52, 2, Mc)),
        ("__wasm_st32_x4")(xa_be_wasm_stx_o_body(2, 4, 62, 2, Mc)),
        ("__wasm_ld32_x4_11")(xa_be_wasm_ldx_k_body(2, 11, 4, 52, 2, Mc)),
        ("__wasm_st32_x4_11")(xa_be_wasm_stx_k_body(2, 11, 4, 62, 2, Mc)),
        ("__wasm_ld8u")(xa_be_wasm_ld_k_body(0, 1, 49, 0, Mc)),
        ("__wasm_ld8u_o")(xa_be_wasm_ld_o_body(1, 49, 0, Mc)),
        ("__wasm_ld8_x1_14")(xa_be_wasm_ldx_k_body(0, 14, 1, 48, 0, Mc)),
        ("__wasm_ld8u_x1_14")(xa_be_wasm_ldx_k_body(0, 14, 1, 49, 0, Mc)),
        ("__wasm_ld8_x1_11")(xa_be_wasm_ldx_k_body(0, 11, 1, 48, 0, Mc)),
        ("__wasm_ld8u_x1_11")(xa_be_wasm_ldx_k_body(0, 11, 1, 49, 0, Mc)),
        ("__wasm_st8_x1_11")(xa_be_wasm_stx_k_body(0, 11, 1, 60, 0, Mc)),
        ("__wasm_st8_x1_19")(xa_be_wasm_stx_k_body(0, 19, 1, 60, 0, Mc)),
        ("__wasm_tag1_ne")(xa_be_wasm_tag_chk_body(1, 82)),
        ("__wasm_tag1_eq")(xa_be_wasm_tag_chk_body(1, 81)),
        ("__wasm_tag5_ne")(xa_be_wasm_tag_chk_body(5, 82)),
        ("__wasm_tag5_eq")(xa_be_wasm_tag_chk_body(5, 81)),
        ("__wasm_tag2_ne")(xa_be_wasm_tag_chk_body(2, 82)),
        ("__wasm_tag2_eq")(xa_be_wasm_tag_chk_body(2, 81)),
        ("__wasm_vec_wr")(xa_be_wasm_vec_wr_body(Mc)),
        ("__wasm_shl3_ovf")(xa_be_wasm_shl3_chk_body(82)),
        ("__wasm_shl3_ok")(xa_be_wasm_shl3_chk_body(81)),
        ("__wasm_udiv")([nil, xa_be_wasm_asm(nil, lget(1), op(80), trap_if("rt_div_zero", Mc), lget(0), lget(1), op(128))]),
        ("__wasm_urem")([nil, xa_be_wasm_asm(nil, lget(1), op(80), trap_if("rt_div_zero", Mc), lget(0), lget(1), op(130))]),
        ("__wasm_sdiv")([
            nil,
            xa_be_wasm_asm(
                nil,
                lget(1),
                op(80),
                trap_if("rt_div_zero", Mc),
                lget(1),
                i64(-1),
                op(81),
                nil,
                i64(0),
                lget(0),
                op(125),
                else_(),
                lget(0),
                lget(1),
                op(127),
                end_()
            )
        ]),
        ("__wasm_srem")([
            nil,
            xa_be_wasm_asm(
                nil,
                lget(1),
                op(80),
                trap_if("rt_div_zero", Mc),
                lget(1),
                i64(-1),
                op(81),
                nil,
                i64(0),
                else_(),
                lget(0),
                lget(1),
                op(129),
                end_()
            )
        ]),
        ("__wasm_f64_to_i64")([
            nil,
            xa_be_wasm_asm(
                nil,
                lget(0),
                lget(0),
                op(97),
                lget(0),
                f64b(-4332462841530417152),
                op(102),
                op(113),
                lget(0),
                f64b(4890909195324358656),
                op(99),
                op(113),
                nil,
                lget(0),
                op(176),
                else_(),
                i64(-9223372036854775808),
                end_()
            )
        ]),
        ("__wasm_memcpy")([
            [126],
            xa_be_wasm_asm(
                nil,
                lget(2),
                i64(0),
                op(85),
                nil,
                lget(2),
                gget(xa_be_wasm_g_memlim()),
                op(86),
                trap_if("rt_wasm_oob_trap", Mc),
                gget(xa_be_wasm_g_memlim()),
                lget(2),
                op(125),
                ltee(3),
                lget(0),
                i64(4096),
                op(125),
                op(84),
                trap_if("rt_wasm_oob_trap", Mc),
                lget(1),
                i64(4096),
                op(125),
                lget(3),
                op(86),
                trap_if("rt_wasm_oob_trap", Mc),
                lget(0),
                op(167),
                lget(1),
                op(167),
                lget(2),
                op(167),
                mcopy(),
                end_()
            )
        ]),
        ("__wasm_memset")([
            nil,
            xa_be_wasm_asm(
                nil,
                lget(2),
                i64(0),
                op(85),
                nil,
                lget(2),
                gget(xa_be_wasm_g_memlim()),
                op(86),
                trap_if("rt_wasm_oob_trap", Mc),
                lget(0),
                i64(4096),
                op(125),
                gget(xa_be_wasm_g_memlim()),
                lget(2),
                op(125),
                op(86),
                trap_if("rt_wasm_oob_trap", Mc),
                lget(0),
                op(167),
                lget(1),
                lget(2),
                op(167),
                mfill(),
                end_()
            )
        ]),
        ("__wasm_chk32")([
            nil,
            xa_be_wasm_asm(
                nil,
                lget(0),
                i64(4096),
                op(125),
                gget(xa_be_wasm_g_lim(16)),
                i64(16),
                op(125),
                op(86),
                trap_if("rt_wasm_oob_trap", Mc),
                lget(0),
                op(167)
            )
        ]),
        ("__wasm_chk32_off")([
            nil,
            xa_be_wasm_asm(
                nil,
                lget(0),
                lget(1),
                op(125),
                gget(xa_be_wasm_g_lim(16)),
                i64(16),
                op(125),
                op(86),
                trap_if("rt_wasm_oob_trap", Mc),
                lget(0),
                op(167)
            )
        ]),
        else_(error(("xa-be-wasm: no stub body for " ++ Nm)))
    ).

%% Normalize a division/remainder operand on the Wasm stack to the signed or unsigned width of `dt`.
xa_be_wasm_divrem_norm(Unsigned, Dt, Zm, Acc) ->
    case (al_truthy(Unsigned) andalso al_truthy(Zm)) of
        true -> case (Zm == 4294967295) of
            true -> [173 | al_cons(167, Acc)];
            false -> al_cons(131, xa_obj_wasm_i64_const(Zm, Acc))
        end;
        false -> case ((not al_truthy(Unsigned)) andalso al_truthy(Zm)) of
            true -> xa_be_wasm_wrap(Dt, Acc);
            false -> Acc
        end
    end.

%% Compact division/remainder lowering: inline constant non-zero divisors (3B), else call 2-byte outlined stub.
xa_be_wasm_divrem_diet(Ins, Kind, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    D = al_car(xa_air_inst_dsts(Ins)),
    Dt = xa_be_wasm_tyname(xa_air_v_dst_type(D)),
    Zm = xa_be_wasm_zmask(Dt),
    Unsigned = ((Kind =:= "udiv") orelse (Kind =:= "urem")),
    Bop = al_nth(1, Args),
    ImmK0 = case (xa_air_v_op_tag(Bop) =:= 'imm-i') of
        true -> xa_air_v_op_arg1(Bop);
        false -> nil
    end,
    ImmK = case (not is_number(ImmK0)) of
        true -> nil;
        false -> case (al_truthy(Unsigned) andalso al_truthy(Zm)) of
            true -> al_mod(ImmK0, (Zm + 1));
            false -> case al_truthy(Unsigned) of
                true -> al_mod(ImmK0, 18446744073709551616);
                false -> xa_be_wasm_pconst_wrap(ImmK0, Dt)
            end
        end
    end,
    SafeImm = case is_number(ImmK) of
        true ->
            case (not (ImmK == 0)) of
                true ->
                    case Unsigned of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (not (ImmK == -1))
                    end;
                false -> nil
            end;
        false -> nil
    end,
    StubNm = ("__wasm_" ++ Kind),
    StubInfo = xa_be_wasm_fn_info(StubNm, Mc),
    R0 = xa_be_wasm_op(al_nth(0, Args), 126, nil, Fx, Mc, Acc),
    A0 = xa_be_wasm_divrem_norm(Unsigned, Dt, Zm, al_car(R0)),
    case al_truthy(SafeImm) of
        true -> Opc = xa_be_wasm_str_case(Kind, ("sdiv")(127), ("udiv")(128), ("srem")(129), else_(130)),
        al_cons(xa_be_wasm_set(
    xa_air_v_dst_name(D),
    126,
    Fx,
    xa_be_wasm_wrap(Dt, al_cons(Opc, xa_obj_wasm_i64_const(ImmK, A0)))
), al_cdr(R0));
        false -> case (not (StubInfo =:= nil orelse StubInfo =:= [])) of
            true -> R1 = xa_be_wasm_op(Bop, 126, nil, Fx, al_cdr(R0), A0),
            A1 = xa_be_wasm_divrem_norm(Unsigned, Dt, Zm, al_car(R1)),
            al_cons(xa_be_wasm_set(
    xa_air_v_dst_name(D),
    126,
    Fx,
    xa_be_wasm_wrap(Dt, xa_obj_wasm_call(al_nth(0, StubInfo), A1))
), al_cdr(R1));
            false -> xa_be_wasm_divrem_fallback(Ins, Kind, Fx, Mc, Acc)
        end
    end.

%% Compact `l.loadx` lowering using outlined single-level indexed stubs (`_11`/`_14` fixed-offset and general).
xa_be_wasm_emit_loadx_diet(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Ty = xa_be_wasm_imm_type(Args),
    Rest = case (Ty =:= nil orelse Ty =:= []) of
        true -> Args;
        false -> al_cdr(Args)
    end,
    D = al_car(xa_air_inst_dsts(Ins)),
    Dn = xa_air_v_dst_name(D),
    Dsk = xa_be_wasm_slot_of(Dn, Fx),
    A0 = xa_be_wasm_slot_pre(Dsk, Fx, Acc),
    Mty = case (Ty =:= nil orelse Ty =:= []) of
        true -> xa_be_wasm_tyname(xa_air_v_dst_type(D));
        false -> Ty
    end,
    Scale = al_nth(2, Rest),
    Off = case (xa_list_len(Rest) >= 4) of
        true -> al_nth(3, Rest);
        false -> ['imm-i', 0]
    end,
    Sk = case (xa_air_v_op_tag(Scale) =:= 'imm-i') of
        true -> xa_air_v_op_arg1(Scale);
        false -> 0
    end,
    Ok = case (xa_air_v_op_tag(Off) =:= 'imm-i') of
        true -> xa_air_v_op_arg1(Off);
        false -> nil
    end,
    Spec = xa_be_wasm_ldx_spec_stub(Mty, Sk, Ok, Mc),
    Stub = case (not (Spec =:= nil orelse Spec =:= [])) of
        true -> nil;
        false -> xa_be_wasm_ldx_gen_stub(Mty, Sk, Mc)
    end,
    case (not (Spec =:= nil orelse Spec =:= [])) of
        true -> R0 = xa_be_wasm_op(al_nth(0, Rest), 126, nil, Fx, Mc, A0),
        R1 = xa_be_wasm_op(al_nth(1, Rest), 126, nil, Fx, al_cdr(R0), al_car(R0)),
        al_cons(xa_be_wasm_set_pre(Dn, Dsk, 126, Fx, xa_obj_wasm_call(al_nth(0, Spec), al_car(R1))), al_cdr(R1));
        false -> case (not (Stub =:= nil orelse Stub =:= [])) of
            true -> R0_1 = xa_be_wasm_op(al_nth(0, Rest), 126, nil, Fx, Mc, A0),
            R1_1 = xa_be_wasm_op(al_nth(1, Rest), 126, nil, Fx, al_cdr(R0_1), al_car(R0_1)),
            R2 = xa_be_wasm_op(Off, 126, nil, Fx, al_cdr(R1_1), al_car(R1_1)),
            al_cons(xa_be_wasm_set_pre(Dn, Dsk, 126, Fx, xa_obj_wasm_call(al_nth(0, Stub), al_car(R2))), al_cdr(R2));
            false -> case (not al_null(xa_be_wasm_fn_info("__wasm_chk8", Mc))) of
                true -> R = xa_be_wasm_addrx(
                    al_nth(0, Rest),
                    al_nth(1, Rest),
                    Scale,
                    Off,
                    xa_be_wasm_mem_width(Mty),
                    Fx,
                    Mc,
                    A0
                ),
                al_cons(xa_be_wasm_set_pre(Dn, Dsk, xa_be_wasm_mem_vt(Mty), Fx, xa_be_wasm_load_ty(Mty, al_car(R))), al_cdr(R));
                false -> R_1 = xa_be_wasm_addrx_b(
                    al_nth(0, Rest),
                    al_nth(1, Rest),
                    Scale,
                    Off,
                    xa_be_wasm_mem_width(Mty),
                    Fx,
                    Mc,
                    A0
                ),
                al_cons(xa_be_wasm_set_pre(
    Dn,
    Dsk,
    xa_be_wasm_mem_vt(Mty),
    Fx,
    xa_be_wasm_load_ty_o(Mty, xa_be_wasm_moff(Off), al_car(R_1))
), al_cdr(R_1))
            end
        end
    end.

%% Lower l.fcmp (pred a b) producing b1, directly on the stack for simple IEEE predicates and `ord x x`.
xa_be_wasm_fcmp_diet(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    HasPred = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')),
    P0 = case al_truthy(HasPred) of
        true -> string:lowercase(xa_air_v_op_arg1(al_car(Args)));
        false -> "eq"
    end,
    Pred = xa_be_wasm_str_case(
        P0,
        ("==")("eq"),
        ("!=")("une"),
        ("<")("olt"),
        ("<=")("ole"),
        (">")("ogt"),
        (">=")("oge"),
        else_(P0)
    ),
    Rem = case al_truthy(HasPred) of
        true -> al_cdr(Args);
        false -> Args
    end,
    F32p = ((xa_be_wasm_opty(al_nth(0, Rem), Fx) =:= "f32") orelse
        (xa_be_wasm_opty(al_nth(1, Rem), Fx) =:= "f32")),
    Vt = case al_truthy(F32p) of
        true -> 125;
        false -> 124
    end,
    O = case al_truthy(F32p) of
        true -> -6;
        false -> 0
    end,
    Dn = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
    case ((Pred =:= "eq") orelse
        (Pred =:= "oeq") orelse
        (Pred =:= "ne") orelse
        (Pred =:= "une") orelse
        (Pred =:= "lt") orelse
        (Pred =:= "olt") orelse
        (Pred =:= "gt") orelse
        (Pred =:= "ogt") orelse
        (Pred =:= "le") orelse
        (Pred =:= "ole") orelse
        (Pred =:= "ge") orelse
        (Pred =:= "oge") orelse
        (Pred =:= "ult") orelse
        (Pred =:= "ule") orelse
        (Pred =:= "ugt") orelse
        (Pred =:= "uge")) of
        true -> R = xa_be_wasm_op2(Rem, Vt, Fx, Mc, Acc),
        A2 = xa_be_wasm_str_case(
            Pred,
            (("eq")("oeq"))(al_cons((97 + O), al_car(R))),
            (("ne")("une"))(al_cons((98 + O), al_car(R))),
            (("lt")("olt"))(al_cons((99 + O), al_car(R))),
            (("gt")("ogt"))(al_cons((100 + O), al_car(R))),
            (("le")("ole"))(al_cons((101 + O), al_car(R))),
            (("ge")("oge"))(al_cons((102 + O), al_car(R))),
            ("ult")([69 | al_cons((102 + O), al_car(R))]),
            ("ule")([69 | al_cons((100 + O), al_car(R))]),
            ("ugt")([69 | al_cons((101 + O), al_car(R))]),
            else_([69 | al_cons((99 + O), al_car(R))])
        ),
        al_cons(xa_be_wasm_set(Dn, 127, Fx, A2), al_cdr(R));
        false -> case (((Pred =:= "ord") orelse (Pred =:= "uno")) andalso (al_nth(0, Rem) =:= al_nth(1, Rem))) of
            true -> Tf = case al_truthy(F32p) of
                true -> maps:get("tg", Fx, nil);
                false -> maps:get("tf", Fx, nil)
            end,
            R0 = xa_be_wasm_op(al_nth(0, Rem), Vt, nil, Fx, Mc, Acc),
            A1 = xa_be_wasm_asm(
                al_car(R0),
                ltee(Tf),
                lget(Tf),
                cons(
                    (case (Pred =:= "ord") of
                        true -> 97;
                        false -> 98
                    end + O)
                )
            ),
            al_cons(xa_be_wasm_set(Dn, 127, Fx, A1), al_cdr(R0));
            false -> Tf_1 = case al_truthy(F32p) of
                true -> maps:get("tg", Fx, nil);
                false -> maps:get("tf", Fx, nil)
            end,
            Tf2 = case al_truthy(F32p) of
                true -> maps:get("tg2", Fx, nil);
                false -> maps:get("tf2", Fx, nil)
            end,
            R0_1 = xa_be_wasm_op(al_nth(0, Rem), Vt, nil, Fx, Mc, Acc),
            A0 = xa_obj_wasm_local_set(Tf_1, al_car(R0_1)),
            R1 = xa_be_wasm_op(al_nth(1, Rem), Vt, nil, Fx, al_cdr(R0_1), A0),
            A1_1 = xa_obj_wasm_local_set(Tf2, al_car(R1)),
            Ord = xa_be_wasm_asm(
                nil,
                lget(Tf_1),
                lget(Tf_1),
                cons((97 + O)),
                lget(Tf2),
                lget(Tf2),
                cons((97 + O)),
                cons(113)
            ),
            One = xa_be_wasm_asm(
                nil,
                lget(Tf_1),
                lget(Tf2),
                cons((99 + O)),
                lget(Tf_1),
                lget(Tf2),
                cons((100 + O)),
                cons(114)
            ),
            A2_1 = xa_be_wasm_str_case(
                Pred,
                ("ord")(xa_be_wasm_acc_append(Ord, A1_1)),
                ("uno")(xa_be_wasm_acc_append(al_cons(69, Ord), A1_1)),
                ("one")(xa_be_wasm_acc_append(One, A1_1)),
                ("ueq")(xa_be_wasm_acc_append(al_cons(69, One), A1_1)),
                else_(error(("unsupported on wasm32: fcmp predicate " ++ Pred)))
            ),
            al_cons(xa_be_wasm_set(Dn, 127, Fx, A2_1), al_cdr(R1))
        end
    end.

%% Compact `l.storex` lowering using outlined single-level indexed stubs (`_11`/`_19` fixed-offset and general).
xa_be_wasm_emit_storex_diet(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Ty = xa_be_wasm_imm_type(Args),
    Rest = case (Ty =:= nil orelse Ty =:= []) of
        true -> Args;
        false -> al_cdr(Args)
    end,
    N = xa_list_len(Rest),
    Vop = al_nth(al_wrap((N - 1)), Rest),
    Scale = al_nth(2, Rest),
    Off = case (N >= 5) of
        true -> al_nth(3, Rest);
        false -> ['imm-i', 0]
    end,
    Mty = case (Ty =:= nil orelse Ty =:= []) of
        true -> xa_be_wasm_opty(Vop, Fx);
        false -> Ty
    end,
    Sk = case (xa_air_v_op_tag(Scale) =:= 'imm-i') of
        true -> xa_air_v_op_arg1(Scale);
        false -> 0
    end,
    Ok = case (xa_air_v_op_tag(Off) =:= 'imm-i') of
        true -> xa_air_v_op_arg1(Off);
        false -> nil
    end,
    Spec = xa_be_wasm_stx_spec_stub(Mty, Sk, Ok, Mc),
    Stub = case (not (Spec =:= nil orelse Spec =:= [])) of
        true -> nil;
        false -> xa_be_wasm_stx_gen_stub(Mty, Sk, Mc)
    end,
    case (not (Spec =:= nil orelse Spec =:= [])) of
        true -> R0 = xa_be_wasm_op(al_nth(0, Rest), 126, nil, Fx, Mc, Acc),
        R1 = xa_be_wasm_op(al_nth(1, Rest), 126, nil, Fx, al_cdr(R0), al_car(R0)),
        R2 = xa_be_wasm_op(Vop, 126, nil, Fx, al_cdr(R1), al_car(R1)),
        al_cons(xa_obj_wasm_call(al_nth(0, Spec), al_car(R2)), al_cdr(R2));
        false -> case (not (Stub =:= nil orelse Stub =:= [])) of
            true -> R0_1 = xa_be_wasm_op(al_nth(0, Rest), 126, nil, Fx, Mc, Acc),
            R1_1 = xa_be_wasm_op(al_nth(1, Rest), 126, nil, Fx, al_cdr(R0_1), al_car(R0_1)),
            R2_1 = xa_be_wasm_op(Off, 126, nil, Fx, al_cdr(R1_1), al_car(R1_1)),
            R3 = xa_be_wasm_op(Vop, 126, nil, Fx, al_cdr(R2_1), al_car(R2_1)),
            al_cons(xa_obj_wasm_call(al_nth(0, Stub), al_car(R3)), al_cdr(R3));
            false -> case (not al_null(xa_be_wasm_fn_info("__wasm_chk8", Mc))) of
                true -> R0_2 = xa_be_wasm_addrx(
                    al_nth(0, Rest),
                    al_nth(1, Rest),
                    Scale,
                    Off,
                    xa_be_wasm_mem_width(Mty),
                    Fx,
                    Mc,
                    Acc
                ),
                R1_2 = xa_be_wasm_op(Vop, xa_be_wasm_mem_vt(Mty), nil, Fx, al_cdr(R0_2), al_car(R0_2)),
                al_cons(xa_be_wasm_store_ty(Mty, al_car(R1_2)), al_cdr(R1_2));
                false -> R0_3 = xa_be_wasm_addrx_b(
                    al_nth(0, Rest),
                    al_nth(1, Rest),
                    Scale,
                    Off,
                    xa_be_wasm_mem_width(Mty),
                    Fx,
                    Mc,
                    Acc
                ),
                R1_3 = xa_be_wasm_op(Vop, xa_be_wasm_mem_vt(Mty), nil, Fx, al_cdr(R0_3), al_car(R0_3)),
                al_cons(xa_be_wasm_store_ty_o(Mty, xa_be_wasm_moff(Off), al_car(R1_3)), al_cdr(R1_3))
            end
        end
    end.

%% True when a wide vector instruction `ins` uses only ops Wasm32 SIMD128 can lower after 2x128-bit splitting.
% local
xa_be_wasm_w256_inst_ok_p(Ins, Valtbl, Mc) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Ds = xa_air_inst_dsts(Ins),
    D0 = case (is_list(Ds) andalso Ds =/= []) of
        true -> al_car(Ds);
        false -> nil
    end,
    Dty = case (D0 =:= nil orelse D0 =:= []) of
        true -> nil;
        false -> xa_air_v_dst_type(D0)
    end,
    HasW = case xa_be_a64_v_wide_ty_p(Dty) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_be_a64_v_wide_ops_p(xa_air_inst_args(Ins), Valtbl)
    end,
    case (not al_truthy(HasW)) of
        true -> true;
        false -> case ((Op =:= "v.div") orelse (Op =:= "v.sqrt")) of
            true -> case (is_list(Dty) andalso Dty =/= []) of
                true ->
                    xa_be_wasm_vfl_p(al_str(al_nth(1, Dty)));
                false -> nil
            end;
            false -> case (Op =:= "v.fma") of
                true -> case ((is_list(Dty) andalso Dty =/= []) andalso al_truthy(xa_be_wasm_vfl_p(al_str(al_nth(1, Dty))))) of
                    true -> (not al_null(xa_be_wasm_fn_info(xa_be_wasm_fma_helper((al_str(al_nth(1, Dty)) =:= "f32"), nil), Mc)));
                    false -> true
                end;
                false -> true
            end
        end
    end.

%% Check Wasm32 SIMD128 lowering support across instructions `i..n-1` of one block.
% local
xa_be_wasm_w256_insts_ok_p(Insts, I, N, Valtbl, Mc) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xa_be_wasm_w256_inst_ok_p(xa_air_v_inst_at(Insts, I), Valtbl, Mc)) of
            true -> xa_be_wasm_w256_insts_ok_p(Insts, al_wrap((I + 1)), N, Valtbl, Mc);
            false -> nil
        end
    end.

%% Check Wasm32 SIMD128 lowering support across all blocks `b..nb-1` before 2x128-bit legalization.
% local
xa_be_wasm_w256_blks_ok_p(Blks, B, Nb, Valtbl, Mc) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, B)),
            case al_truthy(xa_be_wasm_w256_insts_ok_p(Insts, 0, xa_air_v_ninsts(Insts), Valtbl, Mc)) of
                true -> xa_be_wasm_w256_blks_ok_p(Blks, al_wrap((B + 1)), Nb, Valtbl, Mc);
                false -> nil
            end
    end.

%% Legalize dual-width `lv-avx2` 256-bit arms into 2x128-bit Wasm32 SIMD128 loops via `xa-be-a64-neon-w256-fn`,
%% failing closed to `xa-air-opt-lv-avx2-strip-fn` on any unsupported op or malformed select.
xa_be_wasm_w256_fn(Fn, Mc) ->
    case (not al_truthy(xa_air_opt_lv_avx2_p(Fn))) of
        true -> Fn;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            case al_truthy(xa_be_wasm_w256_blks_ok_p(Blks, 0, xa_air_v_nblks(Blks), xa_air_fn_valtbl(Fn), Mc)) of
                true -> xa_be_a64_neon_w256_fn(Fn);
                false -> xa_air_opt_lv_avx2_strip_fn(Fn)
            end
    end.

%% True when operand `op` has an i64-backed Wasm representation suitable for offset+16 matching.
% local
xa_be_wasm_vpair_i64_op_p(Op, Lvt) ->
    Tg = xa_air_v_op_tag(Op),
    case (Tg =:= 'imm-i') of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Tg =:= var) of
                true ->
                    begin
                        V = maps:get(xa_air_v_op_arg1(Op), Lvt, nil),
                        ((V =:= nil orelse V =:= []) orelse (V =:= 126))
                    end;
                false -> nil
            end
    end.

%% Collect same-block `v = l.add off0 (imm-i 16)` definitions of i64 type into `m` (`v -> off0`).
% local
xa_be_wasm_vpair_blk_add16(Insts, I, N, Lvt, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            M1 = case ((Op =:= "l.add") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_be_wasm_tyname(xa_air_v_dst_type(al_car(Ds))) =:= "i64") andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args))) of
                true ->
                    A0 = al_nth(0, Args),
                    A1 = al_nth(1, Args),
                    Dn = xa_air_v_dst_name(al_car(Ds)),
                    case ((xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(A1) == 16) andalso
                        al_truthy(xa_be_wasm_vpair_i64_op_p(A0, Lvt))) of
                        true -> al_put(M, Dn, A0);
                        false -> case ((xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(A0) == 16) andalso
                            al_truthy(xa_be_wasm_vpair_i64_op_p(A1, Lvt))) of
                            true -> al_put(M, Dn, A1);
                            false -> M
                        end
                    end;
                false -> M
            end,
            xa_be_wasm_vpair_blk_add16(Insts, al_wrap((I + 1)), N, Lvt, M1)
    end.

%% True when offset `off1` equals `off0 + 16` via immediate arithmetic or a same-block `add16` definition.
% local
xa_be_wasm_vpair_off16_p(Off0, Off1, Add16) ->
    case ((xa_air_v_op_tag(Off0) =:= 'imm-i') andalso (xa_air_v_op_tag(Off1) =:= 'imm-i')) of
        true -> K0 = xa_air_v_op_arg1(Off0),
        K1 = xa_air_v_op_arg1(Off1),
        ((K0 >= -9223372036854775808) andalso (K0 =< 9223372036854775791) andalso (K1 == (K0 + 16)));
        false -> case (xa_air_v_op_tag(Off1) =:= var) of
            true -> Src = maps:get(xa_air_v_op_arg1(Off1), Add16, nil),
            ((not (Src =:= nil orelse Src =:= [])) andalso (Src =:= Off0));
            false -> nil
        end
    end.

%% True when consecutive instructions `ins0` and `ins1` form a fusible 2x128-bit `v.load` or `v.store` pair.
% local
xa_be_wasm_vpair_match_p(Ins0, Ins1, Add16, Valtbl) ->
    Op0 = al_str(xa_air_inst_op(Ins0)),
    Op1 = al_str(xa_air_inst_op(Ins1)),
    A0 = xa_air_inst_args(Ins0),
    A1 = xa_air_inst_args(Ins1),
    case ((Op0 =:= "v.load") andalso (Op1 =:= "v.load")) of
        true -> D0 = al_car(xa_air_inst_dsts(Ins0)),
        D1 = al_car(xa_air_inst_dsts(Ins1)),
        case (al_nth(1, A0) =:= al_nth(1, A1)) of
            true ->
                case al_truthy(xa_be_wasm_vpair_off16_p(al_nth(2, A0), al_nth(2, A1), Add16)) of
                    true ->
                        case al_truthy(xa_be_wasm_v128_ty_p(xa_air_v_dst_type(D0))) of
                            true ->
                                case al_truthy(xa_be_wasm_v128_ty_p(xa_air_v_dst_type(D1))) of
                                    true ->
                                        (not (xa_air_v_dst_name(D0) =:= xa_air_v_dst_name(D1)));
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end;
        false -> case ((Op0 =:= "v.store") andalso (Op1 =:= "v.store")) of
            true -> case (al_nth(1, A0) =:= al_nth(1, A1)) of
                true ->
                    case al_truthy(xa_be_wasm_vpair_off16_p(al_nth(2, A0), al_nth(2, A1), Add16)) of
                        true ->
                            case al_truthy(xa_be_wasm_v128_ty_p(xa_air_v_op_type(al_nth(3, A0), Valtbl))) of
                                true ->
                                    xa_be_wasm_v128_ty_p(xa_air_v_op_type(al_nth(3, A1), Valtbl));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Greedily match adjacent 2x128-bit load/store pairs in block `bi`, recording pair positions and fused `add16` uses.
% local
xa_be_wasm_vpair_scan_insts(Insts, I, N, Bi, Add16, Valtbl, Ppos, Fused) ->
    case (I >= N) of
        true -> al_cons(Ppos, Fused);
        false -> case ((al_wrap((I + 1)) < N) andalso
            al_truthy(xa_be_wasm_vpair_match_p(
                xa_air_v_inst_at(Insts, I),
                xa_air_v_inst_at(Insts, al_wrap((I + 1))),
                Add16,
                Valtbl
            ))) of
            true -> Off1 = al_nth(2, xa_air_inst_args(xa_air_v_inst_at(Insts, al_wrap((I + 1))))),
            V1 = case (xa_air_v_op_tag(Off1) =:= var) of
                true -> xa_air_v_op_arg1(Off1);
                false -> nil
            end,
            Fused1 = case ((not (V1 =:= nil orelse V1 =:= [])) andalso (not al_null(maps:get(V1, Add16, nil)))) of
                true ->
                    C = maps:get(V1, Fused, nil),
                    al_put(Fused, V1, case (C =:= nil orelse C =:= []) of
    true -> 1;
    false -> al_wrap((C + 1))
end);
                false -> Fused
            end,
            xa_be_wasm_vpair_scan_insts(
                Insts,
                al_wrap((I + 2)),
                N,
                Bi,
                Add16,
                Valtbl,
                al_put(Ppos, al_wrap((al_wrap((Bi * 4294967296)) + I)), true),
                Fused1
            );
            false -> xa_be_wasm_vpair_scan_insts(Insts, al_wrap((I + 1)), N, Bi, Add16, Valtbl, Ppos, Fused)
        end
    end.

%% Scan all blocks `bi..nb-1` for paired 2x128-bit accesses, accumulating `(ppos . fused)`.
% local
xa_be_wasm_vpair_scan_blks(Blks, Bi, Nb, Lvt, Valtbl, Ppos, Fused) ->
    case (Bi >= Nb) of
        true -> al_cons(Ppos, Fused);
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, Bi)),
            N = xa_air_v_ninsts(Insts),
            Add16 = xa_be_wasm_vpair_blk_add16(Insts, 0, N, Lvt, #{}),
            R = xa_be_wasm_vpair_scan_insts(Insts, 0, N, Bi, Add16, Valtbl, Ppos, Fused),
            xa_be_wasm_vpair_scan_blks(Blks, al_wrap((Bi + 1)), Nb, Lvt, Valtbl, al_car(R), al_cdr(R))
    end.

%% Select `add16` variables whose every use across the function was absorbed into paired `offset=16` accesses.
% local
xa_be_wasm_vpair_dead(Ks, Fused, Uses, Srm, Slots, Dead) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dead;
        false ->
            K = al_car(Ks),
            Ok = ((maps:get(K, Fused, nil) =:= maps:get(K, Uses, nil)) andalso
                al_null(maps:get(K, Srm, nil)) andalso
                al_null(maps:get(K, Slots, nil))),
            xa_be_wasm_vpair_dead(
                al_cdr(Ks),
                Fused,
                Uses,
                Srm,
                Slots,
                case al_truthy(Ok) of
                    true -> al_put(Dead, K, true);
                    false -> Dead
                end
            )
    end.

%% Plan paired 2x128-bit `v.load`/`v.store` fusion for a function: returns `(cons pair-positions dead-add16-set)`.
xa_be_wasm_vpair_plan(Blks, Nb, Lvt, Valtbl, Uses, Srm, Slots) ->
    R = xa_be_wasm_vpair_scan_blks(Blks, 0, Nb, Lvt, Valtbl, #{}, #{}),
    Fused = al_cdr(R),
    al_cons(al_car(R), xa_be_wasm_vpair_dead(maps:keys(Fused), Fused, Uses, Srm, Slots, #{})).

%% Check a 32-byte vector access span `[base + off, base + off + 32)` once, folding `1..4080` into memarg offsets.
% local
xa_be_wasm_vmem_addr32(Base, Off, Fx, Mc, Acc) ->
    K = case (xa_air_v_op_tag(Off) =:= 'imm-i') of
        true -> xa_air_v_op_arg1(Off);
        false -> 0
    end,
    Ioff = xa_be_wasm_fn_info("__wasm_chk32_off", Mc),
    Ichk = xa_be_wasm_fn_info("__wasm_chk32", Mc),
    case ((not (Ioff =:= nil orelse Ioff =:= [])) andalso (1 =< K) andalso (K =< 4080)) of
        true ->
            R = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
            [xa_obj_wasm_call(al_nth(0, Ioff), xa_obj_wasm_i64_const((4096 - K), al_car(R))), al_cdr(R), K];
        false ->
            R0 = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
            R1 = case ((xa_air_v_op_tag(Off) =:= 'imm-i') andalso (xa_air_v_op_arg1(Off) == 0)) of
                true -> R0;
                false ->
                    R_1 = xa_be_wasm_op(Off, 126, nil, Fx, al_cdr(R0), al_car(R0)),
                    al_cons(al_cons(124, al_car(R_1)), al_cdr(R_1))
            end,
            A = case (not (Ichk =:= nil orelse Ichk =:= [])) of
                true -> xa_obj_wasm_call(al_nth(0, Ichk), al_car(R1));
                false -> xa_be_wasm_chk_addr(32, Fx, al_cdr(R1), al_car(R1))
            end,
            [A, al_cdr(R1), 0]
    end.

%% True when the 32-byte `vpair` access at instruction key `k0` is proven in-bounds by a hoisted loop preheader.
% local
xa_be_wasm_vpair_skip_p(K0, Fx) ->
    Vp1 = maps:get("vp-skip", Fx, nil),
    Sp = maps:get("mchk-span", Fx, nil),
    Vp2 = case (Sp =:= nil orelse Sp =:= []) of
        true -> nil;
        false -> maps:get("vp-skip", Sp, nil)
    end,
    (((not (Vp1 =:= nil orelse Vp1 =:= [])) andalso (not al_null(maps:get(K0, Vp1, nil)))) orelse
        ((not (Vp2 =:= nil orelse Vp2 =:= [])) andalso (not al_null(maps:get(K0, Vp2, nil))))).

%% Emit a fused 2x128-bit `v.load` or `v.store` pair sharing one checked (or preheader-proven) i32 pointer.
xa_be_wasm_emit_vpair(Ins0, Ins1, Bi, Ii, Fx, Mc, Acc) ->
    Op = al_str(xa_air_inst_op(Ins0)),
    A0 = xa_air_inst_args(Ins0),
    A1 = xa_air_inst_args(Ins1),
    Ti = maps:get("ti", Fx, nil),
    Bop = al_nth(1, A0),
    Oop = al_nth(2, A0),
    Skip = maps:get("mchk-skip", Fx, nil),
    K0 = al_wrap((al_wrap((Bi * 4294967296)) + Ii)),
    Unck = ((not (Skip =:= nil orelse Skip =:= [])) andalso
        (not al_null(maps:get(K0, Skip, nil))) andalso
        (not al_null(maps:get(al_wrap((K0 + 1)), Skip, nil)))),
    R0 = case al_truthy(xa_be_wasm_vpair_skip_p(K0, Fx)) of
        true -> Rb = xa_be_wasm_op(Bop, 126, nil, Fx, Mc, Acc),
        Ro = xa_be_wasm_op(Oop, 126, nil, Fx, al_cdr(Rb), xa_obj_wasm_op(167, al_car(Rb))),
        [xa_obj_wasm_op(106, xa_obj_wasm_op(167, al_car(Ro))), al_cdr(Ro), 0];
        false -> case al_truthy(Unck) of
            true -> xa_be_wasm_vmem_addr_unck(Bop, Oop, 4080, Fx, Mc, Acc);
            false -> xa_be_wasm_vmem_addr32(Bop, Oop, Fx, Mc, Acc)
        end
    end,
    Mo = al_nth(2, R0),
    case (Op =:= "v.load") of
        true ->
            D0 = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins0))),
            D1 = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins1))),
            A = begin
                _Th1 = al_nth(0, R0),
                _Th2 = xa_obj_wasm_local_tee(Ti, _Th1),
                _Th3 = xa_be_wasm_load_ty_o("vec", Mo, _Th2),
                _Th4 = xa_be_wasm_set(D0, 123, Fx, _Th3),
                _Th5 = xa_obj_wasm_local_get(Ti, _Th4),
                _Th6 = xa_be_wasm_load_ty_o("vec", al_wrap((Mo + 16)), _Th5),
                xa_be_wasm_set(D1, 123, Fx, _Th6)
            end,
            al_cons(A, al_nth(1, R0));
        false ->
            R1 = xa_be_wasm_op(al_nth(3, A0), 123, nil, Fx, al_nth(1, R0), xa_obj_wasm_local_tee(Ti, al_nth(0, R0))),
            ASt0 = xa_obj_wasm_local_get(Ti, xa_be_wasm_store_ty_o("vec", Mo, al_car(R1))),
            R2 = xa_be_wasm_op(al_nth(3, A1), 123, nil, Fx, al_cdr(R1), ASt0),
            al_cons(xa_be_wasm_store_ty_o("vec", al_wrap((Mo + 16)), al_car(R2)), al_cdr(R2))
    end.

%% True when every predecessor `p` of loop header `h` is either a forward entry `< h` or the loop body `b`.
% local
xa_be_wasm_nloop_preds_ok_p(Ps, H, B) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case ((al_car(Ps) < H) orelse (al_car(Ps) =:= B)) of
            true -> xa_be_wasm_nloop_preds_ok_p(al_cdr(Ps), H, B);
            false -> nil
        end
    end.

%% Detect consecutive 2-block natural loops `(h, h+1)` eligible for a native reducible Wasm `loop ... br 0 ... end`.
% local
xa_be_wasm_nloops_scan(Blks, Bidx, Preds, H, Nb, Hdrs, Bodies) ->
    case (al_wrap((H + 1)) >= Nb) of
        true -> al_cons(Hdrs, Bodies);
        false ->
            B = al_wrap((H + 1)),
            Bh = xa_air_v_blk_at(Blks, H),
            Bb = xa_air_v_blk_at(Blks, B),
            Th = xa_air_blk_term(Bh),
            Tb = xa_air_blk_term(Bb),
            OkT = case (not (Th =:= nil orelse Th =:= [])) of
                true ->
                    case (al_str(xa_air_term_op(Th)) =:= "br") of
                        true ->
                            case al_null(xa_air_blk_params(Bb)) of
                                true ->
                                    case (not (Tb =:= nil orelse Tb =:= [])) of
                                        true ->
                                            case (al_str(xa_air_term_op(Tb)) =:= "jump") of
                                                true ->
                                                    case (maps:get(xa_air_v_op_arg1(al_car(xa_air_term_args(Tb))), Bidx, nil) =:= H) of
                                                        true ->
                                                            case (maps:get(B, Preds, nil) =:= [H]) of
                                                                true ->
                                                                    xa_be_wasm_nloop_preds_ok_p(maps:get(H, Preds, nil), H, B);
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
            case (not al_truthy(OkT)) of
                true -> xa_be_wasm_nloops_scan(Blks, Bidx, Preds, al_wrap((H + 1)), Nb, Hdrs, Bodies);
                false ->
                    Targs = xa_air_term_args(Th),
                    Bt = al_nth(1, Targs),
                    Bf = al_nth(2, Targs),
                    Ti = maps:get(xa_air_v_op_arg1(Bt), Bidx, nil),
                    Fi = maps:get(xa_air_v_op_arg1(Bf), Bidx, nil),
                    IsT = ((Ti =:= B) andalso al_null(xa_air_v_op_arg2(Bt)) andalso ((Fi < H) orelse (Fi > B))),
                    IsF = ((Fi =:= B) andalso al_null(xa_air_v_op_arg2(Bf)) andalso ((Ti < H) orelse (Ti > B))),
                    case (al_truthy(IsT) orelse al_truthy(IsF)) of
                        true ->
                            xa_be_wasm_nloops_scan(
                                Blks,
                                Bidx,
                                Preds,
                                al_wrap((H + 2)),
                                Nb,
                                al_put(Hdrs, H, al_cons(B, IsT)),
                                al_put(Bodies, B, H)
                            );
                        false -> xa_be_wasm_nloops_scan(Blks, Bidx, Preds, al_wrap((H + 1)), Nb, Hdrs, Bodies)
                    end
            end
    end.

%% Plan native reducible 2-block Wasm loops for a function: returns `(cons hdr-map body-map)`.
xa_be_wasm_nloops(Blks, Infos, Bidx, Nb) ->
    xa_be_wasm_nloops_scan(Blks, Bidx, xa_be_wasm_ssync_preds(Infos, 0, Nb, #{}), 0, Nb, #{}, #{}).

%% Emit the header branch of a native 2-block loop, exiting out of `loop` (depth +1/+2) and falling through to body `h+1`.
xa_be_wasm_emit_nloop_br(Tm, Bi, Fx, Mc, Acc) ->
    Args = xa_air_term_args(Tm),
    C0 = al_nth(0, Args),
    Bt = al_nth(1, Args),
    Bf = al_nth(2, Args),
    BodyIsT = al_cdr(maps:get(Bi, maps:get("nloop-hdr", Fx, nil), nil)),
    Ex = case al_truthy(BodyIsT) of
        true -> Bf;
        false -> Bt
    end,
    J = xa_be_wasm_edge_idx(Ex, Fx),
    case ((J > Bi) andalso al_null(xa_air_v_op_arg2(Ex))) of
        true ->
            R0 = xa_be_wasm_push_br_cond(C0, BodyIsT, Fx, Mc, Acc),
            al_cons(xa_be_wasm_brif(Ex, Bi, 1, Fx, al_car(R0)), al_cdr(R0));
        false ->
            R0_1 = xa_be_wasm_push_br_cond(C0, BodyIsT, Fx, Mc, Acc),
            R1 = xa_be_wasm_edge(Ex, Bi, 2, Fx, al_cdr(R0_1), xa_obj_wasm_if(64, al_car(R0_1))),
            al_cons(xa_obj_wasm_end(al_car(R1)), al_cdr(R1))
    end.

%% Emit the back-edge jump of a native 2-block loop body directly to its enclosing `loop` (`br 0`).
xa_be_wasm_emit_nloop_back(Tm, H, Fx, Mc, Acc) ->
    R = xa_be_wasm_edge_copy(al_car(xa_air_term_args(Tm)), H, Fx, Mc, Acc),
    al_cons(xa_obj_wasm_br(0, al_car(R)), al_cdr(R)).

%% True when forward Wasm byte list `bs` contains contiguous 4-byte sequence `(b0 b1 b2 b3)`.
% local
xa_be_wasm_bytes_has4_p(Bs, B0, B1, B2, B3) ->
    case ((Bs =:= nil orelse Bs =:= []) orelse
        al_null(al_cdr(Bs)) orelse
        al_null(al_cdr(al_cdr(Bs))) orelse
        al_null(al_cdr(al_cdr(al_cdr(Bs))))) of
        true -> nil;
        false -> case ((al_nth(0, Bs) =:= B0) andalso
            (al_nth(1, Bs) =:= B1) andalso
            (al_nth(2, Bs) =:= B2) andalso
            (al_nth(3, Bs) =:= B3)) of
            true -> true;
            false -> xa_be_wasm_bytes_has4_p(al_cdr(Bs), B0, B1, B2, B3)
        end
    end.

%% True when forward Wasm byte list `bs` contains contiguous 3-byte sequence `(b0 b1 b2)`.
% local
xa_be_wasm_bytes_has3_p(Bs, B0, B1, B2) ->
    case ((Bs =:= nil orelse Bs =:= []) orelse al_null(al_cdr(Bs)) orelse al_null(al_cdr(al_cdr(Bs)))) of
        true -> nil;
        false -> case ((al_nth(0, Bs) =:= B0) andalso (al_nth(1, Bs) =:= B1) andalso (al_nth(2, Bs) =:= B2)) of
            true -> true;
            false -> xa_be_wasm_bytes_has3_p(al_cdr(Bs), B0, B1, B2)
        end
    end.

%% Minimal `f32` `v.div` + `v.sqrt` AIR-L module verifying `f32x4.div` (231) and `f32x4.sqrt` (227) emission.
% local
xa_be_wasm_f32_divsqrt_src() ->
    ("(air-module wasm_f32_ds\n" ++ "  (func f32_ds ((d val ((kind f32-vec))) (a val ((kind f32-vec))) (b val ((kind f32-vec)))) -> (val)\n" ++ "    (attrs (effects read write) loop-opt)\n" ++ "    (block entry ((d val ((kind f32-vec))) (a val ((kind f32-vec))) (b val ((kind f32-vec))))\n" ++ "      (= (va (vec f32 4)) (v.load (type (vec f32 4)) a (i 11)))\n" ++ "      (= (vb (vec f32 4)) (v.load (type (vec f32 4)) b (i 11)))\n" ++ "      (= (vs (vec f32 4)) (v.sqrt va))\n" ++ "      (= (vr (vec f32 4)) (v.div vs vb))\n" ++ "      (v.store (type (vec f32 4)) d (i 11) vr)\n" ++ "      (ret d))))\n").

%% Minimal dual-width `lv-avx2` f64 add map fixture for `xa-be-wasm-w256-selftest`.
% local
xa_be_wasm_w256_st_src() ->
    ("(air-module wasm_w256\n" ++ "  (func w256_add ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64)) -> (val)\n" ++ "    (attrs (effects read write div sync) loop-opt)\n" ++ "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (b val ((kind f64-vec))) (n i64))\n" ++ "      (= (l4 i64) (l.sub n (i 4))) (= (l2 i64) (l.sub n (i 2))) (jump sel))\n" ++ "    (block sel () (attrs lv-avx2) (= (hx b1) (l.cpu.has (sym avx2-fma))) (br hx (h4 (i 0)) (h2 (i 0))))\n" ++ "    (block h4 ((i4 i64)) (attrs loop-header) (= (c4 b1) (l.le i4 l4)) (br c4 b4 vz))\n" ++ "    (block b4 () (= (s4 i64) (l.shl i4 (i 3))) (= (o4 i64) (l.add s4 (i 11)))\n" ++ "      (= (va (vec f64 4)) (v.load (type (vec f64 4)) a o4)) (= (vb (vec f64 4)) (v.load (type (vec f64 4)) b o4))\n" ++ "      (= (vr (vec f64 4)) (v.add va vb)) (v.store (type (vec f64 4)) d o4 vr) (= (n4 i64) (l.add i4 (i 4))) (jump h4 n4))\n" ++ "    (block vz () (v.zeroupper) (jump done i4))\n" ++ "    (block h2 ((i2 i64)) (attrs loop-header) (= (c2 b1) (l.le i2 l2)) (br c2 b2 (done i2)))\n" ++ "    (block b2 () (= (s2 i64) (l.shl i2 (i 3))) (= (o2 i64) (l.add s2 (i 11)))\n" ++ "      (= (va2 (vec f64 2)) (v.load (type (vec f64 2)) a o2)) (= (vb2 (vec f64 2)) (v.load (type (vec f64 2)) b o2))\n" ++ "      (= (vr2 (vec f64 2)) (v.add va2 vb2)) (v.store (type (vec f64 2)) d o2 vr2) (= (n2 i64) (l.add i2 (i 2))) (jump h2 n2))\n" ++ "    (block done ((ix i64)) (ret d))))\n").

%% Mismatched-exit `lv-avx2` fixture (`vz` exits to `done`, `h2` exits to `done2`): must fail closed to 128-bit strip.
% local
xa_be_wasm_w256_bad_src() ->
    ("(air-module wasm_w256_bad\n" ++ "  (func w256_bad ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (n i64)) -> (val)\n" ++ "    (attrs (effects read write div sync) loop-opt)\n" ++ "    (block entry ((d val ((kind f64-vec))) (a val ((kind f64-vec))) (n i64))\n" ++ "      (= (l4 i64) (l.sub n (i 4))) (= (l2 i64) (l.sub n (i 2))) (jump sel))\n" ++ "    (block sel () (attrs lv-avx2) (= (hx b1) (l.cpu.has (sym avx2-fma))) (br hx (h4 (i 0)) (h2 (i 0))))\n" ++ "    (block h4 ((i4 i64)) (attrs loop-header) (= (c4 b1) (l.le i4 l4)) (br c4 b4 vz))\n" ++ "    (block b4 () (= (s4 i64) (l.shl i4 (i 3))) (= (o4 i64) (l.add s4 (i 11)))\n" ++ "      (= (va (vec f64 4)) (v.load (type (vec f64 4)) a o4)) (v.store (type (vec f64 4)) d o4 va) (= (n4 i64) (l.add i4 (i 4))) (jump h4 n4))\n" ++ "    (block vz () (v.zeroupper) (jump done i4))\n" ++ "    (block h2 ((i2 i64)) (attrs loop-header) (= (c2 b1) (l.le i2 l2)) (br c2 b2 (done2 i2)))\n" ++ "    (block b2 () (= (s2 i64) (l.shl i2 (i 3))) (= (o2 i64) (l.add s2 (i 11)))\n" ++ "      (= (va2 (vec f64 2)) (v.load (type (vec f64 2)) a o2)) (v.store (type (vec f64 2)) d o2 va2) (= (n2 i64) (l.add i2 (i 2))) (jump h2 n2))\n" ++ "    (block done ((ix i64)) (ret d))\n" ++ "    (block done2 ((iy i64)) (ret a))))\n").

%% Unit self-test for Wasm32 2x128-bit SIMD128 legalization, `offset=16` fusion, fail-closed bad-exit, and f32 div/sqrt.
xa_be_wasm_w256_selftest() ->
    Infos = al_put(al_put(al_put(al_put(#{}, "rt_wasm_oob_trap", [0]), "__wasm_chk16", [1]), "__wasm_chk32", [2]), "__wasm_chk32_off", [3]),
    Mc = al_put(al_put(#{}, "nogc", #{}), "fns", Infos),
    Pr = xa_air_parse_str(xa_be_wasm_w256_st_src()),
    Fn0 = case al_truthy(al_car(Pr)) of
        true -> al_car(xa_air_mod_funcs(al_cdr(Pr)));
        false -> nil
    end,
    Fn1 = case (Fn0 =:= nil orelse Fn0 =:= []) of
        true -> nil;
        false -> xa_be_wasm_w256_fn(Fn0, Mc)
    end,
    Rec = case (Fn1 =:= nil orelse Fn1 =:= []) of
        true -> nil;
        false -> al_car(xa_be_wasm_compile_fn(Fn0, nil, nil, nil, Mc))
    end,
    Body = case (Rec =:= nil orelse Rec =:= []) of
        true -> nil;
        false -> lists:reverse(al_nth(4, Rec))
    end,
    HasLd16 = xa_be_wasm_bytes_has4_p(Body, 253, 0, 4, 16),
    HasSt16 = xa_be_wasm_bytes_has4_p(Body, 253, 11, 4, 16),
    HasNloop = xa_be_wasm_bytes_has3_p(Body, 12, 0, 11),
    Bpr = xa_air_parse_str(xa_be_wasm_w256_bad_src()),
    Bfn0 = case al_truthy(al_car(Bpr)) of
        true -> al_car(xa_air_mod_funcs(al_cdr(Bpr)));
        false -> nil
    end,
    Bfn1 = case (Bfn0 =:= nil orelse Bfn0 =:= []) of
        true -> nil;
        false -> xa_be_wasm_w256_fn(Bfn0, Mc)
    end,
    BadOk = ((not (Bfn1 =:= nil orelse Bfn1 =:= [])) andalso
        (not al_truthy(xa_air_opt_lv_avx2_p(Bfn1))) andalso
        al_null(maps:get("h4", xa_air_fn_blkidx(Bfn1), nil))),
    Dpr = xa_air_parse_str(xa_be_wasm_f32_divsqrt_src()),
    Dfn0 = case al_truthy(al_car(Dpr)) of
        true -> al_car(xa_air_mod_funcs(al_cdr(Dpr)));
        false -> nil
    end,
    Drec = case (Dfn0 =:= nil orelse Dfn0 =:= []) of
        true -> nil;
        false -> al_car(xa_be_wasm_compile_fn(Dfn0, nil, nil, nil, Mc))
    end,
    Dbody = case (Drec =:= nil orelse Drec =:= []) of
        true -> nil;
        false -> lists:reverse(al_nth(4, Drec))
    end,
    HasF32Sqrt = xa_be_wasm_bytes_has3_p(Dbody, 253, 227, 1),
    HasF32Div = xa_be_wasm_bytes_has3_p(Dbody, 253, 231, 1),
    Ok = case (not (Fn1 =:= nil orelse Fn1 =:= [])) of
        true ->
            case (not al_truthy(xa_air_opt_lv_avx2_p(Fn1))) of
                true ->
                    case al_truthy(HasLd16) of
                        true ->
                            case al_truthy(HasSt16) of
                                true ->
                                    case al_truthy(HasNloop) of
                                        true ->
                                            case al_truthy(BadOk) of
                                                true ->
                                                    case al_truthy(HasF32Sqrt) of true -> HasF32Div; false -> nil end;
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
    case al_truthy(Ok) of
        true -> true;
        false ->
            error(("wasm-w256 selftest: " ++ format_sexp(
    [
        ld16,
        HasLd16,
        st16,
        HasSt16,
        nloop,
        HasNloop,
        bad,
        BadOk,
        'f32-sqrt',
        HasF32Sqrt,
        'f32-div',
        HasF32Div
    ]
)))
    end.

%% CLI entry point for `xa-be-wasm-w256-selftest` (`--call xa-be-wasm-w256-selftest-cli`).
% !caps: !io
xa_be_wasm_w256_selftest_cli() ->
    xa_be_wasm_w256_selftest(),
    print("[PASS] wasm32 2x128 SIMD128 legalization, offset=16 fusion, native loop, bad-exit & f32 div/sqrt"),
    0.

%% Count SSA var uses in operand worklist `stk` into map `uc` (100% tail-recursive).
% local
xa_be_wasm_gd_use_ops(Stk, Uc) ->
    case (not (is_list(Stk) andalso Stk =/= [])) of
        true -> Uc;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xa_be_wasm_gd_use_ops(Rem, Uc);
                false -> case (al_car(X) =:= var) of
                    true -> Vn = al_nth(1, X),
                    C = maps:get(Vn, Uc, nil),
                    xa_be_wasm_gd_use_ops(
                        Rem,
                        al_put(Uc, Vn, case (C =:= nil orelse C =:= []) of
                            true -> 1;
                            false -> al_wrap((C + 1))
                        end)
                    );
                    false -> case (al_car(X) =:= 'blk-ref') of
                        true -> xa_be_wasm_gd_use_ops(al_cons(al_nth(2, X), Rem), Uc);
                        false -> case is_atom(al_car(X)) of
                            true -> xa_be_wasm_gd_use_ops(al_cons(al_cdr(X), Rem), Uc);
                            false -> xa_be_wasm_gd_use_ops([al_car(X) | al_cons(al_cdr(X), Rem)], Uc)
                        end
                    end
                end
            end
    end.

%% Count SSA var uses across instructions `i..n-1` into map `uc`.
% local
xa_be_wasm_gd_use_insts(Insts, I, N, Uc) ->
    case (I >= N) of
        true -> Uc;
        false ->
            xa_be_wasm_gd_use_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_be_wasm_gd_use_ops(xa_air_inst_args(xa_air_v_inst_at(Insts, I)), Uc)
            )
    end.

%% Count SSA var uses and build `bmap` (`blk-name -> blk`) across `blks[bi..nb-1]`.
xa_be_wasm_gd_scan_blks(Blks, Bi, Nb, Bmap, Uc) ->
    case (Bi >= Nb) of
        true -> al_cons(Bmap, Uc);
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Insts = xa_air_blk_insts(B),
            Uc1 = xa_be_wasm_gd_use_insts(Insts, 0, xa_air_v_ninsts(Insts), Uc),
            Tm = xa_air_blk_term(B),
            Uc2 = case (Tm =:= nil orelse Tm =:= []) of
                true -> Uc1;
                false -> xa_be_wasm_gd_use_ops(xa_air_term_args(Tm), Uc1)
            end,
            xa_be_wasm_gd_scan_blks(Blks, al_wrap((Bi + 1)), Nb, al_put(Bmap, xa_air_blk_name(B), B), Uc2)
    end.

%% Return single destination var name of instruction `ins`, or nil.
xa_be_wasm_gd_dst(Ins) ->
    Ds = xa_air_inst_dsts(Ins),
    case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
        true -> xa_air_v_dst_name(al_car(Ds));
        false -> nil
    end.

%% True when `dm[dlbl]` is the canonical `"Runtime type error\n"` string.
% local
xa_be_wasm_gd_is_rtype_err_p(Dlbl, Dm) ->
    E = case (Dm =:= nil orelse Dm =:= []) of
        true -> nil;
        false -> maps:get(Dlbl, Dm, nil)
    end,
    ((is_list(E) andalso E =/= []) andalso
        (al_nth(0, E) =:= "string") andalso
        (al_nth(1, E) =:= "Runtime type error\n")).

%% Return `(list v bv av cv K)` if `insts[ni-3..ni-1]` is `(l.val.bits v) / (l.and bv 7) / (l.eq av K)`, else nil.
xa_be_wasm_gd_tag_tail(Insts, Ni) ->
    case (Ni < 3) of
        true -> nil;
        false ->
            I0 = xa_air_v_inst_at(Insts, al_wrap((Ni - 3))),
            I1 = xa_air_v_inst_at(Insts, al_wrap((Ni - 2))),
            I2 = xa_air_v_inst_at(Insts, al_wrap((Ni - 1))),
            Bv = xa_be_wasm_gd_dst(I0),
            Av = xa_be_wasm_gd_dst(I1),
            Cv = xa_be_wasm_gd_dst(I2),
            A0 = xa_air_inst_args(I0),
            A1 = xa_air_inst_args(I1),
            A2 = xa_air_inst_args(I2),
            case (al_truthy(Bv) andalso
                al_truthy(Av) andalso
                al_truthy(Cv) andalso
                (al_str(xa_air_inst_op(I0)) =:= "l.val.bits") andalso
                (is_list(A0) andalso A0 =/= []) andalso
                (xa_air_v_op_tag(al_car(A0)) =:= var) andalso
                (al_str(xa_air_inst_op(I1)) =:= "l.and") andalso
                (xa_list_len(A1) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A1)) =:= Bv) andalso
                (xa_air_v_op_tag(al_nth(1, A1)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, A1)) =:= 7) andalso
                (al_str(xa_air_inst_op(I2)) =:= "l.eq") andalso
                (xa_list_len(A2) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A2)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A2)) =:= Av) andalso
                (xa_air_v_op_tag(al_nth(1, A2)) =:= 'imm-i')) of
                true -> [xa_air_v_op_arg1(al_car(A0)), Bv, Av, Cv, xa_air_v_op_arg1(al_nth(1, A2))];
                false -> nil
            end
    end.

%% Return `imm-data` label if `eb` is a 0-param non-handler block doing `h.const (imm-data K)` + `trap user_str`, else nil.
xa_be_wasm_gd_err_str(Eb) ->
    case ((Eb =:= nil orelse Eb =:= []) orelse
        al_pairp(xa_air_blk_params(Eb)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Eb), "handler"))) of
        true -> nil;
        false ->
            Is = xa_air_blk_insts(Eb),
            Tm = xa_air_blk_term(Eb),
            case ((xa_air_v_ninsts(Is) =:= 1) andalso
                (not (Tm =:= nil orelse Tm =:= [])) andalso
                (al_str(xa_air_term_op(Tm)) =:= "trap")) of
                true ->
                    I0 = xa_air_v_inst_at(Is, 0),
                    Dn = xa_be_wasm_gd_dst(I0),
                    A0 = xa_air_inst_args(I0),
                    Ta = xa_air_term_args(Tm),
                    case (al_truthy(Dn) andalso
                        (al_str(xa_air_inst_op(I0)) =:= "h.const") andalso
                        (is_list(A0) andalso A0 =/= []) andalso
                        (xa_air_v_op_tag(al_car(A0)) =:= 'imm-data') andalso
                        (xa_list_len(Ta) =:= 2) andalso
                        (al_str(xa_air_v_op_arg1(al_nth(0, Ta))) =:= "user_str") andalso
                        (xa_air_v_op_tag(al_nth(1, Ta)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(1, Ta)) =:= Dn)) of
                        true -> xa_air_v_op_arg1(al_car(A0));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when `blk` is a 0-param non-handler block with 0 instructions whose terminator is `(jump (blk-ref tgt nil))`.
% local
xa_be_wasm_gd_jump_only_p(Blk, Tgt) ->
    case (not (Blk =:= nil orelse Blk =:= [])) of
        true ->
            case al_null(xa_air_blk_params(Blk)) of
                true ->
                    case (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"))) of
                        true ->
                            case (xa_air_v_ninsts(xa_air_blk_insts(Blk)) =:= 0) of
                                true ->
                                    begin
                                        Tm = xa_air_blk_term(Blk),
                                        Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "jump")) of
                                            true -> xa_air_term_args(Tm);
                                            false -> nil
                                        end,
                                        ((xa_list_len(Ta) =:= 1) andalso
                                            (al_car(al_car(Ta)) =:= 'blk-ref') andalso
                                            (al_nth(1, al_car(Ta)) =:= Tgt) andalso
                                            al_null(al_nth(2, al_car(Ta))))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Return `b_len_name` if `b_sub` is the exact `sub == 104` guard for `v` -> `err` (accepting `-O2` direct collapse,
%% `-O1` post-CFG-collapse `b_s152 -> (jump err)`, or legacy `b_s120 -> b_s152` chains), else nil.
% local
xa_be_wasm_gd_match_sub104(BSub, V, Err, Bmap, Uc) ->
    case ((BSub =:= nil orelse BSub =:= []) orelse
        al_pairp(xa_air_blk_params(BSub)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(BSub), "handler")) orelse
        (not (xa_air_v_ninsts(xa_air_blk_insts(BSub)) =:= 3))) of
        true -> nil;
        false ->
            Is = xa_air_blk_insts(BSub),
            Tm = xa_air_blk_term(BSub),
            I0 = xa_air_v_inst_at(Is, 0),
            I1 = xa_air_v_inst_at(Is, 1),
            I2 = xa_air_v_inst_at(Is, 2),
            Hv = xa_be_wasm_gd_dst(I0),
            Sv = xa_be_wasm_gd_dst(I1),
            C1 = xa_be_wasm_gd_dst(I2),
            A0 = xa_air_inst_args(I0),
            A1 = xa_air_inst_args(I1),
            A2 = xa_air_inst_args(I2),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "br")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            Svu = case (Sv =:= nil orelse Sv =:= []) of
                true -> 0;
                false -> maps:get(Sv, Uc, nil)
            end,
            case (al_truthy(Hv) andalso
                al_truthy(Sv) andalso
                al_truthy(C1) andalso
                (maps:get(Hv, Uc, nil) =:= 1) andalso
                (maps:get(C1, Uc, nil) =:= 1) andalso
                (al_str(xa_air_inst_op(I0)) =:= "l.load") andalso
                (xa_list_len(A0) =:= 3) andalso
                (xa_air_v_op_arg1(al_nth(0, A0)) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, A0)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, A0)) =:= V) andalso
                (xa_air_v_op_tag(al_nth(2, A0)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, A0)) =:= -5) andalso
                (al_str(xa_air_inst_op(I1)) =:= "l.and") andalso
                (xa_list_len(A1) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A1)) =:= Hv) andalso
                (xa_air_v_op_tag(al_nth(1, A1)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, A1)) =:= 248) andalso
                (al_str(xa_air_inst_op(I2)) =:= "l.eq") andalso
                (xa_list_len(A2) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A2)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A2)) =:= Sv) andalso
                (xa_air_v_op_tag(al_nth(1, A2)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, A2)) =:= 104) andalso
                (xa_list_len(Ta) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Ta)) =:= C1) andalso
                al_null(al_nth(2, al_nth(1, Ta))) andalso
                al_null(al_nth(2, al_nth(2, Ta)))) of
                true ->
                    OkNm = al_nth(1, al_nth(1, Ta)),
                    F1 = al_nth(1, al_nth(2, Ta)),
                    case ((Svu =:= 1) andalso
                        ((F1 =:= Err) orelse al_truthy(xa_be_wasm_gd_jump_only_p(maps:get(F1, Bmap, nil), Err)))) of
                        true -> OkNm;
                        false -> case ((Svu =:= 2) orelse (Svu =:= 3)) of
                            true -> B120 = maps:get(F1, Bmap, nil),
                            case ((not (B120 =:= nil orelse B120 =:= [])) andalso
                                al_null(xa_air_blk_params(B120)) andalso
                                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(B120), "handler"))) andalso
                                (xa_air_v_ninsts(xa_air_blk_insts(B120)) =:= 1) andalso
                                (not al_null(xa_air_blk_term(B120)))) of
                                true ->
                                    J0 = xa_air_v_inst_at(xa_air_blk_insts(B120), 0),
                                    C2 = xa_be_wasm_gd_dst(J0),
                                    Ja = xa_air_inst_args(J0),
                                    Jtm = xa_air_blk_term(B120),
                                    Jop = al_str(xa_air_term_op(Jtm)),
                                    Jta = xa_air_term_args(Jtm),
                                    Eq120 = case al_truthy(C2) of
                                        true ->
                                            ((al_str(xa_air_inst_op(J0)) =:= "l.eq") andalso
                                                (xa_list_len(Ja) =:= 2) andalso
                                                (xa_air_v_op_tag(al_nth(0, Ja)) =:= var) andalso
                                                (xa_air_v_op_arg1(al_nth(0, Ja)) =:= Sv) andalso
                                                (xa_air_v_op_tag(al_nth(1, Ja)) =:= 'imm-i') andalso
                                                (xa_air_v_op_arg1(al_nth(1, Ja)) =:= 120));
                                        false -> nil
                                    end,
                                    JmpErr = case al_truthy(Eq120) of
                                        true ->
                                            ((Svu =:= 2) andalso
                                                al_null(maps:get(C2, Uc, nil)) andalso
                                                (Jop =:= "jump") andalso
                                                (xa_list_len(Jta) =:= 1) andalso
                                                (al_car(al_car(Jta)) =:= 'blk-ref') andalso
                                                (al_nth(1, al_car(Jta)) =:= Err) andalso
                                                al_null(al_nth(2, al_car(Jta))));
                                        false -> nil
                                    end,
                                    F2 = case (al_truthy(Eq120) andalso
                                        (maps:get(C2, Uc, nil) =:= 1) andalso
                                        (Jop =:= "br") andalso
                                        (xa_list_len(Jta) =:= 3) andalso
                                        (xa_air_v_op_tag(al_nth(0, Jta)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(0, Jta)) =:= C2) andalso
                                        (al_nth(1, al_nth(1, Jta)) =:= Err) andalso
                                        al_null(al_nth(2, al_nth(1, Jta))) andalso
                                        al_null(al_nth(2, al_nth(2, Jta)))) of
                                        true -> al_nth(1, al_nth(2, Jta));
                                        false -> nil
                                    end,
                                    case al_truthy(JmpErr) of
                                        true -> OkNm;
                                        false -> case (F2 =:= nil orelse F2 =:= []) of
                                            true -> nil;
                                            false -> case (Svu =:= 2) of
                                                true -> case ((F2 =:= Err) orelse al_truthy(xa_be_wasm_gd_jump_only_p(maps:get(F2, Bmap, nil), Err))) of
                                                    true -> OkNm;
                                                    false -> nil
                                                end;
                                                false -> B152 = maps:get(F2, Bmap, nil),
                                                case ((not (B152 =:= nil orelse B152 =:= [])) andalso
                                                    al_null(xa_air_blk_params(B152)) andalso
                                                    (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(B152), "handler"))) andalso
                                                    (xa_air_v_ninsts(xa_air_blk_insts(B152)) =:= 1) andalso
                                                    (al_str(xa_air_term_op(xa_air_blk_term(B152))) =:= "br")) of
                                                    true ->
                                                        K0 = xa_air_v_inst_at(xa_air_blk_insts(B152), 0),
                                                        C3 = xa_be_wasm_gd_dst(K0),
                                                        Ka = xa_air_inst_args(K0),
                                                        Kta = xa_air_term_args(xa_air_blk_term(B152)),
                                                        case (al_truthy(C3) andalso
                                                            (maps:get(C3, Uc, nil) =:= 1) andalso
                                                            (al_str(xa_air_inst_op(K0)) =:= "l.eq") andalso
                                                            (xa_list_len(Ka) =:= 2) andalso
                                                            (xa_air_v_op_tag(al_nth(0, Ka)) =:= var) andalso
                                                            (xa_air_v_op_arg1(al_nth(0, Ka)) =:= Sv) andalso
                                                            (xa_air_v_op_tag(al_nth(1, Ka)) =:= 'imm-i') andalso
                                                            (xa_air_v_op_arg1(al_nth(1, Ka)) =:= 152) andalso
                                                            (xa_list_len(Kta) =:= 3) andalso
                                                            (xa_air_v_op_tag(al_nth(0, Kta)) =:= var) andalso
                                                            (xa_air_v_op_arg1(al_nth(0, Kta)) =:= C3) andalso
                                                            (al_nth(1, al_nth(1, Kta)) =:= Err) andalso
                                                            al_null(al_nth(2, al_nth(1, Kta))) andalso
                                                            (al_nth(1, al_nth(2, Kta)) =:= Err) andalso
                                                            al_null(al_nth(2, al_nth(2, Kta)))) of
                                                            true -> OkNm;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end
                                            end
                                        end
                                    end;
                                false -> nil
                            end;
                            false -> nil
                        end
                    end;
                false -> nil
            end
    end.

%% Match struct guard tail `(b_len -> b_tag -> ok)` for `v` and `err` (supporting both `l.shl 3 + l.eq` and `-O2`
%% strength-reduced unshifted `l.eq`); return `(list len_fx sym ok)` or nil.
% local
xa_be_wasm_gd_match_struct(BLen, V, Err, Bmap, Uc) ->
    Ni = case ((BLen =:= nil orelse BLen =:= []) orelse
        al_pairp(xa_air_blk_params(BLen)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(BLen), "handler"))) of
        true -> -1;
        false -> xa_air_v_ninsts(xa_air_blk_insts(BLen))
    end,
    case ((not (Ni =:= 3)) andalso (not (Ni =:= 2))) of
        true -> nil;
        false ->
            Is = xa_air_blk_insts(BLen),
            Tm = xa_air_blk_term(BLen),
            I0 = xa_air_v_inst_at(Is, 0),
            A0 = xa_air_inst_args(I0),
            Lv = xa_be_wasm_gd_dst(I0),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "br")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            LenFx = case (al_truthy(Lv) andalso
                (maps:get(Lv, Uc, nil) =:= 1) andalso
                (al_str(xa_air_inst_op(I0)) =:= "l.load") andalso
                (xa_list_len(A0) =:= 3) andalso
                (xa_air_v_op_arg1(al_nth(0, A0)) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, A0)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, A0)) =:= V) andalso
                (xa_air_v_op_tag(al_nth(2, A0)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, A0)) =:= 3) andalso
                (xa_list_len(Ta) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
                al_null(al_nth(2, al_nth(1, Ta))) andalso
                (al_nth(1, al_nth(2, Ta)) =:= Err) andalso
                al_null(al_nth(2, al_nth(2, Ta)))) of
                true ->
                    case (Ni =:= 3) of
                        true ->
                            I1 = xa_air_v_inst_at(Is, 1),
                            I2 = xa_air_v_inst_at(Is, 2),
                            Lfx = xa_be_wasm_gd_dst(I1),
                            Cl = xa_be_wasm_gd_dst(I2),
                            A1 = xa_air_inst_args(I1),
                            A2 = xa_air_inst_args(I2),
                            case (al_truthy(Lfx) andalso
                                al_truthy(Cl) andalso
                                (maps:get(Lfx, Uc, nil) =:= 1) andalso
                                (maps:get(Cl, Uc, nil) =:= 1) andalso
                                (al_str(xa_air_inst_op(I1)) =:= "l.shl") andalso
                                (xa_list_len(A1) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, A1)) =:= Lv) andalso
                                (xa_air_v_op_tag(al_nth(1, A1)) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(1, A1)) =:= 3) andalso
                                (al_str(xa_air_inst_op(I2)) =:= "l.eq") andalso
                                (xa_list_len(A2) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, A2)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, A2)) =:= Lfx) andalso
                                (xa_air_v_op_tag(al_nth(1, A2)) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(0, Ta)) =:= Cl)) of
                                true ->
                                    C = xa_air_v_op_arg1(al_nth(1, A2)),
                                    case (is_number(C) andalso (not is_float(C))) of
                                        true -> C;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false ->
                            I1_1 = xa_air_v_inst_at(Is, 1),
                            Cl_1 = xa_be_wasm_gd_dst(I1_1),
                            A1_1 = xa_air_inst_args(I1_1),
                            Rl = case (xa_list_len(A1_1) =:= 2) of
                                true -> xa_air_v_op_arg1(al_nth(1, A1_1));
                                false -> nil
                            end,
                            case (al_truthy(Cl_1) andalso
                                (maps:get(Cl_1, Uc, nil) =:= 1) andalso
                                (al_str(xa_air_inst_op(I1_1)) =:= "l.eq") andalso
                                (xa_list_len(A1_1) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, A1_1)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, A1_1)) =:= Lv) andalso
                                (xa_air_v_op_tag(al_nth(1, A1_1)) =:= 'imm-i') andalso
                                is_number(Rl) andalso
                                (not is_float(Rl)) andalso
                                (Rl >= 0) andalso
                                (Rl =< 144115188075855871) andalso
                                (xa_air_v_op_arg1(al_nth(0, Ta)) =:= Cl_1)) of
                                true -> al_wrap((Rl bsl 3));
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            case (not (LenFx =:= nil orelse LenFx =:= [])) of
                true ->
                    Bt = maps:get(al_nth(1, al_nth(1, Ta)), Bmap, nil),
                    case ((not (Bt =:= nil orelse Bt =:= [])) andalso
                        al_null(xa_air_blk_params(Bt)) andalso
                        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Bt), "handler"))) andalso
                        (xa_air_v_ninsts(xa_air_blk_insts(Bt)) =:= 5) andalso
                        (al_str(xa_air_term_op(xa_air_blk_term(Bt))) =:= "br")) of
                        true ->
                            Tis = xa_air_blk_insts(Bt),
                            Tta = xa_air_term_args(xa_air_blk_term(Bt)),
                            T0 = xa_air_v_inst_at(Tis, 0),
                            T1 = xa_air_v_inst_at(Tis, 1),
                            T2 = xa_air_v_inst_at(Tis, 2),
                            T3 = xa_air_v_inst_at(Tis, 3),
                            T4 = xa_air_v_inst_at(Tis, 4),
                            Tv = xa_be_wasm_gd_dst(T0),
                            Sv = xa_be_wasm_gd_dst(T1),
                            Tb = xa_be_wasm_gd_dst(T2),
                            Sb = xa_be_wasm_gd_dst(T3),
                            Ct = xa_be_wasm_gd_dst(T4),
                            case (al_truthy(Tv) andalso
                                al_truthy(Sv) andalso
                                al_truthy(Tb) andalso
                                al_truthy(Sb) andalso
                                al_truthy(Ct) andalso
                                (maps:get(Tv, Uc, nil) =:= 1) andalso
                                (maps:get(Sv, Uc, nil) =:= 1) andalso
                                (maps:get(Tb, Uc, nil) =:= 1) andalso
                                (maps:get(Sb, Uc, nil) =:= 1) andalso
                                (maps:get(Ct, Uc, nil) =:= 1) andalso
                                (al_str(xa_air_inst_op(T0)) =:= "l.load") andalso
                                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(T0))) =:= "val") andalso
                                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(T0))) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(T0))) =:= V) andalso
                                (xa_air_v_op_tag(al_nth(2, xa_air_inst_args(T0))) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(2, xa_air_inst_args(T0))) =:= 11) andalso
                                (al_str(xa_air_inst_op(T1)) =:= "h.const") andalso
                                (xa_air_v_op_tag(al_car(xa_air_inst_args(T1))) =:= 'imm-sym') andalso
                                (al_str(xa_air_inst_op(T2)) =:= "l.val.bits") andalso
                                (xa_air_v_op_arg1(al_car(xa_air_inst_args(T2))) =:= Tv) andalso
                                (al_str(xa_air_inst_op(T3)) =:= "l.val.bits") andalso
                                (xa_air_v_op_arg1(al_car(xa_air_inst_args(T3))) =:= Sv) andalso
                                (al_str(xa_air_inst_op(T4)) =:= "l.eq") andalso
                                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(T4))) =:= Tb) andalso
                                (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(T4))) =:= Sb) andalso
                                (xa_list_len(Tta) =:= 3) andalso
                                (xa_air_v_op_tag(al_nth(0, Tta)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, Tta)) =:= Ct) andalso
                                al_null(al_nth(2, al_nth(1, Tta))) andalso
                                (al_nth(1, al_nth(2, Tta)) =:= Err) andalso
                                al_null(al_nth(2, al_nth(2, Tta)))) of
                                true -> [LenFx, xa_air_v_op_arg1(al_car(xa_air_inst_args(T1))), al_nth(1, al_nth(1, Tta))];
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Match ADT guard tail `(b_len -> b_t0 -> b_lo -> b_hi -> ok)` for `v` and `err` (supporting `-O1` `l.ge lfx 8`
%% and `-O2` strength-reduced `l.ge lv 1` with or without live `lfx`/`lv`); return `(list lfx-or-nil lo_w hi_w ok lv-or-nil)` or nil.
% local
xa_be_wasm_gd_match_adt(BLen, V, Err, Bmap, Uc) ->
    Ni = case ((BLen =:= nil orelse BLen =:= []) orelse
        al_pairp(xa_air_blk_params(BLen)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(BLen), "handler"))) of
        true -> -1;
        false -> xa_air_v_ninsts(xa_air_blk_insts(BLen))
    end,
    case ((not (Ni =:= 3)) andalso (not (Ni =:= 2))) of
        true -> nil;
        false ->
            Is = xa_air_blk_insts(BLen),
            Tm = xa_air_blk_term(BLen),
            I0 = xa_air_v_inst_at(Is, 0),
            A0 = xa_air_inst_args(I0),
            Lv = xa_be_wasm_gd_dst(I0),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "br")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            LenOk = case al_truthy(Lv) of
                true ->
                    ((al_str(xa_air_inst_op(I0)) =:= "l.load") andalso
                        (xa_list_len(A0) =:= 3) andalso
                        (xa_air_v_op_arg1(al_nth(0, A0)) =:= "i64") andalso
                        (xa_air_v_op_tag(al_nth(1, A0)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(1, A0)) =:= V) andalso
                        (xa_air_v_op_tag(al_nth(2, A0)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(2, A0)) =:= 3) andalso
                        (xa_list_len(Ta) =:= 3) andalso
                        (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
                        al_null(al_nth(2, al_nth(1, Ta))) andalso
                        (al_nth(1, al_nth(2, Ta)) =:= Err) andalso
                        al_null(al_nth(2, al_nth(2, Ta))));
                false -> nil
            end,
            LvU = case al_truthy(Lv) of
                true -> maps:get(Lv, Uc, nil);
                false -> 0
            end,
            LfxRes = case (not al_truthy(LenOk)) of
                true -> nil;
                false -> case (Ni =:= 3) of
                    true -> I1 = xa_air_v_inst_at(Is, 1),
                    I2 = xa_air_v_inst_at(Is, 2),
                    Lfx = xa_be_wasm_gd_dst(I1),
                    Cl = xa_be_wasm_gd_dst(I2),
                    A1 = xa_air_inst_args(I1),
                    A2 = xa_air_inst_args(I2),
                    case (al_truthy(Lfx) andalso
                        al_truthy(Cl) andalso
                        (maps:get(Cl, Uc, nil) =:= 1) andalso
                        (al_str(xa_air_inst_op(I1)) =:= "l.shl") andalso
                        (xa_list_len(A1) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, A1)) =:= Lv) andalso
                        (xa_air_v_op_tag(al_nth(1, A1)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, A1)) =:= 3) andalso
                        (al_str(xa_air_inst_op(I2)) =:= "l.ge") andalso
                        (xa_list_len(A2) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, A2)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, A2)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(0, Ta)) =:= Cl)) of
                        true ->
                            case ((xa_air_v_op_arg1(al_nth(0, A2)) =:= Lfx) andalso
                                (xa_air_v_op_arg1(al_nth(1, A2)) =:= 8) andalso
                                (LvU >= 1)) of
                                true -> al_cons(Lfx, case (LvU > 1) of
    true -> Lv;
    false -> nil
end);
                                false -> case ((xa_air_v_op_arg1(al_nth(0, A2)) =:= Lv) andalso
                                    (xa_air_v_op_arg1(al_nth(1, A2)) =:= 1) andalso
                                    (LvU >= 2)) of
                                    true -> al_cons(Lfx, case (LvU > 2) of
    true -> Lv;
    false -> nil
end);
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end;
                    false -> I1_1 = xa_air_v_inst_at(Is, 1),
                    Cl_1 = xa_be_wasm_gd_dst(I1_1),
                    A1_1 = xa_air_inst_args(I1_1),
                    case (al_truthy(Cl_1) andalso
                        (LvU >= 1) andalso
                        (maps:get(Cl_1, Uc, nil) =:= 1) andalso
                        (al_str(xa_air_inst_op(I1_1)) =:= "l.ge") andalso
                        (xa_list_len(A1_1) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, A1_1)) =:= var) andalso
                        (xa_air_v_op_arg1(al_nth(0, A1_1)) =:= Lv) andalso
                        (xa_air_v_op_tag(al_nth(1, A1_1)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, A1_1)) =:= 1) andalso
                        (xa_air_v_op_arg1(al_nth(0, Ta)) =:= Cl_1)) of
                        true ->
                            al_cons(nil, case (LvU > 1) of
    true -> Lv;
    false -> nil
end);
                        false -> nil
                    end
                end
            end,
            case (not (LfxRes =:= nil orelse LfxRes =:= [])) of
                true ->
                    Lfx_1 = al_car(LfxRes),
                    LiveLv = al_cdr(LfxRes),
                    Bt0 = maps:get(al_nth(1, al_nth(1, Ta)), Bmap, nil),
                    case ((not (Bt0 =:= nil orelse Bt0 =:= [])) andalso
                        al_null(xa_air_blk_params(Bt0)) andalso
                        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Bt0), "handler"))) andalso
                        (xa_air_v_ninsts(xa_air_blk_insts(Bt0)) =:= 4) andalso
                        (al_str(xa_air_term_op(xa_air_blk_term(Bt0))) =:= "br")) of
                        true ->
                            Tis = xa_air_blk_insts(Bt0),
                            Tta = xa_air_term_args(xa_air_blk_term(Bt0)),
                            T0 = xa_air_v_inst_at(Tis, 0),
                            T1 = xa_air_v_inst_at(Tis, 1),
                            T2 = xa_air_v_inst_at(Tis, 2),
                            T3 = xa_air_v_inst_at(Tis, 3),
                            Tv = xa_be_wasm_gd_dst(T0),
                            Tb = xa_be_wasm_gd_dst(T1),
                            TaV = xa_be_wasm_gd_dst(T2),
                            Ct0 = xa_be_wasm_gd_dst(T3),
                            CseCt = case al_truthy(Ct0) of true -> (maps:get(Ct0, Uc, nil) =:= 4); false -> nil end,
                            Lb1Ct = case al_truthy(Ct0) of true -> (maps:get(Ct0, Uc, nil) =:= 1); false -> nil end,
                            Blo = case (al_truthy(Tv) andalso
                                al_truthy(Tb) andalso
                                al_truthy(TaV) andalso
                                al_truthy(Ct0) andalso
                                (maps:get(Tv, Uc, nil) =:= 4) andalso
                                (maps:get(Tb, Uc, nil) =:= 4) andalso
                                ((al_truthy(CseCt) andalso (maps:get(TaV, Uc, nil) =:= 2)) orelse
                                    (al_truthy(Lb1Ct) andalso
                                        ((maps:get(TaV, Uc, nil) =:= 3) orelse (maps:get(TaV, Uc, nil) =:= 4)))) andalso
                                (al_str(xa_air_inst_op(T0)) =:= "l.load") andalso
                                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(T0))) =:= "val") andalso
                                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(T0))) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(T0))) =:= V) andalso
                                (xa_air_v_op_tag(al_nth(2, xa_air_inst_args(T0))) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(2, xa_air_inst_args(T0))) =:= 11) andalso
                                (al_str(xa_air_inst_op(T1)) =:= "l.val.bits") andalso
                                (xa_air_v_op_arg1(al_car(xa_air_inst_args(T1))) =:= Tv) andalso
                                (al_str(xa_air_inst_op(T2)) =:= "l.and") andalso
                                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(T2))) =:= Tb) andalso
                                (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(T2))) =:= 7) andalso
                                (al_str(xa_air_inst_op(T3)) =:= "l.eq") andalso
                                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(T3))) =:= TaV) andalso
                                (xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(T3))) =:= 0) andalso
                                (xa_list_len(Tta) =:= 3) andalso
                                (xa_air_v_op_tag(al_nth(0, Tta)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(0, Tta)) =:= Ct0) andalso
                                al_null(al_nth(2, al_nth(1, Tta))) andalso
                                al_null(al_nth(2, al_nth(2, Tta)))) of
                                true -> maps:get(al_nth(1, al_nth(1, Tta)), Bmap, nil);
                                false -> nil
                            end,
                            case ((not (Blo =:= nil orelse Blo =:= [])) andalso
                                al_null(xa_air_blk_params(Blo)) andalso
                                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blo), "handler"))) andalso
                                (xa_air_v_ninsts(xa_air_blk_insts(Blo)) =:= 1) andalso
                                (al_str(xa_air_term_op(xa_air_blk_term(Blo))) =:= "br")) of
                                true ->
                                    Lo0 = xa_air_v_inst_at(xa_air_blk_insts(Blo), 0),
                                    Clo = xa_be_wasm_gd_dst(Lo0),
                                    Lota = xa_air_term_args(xa_air_blk_term(Blo)),
                                    LoW = xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Lo0))),
                                    LoFa = case (xa_list_len(Lota) =:= 3) of
                                        true -> al_nth(2, al_nth(2, Lota));
                                        false -> nil
                                    end,
                                    Bhi = case (al_truthy(Clo) andalso
                                        (maps:get(Clo, Uc, nil) =:= 1) andalso
                                        (al_str(xa_air_inst_op(Lo0)) =:= "l.ge") andalso
                                        (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Lo0))) =:= Tb) andalso
                                        (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Lo0))) =:= 'imm-i') andalso
                                        is_number(LoW) andalso
                                        (not is_float(LoW)) andalso
                                        (LoW >= 0) andalso
                                        (LoW =< 1152921504606846975) andalso
                                        ((LoW band 7) =:= 0) andalso
                                        (xa_list_len(Lota) =:= 3) andalso
                                        (xa_air_v_op_arg1(al_nth(0, Lota)) =:= Clo) andalso
                                        al_null(al_nth(2, al_nth(1, Lota))) andalso
                                        al_truthy(case al_truthy(CseCt) of
                                            true ->
                                                ((xa_list_len(LoFa) =:= 1) andalso
                                                    (xa_air_v_op_tag(al_car(LoFa)) =:= var) andalso
                                                    (xa_air_v_op_arg1(al_car(LoFa)) =:= Ct0));
                                            false -> (LoFa =:= nil orelse LoFa =:= [])
                                        end)) of
                                        true -> maps:get(al_nth(1, al_nth(1, Lota)), Bmap, nil);
                                        false -> nil
                                    end,
                                    case ((not (Bhi =:= nil orelse Bhi =:= [])) andalso
                                        al_null(xa_air_blk_params(Bhi)) andalso
                                        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Bhi), "handler"))) andalso
                                        (xa_air_v_ninsts(xa_air_blk_insts(Bhi)) =:= 1) andalso
                                        (al_str(xa_air_term_op(xa_air_blk_term(Bhi))) =:= "br")) of
                                        true ->
                                            Hi0 = xa_air_v_inst_at(xa_air_blk_insts(Bhi), 0),
                                            Chi = xa_be_wasm_gd_dst(Hi0),
                                            Hita = xa_air_term_args(xa_air_blk_term(Bhi)),
                                            HiW = xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Hi0))),
                                            HiFa = case (xa_list_len(Hita) =:= 3) of
                                                true -> al_nth(2, al_nth(2, Hita));
                                                false -> nil
                                            end,
                                            Ok = case (xa_list_len(Hita) =:= 3) of
                                                true -> al_nth(1, al_nth(1, Hita));
                                                false -> nil
                                            end,
                                            BjNm = case (xa_list_len(Hita) =:= 3) of
                                                true -> al_nth(1, al_nth(2, Hita));
                                                false -> nil
                                            end,
                                            case (al_truthy(Chi) andalso
                                                (maps:get(Chi, Uc, nil) =:= 1) andalso
                                                (al_str(xa_air_inst_op(Hi0)) =:= "l.lt") andalso
                                                (xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Hi0))) =:= Tb) andalso
                                                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Hi0))) =:= 'imm-i') andalso
                                                is_number(HiW) andalso
                                                (not is_float(HiW)) andalso
                                                (HiW >= LoW) andalso
                                                (HiW =< 1152921504606846975) andalso
                                                ((HiW band 7) =:= 0) andalso
                                                (xa_list_len(Hita) =:= 3) andalso
                                                (xa_air_v_op_arg1(al_nth(0, Hita)) =:= Chi) andalso
                                                al_null(al_nth(2, al_nth(1, Hita))) andalso
                                                (BjNm =:= al_nth(1, al_nth(2, Lota))) andalso
                                                al_truthy(case al_truthy(CseCt) of
                                                    true ->
                                                        ((xa_list_len(HiFa) =:= 1) andalso
                                                            (xa_air_v_op_tag(al_car(HiFa)) =:= var) andalso
                                                            (xa_air_v_op_arg1(al_car(HiFa)) =:= Ct0));
                                                    false -> (HiFa =:= nil orelse HiFa =:= [])
                                                end) andalso
                                                al_truthy(xa_be_wasm_gd_adt_slow_ok_p(
                                                    maps:get(al_nth(1, al_nth(2, Tta)), Bmap, nil),
                                                    maps:get(BjNm, Bmap, nil),
                                                    BjNm,
                                                    Tv,
                                                    Tb,
                                                    TaV,
                                                    Ct0,
                                                    LoW,
                                                    HiW,
                                                    Ok,
                                                    Err,
                                                    Bmap,
                                                    Uc
                                                ))) of
                                                true -> [Lfx_1, LoW, HiW, Ok, LiveLv];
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
    end.

%% Copy `insts[0..end-1]` into a reversed list `acc`.
xa_be_wasm_gd_prefix_rev(Insts, I, End, Acc) ->
    case (I >= End) of
        true -> Acc;
        false -> xa_be_wasm_gd_prefix_rev(Insts, al_wrap((I + 1)), End, al_cons(xa_air_v_inst_at(Insts, I), Acc))
    end.

%% Keep any of the last 3 tag-tail instructions (`bv`, `av`, `cv`) whose SSA def has external uses, preserving backward dependency closure.
xa_be_wasm_gd_keep_tail(Insts, Ni, Bv, Av, Cv, Uc, Acc) ->
    Kcv = (begin
    C = maps:get(Cv, Uc, nil),
    case (C =:= nil orelse C =:= []) of
        true -> 0;
        false -> C
    end
end > 1),
    Kav = case Kcv of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (begin
    C_1 = maps:get(Av, Uc, nil),
    case (C_1 =:= nil orelse C_1 =:= []) of
        true -> 0;
        false -> C_1
    end
end > 1)
    end,
    Kbv = case Kav of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            (begin
    C_2 = maps:get(Bv, Uc, nil),
    case (C_2 =:= nil orelse C_2 =:= []) of
        true -> 0;
        false -> C_2
    end
end > 1)
    end,
    A0 = case al_truthy(Kbv) of
        true -> al_cons(xa_air_v_inst_at(Insts, al_wrap((Ni - 3))), Acc);
        false -> Acc
    end,
    A1 = case al_truthy(Kav) of
        true -> al_cons(xa_air_v_inst_at(Insts, al_wrap((Ni - 2))), A0);
        false -> A0
    end,
    case al_truthy(Kcv) of
        true -> al_cons(xa_air_v_inst_at(Insts, al_wrap((Ni - 1))), A1);
        false -> A1
    end.

%% Match `k` consecutive `(l.store (type val) p (off) (var v_j))` starting at `insts[idx]` with offsets `off, off+8, ...`.
%% Returns `(cons vals-list t)` on match, else nil.
% local
xa_be_wasm_gd_match_vstores(Insts, Idx, K, P, Off, Acc) ->
    case (K =< 0) of
        true -> lists:reverse(Acc);
        false ->
            Ins = xa_air_v_inst_at(Insts, Idx),
            Args = xa_air_inst_args(Ins),
            case ((al_str(xa_air_inst_op(Ins)) =:= "l.store") andalso
                (xa_list_len(Args) =:= 4) andalso
                (xa_air_v_op_arg1(al_nth(0, Args)) =:= "val") andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, Args)) =:= P) andalso
                (xa_air_v_op_tag(al_nth(2, Args)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, Args)) =:= Off) andalso
                (xa_air_v_op_tag(al_nth(3, Args)) =:= var)) of
                true ->
                    xa_be_wasm_gd_match_vstores(
                        Insts,
                        al_wrap((Idx + 1)),
                        al_wrap((K - 1)),
                        P,
                        al_wrap((Off + 8)),
                        al_cons(al_nth(3, Args), Acc)
                    );
                false -> nil
            end
    end.

%% Return runtime helper name for fixed-size plain vector allocation `k` (`1..8`).
% local
xa_be_wasm_gd_vec_rt_name(K) ->
    case (K =:= 1) of
        true -> "rt_alloc_vec1_wasm";
        false -> case (K =:= 2) of
            true -> "rt_alloc_vec2_wasm";
            false -> case (K =:= 3) of
                true -> "rt_alloc_vec3_wasm";
                false -> case (K =:= 4) of
                    true -> "rt_alloc_vec4_wasm";
                    false -> case (K =:= 5) of
                        true -> "rt_alloc_vec5_wasm";
                        false -> case (K =:= 6) of
                            true -> "rt_alloc_vec6_wasm";
                            false -> case (K =:= 7) of
                                true -> "rt_alloc_vec7_wasm";
                                false -> "rt_alloc_vec8_wasm"
                            end
                        end
                    end
                end
            end
        end
    end.

%% Outline inline `cons` and 1..8-slot `vec` allocations in `insts[i..n-1]` into `rt_b_cons` / `rt_alloc_vec{1..8}_wasm`.
% local
xa_be_wasm_gd_alloc_insts(Insts, I, N, Uc, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            I0 = xa_air_v_inst_at(Insts, I),
            Op0 = al_str(xa_air_inst_op(I0)),
            P = case (Op0 =:= "l.alloc") of
                true -> xa_be_wasm_gd_dst(I0);
                false -> nil
            end,
            A0 = case (P =:= nil orelse P =:= []) of
                true -> nil;
                false -> xa_air_inst_args(I0)
            end,
            Sz = case ((xa_list_len(A0) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A0)) =:= 'imm-i') andalso
                (xa_air_v_op_tag(al_nth(1, A0)) =:= 'imm-i')) of
                true -> xa_air_v_op_arg1(al_nth(0, A0));
                false -> -1
            end,
            Hdr = case (Sz >= 0) of
                true -> xa_air_v_op_arg1(al_nth(1, A0));
                false -> -1
            end,
            case ((Sz =:= 24) andalso
                (Hdr =:= 6152) andalso
                (al_wrap((I + 4)) =< N) andalso
                (maps:get(P, Uc, nil) =:= 3)) of
                true -> Vs = xa_be_wasm_gd_match_vstores(Insts, al_wrap((I + 1)), 2, P, 8, nil),
                It = xa_air_v_inst_at(Insts, al_wrap((I + 3))),
                Ta = xa_air_inst_args(It),
                case ((not (Vs =:= nil orelse Vs =:= [])) andalso
                    (al_str(xa_air_inst_op(It)) =:= "l.tag") andalso
                    (xa_list_len(Ta) =:= 2) andalso
                    (xa_air_v_op_arg1(al_nth(0, Ta)) =:= P) andalso
                    (xa_air_v_op_arg1(al_nth(1, Ta)) =:= 1)) of
                    true ->
                        xa_be_wasm_gd_alloc_insts(
                            Insts,
                            al_wrap((I + 4)),
                            N,
                            Uc,
                            al_cons(xa_air_mk_inst(
                                xa_air_inst_dsts(It),
                                "call.rt",
                                al_cons(['imm-sym', "rt_b_cons"], Vs),
                                xa_air_inst_facts(It),
                                xa_air_inst_src(It),
                                xa_air_inst_attrs(It)
                            ), Acc)
                        );
                    false -> xa_be_wasm_gd_alloc_insts(Insts, al_wrap((I + 1)), N, Uc, al_cons(I0, Acc))
                end;
                false -> case ((Sz >= 24) andalso
                    (Sz =< 80) andalso
                    ((Sz band 7) =:= 0) andalso
                    (Hdr =:= (al_wrap((Sz bsl 8)) bor 104))) of
                    true -> K = (al_wrap((Sz - 16)) bsr 3),
                    End = al_wrap((I + al_wrap((K + 3)))),
                    case ((End =< N) andalso (maps:get(P, Uc, nil) =:= al_wrap((K + 2)))) of
                        true ->
                            I1 = xa_air_v_inst_at(Insts, al_wrap((I + 1))),
                            A1 = xa_air_inst_args(I1),
                            Vs_1 = case ((al_str(xa_air_inst_op(I1)) =:= "l.store") andalso
                                (xa_list_len(A1) =:= 4) andalso
                                (xa_air_v_op_arg1(al_nth(0, A1)) =:= "i64") andalso
                                (xa_air_v_op_arg1(al_nth(1, A1)) =:= P) andalso
                                (xa_air_v_op_arg1(al_nth(2, A1)) =:= 8) andalso
                                (xa_air_v_op_tag(al_nth(3, A1)) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(al_nth(3, A1)) =:= K)) of
                                true -> xa_be_wasm_gd_match_vstores(Insts, al_wrap((I + 2)), K, P, 16, nil);
                                false -> nil
                            end,
                            It_1 = xa_air_v_inst_at(Insts, al_wrap((End - 1))),
                            Ta_1 = xa_air_inst_args(It_1),
                            case ((not (Vs_1 =:= nil orelse Vs_1 =:= [])) andalso
                                (al_str(xa_air_inst_op(It_1)) =:= "l.tag") andalso
                                (xa_list_len(Ta_1) =:= 2) andalso
                                (xa_air_v_op_arg1(al_nth(0, Ta_1)) =:= P) andalso
                                (xa_air_v_op_arg1(al_nth(1, Ta_1)) =:= 5)) of
                                true ->
                                    xa_be_wasm_gd_alloc_insts(
                                        Insts,
                                        End,
                                        N,
                                        Uc,
                                        al_cons(xa_air_mk_inst(
                                            xa_air_inst_dsts(It_1),
                                            "call.rt",
                                            al_cons(['imm-sym', xa_be_wasm_gd_vec_rt_name(K)], Vs_1),
                                            xa_air_inst_facts(It_1),
                                            xa_air_inst_src(It_1),
                                            xa_air_inst_attrs(It_1)
                                        ), Acc)
                                    );
                                false -> xa_be_wasm_gd_alloc_insts(Insts, al_wrap((I + 1)), N, Uc, al_cons(I0, Acc))
                            end;
                        false -> xa_be_wasm_gd_alloc_insts(Insts, al_wrap((I + 1)), N, Uc, al_cons(I0, Acc))
                    end;
                    false -> xa_be_wasm_gd_alloc_insts(Insts, al_wrap((I + 1)), N, Uc, al_cons(I0, Acc))
                end
            end
    end.

%% First `<pfx><n>` (n >= nid) that no valtbl entry or SSA use already names (user params keep source names), as `(name . n+1)`.
xa_be_wasm_gd_fresh(Pfx, Vt, Uc, Nid) ->
    Nm = (Pfx ++ al_str(Nid)),
    case ((not al_null(maps:get(Nm, Vt, nil))) orelse (not al_null(maps:get(Nm, Uc, nil)))) of
        true -> xa_be_wasm_gd_fresh(Pfx, Vt, Uc, al_wrap((Nid + 1)));
        false -> al_cons(Nm, al_wrap((Nid + 1)))
    end.

%% Outline struct, ADT, scalar tag guards, and inline cons/vec1..8 allocations across `blks[bi..nb-1]`.
% local
xa_be_wasm_gd_outline_blks(Blks, Bi, Nb, Bmap, Uc, Dm, Vt, Nid, Acc) ->
    case (Bi >= Nb) of
        true -> [xa_air_list_to_vec(lists:reverse(Acc)), Vt, Nid];
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Bn = xa_air_blk_name(B),
            Insts0 = xa_air_blk_insts(B),
            Insts = xa_be_wasm_gd_alloc_insts(Insts0, 0, xa_air_v_ninsts(Insts0), Uc, nil),
            Ni = xa_air_v_ninsts(Insts),
            Tm = xa_air_blk_term(B),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Ta = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            Tsrc = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_src(Tm)
            end,
            Tt = case ((Top =:= "br") andalso
                (xa_list_len(Ta) =:= 3) andalso
                al_null(al_nth(2, al_nth(1, Ta))) andalso
                al_null(al_nth(2, al_nth(2, Ta)))) of
                true -> xa_be_wasm_gd_tag_tail(Insts, Ni);
                false -> nil
            end,
            case ((Top =:= "br") andalso (xa_list_len(Ta) =:= 3) andalso (al_nth(1, Ta) =:= al_nth(2, Ta))) of
                true -> xa_be_wasm_gd_outline_blks(
                    Blks,
                    al_wrap((Bi + 1)),
                    Nb,
                    Bmap,
                    Uc,
                    Dm,
                    Vt,
                    Nid,
                    al_cons(xa_air_mk_blk(
                        xa_air_blk_id(B),
                        Bn,
                        xa_air_blk_params(B),
                        Insts,
                        xa_air_mk_term("jump", [al_nth(1, Ta)], Tsrc, xa_air_term_attrs(Tm)),
                        xa_air_blk_attrs(B)
                    ), Acc)
                );
                false -> case ((not (Tt =:= nil orelse Tt =:= [])) andalso
                    (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
                    (xa_air_v_op_arg1(al_nth(0, Ta)) =:= al_nth(3, Tt))) of
                    true -> V = al_nth(0, Tt),
                    Bv = al_nth(1, Tt),
                    Av = al_nth(2, Tt),
                    Cv = al_nth(3, Tt),
                    K = al_nth(4, Tt),
                    Ok = al_nth(1, al_nth(1, Ta)),
                    Err = al_nth(1, al_nth(2, Ta)),
                    Eb = maps:get(Err, Bmap, nil),
                    Estr = xa_be_wasm_gd_err_str(Eb),
                    RtypeP = case (not (Estr =:= nil orelse Estr =:= [])) of
                        true ->
                            xa_be_wasm_gd_is_rtype_err_p(Estr, Dm);
                        false -> nil
                    end,
                    SubLen = case ((K =:= 5) andalso al_truthy(RtypeP)) of
                        true -> xa_be_wasm_gd_match_sub104(maps:get(Ok, Bmap, nil), V, Err, Bmap, Uc);
                        false -> nil
                    end,
                    StM = case (SubLen =:= nil orelse SubLen =:= []) of
                        true -> nil;
                        false -> xa_be_wasm_gd_match_struct(maps:get(SubLen, Bmap, nil), V, Err, Bmap, Uc)
                    end,
                    AdtM = case ((SubLen =:= nil orelse SubLen =:= []) orelse (not (StM =:= nil orelse StM =:= []))) of
                        true -> nil;
                        false -> xa_be_wasm_gd_match_adt(maps:get(SubLen, Bmap, nil), V, Err, Bmap, Uc)
                    end,
                    Etrap = case ((not (Eb =:= nil orelse Eb =:= [])) andalso
                        al_null(xa_air_blk_params(Eb)) andalso
                        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Eb), "handler"))) andalso
                        (xa_air_v_ninsts(xa_air_blk_insts(Eb)) =:= 0) andalso
                        (not al_null(xa_air_blk_term(Eb))) andalso
                        (al_str(xa_air_term_op(xa_air_blk_term(Eb))) =:= "trap")) of
                        true -> xa_air_term_args(xa_air_blk_term(Eb));
                        false -> nil
                    end,
                    Ekind = case (is_list(Etrap) andalso Etrap =/= []) of
                        true -> al_str(xa_air_v_op_arg1(al_car(Etrap)));
                        false -> ""
                    end,
                    case (not (StM =:= nil orelse StM =:= [])) of
                        true -> Fr = xa_be_wasm_gd_fresh("__wgd_", Vt, Uc, Nid),
                        Svar = al_car(Fr),
                        P0 = xa_be_wasm_gd_keep_tail(
                            Insts,
                            Ni,
                            Bv,
                            Av,
                            Cv,
                            Uc,
                            xa_be_wasm_gd_prefix_rev(Insts, 0, al_wrap((Ni - 3)), nil)
                        ),
                        P1 = [xa_air_mk_inst(
    nil,
    "call.rt",
    [['imm-sym', "rt_wasm_chk_struct"], [var, V], ['imm-i', al_nth(0, StM)], [var, Svar]],
    nil,
    Tsrc,
    nil
) | al_cons(xa_air_mk_inst([[Svar, "val"]], "h.const", [['imm-sym', al_nth(1, StM)]], nil, Tsrc, nil), P0)],
                        xa_be_wasm_gd_outline_blks(
                            Blks,
                            al_wrap((Bi + 1)),
                            Nb,
                            Bmap,
                            Uc,
                            Dm,
                            al_put(Vt, Svar, [Svar, "val", nil]),
                            al_cdr(Fr),
                            al_cons(xa_air_mk_blk(
                                xa_air_blk_id(B),
                                Bn,
                                xa_air_blk_params(B),
                                xa_air_list_to_vec(lists:reverse(P1)),
                                xa_air_mk_term("jump", [['blk-ref', al_nth(2, StM), nil]], Tsrc, nil),
                                xa_air_blk_attrs(B)
                            ), Acc)
                        );
                        false -> case (not (AdtM =:= nil orelse AdtM =:= [])) of
                            true -> Lfx0 = al_nth(0, AdtM),
                            LiveLv = al_nth(4, AdtM),
                            Fr_1 = case (Lfx0 =:= nil orelse Lfx0 =:= []) of
                                true -> xa_be_wasm_gd_fresh("__wgd_", Vt, Uc, Nid);
                                false -> al_cons(Lfx0, Nid)
                            end,
                            Dvar = al_car(Fr_1),
                            Vt1 = case (Lfx0 =:= nil orelse Lfx0 =:= []) of
                                true -> al_put(Vt, Dvar, [Dvar, "i64", nil]);
                                false -> Vt
                            end,
                            Nid1 = al_cdr(Fr_1),
                            P0_1 = xa_be_wasm_gd_keep_tail(
                                Insts,
                                Ni,
                                Bv,
                                Av,
                                Cv,
                                Uc,
                                xa_be_wasm_gd_prefix_rev(Insts, 0, al_wrap((Ni - 3)), nil)
                            ),
                            P1_1 = al_cons(xa_air_mk_inst(
    [[Dvar, "i64"]],
    "call.rt",
    [['imm-sym', "rt_wasm_chk_adt"], [var, V], ['imm-i', al_nth(1, AdtM)], ['imm-i', al_nth(2, AdtM)]],
    nil,
    Tsrc,
    nil
), P0_1),
                            P2 = case (LiveLv =:= nil orelse LiveLv =:= []) of
                                true -> P1_1;
                                false ->
                                    al_cons(xa_air_mk_inst(
    [[LiveLv, "i64"]],
    "l.load",
    [['imm-type', "i64"], [var, V], ['imm-i', 3]],
    nil,
    Tsrc,
    nil
), P1_1)
                            end,
                            xa_be_wasm_gd_outline_blks(
                                Blks,
                                al_wrap((Bi + 1)),
                                Nb,
                                Bmap,
                                Uc,
                                Dm,
                                Vt1,
                                Nid1,
                                al_cons(xa_air_mk_blk(
                                    xa_air_blk_id(B),
                                    Bn,
                                    xa_air_blk_params(B),
                                    xa_air_list_to_vec(lists:reverse(P2)),
                                    xa_air_mk_term("jump", [['blk-ref', al_nth(3, AdtM), nil]], Tsrc, nil),
                                    xa_air_blk_attrs(B)
                                ), Acc)
                            );
                            false -> case (((K =:= 2) andalso (Ekind =:= "type") andalso (xa_list_len(Etrap) =:= 1)) orelse
                                ((K =:= 1) andalso (Ekind =:= "pair") andalso (xa_list_len(Etrap) =:= 1)) orelse
                                ((K =:= 0) andalso (Ekind =:= "int") andalso (xa_list_len(Etrap) =:= 1)) orelse
                                ((K =:= 0) andalso
                                    (Ekind =:= "i64") andalso
                                    (xa_list_len(Etrap) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(1, Etrap)) =:= var) andalso
                                    (xa_air_v_op_arg1(al_nth(1, Etrap)) =:= V))) of
                                true -> Rnm = case (K =:= 2) of
                                    true -> "rt_wasm_chk_tag2";
                                    false -> case (K =:= 1) of
                                        true -> "rt_wasm_chk_pair";
                                        false -> case (Ekind =:= "i64") of
                                            true -> "rt_wasm_chk_i64";
                                            false -> "rt_wasm_chk_int"
                                        end
                                    end
                                end,
                                P0_2 = xa_be_wasm_gd_keep_tail(
                                    Insts,
                                    Ni,
                                    Bv,
                                    Av,
                                    Cv,
                                    Uc,
                                    xa_be_wasm_gd_prefix_rev(Insts, 0, al_wrap((Ni - 3)), nil)
                                ),
                                P1_2 = al_cons(xa_air_mk_inst(nil, "call.rt", [['imm-sym', Rnm], [var, V]], nil, Tsrc, nil), P0_2),
                                xa_be_wasm_gd_outline_blks(
                                    Blks,
                                    al_wrap((Bi + 1)),
                                    Nb,
                                    Bmap,
                                    Uc,
                                    Dm,
                                    Vt,
                                    Nid,
                                    al_cons(xa_air_mk_blk(
                                        xa_air_blk_id(B),
                                        Bn,
                                        xa_air_blk_params(B),
                                        xa_air_list_to_vec(lists:reverse(P1_2)),
                                        xa_air_mk_term("jump", [['blk-ref', Ok, nil]], Tsrc, nil),
                                        xa_air_blk_attrs(B)
                                    ), Acc)
                                );
                                false -> case ((K =:= 5) andalso
                                    (Ekind =:= "type") andalso
                                    (xa_list_len(Etrap) =:= 1) andalso
                                    (not al_null(xa_be_wasm_gd_match_chk_sub(maps:get(Ok, Bmap, nil), V, Err, Uc)))) of
                                    true -> Sm = xa_be_wasm_gd_match_chk_sub(maps:get(Ok, Bmap, nil), V, Err, Uc),
                                    P0_3 = xa_be_wasm_gd_keep_tail(
                                        Insts,
                                        Ni,
                                        Bv,
                                        Av,
                                        Cv,
                                        Uc,
                                        xa_be_wasm_gd_prefix_rev(Insts, 0, al_wrap((Ni - 3)), nil)
                                    ),
                                    P1_3 = al_cons(xa_air_mk_inst(
    nil,
    "call.rt",
    [['imm-sym', "rt_wasm_chk_sub"], [var, V], ['imm-i', al_car(Sm)]],
    nil,
    Tsrc,
    nil
), P0_3),
                                    xa_be_wasm_gd_outline_blks(
                                        Blks,
                                        al_wrap((Bi + 1)),
                                        Nb,
                                        Bmap,
                                        Uc,
                                        Dm,
                                        Vt,
                                        Nid,
                                        al_cons(xa_air_mk_blk(
                                            xa_air_blk_id(B),
                                            Bn,
                                            xa_air_blk_params(B),
                                            xa_air_list_to_vec(lists:reverse(P1_3)),
                                            xa_air_mk_term("jump", [['blk-ref', al_cdr(Sm), nil]], Tsrc, nil),
                                            xa_air_blk_attrs(B)
                                        ), Acc)
                                    );
                                    false -> case ((not (Estr =:= nil orelse Estr =:= [])) andalso (not (K =:= 5))) of
                                        true -> Fr_2 = xa_be_wasm_gd_fresh("__wgd_", Vt, Uc, Nid),
                                        Mvar = al_car(Fr_2),
                                        P0_4 = xa_be_wasm_gd_keep_tail(
                                            Insts,
                                            Ni,
                                            Bv,
                                            Av,
                                            Cv,
                                            Uc,
                                            xa_be_wasm_gd_prefix_rev(Insts, 0, al_wrap((Ni - 3)), nil)
                                        ),
                                        P1_4 = [xa_air_mk_inst(
    nil,
    "call.rt",
    [['imm-sym', "rt_wasm_chk_tag_msg"], [var, V], ['imm-i', K], [var, Mvar]],
    nil,
    Tsrc,
    nil
) | al_cons(xa_air_mk_inst([[Mvar, "val"]], "h.const", [['imm-data', Estr]], nil, Tsrc, nil), P0_4)],
                                        xa_be_wasm_gd_outline_blks(
                                            Blks,
                                            al_wrap((Bi + 1)),
                                            Nb,
                                            Bmap,
                                            Uc,
                                            Dm,
                                            al_put(Vt, Mvar, [Mvar, "val", nil]),
                                            al_cdr(Fr_2),
                                            al_cons(xa_air_mk_blk(
                                                xa_air_blk_id(B),
                                                Bn,
                                                xa_air_blk_params(B),
                                                xa_air_list_to_vec(lists:reverse(P1_4)),
                                                xa_air_mk_term("jump", [['blk-ref', Ok, nil]], Tsrc, nil),
                                                xa_air_blk_attrs(B)
                                            ), Acc)
                                        );
                                        false -> xa_be_wasm_gd_outline_blks(
                                            Blks,
                                            al_wrap((Bi + 1)),
                                            Nb,
                                            Bmap,
                                            Uc,
                                            Dm,
                                            Vt,
                                            Nid,
                                            al_cons(xa_air_mk_blk(xa_air_blk_id(B), Bn, xa_air_blk_params(B), Insts, Tm, xa_air_blk_attrs(B)), Acc)
                                        )
                                    end
                                end
                            end
                        end
                    end;
                    false -> Mg = xa_be_wasm_gd_match_map_raw(Insts, Ni, Tm, Bmap, Uc, Blks, Nb),
                    case (not (Mg =:= nil orelse Mg =:= [])) of
                        true ->
                            P0_5 = xa_be_wasm_gd_prefix_rev(Insts, 0, al_wrap((Ni - 3)), nil),
                            P1_5 = al_cons(al_nth(0, Mg), P0_5),
                            xa_be_wasm_gd_outline_blks(
                                Blks,
                                al_wrap((Bi + 1)),
                                Nb,
                                Bmap,
                                Uc,
                                Dm,
                                Vt,
                                Nid,
                                al_cons(xa_air_mk_blk(
                                    xa_air_blk_id(B),
                                    Bn,
                                    xa_air_blk_params(B),
                                    xa_air_list_to_vec(lists:reverse(P1_5)),
                                    xa_air_mk_term("jump", [['blk-ref', al_nth(1, Mg), [[var, al_nth(2, Mg)]]]], Tsrc, nil),
                                    xa_air_blk_attrs(B)
                                ), Acc)
                            );
                        false ->
                            xa_be_wasm_gd_outline_blks(
                                Blks,
                                al_wrap((Bi + 1)),
                                Nb,
                                Bmap,
                                Uc,
                                Dm,
                                Vt,
                                Nid,
                                al_cons(xa_air_mk_blk(xa_air_blk_id(B), Bn, xa_air_blk_params(B), Insts, Tm, xa_air_blk_attrs(B)), Acc)
                            )
                    end
                end
            end
    end.

%% Match `tag == 5` subtype guard `b_sub` (`[h.refine v] + l.load -5 + l.and 248 + l.eq sub -> br ok err`); return `(cons sub ok)` or nil.
% local
xa_be_wasm_gd_match_chk_sub(BSub, V, Err, Uc) ->
    Ni = case ((BSub =:= nil orelse BSub =:= []) orelse
        al_pairp(xa_air_blk_params(BSub)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(BSub), "handler"))) of
        true -> -1;
        false -> xa_air_v_ninsts(xa_air_blk_insts(BSub))
    end,
    case ((not (Ni =:= 3)) andalso (not (Ni =:= 4))) of
        true -> nil;
        false ->
            Is = xa_air_blk_insts(BSub),
            Tm = xa_air_blk_term(BSub),
            O = al_wrap((Ni - 3)),
            Rf = case (Ni =:= 4) of
                true -> xa_air_v_inst_at(Is, 0);
                false -> nil
            end,
            Rfd = case (Rf =:= nil orelse Rf =:= []) of
                true -> V;
                false -> xa_be_wasm_gd_dst(Rf)
            end,
            RfOk = case (Rf =:= nil orelse Rf =:= []) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(Rfd) of
                        true ->
                            ((maps:get(Rfd, Uc, nil) =:= 1) andalso
                                (al_str(xa_air_inst_op(Rf)) =:= "h.refine") andalso
                                al_pairp(xa_air_inst_args(Rf)) andalso
                                (xa_air_v_op_tag(al_car(xa_air_inst_args(Rf))) =:= var) andalso
                                (xa_air_v_op_arg1(al_car(xa_air_inst_args(Rf))) =:= V));
                        false -> nil
                    end
            end,
            I0 = xa_air_v_inst_at(Is, O),
            I1 = xa_air_v_inst_at(Is, al_wrap((O + 1))),
            I2 = xa_air_v_inst_at(Is, al_wrap((O + 2))),
            Hv = xa_be_wasm_gd_dst(I0),
            Sv = xa_be_wasm_gd_dst(I1),
            C1 = xa_be_wasm_gd_dst(I2),
            A0 = xa_air_inst_args(I0),
            A1 = xa_air_inst_args(I1),
            A2 = xa_air_inst_args(I2),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "br")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            case (al_truthy(RfOk) andalso
                al_truthy(Hv) andalso
                al_truthy(Sv) andalso
                al_truthy(C1) andalso
                (maps:get(Hv, Uc, nil) =:= 1) andalso
                (maps:get(Sv, Uc, nil) =:= 1) andalso
                (maps:get(C1, Uc, nil) =:= 1) andalso
                (al_str(xa_air_inst_op(I0)) =:= "l.load") andalso
                (xa_list_len(A0) =:= 3) andalso
                (xa_air_v_op_arg1(al_nth(0, A0)) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, A0)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, A0)) =:= Rfd) andalso
                (xa_air_v_op_tag(al_nth(2, A0)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, A0)) =:= -5) andalso
                (al_str(xa_air_inst_op(I1)) =:= "l.and") andalso
                (xa_list_len(A1) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A1)) =:= Hv) andalso
                (xa_air_v_op_tag(al_nth(1, A1)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, A1)) =:= 248) andalso
                (al_str(xa_air_inst_op(I2)) =:= "l.eq") andalso
                (xa_list_len(A2) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A2)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A2)) =:= Sv) andalso
                (xa_air_v_op_tag(al_nth(1, A2)) =:= 'imm-i') andalso
                (xa_list_len(Ta) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Ta)) =:= C1) andalso
                al_null(al_nth(2, al_nth(1, Ta))) andalso
                (al_nth(1, al_nth(2, Ta)) =:= Err) andalso
                al_null(al_nth(2, al_nth(2, Ta)))) of
                true -> al_cons(xa_air_v_op_arg1(al_nth(1, A2)), al_nth(1, al_nth(1, Ta)));
                false -> nil
            end
    end.

%% Encode `(tag, payload)` as length-prefixed `<tag>:<byte-len>:<payload>;` so distinct operand tuples never collide.
% local
xa_be_wasm_gd_lp_field(Tag, Payload) ->
    S = al_str(Payload),
    (Tag ++ (":" ++ (al_str(al_len(S)) ++ (":" ++ (S ++ ";"))))).

%% Return injective length-prefixed key for a non-float `h.const` operand, or nil if unsupported.
% local
xa_be_wasm_gd_const_op_key(Op) ->
    Tg = xa_air_v_op_tag(Op),
    case (Tg =:= 'imm-i') of
        true -> xa_be_wasm_gd_lp_field("i", xa_air_v_op_arg1(Op));
        false -> case (Tg =:= 'imm-data') of
            true -> xa_be_wasm_gd_lp_field("d", xa_air_v_op_arg1(Op));
            false -> case (Tg =:= 'imm-sym') of
                true -> xa_be_wasm_gd_lp_field("s", xa_air_v_op_arg1(Op));
                false -> case (Tg =:= 'imm-nil') of
                    true -> "nil:0:;";
                    false -> case (Tg =:= 'imm-t') of
                        true -> "t:0:;";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Collect `h.const` keys across `insts[i..end-1]` into map `cm`; return `cm` or nil if any inst is non-const.
% local
xa_be_wasm_gd_collect_hconsts(Insts, I, End, Cm) ->
    case (I >= End) of
        true -> Cm;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Dn = xa_be_wasm_gd_dst(Ins),
            A = xa_air_inst_args(Ins),
            K = case (al_truthy(Dn) andalso
                (al_str(xa_air_inst_op(Ins)) =:= "h.const") andalso
                (xa_list_len(A) =:= 1)) of
                true -> xa_be_wasm_gd_const_op_key(al_car(A));
                false -> nil
            end,
            case (K =:= nil orelse K =:= []) of
                true -> nil;
                false -> xa_be_wasm_gd_collect_hconsts(Insts, al_wrap((I + 1)), End, al_put(Cm, Dn, K))
            end
    end.

%% Concatenate length-prefixed const-map keys for every `(var d)` operand in `ops`, or return nil if any operand is non-const.
% local
xa_be_wasm_gd_join_const_args(Ops, Cm, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Acc;
        false ->
            Op = al_car(Ops),
            K = case (xa_air_v_op_tag(Op) =:= var) of
                true -> maps:get(xa_air_v_op_arg1(Op), Cm, nil);
                false -> nil
            end,
            case (K =:= nil orelse K =:= []) of
                true -> nil;
                false -> xa_be_wasm_gd_join_const_args(al_cdr(Ops), Cm, (Acc ++ K))
            end
    end.

%% Return injective canonical key for a 0-param pure-constant `(ret (var rv))` block (direct const or `rt_b_cons`/`rt_alloc_vec*`), else nil.
% local
xa_be_wasm_gd_const_ret_key(B) ->
    Tm = xa_air_blk_term(B),
    Is = xa_air_blk_insts(B),
    Ni = xa_air_v_ninsts(Is),
    Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "ret")) of
        true -> xa_air_term_args(Tm);
        false -> nil
    end,
    Rv = case ((xa_list_len(Ta) =:= 1) andalso (xa_air_v_op_tag(al_car(Ta)) =:= var)) of
        true -> xa_air_v_op_arg1(al_car(Ta));
        false -> nil
    end,
    case ((Rv =:= nil orelse Rv =:= []) orelse (Ni =< 0) orelse (Ni > 9)) of
        true -> nil;
        false -> case (Ni =:= 1) of
            true -> Cm = xa_be_wasm_gd_collect_hconsts(Is, 0, 1, #{}),
            case ((not (Cm =:= nil orelse Cm =:= [])) andalso (not al_null(maps:get(Rv, Cm, nil)))) of
                true -> ("cret:" ++ maps:get(Rv, Cm, nil));
                false -> nil
            end;
            false -> Cm_1 = xa_be_wasm_gd_collect_hconsts(Is, 0, al_wrap((Ni - 1)), #{}),
            Last = case (Cm_1 =:= nil orelse Cm_1 =:= []) of
                true -> nil;
                false -> xa_air_v_inst_at(Is, al_wrap((Ni - 1)))
            end,
            La = case (Last =:= nil orelse Last =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Last)
            end,
            Rnm = case ((not (Last =:= nil orelse Last =:= [])) andalso
                (xa_be_wasm_gd_dst(Last) =:= Rv) andalso
                (al_str(xa_air_inst_op(Last)) =:= "call.rt") andalso
                (is_list(La) andalso La =/= []) andalso
                (xa_air_v_op_tag(al_car(La)) =:= 'imm-sym')) of
                true -> al_str(xa_air_v_op_arg1(al_car(La)));
                false -> nil
            end,
            case ((Rnm =:= nil orelse Rnm =:= []) orelse
                ((not (Rnm =:= "rt_b_cons")) andalso (not al_truthy(string_eq_at(Rnm, 0, "rt_alloc_vec"))))) of
                true -> nil;
                false ->
                    Ak = xa_be_wasm_gd_join_const_args(al_cdr(La), Cm_1, ""),
                    case (Ak =:= nil orelse Ak =:= []) of
                        true -> nil;
                        false -> (xa_be_wasm_gd_lp_field("calret", Rnm) ++ Ak)
                    end
            end
        end
    end.

%% Return canonical signature key for a 0-param cold trap or pure-constant return block `b`, or nil if not deduplicable.
%% Skips constant-return merging when `dbg-p` (`-g`) is enabled so DWARF line attribution is never shifted.
% local
xa_be_wasm_gd_trap_key(B, DbgP) ->
    case (al_pairp(xa_air_blk_params(B)) orelse
        al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(B), "handler"))) of
        true -> nil;
        false ->
            Es = xa_be_wasm_gd_err_str(B),
            case (not (Es =:= nil orelse Es =:= [])) of
                true -> xa_be_wasm_gd_lp_field("ustr", Es);
                false ->
                    Tm = xa_air_blk_term(B),
                    case ((xa_air_v_ninsts(xa_air_blk_insts(B)) =:= 0) andalso
                        (not (Tm =:= nil orelse Tm =:= [])) andalso
                        (al_str(xa_air_term_op(Tm)) =:= "trap") andalso
                        (xa_list_len(xa_air_term_args(Tm)) =:= 1)) of
                        true -> xa_be_wasm_gd_lp_field("trap", xa_air_v_op_arg1(al_car(xa_air_term_args(Tm))));
                        false -> case al_truthy(DbgP) of
                            true -> nil;
                            false -> xa_be_wasm_gd_const_ret_key(B)
                        end
                    end
            end
    end.

%% Build redirect map `redir` scanning from `bi` down to 0 so the canonical trap block is always the highest-index copy.
% local
xa_be_wasm_gd_trap_redir(Blks, Bi, Entry, DbgP, Seen, Redir) ->
    case (Bi < 0) of
        true -> Redir;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Bn = xa_air_blk_name(B),
            K = case (Bn =:= Entry) of
                true -> nil;
                false -> xa_be_wasm_gd_trap_key(B, DbgP)
            end,
            case (K =:= nil orelse K =:= []) of
                true -> xa_be_wasm_gd_trap_redir(Blks, al_wrap((Bi - 1)), Entry, DbgP, Seen, Redir);
                false ->
                    C = maps:get(K, Seen, nil),
                    case (C =:= nil orelse C =:= []) of
                        true -> xa_be_wasm_gd_trap_redir(Blks, al_wrap((Bi - 1)), Entry, DbgP, al_put(Seen, K, Bn), Redir);
                        false -> xa_be_wasm_gd_trap_redir(Blks, al_wrap((Bi - 1)), Entry, DbgP, Seen, al_put(Redir, Bn, C))
                    end
            end
    end.

%% Rewrite `(blk-ref tgt args)` targets in operand list `ops` using redirect map `redir`.
% local
xa_be_wasm_gd_rew_ops(Ops, Redir, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Ops),
            xa_be_wasm_gd_rew_ops(
                al_cdr(Ops),
                Redir,
                al_cons(case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= 'blk-ref')) of
                    true ->
                        R = maps:get(al_nth(1, X), Redir, nil),
                        case (R =:= nil orelse R =:= []) of
                            true -> X;
                            false -> ['blk-ref', R, al_nth(2, X)]
                        end;
                    false -> X
                end, Acc)
            )
    end.

%% Apply trap-block redirect map `redir` to terminators of `blks[bi..nb-1]`.
% local
xa_be_wasm_gd_apply_redir(Blks, Bi, Nb, Redir, Acc) ->
    case (Bi >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Tm = xa_air_blk_term(B),
            xa_be_wasm_gd_apply_redir(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                Redir,
                al_cons(case (Tm =:= nil orelse Tm =:= []) of
                    true -> B;
                    false ->
                        xa_air_mk_blk(
                            xa_air_blk_id(B),
                            xa_air_blk_name(B),
                            xa_air_blk_params(B),
                            xa_air_blk_insts(B),
                            xa_air_mk_term(
                                xa_air_term_op(Tm),
                                xa_be_wasm_gd_rew_ops(xa_air_term_args(Tm), Redir, nil),
                                xa_air_term_src(Tm),
                                xa_air_term_attrs(Tm)
                            ),
                            xa_air_blk_attrs(B)
                        )
                end, Acc)
            )
    end.

%% Count incoming terminator edges across `blks[i..nb-1]` targeting block name `tgt` (capped at 2).
% local
% -spec xa_be_wasm_gd_pred_of_ops(any(), any(), integer()) -> any().
xa_be_wasm_gd_pred_of_ops(Args, Tgt, C) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse (C >= 2)) of
        true -> C;
        false -> case (al_pairp(al_car(Args)) andalso
            (al_car(al_car(Args)) =:= 'blk-ref') andalso
            (al_nth(1, al_car(Args)) =:= Tgt)) of
            true -> xa_be_wasm_gd_pred_of_ops(al_cdr(Args), Tgt, al_wrap((C + 1)));
            false -> case (al_pairp(al_car(Args)) andalso
                (al_car(al_car(Args)) =:= 'sw-arm') andalso
                al_pairp(al_nth(2, al_car(Args))) andalso
                (al_nth(1, al_nth(2, al_car(Args))) =:= Tgt)) of
                true -> xa_be_wasm_gd_pred_of_ops(al_cdr(Args), Tgt, al_wrap((C + 1)));
                false -> xa_be_wasm_gd_pred_of_ops(al_cdr(Args), Tgt, C)
            end
        end
    end.

%% Count incoming edges to block name `tgt` across `blks[i..nb-1]` (capped at 2).
% local
% -spec xa_be_wasm_gd_pred_of(any(), integer(), integer(), any(), integer()) -> any().
xa_be_wasm_gd_pred_of(Blks, I, Nb, Tgt, C) ->
    case ((I >= Nb) orelse (C >= 2)) of
        true -> C;
        false ->
            Tm = xa_air_blk_term(xa_air_v_blk_at(Blks, I)),
            C1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> C;
                false -> xa_be_wasm_gd_pred_of_ops(xa_air_term_args(Tm), Tgt, C)
            end,
            xa_be_wasm_gd_pred_of(Blks, al_wrap((I + 1)), Nb, Tgt, C1)
    end.

%% Collapse empty-root diamond around `rt_b_map_get_raw` / `rt_b_map_has_raw` (which already return `nil` on empty root),
%% strictly requiring both arms to have a single incoming edge so hoisting never creates duplicate SSA defs.
%% Returns `(list call-inst join-blk res-var)` or nil.
% local
xa_be_wasm_gd_match_map_raw(Insts, Ni, Tm, Bmap, Uc, Blks, Nb) ->
    case ((Ni < 3) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
        true -> nil;
        false ->
            Ta = xa_air_term_args(Tm),
            I0 = xa_air_v_inst_at(Insts, al_wrap((Ni - 3))),
            I1 = xa_air_v_inst_at(Insts, al_wrap((Ni - 2))),
            I2 = xa_air_v_inst_at(Insts, al_wrap((Ni - 1))),
            R0 = xa_be_wasm_gd_dst(I0),
            R1 = xa_be_wasm_gd_dst(I1),
            R2 = xa_be_wasm_gd_dst(I2),
            A0 = xa_air_inst_args(I0),
            A1 = xa_air_inst_args(I1),
            A2 = xa_air_inst_args(I2),
            case (al_truthy(R0) andalso
                al_truthy(R1) andalso
                al_truthy(R2) andalso
                (xa_list_len(Ta) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Ta)) =:= R2) andalso
                al_null(al_nth(2, al_nth(1, Ta))) andalso
                al_null(al_nth(2, al_nth(2, Ta))) andalso
                (maps:get(R0, Uc, nil) =:= 1) andalso
                (maps:get(R1, Uc, nil) =:= 1) andalso
                (maps:get(R2, Uc, nil) =:= 1) andalso
                (al_str(xa_air_inst_op(I0)) =:= "l.load") andalso
                (xa_list_len(A0) =:= 3) andalso
                (xa_air_v_op_arg1(al_nth(0, A0)) =:= "val") andalso
                (xa_air_v_op_arg1(al_nth(2, A0)) =:= 11) andalso
                (al_str(xa_air_inst_op(I1)) =:= "l.val.bits") andalso
                (xa_list_len(A1) =:= 1) andalso
                (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A1)) =:= R0) andalso
                (al_str(xa_air_inst_op(I2)) =:= "l.eq") andalso
                (xa_list_len(A2) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A2)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A2)) =:= R1) andalso
                (xa_air_v_op_tag(al_nth(1, A2)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(1, A2)) =:= 7)) of
                true ->
                    EbNm = al_nth(1, al_nth(1, Ta)),
                    SbNm = al_nth(1, al_nth(2, Ta)),
                    Eb = maps:get(EbNm, Bmap, nil),
                    Sb = maps:get(SbNm, Bmap, nil),
                    case ((not (Eb =:= nil orelse Eb =:= [])) andalso
                        (not (Sb =:= nil orelse Sb =:= [])) andalso
                        (not (EbNm =:= SbNm)) andalso
                        (xa_be_wasm_gd_pred_of(Blks, 0, Nb, EbNm, 0) =:= 1) andalso
                        (xa_be_wasm_gd_pred_of(Blks, 0, Nb, SbNm, 0) =:= 1) andalso
                        al_null(xa_air_blk_params(Eb)) andalso
                        al_null(xa_air_blk_params(Sb)) andalso
                        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Eb), "handler"))) andalso
                        (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Sb), "handler"))) andalso
                        (xa_air_v_ninsts(xa_air_blk_insts(Sb)) =:= 1) andalso
                        (not al_null(xa_air_blk_term(Eb))) andalso
                        (al_str(xa_air_term_op(xa_air_blk_term(Eb))) =:= "jump") andalso
                        (not al_null(xa_air_blk_term(Sb))) andalso
                        (al_str(xa_air_term_op(xa_air_blk_term(Sb))) =:= "jump")) of
                        true ->
                            Ea = xa_air_term_args(xa_air_blk_term(Eb)),
                            Sa = xa_air_term_args(xa_air_blk_term(Sb)),
                            Ej = al_nth(1, al_car(Ea)),
                            Sj = al_nth(1, al_car(Sa)),
                            Eops = al_nth(2, al_car(Ea)),
                            Sops = al_nth(2, al_car(Sa)),
                            Sc = xa_air_v_inst_at(xa_air_blk_insts(Sb), 0),
                            Scn = case (al_str(xa_air_inst_op(Sc)) =:= "call.rt") of
                                true -> xa_air_v_callee_name(xa_air_inst_args(Sc));
                                false -> nil
                            end,
                            Sdst = xa_be_wasm_gd_dst(Sc),
                            Eni = xa_air_v_ninsts(xa_air_blk_insts(Eb)),
                            ENilP = case ((Eni =:= 0) andalso
                                (xa_list_len(Eops) =:= 1) andalso
                                (xa_air_v_op_tag(al_car(Eops)) =:= 'imm-nil')) of
                                true -> true;
                                false -> case ((Eni =:= 1) andalso (xa_list_len(Eops) =:= 1) andalso (xa_air_v_op_tag(al_car(Eops)) =:= var)) of
                                    true -> Ei0 = xa_air_v_inst_at(xa_air_blk_insts(Eb), 0),
                                    ((al_str(xa_air_inst_op(Ei0)) =:= "h.const") andalso
                                        (xa_be_wasm_gd_dst(Ei0) =:= xa_air_v_op_arg1(al_car(Eops))) andalso
                                        (xa_air_v_op_tag(al_car(xa_air_inst_args(Ei0))) =:= 'imm-nil'));
                                    false -> nil
                                end
                            end,
                            case (al_truthy(ENilP) andalso
                                (Ej =:= Sj) andalso
                                al_truthy(Sdst) andalso
                                ((Scn =:= "rt_b_map_get_raw") orelse (Scn =:= "rt_b_map_has_raw")) andalso
                                (xa_list_len(xa_air_inst_args(Sc)) =:= 3) andalso
                                (al_nth(1, xa_air_inst_args(Sc)) =:= al_nth(1, A0)) andalso
                                (xa_list_len(Sops) =:= 1) andalso
                                (xa_air_v_op_tag(al_car(Sops)) =:= var) andalso
                                (xa_air_v_op_arg1(al_car(Sops)) =:= Sdst)) of
                                true -> [Sc, Sj, Sdst];
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Rewrite a 1-block struct field getter (`chk_struct` + `l.load` + optional `chk_*` + `ret`) to a frameless
%% `tailcall.rt rt_wasm_sget_*`, eliminating `__wasm_pro_nat`, `__wasm_epi1`, and locals.
% local
xa_be_wasm_gd_sget_blks(Fn, Blks) ->
    case ((not (xa_air_v_nblks(Blks) =:= 1)) orelse
        (not (xa_list_len(xa_air_fn_params(Fn)) =:= 1)) orelse
        (not (xa_list_len(xa_air_fn_rets(Fn)) =:= 1)) orelse
        (not (al_car(xa_air_fn_rets(Fn)) =:= "val"))) of
        true -> Blks;
        false ->
            B = xa_air_v_blk_at(Blks, 0),
            Insts = xa_air_blk_insts(B),
            Ni = xa_air_v_ninsts(Insts),
            Tm = xa_air_blk_term(B),
            case (((not (Ni =:= 3)) andalso (not (Ni =:= 4))) orelse
                (Tm =:= nil orelse Tm =:= []) orelse
                (not (al_str(xa_air_term_op(Tm)) =:= "ret")) orelse
                (not (xa_list_len(xa_air_term_args(Tm)) =:= 1)) orelse
                (not (xa_air_v_op_tag(al_car(xa_air_term_args(Tm))) =:= var))) of
                true -> Blks;
                false ->
                    P0 = xa_air_v_param_name(al_car(xa_air_fn_params(Fn))),
                    Rv = xa_air_v_op_arg1(al_car(xa_air_term_args(Tm))),
                    I0 = xa_air_v_inst_at(Insts, 0),
                    I1 = xa_air_v_inst_at(Insts, 1),
                    I2 = xa_air_v_inst_at(Insts, 2),
                    Svar = xa_be_wasm_gd_dst(I0),
                    A1 = xa_air_inst_args(I1),
                    A2 = xa_air_inst_args(I2),
                    Fv = xa_be_wasm_gd_dst(I2),
                    Ok0 = case al_truthy(Svar) of
                        true ->
                            case al_truthy(Fv) of
                                true ->
                                    ((Fv =:= Rv) andalso
                                        (al_str(xa_air_inst_op(I0)) =:= "h.const") andalso
                                        (al_str(xa_air_inst_op(I1)) =:= "call.rt") andalso
                                        (xa_air_v_callee_name(A1) =:= "rt_wasm_chk_struct") andalso
                                        (xa_list_len(A1) =:= 4) andalso
                                        (xa_air_v_op_tag(al_nth(1, A1)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(1, A1)) =:= P0) andalso
                                        (xa_air_v_op_tag(al_nth(2, A1)) =:= 'imm-i') andalso
                                        (xa_air_v_op_tag(al_nth(3, A1)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(3, A1)) =:= Svar) andalso
                                        (al_str(xa_air_inst_op(I2)) =:= "l.load") andalso
                                        (xa_list_len(A2) =:= 3) andalso
                                        (xa_air_v_op_arg1(al_nth(0, A2)) =:= "val") andalso
                                        (xa_air_v_op_tag(al_nth(1, A2)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(1, A2)) =:= P0) andalso
                                        (xa_air_v_op_tag(al_nth(2, A2)) =:= 'imm-i'));
                                false -> nil
                            end;
                        false -> nil
                    end,
                    case (not al_truthy(Ok0)) of
                        true -> Blks;
                        false ->
                            BaseArgs = [[var, P0], al_nth(2, A1), [var, Svar], al_nth(2, A2)],
                            Tcall = case (Ni =:= 3) of
                                true -> al_cons(['imm-sym', "rt_wasm_sget_any"], BaseArgs);
                                false ->
                                    I3 = xa_air_v_inst_at(Insts, 3),
                                    A3 = xa_air_inst_args(I3),
                                    C3 = case (al_str(xa_air_inst_op(I3)) =:= "call.rt") of
                                        true -> xa_air_v_callee_name(A3);
                                        false -> nil
                                    end,
                                    case ((C3 =:= "rt_wasm_chk_i64") andalso
                                        (xa_list_len(A3) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(1, A3)) =:= var) andalso
                                        (xa_air_v_op_arg1(al_nth(1, A3)) =:= Fv)) of
                                        true -> al_cons(['imm-sym', "rt_wasm_sget_i64"], BaseArgs);
                                        false -> case ((C3 =:= "rt_wasm_chk_int") andalso
                                            (xa_list_len(A3) =:= 2) andalso
                                            (xa_air_v_op_tag(al_nth(1, A3)) =:= var) andalso
                                            (xa_air_v_op_arg1(al_nth(1, A3)) =:= Fv)) of
                                            true -> al_cons(['imm-sym', "rt_wasm_sget_int"], BaseArgs);
                                            false -> case ((C3 =:= "rt_wasm_chk_tag2") andalso
                                                (xa_list_len(A3) =:= 2) andalso
                                                (xa_air_v_op_tag(al_nth(1, A3)) =:= var) andalso
                                                (xa_air_v_op_arg1(al_nth(1, A3)) =:= Fv)) of
                                                true -> al_cons(['imm-sym', "rt_wasm_sget_tag2"], BaseArgs);
                                                false -> case ((C3 =:= "rt_wasm_chk_pair") andalso
                                                    (xa_list_len(A3) =:= 2) andalso
                                                    (xa_air_v_op_tag(al_nth(1, A3)) =:= var) andalso
                                                    (xa_air_v_op_arg1(al_nth(1, A3)) =:= Fv)) of
                                                    true -> al_cons(['imm-sym', "rt_wasm_sget_pair"], BaseArgs);
                                                    false -> case ((C3 =:= "rt_wasm_chk_sub") andalso
                                                        (xa_list_len(A3) =:= 3) andalso
                                                        (xa_air_v_op_tag(al_nth(1, A3)) =:= var) andalso
                                                        (xa_air_v_op_arg1(al_nth(1, A3)) =:= Fv) andalso
                                                        (xa_air_v_op_tag(al_nth(2, A3)) =:= 'imm-i')) of
                                                        true -> al_cons(['imm-sym', "rt_wasm_sget_sub"], xa_append_fast(BaseArgs, [al_nth(2, A3)]));
                                                        false -> nil
                                                    end
                                                end
                                            end
                                        end
                                    end
                            end,
                            case (Tcall =:= nil orelse Tcall =:= []) of
                                true -> Blks;
                                false ->
                                    xa_air_list_to_vec(
                                        [
                                            xa_air_mk_blk(
                                                xa_air_blk_id(B),
                                                xa_air_blk_name(B),
                                                xa_air_blk_params(B),
                                                xa_air_list_to_vec([I0]),
                                                xa_air_mk_term("tailcall.rt", Tcall, xa_air_term_src(Tm), nil),
                                                xa_air_blk_attrs(B)
                                            )
                                        ]
                                    )
                            end
                    end
            end
    end.

%% Run guard/alloc outlining, 2-arm ADT match outlining, cold-trap/const-ret dedup, and jump-chain merging on `fn`.
% local
xa_be_wasm_diet_guards_fn(Fn, Dm, DbgP) ->
    Blks0 = xa_air_fn_blocks(Fn),
    Nb0 = xa_air_v_nblks(Blks0),
    case (Nb0 =< 0) of
        true -> Fn;
        false ->
            Sc = xa_be_wasm_gd_scan_blks(Blks0, 0, Nb0, #{}, #{}),
            Vt0 = begin
                V = xa_air_fn_valtbl(Fn),
                case (V =:= nil orelse V =:= []) of
                    true -> #{};
                    false -> V
                end
            end,
            Ol = xa_be_wasm_gd_outline_blks(Blks0, 0, Nb0, al_car(Sc), al_cdr(Sc), Dm, Vt0, 0, nil),
            Blks1 = al_nth(0, Ol),
            Vt1 = al_nth(1, Ol),
            Entry = xa_air_blk_name(xa_air_v_blk_at(Blks1, 0)),
            Redir = xa_be_wasm_gd_trap_redir(Blks1, al_wrap((Nb0 - 1)), Entry, DbgP, #{}, #{}),
            Blks2 = case (al_len(Redir) =:= 0) of
                true -> Blks1;
                false -> xa_be_wasm_gd_apply_redir(Blks1, 0, Nb0, Redir, nil)
            end,
            St = xa_be_wasm_sf_blks(Blks2, 0, Nb0, nil, #{}, #{}, #{}, #{}),
            Reach = xa_be_wasm_cfg_reach([Entry], #{}, al_nth(3, St)),
            Rcfg = xa_be_wasm_build_reach_cfg(Blks2, 0, Nb0, Reach, al_nth(3, St), #{}, #{}, #{}),
            Blks3 = xa_be_wasm_gd_prune_merge(
                Blks2,
                0,
                Nb0,
                Entry,
                Reach,
                al_nth(2, St),
                al_nth(0, Rcfg),
                #{},
                #{},
                nil
            ),
            Nb3 = xa_air_v_nblks(Blks3),
            Sc3 = xa_be_wasm_gd_scan_blks(Blks3, 0, Nb3, #{}, #{}),
            In3 = xa_be_wasm_gd_pred_counts(Blks3, 0, Nb3, #{}),
            M2r = xa_be_wasm_gd_match2_blks(Blks3, 0, Nb3, Entry, al_car(Sc3), al_cdr(Sc3), In3, Vt1, 0, nil),
            Blks4 = al_nth(0, M2r),
            _Th1 = case (al_nth(2, M2r) =:= 0) of
                true -> Blks4;
                false ->
                    St4 = xa_be_wasm_sf_blks(Blks4, 0, Nb3, nil, #{}, #{}, #{}, #{}),
                    R4 = xa_be_wasm_cfg_reach([Entry], #{}, al_nth(3, St4)),
                    Rc4 = xa_be_wasm_build_reach_cfg(Blks4, 0, Nb3, R4, al_nth(3, St4), #{}, #{}, #{}),
                    xa_be_wasm_gd_prune_merge(Blks4, 0, Nb3, Entry, R4, al_nth(2, St4), al_nth(0, Rc4), #{}, #{}, nil)
            end,
            _Th2 = xa_be_wasm_gd_sget_blks(Fn, _Th1),
            xa_air_opt_rebuild_fn(Fn, _Th2)
    end.

%% Map `xa-be-wasm-diet-guards-fn` over function list `fns`.
% local
xa_be_wasm_diet_guards_fns(Fns, Dm, DbgP, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_wasm_diet_guards_fns(
                al_cdr(Fns),
                Dm,
                DbgP,
                al_cons(xa_be_wasm_diet_guards_fn(al_car(Fns), Dm, DbgP), Acc)
            )
    end.

%% Apply compact Wasm32 guard/alloc outlining, cold-trap dedup, jump-chain merging, and immediate non-rooting.
xa_be_wasm_diet_guards_mod(Lmod, Dm, DbgP) ->
    Fns1 = xa_be_wasm_diet_guards_fns(xa_air_mod_funcs(Lmod), Dm, DbgP, nil),
    Eng = #{},
    If1 = xa_be_wasm_imm_ret_round(Fns1, #{}, #{}, Eng),
    If2 = xa_be_wasm_imm_ret_round(Fns1, If1, If1, Eng),
    Fns2 = xa_be_wasm_stamp_imm_fns(Fns1, If2, Eng, nil),
    xa_air_mk_mod(xa_air_mod_name(Lmod), xa_air_mod_data(Lmod), Fns2, xa_air_mod_attrs(Lmod)).

%% Map Wasm section ID to its canonical Wasm spec order rank (0 for custom, -1 for unknown).
% local
xa_be_wasm_v_sec_rank(Id) ->
    case (Id =:= 0) of
        true -> 0;
        false -> case ((Id >= 1) andalso (Id =< 5)) of
            true -> Id;
            false -> case (Id =:= 13) of
                true -> 6;
                false -> case ((Id >= 6) andalso (Id =< 9)) of
                    true -> al_wrap((Id + 1));
                    false -> case (Id =:= 12) of
                        true -> 11;
                        false -> case (Id =:= 10) of
                            true -> 12;
                            false -> case (Id =:= 11) of
                                true -> 13;
                                false -> -1
                            end
                        end
                    end
                end
            end
        end
    end.

%% Read integer counter `k` from binary-verifier state map `st` (defaulting to 0).
% local
xa_be_wasm_v_sget(St, K) ->
    V = maps:get(K, St, nil),
    case (V =:= nil orelse V =:= []) of
        true -> 0;
        false -> V
    end.

%% True when Wasm options map `wo` enables flag `k`.
% local
xa_be_wasm_v_wo(Wo, K) ->
    ((not (Wo =:= nil orelse Wo =:= [])) andalso (not al_null(maps:get(K, Wo, nil)))).

%% Decode an unsigned LEB128 integer (up to 5 bytes, <= 2^32-1) from byte vector `bv[pos..end)`; returns `(val . next-pos)` or error string.
% local
xa_be_wasm_v_uleb(Bv, Pos, End, Sh, Acc) ->
    case (Pos >= End) of
        true -> "truncated ULEB128";
        false -> case (Sh > 28) of
            true -> "overlong ULEB128 (>5 bytes)";
            false -> B = al_at(Bv, Pos),
            Lo = (B band 127),
            V = (Acc bor al_wrap((Lo bsl (Sh band 63)))),
            case ((Sh =:= 28) andalso (Lo >= 16)) of
                true -> "ULEB128 exceeds u32";
                false -> case ((B band 128) =:= 0) of
                    true -> al_cons(V, al_wrap((Pos + 1)));
                    false -> xa_be_wasm_v_uleb(Bv, al_wrap((Pos + 1)), End, al_wrap((Sh + 7)), V)
                end
            end
        end
    end.

%% Decode a signed LEB128 i32 immediate (up to 5 bytes, validating 5th-byte sign bits) from `bv[pos..end)`.
% local
xa_be_wasm_v_sleb32(Bv, Pos, End, Sh, Acc) ->
    case (Pos >= End) of
        true -> "truncated SLEB128";
        false -> case (Sh > 28) of
            true -> "overlong SLEB128 (>5 bytes)";
            false -> B = al_at(Bv, Pos),
            Lo = (B band 127),
            V = (Acc bor al_wrap((Lo bsl (Sh band 63)))),
            case ((Sh =:= 28) andalso (not ((B band 128) =:= 0))) of
                true -> "overlong SLEB128 (>5 bytes)";
                false -> case ((Sh =:= 28) andalso (not (((B band 120) =:= 0) orelse ((B band 120) =:= 120)))) of
                    true -> "SLEB128 5th byte has invalid sign extension bits";
                    false -> case ((B band 128) =:= 0) of
                        true -> Ns = al_wrap((Sh + 7)),
                        Sv = case (Sh =:= 28) of
                            true -> U32 = (V band 4294967295),
                            case (not ((B band 8) =:= 0)) of
                                true -> (U32 - 4294967296);
                                false -> U32
                            end;
                            false -> case ((Ns < 32) andalso (not ((B band 64) =:= 0))) of
                                true -> al_wrap((V - al_wrap((1 bsl (Ns band 63)))));
                                false -> V
                            end
                        end,
                        al_cons(Sv, al_wrap((Pos + 1)));
                        false -> xa_be_wasm_v_sleb32(Bv, al_wrap((Pos + 1)), End, al_wrap((Sh + 7)), V)
                    end
                end
            end
        end
    end.

%% Skip a signed LEB128 i64 immediate (up to 10 bytes, validating 10th-byte sign bits) from `bv[pos..end)`; returns next offset or error string.
% local
xa_be_wasm_v_skip_sleb64(Bv, Pos, End, K) ->
    case (Pos >= End) of
        true -> "truncated SLEB64";
        false -> case (K >= 10) of
            true -> "overlong SLEB64 (>10 bytes)";
            false -> B = al_at(Bv, Pos),
            case ((K =:= 9) andalso (not ((B band 128) =:= 0))) of
                true -> "overlong SLEB64 (>10 bytes)";
                false -> case ((K =:= 9) andalso (not ((B =:= 0) orelse (B =:= 127)))) of
                    true -> "SLEB64 10th byte has invalid sign extension bits";
                    false -> case ((B band 128) =:= 0) of
                        true -> al_wrap((Pos + 1));
                        false -> xa_be_wasm_v_skip_sleb64(Bv, al_wrap((Pos + 1)), End, al_wrap((K + 1)))
                    end
                end
            end
        end
    end.

%% True when `vt` is a valid Wasm value type byte (i32/i64/f32/f64/v128/funcref/externref).
% local
xa_be_wasm_v_valtype_p(Vt) ->
    ((Vt =:= 127) orelse
        (Vt =:= 126) orelse
        (Vt =:= 125) orelse
        (Vt =:= 124) orelse
        (Vt =:= 123) orelse
        (Vt =:= 112) orelse
        (Vt =:= 111)).

%% True when `vt` is a valid Wasm value type allowed under options `wo` (rejecting `v128` under `--wasm-no-simd`).
% local
xa_be_wasm_v_valtype_ok_p(Vt, Wo) ->
    case al_truthy(xa_be_wasm_v_valtype_p(Vt)) of
        true ->
            ((not (Vt =:= 123)) orelse (not al_truthy(xa_be_wasm_v_wo(Wo, "no-simd"))));
        false -> nil
    end.

%% True when `rt` is a valid Wasm reference type byte (`funcref` 0x70 or `externref` 0x6F).
% local
xa_be_wasm_v_reftype_p(Rt) ->
    ((Rt =:= 112) orelse (Rt =:= 111)).

%% Skip `rem` value type bytes in `bv[pos..end)`, validating each against `wo`; returns next offset or error string.
% local
xa_be_wasm_v_valtypes(Bv, Pos, End, Rem, Wo) ->
    case (Rem =< 0) of
        true -> Pos;
        false -> case (Pos >= End) of
            true -> "truncated valtype vector";
            false -> case (not al_truthy(xa_be_wasm_v_valtype_ok_p(al_at(Bv, Pos), Wo))) of
                true -> ("invalid or forbidden valtype byte " ++ al_str(al_at(Bv, Pos)));
                false -> xa_be_wasm_v_valtypes(Bv, al_wrap((Pos + 1)), End, al_wrap((Rem - 1)), Wo)
            end
        end
    end.

%% Verify all `rem` function type entries in Wasm Type section (`id == 1`); returns nil or error string.
% local
xa_be_wasm_v_types(Bv, Pos, End, Rem, Wo) ->
    case (Rem =< 0) of
        true -> case (Pos =:= End) of
            true -> nil;
            false -> "trailing bytes in Type section"
        end;
        false -> case (Pos >= End) of
            true -> "truncated Type section entry";
            false -> case (not (al_at(Bv, Pos) =:= 96)) of
                true -> ("invalid Type section form byte " ++ al_str(al_at(Bv, Pos)));
                false -> Pr = xa_be_wasm_v_uleb(Bv, al_wrap((Pos + 1)), End, 0, 0),
                case is_list(Pr) of
                    true -> ("Type params: " ++ Pr);
                    false ->
                        P1 = xa_be_wasm_v_valtypes(Bv, al_cdr(Pr), End, al_car(Pr), Wo),
                        case is_list(P1) of
                            true -> ("Type params: " ++ P1);
                            false ->
                                Rr = xa_be_wasm_v_uleb(Bv, P1, End, 0, 0),
                                case is_list(Rr) of
                                    true -> ("Type results: " ++ Rr);
                                    false ->
                                        P2 = xa_be_wasm_v_valtypes(Bv, al_cdr(Rr), End, al_car(Rr), Wo),
                                        case is_list(P2) of
                                            true -> ("Type results: " ++ P2);
                                            false -> xa_be_wasm_v_types(Bv, P2, End, al_wrap((Rem - 1)), Wo)
                                        end
                                end
                        end
                end
            end
        end
    end.

%% Skip `rem` local-declaration `(count, valtype)` entries inside a Wasm Code body; checks valtypes and u32 total cap.
% local
xa_be_wasm_v_skip_locals(Bv, Pos, End, Rem, Tot, Wo) ->
    case (Rem =< 0) of
        true -> Pos;
        false ->
            Cr = xa_be_wasm_v_uleb(Bv, Pos, End, 0, 0),
            case is_list(Cr) of
                true -> Cr;
                false ->
                    P1 = al_cdr(Cr),
                    Ntot = (Tot + al_car(Cr)),
                    case (Ntot > 4294967295) of
                        true -> "local count sum exceeds u32 in Code body";
                        false -> case (P1 >= End) of
                            true -> "truncated local valtype in Code body";
                            false -> case (not al_truthy(xa_be_wasm_v_valtype_ok_p(al_at(Bv, P1), Wo))) of
                                true -> ("invalid or forbidden local valtype byte " ++ al_str(al_at(Bv, P1)));
                                false -> xa_be_wasm_v_skip_locals(Bv, al_wrap((P1 + 1)), End, al_wrap((Rem - 1)), Ntot, Wo)
                            end
                        end
                    end
            end
    end.

%% Verify `rem` ULEB128 type indices inside the Wasm Function section against `ntypes` and exact section boundary.
% local
xa_be_wasm_v_func_sec(Bv, Pos, End, Rem, Ntypes) ->
    case (Rem =< 0) of
        true ->
            case (Pos =:= End) of
                true -> nil;
                false -> "trailing bytes in Function section"
            end;
        false ->
            Tr = xa_be_wasm_v_uleb(Bv, Pos, End, 0, 0),
            case is_list(Tr) of
                true -> ("Function section type index: " ++ Tr);
                false -> case (al_car(Tr) >= Ntypes) of
                    true -> ("Function section type index " ++ (al_str(al_car(Tr)) ++ (" out of bounds (ntypes=" ++ (al_str(Ntypes) ++ ")"))));
                    false -> xa_be_wasm_v_func_sec(Bv, al_cdr(Tr), End, al_wrap((Rem - 1)), Ntypes)
                end
            end
    end.

%% Verify Wasm limits `(flag min [max])` at `bv[pos..end)` with upper bound `max-lim`; returns `(min . next-pos)` or error string.
% local
xa_be_wasm_v_limits(Bv, Pos, End, AllowShared, MaxLim) ->
    case (Pos >= End) of
        true -> "truncated limits flag";
        false ->
            Fl = al_at(Bv, Pos),
            HasMax = case (Fl =:= 1) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(AllowShared) of true -> (Fl =:= 3); false -> nil end
            end,
            OkFl = case (Fl =:= 0) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Fl =:= 1) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case al_truthy(AllowShared) of true -> (Fl =:= 3); false -> nil end
                    end
            end,
            case (not al_truthy(OkFl)) of
                true -> ("invalid limits flag " ++ al_str(Fl));
                false ->
                    Rmin = xa_be_wasm_v_uleb(Bv, al_wrap((Pos + 1)), End, 0, 0),
                    case is_list(Rmin) of
                        true -> ("limits min: " ++ Rmin);
                        false -> case (al_car(Rmin) > MaxLim) of
                            true -> ("limits min exceeds " ++ al_str(MaxLim));
                            false -> case (not al_truthy(HasMax)) of
                                true -> al_cons(al_car(Rmin), al_cdr(Rmin));
                                false -> Rmax = xa_be_wasm_v_uleb(Bv, al_cdr(Rmin), End, 0, 0),
                                case is_list(Rmax) of
                                    true -> ("limits max: " ++ Rmax);
                                    false -> case (al_car(Rmax) > MaxLim) of
                                        true -> ("limits max exceeds " ++ al_str(MaxLim));
                                        false -> case (al_car(Rmin) > al_car(Rmax)) of
                                            true -> "limits min exceeds max";
                                            false -> al_cons(al_car(Rmin), al_cdr(Rmax))
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Skip a UTF-8 length-prefixed name in `bv[pos..end)`; returns next offset or error string.
% local
xa_be_wasm_v_skip_name(Bv, Pos, End) ->
    Lr = xa_be_wasm_v_uleb(Bv, Pos, End, 0, 0),
    case is_list(Lr) of
        true -> ("name: " ++ Lr);
        false ->
            P1 = al_wrap((al_cdr(Lr) + al_car(Lr))),
            case (P1 > End) of
                true -> "name overruns section";
                false -> P1
            end
    end.

%% Collect bytes `bv[pos..end)` into a forward byte list for injective export-name deduplication.
% local
xa_be_wasm_v_slice_bs(Bv, Pos, End, Acc) ->
    case (Pos >= End) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_v_slice_bs(Bv, al_wrap((Pos + 1)), End, al_cons(al_at(Bv, Pos), Acc))
    end.

%% Verify a Custom section (`id == 0`) name framing and `--wasm-strip` `"name"` omission.
% local
xa_be_wasm_v_custom(Bv, P0, P1, Wo) ->
    Lr = xa_be_wasm_v_uleb(Bv, P0, P1, 0, 0),
    case is_list(Lr) of
        true -> ("Custom section name: " ++ Lr);
        false ->
            Nlen = al_car(Lr),
            Ns = al_cdr(Lr),
            Ne = al_wrap((Ns + Nlen)),
            case (Ne > P1) of
                true -> "Custom section name overruns section";
                false -> case (al_truthy(xa_be_wasm_v_wo(Wo, "strip")) andalso
                    (Nlen =:= 4) andalso
                    (al_at(Bv, Ns) =:= 110) andalso
                    (al_at(Bv, al_wrap((Ns + 1))) =:= 97) andalso
                    (al_at(Bv, al_wrap((Ns + 2))) =:= 109) andalso
                    (al_at(Bv, al_wrap((Ns + 3))) =:= 101)) of
                    true -> "Custom \"name\" section emitted under --wasm-strip";
                    false -> nil
                end
            end
    end.

%% Parse `rem` Import section entries (`id == 2`), validating descriptors, type indices, and single-memory uniqueness.
% local
xa_be_wasm_v_imports(Bv, Pos, End, Rem, St, Wo) ->
    case (Rem =< 0) of
        true ->
            case (Pos =:= End) of
                true -> St;
                false -> "trailing bytes in Import section"
            end;
        false ->
            P1 = xa_be_wasm_v_skip_name(Bv, Pos, End),
            case is_list(P1) of
                true -> ("import module " ++ P1);
                false ->
                    P2 = xa_be_wasm_v_skip_name(Bv, P1, End),
                    case is_list(P2) of
                        true -> ("import field " ++ P2);
                        false -> case (P2 >= End) of
                            true -> "truncated import descriptor";
                            false -> Kind = al_at(Bv, P2),
                            P3 = al_wrap((P2 + 1)),
                            Ntypes = xa_be_wasm_v_sget(St, "ntypes"),
                            case (Kind =:= 0) of
                                true -> Tr = xa_be_wasm_v_uleb(Bv, P3, End, 0, 0),
                                case is_list(Tr) of
                                    true -> Tr;
                                    false -> case (al_car(Tr) >= Ntypes) of
                                        true -> "function import type index out of bounds";
                                        false -> xa_be_wasm_v_imports(
                                            Bv,
                                            al_cdr(Tr),
                                            End,
                                            al_wrap((Rem - 1)),
                                            al_put(St, "nimp-fn", al_wrap((xa_be_wasm_v_sget(St, "nimp-fn") + 1))),
                                            Wo
                                        )
                                    end
                                end;
                                false -> case (Kind =:= 1) of
                                    true -> case (P3 >= End) of
                                        true -> "truncated table import";
                                        false -> case (not al_truthy(xa_be_wasm_v_reftype_p(al_at(Bv, P3)))) of
                                            true -> "invalid table import reftype";
                                            false -> Lr = xa_be_wasm_v_limits(Bv, al_wrap((P3 + 1)), End, nil, 4294967295),
                                            case is_list(Lr) of
                                                true -> Lr;
                                                false ->
                                                    xa_be_wasm_v_imports(
                                                        Bv,
                                                        al_cdr(Lr),
                                                        End,
                                                        al_wrap((Rem - 1)),
                                                        al_put(St, "nimp-tab", al_wrap((xa_be_wasm_v_sget(St, "nimp-tab") + 1))),
                                                        Wo
                                                    )
                                            end
                                        end
                                    end;
                                    false -> case (Kind =:= 2) of
                                        true -> case (xa_be_wasm_v_sget(St, "nmem") > 0) of
                                            true -> "multiple linear memories declared/imported";
                                            false ->
                                                Lr_1 = xa_be_wasm_v_limits(Bv, P3, End, true, 65536),
                                                case is_list(Lr_1) of
                                                    true -> Lr_1;
                                                    false ->
                                                        xa_be_wasm_v_imports(
                                                            Bv,
                                                            al_cdr(Lr_1),
                                                            End,
                                                            al_wrap((Rem - 1)),
                                                            al_put(al_put(St, "nmem", 1), "min-pages", al_car(Lr_1)),
                                                            Wo
                                                        )
                                                end
                                        end;
                                        false -> case (Kind =:= 3) of
                                            true -> case (al_wrap((P3 + 2)) > End) of
                                                true -> "truncated global import";
                                                false -> case (not al_truthy(xa_be_wasm_v_valtype_ok_p(al_at(Bv, P3), Wo))) of
                                                    true -> "invalid or forbidden global import valtype";
                                                    false -> case ((not (al_at(Bv, al_wrap((P3 + 1))) =:= 0)) andalso (not (al_at(Bv, al_wrap((P3 + 1))) =:= 1))) of
                                                        true -> "invalid global import mutability flag";
                                                        false -> xa_be_wasm_v_imports(
                                                            Bv,
                                                            al_wrap((P3 + 2)),
                                                            End,
                                                            al_wrap((Rem - 1)),
                                                            al_put(St, "nimp-glob", al_wrap((xa_be_wasm_v_sget(St, "nimp-glob") + 1))),
                                                            Wo
                                                        )
                                                    end
                                                end
                                            end;
                                            false -> case (Kind =:= 4) of
                                                true -> case al_truthy(xa_be_wasm_v_wo(Wo, "no-eh")) of
                                                    true -> "tag import emitted under --wasm-no-eh";
                                                    false -> case (P3 >= End) of
                                                        true -> "truncated tag import";
                                                        false -> case (not (al_at(Bv, P3) =:= 0)) of
                                                            true -> "invalid tag import attribute byte";
                                                            false -> Tr_1 = xa_be_wasm_v_uleb(Bv, al_wrap((P3 + 1)), End, 0, 0),
                                                            case is_list(Tr_1) of
                                                                true -> Tr_1;
                                                                false -> case (al_car(Tr_1) >= Ntypes) of
                                                                    true -> "tag import type index out of bounds";
                                                                    false -> xa_be_wasm_v_imports(
                                                                        Bv,
                                                                        al_cdr(Tr_1),
                                                                        End,
                                                                        al_wrap((Rem - 1)),
                                                                        al_put(St, "ntag", al_wrap((xa_be_wasm_v_sget(St, "ntag") + 1))),
                                                                        Wo
                                                                    )
                                                                end
                                                            end
                                                        end
                                                    end
                                                end;
                                                false -> ("unknown import kind " ++ al_str(Kind))
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Verify `rem` Table section (`id == 4`) entries; returns nil or error string.
% local
xa_be_wasm_v_tables(Bv, Pos, End, Rem) ->
    case (Rem =< 0) of
        true -> case (Pos =:= End) of
            true -> nil;
            false -> "trailing bytes in Table section"
        end;
        false -> case (Pos >= End) of
            true -> "truncated Table entry";
            false -> case (not al_truthy(xa_be_wasm_v_reftype_p(al_at(Bv, Pos)))) of
                true -> "invalid Table reftype byte";
                false -> Lr = xa_be_wasm_v_limits(Bv, al_wrap((Pos + 1)), End, nil, 4294967295),
                case is_list(Lr) of
                    true -> ("Table limits: " ++ Lr);
                    false -> xa_be_wasm_v_tables(Bv, al_cdr(Lr), End, al_wrap((Rem - 1)))
                end
            end
        end
    end.

%% Verify `rem` Tag section (`id == 13`) entries against `ntypes` and `--wasm-no-eh`; returns nil or error string.
% local
xa_be_wasm_v_tags(Bv, Pos, End, Rem, Ntypes, Wo) ->
    case al_truthy(xa_be_wasm_v_wo(Wo, "no-eh")) of
        true -> "Tag section emitted under --wasm-no-eh";
        false -> case (Rem =< 0) of
            true -> case (Pos =:= End) of
                true -> nil;
                false -> "trailing bytes in Tag section"
            end;
            false -> case (Pos >= End) of
                true -> "truncated Tag entry";
                false -> case (not (al_at(Bv, Pos) =:= 0)) of
                    true -> "invalid Tag attribute byte";
                    false -> Tr = xa_be_wasm_v_uleb(Bv, al_wrap((Pos + 1)), End, 0, 0),
                    case is_list(Tr) of
                        true -> ("Tag type index: " ++ Tr);
                        false -> case (al_car(Tr) >= Ntypes) of
                            true -> "Tag type index out of bounds";
                            false -> xa_be_wasm_v_tags(Bv, al_cdr(Tr), End, al_wrap((Rem - 1)), Ntypes, Wo)
                        end
                    end
                end
            end
        end
    end.

%% Verify one constant expression in `bv[pos..end)` ending in `0x0B`; returns next offset after `0x0B` or error string.
% local
xa_be_wasm_v_const_expr(Bv, Pos, End, St, Wo) ->
    case (Pos >= End) of
        true -> "truncated constant expression";
        false ->
            Op = al_at(Bv, Pos),
            P1 = al_wrap((Pos + 1)),
            case (Op =:= 11) of
                true -> P1;
                false -> case (Op =:= 65) of
                    true -> R = xa_be_wasm_v_sleb32(Bv, P1, End, 0, 0),
                    case is_list(R) of
                        true -> R;
                        false -> xa_be_wasm_v_const_expr(Bv, al_cdr(R), End, St, Wo)
                    end;
                    false -> case (Op =:= 66) of
                        true -> P2 = xa_be_wasm_v_skip_sleb64(Bv, P1, End, 0),
                        case is_list(P2) of
                            true -> P2;
                            false -> xa_be_wasm_v_const_expr(Bv, P2, End, St, Wo)
                        end;
                        false -> case (Op =:= 67) of
                            true -> case (al_wrap((P1 + 4)) > End) of
                                true -> "truncated f32.const";
                                false -> xa_be_wasm_v_const_expr(Bv, al_wrap((P1 + 4)), End, St, Wo)
                            end;
                            false -> case (Op =:= 68) of
                                true -> case (al_wrap((P1 + 8)) > End) of
                                    true -> "truncated f64.const";
                                    false -> xa_be_wasm_v_const_expr(Bv, al_wrap((P1 + 8)), End, St, Wo)
                                end;
                                false -> case (Op =:= 35) of
                                    true -> R_1 = xa_be_wasm_v_uleb(Bv, P1, End, 0, 0),
                                    case is_list(R_1) of
                                        true -> R_1;
                                        false -> case (al_car(R_1) >= xa_be_wasm_v_sget(St, "nimp-glob")) of
                                            true -> "const expr global.get out of imported-global bounds";
                                            false -> xa_be_wasm_v_const_expr(Bv, al_cdr(R_1), End, St, Wo)
                                        end
                                    end;
                                    false -> case (Op =:= 208) of
                                        true -> case ((P1 >= End) orelse (not al_truthy(xa_be_wasm_v_reftype_p(al_at(Bv, P1))))) of
                                            true -> "invalid ref.null reftype in const expr";
                                            false -> xa_be_wasm_v_const_expr(Bv, al_wrap((P1 + 1)), End, St, Wo)
                                        end;
                                        false -> case (Op =:= 210) of
                                            true -> R_2 = xa_be_wasm_v_uleb(Bv, P1, End, 0, 0),
                                            Nf = al_wrap((xa_be_wasm_v_sget(St, "nimp-fn") + xa_be_wasm_v_sget(St, "nfunc"))),
                                            case is_list(R_2) of
                                                true -> R_2;
                                                false -> case (al_car(R_2) >= Nf) of
                                                    true -> "const expr ref.func index out of bounds";
                                                    false -> xa_be_wasm_v_const_expr(Bv, al_cdr(R_2), End, St, Wo)
                                                end
                                            end;
                                            false -> case (Op =:= 253) of
                                                true -> case al_truthy(xa_be_wasm_v_wo(Wo, "no-simd")) of
                                                    true -> "SIMD v128.const emitted under --wasm-no-simd";
                                                    false -> case ((P1 >= End) orelse (not (al_at(Bv, P1) =:= 12)) orelse (al_wrap((P1 + 17)) > End)) of
                                                        true -> "invalid or truncated SIMD const expr";
                                                        false -> xa_be_wasm_v_const_expr(Bv, al_wrap((P1 + 17)), End, St, Wo)
                                                    end
                                                end;
                                                false -> ("invalid opcode " ++ (al_str(Op) ++ " in constant expression"))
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

%% Verify `rem` Global section (`id == 6`) entries; returns nil or error string.
% local
xa_be_wasm_v_globals(Bv, Pos, End, Rem, St, Wo) ->
    case (Rem =< 0) of
        true -> case (Pos =:= End) of
            true -> nil;
            false -> "trailing bytes in Global section"
        end;
        false -> case (al_wrap((Pos + 2)) > End) of
            true -> "truncated Global entry";
            false -> case (not al_truthy(xa_be_wasm_v_valtype_ok_p(al_at(Bv, Pos), Wo))) of
                true -> "invalid or forbidden Global valtype";
                false -> case ((not (al_at(Bv, al_wrap((Pos + 1))) =:= 0)) andalso
                    (not (al_at(Bv, al_wrap((Pos + 1))) =:= 1))) of
                    true -> "invalid Global mutability flag";
                    false -> P2 = xa_be_wasm_v_const_expr(Bv, al_wrap((Pos + 2)), End, St, Wo),
                    case is_list(P2) of
                        true -> ("Global init: " ++ P2);
                        false -> xa_be_wasm_v_globals(Bv, P2, End, al_wrap((Rem - 1)), St, Wo)
                    end
                end
            end
        end
    end.

%% Verify `rem` Export section (`id == 7`) entries: unique names, valid kind, and in-bounds index.
% local
xa_be_wasm_v_exports(Bv, Pos, End, Rem, St, Seen) ->
    case (Rem =< 0) of
        true ->
            case (Pos =:= End) of
                true -> nil;
                false -> "trailing bytes in Export section"
            end;
        false ->
            Lr = xa_be_wasm_v_uleb(Bv, Pos, End, 0, 0),
            case is_list(Lr) of
                true -> ("Export name: " ++ Lr);
                false ->
                    Ns = al_cdr(Lr),
                    Ne = al_wrap((Ns + al_car(Lr))),
                    case (Ne > End) of
                        true -> "Export name overruns section";
                        false -> case (Ne >= End) of
                            true -> "truncated Export descriptor";
                            false -> Nk = format_sexp(xa_be_wasm_v_slice_bs(Bv, Ns, Ne, nil)),
                            Kind = al_at(Bv, Ne),
                            Ir = xa_be_wasm_v_uleb(Bv, al_wrap((Ne + 1)), End, 0, 0),
                            case (not al_null(maps:get(Nk, Seen, nil))) of
                                true -> "duplicate Export name";
                                false -> case is_list(Ir) of
                                    true -> ("Export index: " ++ Ir);
                                    false -> Idx = al_car(Ir),
                                    Lim = case (Kind =:= 0) of
                                        true -> al_wrap((xa_be_wasm_v_sget(St, "nimp-fn") + xa_be_wasm_v_sget(St, "nfunc")));
                                        false -> case (Kind =:= 1) of
                                            true -> al_wrap((xa_be_wasm_v_sget(St, "nimp-tab") + xa_be_wasm_v_sget(St, "ntab")));
                                            false -> case (Kind =:= 2) of
                                                true -> xa_be_wasm_v_sget(St, "nmem");
                                                false -> case (Kind =:= 3) of
                                                    true -> al_wrap((xa_be_wasm_v_sget(St, "nimp-glob") + xa_be_wasm_v_sget(St, "nglob")));
                                                    false -> case (Kind =:= 4) of
                                                        true -> xa_be_wasm_v_sget(St, "ntag");
                                                        false -> -1
                                                    end
                                                end
                                            end
                                        end
                                    end,
                                    case (Lim < 0) of
                                        true -> ("unknown Export kind " ++ al_str(Kind));
                                        false -> case (Idx >= Lim) of
                                            true -> ("Export index " ++ (al_str(Idx) ++ (" out of bounds for kind " ++ al_str(Kind))));
                                            false -> xa_be_wasm_v_exports(Bv, al_cdr(Ir), End, al_wrap((Rem - 1)), St, al_put(Seen, Nk, true))
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Verify `rem` function indices in an Element segment against total function count `nf`.
% local
xa_be_wasm_v_elem_fidxs(Bv, Pos, End, Rem, Nf) ->
    case (Rem =< 0) of
        true -> Pos;
        false ->
            Fr = xa_be_wasm_v_uleb(Bv, Pos, End, 0, 0),
            case is_list(Fr) of
                true -> ("Element func index: " ++ Fr);
                false -> case (al_car(Fr) >= Nf) of
                    true -> "Element func index out of bounds";
                    false -> xa_be_wasm_v_elem_fidxs(Bv, al_cdr(Fr), End, al_wrap((Rem - 1)), Nf)
                end
            end
    end.

%% Verify `rem` active Element segments (`id == 9`); returns nil or error string.
% local
xa_be_wasm_v_elems(Bv, Pos, End, Rem, St) ->
    case (Rem =< 0) of
        true -> case (Pos =:= End) of
            true -> nil;
            false -> "trailing bytes in Element section"
        end;
        false -> case (al_wrap((xa_be_wasm_v_sget(St, "nimp-tab") + xa_be_wasm_v_sget(St, "ntab"))) =< 0) of
            true -> "Element segment present without table";
            false -> Fr = xa_be_wasm_v_uleb(Bv, Pos, End, 0, 0),
            case is_list(Fr) of
                true -> ("Element flag: " ++ Fr);
                false -> case (not (al_car(Fr) =:= 0)) of
                    true -> "unsupported non-active Element segment flag";
                    false -> case ((al_cdr(Fr) >= End) orelse (not (al_at(Bv, al_cdr(Fr)) =:= 65))) of
                        true -> "Element segment expected i32.const offset";
                        false -> Or1 = xa_be_wasm_v_sleb32(Bv, al_wrap((al_cdr(Fr) + 1)), End, 0, 0),
                        case is_list(Or1) of
                            true -> ("Element offset: " ++ Or1);
                            false -> case ((al_cdr(Or1) >= End) orelse (not (al_at(Bv, al_cdr(Or1)) =:= 11))) of
                                true -> "Element offset missing 0x0B end";
                                false -> Nr = xa_be_wasm_v_uleb(Bv, al_wrap((al_cdr(Or1) + 1)), End, 0, 0),
                                case is_list(Nr) of
                                    true -> ("Element func count: " ++ Nr);
                                    false ->
                                        P2 = xa_be_wasm_v_elem_fidxs(
                                            Bv,
                                            al_cdr(Nr),
                                            End,
                                            al_car(Nr),
                                            al_wrap((xa_be_wasm_v_sget(St, "nimp-fn") + xa_be_wasm_v_sget(St, "nfunc")))
                                        ),
                                        case is_list(P2) of
                                            true -> P2;
                                            false -> xa_be_wasm_v_elems(Bv, P2, End, al_wrap((Rem - 1)), St)
                                        end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Verify `rem` ULEB128 branch labels in `br_table` are each `< depth`; returns next offset or error string.
% local
xa_be_wasm_v_br_tbl(Bv, Pos, End, Rem, Depth) ->
    case (Rem =< 0) of
        true -> Pos;
        false ->
            Lr = xa_be_wasm_v_uleb(Bv, Pos, End, 0, 0),
            case is_list(Lr) of
                true -> ("br_table label: " ++ Lr);
                false -> case (al_car(Lr) >= Depth) of
                    true -> "br_table label exceeds block nesting depth";
                    false -> xa_be_wasm_v_br_tbl(Bv, al_cdr(Lr), End, al_wrap((Rem - 1)), Depth)
                end
            end
    end.

%% Verify 16 `i8x16.shuffle` lane bytes in `bv[pos..pos+16)` are all `< 32`; returns `pos+16` or error string.
% local
xa_be_wasm_v_shuf_lanes(Bv, Pos, End, K) ->
    case (K >= 16) of
        true -> Pos;
        false -> case (Pos >= End) of
            true -> "truncated i8x16.shuffle lane mask";
            false -> case (al_at(Bv, Pos) >= 32) of
                true -> "i8x16.shuffle lane index >= 32";
                false -> xa_be_wasm_v_shuf_lanes(Bv, al_wrap((Pos + 1)), End, al_wrap((K + 1)))
            end
        end
    end.

%% Maximum valid lane index for a SIMD128 lane extract/replace/load/store sub-opcode, or 0 if not a lane op.
% local
xa_be_wasm_v_simd_lane_max(Sub) ->
    case (((Sub >= 21) andalso (Sub =< 23)) orelse (Sub =:= 84) orelse (Sub =:= 88)) of
        true -> 16;
        false -> case (((Sub >= 24) andalso (Sub =< 26)) orelse (Sub =:= 85) orelse (Sub =:= 89)) of
            true -> 8;
            false -> case (((Sub >= 27) andalso (Sub =< 28)) orelse
                ((Sub >= 31) andalso (Sub =< 32)) orelse
                (Sub =:= 86) orelse
                (Sub =:= 90)) of
                true -> 4;
                false -> case (((Sub >= 29) andalso (Sub =< 30)) orelse
                    ((Sub >= 33) andalso (Sub =< 34)) orelse
                    (Sub =:= 87) orelse
                    (Sub =:= 91)) of
                    true -> 2;
                    false -> 0
                end
            end
        end
    end.

%% Verify immediates of a `0xFD` SIMD128 instruction starting after `0xFD`; returns next offset or error string.
% local
xa_be_wasm_v_inst_simd(Bv, Pos, End, St, Wo) ->
    case al_truthy(xa_be_wasm_v_wo(Wo, "no-simd")) of
        true -> "SIMD128 opcode emitted under --wasm-no-simd";
        false ->
            Sr = xa_be_wasm_v_uleb(Bv, Pos, End, 0, 0),
            case is_list(Sr) of
                true -> ("SIMD sub-opcode: " ++ Sr);
                false ->
                    Sub = al_car(Sr),
                    P = al_cdr(Sr),
                    Nmem = xa_be_wasm_v_sget(St, "nmem"),
                    case ((Sub =< 11) orelse (Sub =:= 92) orelse (Sub =:= 93)) of
                        true -> case (Nmem =< 0) of
                            true -> "SIMD memory op without linear memory";
                            false ->
                                R1 = xa_be_wasm_v_uleb(Bv, P, End, 0, 0),
                                case is_list(R1) of
                                    true -> R1;
                                    false ->
                                        R2 = xa_be_wasm_v_uleb(Bv, al_cdr(R1), End, 0, 0),
                                        case is_list(R2) of
                                            true -> R2;
                                            false -> al_cdr(R2)
                                        end
                                end
                        end;
                        false -> case (Sub =:= 12) of
                            true -> case (al_wrap((P + 16)) > End) of
                                true -> "truncated v128.const";
                                false -> al_wrap((P + 16))
                            end;
                            false -> case (Sub =:= 13) of
                                true -> xa_be_wasm_v_shuf_lanes(Bv, P, End, 0);
                                false -> case ((Sub >= 21) andalso (Sub =< 34)) of
                                    true -> case (P >= End) of
                                        true -> "truncated SIMD lane immediate";
                                        false -> case (al_at(Bv, P) >= xa_be_wasm_v_simd_lane_max(Sub)) of
                                            true -> "SIMD lane index out of range";
                                            false -> al_wrap((P + 1))
                                        end
                                    end;
                                    false -> case ((Sub >= 84) andalso (Sub =< 91)) of
                                        true -> case (Nmem =< 0) of
                                            true -> "SIMD lane memory op without linear memory";
                                            false ->
                                                R1_1 = xa_be_wasm_v_uleb(Bv, P, End, 0, 0),
                                                case is_list(R1_1) of
                                                    true -> R1_1;
                                                    false ->
                                                        R2_1 = xa_be_wasm_v_uleb(Bv, al_cdr(R1_1), End, 0, 0),
                                                        case is_list(R2_1) of
                                                            true -> R2_1;
                                                            false -> case (al_cdr(R2_1) >= End) of
                                                                true -> "truncated SIMD memory lane byte";
                                                                false -> case (al_at(Bv, al_cdr(R2_1)) >= xa_be_wasm_v_simd_lane_max(Sub)) of
                                                                    true -> "SIMD memory lane out of range";
                                                                    false -> al_wrap((al_cdr(R2_1) + 1))
                                                                end
                                                            end
                                                        end
                                                end
                                        end;
                                        false -> case (Sub =< 255) of
                                            true -> P;
                                            false -> ("unknown SIMD128 sub-opcode " ++ al_str(Sub))
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Verify immediates of a `0xFC` prefixed instruction starting after `0xFC`; returns next offset or error string.
% local
xa_be_wasm_v_inst_fc(Bv, Pos, End, St) ->
    Sr = xa_be_wasm_v_uleb(Bv, Pos, End, 0, 0),
    case is_list(Sr) of
        true -> ("0xFC sub-opcode: " ++ Sr);
        false ->
            Sub = al_car(Sr),
            P = al_cdr(Sr),
            Nmem = xa_be_wasm_v_sget(St, "nmem"),
            case (Sub =< 7) of
                true -> P;
                false -> case (Sub =:= 8) of
                    true -> case (Nmem =< 0) of
                        true -> "memory.init without linear memory";
                        false ->
                            R1 = xa_be_wasm_v_uleb(Bv, P, End, 0, 0),
                            case is_list(R1) of
                                true -> R1;
                                false -> case ((al_cdr(R1) >= End) orelse (not (al_at(Bv, al_cdr(R1)) =:= 0))) of
                                    true -> "bad memory.init memidx";
                                    false -> al_wrap((al_cdr(R1) + 1))
                                end
                            end
                    end;
                    false -> case (Sub =:= 9) of
                        true -> R1_1 = xa_be_wasm_v_uleb(Bv, P, End, 0, 0),
                        case is_list(R1_1) of
                            true -> R1_1;
                            false -> al_cdr(R1_1)
                        end;
                        false -> case (Sub =:= 10) of
                            true -> case (Nmem =< 0) of
                                true -> "memory.copy without linear memory";
                                false -> case ((al_wrap((P + 2)) > End) orelse
                                    (not (al_at(Bv, P) =:= 0)) orelse
                                    (not (al_at(Bv, al_wrap((P + 1))) =:= 0))) of
                                    true -> "bad memory.copy memidx";
                                    false -> al_wrap((P + 2))
                                end
                            end;
                            false -> case (Sub =:= 11) of
                                true -> case (Nmem =< 0) of
                                    true -> "memory.fill without linear memory";
                                    false -> case ((P >= End) orelse (not (al_at(Bv, P) =:= 0))) of
                                        true -> "bad memory.fill memidx";
                                        false -> al_wrap((P + 1))
                                    end
                                end;
                                false -> ("unknown 0xFC sub-opcode " ++ al_str(Sub))
                            end
                        end
                    end
                end
            end
    end.

%% Verify block-type immediate of `block`/`loop`/`if`/`try` at `bv[pos..end)`; returns next offset or error string.
% local
xa_be_wasm_v_blocktype(Bv, Pos, End, St, Wo) ->
    case (Pos >= End) of
        true -> "truncated blocktype";
        false ->
            B = al_at(Bv, Pos),
            case ((B =:= 64) orelse al_truthy(xa_be_wasm_v_valtype_ok_p(B, Wo))) of
                true -> al_wrap((Pos + 1));
                false -> case (B =:= 123) of
                    true -> "v128 blocktype emitted under --wasm-no-simd";
                    false -> Sr = xa_be_wasm_v_sleb32(Bv, Pos, End, 0, 0),
                    case is_list(Sr) of
                        true -> ("blocktype: " ++ Sr);
                        false -> case ((al_car(Sr) < 0) orelse (al_car(Sr) >= xa_be_wasm_v_sget(St, "ntypes"))) of
                            true -> "blocktype type index out of bounds";
                            false -> al_cdr(Sr)
                        end
                    end
                end
            end
    end.

%% Decode and verify one non-structural Wasm instruction at `bv[pos..end)` with opcode `op`; returns next offset or error string.
% local
xa_be_wasm_v_inst_step(Op, Bv, P1, End, Depth, St, Wo) ->
    Nf = al_wrap((xa_be_wasm_v_sget(St, "nimp-fn") + xa_be_wasm_v_sget(St, "nfunc"))),
    Ntab = al_wrap((xa_be_wasm_v_sget(St, "nimp-tab") + xa_be_wasm_v_sget(St, "ntab"))),
    Nglob = al_wrap((xa_be_wasm_v_sget(St, "nimp-glob") + xa_be_wasm_v_sget(St, "nglob"))),
    Ntypes = xa_be_wasm_v_sget(St, "ntypes"),
    Ntag = xa_be_wasm_v_sget(St, "ntag"),
    case ((Op =< 1) orelse
        (Op =:= 15) orelse
        (Op =:= 26) orelse
        (Op =:= 27) orelse
        (Op =:= 209) orelse
        ((Op >= 69) andalso (Op =< 196))) of
        true -> P1;
        false -> case (Op =:= 28) of
            true -> Cr = xa_be_wasm_v_uleb(Bv, P1, End, 0, 0),
            case is_list(Cr) of
                true -> Cr;
                false -> xa_be_wasm_v_valtypes(Bv, al_cdr(Cr), End, al_car(Cr), Wo)
            end;
            false -> case ((Op =:= 12) orelse (Op =:= 13) orelse (Op =:= 9)) of
                true -> case ((Op =:= 9) andalso al_truthy(xa_be_wasm_v_wo(Wo, "no-eh"))) of
                    true -> "rethrow emitted under --wasm-no-eh";
                    false ->
                        R = xa_be_wasm_v_uleb(Bv, P1, End, 0, 0),
                        case is_list(R) of
                            true -> R;
                            false -> case (al_car(R) >= Depth) of
                                true -> "branch label exceeds nesting depth";
                                false -> al_cdr(R)
                            end
                        end
                end;
                false -> case (Op =:= 14) of
                    true -> Cr_1 = xa_be_wasm_v_uleb(Bv, P1, End, 0, 0),
                    case is_list(Cr_1) of
                        true -> Cr_1;
                        false -> xa_be_wasm_v_br_tbl(Bv, al_cdr(Cr_1), End, al_wrap((al_car(Cr_1) + 1)), Depth)
                    end;
                    false -> case (Op =:= 8) of
                        true -> case al_truthy(xa_be_wasm_v_wo(Wo, "no-eh")) of
                            true -> "throw emitted under --wasm-no-eh";
                            false ->
                                R_1 = xa_be_wasm_v_uleb(Bv, P1, End, 0, 0),
                                case is_list(R_1) of
                                    true -> R_1;
                                    false -> case (al_car(R_1) >= Ntag) of
                                        true -> "throw tag index out of bounds";
                                        false -> al_cdr(R_1)
                                    end
                                end
                        end;
                        false -> case ((Op =:= 16) orelse (Op =:= 18) orelse (Op =:= 210)) of
                            true -> case ((Op =:= 18) andalso al_truthy(xa_be_wasm_v_wo(Wo, "no-tail-call"))) of
                                true -> "return_call emitted under --wasm-no-tail-call";
                                false ->
                                    R_2 = xa_be_wasm_v_uleb(Bv, P1, End, 0, 0),
                                    case is_list(R_2) of
                                        true -> R_2;
                                        false -> case (al_car(R_2) >= Nf) of
                                            true -> "call/ref.func function index out of bounds";
                                            false -> al_cdr(R_2)
                                        end
                                    end
                            end;
                            false -> case ((Op =:= 17) orelse (Op =:= 19)) of
                                true -> case ((Op =:= 19) andalso al_truthy(xa_be_wasm_v_wo(Wo, "no-tail-call"))) of
                                    true -> "return_call_indirect emitted under --wasm-no-tail-call";
                                    false ->
                                        R1 = xa_be_wasm_v_uleb(Bv, P1, End, 0, 0),
                                        case is_list(R1) of
                                            true -> R1;
                                            false -> case (al_car(R1) >= Ntypes) of
                                                true -> "call_indirect type index out of bounds";
                                                false -> R2 = xa_be_wasm_v_uleb(Bv, al_cdr(R1), End, 0, 0),
                                                case is_list(R2) of
                                                    true -> R2;
                                                    false -> case (al_car(R2) >= Ntab) of
                                                        true -> "call_indirect table index out of bounds";
                                                        false -> al_cdr(R2)
                                                    end
                                                end
                                            end
                                        end
                                end;
                                false -> case ((Op >= 32) andalso (Op =< 34)) of
                                    true -> R_3 = xa_be_wasm_v_uleb(Bv, P1, End, 0, 0),
                                    case is_list(R_3) of
                                        true -> R_3;
                                        false -> al_cdr(R_3)
                                    end;
                                    false -> case ((Op =:= 35) orelse (Op =:= 36)) of
                                        true -> R_4 = xa_be_wasm_v_uleb(Bv, P1, End, 0, 0),
                                        case is_list(R_4) of
                                            true -> R_4;
                                            false -> case (al_car(R_4) >= Nglob) of
                                                true -> "global.get/set index out of bounds";
                                                false -> al_cdr(R_4)
                                            end
                                        end;
                                        false -> case ((Op =:= 37) orelse (Op =:= 38)) of
                                            true -> R_5 = xa_be_wasm_v_uleb(Bv, P1, End, 0, 0),
                                            case is_list(R_5) of
                                                true -> R_5;
                                                false -> case (al_car(R_5) >= Ntab) of
                                                    true -> "table.get/set index out of bounds";
                                                    false -> al_cdr(R_5)
                                                end
                                            end;
                                            false -> case ((Op >= 40) andalso (Op =< 62)) of
                                                true -> case (xa_be_wasm_v_sget(St, "nmem") =< 0) of
                                                    true -> "memory load/store without linear memory";
                                                    false ->
                                                        R1_1 = xa_be_wasm_v_uleb(Bv, P1, End, 0, 0),
                                                        case is_list(R1_1) of
                                                            true -> R1_1;
                                                            false ->
                                                                R2_1 = xa_be_wasm_v_uleb(Bv, al_cdr(R1_1), End, 0, 0),
                                                                case is_list(R2_1) of
                                                                    true -> R2_1;
                                                                    false -> al_cdr(R2_1)
                                                                end
                                                        end
                                                end;
                                                false -> case ((Op =:= 63) orelse (Op =:= 64)) of
                                                    true -> case (xa_be_wasm_v_sget(St, "nmem") =< 0) of
                                                        true -> "memory.size/grow without linear memory";
                                                        false -> case ((P1 >= End) orelse (not (al_at(Bv, P1) =:= 0))) of
                                                            true -> "invalid memory.size/grow index";
                                                            false -> al_wrap((P1 + 1))
                                                        end
                                                    end;
                                                    false -> case (Op =:= 65) of
                                                        true -> R_6 = xa_be_wasm_v_sleb32(Bv, P1, End, 0, 0),
                                                        case is_list(R_6) of
                                                            true -> R_6;
                                                            false -> al_cdr(R_6)
                                                        end;
                                                        false -> case (Op =:= 66) of
                                                            true -> xa_be_wasm_v_skip_sleb64(Bv, P1, End, 0);
                                                            false -> case (Op =:= 67) of
                                                                true -> case (al_wrap((P1 + 4)) > End) of
                                                                    true -> "truncated f32.const";
                                                                    false -> al_wrap((P1 + 4))
                                                                end;
                                                                false -> case (Op =:= 68) of
                                                                    true -> case (al_wrap((P1 + 8)) > End) of
                                                                        true -> "truncated f64.const";
                                                                        false -> al_wrap((P1 + 8))
                                                                    end;
                                                                    false -> case (Op =:= 208) of
                                                                        true -> case ((P1 >= End) orelse (not al_truthy(xa_be_wasm_v_reftype_p(al_at(Bv, P1))))) of
                                                                            true -> "invalid ref.null";
                                                                            false -> al_wrap((P1 + 1))
                                                                        end;
                                                                        false -> case (Op =:= 252) of
                                                                            true -> xa_be_wasm_v_inst_fc(Bv, P1, End, St);
                                                                            false -> case (Op =:= 253) of
                                                                                true -> xa_be_wasm_v_inst_simd(Bv, P1, End, St, Wo);
                                                                                false -> ("unknown Wasm opcode " ++ al_str(Op))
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

%% Independently walk and verify a function body's instruction stream `bv[pos..end)` checking opcodes, immediates,
%% control-flow block nesting, index bounds, and `--wasm-no-*` feature gates.
% local
xa_be_wasm_v_code_insts(Bv, Pos, End, Depth, St, Wo) ->
    case (Pos >= End) of
        true -> "unterminated Wasm function body (missing end opcode)";
        false ->
            Op = al_at(Bv, Pos),
            P1 = al_wrap((Pos + 1)),
            case ((Op =:= 2) orelse (Op =:= 3) orelse (Op =:= 4) orelse (Op =:= 6)) of
                true -> case ((Op =:= 6) andalso al_truthy(xa_be_wasm_v_wo(Wo, "no-eh"))) of
                    true -> "try opcode emitted under --wasm-no-eh";
                    false ->
                        P2 = xa_be_wasm_v_blocktype(Bv, P1, End, St, Wo),
                        case is_list(P2) of
                            true -> P2;
                            false -> xa_be_wasm_v_code_insts(Bv, P2, End, al_wrap((Depth + 1)), St, Wo)
                        end
                end;
                false -> case ((Op =:= 5) orelse (Op =:= 25)) of
                    true -> case ((Op =:= 25) andalso al_truthy(xa_be_wasm_v_wo(Wo, "no-eh"))) of
                        true -> "catch_all emitted under --wasm-no-eh";
                        false -> case (Depth < 2) of
                            true -> "else/catch_all outside structured block";
                            false -> xa_be_wasm_v_code_insts(Bv, P1, End, Depth, St, Wo)
                        end
                    end;
                    false -> case (Op =:= 7) of
                        true -> case al_truthy(xa_be_wasm_v_wo(Wo, "no-eh")) of
                            true -> "catch emitted under --wasm-no-eh";
                            false -> case (Depth < 2) of
                                true -> "catch outside try block";
                                false -> R = xa_be_wasm_v_uleb(Bv, P1, End, 0, 0),
                                case is_list(R) of
                                    true -> R;
                                    false -> case (al_car(R) >= xa_be_wasm_v_sget(St, "ntag")) of
                                        true -> "catch tag index out of bounds";
                                        false -> xa_be_wasm_v_code_insts(Bv, al_cdr(R), End, Depth, St, Wo)
                                    end
                                end
                            end
                        end;
                        false -> case (Op =:= 24) of
                            true -> case al_truthy(xa_be_wasm_v_wo(Wo, "no-eh")) of
                                true -> "delegate emitted under --wasm-no-eh";
                                false -> case (Depth < 2) of
                                    true -> "delegate outside try block";
                                    false -> R_1 = xa_be_wasm_v_uleb(Bv, P1, End, 0, 0),
                                    case is_list(R_1) of
                                        true -> R_1;
                                        false -> case (al_car(R_1) >= al_wrap((Depth - 1))) of
                                            true -> "delegate depth out of bounds";
                                            false -> xa_be_wasm_v_code_insts(Bv, al_cdr(R_1), End, al_wrap((Depth - 1)), St, Wo)
                                        end
                                    end
                                end
                            end;
                            false -> case (Op =:= 11) of
                                true -> Nd = al_wrap((Depth - 1)),
                                case (Nd =:= 0) of
                                    true ->
                                        case (P1 =:= End) of
                                            true -> nil;
                                            false -> "trailing bytes after function body end"
                                        end;
                                    false -> xa_be_wasm_v_code_insts(Bv, P1, End, Nd, St, Wo)
                                end;
                                false -> P2_1 = xa_be_wasm_v_inst_step(Op, Bv, P1, End, Depth, St, Wo),
                                case is_list(P2_1) of
                                    true -> P2_1;
                                    false -> xa_be_wasm_v_code_insts(Bv, P2_1, End, Depth, St, Wo)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Verify all `rem` function bodies in Wasm Code section `bv[pos..end)`: framing, locals, and full instruction walk.
% local
xa_be_wasm_v_code_bodies(Bv, Pos, End, Rem, Idx, St, Wo) ->
    case (Rem =< 0) of
        true ->
            case (Pos =:= End) of
                true -> nil;
                false -> "trailing bytes in Wasm Code section"
            end;
        false ->
            Sr = xa_be_wasm_v_uleb(Bv, Pos, End, 0, 0),
            case is_list(Sr) of
                true -> ("Code body " ++ (al_str(Idx) ++ (": " ++ Sr)));
                false ->
                    Bsz = al_car(Sr),
                    Bstart = al_cdr(Sr),
                    Bend = al_wrap((Bstart + Bsz)),
                    case ((Bsz =< 0) orelse (Bend > End)) of
                        true -> ("Code body " ++ (al_str(Idx) ++ " size out of section bounds"));
                        false -> case (not (al_at(Bv, al_wrap((Bend - 1))) =:= 11)) of
                            true -> ("Code body " ++ (al_str(Idx) ++ " missing trailing 0x0B end opcode"));
                            false -> Lr = xa_be_wasm_v_uleb(Bv, Bstart, Bend, 0, 0),
                            case is_list(Lr) of
                                true -> ("Code body " ++ (al_str(Idx) ++ (" locals: " ++ Lr)));
                                false ->
                                    Pcode = xa_be_wasm_v_skip_locals(Bv, al_cdr(Lr), Bend, al_car(Lr), 0, Wo),
                                    case is_list(Pcode) of
                                        true -> ("Code body " ++ (al_str(Idx) ++ (": " ++ Pcode)));
                                        false -> case (Pcode >= Bend) of
                                            true -> ("Code body " ++ (al_str(Idx) ++ " has empty instruction stream"));
                                            false -> Ierr = xa_be_wasm_v_code_insts(Bv, Pcode, Bend, 1, St, Wo),
                                            case (not (Ierr =:= nil orelse Ierr =:= [])) of
                                                true -> ("Code body " ++ (al_str(Idx) ++ (": " ++ Ierr)));
                                                false -> xa_be_wasm_v_code_bodies(Bv, Bend, End, al_wrap((Rem - 1)), al_wrap((Idx + 1)), St, Wo)
                                            end
                                        end
                                    end
                            end
                        end
                    end
            end
    end.

%% Verify Wasm Memory section (`id == 5`) limits and single-memory / `--wasm-import-memory` invariants.
% local
xa_be_wasm_v_memory(Bv, Pos, End, St, Wo) ->
    case al_truthy(xa_be_wasm_v_wo(Wo, "import-memory")) of
        true -> "Memory section emitted under --wasm-import-memory";
        false -> case (xa_be_wasm_v_sget(St, "nmem") > 0) of
            true -> "Memory section present alongside imported linear memory";
            false -> Cr = xa_be_wasm_v_uleb(Bv, Pos, End, 0, 0),
            case is_list(Cr) of
                true -> ("Memory section: " ++ Cr);
                false -> case (not (al_car(Cr) =:= 1)) of
                    true -> "Memory section must declare exactly 1 memory";
                    false -> Lr = xa_be_wasm_v_limits(Bv, al_cdr(Cr), End, true, 65536),
                    case is_list(Lr) of
                        true -> ("Memory section: " ++ Lr);
                        false -> case (not (al_cdr(Lr) =:= End)) of
                            true -> "trailing bytes in Memory section";
                            false -> al_put(al_put(St, "nmem", 1), "min-pages", al_car(Lr))
                        end
                    end
                end
            end
        end
    end.

%% Verify active Data segments (`id == 11`) stay within initial memory `min-bytes` (`min-pages * 65536`); returns nil or error string.
% local
xa_be_wasm_v_datas(Bv, Pos, End, Rem, MinBytes, Idx) ->
    case (Rem =< 0) of
        true ->
            case (Pos =:= End) of
                true -> nil;
                false -> "trailing bytes in Data section"
            end;
        false ->
            Fr = xa_be_wasm_v_uleb(Bv, Pos, End, 0, 0),
            case is_list(Fr) of
                true -> ("Data segment " ++ (al_str(Idx) ++ (": " ++ Fr)));
                false -> case (not (al_car(Fr) =:= 0)) of
                    true -> ("Data segment " ++ (al_str(Idx) ++ " unsupported non-active flag"));
                    false -> case (MinBytes < 0) of
                        true -> ("Data segment " ++ (al_str(Idx) ++ " active segment without declared/imported memory"));
                        false -> case ((al_cdr(Fr) >= End) orelse (not (al_at(Bv, al_cdr(Fr)) =:= 65))) of
                            true -> ("Data segment " ++ (al_str(Idx) ++ " expected i32.const offset expression"));
                            false -> Or1 = xa_be_wasm_v_sleb32(Bv, al_wrap((al_cdr(Fr) + 1)), End, 0, 0),
                            case is_list(Or1) of
                                true -> ("Data segment " ++ (al_str(Idx) ++ (" offset: " ++ Or1)));
                                false -> case ((al_cdr(Or1) >= End) orelse (not (al_at(Bv, al_cdr(Or1)) =:= 11))) of
                                    true -> ("Data segment " ++ (al_str(Idx) ++ " offset expr missing 0x0B end"));
                                    false -> Lr = xa_be_wasm_v_uleb(Bv, al_wrap((al_cdr(Or1) + 1)), End, 0, 0),
                                    case is_list(Lr) of
                                        true -> ("Data segment " ++ (al_str(Idx) ++ (" len: " ++ Lr)));
                                        false ->
                                            Off = al_car(Or1),
                                            Dlen = al_car(Lr),
                                            Dend = al_wrap((al_cdr(Lr) + Dlen)),
                                            case (Off < 0) of
                                                true -> ("Data segment " ++ (al_str(Idx) ++ " has negative i32 offset"));
                                                false -> case (Dend > End) of
                                                    true -> ("Data segment " ++ (al_str(Idx) ++ " payload out of section bounds"));
                                                    false -> case ((Off + Dlen) > MinBytes) of
                                                        true -> ("Data segment " ++ (al_str(Idx) ++ " exceeds initial memory min-pages limit"));
                                                        false -> xa_be_wasm_v_datas(Bv, Dend, End, al_wrap((Rem - 1)), MinBytes, al_wrap((Idx + 1)))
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

%% Verify one Wasm section payload `bv[p0..p1)` with section `id`; returns updated state map `st` or error string.
% local
xa_be_wasm_v_sec_body(Id, Bv, P0, P1, St, Wo) ->
    case (Id =:= 0) of
        true -> E = xa_be_wasm_v_custom(Bv, P0, P1, Wo),
        case (E =:= nil orelse E =:= []) of
            true -> St;
            false -> E
        end;
        false -> case (Id =:= 1) of
            true -> R = xa_be_wasm_v_uleb(Bv, P0, P1, 0, 0),
            case is_list(R) of
                true -> ("Type section: " ++ R);
                false ->
                    E_1 = xa_be_wasm_v_types(Bv, al_cdr(R), P1, al_car(R), Wo),
                    case (E_1 =:= nil orelse E_1 =:= []) of
                        true -> al_put(St, "ntypes", al_car(R));
                        false -> E_1
                    end
            end;
            false -> case (Id =:= 2) of
                true -> R_1 = xa_be_wasm_v_uleb(Bv, P0, P1, 0, 0),
                case is_list(R_1) of
                    true -> ("Import section: " ++ R_1);
                    false -> xa_be_wasm_v_imports(Bv, al_cdr(R_1), P1, al_car(R_1), St, Wo)
                end;
                false -> case (Id =:= 3) of
                    true -> R_2 = xa_be_wasm_v_uleb(Bv, P0, P1, 0, 0),
                    case is_list(R_2) of
                        true -> ("Function section: " ++ R_2);
                        false ->
                            E_2 = xa_be_wasm_v_func_sec(Bv, al_cdr(R_2), P1, al_car(R_2), xa_be_wasm_v_sget(St, "ntypes")),
                            case (E_2 =:= nil orelse E_2 =:= []) of
                                true -> al_put(St, "nfunc", al_car(R_2));
                                false -> E_2
                            end
                    end;
                    false -> case (Id =:= 4) of
                        true -> R_3 = xa_be_wasm_v_uleb(Bv, P0, P1, 0, 0),
                        case is_list(R_3) of
                            true -> ("Table section: " ++ R_3);
                            false ->
                                E_3 = xa_be_wasm_v_tables(Bv, al_cdr(R_3), P1, al_car(R_3)),
                                case (E_3 =:= nil orelse E_3 =:= []) of
                                    true -> al_put(St, "ntab", al_car(R_3));
                                    false -> E_3
                                end
                        end;
                        false -> case (Id =:= 5) of
                            true -> xa_be_wasm_v_memory(Bv, P0, P1, St, Wo);
                            false -> case (Id =:= 13) of
                                true -> R_4 = xa_be_wasm_v_uleb(Bv, P0, P1, 0, 0),
                                case is_list(R_4) of
                                    true -> ("Tag section: " ++ R_4);
                                    false ->
                                        E_4 = xa_be_wasm_v_tags(Bv, al_cdr(R_4), P1, al_car(R_4), xa_be_wasm_v_sget(St, "ntypes"), Wo),
                                        case (E_4 =:= nil orelse E_4 =:= []) of
                                            true -> al_put(St, "ntag", al_wrap((xa_be_wasm_v_sget(St, "ntag") + al_car(R_4))));
                                            false -> E_4
                                        end
                                end;
                                false -> case (Id =:= 6) of
                                    true -> R_5 = xa_be_wasm_v_uleb(Bv, P0, P1, 0, 0),
                                    case is_list(R_5) of
                                        true -> ("Global section: " ++ R_5);
                                        false ->
                                            E_5 = xa_be_wasm_v_globals(Bv, al_cdr(R_5), P1, al_car(R_5), St, Wo),
                                            case (E_5 =:= nil orelse E_5 =:= []) of
                                                true -> al_put(St, "nglob", al_car(R_5));
                                                false -> E_5
                                            end
                                    end;
                                    false -> case (Id =:= 7) of
                                        true -> R_6 = xa_be_wasm_v_uleb(Bv, P0, P1, 0, 0),
                                        case is_list(R_6) of
                                            true -> ("Export section: " ++ R_6);
                                            false ->
                                                E_6 = xa_be_wasm_v_exports(Bv, al_cdr(R_6), P1, al_car(R_6), St, #{}),
                                                case (E_6 =:= nil orelse E_6 =:= []) of
                                                    true -> St;
                                                    false -> E_6
                                                end
                                        end;
                                        false -> case (Id =:= 8) of
                                            true -> R_7 = xa_be_wasm_v_uleb(Bv, P0, P1, 0, 0),
                                            Nf = al_wrap((xa_be_wasm_v_sget(St, "nimp-fn") + xa_be_wasm_v_sget(St, "nfunc"))),
                                            case is_list(R_7) of
                                                true -> ("Start section: " ++ R_7);
                                                false -> case (not (al_cdr(R_7) =:= P1)) of
                                                    true -> "trailing bytes in Start section";
                                                    false -> case (al_car(R_7) >= Nf) of
                                                        true -> "Start section function index out of bounds";
                                                        false -> St
                                                    end
                                                end
                                            end;
                                            false -> case (Id =:= 9) of
                                                true -> R_8 = xa_be_wasm_v_uleb(Bv, P0, P1, 0, 0),
                                                case is_list(R_8) of
                                                    true -> ("Element section: " ++ R_8);
                                                    false ->
                                                        E_7 = xa_be_wasm_v_elems(Bv, al_cdr(R_8), P1, al_car(R_8), St),
                                                        case (E_7 =:= nil orelse E_7 =:= []) of
                                                            true -> St;
                                                            false -> E_7
                                                        end
                                                end;
                                                false -> case (Id =:= 12) of
                                                    true -> R_9 = xa_be_wasm_v_uleb(Bv, P0, P1, 0, 0),
                                                    case is_list(R_9) of
                                                        true -> ("DataCount section: " ++ R_9);
                                                        false -> case (not (al_cdr(R_9) =:= P1)) of
                                                            true -> "trailing bytes in DataCount section";
                                                            false -> al_put(St, "ndcnt", al_car(R_9))
                                                        end
                                                    end;
                                                    false -> case (Id =:= 10) of
                                                        true -> R_10 = xa_be_wasm_v_uleb(Bv, P0, P1, 0, 0),
                                                        case is_list(R_10) of
                                                            true -> ("Code section: " ++ R_10);
                                                            false ->
                                                                E_8 = xa_be_wasm_v_code_bodies(Bv, al_cdr(R_10), P1, al_car(R_10), 0, St, Wo),
                                                                case (E_8 =:= nil orelse E_8 =:= []) of
                                                                    true -> al_put(St, "ncode", al_car(R_10));
                                                                    false -> E_8
                                                                end
                                                        end;
                                                        false -> case (Id =:= 11) of
                                                            true -> R_11 = xa_be_wasm_v_uleb(Bv, P0, P1, 0, 0),
                                                            Ndcnt = maps:get("ndcnt", St, nil),
                                                            case is_list(R_11) of
                                                                true -> ("Data section: " ++ R_11);
                                                                false -> case ((not (Ndcnt =:= nil orelse Ndcnt =:= [])) andalso (not (al_car(R_11) =:= Ndcnt))) of
                                                                    true -> "DataCount section count != Data section count";
                                                                    false -> Nmem = xa_be_wasm_v_sget(St, "nmem"),
                                                                    Mb = case (Nmem > 0) of
                                                                        true -> (xa_be_wasm_v_sget(St, "min-pages") * 65536);
                                                                        false -> -1
                                                                    end,
                                                                    E_9 = xa_be_wasm_v_datas(Bv, al_cdr(R_11), P1, al_car(R_11), Mb, 0),
                                                                    case (E_9 =:= nil orelse E_9 =:= []) of
                                                                        true -> al_put(St, "ndata", al_car(R_11));
                                                                        false -> E_9
                                                                    end
                                                                end
                                                            end;
                                                            false -> St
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

%% Walk all Wasm sections in `bv[pos..n)` checking canonical order, section contents, cross-section counts, and options.
% local
xa_be_wasm_v_secs(Bv, Pos, N, PrevRk, St, Wo) ->
    case (Pos =:= N) of
        true ->
            Nfunc = xa_be_wasm_v_sget(St, "nfunc"),
            Ncode = xa_be_wasm_v_sget(St, "ncode"),
            Ndcnt = maps:get("ndcnt", St, nil),
            Ndata = xa_be_wasm_v_sget(St, "ndata"),
            case (not (Nfunc =:= Ncode)) of
                true -> ("Function section count (" ++ (al_str(Nfunc) ++ (") != Code section count (" ++ (al_str(Ncode) ++ ")"))));
                false -> case ((not (Ndcnt =:= nil orelse Ndcnt =:= [])) andalso (not (Ndcnt =:= Ndata))) of
                    true -> "DataCount section count != Data section count";
                    false -> case (al_truthy(xa_be_wasm_v_wo(Wo, "import-memory")) andalso (xa_be_wasm_v_sget(St, "nmem") =< 0)) of
                        true -> "--wasm-import-memory enabled but no imported linear memory found";
                        false -> nil
                    end
                end
            end;
        false ->
            Id = al_at(Bv, Pos),
            Rk = xa_be_wasm_v_sec_rank(Id),
            Sr = xa_be_wasm_v_uleb(Bv, al_wrap((Pos + 1)), N, 0, 0),
            case (Rk < 0) of
                true -> ("unknown Wasm section id " ++ al_str(Id));
                false -> case ((Rk > 0) andalso (Rk =< PrevRk)) of
                    true -> ("Wasm section id " ++ (al_str(Id) ++ " violates canonical section order"));
                    false -> case is_list(Sr) of
                        true -> ("section " ++ (al_str(Id) ++ (" size: " ++ Sr)));
                        false -> P0 = al_cdr(Sr),
                        P1 = al_wrap((P0 + al_car(Sr))),
                        Nrk = case (Rk > 0) of
                            true -> Rk;
                            false -> PrevRk
                        end,
                        case (P1 > N) of
                            true -> ("section " ++ (al_str(Id) ++ " overruns EOF"));
                            false ->
                                St1 = xa_be_wasm_v_sec_body(Id, Bv, P0, P1, St, Wo),
                                case is_list(St1) of
                                    true -> St1;
                                    false -> xa_be_wasm_v_secs(Bv, P1, N, Nrk, St1, Wo)
                                end
                        end
                    end
                end
            end
    end.

%% Convert string bytes `s[i..n)` into a byte vector for `xa-be-wasm-verify-bin`.
% local
xa_be_wasm_v_str_to_vec(S, I, N, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> xa_be_wasm_v_str_to_vec(S, al_wrap((I + 1)), N, al_cons(al_at(S, I), Acc))
    end.

%% Independently verify a Wasm32 binary byte list or string under optional Wasm flags `wo`; returns nil on pass or error string.
xa_be_wasm_verify_bin_opts(Bytes, Wo) ->
    Bv = case is_list(Bytes) of
        true ->
            N = al_len(Bytes),
            xa_be_wasm_v_str_to_vec(Bytes, 0, N, nil);
        false -> xa_air_list_to_vec(Bytes)
    end,
    N_1 = al_len(Bv),
    case (N_1 < 8) of
        true -> "Wasm binary shorter than 8-byte header";
        false -> case (not ((al_at(Bv, 0) =:= 0) andalso
            (al_at(Bv, 1) =:= 97) andalso
            (al_at(Bv, 2) =:= 115) andalso
            (al_at(Bv, 3) =:= 109) andalso
            (al_at(Bv, 4) =:= 1) andalso
            (al_at(Bv, 5) =:= 0) andalso
            (al_at(Bv, 6) =:= 0) andalso
            (al_at(Bv, 7) =:= 0))) of
            true -> "invalid Wasm magic/version header";
            false -> xa_be_wasm_v_secs(Bv, 8, N_1, 0, #{}, Wo)
        end
    end.

%% Independently verify a Wasm32 binary byte list or string with default options; returns nil on pass or an error description string.
xa_be_wasm_verify_bin(Bytes) ->
    xa_be_wasm_verify_bin_opts(Bytes, nil).

%% Independently bound every lowered user AIR-L function's total `val` SSA defs against target shadow-stack `max-slots`.
% local
xa_be_wasm_v_count_vals(Ks, Vt, N) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> N;
        false -> case al_truthy(xa_be_wasm_val_p(al_car(Ks), Vt)) of
            true -> xa_be_wasm_v_count_vals(al_cdr(Ks), Vt, al_wrap((N + 1)));
            false -> xa_be_wasm_v_count_vals(al_cdr(Ks), Vt, N)
        end
    end.

%% Verify one lowered AIR-L function `f` against `max-slots` and optional target total shadow-frame cap `avail-bytes`.
% local
xa_be_wasm_v_shadow_one(F, MaxSlots, AvailBytes, Mc) ->
    Vt = xa_air_fn_valtbl(F),
    Nv = xa_be_wasm_v_count_vals(maps:keys(Vt), Vt, 0),
    Blks = xa_air_fn_blocks(F),
    Nb = xa_air_v_nblks(Blks),
    Nogc = case (Mc =:= nil orelse Mc =:= []) of
        true -> #{};
        false ->
            G = maps:get("nogc", Mc, nil),
            case (G =:= nil orelse G =:= []) of
                true -> #{};
                false -> G
            end
    end,
    FnRes = begin
        Info = case ((Mc =:= nil orelse Mc =:= []) orelse al_null(maps:get("fns", Mc, nil))) of
            true -> nil;
            false -> xa_be_wasm_fn_info(xa_air_fn_name(F), Mc)
        end,
        case (Info =:= nil orelse Info =:= []) of
            true -> xa_be_wasm_res_vts(xa_air_fn_rets(F));
            false -> xa_be_wasm_info_rvts(Info)
        end
    end,
    Scan = case (AvailBytes =< 0) of
        true -> nil;
        false -> xa_be_wasm_scan_fn(Blks, 0, Nb, FnRes, Mc, 0, 0, #{}, nil, nil)
    end,
    S = case (Scan =:= nil orelse Scan =:= []) of
        true -> 0;
        false -> al_nth(0, Scan)
    end,
    R = case (Scan =:= nil orelse Scan =:= []) of
        true -> 0;
        false -> al_nth(1, Scan)
    end,
    HasCall = case (Scan =:= nil orelse Scan =:= []) of
        true -> nil;
        false -> al_nth(4, Scan)
    end,
    Nat = case (not al_truthy(HasCall)) of
        true -> 0;
        false ->
            Fps = xa_air_fn_params(F),
            Np = xa_list_len(Fps),
            Eps = case (Nb > 0) of
                true -> xa_air_blk_params(xa_air_v_blk_at(Blks, 0));
                false -> nil
            end,
            Sp = xa_be_wasm_seed_params(Fps, Eps, 0, #{}, #{}),
            Al = xa_be_wasm_assign_locals(Blks, 0, Nb, al_car(Sp), al_cdr(Sp), Np, nil),
            Ntemp = case (al_truthy(xa_be_wasm_has_v128_local_p(al_nth(3, Al))) orelse
                al_truthy(xa_be_wasm_fn_has_sdot_p(Blks, 0, Nb)) orelse
                al_truthy(xa_be_wasm_fn_has_f64_loadx_p(Blks, 0, Nb))) of
                true -> 21;
                false -> 17
            end,
            xa_be_wasm_native_reserve(al_wrap((Np + al_wrap((Ntemp + xa_list_len(al_nth(3, Al)))))))
    end,
    Rb = al_wrap((xa_be_wasm_align(R, 16) + Nat)),
    WorstTot = al_wrap((al_wrap((8 * al_wrap((al_wrap((Nv + S)) + 2)))) + Rb)),
    case ((Nv =< MaxSlots) andalso ((AvailBytes =< 0) orelse (WorstTot =< AvailBytes))) of
        true -> nil;
        false ->
            Cfg = xa_be_wasm_cfg_info(Blks, Vt),
            Livein = xa_be_wasm_live_fix(al_nth(2, Cfg), #{}, Nb),
            Across = xa_be_wasm_across_all(Blks, al_nth(2, Cfg), Livein, 0, Nb, Vt, Nogc, #{}),
            K = al_cdr(xa_be_wasm_assign_slots(maps:keys(Across), Across, #{}, 0)),
            Tot = al_wrap((al_wrap((8 * al_wrap((al_wrap((K + S)) + 2)))) + Rb)),
            case (K > MaxSlots) of
                true -> ("function " ++ (al_str(xa_air_fn_name(F)) ++ (" requires " ++ (al_str(K) ++ (" shadow slots exceeding target cap " ++ al_str(MaxSlots))))));
                false -> case ((AvailBytes > 0) andalso (Tot > AvailBytes)) of
                    true -> ("function " ++ (al_str(xa_air_fn_name(F)) ++ (" requires " ++ (al_str(Tot) ++ (" shadow-frame bytes exceeding target cap " ++ al_str(AvailBytes))))));
                    false -> nil
                end
            end
    end.

%% Verify every lowered user AIR-L function's shadow-root slots and total shadow-frame bytes fit within target limits.
% local
xa_be_wasm_v_shadow_fns_mc(Fns, MaxSlots, AvailBytes, Mc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false ->
            Err = xa_be_wasm_v_shadow_one(al_car(Fns), MaxSlots, AvailBytes, Mc),
            case (not (Err =:= nil orelse Err =:= [])) of
                true -> Err;
                false -> xa_be_wasm_v_shadow_fns_mc(al_cdr(Fns), MaxSlots, AvailBytes, Mc)
            end
    end.

%% Verify every lowered user AIR-L function's worst-case shadow-stack slot demand fits within `max-slots`.
% local
xa_be_wasm_v_shadow_fns(Fns, MaxSlots) ->
    xa_be_wasm_v_shadow_fns_mc(Fns, MaxSlots, 0, nil).

%% Compute the target shadow-stack slot cap for Wasm options context `mc` (default 61,438; compact 8,190; MCU 1,534).
xa_be_wasm_v_max_slots(Mc) ->
    al_wrap(((al_wrap((xa_be_wasm_shadow_hi(Mc) - xa_be_wasm_shadow_soft_mc(Mc))) bsr 4) - 2)).

%% Compute the usable shadow-stack byte cap (leaving 16 KiB headroom above `shadow-soft`, matching `xa-be-wasm-q-check-cap`).
xa_be_wasm_v_avail_bytes(Mc) ->
    al_wrap((al_wrap((xa_be_wasm_shadow_hi(Mc) - xa_be_wasm_shadow_soft_mc(Mc))) - 16384)).

%% Fail-closed `--verify-ir` post-lowering gate for Wasm32: bounds lowered functions' shadow frames (roots + staging +
%% alloca + native reserve) against the target's actual shadow stack and independently verifies emitted `.wasm` binary
%% sections, instruction streams, index bounds, and `--wasm-*` feature gates.
xa_be_wasm_verify_ir_mod(Ufns, WasmBytes, Mc) ->
    MaxSlots = xa_be_wasm_v_max_slots(Mc),
    AvailBytes = xa_be_wasm_v_avail_bytes(Mc),
    Serr = xa_be_wasm_v_shadow_fns_mc(Ufns, MaxSlots, AvailBytes, Mc),
    Berr = case (Serr =:= nil orelse Serr =:= []) of
        true -> xa_be_wasm_verify_bin_opts(WasmBytes, maps:get("wo", Mc, nil));
        false -> Serr
    end,
    case (not (Berr =:= nil orelse Berr =:= [])) of
        true -> error(("Wasm --verify-ir failed: " ++ Berr));
        false -> true
    end.

%% Run the extra binary-mutant checks (sections, instruction stream, index bounds, and `--wasm-*` feature gates).
% local
xa_be_wasm_v_selftest_extra() ->
    BadDnomem = [0, 97, 115, 109, 1, 0, 0, 0, 11, 7, 1, 0, 65, 16, 11, 1, 42],
    BadDupmem = [0, 97, 115, 109, 1, 0, 0, 0, 2, 10, 1, 3, 101, 110, 118, 1, 109, 2, 0, 1, 5, 3, 1, 0, 1],
    BadTidx = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 5, 10, 4, 1, 2, 0, 11],
    BadTform = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 97, 0, 0],
    BadTval = [0, 97, 115, 109, 1, 0, 0, 0, 1, 5, 1, 96, 1, 153, 0],
    BadOpc = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 5, 1, 3, 0, 255, 11],
    BadUnbal = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 0, 2, 64, 11],
    BadDupexp = [
        0,
        97,
        115,
        109,
        1,
        0,
        0,
        0,
        1,
        4,
        1,
        96,
        0,
        0,
        3,
        2,
        1,
        0,
        7,
        9,
        2,
        1,
        102,
        0,
        0,
        1,
        102,
        0,
        0,
        10,
        4,
        1,
        2,
        0,
        11
    ],
    BadOobexp = [
        0,
        97,
        115,
        109,
        1,
        0,
        0,
        0,
        1,
        4,
        1,
        96,
        0,
        0,
        3,
        2,
        1,
        0,
        7,
        5,
        1,
        1,
        102,
        0,
        99,
        10,
        4,
        1,
        2,
        0,
        11
    ],
    BadCust = [0, 97, 115, 109, 1, 0, 0, 0, 0, 1, 10],
    BadOobcall = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 0, 16, 99, 11],
    BadLoovf = [
        0,
        97,
        115,
        109,
        1,
        0,
        0,
        0,
        1,
        4,
        1,
        96,
        0,
        0,
        3,
        2,
        1,
        0,
        10,
        12,
        1,
        10,
        2,
        255,
        255,
        255,
        255,
        15,
        127,
        1,
        127,
        11
    ],
    BadDcnt = [0, 97, 115, 109, 1, 0, 0, 0, 5, 3, 1, 0, 1, 12, 1, 2, 11, 7, 1, 0, 65, 16, 11, 1, 42],
    HasRcall = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 0, 18, 0, 11],
    HasSimd = [
        0,
        97,
        115,
        109,
        1,
        0,
        0,
        0,
        1,
        4,
        1,
        96,
        0,
        0,
        3,
        2,
        1,
        0,
        10,
        23,
        1,
        21,
        0,
        253,
        12,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        26,
        11
    ],
    HasTag = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 13, 3, 1, 0, 0],
    PrAlloca = xa_air_parse_mod(
        [
            'air-module',
            m,
            [
                func,
                big_a,
                nil,
                '->',
                [i64],
                [attrs, [effects]],
                [
                    block,
                    entry,
                    nil,
                    ['=', [p, ptr], ['l.alloca', [i, 200000]]],
                    ['=', [x, i64], ['l.ptr.to.i64', p]],
                    [ret, x]
                ]
            ]
        ]
    ),
    FnsA = case al_truthy(xa_air_err_p(PrAlloca)) of
        true -> nil;
        false -> xa_air_mod_funcs(al_cdr(PrAlloca))
    end,
    McCmp = al_put(#{}, "wo", al_put(#{}, "compact", true)),
    AllocaRej = case (FnsA =:= nil orelse FnsA =:= []) of
        true -> nil;
        false ->
            xa_be_wasm_v_shadow_fns_mc(
                FnsA,
                xa_be_wasm_v_max_slots(McCmp),
                xa_be_wasm_v_avail_bytes(McCmp),
                McCmp
            )
    end,
    (is_list(xa_be_wasm_verify_bin(BadDnomem)) andalso
        is_list(xa_be_wasm_verify_bin(BadDupmem)) andalso
        is_list(xa_be_wasm_verify_bin(BadTidx)) andalso
        is_list(xa_be_wasm_verify_bin(BadTform)) andalso
        is_list(xa_be_wasm_verify_bin(BadTval)) andalso
        is_list(xa_be_wasm_verify_bin(BadOpc)) andalso
        is_list(xa_be_wasm_verify_bin(BadUnbal)) andalso
        is_list(xa_be_wasm_verify_bin(BadDupexp)) andalso
        is_list(xa_be_wasm_verify_bin(BadOobexp)) andalso
        is_list(xa_be_wasm_verify_bin(BadCust)) andalso
        is_list(xa_be_wasm_verify_bin(BadOobcall)) andalso
        is_list(xa_be_wasm_verify_bin(BadLoovf)) andalso
        is_list(xa_be_wasm_verify_bin(BadDcnt)) andalso
        al_null(xa_be_wasm_verify_bin_opts(HasRcall, nil)) andalso
        is_list(xa_be_wasm_verify_bin_opts(HasRcall, al_put(#{}, "no-tail-call", true))) andalso
        al_null(xa_be_wasm_verify_bin_opts(HasSimd, nil)) andalso
        is_list(xa_be_wasm_verify_bin_opts(HasSimd, al_put(#{}, "no-simd", true))) andalso
        al_null(xa_be_wasm_verify_bin_opts(HasTag, nil)) andalso
        is_list(xa_be_wasm_verify_bin_opts(HasTag, al_put(#{}, "no-eh", true))) andalso
        is_list(AllocaRej) andalso
        (string_find(AllocaRej, "shadow-frame bytes exceeding target cap", 0) >= 0)).

%% CLI self-test (`--call xa-be-wasm-verify-bin-selftest-cli`) verifying valid Wasm, 26 binary/feature mutants, and shadow-frame cap enforcement.
% !caps: (!io !try)
xa_be_wasm_verify_bin_selftest_cli() ->
    Valid = [
        0,
        97,
        115,
        109,
        1,
        0,
        0,
        0,
        1,
        4,
        1,
        96,
        0,
        0,
        3,
        2,
        1,
        0,
        5,
        4,
        1,
        1,
        2,
        4,
        10,
        4,
        1,
        2,
        0,
        11,
        11,
        7,
        1,
        0,
        65,
        16,
        11,
        1,
        42
    ],
    BadMagic = [0, 97, 115, 108, 1, 0, 0, 0],
    BadTrunc = [0, 97, 115, 109, 1, 0, 0, 0, 1, 10, 1, 96],
    BadOrder = [0, 97, 115, 109, 1, 0, 0, 0, 3, 2, 1, 0, 1, 4, 1, 96, 0, 0],
    BadCount = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 3, 2, 0, 0, 10, 4, 1, 2, 0, 11],
    BadEnd = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 4, 1, 2, 0, 1],
    BadMem = [0, 97, 115, 109, 1, 0, 0, 0, 5, 4, 1, 1, 8, 4],
    BadSleb5 = [0, 97, 115, 109, 1, 0, 0, 0, 5, 4, 1, 1, 2, 4, 11, 11, 1, 0, 65, 255, 255, 255, 255, 64, 11, 1, 42],
    BadDmin = [0, 97, 115, 109, 1, 0, 0, 0, 5, 4, 1, 1, 1, 4, 11, 9, 1, 0, 65, 128, 128, 4, 11, 1, 42],
    BadFtrail = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 3, 1, 0, 99, 10, 4, 1, 2, 0, 11],
    BadLtype = [0, 97, 115, 109, 1, 0, 0, 0, 1, 4, 1, 96, 0, 0, 3, 2, 1, 0, 10, 6, 1, 4, 1, 1, 99, 11],
    CapDef = xa_be_wasm_v_max_slots(al_put(#{}, "wo", #{})),
    CapCmp = xa_be_wasm_v_max_slots(al_put(#{}, "wo", al_put(#{}, "compact", true))),
    PrSh = xa_air_parse_mod(
        [
            'air-module',
            m,
            [
                func,
                live4,
                [[a, val], [b, val], [c, val], [d, val]],
                '->',
                [val],
                [attrs, [effects, alloc]],
                [
                    block,
                    entry,
                    [[a, val], [b, val], [c, val], [d, val]],
                    ['=', [r, val], ['call.rt', [sym, rt_b_cons], a, b]],
                    ['=', [r2, val], ['call.rt', [sym, rt_b_cons], r, c]],
                    ['=', [r3, val], ['call.rt', [sym, rt_b_cons], r2, d]],
                    [ret, r3]
                ]
            ]
        ]
    ),
    FnsSh = case al_truthy(xa_air_err_p(PrSh)) of
        true -> nil;
        false -> xa_air_mod_funcs(al_cdr(PrSh))
    end,
    ShRej = case (FnsSh =:= nil orelse FnsSh =:= []) of
        true -> nil;
        false -> xa_be_wasm_v_shadow_fns(FnsSh, 1)
    end,
    ShOk = case (FnsSh =:= nil orelse FnsSh =:= []) of
        true -> "parse-err";
        false -> xa_be_wasm_v_shadow_fns(FnsSh, 2)
    end,
    IrvBad = al_try(fun() -> xa_be_wasm_verify_ir_mod(nil, BadEnd, al_put(#{}, "wo", #{})) end),
    ExtraOk = xa_be_wasm_v_selftest_extra(),
    Ok = case al_null(xa_be_wasm_verify_bin(Valid)) of
        true ->
            case is_list(xa_be_wasm_verify_bin(BadMagic)) of
                true ->
                    case is_list(xa_be_wasm_verify_bin(BadTrunc)) of
                        true ->
                            case is_list(xa_be_wasm_verify_bin(BadOrder)) of
                                true ->
                                    case is_list(xa_be_wasm_verify_bin(BadCount)) of
                                        true ->
                                            case is_list(xa_be_wasm_verify_bin(BadEnd)) of
                                                true ->
                                                    case is_list(xa_be_wasm_verify_bin(BadMem)) of
                                                        true ->
                                                            case is_list(xa_be_wasm_verify_bin(BadSleb5)) of
                                                                true ->
                                                                    case is_list(xa_be_wasm_verify_bin(BadDmin)) of
                                                                        true ->
                                                                            case is_list(xa_be_wasm_verify_bin(BadFtrail)) of
                                                                                true ->
                                                                                    case is_list(xa_be_wasm_verify_bin(BadLtype)) of
                                                                                        true ->
                                                                                            case (CapCmp < CapDef) of
                                                                                                true ->
                                                                                                    case is_list(ShRej) of
                                                                                                        true ->
                                                                                                            case (string_find(ShRej, "shadow slots exceeding target cap", 0) >= 0) of
                                                                                                                true ->
                                                                                                                    case (ShOk =:= nil orelse ShOk =:= []) of
                                                                                                                        true ->
                                                                                                                            case (al_at(IrvBad, 0) =:= err) of true -> ExtraOk; false -> nil end;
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
    case al_truthy(Ok) of
        true ->
            print("[PASS] xa-be-wasm-verify-bin positive + 26 binary/feature mutants + shadow-frame cap reject/fallback"),
            0;
        false ->
            print(
                ("[FAIL] xa-be-wasm-verify-bin self-test failed: " ++ format_sexp(
                    [
                        v,
                        xa_be_wasm_verify_bin(Valid),
                        dmin,
                        xa_be_wasm_verify_bin(BadDmin),
                        sleb,
                        xa_be_wasm_verify_bin(BadSleb5),
                        ft,
                        xa_be_wasm_verify_bin(BadFtrail),
                        lt,
                        xa_be_wasm_verify_bin(BadLtype),
                        pr,
                        al_car(PrSh),
                        rej,
                        ShRej,
                        ok,
                        ShOk,
                        irv,
                        IrvBad,
                        extra,
                        ExtraOk
                    ]
                ))
            ),
            1
    end.

%% Add all peers of `u` in `xs` (except `u` itself) to interference adjacency set `adj[u]`.
xa_be_wasm_adj_peers(U, Xs, S) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> S;
        false -> case (al_car(Xs) =:= U) of
            true -> xa_be_wasm_adj_peers(U, al_cdr(Xs), S);
            false -> xa_be_wasm_adj_peers(U, al_cdr(Xs), al_put(S, al_car(Xs), true))
        end
    end.

%% Record pairwise interference among every `val` name in one safepoint `across` set `xs`.
xa_be_wasm_adj_set(Rem, Xs, Adj) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> Adj;
        false ->
            U = al_car(Rem),
            Cur = begin
                V = maps:get(U, Adj, nil),
                case (V =:= nil orelse V =:= []) of
                    true -> #{};
                    false -> V
                end
            end,
            xa_be_wasm_adj_set(al_cdr(Rem), Xs, al_put(Adj, U, xa_be_wasm_adj_peers(U, Xs, Cur)))
    end.

%% Build the complete safepoint interference graph `val-name -> neighbor-set` over all `across` sets.
xa_be_wasm_build_adj(Keys, Across, Adj) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Adj;
        false ->
            Xs = maps:get(al_car(Keys), Across, nil),
            xa_be_wasm_build_adj(al_cdr(Keys), Across, xa_be_wasm_adj_set(Xs, Xs, Adj))
    end.

%% Collect the set of shadow slot indices already assigned to any interfering neighbor in `nbrs`.
xa_be_wasm_used_colors(Nbrs, M, Used) ->
    case (Nbrs =:= nil orelse Nbrs =:= []) of
        true -> Used;
        false ->
            C = maps:get(al_car(Nbrs), M, nil),
            xa_be_wasm_used_colors(
                al_cdr(Nbrs),
                M,
                case (C =:= nil orelse C =:= []) of
                    true -> Used;
                    false -> al_put(Used, C, true)
                end
            )
    end.

%% Find the smallest non-negative shadow slot index absent from `used`.
xa_be_wasm_first_free_color(C, Used) ->
    case al_null(maps:get(C, Used, nil)) of
        true -> C;
        false -> xa_be_wasm_first_free_color(al_wrap((C + 1)), Used)
    end.

%% Greedily color all unassigned `val` names in `names` using interference graph `adj` starting at `base`, preserving pre-assigned entries in `m`.
xa_be_wasm_color_loop(Names, Adj, M, Base, K) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_cons(M, K);
        false -> case (not al_null(maps:get(al_car(Names), M, nil))) of
            true -> xa_be_wasm_color_loop(al_cdr(Names), Adj, M, Base, K);
            false -> U = al_car(Names),
            Nbrs = begin
                V = maps:get(U, Adj, nil),
                case (V =:= nil orelse V =:= []) of
                    true -> nil;
                    false -> maps:keys(V)
                end
            end,
            Used = xa_be_wasm_used_colors(Nbrs, M, #{}),
            C = xa_be_wasm_first_free_color(Base, Used),
            K1 = case (C >= K) of
                true -> al_wrap((C + 1));
                false -> K
            end,
            xa_be_wasm_color_loop(al_cdr(Names), Adj, al_put(M, U, C), Base, K1)
        end
    end.

%% Build map `slot-idx -> owner-val-name` for all variables in safepoint `xs`.
xa_be_wasm_ssync_owners(Xs, Slots, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Sl = maps:get(al_car(Xs), Slots, nil),
            xa_be_wasm_ssync_owners(
                al_cdr(Xs),
                Slots,
                case (Sl =:= nil orelse Sl =:= []) of
                    true -> M;
                    false -> al_put(M, Sl, al_car(Xs))
                end
            )
    end.

%% Drop any variable `u` in `ks` whose shadow slot is overwritten by a different variable in `owners`.
xa_be_wasm_ssync_kill_clob(Ks, S, Slots, Owners) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> S;
        false ->
            U = al_car(Ks),
            Sl = maps:get(U, Slots, nil),
            Ow = case (Sl =:= nil orelse Sl =:= []) of
                true -> nil;
                false -> maps:get(Sl, Owners, nil)
            end,
            xa_be_wasm_ssync_kill_clob(
                al_cdr(Ks),
                case ((not (Ow =:= nil orelse Ow =:= [])) andalso (not (Ow =:= U))) of
                    true -> maps:remove(U, S);
                    false -> S
                end,
                Slots,
                Owners
            )
    end.

%% CLI self-test (`--call xa-be-wasm-slot-compact-selftest-cli`) verifying shadow-slot interference coloring,
%% same-slot `ssync` invalidation, `--wasm-stack-size` bounds, and XIF1 `raw-f64-v2`/`raw-mv` `abi-entry` parity.
% !caps: !io
xa_be_wasm_slot_compact_selftest_cli() ->
    SeqAc = begin
        _Th1 = #{},
        _Th2 = xa_be_wasm_mput(1, ["v0"], _Th1),
        _Th3 = xa_be_wasm_mput(2, ["v1"], _Th2),
        _Th4 = xa_be_wasm_mput(3, ["v2"], _Th3),
        _Th5 = xa_be_wasm_mput(4, ["v3"], _Th4),
        _Th6 = xa_be_wasm_mput(5, ["v4"], _Th5),
        _Th7 = xa_be_wasm_mput(6, ["v5"], _Th6),
        _Th8 = xa_be_wasm_mput(7, ["v6"], _Th7),
        _Th9 = xa_be_wasm_mput(8, ["v7"], _Th8),
        _Th10 = xa_be_wasm_mput(9, ["v8"], _Th9),
        xa_be_wasm_mput(10, ["v9"], _Th10)
    end,
    RSeq = xa_be_wasm_assign_slots(maps:keys(SeqAc), SeqAc, #{}, 0),
    SimAc = al_put(al_put(#{}, 1, ["a", "b", "c", "d"]), 2, ["b", "e"]),
    RSim = xa_be_wasm_assign_slots(maps:keys(SimAc), SimAc, #{}, 0),
    SlSim = al_car(RSim),
    SlSh = al_put(al_put(al_put(#{}, "v0", 0), "v1", 0), "v2", 1),
    SInit = al_put(al_put(#{}, "v0", true), "v2", true),
    AcSp = al_put(#{}, 5, ["v1"]),
    FakeCall = xa_air_mk_inst(nil, "call.rt", [['imm-sym', "rt_b_cons"]], nil, nil, nil),
    FakeAlloc = xa_air_mk_inst(nil, "l.alloc", [['imm-i', 16]], nil, nil, nil),
    SAfterCall = xa_be_wasm_ssync_step(FakeCall, 5, SInit, AcSp, SlSh),
    SAfterAlloc = xa_be_wasm_ssync_step(FakeAlloc, 5, SInit, AcSp, SlSh),
    Hi512 = xa_be_wasm_shadow_hi(al_put(#{}, "wo", al_put(#{}, "stack-kib", 512))),
    Hi2048 = xa_be_wasm_shadow_hi(al_put(#{}, "wo", al_put(#{}, "stack-kib", 2048))),
    Obj = "0000000000000000000000000000000000000000000000000000000000000000",
    EV2 = xa_xif_abi_entry_mk(
        "k10",
        "m1",
        "raw-f64-v2",
        [f64, f64, f64, f64, f64, f64, f64, f64, f64, f64],
        [f64],
        nil,
        "x86_64-linux",
        "o2",
        Obj
    ),
    EMv = xa_xif_abi_entry_mk(
        "pair2",
        "m1",
        "raw-mv",
        [i64, i64],
        [i64, i64],
        nil,
        "aarch64-linux",
        "o2",
        Obj
    ),
    EBad = xa_xif_abi_entry_mk("badk", "m1", "bogus-abi", [val], [val], nil, "x86_64-linux", "o2", Obj),
    EBadMv = xa_xif_abi_entry_mk("badmv", "m1", "raw-mv", [i64], [i64], nil, "aarch64-linux", "o2", Obj),
    EBadV2 = xa_xif_abi_entry_mk("badv2", "m1", "raw-f64-v2", [val, val], [val], nil, "x86_64-linux", "o2", Obj),
    Ok = case (al_cdr(RSeq) =:= 1) of
        true ->
            case (al_cdr(RSim) =:= 4) of
                true ->
                    case (not (maps:get("a", SlSim, nil) =:= maps:get("b", SlSim, nil))) of
                        true ->
                            case (not (maps:get("b", SlSim, nil) =:= maps:get("e", SlSim, nil))) of
                                true ->
                                    case al_null(maps:get("v0", SAfterCall, nil)) of
                                        true ->
                                            case (not al_null(maps:get("v1", SAfterCall, nil))) of
                                                true ->
                                                    case (not al_null(maps:get("v2", SAfterCall, nil))) of
                                                        true ->
                                                            case al_null(maps:get("v0", SAfterAlloc, nil)) of
                                                                true ->
                                                                    case al_null(maps:get("v1", SAfterAlloc, nil)) of
                                                                        true ->
                                                                            case (not al_null(maps:get("v2", SAfterAlloc, nil))) of
                                                                                true ->
                                                                                    case (Hi512 =:= al_wrap((xa_be_wasm_shadow_lo() + al_wrap((512 * 1024))))) of
                                                                                        true ->
                                                                                            case (Hi2048 =:= al_wrap((xa_be_wasm_shadow_lo() + al_wrap((2048 * 1024))))) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_xif_abi_entry_valid_p(EV2)) of
                                                                                                        true ->
                                                                                                            case al_truthy(xa_xif_abi_entry_valid_p(EMv)) of
                                                                                                                true ->
                                                                                                                    ((not al_truthy(xa_xif_abi_entry_valid_p(EBad))) andalso
                                                                                                                        (not al_truthy(xa_xif_abi_entry_valid_p(EBadMv))) andalso
                                                                                                                        (not al_truthy(xa_xif_abi_entry_valid_p(EBadV2))));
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
    case al_truthy(Ok) of
        true ->
            print("[PASS] Wasm32 slot compaction (10->1, 4->4), ssync kill, stack-kib & XIF1 raw-f64-v2/raw-mv"),
            0;
        false ->
            print("[FAIL] xa-be-wasm-slot-compact-selftest-cli failed"),
            1
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

