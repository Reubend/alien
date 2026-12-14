% [Alien pure view (erlang) | 46 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_x64_wide_ty_p/1, xa_be_x64_wide_ops_p/2, xa_be_x64_wide_params_p/1, xa_be_x64_wide_tys_p/1, xa_be_x64_wide_dsts_p/1, xa_be_x64_call_op_p/1, xa_be_x64_wide_abi_site/1, xa_be_x64_wide_abi_blks/4, xa_be_x64_wide_abi_insts/4, xa_be_x64_cas64_p/1, xa_be_x64_emit_cas64_core/10, xa_be_x64_lower_inst/5, xa_be_x64_lower_inst_op/8, xa_be_x64_sys_num/1, xa_be_x64_lower_inst_op_lr/19, xa_be_x64_lower_inst_op_lb/19, xa_be_x64_lower_inst_op_lc/19, xa_be_x64_lower_inst_op_lf/19, xa_be_x64_lower_inst_op_lm/19, xa_be_x64_lower_inst_op_lx/19, xa_be_x64_lower_inst_op_lz/19, xa_be_x64_lower_inst_op_lu/19, xa_be_x64_emit_divrem_signed/5, xa_be_x64_lower_inst_op_lp/19, xa_be_x64_lower_inst_op_ln/19, xa_be_x64_lower_inst_op_lt/19, xa_be_x64_lower_inst_op_ls/19, xa_be_x64_lower_inst_op_la/19, xa_be_x64_lower_inst_op_ll/19, xa_be_x64_lower_inst_op_v/19, xa_be_x64_lower_inst_op_h/19, xa_be_x64_scrub_unused_mv_regs/4, xa_be_x64_lower_call_op/11, xa_be_x64_lf_prep_mul_cnt/4, xa_be_x64_lf_build_sc32/6, xa_be_x64_st_try_avx512/13]).

%% Whether an AIR type is a vector wider than 16 bytes (a 256-bit AVX value).
xa_be_x64_wide_ty_p(Ty) ->
    (xa_be_x64_v_bytes(Ty) > 16).

%% Whether any operand is a 256-bit vector: an `imm-type` payload, or a variable whose declared type is one.
xa_be_x64_wide_ops_p(Ops, Valtbl) ->
    case (not (is_list(Ops) andalso Ops =/= [])) of
        true -> nil;
        false -> case al_truthy(begin
            Op = al_car(Ops),
            case (is_list(Op) andalso Op =/= []) of
                true ->
                    case case (xa_air_v_op_tag(Op) =:= 'imm-type') of
                        true ->
                            xa_be_x64_wide_ty_p(xa_air_v_op_arg1(Op));
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (xa_air_v_op_tag(Op) =:= var) of
                                true ->
                                    xa_be_x64_wide_ty_p(xa_air_v_op_type(Op, Valtbl));
                                false -> nil
                            end
                    end;
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_be_x64_wide_ops_p(al_cdr(Ops), Valtbl)
        end
    end.

%% Whether any parameter entry has a 256-bit vector type.
xa_be_x64_wide_params_p(Ps) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_wide_ty_p(xa_air_v_param_type(al_car(Ps)))) of
            true -> true;
            false -> xa_be_x64_wide_params_p(al_cdr(Ps))
        end
    end.

%% Whether any type of a list is a 256-bit vector.
xa_be_x64_wide_tys_p(Ts) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_wide_ty_p(al_car(Ts))) of
            true -> true;
            false -> xa_be_x64_wide_tys_p(al_cdr(Ts))
        end
    end.

%% Whether any (name type) destination has a 256-bit vector type.
xa_be_x64_wide_dsts_p(Ds) ->
    case (not (is_list(Ds) andalso Ds =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_wide_ty_p(xa_air_v_dst_type(al_car(Ds)))) of
            true -> true;
            false -> xa_be_x64_wide_dsts_p(al_cdr(Ds))
        end
    end.

%% Whether an AIR-L instruction op transfers values through the call ABI (arguments in registers or gs:[512..]).
xa_be_x64_call_op_p(Opstr) ->
    ((Opstr =:= "call") orelse
        (Opstr =:= "call.u") orelse
        (Opstr =:= "call.rt") orelse
        (Opstr =:= "call.clo") orelse
        (Opstr =:= "call.ext") orelse
        (Opstr =:= "call.ext.raw") orelse
        (Opstr =:= "h.mv.call")).

%% Names the first place where air-fn would pass a 256-bit vector across a function boundary (a parameter, a return
%% type, a call argument or result, a tail-call or return operand), or returns nil. The SysV parameter, return and
%% overflow-slot lowering moves at most 128 bits per SIMD value, so such code fails closed (256-bit values are
%% leaf-local: register-resident inside one function, crossing only block edges).
xa_be_x64_wide_abi_site(AirFn) ->
    Valtbl = xa_air_fn_valtbl(AirFn),
    Blks = xa_air_fn_blocks(AirFn),
    case al_truthy(xa_be_x64_wide_params_p(xa_air_fn_params(AirFn))) of
        true -> "a parameter";
        false -> case al_truthy(xa_be_x64_wide_tys_p(xa_air_fn_rets(AirFn))) of
            true -> "a return value";
            false -> xa_be_x64_wide_abi_blks(Blks, 0, xa_air_v_nblks(Blks), Valtbl)
        end
    end.

%% Scans blocks b..nb-1 for a call, tail-call or return that would carry a 256-bit vector; returns its description.
xa_be_x64_wide_abi_blks(Blks, B, Nb, Valtbl) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = xa_air_v_blk_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            Hit = xa_be_x64_wide_abi_insts(Insts, 0, xa_air_v_ninsts(Insts), Valtbl),
            Tm = xa_air_blk_term(Blk),
            Top = case (not (Tm =:= nil orelse Tm =:= [])) of
                true -> al_str(xa_air_term_op(Tm));
                false -> ""
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> case (((Top =:= "ret") orelse al_truthy(xa_air_v_tailcall_op_p(Top))) andalso
                    al_truthy(xa_be_x64_wide_ops_p(xa_air_term_args(Tm), Valtbl))) of
                    true -> ("a " ++ (Top ++ " operand"));
                    false -> xa_be_x64_wide_abi_blks(Blks, al_wrap((B + 1)), Nb, Valtbl)
                end
            end
    end.

%% Scans instructions i..n-1 for a call whose argument or result is a 256-bit vector; returns its description.
xa_be_x64_wide_abi_insts(Insts, I, N, Valtbl) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Opstr = al_str(xa_air_inst_op(Ins)),
            case (al_truthy(xa_be_x64_call_op_p(Opstr)) andalso
                (al_truthy(xa_be_x64_wide_dsts_p(xa_air_inst_dsts(Ins))) orelse
                    al_truthy(xa_be_x64_wide_ops_p(xa_air_inst_args(Ins), Valtbl)))) of
                true -> ("a " ++ (Opstr ++ " argument or result"));
                false -> xa_be_x64_wide_abi_insts(Insts, al_wrap((I + 1)), N, Valtbl)
            end
    end.

%% Check whether an `l.cas` AIR-L instruction operates on a full 64-bit word (not sub-64-bit).
xa_be_x64_cas64_p(Ins) ->
    Args = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
    Mty = case al_truthy(HasTy) of
        true -> al_str(xa_air_v_op_arg1(al_car(Args)));
        false -> case (is_list(Dsts) andalso Dsts =/= []) of
            true -> al_str(xa_air_v_dst_type(al_car(Dsts)));
            false -> "i64"
        end
    end,
    (not ((Mty =:= "b1") orelse
    (Mty =:= "i8") orelse
    (Mty =:= "i16") orelse
    (Mty =:= "i32") orelse
    (Mty =:= "f32"))).

%% Emit a 64-bit `lock cmpxchg` and store the previous value to `d0-xloc`, leaving ZF=1 on success.
%% Uses direct `[base+off]` addressing and avoids `tmp0` temp-save spills when `base`/`new` are in non-RAX GPRs.
xa_be_x64_emit_cas64_core(D0Xloc, OpBase, OpOff, OpOld, OpNew, LocMap, Vmap, Fr, DataMap, St) ->
    Bg = case (xa_air_v_op_tag(OpBase) =:= var) of
        true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpBase), LocMap, Vmap, Fr));
        false -> -1
    end,
    OffImm = case ((xa_air_v_op_tag(OpOff) =:= 'imm-i') andalso
        al_truthy(xa_be_x64_i32_fits(xa_air_v_op_arg1(OpOff)))) of
        true -> xa_air_v_op_arg1(OpOff);
        false -> nil
    end,
    Ng = case (xa_air_v_op_tag(OpNew) =:= var) of
        true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpNew), LocMap, Vmap, Fr));
        false -> -1
    end,
    DirectBaseP = ((Bg >= 0) andalso
        (not (Bg =:= 0)) andalso
        (not (Bg =:= 4)) andalso
        (not (Bg =:= 5)) andalso
        (not (Bg =:= 11)) andalso
        (not (Bg =:= 12)) andalso
        (not (Bg =:= 13)) andalso
        (not (OffImm =:= nil orelse OffImm =:= []))),
    DirectNewP = ((Ng >= 0) andalso (not (Ng =:= 0)) andalso (not (Ng =:= 11))),
    case (al_truthy(DirectBaseP) andalso al_truthy(DirectNewP)) of
        true -> _Th1 = St,
        _Th2 = xa_be_x64_load_op_gpr(OpOld, 0, LocMap, Vmap, Fr, nil, DataMap, _Th1),
        _Th3 = xa_be_x64_emit([74, Bg, OffImm, Ng], _Th2),
        xa_be_x64_store_gpr(D0Xloc, 0, _Th3);
        false -> case al_truthy(DirectBaseP) of
            true -> _Th1_1 = St,
            _Th2_1 = xa_be_x64_load_op_gpr(OpNew, 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
            _Th3_1 = xa_be_x64_load_op_gpr(OpOld, 0, LocMap, Vmap, Fr, nil, DataMap, _Th2_1),
            _Th4 = xa_be_x64_emit([74, Bg, OffImm, 11], _Th3_1),
            xa_be_x64_store_gpr(D0Xloc, 0, _Th4);
            false -> case al_truthy(DirectNewP) of
                true -> _Th1_2 = St,
                _Th2_2 = xa_be_x64_emit_addr_add(11, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, _Th1_2),
                _Th3_2 = xa_be_x64_load_op_gpr(OpOld, 0, LocMap, Vmap, Fr, nil, DataMap, _Th2_2),
                _Th4_1 = xa_be_x64_emit([74, 11, 0, Ng], _Th3_2),
                xa_be_x64_store_gpr(D0Xloc, 0, _Th4_1);
                false -> Og = case (xa_air_v_op_tag(OpOld) =:= var) of
                    true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpOld), LocMap, Vmap, Fr));
                    false -> -1
                end,
                T0 = xa_be_x64_pick_gpr_temp(
                    case (Og >= 0) of
                        true -> [0, Og];
                        false -> [0]
                    end
                ),
                Tmp0 = xa_be_x64_fr_tmp0(Fr),
                _Th1_3 = St,
                _Th2_3 = xa_be_x64_emit([3, 5, Tmp0, T0], _Th1_3),
                _Th3_3 = xa_be_x64_emit_addr_add(11, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, _Th2_3),
                _Th4_2 = xa_be_x64_load_op_gpr(OpNew, T0, LocMap, Vmap, Fr, nil, DataMap, _Th3_3),
                _Th5 = xa_be_x64_load_op_gpr(OpOld, 0, LocMap, Vmap, Fr, nil, DataMap, _Th4_2),
                _Th6 = xa_be_x64_emit([74, 11, 0, T0], _Th5),
                _Th7 = xa_be_x64_emit([2, T0, 5, Tmp0], _Th6),
                xa_be_x64_store_gpr(D0Xloc, 0, _Th7)
            end
        end
    end.

%% Lower a single instruction for callers that do not already have its decoded opcode.
xa_be_x64_lower_inst(Ins, Ipos, AirFn, Ctx, St) ->
    Op0 = xa_air_inst_op(Ins),
    Opstr = case is_list(Op0) of
        true -> Op0;
        false -> al_str(Op0)
    end,
    N = al_len(Opstr),
    C0 = case (N > 0) of
        true -> al_at(Opstr, 0);
        false -> 0
    end,
    C2 = case (N > 2) of
        true -> al_at(Opstr, 2);
        false -> 0
    end,
    xa_be_x64_lower_inst_op(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2).

%% Dispatch on the first opcode byte without re-reading the AIR instruction in the block hot loop.
% -spec xa_be_x64_lower_inst_op(any(), any(), any(), list(), any(), any(), any(), any()) -> any().
xa_be_x64_lower_inst_op(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2) ->
    Args = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    DataMap = al_at(Ctx, 1),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Fr = al_at(Ctx, 4),
    Valtbl = xa_air_fn_valtbl(AirFn),
    HasD0 = (is_list(Dsts) andalso Dsts =/= []),
    D0 = case al_truthy(HasD0) of
        true -> al_car(Dsts);
        false -> nil
    end,
    D0Ty = case al_truthy(HasD0) of
        true -> xa_air_v_dst_type(D0);
        false -> "val"
    end,
    D0Xloc = case al_truthy(HasD0) of
        true -> xa_be_x64_vreg_loc(xa_air_v_dst_name(D0), LocMap, Vmap, Fr);
        false -> nil
    end,
    case (C0 =:= 99) of
        true -> xa_be_x64_lower_inst_op_c(
            Ins,
            Ipos,
            AirFn,
            Ctx,
            St,
            Opstr,
            C0,
            C2,
            Args,
            Dsts,
            DataMap,
            LocMap,
            Vmap,
            Fr,
            Valtbl,
            HasD0,
            D0,
            D0Ty,
            D0Xloc
        );
        false -> case (C0 =:= 104) of
            true -> xa_be_x64_lower_inst_op_h(
                Ins,
                Ipos,
                AirFn,
                Ctx,
                St,
                Opstr,
                C0,
                C2,
                Args,
                Dsts,
                DataMap,
                LocMap,
                Vmap,
                Fr,
                Valtbl,
                HasD0,
                D0,
                D0Ty,
                D0Xloc
            );
            false -> case (C0 =:= 118) of
                true -> xa_be_x64_lower_inst_op_v(
                    Ins,
                    Ipos,
                    AirFn,
                    Ctx,
                    St,
                    Opstr,
                    C0,
                    C2,
                    Args,
                    Dsts,
                    DataMap,
                    LocMap,
                    Vmap,
                    Fr,
                    Valtbl,
                    HasD0,
                    D0,
                    D0Ty,
                    D0Xloc
                );
                false -> case (C0 =:= 108) of
                    true -> case C2 of
                        108 -> xa_be_x64_lower_inst_op_ll(
                            Ins,
                            Ipos,
                            AirFn,
                            Ctx,
                            St,
                            Opstr,
                            C0,
                            C2,
                            Args,
                            Dsts,
                            DataMap,
                            LocMap,
                            Vmap,
                            Fr,
                            Valtbl,
                            HasD0,
                            D0,
                            D0Ty,
                            D0Xloc
                        );
                        97 -> xa_be_x64_lower_inst_op_la(
                            Ins,
                            Ipos,
                            AirFn,
                            Ctx,
                            St,
                            Opstr,
                            C0,
                            C2,
                            Args,
                            Dsts,
                            DataMap,
                            LocMap,
                            Vmap,
                            Fr,
                            Valtbl,
                            HasD0,
                            D0,
                            D0Ty,
                            D0Xloc
                        );
                        115 -> xa_be_x64_lower_inst_op_ls(
                            Ins,
                            Ipos,
                            AirFn,
                            Ctx,
                            St,
                            Opstr,
                            C0,
                            C2,
                            Args,
                            Dsts,
                            DataMap,
                            LocMap,
                            Vmap,
                            Fr,
                            Valtbl,
                            HasD0,
                            D0,
                            D0Ty,
                            D0Xloc
                        );
                        118 -> case ((Opstr =:= "l.val.bits") orelse (Opstr =:= "l.val.from.i64")) of
                            true -> xa_be_x64_move_op_to_xloc(D0Xloc, al_car(Args), LocMap, Vmap, Fr, nil, DataMap, St);
                            false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
                        end;
                        116 -> xa_be_x64_lower_inst_op_lt(
                            Ins,
                            Ipos,
                            AirFn,
                            Ctx,
                            St,
                            Opstr,
                            C0,
                            C2,
                            Args,
                            Dsts,
                            DataMap,
                            LocMap,
                            Vmap,
                            Fr,
                            Valtbl,
                            HasD0,
                            D0,
                            D0Ty,
                            D0Xloc
                        );
                        101 -> case (Opstr =:= "l.eq") of
                            true -> xa_be_x64_emit_cmp_b1("e", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
                            false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
                        end;
                        110 -> xa_be_x64_lower_inst_op_ln(
                            Ins,
                            Ipos,
                            AirFn,
                            Ctx,
                            St,
                            Opstr,
                            C0,
                            C2,
                            Args,
                            Dsts,
                            DataMap,
                            LocMap,
                            Vmap,
                            Fr,
                            Valtbl,
                            HasD0,
                            D0,
                            D0Ty,
                            D0Xloc
                        );
                        112 -> xa_be_x64_lower_inst_op_lp(
                            Ins,
                            Ipos,
                            AirFn,
                            Ctx,
                            St,
                            Opstr,
                            C0,
                            C2,
                            Args,
                            Dsts,
                            DataMap,
                            LocMap,
                            Vmap,
                            Fr,
                            Valtbl,
                            HasD0,
                            D0,
                            D0Ty,
                            D0Xloc
                        );
                        103 -> case (Opstr =:= "l.gt") of
                            true -> xa_be_x64_emit_cmp_b1("g", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
                            false -> case (Opstr =:= "l.ge") of
                                true -> xa_be_x64_emit_cmp_b1("ge", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
                                false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
                            end
                        end;
                        117 -> xa_be_x64_lower_inst_op_lu(
                            Ins,
                            Ipos,
                            AirFn,
                            Ctx,
                            St,
                            Opstr,
                            C0,
                            C2,
                            Args,
                            Dsts,
                            DataMap,
                            LocMap,
                            Vmap,
                            Fr,
                            Valtbl,
                            HasD0,
                            D0,
                            D0Ty,
                            D0Xloc
                        );
                        122 -> xa_be_x64_lower_inst_op_lz(
                            Ins,
                            Ipos,
                            AirFn,
                            Ctx,
                            St,
                            Opstr,
                            C0,
                            C2,
                            Args,
                            Dsts,
                            DataMap,
                            LocMap,
                            Vmap,
                            Fr,
                            Valtbl,
                            HasD0,
                            D0,
                            D0Ty,
                            D0Xloc
                        );
                        111 -> case (Opstr =:= "l.or") of
                            true ->
                                xa_be_x64_emit_alu_gpr(
                                    25,
                                    32,
                                    D0Xloc,
                                    al_nth(0, Args),
                                    al_nth(1, Args),
                                    al_str(D0Ty),
                                    LocMap,
                                    Vmap,
                                    Fr,
                                    DataMap,
                                    St
                                );
                            false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
                        end;
                        120 -> xa_be_x64_lower_inst_op_lx(
                            Ins,
                            Ipos,
                            AirFn,
                            Ctx,
                            St,
                            Opstr,
                            C0,
                            C2,
                            Args,
                            Dsts,
                            DataMap,
                            LocMap,
                            Vmap,
                            Fr,
                            Valtbl,
                            HasD0,
                            D0,
                            D0Ty,
                            D0Xloc
                        );
                        109 -> xa_be_x64_lower_inst_op_lm(
                            Ins,
                            Ipos,
                            AirFn,
                            Ctx,
                            St,
                            Opstr,
                            C0,
                            C2,
                            Args,
                            Dsts,
                            DataMap,
                            LocMap,
                            Vmap,
                            Fr,
                            Valtbl,
                            HasD0,
                            D0,
                            D0Ty,
                            D0Xloc
                        );
                        102 -> xa_be_x64_lower_inst_op_lf(
                            Ins,
                            Ipos,
                            AirFn,
                            Ctx,
                            St,
                            Opstr,
                            C0,
                            C2,
                            Args,
                            Dsts,
                            DataMap,
                            LocMap,
                            Vmap,
                            Fr,
                            Valtbl,
                            HasD0,
                            D0,
                            D0Ty,
                            D0Xloc
                        );
                        99 -> xa_be_x64_lower_inst_op_lc(
                            Ins,
                            Ipos,
                            AirFn,
                            Ctx,
                            St,
                            Opstr,
                            C0,
                            C2,
                            Args,
                            Dsts,
                            DataMap,
                            LocMap,
                            Vmap,
                            Fr,
                            Valtbl,
                            HasD0,
                            D0,
                            D0Ty,
                            D0Xloc
                        );
                        104 -> case (Opstr =:= "l.hp.get") of
                            true -> xa_be_x64_store_gpr(D0Xloc, 12, St);
                            false -> case (Opstr =:= "l.hp.set") of
                                true -> xa_be_x64_load_op_gpr(al_car(Args), 12, LocMap, Vmap, Fr, nil, DataMap, St);
                                false -> case (Opstr =:= "l.hl.get") of
                                    true -> xa_be_x64_store_gpr(D0Xloc, 13, St);
                                    false -> case (Opstr =:= "l.hl.set") of
                                        true -> xa_be_x64_load_op_gpr(al_car(Args), 13, LocMap, Vmap, Fr, nil, DataMap, St);
                                        false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
                                    end
                                end
                            end
                        end;
                        105 -> case (Opstr =:= "l.i64.to.ptr") of
                            true -> xa_be_x64_move_op_to_xloc(D0Xloc, al_car(Args), LocMap, Vmap, Fr, nil, DataMap, St);
                            false -> case (Opstr =:= "l.icache.flush") of
                                true -> St;
                                false -> case (Opstr =:= "l.isa") of
                                    true -> xa_be_x64_lower_isa(Ins, Dsts, Args, LocMap, Vmap, Fr, DataMap, St);
                                    false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
                                end
                            end
                        end;
                        98 -> xa_be_x64_lower_inst_op_lb(
                            Ins,
                            Ipos,
                            AirFn,
                            Ctx,
                            St,
                            Opstr,
                            C0,
                            C2,
                            Args,
                            Dsts,
                            DataMap,
                            LocMap,
                            Vmap,
                            Fr,
                            Valtbl,
                            HasD0,
                            D0,
                            D0Ty,
                            D0Xloc
                        );
                        114 -> xa_be_x64_lower_inst_op_lr(
                            Ins,
                            Ipos,
                            AirFn,
                            Ctx,
                            St,
                            Opstr,
                            C0,
                            C2,
                            Args,
                            Dsts,
                            DataMap,
                            LocMap,
                            Vmap,
                            Fr,
                            Valtbl,
                            HasD0,
                            D0,
                            D0Ty,
                            D0Xloc
                        );
                        _ -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
                    end;
                    false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
                end
            end
        end
    end.

%% Map a symbolic Linux x86-64 syscall name (read, mmap, statx, close_range, etc.) to its ABI syscall number.
xa_be_x64_sys_num(Sname) ->
    case (Sname =:= "read") of
        true -> 0;
        false -> case (Sname =:= "write") of
            true -> 1;
            false -> case (Sname =:= "open") of
                true -> 2;
                false -> case (Sname =:= "close") of
                    true -> 3;
                    false -> case (Sname =:= "stat") of
                        true -> 4;
                        false -> case (Sname =:= "fstat") of
                            true -> 5;
                            false -> case (Sname =:= "lstat") of
                                true -> 6;
                                false -> case (Sname =:= "poll") of
                                    true -> 7;
                                    false -> case (Sname =:= "lseek") of
                                        true -> 8;
                                        false -> case (Sname =:= "mmap") of
                                            true -> 9;
                                            false -> case (Sname =:= "mprotect") of
                                                true -> 10;
                                                false -> case (Sname =:= "munmap") of
                                                    true -> 11;
                                                    false -> case (Sname =:= "madvise") of
                                                        true -> 28;
                                                        false -> case (Sname =:= "mlock") of
                                                            true -> 149;
                                                            false -> case (Sname =:= "brk") of
                                                                true -> 12;
                                                                false -> case (Sname =:= "rt_sigaction") of
                                                                    true -> 13;
                                                                    false -> case (Sname =:= "ioctl") of
                                                                        true -> 16;
                                                                        false -> case (Sname =:= "pread64") of
                                                                            true -> 17;
                                                                            false -> case (Sname =:= "pwrite64") of
                                                                                true -> 18;
                                                                                false -> case (Sname =:= "pipe") of
                                                                                    true -> 22;
                                                                                    false -> case (Sname =:= "sched_yield") of
                                                                                        true -> 24;
                                                                                        false -> case (Sname =:= "dup") of
                                                                                            true -> 32;
                                                                                            false -> case (Sname =:= "dup2") of
                                                                                                true -> 33;
                                                                                                false -> case (Sname =:= "nanosleep") of
                                                                                                    true -> 35;
                                                                                                    false -> case (Sname =:= "getpid") of
                                                                                                        true -> 39;
                                                                                                        false -> case (Sname =:= "socket") of
                                                                                                            true -> 41;
                                                                                                            false -> case (Sname =:= "connect") of
                                                                                                                true -> 42;
                                                                                                                false -> case (Sname =:= "accept") of
                                                                                                                    true -> 43;
                                                                                                                    false -> case (Sname =:= "sendto") of
                                                                                                                        true -> 44;
                                                                                                                        false -> case (Sname =:= "recvfrom") of
                                                                                                                            true -> 45;
                                                                                                                            false -> case (Sname =:= "shutdown") of
                                                                                                                                true -> 48;
                                                                                                                                false -> case (Sname =:= "bind") of
                                                                                                                                    true -> 49;
                                                                                                                                    false -> case (Sname =:= "listen") of
                                                                                                                                        true -> 50;
                                                                                                                                        false -> case (Sname =:= "setsockopt") of
                                                                                                                                            true -> 54;
                                                                                                                                            false -> case (Sname =:= "getsockopt") of
                                                                                                                                                true -> 55;
                                                                                                                                                false -> case (Sname =:= "clone") of
                                                                                                                                                    true -> 56;
                                                                                                                                                    false -> case (Sname =:= "fork") of
                                                                                                                                                        true -> 57;
                                                                                                                                                        false -> case (Sname =:= "execve") of
                                                                                                                                                            true -> 59;
                                                                                                                                                            false -> case (Sname =:= "exit") of
                                                                                                                                                                true -> 60;
                                                                                                                                                                false -> case (Sname =:= "wait4") of
                                                                                                                                                                    true -> 61;
                                                                                                                                                                    false -> case (Sname =:= "kill") of
                                                                                                                                                                        true -> 62;
                                                                                                                                                                        false -> case (Sname =:= "fcntl") of
                                                                                                                                                                            true -> 72;
                                                                                                                                                                            false -> case (Sname =:= "flock") of
                                                                                                                                                                                true -> 73;
                                                                                                                                                                                false -> case (Sname =:= "fsync") of
                                                                                                                                                                                    true -> 74;
                                                                                                                                                                                    false -> case (Sname =:= "fdatasync") of
                                                                                                                                                                                        true -> 75;
                                                                                                                                                                                        false -> case (Sname =:= "io_uring_setup") of
                                                                                                                                                                                            true -> 425;
                                                                                                                                                                                            false -> case (Sname =:= "io_uring_enter") of
                                                                                                                                                                                                true -> 426;
                                                                                                                                                                                                false -> case (Sname =:= "ftruncate") of
                                                                                                                                                                                                    true -> 77;
                                                                                                                                                                                                    false -> case (Sname =:= "fallocate") of
                                                                                                                                                                                                        true -> 285;
                                                                                                                                                                                                        false -> case (Sname =:= "getcwd") of
                                                                                                                                                                                                            true -> 79;
                                                                                                                                                                                                            false -> case (Sname =:= "chdir") of
                                                                                                                                                                                                                true -> 80;
                                                                                                                                                                                                                false -> case (Sname =:= "rename") of
                                                                                                                                                                                                                    true -> 82;
                                                                                                                                                                                                                    false -> case (Sname =:= "mkdir") of
                                                                                                                                                                                                                        true -> 83;
                                                                                                                                                                                                                        false -> case (Sname =:= "rmdir") of
                                                                                                                                                                                                                            true -> 84;
                                                                                                                                                                                                                            false -> case (Sname =:= "unlink") of
                                                                                                                                                                                                                                true -> 87;
                                                                                                                                                                                                                                false -> case (Sname =:= "readlink") of
                                                                                                                                                                                                                                    true -> 89;
                                                                                                                                                                                                                                    false -> case (Sname =:= "chmod") of
                                                                                                                                                                                                                                        true -> 90;
                                                                                                                                                                                                                                        false -> case (Sname =:= "fchmod") of
                                                                                                                                                                                                                                            true -> 91;
                                                                                                                                                                                                                                            false -> case (Sname =:= "umask") of
                                                                                                                                                                                                                                                true -> 95;
                                                                                                                                                                                                                                                false -> case (Sname =:= "getrlimit") of
                                                                                                                                                                                                                                                    true -> 97;
                                                                                                                                                                                                                                                    false -> case (Sname =:= "getuid") of
                                                                                                                                                                                                                                                        true -> 102;
                                                                                                                                                                                                                                                        false -> case (Sname =:= "getgid") of
                                                                                                                                                                                                                                                            true -> 104;
                                                                                                                                                                                                                                                            false -> case (Sname =:= "geteuid") of
                                                                                                                                                                                                                                                                true -> 107;
                                                                                                                                                                                                                                                                false -> case (Sname =:= "getegid") of
                                                                                                                                                                                                                                                                    true -> 108;
                                                                                                                                                                                                                                                                    false -> case (Sname =:= "setpgid") of
                                                                                                                                                                                                                                                                        true -> 109;
                                                                                                                                                                                                                                                                        false -> case (Sname =:= "waitid") of
                                                                                                                                                                                                                                                                            true -> 247;
                                                                                                                                                                                                                                                                            false -> case (Sname =:= "getppid") of
                                                                                                                                                                                                                                                                                true -> 110;
                                                                                                                                                                                                                                                                                false -> case (Sname =:= "prctl") of
                                                                                                                                                                                                                                                                                    true -> 157;
                                                                                                                                                                                                                                                                                    false -> case (Sname =:= "arch_prctl") of
                                                                                                                                                                                                                                                                                        true -> 158;
                                                                                                                                                                                                                                                                                        false -> case (Sname =:= "gettid") of
                                                                                                                                                                                                                                                                                            true -> 186;
                                                                                                                                                                                                                                                                                            false -> case (Sname =:= "futex") of
                                                                                                                                                                                                                                                                                                true -> 202;
                                                                                                                                                                                                                                                                                                false -> case (Sname =:= "getdents64") of
                                                                                                                                                                                                                                                                                                    true -> 217;
                                                                                                                                                                                                                                                                                                    false -> case (Sname =:= "clock_gettime") of
                                                                                                                                                                                                                                                                                                        true -> 228;
                                                                                                                                                                                                                                                                                                        false -> case (Sname =:= "exit_group") of
                                                                                                                                                                                                                                                                                                            true -> 231;
                                                                                                                                                                                                                                                                                                            false -> case (Sname =:= "openat") of
                                                                                                                                                                                                                                                                                                                true -> 257;
                                                                                                                                                                                                                                                                                                                false -> case (Sname =:= "mkdirat") of
                                                                                                                                                                                                                                                                                                                    true -> 258;
                                                                                                                                                                                                                                                                                                                    false -> case (Sname =:= "newfstatat") of
                                                                                                                                                                                                                                                                                                                        true -> 262;
                                                                                                                                                                                                                                                                                                                        false -> case (Sname =:= "unlinkat") of
                                                                                                                                                                                                                                                                                                                            true -> 263;
                                                                                                                                                                                                                                                                                                                            false -> case (Sname =:= "renameat") of
                                                                                                                                                                                                                                                                                                                                true -> 264;
                                                                                                                                                                                                                                                                                                                                false -> case (Sname =:= "readlinkat") of
                                                                                                                                                                                                                                                                                                                                    true -> 267;
                                                                                                                                                                                                                                                                                                                                    false -> case (Sname =:= "fchmodat") of
                                                                                                                                                                                                                                                                                                                                        true -> 268;
                                                                                                                                                                                                                                                                                                                                        false -> case (Sname =:= "ppoll") of
                                                                                                                                                                                                                                                                                                                                            true -> 271;
                                                                                                                                                                                                                                                                                                                                            false -> case (Sname =:= "accept4") of
                                                                                                                                                                                                                                                                                                                                                true -> 288;
                                                                                                                                                                                                                                                                                                                                                false -> case (Sname =:= "dup3") of
                                                                                                                                                                                                                                                                                                                                                    true -> 292;
                                                                                                                                                                                                                                                                                                                                                    false -> case (Sname =:= "pipe2") of
                                                                                                                                                                                                                                                                                                                                                        true -> 293;
                                                                                                                                                                                                                                                                                                                                                        false -> case (Sname =:= "prlimit64") of
                                                                                                                                                                                                                                                                                                                                                            true -> 302;
                                                                                                                                                                                                                                                                                                                                                            false -> case (Sname =:= "renameat2") of
                                                                                                                                                                                                                                                                                                                                                                true -> 316;
                                                                                                                                                                                                                                                                                                                                                                false -> case (Sname =:= "seccomp") of
                                                                                                                                                                                                                                                                                                                                                                    true -> 317;
                                                                                                                                                                                                                                                                                                                                                                    false -> case (Sname =:= "getrandom") of
                                                                                                                                                                                                                                                                                                                                                                        true -> 318;
                                                                                                                                                                                                                                                                                                                                                                        false -> case (Sname =:= "statx") of
                                                                                                                                                                                                                                                                                                                                                                            true -> 332;
                                                                                                                                                                                                                                                                                                                                                                            false -> case (Sname =:= "close_range") of
                                                                                                                                                                                                                                                                                                                                                                                true -> 436;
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

%% `l.r*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
xa_be_x64_lower_inst_op_lr(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, HasD0, D0, D0Ty, D0Xloc) ->
    case (Opstr =:= "l.rotr32") of
        true ->
            Dg = xa_be_x64_op_gpr_id(D0Xloc),
            RD = case ((Dg >= 0) andalso (not (Dg =:= 1))) of
                true -> Dg;
                false -> 11
            end,
            Dty = al_str(D0Ty),
            WrapTy = case (Dty =:= "i32") of
                true -> "i32";
                false -> "i64"
            end,
            case (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') of
                true ->
                    Ri = case (Dg >= 0) of
                        true -> Dg;
                        false -> 11
                    end,
                    _Th1 = St,
                    _Th2 = xa_be_x64_load_op_gpr(al_nth(0, Args), Ri, LocMap, Vmap, Fr, nil, DataMap, _Th1),
                    _Th3 = xa_be_x64_emit([137, Ri, al_mod(xa_air_v_op_arg1(al_nth(1, Args)), 32)], _Th2),
                    _Th4 = xa_be_x64_wrap_reg_width(Ri, WrapTy, true, _Th3),
                    xa_be_x64_store_gpr(D0Xloc, Ri, _Th4);
                false ->
                    AXloc = case (xa_air_v_op_tag(al_nth(0, Args)) =:= var) of
                        true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(al_nth(0, Args)), LocMap, Vmap, Fr);
                        false -> nil
                    end,
                    BXloc = case (xa_air_v_op_tag(al_nth(1, Args)) =:= var) of
                        true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(al_nth(1, Args)), LocMap, Vmap, Fr);
                        false -> nil
                    end,
                    Ag = case (AXloc =:= nil orelse AXloc =:= []) of
                        true -> -1;
                        false -> xa_be_x64_op_gpr_id(AXloc)
                    end,
                    Bg = case (BXloc =:= nil orelse BXloc =:= []) of
                        true -> -1;
                        false -> xa_be_x64_op_gpr_id(BXloc)
                    end,
                    F0 = case (Bg >= 0) of
                        true -> [RD, 1, Bg];
                        false -> [RD, 1]
                    end,
                    Forb = case (Ag >= 0) of
                        true -> al_cons(Ag, F0);
                        false -> F0
                    end,
                    T0 = xa_be_x64_pick_gpr_temp(Forb),
                    Tmp0 = xa_be_x64_fr_tmp0(Fr),
                    Tmp1 = xa_be_x64_fr_tmp1(Fr),
                    NeedSaveRcx = (not (Dg =:= 1)),
                    S0 = xa_be_x64_emit([3, 5, Tmp0, T0], St),
                    S1 = case al_truthy(NeedSaveRcx) of
                        true -> xa_be_x64_emit([3, 5, Tmp1, 1], S0);
                        false -> S0
                    end,
                    S2 = begin
                        _Th1_1 = S1,
                        _Th2_1 = xa_be_x64_load_op_gpr(al_nth(0, Args), T0, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                        _Th3_1 = xa_be_x64_emit([56, T0, T0], _Th2_1),
                        _Th4_1 = xa_be_x64_load_op_gpr(al_nth(1, Args), 1, LocMap, Vmap, Fr, nil, DataMap, _Th3_1),
                        _Th5 = xa_be_x64_emit([31, 1, 31], _Th4_1),
                        _Th6 = xa_be_x64_emit([1, RD, T0], _Th5),
                        _Th7 = xa_be_x64_emit([58, RD], _Th6),
                        _Th8 = xa_be_x64_emit([61, 1], _Th7),
                        _Th9 = xa_be_x64_emit([11, 1, 32], _Th8),
                        _Th10 = xa_be_x64_emit([31, 1, 31], _Th9),
                        _Th11 = xa_be_x64_emit([57, T0], _Th10),
                        _Th12 = xa_be_x64_emit([56, T0, T0], _Th11),
                        _Th13 = xa_be_x64_emit([25, RD, T0], _Th12),
                        xa_be_x64_wrap_reg_width(RD, WrapTy, true, _Th13)
                    end,
                    S3 = case al_truthy(NeedSaveRcx) of
                        true -> xa_be_x64_emit([2, 1, 5, Tmp1], S2);
                        false -> S2
                    end,
                    _Th1_2 = S3,
                    _Th2_2 = xa_be_x64_emit([2, T0, 5, Tmp0], _Th1_2),
                    xa_be_x64_store_gpr(D0Xloc, RD, _Th2_2)
            end;
        false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
    end.

%% `l.b*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
xa_be_x64_lower_inst_op_lb(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, HasD0, D0, D0Ty, D0Xloc) ->
    case (Opstr =:= "l.bitcast") of
        true -> HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
        SrcOp = case al_truthy(HasTy) of
            true -> al_nth(1, Args);
            false -> al_car(Args)
        end,
        Dty = al_str(D0Ty),
        case ((Dty =:= "f64") andalso
            (xa_be_x64_op_xmm_id(D0Xloc) >= 0) andalso
            ((xa_air_v_op_tag(SrcOp) =:= 'imm-i') orelse (xa_air_v_op_tag(SrcOp) =:= 'imm-f'))) of
            true -> A1 = xa_air_v_op_arg1(SrcOp),
            Bits = case (xa_air_v_op_tag(SrcOp) =:= 'imm-f') of
                true -> xa_be_a64_imm_f_bits(A1);
                false -> A1
            end,
            xa_be_x64_emit_f64_bits_xmm(Bits, xa_be_x64_op_xmm_id(D0Xloc), St);
            false -> case ((Dty =:= "f32") andalso (xa_air_v_op_tag(SrcOp) =:= 'imm-f')) of
                true -> Dx = xa_be_x64_op_xmm_id(D0Xloc),
                Tx = case (Dx >= 0) of
                    true -> Dx;
                    false -> xa_be_x64_pick_xmm_temp(Fr, nil)
                end,
                Tmp0 = xa_be_x64_fr_tmp0(Fr),
                S0 = case (Dx < 0) of
                    true -> xa_be_x64_emit_xmm_tmp_save(Fr, 5, Tmp0, Tx, St);
                    false -> St
                end,
                S1 = begin
                    _Th1 = S0,
                    _Th2 = xa_be_x64_load_op_xmm_typed(SrcOp, "f32", Tx, LocMap, Vmap, Fr, DataMap, _Th1),
                    xa_be_x64_store_xmm(D0Xloc, Tx, Fr, _Th2)
                end,
                case (Dx < 0) of
                    true -> xa_be_x64_emit_xmm_tmp_rest(Fr, Tx, 5, Tmp0, S1);
                    false -> S1
                end;
                false -> case (Dty =:= "i32") of
                    true -> S1_1 = xa_be_x64_move_op_to_xloc(D0Xloc, SrcOp, LocMap, Vmap, Fr, nil, DataMap, St),
                    Dg = xa_be_x64_op_gpr_id(D0Xloc),
                    case (Dg >= 0) of
                        true -> xa_be_x64_wrap_reg_width(Dg, "i32", true, S1_1);
                        false ->
                            _Th1_1 = S1_1,
                            _Th2_1 = xa_be_x64_load_gpr(D0Xloc, 11, _Th1_1),
                            _Th3 = xa_be_x64_wrap_reg_width(11, "i32", true, _Th2_1),
                            xa_be_x64_store_gpr(D0Xloc, 11, _Th3)
                    end;
                    false -> xa_be_x64_move_op_to_xloc(D0Xloc, SrcOp, LocMap, Vmap, Fr, nil, DataMap, St)
                end
            end
        end;
        false -> case (Opstr =:= "l.bswap") of
            true -> RD = case (xa_be_x64_op_gpr_id(D0Xloc) >= 0) of
                true -> xa_be_x64_op_gpr_id(D0Xloc);
                false -> 11
            end,
            Dty_1 = al_str(D0Ty),
            case (Dty_1 =:= "i8") of
                true -> _Th1_2 = St,
                _Th2_2 = xa_be_x64_load_op_gpr(al_car(Args), RD, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                _Th3_1 = xa_be_x64_wrap_reg_width(RD, "i8", true, _Th2_2),
                xa_be_x64_store_gpr(D0Xloc, RD, _Th3_1);
                false -> case (Dty_1 =:= "i16") of
                    true -> _Th1_3 = St,
                    _Th2_3 = xa_be_x64_load_op_gpr(al_car(Args), RD, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                    _Th3_2 = xa_be_x64_emit([138, RD], _Th2_3),
                    _Th4 = xa_be_x64_emit([35, RD, 16], _Th3_2),
                    _Th5 = xa_be_x64_wrap_reg_width(RD, "i16", true, _Th4),
                    xa_be_x64_store_gpr(D0Xloc, RD, _Th5);
                    false -> case (Dty_1 =:= "i32") of
                        true -> _Th1_4 = St,
                        _Th2_4 = xa_be_x64_load_op_gpr(al_car(Args), RD, LocMap, Vmap, Fr, nil, DataMap, _Th1_4),
                        _Th3_3 = xa_be_x64_emit([138, RD], _Th2_4),
                        _Th4_1 = xa_be_x64_wrap_reg_width(RD, "i32", true, _Th3_3),
                        xa_be_x64_store_gpr(D0Xloc, RD, _Th4_1);
                        false -> _Th1_5 = St,
                        _Th2_5 = xa_be_x64_load_op_gpr(al_car(Args), RD, LocMap, Vmap, Fr, nil, DataMap, _Th1_5),
                        _Th3_4 = xa_be_x64_emit([207, RD], _Th2_5),
                        xa_be_x64_store_gpr(D0Xloc, RD, _Th3_4)
                    end
                end
            end;
            false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
        end
    end.

%% `l.c*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
xa_be_x64_lower_inst_op_lc(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, HasD0, D0, D0Ty, D0Xloc) ->
    case (Opstr =:= "l.clo.self") of
        true -> St;
        false -> case (Opstr =:= "l.ctz") of
            true -> RD = case (xa_be_x64_op_gpr_id(D0Xloc) >= 0) of
                true -> xa_be_x64_op_gpr_id(D0Xloc);
                false -> 11
            end,
            OpA = al_car(Args),
            Ag = case (xa_air_v_op_tag(OpA) =:= var) of
                true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr));
                false -> -1
            end,
            SrcR = case (Ag >= 0) of
                true -> Ag;
                false -> 11
            end,
            LzeroR = xa_be_x64_new_lbl(".Lctz0_", St),
            Lzero = al_car(LzeroR),
            LdnR = xa_be_x64_new_lbl(".Lctzd_", al_cdr(LzeroR)),
            Ldn = al_car(LdnR),
            St0 = case (SrcR =:= Ag) of
                true -> al_cdr(LdnR);
                false -> xa_be_x64_load_op_gpr(OpA, 11, LocMap, Vmap, Fr, nil, DataMap, al_cdr(LdnR))
            end,
            case al_truthy(xa_be_x64_nz_ctz_p(Ctx, D0)) of
                true -> _Th1 = case (RD =:= SrcR) of
                    true -> St0;
                    false -> xa_be_x64_emit([163, RD, RD], St0)
                end,
                _Th2 = xa_be_x64_emit([189, RD, SrcR], _Th1),
                xa_be_x64_store_gpr(D0Xloc, RD, _Th2);
                false -> case ((not (RD =:= 11)) andalso (not (SrcR =:= 11))) of
                    true -> _Th1_1 = St0,
                    _Th2_1 = xa_be_x64_emit([4, 11, 64], _Th1_1),
                    _Th3 = xa_be_x64_emit([78, RD, SrcR], _Th2_1),
                    _Th4 = xa_be_x64_emit([76, "e", RD, 11], _Th3),
                    xa_be_x64_store_gpr(D0Xloc, RD, _Th4);
                    false -> case (not (RD =:= 11)) of
                        true -> _Th1_2 = St0,
                        _Th2_2 = xa_be_x64_emit([4, RD, 64], _Th1_2),
                        _Th3_1 = xa_be_x64_emit([78, 11, 11], _Th2_2),
                        _Th4_1 = xa_be_x64_emit([76, "ne", RD, 11], _Th3_1),
                        xa_be_x64_store_gpr(D0Xloc, RD, _Th4_1);
                        false -> _Th1_3 = St0,
                        _Th2_3 = xa_be_x64_emit([28, SrcR, SrcR], _Th1_3),
                        _Th3_2 = xa_be_x64_emit([5, "e", Lzero], _Th2_3),
                        _Th4_2 = xa_be_x64_emit([78, RD, SrcR], _Th3_2),
                        _Th5 = xa_be_x64_emit([7, Ldn], _Th4_2),
                        _Th6 = xa_be_x64_emit([0, Lzero], _Th5),
                        _Th7 = xa_be_x64_emit([4, RD, 64], _Th6),
                        _Th8 = xa_be_x64_emit([0, Ldn], _Th7),
                        xa_be_x64_store_gpr(D0Xloc, RD, _Th8)
                    end
                end
            end;
            false -> case (Opstr =:= "l.clz") of
                true -> xa_be_x64_emit_clz_clean(D0Xloc, al_car(Args), LocMap, Vmap, Fr, DataMap, St);
                false -> case (Opstr =:= "l.cvt.i64.f64") of
                    true -> Dx = xa_be_x64_op_gpr_id(D0Xloc),
                    RD_1 = case (Dx >= 0) of
                        true -> Dx;
                        false -> 11
                    end,
                    Sx = xa_be_x64_v_op_xid(al_car(Args), LocMap, Vmap, Fr),
                    Tx = xa_be_x64_pick_xmm_temp(Fr, nil),
                    Tmp0 = xa_be_x64_fr_tmp0(Fr),
                    S0 = case (Sx >= 0) of
                        true -> xa_be_x64_emit([93, RD_1, Sx], St);
                        false ->
                            _Th1_4 = St,
                            _Th2_4 = xa_be_x64_emit_xmm_tmp_save(Fr, 5, Tmp0, Tx, _Th1_4),
                            _Th3_3 = xa_be_x64_load_op_xmm(al_car(Args), Tx, LocMap, Vmap, Fr, DataMap, _Th2_4),
                            _Th4_3 = xa_be_x64_emit([93, RD_1, Tx], _Th3_3),
                            xa_be_x64_emit_xmm_tmp_rest(Fr, Tx, 5, Tmp0, _Th4_3)
                    end,
                    xa_be_x64_store_gpr(D0Xloc, RD_1, S0);
                    false -> case (Opstr =:= "l.cvt.f64.i64") of
                        true -> Dx_1 = xa_be_x64_op_xmm_id(D0Xloc),
                        Tx_1 = case (Dx_1 >= 0) of
                            true -> Dx_1;
                            false -> xa_be_x64_pick_xmm_temp(Fr, nil)
                        end,
                        Tmp0_1 = xa_be_x64_fr_tmp0(Fr),
                        S0_1 = case (Dx_1 < 0) of
                            true -> xa_be_x64_emit_xmm_tmp_save(Fr, 5, Tmp0_1, Tx_1, St);
                            false -> St
                        end,
                        S1 = begin
                            _Th1_5 = S0_1,
                            _Th2_5 = xa_be_x64_load_op_gpr(al_car(Args), 11, LocMap, Vmap, Fr, nil, DataMap, _Th1_5),
                            _Th3_4 = xa_be_x64_emit([92, Tx_1, 11], _Th2_5),
                            xa_be_x64_store_xmm(D0Xloc, Tx_1, Fr, _Th3_4)
                        end,
                        case (Dx_1 < 0) of
                            true -> xa_be_x64_emit_xmm_tmp_rest(Fr, Tx_1, 5, Tmp0_1, S1);
                            false -> S1
                        end;
                        false -> case (Opstr =:= "l.cvt.f32.f64") of
                            true -> Dx_2 = xa_be_x64_op_xmm_id(D0Xloc),
                            Tx_2 = case (Dx_2 >= 0) of
                                true -> Dx_2;
                                false -> xa_be_x64_pick_xmm_temp(Fr, nil)
                            end,
                            Tmp0_2 = xa_be_x64_fr_tmp0(Fr),
                            S0_2 = case (Dx_2 < 0) of
                                true -> xa_be_x64_emit_xmm_tmp_save(Fr, 5, Tmp0_2, Tx_2, St);
                                false -> St
                            end,
                            S1_1 = begin
                                _Th1_6 = S0_2,
                                _Th2_6 = xa_be_x64_load_op_xmm(al_car(Args), Tx_2, LocMap, Vmap, Fr, DataMap, _Th1_6),
                                _Th3_5 = xa_be_x64_emit([117, Tx_2, Tx_2], _Th2_6),
                                xa_be_x64_store_xmm(D0Xloc, Tx_2, Fr, _Th3_5)
                            end,
                            case (Dx_2 < 0) of
                                true -> xa_be_x64_emit_xmm_tmp_rest(Fr, Tx_2, 5, Tmp0_2, S1_1);
                                false -> S1_1
                            end;
                            false -> case (Opstr =:= "l.cvt.f64.f32") of
                                true -> Dx_3 = xa_be_x64_op_xmm_id(D0Xloc),
                                Tx_3 = case (Dx_3 >= 0) of
                                    true -> Dx_3;
                                    false -> xa_be_x64_pick_xmm_temp(Fr, nil)
                                end,
                                Tmp0_3 = xa_be_x64_fr_tmp0(Fr),
                                S0_3 = case (Dx_3 < 0) of
                                    true -> xa_be_x64_emit_xmm_tmp_save(Fr, 5, Tmp0_3, Tx_3, St);
                                    false -> St
                                end,
                                S1_2 = begin
                                    _Th1_7 = S0_3,
                                    _Th2_7 = xa_be_x64_load_op_xmm(al_car(Args), Tx_3, LocMap, Vmap, Fr, DataMap, _Th1_7),
                                    _Th3_6 = xa_be_x64_emit([116, Tx_3, Tx_3], _Th2_7),
                                    xa_be_x64_store_xmm(D0Xloc, Tx_3, Fr, _Th3_6)
                                end,
                                case (Dx_3 < 0) of
                                    true -> xa_be_x64_emit_xmm_tmp_rest(Fr, Tx_3, 5, Tmp0_3, S1_2);
                                    false -> S1_2
                                end;
                                false -> case (Opstr =:= "l.cas") of
                                    true -> HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                    Mty = case al_truthy(HasTy) of
                                        true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                                        false -> al_str(D0Ty)
                                    end,
                                    Rem = case al_truthy(HasTy) of
                                        true -> al_cdr(Args);
                                        false -> Args
                                    end,
                                    case ((Mty =:= "b1") orelse
                                        (Mty =:= "i8") orelse
                                        (Mty =:= "i16") orelse
                                        (Mty =:= "i32") orelse
                                        (Mty =:= "f32")) of
                                        true -> xa_be_x64_emit_sub64_atomic("cas", Mty, Dsts, Rem, LocMap, Vmap, Fr, DataMap, St);
                                        false ->
                                            S1_3 = xa_be_x64_emit_cas64_core(
                                                D0Xloc,
                                                al_nth(0, Rem),
                                                al_nth(1, Rem),
                                                al_nth(2, Rem),
                                                al_nth(3, Rem),
                                                LocMap,
                                                Vmap,
                                                Fr,
                                                DataMap,
                                                St
                                            ),
                                            case (xa_list_len(Dsts) >= 2) of
                                                true ->
                                                    D1Xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_nth(1, Dsts)), LocMap, Vmap, Fr),
                                                    D1g = xa_be_x64_op_gpr_id(D1Xloc),
                                                    case (D1g >= 0) of
                                                        true ->
                                                            _Th1_8 = S1_3,
                                                            _Th2_8 = xa_be_x64_emit([140, "e", D1g], _Th1_8),
                                                            xa_be_x64_emit([141, D1g], _Th2_8);
                                                        false ->
                                                            T0 = xa_be_x64_pick_gpr_temp([0]),
                                                            Tmp0_4 = xa_be_x64_fr_tmp0(Fr),
                                                            _Th1_9 = S1_3,
                                                            _Th2_9 = xa_be_x64_emit([3, 5, Tmp0_4, T0], _Th1_9),
                                                            _Th3_7 = xa_be_x64_emit([140, "e", T0], _Th2_9),
                                                            _Th4_4 = xa_be_x64_emit([141, T0], _Th3_7),
                                                            _Th5_1 = xa_be_x64_store_gpr(D1Xloc, T0, _Th4_4),
                                                            xa_be_x64_emit([2, T0, 5, Tmp0_4], _Th5_1)
                                                    end;
                                                false -> S1_3
                                            end
                                    end;
                                    false -> case (Opstr =:= "l.cycles") of
                                        true -> _Th1_10 = St,
                                        _Th2_10 = xa_be_x64_emit([68], _Th1_10),
                                        _Th3_8 = xa_be_x64_emit([34, 2, 32], _Th2_10),
                                        _Th4_5 = xa_be_x64_emit([25, 0, 2], _Th3_8),
                                        xa_be_x64_store_gpr(D0Xloc, 0, _Th4_5);
                                        false -> case (Opstr =:= "l.cpu.has") of
                                            true -> xa_be_x64_emit_cpu_has(D0Xloc, Args, Fr, St);
                                            false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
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

%% `l.f*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
xa_be_x64_lower_inst_op_lf(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, HasD0, D0, D0Ty, D0Xloc) ->
    case (Opstr =:= "l.fix.word") of
        true -> case (al_truthy(xa_be_x64_attr_flag_p(xa_air_inst_attrs(Ins), "tag0")) orelse
            al_truthy(xa_be_x64_op_shl3_p(al_car(Args), AirFn))) of
            true -> xa_be_x64_move_op_to_xloc(D0Xloc, al_car(Args), LocMap, Vmap, Fr, nil, DataMap, St);
            false ->
                RD = case (xa_be_x64_op_gpr_id(D0Xloc) >= 0) of
                    true -> xa_be_x64_op_gpr_id(D0Xloc);
                    false -> 11
                end,
                _Th1 = St,
                _Th2 = xa_be_x64_load_op_gpr(al_car(Args), RD, LocMap, Vmap, Fr, nil, DataMap, _Th1),
                _Th3 = xa_be_x64_emit([31, RD, -8], _Th2),
                xa_be_x64_store_gpr(D0Xloc, RD, _Th3)
        end;
        false -> case (Opstr =:= "l.fp.get") of
            true -> xa_be_x64_store_gpr(D0Xloc, 5, St);
            false -> case (Opstr =:= "l.fadd") of
                true -> F32P = (al_str(D0Ty) =:= "f32"),
                xa_be_x64_emit_xmm_binop_ex(
                    case al_truthy(F32P) of
                        true -> 118;
                        false -> 86
                    end,
                    D0Xloc,
                    al_nth(0, Args),
                    al_nth(1, Args),
                    LocMap,
                    Vmap,
                    Fr,
                    DataMap,
                    St,
                    case al_truthy(F32P) of
                        true -> "f32";
                        false -> "f64"
                    end,
                    nil,
                    nil
                );
                false -> case (Opstr =:= "l.fsub") of
                    true -> F32P_1 = (al_str(D0Ty) =:= "f32"),
                    xa_be_x64_emit_xmm_binop_ex(
                        87,
                        D0Xloc,
                        al_nth(0, Args),
                        al_nth(1, Args),
                        LocMap,
                        Vmap,
                        Fr,
                        DataMap,
                        St,
                        case al_truthy(F32P_1) of
                            true -> "f32";
                            false -> "f64"
                        end,
                        F32P_1,
                        nil
                    );
                    false -> case (Opstr =:= "l.fmul") of
                        true -> F32P_2 = (al_str(D0Ty) =:= "f32"),
                        xa_be_x64_emit_xmm_binop_ex(
                            case al_truthy(F32P_2) of
                                true -> 119;
                                false -> 88
                            end,
                            D0Xloc,
                            al_nth(0, Args),
                            al_nth(1, Args),
                            LocMap,
                            Vmap,
                            Fr,
                            DataMap,
                            St,
                            case al_truthy(F32P_2) of
                                true -> "f32";
                                false -> "f64"
                            end,
                            nil,
                            nil
                        );
                        false -> case (Opstr =:= "l.fdiv") of
                            true -> F32P_3 = (al_str(D0Ty) =:= "f32"),
                            xa_be_x64_emit_xmm_binop_ex(
                                89,
                                D0Xloc,
                                al_nth(0, Args),
                                al_nth(1, Args),
                                LocMap,
                                Vmap,
                                Fr,
                                DataMap,
                                St,
                                case al_truthy(F32P_3) of
                                    true -> "f32";
                                    false -> "f64"
                                end,
                                F32P_3,
                                nil
                            );
                            false -> case (Opstr =:= "l.fsqrt") of
                                true -> F32P_4 = (al_str(D0Ty) =:= "f32"),
                                Ety = case al_truthy(F32P_4) of
                                    true -> "f32";
                                    false -> "f64"
                                end,
                                Dx = xa_be_x64_op_xmm_id(D0Xloc),
                                Tx = case (Dx >= 0) of
                                    true -> Dx;
                                    false -> xa_be_x64_pick_xmm_temp(Fr, nil)
                                end,
                                Tmp0 = xa_be_x64_fr_tmp0(Fr),
                                S0 = case (Dx < 0) of
                                    true -> xa_be_x64_emit_xmm_tmp_save(Fr, 5, Tmp0, Tx, St);
                                    false -> St
                                end,
                                S1 = xa_be_x64_load_op_xmm_typed(al_car(Args), Ety, Tx, LocMap, Vmap, Fr, DataMap, S0),
                                S2 = case al_truthy(F32P_4) of
                                    true -> xa_be_x64_emit([116, Tx, Tx], S1);
                                    false -> S1
                                end,
                                S3 = xa_be_x64_emit([90, Tx, Tx], S2),
                                S4 = case al_truthy(F32P_4) of
                                    true -> xa_be_x64_emit([117, Tx, Tx], S3);
                                    false -> S3
                                end,
                                S5 = xa_be_x64_store_xmm(D0Xloc, Tx, Fr, S4),
                                case (Dx < 0) of
                                    true -> xa_be_x64_emit_xmm_tmp_rest(Fr, Tx, 5, Tmp0, S5);
                                    false -> S5
                                end;
                                false -> case ((Opstr =:= "l.ffloor") orelse (Opstr =:= "l.fceil") orelse (Opstr =:= "l.ftrunc")) of
                                    true -> _Req = xa_be_x64_fpx_require(Ins, "sse41"),
                                    Imm = case (Opstr =:= "l.ffloor") of
                                        true -> 9;
                                        false -> case (Opstr =:= "l.fceil") of
                                            true -> 10;
                                            false -> 11
                                        end
                                    end,
                                    Dx_1 = xa_be_x64_op_xmm_id(D0Xloc),
                                    Tx_1 = case (Dx_1 >= 0) of
                                        true -> Dx_1;
                                        false -> xa_be_x64_pick_xmm_temp(Fr, nil)
                                    end,
                                    Tmp0_1 = xa_be_x64_fr_tmp0(Fr),
                                    S0_1 = case (Dx_1 < 0) of
                                        true -> xa_be_x64_emit_xmm_tmp_save(Fr, 5, Tmp0_1, Tx_1, St);
                                        false -> St
                                    end,
                                    S1_1 = xa_be_x64_load_op_xmm_typed(al_car(Args), "f64", Tx_1, LocMap, Vmap, Fr, DataMap, S0_1),
                                    S2_1 = xa_be_x64_emit([262, Tx_1, Tx_1, Imm], S1_1),
                                    S3_1 = xa_be_x64_store_xmm(D0Xloc, Tx_1, Fr, S2_1),
                                    case (Dx_1 < 0) of
                                        true -> xa_be_x64_emit_xmm_tmp_rest(Fr, Tx_1, 5, Tmp0_1, S3_1);
                                        false -> S3_1
                                    end;
                                    false -> case ((Opstr =:= "l.fma") orelse (Opstr =:= "l.fmsub")) of
                                        true -> xa_be_x64_lower_fma_op(Ins, Opstr, Ctx, St);
                                        false -> case ((Opstr =:= "l.f16.widen") orelse (Opstr =:= "l.f16.narrow")) of
                                            true -> xa_be_x64_emit_f16(Ins, D0Xloc, LocMap, Vmap, Fr, DataMap, St);
                                            false -> case (Opstr =:= "l.fcmp") of
                                                true -> xa_be_x64_emit_fcmp(D0Xloc, Args, Valtbl, LocMap, Vmap, Fr, DataMap, St);
                                                false -> case ((Opstr =:= "l.fmin") orelse (Opstr =:= "l.fmax")) of
                                                    true -> xa_be_x64_emit_fminmax(Opstr, D0Xloc, Args, LocMap, Vmap, Fr, DataMap, St);
                                                    false -> case (Opstr =:= "l.fence") of
                                                        true -> xa_be_x64_emit_fence(Ins, Args, Fr, St);
                                                        false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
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

%% `l.m*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
xa_be_x64_lower_inst_op_lm(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, HasD0, D0, D0Ty, D0Xloc) ->
    case (Opstr =:= "l.mul") of
        true -> xa_be_x64_emit_alu_gpr(
            37,
            77,
            D0Xloc,
            al_nth(0, Args),
            al_nth(1, Args),
            al_str(D0Ty),
            LocMap,
            Vmap,
            Fr,
            DataMap,
            St
        );
        false -> case (Opstr =:= "l.mul.ovf") of
            true -> D1Xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_nth(1, Dsts)), LocMap, Vmap, Fr),
            xa_be_x64_emit_alu_ovf(
                37,
                "o",
                D0Xloc,
                D1Xloc,
                al_nth(0, Args),
                al_nth(1, Args),
                LocMap,
                Vmap,
                Fr,
                DataMap,
                St
            );
            false -> case (Opstr =:= "l.mulh") of
                true -> xa_be_x64_emit_mul_wide(
                    64,
                    al_nth(0, Args),
                    al_nth(1, Args),
                    nil,
                    D0Xloc,
                    LocMap,
                    Vmap,
                    Fr,
                    DataMap,
                    St
                );
                false -> case (Opstr =:= "l.memcpy") of
                    true -> LenOp = al_nth(2, Args),
                    ImmLenP = (xa_air_v_op_tag(LenOp) =:= 'imm-i'),
                    ImmN = case al_truthy(ImmLenP) of
                        true -> xa_air_v_op_arg1(LenOp);
                        false -> 0
                    end,
                    case (al_truthy(ImmLenP) andalso (ImmN =< 0)) of
                        true -> St;
                        false -> case (al_truthy(ImmLenP) andalso (ImmN =< 64)) of
                            true -> _Th1 = St,
                            _Th2 = xa_be_x64_emit_fixed_args_setup(
                                [al_nth(0, Args), al_nth(1, Args)],
                                nil,
                                Valtbl,
                                LocMap,
                                Vmap,
                                Fr,
                                DataMap,
                                _Th1
                            ),
                            xa_be_x64_emit_memcpy_imm(0, ImmN, _Th2);
                            false -> LqR = xa_be_x64_new_lbl(".Lmcpq_", St),
                            Lq = al_car(LqR),
                            LbR = xa_be_x64_new_lbl(".Lmcpb_", al_cdr(LqR)),
                            Lb = al_car(LbR),
                            LbtR = xa_be_x64_new_lbl(".Lmcpt_", al_cdr(LbR)),
                            Lbt = al_car(LbtR),
                            LrepR = xa_be_x64_new_lbl(".Lmcpr_", al_cdr(LbtR)),
                            Lrep = al_car(LrepR),
                            LdnR = xa_be_x64_new_lbl(".Lmcdn_", al_cdr(LrepR)),
                            Ldn = al_car(LdnR),
                            _Th1_1 = al_cdr(LdnR),
                            _Th2_1 = xa_be_x64_emit_fixed_args_setup(Args, nil, Valtbl, LocMap, Vmap, Fr, DataMap, _Th1_1),
                            _Th3 = xa_be_x64_emit([28, 2, 2], _Th2_1),
                            _Th4 = xa_be_x64_emit([5, "le", Ldn], _Th3),
                            _Th5 = xa_be_x64_emit([1, 1, 2], _Th4),
                            _Th6 = xa_be_x64_emit([10, 1, 64], _Th5),
                            _Th7 = xa_be_x64_emit([5, "ae", Lrep], _Th6),
                            _Th8 = xa_be_x64_emit([35, 1, 3], _Th7),
                            _Th9 = xa_be_x64_emit([5, "e", Lbt], _Th8),
                            _Th10 = xa_be_x64_emit([0, Lq], _Th9),
                            _Th11 = xa_be_x64_emit([2, 11, 6, 0], _Th10),
                            _Th12 = xa_be_x64_emit([3, 7, 0, 11], _Th11),
                            _Th13 = xa_be_x64_emit([11, 6, 8], _Th12),
                            _Th14 = xa_be_x64_emit([11, 7, 8], _Th13),
                            _Th15 = xa_be_x64_emit([12, 1, 1], _Th14),
                            _Th16 = xa_be_x64_emit([5, "ne", Lq], _Th15),
                            _Th17 = xa_be_x64_emit([0, Lbt], _Th16),
                            _Th18 = xa_be_x64_emit([31, 2, 7], _Th17),
                            _Th19 = xa_be_x64_emit([5, "e", Ldn], _Th18),
                            _Th20 = xa_be_x64_emit([0, Lb], _Th19),
                            _Th21 = xa_be_x64_emit([38, 11, 6, 0], _Th20),
                            _Th22 = xa_be_x64_emit([39, 7, 0, 11], _Th21),
                            _Th23 = xa_be_x64_emit([11, 6, 1], _Th22),
                            _Th24 = xa_be_x64_emit([11, 7, 1], _Th23),
                            _Th25 = xa_be_x64_emit([12, 2, 1], _Th24),
                            _Th26 = xa_be_x64_emit([5, "ne", Lb], _Th25),
                            _Th27 = xa_be_x64_emit([7, Ldn], _Th26),
                            _Th28 = xa_be_x64_emit([0, Lrep], _Th27),
                            _Th29 = xa_be_x64_emit([35, 1, 3], _Th28),
                            _Th30 = xa_be_x64_emit([55], _Th29),
                            _Th31 = xa_be_x64_emit([31, 2, 7], _Th30),
                            _Th32 = xa_be_x64_emit([5, "e", Ldn], _Th31),
                            _Th33 = xa_be_x64_emit([1, 1, 2], _Th32),
                            _Th34 = xa_be_x64_emit([54], _Th33),
                            xa_be_x64_emit([0, Ldn], _Th34)
                        end
                    end;
                    false -> case (Opstr =:= "l.memset") of
                        true -> LqwR = xa_be_x64_new_lbl(".Lmsqw_", St),
                        Lqw = al_car(LqwR),
                        LtlR = xa_be_x64_new_lbl(".Lmstl_", al_cdr(LqwR)),
                        Ltl = al_car(LtlR),
                        LbR_1 = xa_be_x64_new_lbl(".Lmset_", al_cdr(LtlR)),
                        Lb_1 = al_car(LbR_1),
                        LrepR_1 = xa_be_x64_new_lbl(".Lmsr_", al_cdr(LbR_1)),
                        Lrep_1 = al_car(LrepR_1),
                        LdnR_1 = xa_be_x64_new_lbl(".Lmsdn_", al_cdr(LrepR_1)),
                        Ldn_1 = al_car(LdnR_1),
                        _Th1_2 = al_cdr(LdnR_1),
                        _Th2_2 = xa_be_x64_emit_fixed_args_setup(Args, nil, Valtbl, LocMap, Vmap, Fr, DataMap, _Th1_2),
                        _Th3_1 = xa_be_x64_emit([28, 2, 2], _Th2_2),
                        _Th4_1 = xa_be_x64_emit([5, "le", Ldn_1], _Th3_1),
                        _Th5_1 = xa_be_x64_emit([10, 2, 8], _Th4_1),
                        _Th6_1 = xa_be_x64_emit([5, "l", Ltl], _Th5_1),
                        _Th7_1 = xa_be_x64_emit([31, 6, 255], _Th6_1),
                        _Th8_1 = xa_be_x64_emit([4, 0, 72340172838076673], _Th7_1),
                        _Th9_1 = xa_be_x64_emit([37, 0, 6], _Th8_1),
                        _Th10_1 = xa_be_x64_emit([10, 2, 64], _Th9_1),
                        _Th11_1 = xa_be_x64_emit([5, "ae", Lrep_1], _Th10_1),
                        _Th12_1 = xa_be_x64_emit([0, Lqw], _Th11_1),
                        _Th13_1 = xa_be_x64_emit([3, 7, 0, 0], _Th12_1),
                        _Th14_1 = xa_be_x64_emit([11, 7, 8], _Th13_1),
                        _Th15_1 = xa_be_x64_emit([12, 2, 8], _Th14_1),
                        _Th16_1 = xa_be_x64_emit([10, 2, 8], _Th15_1),
                        _Th17_1 = xa_be_x64_emit([5, "ge", Lqw], _Th16_1),
                        _Th18_1 = xa_be_x64_emit([0, Ltl], _Th17_1),
                        _Th19_1 = xa_be_x64_emit([28, 2, 2], _Th18_1),
                        _Th20_1 = xa_be_x64_emit([5, "e", Ldn_1], _Th19_1),
                        _Th21_1 = xa_be_x64_emit([0, Lb_1], _Th20_1),
                        _Th22_1 = xa_be_x64_emit([39, 7, 0, 6], _Th21_1),
                        _Th23_1 = xa_be_x64_emit([11, 7, 1], _Th22_1),
                        _Th24_1 = xa_be_x64_emit([12, 2, 1], _Th23_1),
                        _Th25_1 = xa_be_x64_emit([5, "ne", Lb_1], _Th24_1),
                        _Th26_1 = xa_be_x64_emit([7, Ldn_1], _Th25_1),
                        _Th27_1 = xa_be_x64_emit([0, Lrep_1], _Th26_1),
                        _Th28_1 = xa_be_x64_emit([1, 1, 2], _Th27_1),
                        _Th29_1 = xa_be_x64_emit([35, 1, 3], _Th28_1),
                        _Th30_1 = xa_be_x64_emit([244], _Th29_1),
                        _Th31_1 = xa_be_x64_emit([31, 2, 7], _Th30_1),
                        _Th32_1 = xa_be_x64_emit([5, "e", Ldn_1], _Th31_1),
                        _Th33_1 = xa_be_x64_emit([1, 1, 2], _Th32_1),
                        _Th34_1 = xa_be_x64_emit([243], _Th33_1),
                        xa_be_x64_emit([0, Ldn_1], _Th34_1);
                        false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
                    end
                end
            end
        end
    end.

%% `l.x*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
xa_be_x64_lower_inst_op_lx(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, HasD0, D0, D0Ty, D0Xloc) ->
    case (Opstr =:= "l.xor") of
        true -> xa_be_x64_emit_alu_gpr(
            27,
            33,
            D0Xloc,
            al_nth(0, Args),
            al_nth(1, Args),
            al_str(D0Ty),
            LocMap,
            Vmap,
            Fr,
            DataMap,
            St
        );
        false -> case ((Opstr =:= "l.xchg") orelse (Opstr =:= "l.xadd")) of
            true -> HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
            Mty = case al_truthy(HasTy) of
                true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                false -> al_str(D0Ty)
            end,
            Rem = case al_truthy(HasTy) of
                true -> al_cdr(Args);
                false -> Args
            end,
            case ((Mty =:= "b1") orelse
                (Mty =:= "i8") orelse
                (Mty =:= "i16") orelse
                (Mty =:= "i32") orelse
                (Mty =:= "f32")) of
                true ->
                    xa_be_x64_emit_sub64_atomic(
                        case (Opstr =:= "l.xchg") of
                            true -> "xchg";
                            false -> "xadd"
                        end,
                        Mty,
                        Dsts,
                        Rem,
                        LocMap,
                        Vmap,
                        Fr,
                        DataMap,
                        St
                    );
                false ->
                    OpBase = al_nth(0, Rem),
                    OpOff = al_nth(1, Rem),
                    OpVal = al_nth(2, Rem),
                    Dg = xa_be_x64_op_gpr_id(D0Xloc),
                    T0 = case (Dg >= 0) of
                        true -> Dg;
                        false -> xa_be_x64_pick_gpr_temp(nil)
                    end,
                    Tmp0 = xa_be_x64_fr_tmp0(Fr),
                    LckOp = case (Opstr =:= "l.xchg") of
                        true -> 73;
                        false -> 72
                    end,
                    S0 = case (Dg < 0) of
                        true -> xa_be_x64_emit([3, 5, Tmp0, T0], St);
                        false -> St
                    end,
                    S1 = begin
                        _Th1 = S0,
                        _Th2 = xa_be_x64_emit_addr_add(11, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, _Th1),
                        _Th3 = xa_be_x64_load_op_gpr(OpVal, T0, LocMap, Vmap, Fr, nil, DataMap, _Th2),
                        _Th4 = xa_be_x64_emit([LckOp, 11, 0, T0], _Th3),
                        xa_be_x64_store_gpr(D0Xloc, T0, _Th4)
                    end,
                    case (Dg < 0) of
                        true -> xa_be_x64_emit([2, T0, 5, Tmp0], S1);
                        false -> S1
                    end
            end;
            false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
        end
    end.

%% `l.z*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
xa_be_x64_lower_inst_op_lz(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, HasD0, D0, D0Ty, D0Xloc) ->
    case (Opstr =:= "l.zext") of
        true ->
            HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
            SrcOp = case al_truthy(HasTy) of
                true -> al_nth(1, Args);
                false -> al_car(Args)
            end,
            Sty = al_str(xa_air_v_op_type(SrcOp, Valtbl)),
            RD = case (xa_be_x64_op_gpr_id(D0Xloc) >= 0) of
                true -> xa_be_x64_op_gpr_id(D0Xloc);
                false -> 11
            end,
            St1 = xa_be_x64_load_op_gpr(SrcOp, RD, LocMap, Vmap, Fr, nil, DataMap, St),
            _Th1 = case (not (Sty =:= "b1")) of
                true -> xa_be_x64_wrap_reg_width(RD, Sty, nil, St1);
                false -> case al_truthy(xa_air_opt_l_cmp_result_p(SrcOp, Valtbl)) of
                    true -> St1;
                    false -> xa_be_x64_emit([31, RD, 1], St1)
                end
            end,
            _Th2 = xa_be_x64_wrap_reg_width(RD, al_str(D0Ty), true, _Th1),
            xa_be_x64_store_gpr(D0Xloc, RD, _Th2);
        false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
    end.

%% `l.u*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
xa_be_x64_lower_inst_op_lu(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, HasD0, D0, D0Ty, D0Xloc) ->
    case (Opstr =:= "l.ult") of
        true -> xa_be_x64_emit_cmp_b1("b", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
        false -> case (Opstr =:= "l.ule") of
            true -> xa_be_x64_emit_cmp_b1("be", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
            false -> case (Opstr =:= "l.ugt") of
                true -> xa_be_x64_emit_cmp_b1("a", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
                false -> case (Opstr =:= "l.uge") of
                    true -> xa_be_x64_emit_cmp_b1("ae", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
                    false -> case ((Opstr =:= "l.udiv") orelse (Opstr =:= "l.urem")) of
                        true -> xa_be_x64_leaf_tag_div(
                            DataMap,
                            D0,
                            al_nth(0, Args),
                            al_nth(1, Args),
                            LocMap,
                            Vmap,
                            Fr,
                            St,
                            xa_be_x64_emit_divrem(
                                Opstr,
                                D0Ty,
                                D0Xloc,
                                al_nth(0, Args),
                                al_nth(1, Args),
                                xa_air_inst_attrs(Ins),
                                LocMap,
                                Vmap,
                                Fr,
                                DataMap,
                                St
                            )
                        );
                        false -> case (Opstr =:= "l.umulh") of
                            true -> xa_be_x64_emit_mul_wide(
                                63,
                                al_nth(0, Args),
                                al_nth(1, Args),
                                nil,
                                D0Xloc,
                                LocMap,
                                Vmap,
                                Fr,
                                DataMap,
                                St
                            );
                            false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
                        end
                    end
                end
            end
        end
    end.

%% Signed x86-64 idiv body with INT64_MIN/-1 guard (skipped only for i64 with a non-INT64_MIN normalized immediate).
xa_be_x64_emit_divrem_signed(RemP, Wty, DstXloc, OpA, St1) ->
    ResR = case al_truthy(RemP) of
        true -> 2;
        false -> 0
    end,
    NoMinOvf = ((Wty =:= "i64") andalso
        (xa_air_v_op_tag(OpA) =:= 'imm-i') andalso
        is_number(xa_air_v_op_arg1(OpA)) andalso
        (not is_float(xa_air_v_op_arg1(OpA))) andalso
        (not (xa_air_opt_kb_wrap(xa_air_v_op_arg1(OpA)) == -9223372036854775808))),
    St2 = case al_truthy(NoMinOvf) of
        true ->
            _Th1 = St1,
            _Th2 = xa_be_x64_emit([52], _Th1),
            _Th3 = xa_be_x64_emit([66, 11], _Th2),
            xa_be_x64_wrap_reg_width(ResR, Wty, true, _Th3);
        false ->
            L1 = xa_be_x64_new_lbl(".Ldivok_", St1),
            Lok = al_car(L1),
            L2 = xa_be_x64_new_lbl(".Ldivdn_", al_cdr(L1)),
            Ldn = al_car(L2),
            _Th1_1 = al_cdr(L2),
            _Th2_1 = xa_be_x64_emit([10, 11, -1], _Th1_1),
            _Th3_1 = xa_be_x64_emit([5, "ne", Lok], _Th2_1),
            _Th4 = xa_be_x64_emit([4, 2, -9223372036854775808], _Th3_1),
            _Th5 = xa_be_x64_emit([22, 0, 2], _Th4),
            _Th6 = xa_be_x64_emit([5, "ne", Lok], _Th5),
            _Th7 = xa_be_x64_emit(
                [
                    4,
                    ResR,
                    case al_truthy(RemP) of
                        true -> 0;
                        false -> -9223372036854775808
                    end
                ],
                _Th6
            ),
            _Th8 = xa_be_x64_emit([7, Ldn], _Th7),
            _Th9 = xa_be_x64_emit([0, Lok], _Th8),
            _Th10 = xa_be_x64_emit([52], _Th9),
            _Th11 = xa_be_x64_emit([66, 11], _Th10),
            _Th12 = xa_be_x64_emit([0, Ldn], _Th11),
            xa_be_x64_wrap_reg_width(ResR, Wty, true, _Th12)
    end,
    xa_be_x64_store_gpr(DstXloc, ResR, St2).

%% `l.p*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
xa_be_x64_lower_inst_op_lp(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, HasD0, D0, D0Ty, D0Xloc) ->
    case (Opstr =:= "l.ptr.add") of
        true -> xa_be_x64_emit_alu_gpr(
            23,
            11,
            D0Xloc,
            al_nth(0, Args),
            al_nth(1, Args),
            "i64",
            LocMap,
            Vmap,
            Fr,
            DataMap,
            St
        );
        false -> case (Opstr =:= "l.ptr.to.i64") of
            true -> xa_be_x64_move_op_to_xloc(D0Xloc, al_car(Args), LocMap, Vmap, Fr, nil, DataMap, St);
            false -> case (Opstr =:= "l.popcnt") of
                true -> RD = case (xa_be_x64_op_gpr_id(D0Xloc) >= 0) of
                    true -> xa_be_x64_op_gpr_id(D0Xloc);
                    false -> 11
                end,
                Dty = al_str(D0Ty),
                OpA = al_car(Args),
                Ag = case (al_truthy(xa_be_x64_w64_p(Dty)) andalso (xa_air_v_op_tag(OpA) =:= var)) of
                    true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr));
                    false -> -1
                end,
                case (Ag >= 0) of
                    true ->
                        _Th1 = St,
                        _Th2 = xa_be_x64_emit([69, RD, Ag], _Th1),
                        xa_be_x64_store_gpr(D0Xloc, RD, _Th2);
                    false ->
                        S0 = xa_be_x64_load_op_gpr(OpA, 11, LocMap, Vmap, Fr, nil, DataMap, St),
                        S1 = case (Dty =:= "i8") of
                            true -> xa_be_x64_emit([31, 11, 255], S0);
                            false -> case (Dty =:= "i16") of
                                true -> xa_be_x64_emit([31, 11, 65535], S0);
                                false -> case (Dty =:= "i32") of
                                    true -> xa_be_x64_emit([56, 11, 11], S0);
                                    false -> S0
                                end
                            end
                        end,
                        _Th1_1 = S1,
                        _Th2_1 = xa_be_x64_emit([69, RD, 11], _Th1_1),
                        xa_be_x64_store_gpr(D0Xloc, RD, _Th2_1)
                end;
                false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
            end
        end
    end.

%% `l.n*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
xa_be_x64_lower_inst_op_ln(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, HasD0, D0, D0Ty, D0Xloc) ->
    case (Opstr =:= "l.ne") of
        true -> xa_be_x64_emit_cmp_b1("ne", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
        false -> case (Opstr =:= "l.not") of
            true -> RD = case (xa_be_x64_op_gpr_id(D0Xloc) >= 0) of
                true -> xa_be_x64_op_gpr_id(D0Xloc);
                false -> 11
            end,
            _Th1 = St,
            _Th2 = xa_be_x64_load_op_gpr(al_car(Args), RD, LocMap, Vmap, Fr, nil, DataMap, _Th1),
            _Th3 = xa_be_x64_emit([62, RD], _Th2),
            _Th4 = xa_be_x64_wrap_reg_width(RD, al_str(D0Ty), true, _Th3),
            xa_be_x64_store_gpr(D0Xloc, RD, _Th4);
            false -> case (Opstr =:= "l.neg") of
                true -> RD_1 = case (xa_be_x64_op_gpr_id(D0Xloc) >= 0) of
                    true -> xa_be_x64_op_gpr_id(D0Xloc);
                    false -> 11
                end,
                _Th1_1 = St,
                _Th2_1 = xa_be_x64_load_op_gpr(al_car(Args), RD_1, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                _Th3_1 = xa_be_x64_emit([61, RD_1], _Th2_1),
                _Th4_1 = xa_be_x64_wrap_reg_width(RD_1, al_str(D0Ty), true, _Th3_1),
                xa_be_x64_store_gpr(D0Xloc, RD_1, _Th4_1);
                false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
            end
        end
    end.

%% `l.t*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
xa_be_x64_lower_inst_op_lt(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, HasD0, D0, D0Ty, D0Xloc) ->
    case (Opstr =:= "l.tag") of
        true -> OpA = al_nth(0, Args),
        Tg = xa_air_v_op_arg1(al_nth(1, Args)),
        Dg = xa_be_x64_op_gpr_id(D0Xloc),
        RD = case (Dg >= 0) of
            true -> Dg;
            false -> 11
        end,
        Ag = case (xa_air_v_op_tag(OpA) =:= var) of
            true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr));
            false -> -1
        end,
        case (Tg =:= 0) of
            true -> xa_be_x64_move_op_to_xloc(D0Xloc, OpA, LocMap, Vmap, Fr, nil, DataMap, St);
            false -> case ((Ag >= 0) andalso (not (RD =:= Ag)) andalso al_truthy(xa_be_x64_i32_fits(Tg))) of
                true -> _Th1 = St,
                _Th2 = xa_be_x64_emit([14, RD, Ag, Tg], _Th1),
                xa_be_x64_store_gpr(D0Xloc, RD, _Th2);
                false -> _Th1_1 = St,
                _Th2_1 = xa_be_x64_load_op_gpr(OpA, RD, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                _Th3 = xa_be_x64_emit([11, RD, Tg], _Th2_1),
                xa_be_x64_store_gpr(D0Xloc, RD, _Th3)
            end
        end;
        false -> case (Opstr =:= "l.tc.load") of
            true -> xa_be_x64_emit_tc_load(D0Xloc, Args, D0Ty, LocMap, Vmap, Fr, DataMap, St);
            false -> case (Opstr =:= "l.tc.store") of
                true -> xa_be_x64_emit_tc_store(Args, LocMap, Vmap, Fr, DataMap, St);
                false -> case (Opstr =:= "l.trunc") of
                    true -> HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                    SrcOp = case al_truthy(HasTy) of
                        true -> al_nth(1, Args);
                        false -> al_car(Args)
                    end,
                    RD_1 = case (xa_be_x64_op_gpr_id(D0Xloc) >= 0) of
                        true -> xa_be_x64_op_gpr_id(D0Xloc);
                        false -> 11
                    end,
                    case (xa_air_v_op_tag(SrcOp) =:= 'imm-i') of
                        true ->
                            _Th1_2 = St,
                            _Th2_2 = xa_be_x64_emit([4, RD_1, xa_be_x64_fold_trunc_imm(xa_air_v_op_arg1(SrcOp), al_str(D0Ty))], _Th1_2),
                            xa_be_x64_store_gpr(D0Xloc, RD_1, _Th2_2);
                        false ->
                            _Th1_3 = St,
                            _Th2_3 = xa_be_x64_load_op_gpr(SrcOp, RD_1, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                            _Th3_1 = xa_be_x64_wrap_reg_width(RD_1, al_str(D0Ty), true, _Th2_3),
                            xa_be_x64_store_gpr(D0Xloc, RD_1, _Th3_1)
                    end;
                    false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
                end
            end
        end
    end.

%% `l.s*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
xa_be_x64_lower_inst_op_ls(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, HasD0, D0, D0Ty, D0Xloc) ->
    case ((Opstr =:= "l.store") orelse (Opstr =:= "l.store.vol")) of
        true -> xa_be_x64_emit_store(Args, nil, LocMap, Vmap, Fr, DataMap, St);
        false -> case (Opstr =:= "l.sub") of
            true -> xa_be_x64_emit_alu_gpr(
                24,
                12,
                D0Xloc,
                al_nth(0, Args),
                al_nth(1, Args),
                al_str(D0Ty),
                LocMap,
                Vmap,
                Fr,
                DataMap,
                St
            );
            false -> case (Opstr =:= "l.shl") of
                true -> xa_be_x64_emit_shift(
                    34,
                    57,
                    "shl",
                    al_str(D0Ty),
                    D0Xloc,
                    al_nth(0, Args),
                    al_nth(1, Args),
                    LocMap,
                    Vmap,
                    Fr,
                    DataMap,
                    St
                );
                false -> case (Opstr =:= "l.shr") of
                    true -> xa_be_x64_emit_shift(
                        35,
                        58,
                        "shr",
                        al_str(D0Ty),
                        D0Xloc,
                        al_nth(0, Args),
                        al_nth(1, Args),
                        LocMap,
                        Vmap,
                        Fr,
                        DataMap,
                        St
                    );
                    false -> case (Opstr =:= "l.sar") of
                        true -> xa_be_x64_emit_shift(
                            36,
                            67,
                            "sar",
                            al_str(D0Ty),
                            D0Xloc,
                            al_nth(0, Args),
                            al_nth(1, Args),
                            LocMap,
                            Vmap,
                            Fr,
                            DataMap,
                            St
                        );
                        false -> case (Opstr =:= "l.storex") of
                            true -> xa_be_x64_emit_storex(Args, Valtbl, LocMap, Vmap, Fr, DataMap, St);
                            false -> case (Opstr =:= "l.store.wb") of
                                true -> xa_be_x64_emit_store_wb(Args, LocMap, Vmap, Fr, DataMap, St);
                                false -> case (Opstr =:= "l.select") of
                                    true -> xa_be_x64_emit_select(
                                        D0Xloc,
                                        al_nth(0, Args),
                                        al_nth(1, Args),
                                        al_nth(2, Args),
                                        LocMap,
                                        Vmap,
                                        Fr,
                                        DataMap,
                                        St
                                    );
                                    false -> case (Opstr =:= "l.sym.addr") of
                                        true -> Lbl = al_str(xa_air_v_op_arg1(al_nth(0, Args))),
                                        Dg = xa_be_x64_op_gpr_id(D0Xloc),
                                        RD = case (Dg >= 0) of
                                            true -> Dg;
                                            false -> 11
                                        end,
                                        _Th1 = St,
                                        _Th2 = xa_be_x64_emit([15, RD, Lbl], _Th1),
                                        xa_be_x64_store_gpr(D0Xloc, RD, _Th2);
                                        false -> case (Opstr =:= "l.sext") of
                                            true -> HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                            SrcOp = case al_truthy(HasTy) of
                                                true -> al_nth(1, Args);
                                                false -> al_car(Args)
                                            end,
                                            Sty = al_str(xa_air_v_op_type(SrcOp, Valtbl)),
                                            W = case (Sty =:= "i8") of
                                                true -> 8;
                                                false -> case (Sty =:= "i16") of
                                                    true -> 16;
                                                    false -> case (Sty =:= "i32") of
                                                        true -> 32;
                                                        false -> 0
                                                    end
                                                end
                                            end,
                                            Dg_1 = xa_be_x64_op_gpr_id(D0Xloc),
                                            RD_1 = case (Dg_1 >= 0) of
                                                true -> Dg_1;
                                                false -> 11
                                            end,
                                            Sg = case (xa_air_v_op_tag(SrcOp) =:= var) of
                                                true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(SrcOp), LocMap, Vmap, Fr));
                                                false -> -1
                                            end,
                                            case (W > 0) of
                                                true ->
                                                    case (Sg >= 0) of
                                                        true ->
                                                            _Th1_1 = St,
                                                            _Th2_1 = xa_be_x64_emit([145, W, RD_1, Sg], _Th1_1),
                                                            xa_be_x64_store_gpr(D0Xloc, RD_1, _Th2_1);
                                                        false ->
                                                            _Th1_2 = St,
                                                            _Th2_2 = xa_be_x64_load_op_gpr(SrcOp, RD_1, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                                                            _Th3 = xa_be_x64_emit([145, W, RD_1, RD_1], _Th2_2),
                                                            xa_be_x64_store_gpr(D0Xloc, RD_1, _Th3)
                                                    end;
                                                false -> xa_be_x64_move_op_to_xloc(D0Xloc, SrcOp, LocMap, Vmap, Fr, nil, DataMap, St)
                                            end;
                                            false -> case ((Opstr =:= "l.sub.ovf") orelse (Opstr =:= "l.sub.c")) of
                                                true -> D1Xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_nth(1, Dsts)), LocMap, Vmap, Fr),
                                                xa_be_x64_emit_alu_ovf(
                                                    24,
                                                    case (Opstr =:= "l.sub.c") of
                                                        true -> "b";
                                                        false -> "o"
                                                    end,
                                                    D0Xloc,
                                                    D1Xloc,
                                                    al_nth(0, Args),
                                                    al_nth(1, Args),
                                                    LocMap,
                                                    Vmap,
                                                    Fr,
                                                    DataMap,
                                                    St
                                                );
                                                false -> case ((Opstr =:= "l.sdiv") orelse (Opstr =:= "l.srem")) of
                                                    true -> xa_be_x64_leaf_tag_div(
                                                        DataMap,
                                                        D0,
                                                        al_nth(0, Args),
                                                        al_nth(1, Args),
                                                        LocMap,
                                                        Vmap,
                                                        Fr,
                                                        St,
                                                        xa_be_x64_emit_divrem(
                                                            Opstr,
                                                            D0Ty,
                                                            D0Xloc,
                                                            al_nth(0, Args),
                                                            al_nth(1, Args),
                                                            xa_air_inst_attrs(Ins),
                                                            LocMap,
                                                            Vmap,
                                                            Fr,
                                                            DataMap,
                                                            St
                                                        )
                                                    );
                                                    false -> case ((Opstr =:= "l.store.rel") orelse (Opstr =:= "l.store.sc")) of
                                                        true -> HasTy_1 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                                        Mty = case al_truthy(HasTy_1) of
                                                            true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                                                            false -> "i64"
                                                        end,
                                                        Rem = case al_truthy(HasTy_1) of
                                                            true -> al_cdr(Args);
                                                            false -> Args
                                                        end,
                                                        case (Mty =:= "i16") of
                                                            true -> xa_be_x64_emit_sub64_atomic("store", "i16", nil, Rem, LocMap, Vmap, Fr, DataMap, St);
                                                            false -> xa_be_x64_emit_store(Args, (Opstr =:= "l.store.sc"), LocMap, Vmap, Fr, DataMap, St)
                                                        end;
                                                        false -> case (Opstr =:= "l.sys") of
                                                            true -> SysRegs = ["rax", "rdi", "rsi", "rdx", "r10", "r8", "r9"],
                                                            A0 = al_car(Args),
                                                            SysArgs = case (xa_air_v_op_tag(A0) =:= 'imm-sym') of
                                                                true ->
                                                                    Sname = string:lowercase(xa_air_v_op_arg1(A0)),
                                                                    Snum = xa_be_x64_sys_num(Sname),
                                                                    case (Snum =:= nil orelse Snum =:= []) of
                                                                        true -> error(("Unknown Linux x86-64 syscall name in l.sys: " ++ Sname));
                                                                        false -> al_cons(['imm-i', Snum], al_cdr(Args))
                                                                    end;
                                                                false -> Args
                                                            end,
                                                            Sp = xa_be_x64_mv_reg_pairs_typed(SysArgs, SysRegs, nil, LocMap, Vmap, nil, nil),
                                                            Movs = case al_null(al_car(Sp)) of
                                                                true -> nil;
                                                                false -> xa_air_ra_resolve_parcopy(al_car(Sp), "r11")
                                                            end,
                                                            _Th1_3 = case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
                                                                true -> error(("Syscall parcopy error: " ++ al_nth(1, Movs)));
                                                                false -> xa_be_x64_emit_parcopy_movs(Movs, Fr, St)
                                                            end,
                                                            _Th2_3 = xa_be_x64_load_imm_typed_args(al_cdr(Sp), LocMap, Vmap, Fr, DataMap, _Th1_3),
                                                            _Th3_1 = xa_be_x64_emit([53], _Th2_3),
                                                            xa_be_x64_store_gpr(D0Xloc, 0, _Th3_1);
                                                            false -> case (Opstr =:= "l.spin-hint") of
                                                                true -> xa_be_x64_emit([75], St);
                                                                false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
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

%% `l.a*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
xa_be_x64_lower_inst_op_la(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, HasD0, D0, D0Ty, D0Xloc) ->
    case (Opstr =:= "l.add") of
        true -> xa_be_x64_emit_alu_gpr(
            23,
            11,
            D0Xloc,
            al_nth(0, Args),
            al_nth(1, Args),
            al_str(D0Ty),
            LocMap,
            Vmap,
            Fr,
            DataMap,
            St
        );
        false -> case (Opstr =:= "l.and") of
            true -> xa_be_x64_emit_alu_gpr(
                26,
                31,
                D0Xloc,
                al_nth(0, Args),
                al_nth(1, Args),
                al_str(D0Ty),
                LocMap,
                Vmap,
                Fr,
                DataMap,
                St
            );
            false -> case (Opstr =:= "l.alloc") of
                true -> xa_be_x64_emit_alloc(
                    D0Xloc,
                    Args,
                    xa_air_inst_attrs(Ins),
                    nil,
                    Valtbl,
                    LocMap,
                    Vmap,
                    Fr,
                    DataMap,
                    xa_be_x64_csp_saves(Ctx, Ipos),
                    St
                );
                false -> case (Opstr =:= "l.addr") of
                    true -> RD = case (xa_be_x64_op_gpr_id(D0Xloc) >= 0) of
                        true -> xa_be_x64_op_gpr_id(D0Xloc);
                        false -> 11
                    end,
                    _Th1 = St,
                    _Th2 = xa_be_x64_load_op_gpr(al_nth(0, Args), RD, LocMap, Vmap, Fr, nil, DataMap, _Th1),
                    _Th3 = xa_be_x64_emit([31, RD, -8], _Th2),
                    xa_be_x64_store_gpr(D0Xloc, RD, _Th3);
                    false -> case ((Opstr =:= "l.add.ovf") orelse (Opstr =:= "l.add.c")) of
                        true -> D1Xloc = xa_be_x64_vreg_loc(xa_air_v_dst_name(al_nth(1, Dsts)), LocMap, Vmap, Fr),
                        xa_be_x64_emit_alu_ovf(
                            23,
                            case (Opstr =:= "l.add.c") of
                                true -> "b";
                                false -> "o"
                            end,
                            D0Xloc,
                            D1Xloc,
                            al_nth(0, Args),
                            al_nth(1, Args),
                            LocMap,
                            Vmap,
                            Fr,
                            DataMap,
                            St
                        );
                        false -> case (Opstr =:= "l.alloc.fill") of
                            true -> xa_be_x64_emit_alloc(
                                D0Xloc,
                                Args,
                                xa_air_inst_attrs(Ins),
                                true,
                                Valtbl,
                                LocMap,
                                Vmap,
                                Fr,
                                DataMap,
                                nil,
                                St
                            );
                            false -> case (Opstr =:= "l.alloca") of
                                true -> Dname = al_str(xa_air_v_dst_name(D0)),
                                Aoff = maps:get(Dname, xa_be_x64_fr_alloca_map(Fr), nil),
                                case (Aoff =:= nil orelse Aoff =:= []) of
                                    true -> error(("Missing alloca frame slot for: " ++ Dname));
                                    false ->
                                        EffOff = (xa_be_x64_fr_alloca_base(Fr) + Aoff),
                                        Dg = xa_be_x64_op_gpr_id(D0Xloc),
                                        RD_1 = case (Dg >= 0) of
                                            true -> Dg;
                                            false -> 11
                                        end,
                                        St1 = case al_truthy(xa_be_x64_i32_fits(EffOff)) of
                                            true -> xa_be_x64_emit([14, RD_1, 5, EffOff], St);
                                            false ->
                                                _Th1_1 = St,
                                                _Th2_1 = xa_be_x64_emit([4, RD_1, EffOff], _Th1_1),
                                                xa_be_x64_emit([23, RD_1, 5], _Th2_1)
                                        end,
                                        xa_be_x64_store_gpr(D0Xloc, RD_1, St1)
                                end;
                                false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
                            end
                        end
                    end
                end
            end
        end
    end.

%% `l.l*` dispatch arm extracted from `xa-be-x64-lower-inst-op` so each sub-helper fits the 150-LOC fn cap.
xa_be_x64_lower_inst_op_ll(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, HasD0, D0, D0Ty, D0Xloc) ->
    case ((Opstr =:= "l.load") orelse (Opstr =:= "l.load.imm")) of
        true -> xa_be_x64_emit_load(D0Xloc, Args, D0Ty, nil, LocMap, Vmap, Fr, DataMap, St);
        false -> case (Opstr =:= "l.loadx") of
            true -> xa_be_x64_emit_loadx(D0Xloc, Args, D0Ty, LocMap, Vmap, Fr, DataMap, St);
            false -> case (Opstr =:= "l.lt") of
                true -> xa_be_x64_emit_cmp_b1("l", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
                false -> case (Opstr =:= "l.le") of
                    true -> xa_be_x64_emit_cmp_b1("le", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
                    false -> case ((Opstr =:= "l.load.vol") orelse (Opstr =:= "l.load.acq") orelse (Opstr =:= "l.load.sc")) of
                        true -> xa_be_x64_emit_load(
                            D0Xloc,
                            Args,
                            D0Ty,
                            ((Opstr =:= "l.load.acq") orelse (Opstr =:= "l.load.sc")),
                            LocMap,
                            Vmap,
                            Fr,
                            DataMap,
                            St
                        );
                        false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
                    end
                end
            end
        end
    end.

%% `v` dispatch arm extracted from `xa-be-x64-lower-inst-op` to keep the main dispatcher under the 150-LOC fn cap.
xa_be_x64_lower_inst_op_v(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, HasD0, D0, D0Ty, D0Xloc) ->
    Fast = xa_be_x64_emit_v_fast(Opstr, Args, D0Xloc, D0Ty, Valtbl, LocMap, Vmap, Fr, St),
    case (not (Fast =:= nil orelse Fast =:= [])) of
        true -> Fast;
        false -> case ((Opstr =:= "v.pack") andalso al_truthy(xa_be_x64_wide_ty_p(D0Ty))) of
            true -> Rem = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')) of
                true -> al_cdr(Args);
                false -> Args
            end,
            Dx = xa_be_x64_op_xmm_id(D0Xloc),
            Ax = case (is_list(Rem) andalso Rem =/= []) of
                true -> xa_be_x64_v_op_xid(al_nth(0, Rem), LocMap, Vmap, Fr);
                false -> -1
            end,
            Bx = case ((is_list(Rem) andalso Rem =/= []) andalso al_pairp(al_cdr(Rem))) of
                true -> xa_be_x64_v_op_xid(al_nth(1, Rem), LocMap, Vmap, Fr);
                false -> -1
            end,
            case ((Dx >= 0) andalso (Ax >= 0) andalso (Bx >= 0)) of
                true -> xa_be_x64_emit([257, Dx, Ax, Bx, 1], St);
                false -> error(("x64 SIMD: 256-bit v.pack requires register-resident vectors: dst " ++ format_sexp(D0Xloc)))
            end;
            false -> case ((Opstr =:= "v.extract") andalso
                al_truthy(xa_be_x64_v_wide_inst_p(Opstr, Args, D0Ty, Valtbl)) andalso
                (is_list(D0Ty) andalso D0Ty =/= []) andalso
                (al_car(D0Ty) =:= vec) andalso
                (xa_be_x64_v_bytes(D0Ty) =:= 16) andalso
                al_truthy(begin
                    Rem_1 = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')) of
                        true -> al_cdr(Args);
                        false -> Args
                    end,
                    Sx = case (is_list(Rem_1) andalso Rem_1 =/= []) of
                        true -> xa_be_x64_v_op_xid(al_nth(0, Rem_1), LocMap, Vmap, Fr);
                        false -> -1
                    end,
                    K = case ((is_list(Rem_1) andalso Rem_1 =/= []) andalso al_pairp(al_cdr(Rem_1))) of
                        true -> xa_air_v_op_arg1(al_nth(1, Rem_1));
                        false -> -1
                    end,
                    ((Sx >= 0) andalso ((K =:= 0) orelse (K =:= 1)))
                end)) of
                true -> Rem_2 = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')) of
                    true -> al_cdr(Args);
                    false -> Args
                end,
                Sx_1 = xa_be_x64_v_op_xid(al_nth(0, Rem_2), LocMap, Vmap, Fr),
                K_1 = xa_air_v_op_arg1(al_nth(1, Rem_2)),
                case (K_1 =:= 0) of
                    true -> xa_be_x64_store_xmm(D0Xloc, Sx_1, Fr, St);
                    false ->
                        Tx = xa_be_x64_pick_xmm_temp(Fr, [Sx_1]),
                        Tmp0 = xa_be_x64_fr_tmp0(Fr),
                        _Th1 = St,
                        _Th2 = xa_be_x64_emit_xmm_tmp_save(Fr, 5, Tmp0, Tx, _Th1),
                        _Th3 = xa_be_x64_emit([112, Tx, Sx_1, 1], _Th2),
                        _Th4 = xa_be_x64_store_xmm(D0Xloc, Tx, Fr, _Th3),
                        xa_be_x64_emit_xmm_tmp_rest(Fr, Tx, 5, Tmp0, _Th4)
                end;
                false -> case al_truthy(xa_be_x64_v_wide_inst_p(Opstr, Args, D0Ty, Valtbl)) of
                    true -> error(("x64 SIMD: 256-bit " ++ (Opstr ++ (" has no lowering for these operands (it needs register-resident vectors and a supported op and lane type): dst " ++ (format_sexp(D0Xloc) ++ (" args " ++ format_sexp(Args)))))));
                    false -> case (Opstr =:= "v.load") of
                        true -> HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                        Rem_3 = case al_truthy(HasTy) of
                            true -> al_cdr(Args);
                            false -> Args
                        end,
                        xa_be_x64_emit_v_load(D0Xloc, D0Ty, Rem_3, LocMap, Vmap, Fr, DataMap, St);
                        false -> case (Opstr =:= "v.store") of
                            true -> HasTy_1 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                            Rem_4 = case al_truthy(HasTy_1) of
                                true -> al_cdr(Args);
                                false -> Args
                            end,
                            Vty = case al_truthy(HasTy_1) of
                                true -> xa_air_v_op_arg1(al_car(Args));
                                false -> xa_air_v_op_type(al_nth(2, Rem_4), Valtbl)
                            end,
                            xa_be_x64_emit_v_store(Vty, Rem_4, LocMap, Vmap, Fr, DataMap, St);
                            false -> case ((Opstr =:= "v.add") orelse
                                (Opstr =:= "v.sub") orelse
                                (Opstr =:= "v.mul") orelse
                                (Opstr =:= "v.min") orelse
                                (Opstr =:= "v.max") orelse
                                (Opstr =:= "v.cmpeq") orelse
                                (Opstr =:= "v.cmpgt") orelse
                                (Opstr =:= "v.div")) of
                                true -> xa_be_x64_emit_v_binop(Opstr, D0Xloc, Args, Valtbl, LocMap, Vmap, Fr, DataMap, St);
                                false -> case (Opstr =:= "v.sqrt") of
                                    true -> xa_be_x64_emit_v_sqrt_mem(D0Xloc, al_car(Args), LocMap, Vmap, Fr, DataMap, St);
                                    false -> case (Opstr =:= "v.sdot") of
                                        true -> xa_be_x64_emit_vsdot(D0Xloc, Args, Valtbl, LocMap, Vmap, Fr, DataMap, St);
                                        false -> case ((Opstr =:= "v.f16.widen") orelse (Opstr =:= "v.f16.narrow")) of
                                            true -> xa_be_x64_emit_f16(Ins, D0Xloc, LocMap, Vmap, Fr, DataMap, St);
                                            false -> case (Opstr =:= "v.fma") of
                                                true -> xa_be_x64_emit_v_fma(Ins, D0Xloc, Args, Valtbl, LocMap, Vmap, Fr, DataMap, St);
                                                false -> case (Opstr =:= "v.movemask") of
                                                    true -> HasTy_2 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                                    SrcOp = case al_truthy(HasTy_2) of
                                                        true -> al_nth(1, Args);
                                                        false -> al_car(Args)
                                                    end,
                                                    xa_be_x64_emit_v_movemask(D0Xloc, SrcOp, Valtbl, LocMap, Vmap, Fr, DataMap, St);
                                                    false -> case ((Opstr =:= "v.pack") orelse (Opstr =:= "v.packh")) of
                                                        true -> Rem_5 = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')) of
                                                            true -> al_cdr(Args);
                                                            false -> Args
                                                        end,
                                                        xa_be_x64_emit_xmm_binop_ex(
                                                            case (Opstr =:= "v.packh") of
                                                                true -> 102;
                                                                false -> 101
                                                            end,
                                                            D0Xloc,
                                                            al_nth(0, Rem_5),
                                                            al_nth(1, Rem_5),
                                                            LocMap,
                                                            Vmap,
                                                            Fr,
                                                            DataMap,
                                                            St,
                                                            "f64",
                                                            nil,
                                                            true
                                                        );
                                                        false -> case (Opstr =:= "v.broadcast") of
                                                            true -> HasTy_3 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                                            SrcOp_1 = case al_truthy(HasTy_3) of
                                                                true -> al_nth(1, Args);
                                                                false -> al_car(Args)
                                                            end,
                                                            xa_be_x64_emit_v_broadcast(D0Xloc, D0Ty, SrcOp_1, LocMap, Vmap, Fr, DataMap, St);
                                                            false -> case (Opstr =:= "v.reduce") of
                                                                true -> xa_be_x64_emit_v_reduce(D0Xloc, Args, Valtbl, LocMap, Vmap, Fr, DataMap, St);
                                                                false -> case ((Opstr =:= "v.or") orelse (Opstr =:= "v.and") orelse (Opstr =:= "v.xor")) of
                                                                    true -> xa_be_x64_emit_xmm_binop_ex(
                                                                        case (Opstr =:= "v.or") of
                                                                            true -> 83;
                                                                            false -> case (Opstr =:= "v.and") of
                                                                                true -> 195;
                                                                                false -> 168
                                                                            end
                                                                        end,
                                                                        D0Xloc,
                                                                        al_nth(0, Args),
                                                                        al_nth(1, Args),
                                                                        LocMap,
                                                                        Vmap,
                                                                        Fr,
                                                                        DataMap,
                                                                        St,
                                                                        "i64",
                                                                        nil,
                                                                        true
                                                                    );
                                                                    false -> case (Opstr =:= "v.widen") of
                                                                        true -> HasTy_4 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                                                        SrcOp_2 = case al_truthy(HasTy_4) of
                                                                            true -> al_nth(1, Args);
                                                                            false -> al_car(Args)
                                                                        end,
                                                                        xa_be_x64_emit_v_widen_mem(SrcOp_2, D0Xloc, D0Ty, LocMap, Vmap, Fr, DataMap, St);
                                                                        false -> case (Opstr =:= "v.extract") of
                                                                            true -> HasTy_5 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                                                            Rem_6 = case al_truthy(HasTy_5) of
                                                                                true -> al_cdr(Args);
                                                                                false -> Args
                                                                            end,
                                                                            SrcOp_3 = al_nth(0, Rem_6),
                                                                            K_2 = xa_air_v_op_arg1(al_nth(1, Rem_6)),
                                                                            SXloc = case (xa_air_v_op_tag(SrcOp_3) =:= var) of
                                                                                true -> xa_be_x64_vreg_loc(xa_air_v_op_arg1(SrcOp_3), LocMap, Vmap, Fr);
                                                                                false -> nil
                                                                            end,
                                                                            Sx_2 = case (SXloc =:= nil orelse SXloc =:= []) of
                                                                                true -> -1;
                                                                                false -> xa_be_x64_op_xmm_id(SXloc)
                                                                            end,
                                                                            Dx_1 = xa_be_x64_op_xmm_id(D0Xloc),
                                                                            F64P = ((al_str(D0Ty) =:= "f64") andalso ((K_2 =:= 0) orelse (K_2 =:= 1))),
                                                                            case (al_truthy(F64P) andalso (K_2 =:= 0) andalso (Sx_2 >= 0)) of
                                                                                true -> xa_be_x64_store_xmm(D0Xloc, Sx_2, Fr, St);
                                                                                false -> case (al_truthy(F64P) andalso
                                                                                    (is_list(SXloc) andalso SXloc =/= []) andalso
                                                                                    ((al_car(SXloc) =:= mem) orelse (al_car(SXloc) =:= 'mem-simd')) andalso
                                                                                    is_number(al_cdr(SXloc)) andalso
                                                                                    (Dx_1 >= 0)) of
                                                                                    true -> xa_be_x64_emit([95, Dx_1, 5, al_wrap((al_cdr(SXloc) + al_wrap((K_2 * 8))))], St);
                                                                                    false -> case (al_truthy(F64P) andalso
                                                                                        (is_list(SXloc) andalso SXloc =/= []) andalso
                                                                                        ((al_car(SXloc) =:= mem) orelse (al_car(SXloc) =:= 'mem-simd')) andalso
                                                                                        is_number(al_cdr(SXloc)) andalso
                                                                                        al_truthy(xa_be_x64_xmm_free_p(Fr, 15))) of
                                                                                        true -> _Th1_1 = St,
                                                                                        _Th2_1 = xa_be_x64_emit([95, 15, 5, al_wrap((al_cdr(SXloc) + al_wrap((K_2 * 8))))], _Th1_1),
                                                                                        xa_be_x64_store_xmm(D0Xloc, 15, Fr, _Th2_1);
                                                                                        false -> case (al_truthy(F64P) andalso
                                                                                            (K_2 =:= 1) andalso
                                                                                            (Sx_2 >= 0) andalso
                                                                                            (Dx_1 < 0) andalso
                                                                                            al_truthy(xa_be_x64_xmm_free_p(Fr, 15))) of
                                                                                            true -> _Th1_2 = St,
                                                                                            _Th2_2 = xa_be_x64_emit([152, 15, Sx_2], _Th1_2),
                                                                                            _Th3_1 = xa_be_x64_emit([102, 15, 15], _Th2_2),
                                                                                            xa_be_x64_store_xmm(D0Xloc, 15, Fr, _Th3_1);
                                                                                            false -> xa_be_x64_emit_v_extract_mem(SrcOp_3, K_2, D0Xloc, D0Ty, Valtbl, LocMap, Vmap, Fr, DataMap, St)
                                                                                        end
                                                                                    end
                                                                                end
                                                                            end;
                                                                            false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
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

%% `h` dispatch arm extracted from `xa-be-x64-lower-inst-op` to keep the main dispatcher under the 150-LOC fn cap.
xa_be_x64_lower_inst_op_h(Ins, Ipos, AirFn, Ctx, St, Opstr, C0, C2, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, HasD0, D0, D0Ty, D0Xloc) ->
    case (Opstr =:= "h.const") of
        true -> xa_be_x64_store_const_xloc(D0Xloc, al_car(Args), true, DataMap, St);
        false -> case (Opstr =:= "h.refine") of
            true -> xa_be_x64_move_op_to_xloc(D0Xloc, al_car(Args), LocMap, Vmap, Fr, nil, DataMap, St);
            false -> case (Opstr =:= "h.clo.new") of
                true -> xa_be_x64_emit_clo_new(D0Xloc, Args, al_at(Ctx, 0), LocMap, Vmap, Fr, DataMap, St);
                false -> case (Opstr =:= "h.mv.call") of
                    true -> xa_be_x64_emit_call_clo(Dsts, Args, LocMap, Vmap, Fr, Valtbl, DataMap, St);
                    false -> case (Opstr =:= "h.arena.enter") of
                        true -> xa_be_x64_emit([9, "rt_arena_enter"], St);
                        false -> case (Opstr =:= "h.arena.exit") of
                            true -> xa_be_x64_emit_arena_exit(Dsts, Args, Ipos, al_at(Ctx, 5), LocMap, Vmap, Fr, DataMap, St);
                            false -> case (Opstr =:= "h.catch.enter") of
                                true -> xa_be_x64_emit_catch_enter(Args, al_at(Ctx, 6), al_at(Ctx, 7), St);
                                false -> case (Opstr =:= "h.catch.exit") of
                                    true -> _Th1 = St,
                                    _Th2 = xa_be_x64_emit([70, 11, 208], _Th1),
                                    _Th3 = xa_be_x64_emit([2, 11, 11, 0], _Th2),
                                    _Th4 = xa_be_x64_emit([71, 208, 11], _Th3),
                                    xa_be_x64_emit([163, 11, 11], _Th4);
                                    false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Emit zero-scrubs for caller-saved MV regs rcx(1)/rdx(2)/r8(8) not holding any live handler param in `xlocs`.
xa_be_x64_scrub_unused_mv_regs(Xlocs, Lives, Mask, St) ->
    case (Xlocs =:= nil orelse Xlocs =:= []) of
        true ->
            St1 = case ((Mask band 2) =:= 0) of
                true -> xa_be_x64_emit([163, 1, 1], St);
                false -> St
            end,
            St2 = case ((Mask band 4) =:= 0) of
                true -> xa_be_x64_emit([163, 2, 2], St1);
                false -> St1
            end,
            case ((Mask band 256) =:= 0) of
                true -> xa_be_x64_emit([163, 8, 8], St2);
                false -> St2
            end;
        false ->
            G = case al_truthy(al_car(Lives)) of
                true -> xa_be_x64_op_gpr_id(al_car(Xlocs));
                false -> -1
            end,
            xa_be_x64_scrub_unused_mv_regs(
                al_cdr(Xlocs),
                al_cdr(Lives),
                case (G >= 0) of
                    true -> (Mask bor al_wrap((1 bsl (G band 63))));
                    false -> Mask
                end,
                St
            )
    end.

%% `c` dispatch arm extracted from `xa-be-x64-lower-inst-op` (argument setup, call, results; see
%% `xa-be-x64-lower-inst-op-c` for the cold-block save plan around it).
xa_be_x64_lower_call_op(Ins, Ctx, St, Opstr, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl) ->
    Rdsts = xa_be_x64_mv_live_dsts(Dsts, al_at(Ctx, 8)),
    case ((Opstr =:= "call") orelse (Opstr =:= "call.u")) of
        true -> Cname = xa_air_v_callee_name(Args),
        Flbl = xa_be_x64_fn_lbl(Cname, al_at(Ctx, 0)),
        ExactP = ((xa_list_len(Rdsts) > 1) andalso
            (not al_null(xa_air_v_get_attr(xa_air_inst_attrs(Ins), "mv-exact")))),
        St0 = case ((xa_list_len(Rdsts) > 1) andalso (not al_truthy(ExactP))) of
            true -> xa_be_x64_emit([150, 224, 0], St);
            false -> St
        end,
        St1 = begin
            _Th1 = St0,
            _Th2 = xa_be_x64_emit_fixed_args_setup(al_cdr(Args), nil, Valtbl, LocMap, Vmap, Fr, DataMap, _Th1),
            xa_be_x64_emit([9, Flbl], _Th2)
        end,
        case al_truthy(ExactP) of
            true -> xa_be_x64_emit_recv_exact(Rdsts, LocMap, Vmap, Fr, St1);
            false -> xa_be_x64_mv_post_clear(Dsts, Rdsts, xa_be_x64_emit_recv_results(Rdsts, LocMap, Vmap, Fr, St1))
        end;
        false -> case (Opstr =:= "call.rt") of
            true -> xa_be_x64_mv_post_clear(
                Dsts,
                Rdsts,
                xa_be_x64_emit_call_rt(Rdsts, Args, LocMap, Vmap, Fr, Valtbl, DataMap, St)
            );
            false -> case (Opstr =:= "call.ext") of
                true -> Td = case (al_len(Ctx) > 13) of
                    true -> al_at(Ctx, 13);
                    false -> nil
                end,
                xa_be_x64_emit_call_ext_td(Dsts, Args, LocMap, Vmap, Fr, Valtbl, DataMap, Td, St);
                false -> case (Opstr =:= "call.ext.raw") of
                    true -> Td_1 = case (al_len(Ctx) > 13) of
                        true -> al_at(Ctx, 13);
                        false -> nil
                    end,
                    xa_be_x64_emit_call_ext_raw_td(Dsts, Args, LocMap, Vmap, Fr, Valtbl, DataMap, Td_1, St);
                    false -> case (Opstr =:= "call.clo") of
                        true -> xa_be_x64_mv_post_clear(
                            Dsts,
                            Rdsts,
                            xa_be_x64_emit_call_clo(Rdsts, Args, LocMap, Vmap, Fr, Valtbl, DataMap, St)
                        );
                        false -> error(("Unsupported AIR-L instruction in xa_be_x64: " ++ Opstr))
                    end
                end
            end
        end
    end.

%% Count 64-bit integer multiply nodes in Mode-4 prep DAG `tdag` (`0..n-1`).
% -spec xa_be_x64_lf_prep_mul_cnt(any(), integer(), integer(), integer()) -> integer().
xa_be_x64_lf_prep_mul_cnt(Tdag, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Nd = al_at(Tdag, I),
            xa_be_x64_lf_prep_mul_cnt(
                Tdag,
                al_wrap((I + 1)),
                N,
                case ((al_car(Nd) =:= bin) andalso (al_nth(1, Nd) =:= mul)) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Prepend 4 forward scalar lanes loading `[base + u-idx + disp + 8*j]` followed by `lane0` onto reversed `acc`.
% local
% -spec xa_be_x64_lf_sc32_lanes(any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_be_x64_lf_sc32_lanes(Dst, Base, UIdx, Disp, Lane0, J, Acc) ->
    case (J >= 4) of
        true -> Acc;
        false ->
            xa_be_x64_lf_sc32_lanes(
                Dst,
                Base,
                UIdx,
                Disp,
                Lane0,
                al_wrap((J + 1)),
                xa_rev_prepend(Lane0, al_cons([187, Dst, Base, UIdx, (Disp + al_wrap((8 * J)))], Acc))
            )
    end.

%% Build a 4x-unrolled scalar untagged byte-index IV loop for Mode-4 serial-mul folds whose prep DAG has <= 2 muls.
%% Runs at the exact serial fold latency floor without 256-bit cross-domain extract or per-lane `sar` overhead.
xa_be_x64_lf_build_sc32(Lh, Lf, UIdx, ExitLive, OrigRev, Cmod) ->
    Kind = al_nth(0, Lf),
    Cnt = al_nth(1, Lf),
    Lim = al_nth(2, Lf),
    IdxR = al_nth(3, Lf),
    Step = al_nth(4, Lf),
    Base = al_nth(5, Lf),
    Disp = al_nth(6, Lf),
    Dst = al_nth(15, Lf),
    Lane0 = al_nth(16, Lf),
    JlrP = (Kind =:= 'jl-r'),
    Al = xa_be_x64_avx_alloc_lbls(
        case al_truthy(JlrP) of
            true -> 3;
            false -> 1
        end,
        Cmod,
        nil
    ),
    Ls = al_car(Al),
    Cm1 = al_cdr(Al),
    LLp = al_nth(0, Ls),
    LOrig = case al_truthy(JlrP) of
        true -> al_nth(1, Ls);
        false -> nil
    end,
    LDone = case al_truthy(JlrP) of
        true -> al_nth(2, Ls);
        false -> nil
    end,
    P0 = [[0, Lh]],
    P1 = case al_truthy(JlrP) of
        true -> [[5, "o", LOrig] | [[11, UIdx, Step] | al_cons([1, UIdx, Lim], P0)]];
        false -> P0
    end,
    P2 = case (Step =:= 256) of
        true -> [[36, UIdx, 3] | al_cons([1, UIdx, Cnt], P1)];
        false -> al_cons([1, UIdx, Cnt], P1)
    end,
    B0 = [[0, LLp] | al_cons([191], P2)],
    B1 = xa_be_x64_lf_sc32_lanes(Dst, Base, UIdx, Disp, Lane0, 0, B0),
    B2 = [[5, "l", LLp] | [case al_truthy(JlrP) of
    true -> [22, Cnt, Lim];
    false -> [10, Cnt, Lim]
end | [[11, Cnt, Step] | al_cons([11, UIdx, 32], B1)]]],
    E1 = case ((IdxR >= 0) andalso
        (Step =:= 256) andalso
        (not ((ExitLive band al_wrap((1 bsl (IdxR band 63)))) =:= 0))) of
        true -> [[36, IdxR, 3] | al_cons([1, IdxR, Cnt], B2)];
        false -> B2
    end,
    case (not al_truthy(JlrP)) of
        true -> al_cons(lists:reverse(E1), Cm1);
        false ->
            Sc = al_cons([0, LOrig], xa_append_fast(xa_be_x64_avx_retarget_sc(OrigRev, LOrig), [[0, LDone]])),
            al_cons(xa_rev_prepend(al_cons([7, LDone], E1), Sc), Cm1)
    end.

%% Collect extra invariant operands and mask flags (`oy` for `not`, `zy` for `neg`) needed by Mode-5 `fops`.
%% Returns `(list extra-invs need-oy need-zy)` or nil if any op in `fops` is unsupported by 256-bit AVX-512VL+DQ.
% local
xa_be_x64_st_512_scan_fops(Fops, Ex, Oy, Zy) ->
    case (Fops =:= nil orelse Fops =:= []) of
        true -> [lists:reverse(Ex), Oy, Zy];
        false ->
            F = al_car(Fops),
            Op = al_nth(0, F),
            Arg = al_nth(1, F),
            case (Op =:= 'not') of
                true -> xa_be_x64_st_512_scan_fops(al_cdr(Fops), Ex, true, Zy);
                false -> case (Op =:= neg) of
                    true -> xa_be_x64_st_512_scan_fops(al_cdr(Fops), Ex, Oy, true);
                    false -> case ((Op =:= shl) orelse (Op =:= shr) orelse (Op =:= ror)) of
                        true -> case (is_number(Arg) andalso (not is_float(Arg)) andalso (Arg >= 0) andalso (Arg =< 63)) of
                            true -> xa_be_x64_st_512_scan_fops(al_cdr(Fops), Ex, Oy, Zy);
                            false -> nil
                        end;
                        false -> case ((Op =:= add) orelse
                            (Op =:= sub) orelse
                            (Op =:= 'xor') orelse
                            (Op =:= 'and') orelse
                            (Op =:= 'or') orelse
                            (Op =:= mul)) of
                            true -> case (Arg =:= k) of
                                true -> xa_be_x64_st_512_scan_fops(al_cdr(Fops), Ex, Oy, Zy);
                                false -> case ((is_list(Arg) andalso Arg =/= []) andalso ((al_car(Arg) =:= reg) orelse (al_car(Arg) =:= imm))) of
                                    true -> xa_be_x64_st_512_scan_fops(
                                        al_cdr(Fops),
                                        case al_truthy(member(Arg, Ex)) of
                                            true -> Ex;
                                            false -> al_cons(Arg, Ex)
                                        end,
                                        Oy,
                                        Zy
                                    );
                                    false -> nil
                                end
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Emit a single 256-bit AVX-512VL+DQ binary op (`add/sub/xor/and/or` or `mul` via `op 264 vpmullq`).
% local
xa_be_x64_st_512_bin(Op, D, S1, S2) ->
    case (Op =:= mul) of
        true -> [264, D, S1, S2];
        false -> xa_be_x64_avx_v256_bin(Op, D, S1, S2)
    end.

%% Decrement remaining use count of `cid` in Mode-5 AVX-512VL+DQ DAG emission, returning `(cons rem1 free1)`.
% local
xa_be_x64_st_512_dec(Cid, KeepY, Tdag, Rem, Loc, Free) ->
    R1 = al_wrap((al_at(Rem, Cid) - 1)),
    Rem1 = i64_vec_set(Rem, Cid, R1),
    Tag = al_car(al_at(Tdag, Cid)),
    case ((not (Tag =:= inv)) andalso
        (not (Tag =:= iv)) andalso
        (not (Tag =:= acc)) andalso
        (R1 =:= 0) andalso
        (not (al_at(Loc, Cid) =:= KeepY))) of
        true -> [Rem1 | al_cons(al_at(Loc, Cid), Free)];
        false -> al_cons(Rem1, Free)
    end.

%% True when DAG node `cid` is a non-pinned temp whose last remaining use is the current op.
% local
xa_be_x64_st_512_dies_p(Cid, Tdag, Rem) ->
    Tag = al_car(al_at(Tdag, Cid)),
    ((not (Tag =:= inv)) andalso
        (not (Tag =:= iv)) andalso
        (not (Tag =:= acc)) andalso
        (al_at(Rem, Cid) =:= 1)).

%% Emit 256-bit AVX-512VL+DQ prep DAG nodes `i..n-1` (`vpmullq` for `mul`, `vprolq` for `ror`), or nil on exhaustion.
% local
% -spec xa_be_x64_st_512_dag(integer(), integer(), any(), any(), any(), any(), integer(), integer(), any(), any()) -> any().
xa_be_x64_st_512_dag(I, N, Tdag, Rem, Loc, InvYs, Oy, Zy, Free, Acc) ->
    case (I >= N) of
        true -> [Loc, Free, Acc];
        false ->
            Nd = al_at(Tdag, I),
            Tag = al_car(Nd),
            case (Tag =:= inv) of
                true -> xa_be_x64_st_512_dag(
                    al_wrap((I + 1)),
                    N,
                    Tdag,
                    Rem,
                    i64_vec_set(Loc, I, al_at(InvYs, al_nth(1, Nd))),
                    InvYs,
                    Oy,
                    Zy,
                    Free,
                    Acc
                );
                false -> case (Tag =:= un) of
                    true -> Op = al_nth(1, Nd),
                    A = al_nth(2, Nd),
                    Ra = al_at(Loc, A),
                    Ru = xa_be_x64_st_512_dies_p(A, Tdag, Rem),
                    case ((not al_truthy(Ru)) andalso (Free =:= nil orelse Free =:= [])) of
                        true -> nil;
                        false ->
                            D = case al_truthy(Ru) of
                                true -> Ra;
                                false -> al_car(Free)
                            end,
                            F1 = case al_truthy(Ru) of
                                true -> Free;
                                false -> al_cdr(Free)
                            end,
                            Ins = case (Op =:= 'not') of
                                true -> [113, D, Ra, Oy];
                                false -> [249, D, Zy, Ra]
                            end,
                            Dr = xa_be_x64_st_512_dec(A, D, Tdag, Rem, Loc, F1),
                            xa_be_x64_st_512_dag(
                                al_wrap((I + 1)),
                                N,
                                Tdag,
                                al_car(Dr),
                                i64_vec_set(Loc, I, D),
                                InvYs,
                                Oy,
                                Zy,
                                al_cdr(Dr),
                                al_cons(Ins, Acc)
                            )
                    end;
                    false -> case (Tag =:= sh) of
                        true -> Op_1 = al_nth(1, Nd),
                        A_1 = al_nth(2, Nd),
                        K = al_nth(3, Nd),
                        Ra_1 = al_at(Loc, A_1),
                        Ru_1 = xa_be_x64_st_512_dies_p(A_1, Tdag, Rem),
                        case ((K < 0) orelse
                            (K > 63) orelse
                            ((not al_truthy(Ru_1)) andalso (Free =:= nil orelse Free =:= []))) of
                            true -> nil;
                            false ->
                                D_1 = case al_truthy(Ru_1) of
                                    true -> Ra_1;
                                    false -> al_car(Free)
                                end,
                                F1_1 = case al_truthy(Ru_1) of
                                    true -> Free;
                                    false -> al_cdr(Free)
                                end,
                                A1 = case ((Op_1 =:= ror) andalso (K =:= 0)) of
                                    true -> case (D_1 =:= Ra_1) of
                                        true -> Acc;
                                        false -> al_cons([174, D_1, Ra_1, Ra_1], Acc)
                                    end;
                                    false -> case (Op_1 =:= ror) of
                                        true -> al_cons([265, D_1, Ra_1, al_wrap((64 - K))], Acc);
                                        false -> case (Op_1 =:= shr) of
                                            true -> al_cons([253, D_1, Ra_1, K], Acc);
                                            false -> al_cons([254, D_1, Ra_1, K], Acc)
                                        end
                                    end
                                end,
                                Dr_1 = xa_be_x64_st_512_dec(A_1, D_1, Tdag, Rem, Loc, F1_1),
                                xa_be_x64_st_512_dag(
                                    al_wrap((I + 1)),
                                    N,
                                    Tdag,
                                    al_car(Dr_1),
                                    i64_vec_set(Loc, I, D_1),
                                    InvYs,
                                    Oy,
                                    Zy,
                                    al_cdr(Dr_1),
                                    A1
                                )
                        end;
                        false -> case (Tag =:= bin) of
                            true -> Op_2 = al_nth(1, Nd),
                            A_2 = al_nth(2, Nd),
                            B = al_nth(3, Nd),
                            Ra_2 = al_at(Loc, A_2),
                            Rb = al_at(Loc, B),
                            RaOk = xa_be_x64_st_512_dies_p(A_2, Tdag, Rem),
                            RbOk = case (not al_truthy(RaOk)) of true -> xa_be_x64_st_512_dies_p(B, Tdag, Rem); false -> nil end,
                            Ru_2 = case RaOk of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> RbOk end,
                            case ((not al_truthy(Ru_2)) andalso (Free =:= nil orelse Free =:= [])) of
                                true -> nil;
                                false ->
                                    D_2 = case al_truthy(RaOk) of
                                        true -> Ra_2;
                                        false -> case al_truthy(RbOk) of
                                            true -> Rb;
                                            false -> al_car(Free)
                                        end
                                    end,
                                    F1_2 = case al_truthy(Ru_2) of
                                        true -> Free;
                                        false -> al_cdr(Free)
                                    end,
                                    A1_1 = al_cons(xa_be_x64_st_512_bin(Op_2, D_2, Ra_2, Rb), Acc),
                                    D1 = xa_be_x64_st_512_dec(A_2, D_2, Tdag, Rem, Loc, F1_2),
                                    D2 = xa_be_x64_st_512_dec(B, D_2, Tdag, al_car(D1), Loc, al_cdr(D1)),
                                    xa_be_x64_st_512_dag(
                                        al_wrap((I + 1)),
                                        N,
                                        Tdag,
                                        al_car(D2),
                                        i64_vec_set(Loc, I, D_2),
                                        InvYs,
                                        Oy,
                                        Zy,
                                        al_cdr(D2),
                                        A1_1
                                    )
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Emit 256-bit AVX-512VL+DQ fold ops `fops` updating 4-lane accumulator `ymm-v` from `res-y`, onto reversed `acc`.
% local
% -spec xa_be_x64_st_512_fops(any(), integer(), integer(), integer(), integer(), any(), any()) -> any().
xa_be_x64_st_512_fops(Fops, YmmV, ResY, Oy, Zy, Fm, Acc) ->
    case (Fops =:= nil orelse Fops =:= []) of
        true -> Acc;
        false ->
            F = al_car(Fops),
            Op = al_nth(0, F),
            Arg = al_nth(1, F),
            A1 = case (Op =:= 'not') of
                true -> al_cons([113, YmmV, YmmV, Oy], Acc);
                false -> case (Op =:= neg) of
                    true -> al_cons([249, YmmV, Zy, YmmV], Acc);
                    false -> case (Op =:= shl) of
                        true -> al_cons([254, YmmV, YmmV, Arg], Acc);
                        false -> case (Op =:= shr) of
                            true -> al_cons([253, YmmV, YmmV, Arg], Acc);
                            false -> case (Op =:= ror) of
                                true -> case (Arg =:= 0) of
                                    true -> Acc;
                                    false -> al_cons([265, YmmV, YmmV, al_wrap((64 - Arg))], Acc)
                                end;
                                false -> case (Arg =:= k) of
                                    true -> al_cons(xa_be_x64_st_512_bin(Op, YmmV, YmmV, ResY), Acc);
                                    false -> al_cons(xa_be_x64_st_512_bin(Op, YmmV, YmmV, maps:get(Arg, Fm, nil)), Acc)
                                end
                            end
                        end
                    end
                end
            end,
            xa_be_x64_st_512_fops(al_cdr(Fops), YmmV, ResY, Oy, Zy, Fm, A1)
    end.

%% Assign sequential YMM registers starting at `y` to `ex` invariants, returning `(list fm-map emit-acc next-y)`.
% local
% -spec xa_be_x64_st_512_bcast_ex(any(), integer(), any(), any(), any()) -> any().
xa_be_x64_st_512_bcast_ex(Ex, Y, Tmp, Fm, Acc) ->
    case (Ex =:= nil orelse Ex =:= []) of
        true -> [Fm, Acc, Y];
        false ->
            Ic = al_car(Ex),
            A1 = case (al_car(Ic) =:= reg) of
                true -> [[256, Y, Y] | al_cons([259, Y, al_cdr(Ic)], Acc)];
                false -> [[256, Y, Y] | [[259, Y, Tmp] | al_cons([4, Tmp, al_cdr(Ic)], Acc)]]
            end,
            xa_be_x64_st_512_bcast_ex(al_cdr(Ex), al_wrap((Y + 1)), Tmp, al_put(Fm, Ic, Y), A1)
    end.

%% Emit `ns` 32-byte stripes of pure 256-bit AVX-512VL+DQ prep + fold onto reversed `acc`.
% local
% -spec xa_be_x64_st_512_stripes(any(), any(), any(), integer(), any(), integer(), integer(), integer(), integer(), any(), any(), any()) -> any().
xa_be_x64_st_512_stripes(Base, UIdx, Disp, Ns, DagRev, YmmV, ResY, Oy, Zy, Fm, Fops, Acc) ->
    A0 = xa_append_fast(DagRev, al_cons([210, 0, Base, UIdx, Disp, 0, 3], Acc)),
    A1 = xa_be_x64_st_512_fops(Fops, YmmV, ResY, Oy, Zy, Fm, A0),
    case (Ns =< 1) of
        true -> A1;
        false ->
            xa_be_x64_st_512_stripes(
                Base,
                UIdx,
                (Disp + 32),
                al_wrap((Ns - 1)),
                DagRev,
                YmmV,
                ResY,
                Oy,
                Zy,
                Fm,
                Fops,
                A1
            )
    end.

%% Wrap an AVX2 Mode-5H result `pp` with an outer `rt_has_avx512vl_dq`-guarded pure 256-bit EVEX 4-lane stripe arm
%% using `op 264` (`vpmullq`) and `op 265` (`vprolq`), keeping `pp` intact as the AVX2/scalar fallback.
xa_be_x64_st_try_avx512(Lh, St, ExitLive, Pp, GTmp, UIdx, Tdag, Invs, Rtid, U1, NeedOy0, NeedZy0, Fops) ->
    Sf = xa_be_x64_st_512_scan_fops(Fops, nil, NeedOy0, NeedZy0),
    case ((Sf =:= nil orelse Sf =:= []) orelse (Pp =:= nil orelse Pp =:= [])) of
        true -> Pp;
        false ->
            Ex = al_nth(0, Sf),
            NeedOy = al_nth(1, Sf),
            NeedZy = al_nth(2, Sf),
            Kind = al_nth(0, St),
            Cnt = al_nth(1, St),
            Lim = al_nth(2, St),
            IdxR = al_nth(3, St),
            CopyR = al_nth(4, St),
            Step = al_nth(5, St),
            Tgd = al_nth(6, St),
            Ns = al_nth(7, St),
            Base = al_nth(8, St),
            Disp = al_nth(9, St),
            Vs = al_nth(10, St),
            LimR = case (Kind =:= 'jl-r') of
                true -> Lim;
                false -> case (Kind =:= 'jl-m') of
                    true -> al_cdr(Lim);
                    false -> -1
                end
            end,
            Ninv = xa_list_len(Invs),
            Nex = xa_list_len(Ex),
            YEx = al_wrap((2 + Ninv)),
            YOy = al_wrap((YEx + Nex)),
            Oy = case al_truthy(NeedOy) of
                true -> YOy;
                false -> -1
            end,
            YZy = case al_truthy(NeedOy) of
                true -> al_wrap((YOy + 1));
                false -> YOy
            end,
            Zy = case al_truthy(NeedZy) of
                true -> YZy;
                false -> -1
            end,
            YmmV = case al_truthy(NeedZy) of
                true -> al_wrap((YZy + 1));
                false -> YZy
            end,
            case ((YmmV > 13) orelse
                (not al_truthy(xa_be_x64_i32_fits((Disp + al_wrap((32 * al_wrap((Ns - 1))))))))) of
                true -> Pp;
                false ->
                    InvYs = xa_air_list_to_vec(xa_be_x64_st_512_seq(2, Ninv, nil)),
                    Fys = al_cdr(xa_be_x64_avx_free_list(al_wrap((YmmV + 1)), nil)),
                    Loc0 = i64_vec_set(al_vec(lists:duplicate(al_len(Tdag), -1)), 0, 0),
                    Dr = xa_be_x64_st_512_dag(1, al_len(Tdag), Tdag, U1, Loc0, InvYs, Oy, Zy, Fys, nil),
                    case (Dr =:= nil orelse Dr =:= []) of
                        true -> Pp;
                        false ->
                            ResY = al_at(al_nth(0, Dr), Rtid),
                            DagRev = al_nth(2, Dr),
                            Al = xa_be_x64_avx_alloc_lbls(3, al_cdr(Pp), nil),
                            Ls = al_car(Al),
                            Cm1 = al_cdr(Al),
                            L512 = al_nth(0, Ls),
                            LAvx2 = al_nth(1, Ls),
                            LDone = al_nth(2, Ls),
                            A0 = [[0, Lh]],
                            A1 = case (Kind =:= 'jl-m') of
                                true -> [[5, "o", LAvx2] | [[11, GTmp, Step] | [[5, "ge", LAvx2] | [[22, Cnt, GTmp] | al_cons([2, GTmp, 5, al_car(Lim)], A0)]]]];
                                false -> case (Kind =:= 'jl-r') of
                                    true -> [[5, "o", LAvx2] | [[11, GTmp, Step] | [[1, GTmp, Lim] | [[5, "ge", LAvx2] | al_cons([22, Cnt, Lim], A0)]]]];
                                    false -> [[5, "ge", LAvx2] | al_cons([10, Cnt, Lim], A0)]
                                end
                            end,
                            A2 = [[5, "l", LAvx2] | [[10, GTmp, al_wrap((4 * Step))] | [[5, "o", LAvx2] | [[24, GTmp, Cnt] | al_cons(case (Kind =:= 'jl-m') of
    true -> [2, GTmp, 5, al_car(Lim)];
    false -> case (Kind =:= 'jl-r') of
        true -> [1, GTmp, Lim];
        false -> [4, GTmp, Lim]
    end
end, A1)]]]],
                            P0 = [[5, "e", LAvx2] | [[28, GTmp, GTmp] | al_cons([16, GTmp, "rt_has_avx512vl_dq"], A2)]],
                            P1 = xa_be_x64_avx_emit_consts(Invs, 0, InvYs, #{}, UIdx, P0),
                            Exr = xa_be_x64_st_512_bcast_ex(Ex, YEx, UIdx, #{}, P1),
                            Fm = al_nth(0, Exr),
                            P2 = xa_be_x64_avx_emit_v256_masks(
                                al_vec([nil, nil, Oy, Zy, nil, nil, nil, nil, nil, nil]),
                                al_nth(1, Exr)
                            ),
                            P3 = [[257, YmmV, YmmV, 0, 1] | [[252, 0, 0, 1] | [[259, 1, al_nth(3, Vs)] | [[259, 0, al_nth(2, Vs)] | [[252, YmmV, YmmV, 0] | [[259, 0, al_nth(1, Vs)] | al_cons([259, YmmV, al_nth(0, Vs)], P2)]]]]]],
                            P4 = case (Kind =:= 'jl-m') of
                                true -> al_cons([2, LimR, 5, al_car(Lim)], P3);
                                false -> P3
                            end,
                            P5 = case al_truthy(Tgd) of
                                true -> [[36, UIdx, 3] | al_cons([1, UIdx, Cnt], P4)];
                                false -> al_cons([1, UIdx, Cnt], P4)
                            end,
                            B0 = [[0, L512] | al_cons([191], P5)],
                            B1 = xa_be_x64_st_512_stripes(Base, UIdx, Disp, Ns, DagRev, YmmV, ResY, Oy, Zy, Fm, Fops, B0),
                            B2 = [[5, "l", L512] | [case (Kind =:= 'jl-i') of
    true -> [10, Cnt, Lim];
    false -> [22, Cnt, LimR]
end | [[11, Cnt, Step] | al_cons([11, UIdx, al_wrap((32 * Ns))], B1)]]],
                            E0 = [[260, al_nth(3, Vs), 1] | [[255, 1, 0, 238] | [[260, al_nth(2, Vs), 0] | [[260, al_nth(1, Vs), 1] | [[255, 1, YmmV, 238] | [[260, al_nth(0, Vs), YmmV] | al_cons([258, 0, YmmV, 1], B2)]]]]]],
                            E1 = al_cons([105], E0),
                            E2 = case ((CopyR >= 0) andalso (not ((ExitLive band al_wrap((1 bsl (CopyR band 63)))) =:= 0))) of
                                true -> al_cons([1, CopyR, Cnt], E1);
                                false -> E1
                            end,
                            E3 = case ((IdxR >= 0) andalso (not ((ExitLive band al_wrap((1 bsl (IdxR band 63)))) =:= 0))) of
                                true -> [[36, IdxR, 3] | al_cons([1, IdxR, Cnt], E2)];
                                false -> E2
                            end,
                            Fb = al_cons([0, LAvx2], xa_append_fast(al_cdr(al_car(Pp)), [[0, LDone]])),
                            al_cons(xa_rev_prepend(al_cons([7, LDone], E3), Fb), Cm1)
                    end
            end
    end.

%% Build sequential integer list `[start, start + cnt)` in forward order.
% local
% -spec xa_be_x64_st_512_seq(integer(), integer(), any()) -> any().
xa_be_x64_st_512_seq(Start, Cnt, Acc) ->
    case (Cnt =< 0) of
        true -> lists:reverse(Acc);
        false -> xa_be_x64_st_512_seq(al_wrap((Start + 1)), al_wrap((Cnt - 1)), al_cons(Start, Acc))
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

