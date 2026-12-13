% [Alien pure view (erlang) | 105 fns, 0 structs | 2 effectful]
-module(alien_mod).
-export([xa_be_a64_emit_sp_addr/3, xa_be_a64_ffi_norm_ty/1, xa_be_a64_ffi_param_ty/1, xa_be_a64_ffi_canon_params_loop/3, xa_be_a64_find_extern_params/2, xa_be_a64_ext_arg_tys_loop/4, xa_be_a64_classify_args/3, xa_be_a64_stack_arg_bytes_loop/3, xa_be_a64_emit_ext_stack_args_loop/10, xa_be_a64_ext_reg_pairs_loop/6, xa_be_a64_emit_ext_reg_args/7, xa_be_a64_emit_call_ext/11, xa_be_a64_emit_scrub_list/3, xa_be_a64_find_scrub_locs/2, xa_be_a64_move_stage_to_dsts/7, xa_be_a64_emit_arena_exit/9, xa_be_a64_emit_catch_enter/4, xa_be_a64_emit_fpr_binop/11, xa_be_a64_op_fpr_reg/4, xa_be_a64_emit_fma_op/11, xa_be_a64_emit_fma/10, xa_be_a64_emit_fcvt/9, xa_be_a64_emit_fcmp_flags/7, xa_be_a64_fcmp_single_cc/1, xa_be_a64_emit_fcmp/8, xa_be_a64_minos_major/1, xa_be_a64_mt_opts_with_lse/2, xa_be_a64_mt_opts_with_dotprod/2, xa_be_a64_cmod_with_dotprod/2, xa_be_a64_cmod_with_lse/2, xa_be_a64_use_lse_p/1, xa_be_a64_cli_lse_after_dd_p/3, xa_be_a64_cli_lse_p/0, xa_be_a64_cli_dotprod_p/0, xa_be_a64_use_dotprod_p/1, xa_be_a64_emit_atomic/9, xa_be_a64_vec_info/1, xa_be_a64_v_arr_of/1, xa_be_a64_v_mem_wk/1, xa_be_a64_v_src/7, xa_be_a64_v_dst_reg/2, xa_be_a64_v_put/4, xa_be_a64_op_gpr_reg/4, xa_be_a64_v_addr/7, xa_be_a64_emit_v_load/8, xa_be_a64_emit_v_store/7, xa_be_a64_emit_v_pack/10, xa_be_a64_emit_v_broadcast/8, xa_be_a64_simd_lane_step/7, xa_be_a64_simd_lane_loop/8, xa_be_a64_emit_v_lane_op/11, xa_be_a64_v_chk_inst/4, xa_be_a64_v_wide_ty_p/1, xa_be_a64_v_wide_ops_p/2, xa_be_a64_v_neon_mn/2, xa_be_a64_v_op_arr/2, xa_be_a64_emit_v_neon_minmax/10, xa_be_a64_emit_v_neon_bin/10, xa_be_a64_emit_v_neon_un/9, xa_be_a64_emit_v_neon_fma/11, xa_be_a64_emit_v_widen/8, xa_be_a64_emit_v_extract/10, xa_be_a64_v_mask_fold_loop/4, xa_be_a64_emit_v_movemask/8, xa_be_a64_emit_v_neon_reduce/8, xa_be_a64_simd_red_float_step/5, xa_be_a64_simd_red_float_loop/8, xa_be_a64_simd_red_int_loop/8, xa_be_a64_emit_v_reduce/8, xa_be_a64_sys_num/1, xa_be_a64_cmp_op_p/1, xa_be_a64_cmp_op_cc/1, xa_be_a64_emit_select_csel/11, xa_be_a64_emit_select_fcsel/9, xa_be_a64_sel_arm_kind/4, xa_be_a64_emit_memcpy_unroll/3, xa_be_a64_fold_trunc_imm/2, xa_be_a64_lower_inst/5, xa_be_a64_lower_inst_op/7, xa_be_a64_imm_pow2_k62/1, xa_be_a64_emit_mul_ovf_core/14]).

%% Materialize `sp + off` into GPR rd (using `add rd, sp, #0` for off 0 since `mov` from sp needs the add form).
xa_be_a64_emit_sp_addr(Rd, Off, St) ->
    case (Off =:= 0) of
        true -> xa_be_a64_emit(['add-i', Rd, 31, 0], St);
        false -> xa_be_a64_emit_add_off(Rd, 31, Off, 17, St)
    end.

%% Normalize an FFI type token (symbol/string/c-fn AST) to a lowercase string or the c-fn AST itself.
xa_be_a64_ffi_norm_ty(Ty) ->
    case is_atom(Ty) of
        true -> string:lowercase(al_str(Ty));
        false -> case is_list(Ty) of
            true -> string:lowercase(Ty);
            false -> Ty
        end
    end.

%% Extract the FFI type from a `(name . ty)` (extern/export) or `(name ty)` (callback descriptor) parameter entry.
xa_be_a64_ffi_param_ty(P) ->
    case (not (is_list(P) andalso P =/= [])) of
        true -> xa_be_a64_ffi_norm_ty(P);
        false -> case al_truthy(xa_ffi_c_fn_ty_p(P)) of
            true -> P;
            false -> case al_truthy(xa_ffi_c_fn_ty_p(al_cdr(P))) of
                true -> al_cdr(P);
                false -> case al_pairp(al_cdr(P)) of
                    true -> xa_be_a64_ffi_norm_ty(al_car(al_cdr(P)));
                    false -> xa_be_a64_ffi_norm_ty(al_cdr(P))
                end
            end
        end
    end.

%% Convert FFI parameter entries of either shape to canonical `(name . ty)` pairs for `xa-ffi-classify-args`.
xa_be_a64_ffi_canon_params_loop(Ps, Idx, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Nm = case (is_list(P) andalso P =/= []) of
                true -> al_str(al_car(P));
                false -> ("a" ++ al_str(Idx))
            end,
            xa_be_a64_ffi_canon_params_loop(
                al_cdr(Ps),
                al_wrap((Idx + 1)),
                al_cons(al_cons(Nm, xa_be_a64_ffi_param_ty(P)), Acc)
            )
    end.

%% Look up an `extern-c` declaration matching `c-name` inside `exts`, returning its param list or nil.
xa_be_a64_find_extern_params(CName, Exts) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> nil;
        false -> case (xa_ffi_ext_c_sym(al_car(Exts)) =:= CName) of
            true -> xa_ffi_ext_params(al_car(Exts));
            false -> xa_be_a64_find_extern_params(CName, al_cdr(Exts))
        end
    end.

%% Build a list of FFI type descriptors for `cargs` from `extern-c` metadata or AIR operand types.
xa_be_a64_ext_arg_tys_loop(Cargs, ExtPs, Valtbl, Acc) ->
    case (Cargs =:= nil orelse Cargs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Op = al_car(Cargs),
            Ty = case (is_list(ExtPs) andalso ExtPs =/= []) of
                true -> xa_be_a64_ffi_param_ty(al_car(ExtPs));
                false ->
                    Oty = xa_air_v_op_type(Op, Valtbl),
                    case (Oty =:= nil orelse Oty =:= []) of
                        true -> "i64";
                        false -> Oty
                    end
            end,
            NextPs = case (is_list(ExtPs) andalso ExtPs =/= []) of
                true -> al_cdr(ExtPs);
                false -> nil
            end,
            xa_be_a64_ext_arg_tys_loop(al_cdr(Cargs), NextPs, Valtbl, al_cons(Ty, Acc))
    end.

%% Classify AArch64 FFI arguments via `xa-ffi-classify-args`, failing closed on unexpected shapes.
xa_be_a64_classify_args(Params, TgtDesc, Nfixed) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> nil;
        false ->
            Td = case (TgtDesc =:= nil orelse TgtDesc =:= []) of
                true -> xa_tgt_lookup("aarch64-linux");
                false -> TgtDesc
            end,
            Res = xa_ffi_classify_args(xa_be_a64_ffi_canon_params_loop(Params, 0, nil), Td, Nfixed),
            case ((is_list(Res) andalso Res =/= []) andalso (xa_list_len(Res) =:= xa_list_len(Params))) of
                true -> Res;
                false -> error("xa-be-a64-classify-args: xa-ffi-classify-args returned invalid classification")
            end
    end.

%% Compute the maximum byte offset + slot size across all stack-classified AArch64 C-ABI arguments.
xa_be_a64_stack_arg_bytes_loop(ClsList, AppleP, Mx) ->
    case (ClsList =:= nil orelse ClsList =:= []) of
        true -> Mx;
        false ->
            E = al_car(ClsList),
            case (al_nth(1, E) =:= "stack") of
                true ->
                    End = al_wrap((al_nth(2, E) + case al_truthy(AppleP) of
    true -> al_nth(3, E);
    false -> 8
end)),
                    xa_be_a64_stack_arg_bytes_loop(
                        al_cdr(ClsList),
                        AppleP,
                        case (End > Mx) of
                            true -> End;
                            false -> Mx
                        end
                    );
                false -> xa_be_a64_stack_arg_bytes_loop(al_cdr(ClsList), AppleP, Mx)
            end
    end.

%% Store all stack-spilled `call.ext`/`call.ext.raw` arguments at `[sp + slot]` using scratch x16/x17/d30.
xa_be_a64_emit_ext_stack_args_loop(ClsList, Cargs, ArgTys, AppleP, Nfixed, LocMap, Vmap, Fr, DataMap, St) ->
    case (ClsList =:= nil orelse ClsList =:= []) of
        true -> St;
        false ->
            E = al_car(ClsList),
            Idx = al_nth(0, E),
            Cls = al_nth(1, E),
            Off = al_nth(2, E),
            Sz = al_nth(3, E),
            case (not (Cls =:= "stack")) of
                true ->
                    xa_be_a64_emit_ext_stack_args_loop(
                        al_cdr(ClsList),
                        Cargs,
                        ArgTys,
                        AppleP,
                        Nfixed,
                        LocMap,
                        Vmap,
                        Fr,
                        DataMap,
                        St
                    );
                false ->
                    Op = al_nth(Idx, Cargs),
                    Fty = al_nth(Idx, ArgTys),
                    VarP = case al_truthy(AppleP) of true -> ((Nfixed > 0) andalso (Idx >= Nfixed)); false -> nil end,
                    St1 = case (Fty =:= "f64") of
                        true -> _Th1 = St,
                        _Th2 = xa_be_a64_load_op_fpr(Op, 30, LocMap, Vmap, Fr, DataMap, _Th1),
                        xa_be_a64_emit_store_off(d, 30, 31, Off, 17, _Th2);
                        false -> case (Fty =:= "f32") of
                            true -> case al_truthy(VarP) of
                                true ->
                                    _Th1_1 = St,
                                    _Th2_1 = xa_be_a64_load_op_fpr_typed(Op, "f32", 30, LocMap, Vmap, Fr, DataMap, _Th1_1),
                                    _Th3 = xa_be_a64_emit(['fcvt-ds', 30, 30], _Th2_1),
                                    xa_be_a64_emit_store_off(d, 30, 31, Off, 17, _Th3);
                                false ->
                                    _Th1_2 = St,
                                    _Th2_2 = xa_be_a64_load_op_fpr_typed(Op, "f32", 30, LocMap, Vmap, Fr, DataMap, _Th1_2),
                                    xa_be_a64_emit_store_off(s, 30, 31, Off, 17, _Th2_2)
                            end;
                            false -> Wk = case (not al_truthy(AppleP)) of
                                true -> x;
                                false -> case (Sz =:= 1) of
                                    true -> b;
                                    false -> case (Sz =:= 4) of
                                        true -> w;
                                        false -> x
                                    end
                                end
                            end,
                            _Th1_3 = St,
                            _Th2_3 = xa_be_a64_load_op_gpr(Op, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                            xa_be_a64_emit_store_off(Wk, 16, 31, Off, 17, _Th2_3)
                        end
                    end,
                    xa_be_a64_emit_ext_stack_args_loop(
                        al_cdr(ClsList),
                        Cargs,
                        ArgTys,
                        AppleP,
                        Nfixed,
                        LocMap,
                        Vmap,
                        Fr,
                        DataMap,
                        St1
                    )
            end
    end.

%% Partition register-classified C-ABI arguments into parcopy register pairs and immediate loads.
xa_be_a64_ext_reg_pairs_loop(ClsList, Cargs, Vmap, LocMap, RegPairs, ImmRegs) ->
    case (ClsList =:= nil orelse ClsList =:= []) of
        true -> al_cons(lists:reverse(RegPairs), lists:reverse(ImmRegs));
        false ->
            E = al_car(ClsList),
            Idx = al_nth(0, E),
            Cls = al_nth(1, E),
            Slot = al_nth(2, E),
            case ((Cls =:= "gpr") orelse (Cls =:= "fpr")) of
                true -> Op = al_nth(Idx, Cargs),
                Tag = xa_air_v_op_tag(Op),
                DstReg = case (Cls =:= "fpr") of
                    true -> al_nth(Slot, ["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"]);
                    false -> al_nth(Slot, ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"])
                end,
                case (Tag =:= var) of
                    true ->
                        Loc0 = xa_be_a64_ra_loc(LocMap, xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(Op))),
                        xa_be_a64_ext_reg_pairs_loop(
                            al_cdr(ClsList),
                            Cargs,
                            Vmap,
                            LocMap,
                            al_cons(al_cons(DstReg, Loc0), RegPairs),
                            ImmRegs
                        );
                    false ->
                        xa_be_a64_ext_reg_pairs_loop(
                            al_cdr(ClsList),
                            Cargs,
                            Vmap,
                            LocMap,
                            RegPairs,
                            al_cons(al_cons(DstReg, Op), ImmRegs)
                        )
                end;
                false -> xa_be_a64_ext_reg_pairs_loop(al_cdr(ClsList), Cargs, Vmap, LocMap, RegPairs, ImmRegs)
            end
    end.

%% Load register-classified C-ABI arguments into `x0..x7` / `d0..d7` via parallel copy.
xa_be_a64_emit_ext_reg_args(ClsList, Cargs, LocMap, Vmap, Fr, DataMap, St) ->
    Pr = xa_be_a64_ext_reg_pairs_loop(ClsList, Cargs, Vmap, LocMap, nil, nil),
    RegPairs = al_car(Pr),
    ImmRegs = al_cdr(Pr),
    Movs = xa_be_a64_resolve_parcopy_fast(RegPairs),
    case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
        true -> error(("A64 call.ext parcopy error: " ++ al_nth(1, Movs)));
        false ->
            _Th1 = St,
            _Th2 = xa_be_a64_emit_parcopy_movs(Movs, Fr, _Th1),
            xa_be_a64_load_imm_call_args(ImmRegs, LocMap, Vmap, Fr, DataMap, _Th2)
    end.

%% Lower `call.ext` (raw-p=nil) or `call.ext.raw` (raw-p=t) with 0..16 Linux/Apple stack args and one combined 16B-aligned frame.
%% Never touches x18; `call.ext.raw` performs zero x28/x27/x26/TC[70056] access.
xa_be_a64_emit_call_ext(RawP, Dsts, Args, LocMap, Vmap, Fr, Valtbl, DataMap, CmodC, TgtDesc, St) ->
    CName = xa_air_v_callee_name(Args),
    Nfixed = xa_air_v_op_arg1(al_nth(1, Args)),
    Cargs = al_cdr(al_cdr(Args)),
    Argc = xa_list_len(Cargs),
    AppleP = case (not (TgtDesc =:= nil orelse TgtDesc =:= [])) of
        true ->
            xa_tgt_apple_p(TgtDesc);
        false -> nil
    end,
    Ffi = case (CmodC =:= nil orelse CmodC =:= []) of
        true -> nil;
        false -> xa_cmod_ffi(CmodC)
    end,
    Exts = case (is_list(Ffi) andalso Ffi =/= []) of
        true -> al_car(Ffi);
        false -> nil
    end,
    ExtPs0 = case al_truthy(RawP) of
        true -> nil;
        false -> xa_be_a64_find_extern_params(CName, Exts)
    end,
    ExtPs = case ((not (ExtPs0 =:= nil orelse ExtPs0 =:= [])) andalso (xa_list_len(ExtPs0) =:= Argc)) of
        true -> ExtPs0;
        false -> nil
    end,
    ArgTys = xa_be_a64_ext_arg_tys_loop(Cargs, ExtPs, Valtbl, nil),
    ClsList = xa_be_a64_classify_args(ArgTys, TgtDesc, Nfixed),
    RawSpill = xa_be_a64_stack_arg_bytes_loop(ClsList, AppleP, 0),
    SpillBytes = case (RawSpill > 0) of
        true -> xa_be_a64_align_up(RawSpill, 16);
        false -> 0
    end,
    FpSegBytes = case al_truthy(RawP) of
        true -> 0;
        false -> 16
    end,
    TotalFrame = al_wrap((SpillBytes + FpSegBytes)),
    St1 = case (TotalFrame > 0) of
        true -> xa_be_a64_emit_add_off(31, 31, al_wrap((0 - TotalFrame)), 17, St);
        false -> St
    end,
    St2 = case al_truthy(RawP) of
        true -> St1;
        false -> case (SpillBytes =< 504) of
            true -> _Th1 = St1,
            _Th2 = xa_be_a64_emit(['add-i12', 17, 28, 17], _Th1),
            _Th3 = xa_be_a64_emit(['ldr-x', 16, 17, 424], _Th2),
            _Th4 = xa_be_a64_emit(['stp-off', 16, 29, 31, al_div(SpillBytes, 8)], _Th3),
            _Th5 = xa_be_a64_emit_sp_addr(16, SpillBytes, _Th4),
            _Th6 = xa_be_a64_emit(['str-x', 16, 17, 424], _Th5),
            xa_be_a64_emit(['stp-off', 27, 26, 17, 48], _Th6);
            false -> _Th1_1 = St1,
            _Th2_1 = xa_be_a64_emit_load_off(x, 16, 28, 70056, 17, _Th1_1),
            _Th3_1 = xa_be_a64_emit_store_off(x, 16, 31, SpillBytes, 17, _Th2_1),
            _Th4_1 = xa_be_a64_emit_store_off(x, 29, 31, al_wrap((SpillBytes + 8)), 17, _Th3_1),
            _Th5_1 = xa_be_a64_emit_sp_addr(16, SpillBytes, _Th4_1),
            _Th6_1 = xa_be_a64_emit(['add-i12', 17, 28, 17], _Th5_1),
            _Th7 = xa_be_a64_emit(['str-x', 16, 17, 424], _Th6_1),
            xa_be_a64_emit(['stp-off', 27, 26, 17, 48], _Th7)
        end
    end,
    St3 = begin
        _Th1_2 = St2,
        _Th2_2 = xa_be_a64_emit_ext_stack_args_loop(
            ClsList,
            Cargs,
            ArgTys,
            AppleP,
            Nfixed,
            LocMap,
            Vmap,
            Fr,
            DataMap,
            _Th1_2
        ),
        _Th3_2 = xa_be_a64_emit_ext_reg_args(ClsList, Cargs, LocMap, Vmap, Fr, DataMap, _Th2_2),
        xa_be_a64_emit([bl, CName], _Th3_2)
    end,
    St4 = case al_truthy(RawP) of
        true -> St3;
        false -> case (SpillBytes =< 32760) of
            true -> _Th1_3 = St3,
            _Th2_3 = xa_be_a64_emit(['add-i12', 17, 28, 17], _Th1_3),
            _Th3_3 = xa_be_a64_emit(['ldp-off', 27, 26, 17, 48], _Th2_3),
            _Th4_2 = xa_be_a64_emit(['ldr-x', 16, 31, SpillBytes], _Th3_3),
            xa_be_a64_emit(['str-x', 16, 17, 424], _Th4_2);
            false -> _Th1_4 = St3,
            _Th2_4 = xa_be_a64_emit(['add-i12', 17, 28, 17], _Th1_4),
            _Th3_4 = xa_be_a64_emit(['ldp-off', 27, 26, 17, 48], _Th2_4),
            _Th4_3 = xa_be_a64_emit_load_off(x, 16, 31, SpillBytes, 17, _Th3_4),
            xa_be_a64_emit_store_off(x, 16, 28, 70056, 17, _Th4_3)
        end
    end,
    St5 = case (TotalFrame > 0) of
        true -> xa_be_a64_emit_add_off(31, 31, TotalFrame, 17, St4);
        false -> St4
    end,
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> St5;
        false ->
            D0 = al_car(Dsts),
            Dty = xa_air_v_dst_type(D0),
            Xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(D0), LocMap, Vmap, Fr),
            case ((Dty =:= "f64") orelse (Dty =:= "f32")) of
                true -> xa_be_a64_store_fpr(Xloc, 0, Fr, St5);
                false -> xa_be_a64_store_gpr(Xloc, 0, St5)
            end
    end.

%% Write tagged nil into RA-scheduled dead GC slots before arena exit to avoid evacuating dead arena objects.
xa_be_a64_emit_scrub_list(Locs, Fr, St) ->
    case (Locs =:= nil orelse Locs =:= []) of
        true -> St;
        false ->
            Xloc = xa_be_a64_resolve_loc(al_car(Locs), Fr),
            xa_be_a64_emit_scrub_list(
                al_cdr(Locs),
                Fr,
                xa_be_a64_store_const_xloc(Xloc, ['imm-nil'], nil, nil, St)
            )
    end.

%% Look up the GC locations scheduled for scrubbing at an arena-exit instruction position.
xa_be_a64_find_scrub_locs(AePos, Plan) ->
    case (Plan =:= nil orelse Plan =:= []) of
        true -> nil;
        false -> case (al_nth(0, al_car(Plan)) =:= AePos) of
            true -> al_nth(1, al_car(Plan));
            false -> xa_be_a64_find_scrub_locs(AePos, al_cdr(Plan))
        end
    end.

%% Copy evacuated multi-value results from GC staging slots into `h.arena.exit` destinations.
xa_be_a64_move_stage_to_dsts(Dsts, Idx, Argc, Fr, LocMap, Vmap, St) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> St;
        false ->
            D = al_car(Dsts),
            Xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(D), LocMap, Vmap, Fr),
            St1 = case (Idx < Argc) of
                true -> xa_be_a64_mov_xloc(Xloc, al_cons(mem, xa_be_a64_stage_slot_off(Fr, Idx)), Fr, St);
                false -> xa_be_a64_store_const_xloc(Xloc, ['imm-nil'], nil, nil, St)
            end,
            xa_be_a64_move_stage_to_dsts(al_cdr(Dsts), al_wrap((Idx + 1)), Argc, Fr, LocMap, Vmap, St1)
    end.

%% Lower `h.arena.exit`: scrub dead arena slots and call `rt_arena_exit` (single) or stage + `rt_arena_exit_mv` (multi).
xa_be_a64_emit_arena_exit(Dsts, Args, Ipos, RaRes, LocMap, Vmap, Fr, DataMap, St) ->
    Nd = xa_list_len(Dsts),
    Slocs = xa_be_a64_find_scrub_locs(Ipos, xa_air_ra_res_scrub_plan(RaRes)),
    case (Nd =< 1) of
        true ->
            St1 = case (is_list(Args) andalso Args =/= []) of
                true -> xa_be_a64_load_op_gpr(al_car(Args), 0, LocMap, Vmap, Fr, nil, DataMap, St);
                false -> xa_be_a64_emit([movz, 0, 7, 0], St)
            end,
            St2 = xa_be_a64_emit_scrub_list(Slocs, Fr, St1),
            St3 = xa_be_a64_emit([bl, "rt_arena_exit"], St2),
            case (Nd =:= 1) of
                true -> xa_be_a64_store_gpr(xa_be_a64_vreg_loc(xa_air_v_dst_name(al_car(Dsts)), LocMap, Vmap, Fr), 0, St3);
                false -> St3
            end;
        false ->
            Argc = xa_list_len(Args),
            _Th1 = St,
            _Th2 = xa_be_a64_stage_args_loop(Args, 0, xa_be_a64_fr_stage_start(Fr), LocMap, Vmap, Fr, DataMap, _Th1),
            _Th3 = xa_be_a64_emit_scrub_list(Slocs, Fr, _Th2),
            _Th4 = xa_be_a64_emit([bl, "rt_arena_exit_mv"], _Th3),
            _Th5 = xa_be_a64_move_stage_to_dsts(Dsts, 0, Argc, Fr, LocMap, Vmap, _Th4),
            xa_be_a64_scrub_stage_slots(Argc, Fr, _Th5)
    end.

%% Lower `h.catch.enter`: push a 32-byte catch frame (prev, x29, sp, handler-pc) onto the
%% thread-context catch stack (`[x28 + 208]`) with overflow trap to `rt_err_catch_depth`.
xa_be_a64_emit_catch_enter(Args, BlkLblMap, Bmap, St) ->
    Bref = al_car(Args),
    Hbid = maps:get(xa_air_v_op_arg1(Bref), Bmap, nil),
    Hlbl = xa_be_a64_block_label(BlkLblMap, Hbid),
    LzR = xa_be_a64_new_lbl(".Lctz_", St),
    Lzer = al_car(LzR),
    LpR = xa_be_a64_new_lbl(".Lctp_", al_cdr(LzR)),
    Lpush = al_car(LpR),
    LeR = xa_be_a64_new_lbl(".Lcte_", al_cdr(LpR)),
    Lerr = al_car(LeR),
    _Th1 = al_cdr(LeR),
    _Th2 = xa_be_a64_emit(['ldr-x', 1, 28, 208], _Th1),
    _Th3 = xa_be_a64_emit([cbz, 1, Lzer], _Th2),
    _Th4 = xa_be_a64_emit(['add-i', 2, 1, 32], _Th3),
    _Th5 = xa_be_a64_emit_add_off(0, 28, 63392, 17, _Th4),
    _Th6 = xa_be_a64_emit(['cmp-r', 2, 0], _Th5),
    _Th7 = xa_be_a64_emit([bcond, "cs", Lerr], _Th6),
    _Th8 = xa_be_a64_emit_cold([lbl, Lerr], _Th7),
    _Th9 = xa_be_a64_emit_cold([bl, "rt_err_catch_depth"], _Th8),
    _Th10 = xa_be_a64_emit_cold([brk, 0], _Th9),
    _Th11 = xa_be_a64_emit([b, Lpush], _Th10),
    _Th12 = xa_be_a64_emit([lbl, Lzer], _Th11),
    _Th13 = xa_be_a64_emit_add_off(2, 28, 8704, 17, _Th12),
    _Th14 = xa_be_a64_emit([lbl, Lpush], _Th13),
    _Th15 = xa_be_a64_emit(['stp-off', 1, 29, 2, 0], _Th14),
    _Th16 = xa_be_a64_emit(['mov-rr', 0, 31], _Th15),
    _Th17 = xa_be_a64_emit(['adr-lbl', 16, Hlbl], _Th16),
    _Th18 = xa_be_a64_emit(['stp-off', 0, 16, 2, 2], _Th17),
    xa_be_a64_emit(['str-x', 2, 28, 208], _Th18).

%% Scalar FP & Conversions
%% Lower 3-address scalar FP binary ops (`l.fadd/fsub/fmul/fdiv`), promoting f32 through f64 to match x64 semantics.
xa_be_a64_emit_fpr_binop(FfOp, DstXloc, OpA, OpB, LocMap, Vmap, Fr, DataMap, St, Ety, F32P) ->
    Dx = xa_be_a64_op_fpr_id(DstXloc),
    AXloc = case (xa_air_v_op_tag(OpA) =:= var) of
        true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr);
        false -> nil
    end,
    BXloc = case (xa_air_v_op_tag(OpB) =:= var) of
        true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpB), LocMap, Vmap, Fr);
        false -> nil
    end,
    Ax = case (AXloc =:= nil orelse AXloc =:= []) of
        true -> -1;
        false -> xa_be_a64_op_fpr_id(AXloc)
    end,
    Bx = case (BXloc =:= nil orelse BXloc =:= []) of
        true -> -1;
        false -> xa_be_a64_op_fpr_id(BXloc)
    end,
    RD = case (Dx >= 0) of
        true -> Dx;
        false -> 30
    end,
    SameAb = ((Ax >= 0) andalso (Bx >= 0) andalso (Ax =:= Bx) andalso (xa_air_v_op_tag(OpA) =:= var)),
    Ra = case ((Ax >= 0) andalso (not al_truthy(F32P))) of
        true -> Ax;
        false -> case (RD =:= 30) of
            true -> 31;
            false -> 30
        end
    end,
    S0 = case ((Ax >= 0) andalso (not al_truthy(F32P))) of
        true -> St;
        false -> xa_be_a64_load_op_fpr_typed(OpA, Ety, Ra, LocMap, Vmap, Fr, DataMap, St)
    end,
    Rb = case al_truthy(SameAb) of
        true -> Ra;
        false -> case ((Bx >= 0) andalso (not al_truthy(F32P))) of
            true -> Bx;
            false -> case (Ra =:= 31) of
                true -> 30;
                false -> 31
            end
        end
    end,
    S1 = case (al_truthy(SameAb) orelse ((Bx >= 0) andalso (not al_truthy(F32P)))) of
        true -> S0;
        false -> xa_be_a64_load_op_fpr_typed(OpB, Ety, Rb, LocMap, Vmap, Fr, DataMap, S0)
    end,
    S2 = case al_truthy(F32P) of
        true ->
            S1a = xa_be_a64_emit(['fcvt-ds', Ra, Ra], S1),
            S1b = case al_truthy(SameAb) of
                true -> S1a;
                false -> xa_be_a64_emit(['fcvt-ds', Rb, Rb], S1a)
            end,
            _Th1 = S1b,
            _Th2 = xa_be_a64_emit([FfOp, RD, Ra, Rb], _Th1),
            xa_be_a64_emit(['fcvt-sd', RD, RD], _Th2);
        false -> xa_be_a64_emit([FfOp, RD, Ra, Rb], S1)
    end,
    xa_be_a64_store_fpr(DstXloc, RD, Fr, S2).

%% Find the allocated FPR of an AIR operand, or report that it needs materialization.
xa_be_a64_op_fpr_reg(Op, LocMap, Vmap, Fr) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true -> xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(Op), LocMap, Vmap, Fr));
        false -> -1
    end.

%% Feed allocated operands directly to FMADD or FMSUB (`sub-p` selects `fmsub-*`). Use d30/d31 for
%% missing inputs and borrow a third register only when all inputs and the result lack registers.
xa_be_a64_emit_fma_op(SubP, DstXloc, D0Ty, OpA, OpB, OpC, LocMap, Vmap, Fr, DataMap, St) ->
    F32P = (al_str(D0Ty) =:= "f32"),
    Ety = case al_truthy(F32P) of
        true -> "f32";
        false -> "f64"
    end,
    Opc = case (al_truthy(SubP) andalso al_truthy(F32P)) of
        true -> 'fmsub-s';
        false -> case al_truthy(SubP) of
            true -> 'fmsub-d';
            false -> case al_truthy(F32P) of
                true -> 'fmadd-s';
                false -> 'fmadd-d'
            end
        end
    end,
    Dx = xa_be_a64_op_fpr_id(DstXloc),
    Ax = xa_be_a64_op_fpr_reg(OpA, LocMap, Vmap, Fr),
    Bx = xa_be_a64_op_fpr_reg(OpB, LocMap, Vmap, Fr),
    Cx = xa_be_a64_op_fpr_reg(OpC, LocMap, Vmap, Fr),
    RD = case (Dx >= 0) of
        true -> Dx;
        false -> 30
    end,
    Ra = case (Ax >= 0) of
        true -> Ax;
        false -> 30
    end,
    Rb = case (Bx >= 0) of
        true -> Bx;
        false -> case (Ax < 0) of
            true -> 31;
            false -> 30
        end
    end,
    BorrowP = ((Cx < 0) andalso (Ax < 0) andalso (Bx < 0) andalso (Dx < 0)),
    Rc = case (Cx >= 0) of
        true -> Cx;
        false -> case ((Ax >= 0) andalso (Bx >= 0)) of
            true -> 30;
            false -> case ((Ax >= 0) orelse (Bx >= 0)) of
                true -> 31;
                false -> case al_truthy(BorrowP) of
                    true -> xa_be_a64_pick_fpr_temp([30, 31]);
                    false -> Dx
                end
            end
        end
    end,
    Tmp1 = xa_be_a64_fr_tmp1(Fr),
    S0 = case al_truthy(BorrowP) of
        true -> xa_be_a64_fpr_save_st(Fr, 29, Tmp1, Rc, St);
        false -> St
    end,
    S1 = case (Ax < 0) of
        true -> xa_be_a64_load_op_fpr_typed(OpA, Ety, Ra, LocMap, Vmap, Fr, DataMap, S0);
        false -> S0
    end,
    S2 = case (Bx < 0) of
        true -> xa_be_a64_load_op_fpr_typed(OpB, Ety, Rb, LocMap, Vmap, Fr, DataMap, S1);
        false -> S1
    end,
    S3 = case (Cx < 0) of
        true -> xa_be_a64_load_op_fpr_typed(OpC, Ety, Rc, LocMap, Vmap, Fr, DataMap, S2);
        false -> S2
    end,
    S4 = xa_be_a64_emit([Opc, RD, Ra, Rb, Rc], S3),
    S5 = case al_truthy(BorrowP) of
        true -> xa_be_a64_fpr_rest_st(Fr, Rc, 29, Tmp1, S4);
        false -> S4
    end,
    xa_be_a64_store_fpr(DstXloc, RD, Fr, S5).

%% Feed allocated operands directly to FMADD (`a * b + c`).
xa_be_a64_emit_fma(DstXloc, D0Ty, OpA, OpB, OpC, LocMap, Vmap, Fr, DataMap, St) ->
    xa_be_a64_emit_fma_op(nil, DstXloc, D0Ty, OpA, OpB, OpC, LocMap, Vmap, Fr, DataMap, St).

%% Convert directly from an allocated FP source, materializing only spilled or immediate operands.
xa_be_a64_emit_fcvt(Opc, Ety, Dst, Op, LocMap, Vmap, Fr, DataMap, St) ->
    Dx = xa_be_a64_op_fpr_id(Dst),
    Rd = case (Dx >= 0) of
        true -> Dx;
        false -> 30
    end,
    Sx = xa_be_a64_op_fpr_reg(Op, LocMap, Vmap, Fr),
    Rs = case (Sx >= 0) of
        true -> Sx;
        false -> Rd
    end,
    S0 = case (Sx >= 0) of
        true -> St;
        false -> xa_be_a64_load_op_fpr_typed(Op, Ety, Rs, LocMap, Vmap, Fr, DataMap, St)
    end,
    xa_be_a64_store_fpr(Dst, Rd, Fr, xa_be_a64_emit([Opc, Rd, Rs], S0)).

%% Widen the low 16 input bits with baseline FCVT, which preserves a NaN's sign and quieted payload.
% local
xa_be_a64_emit_f16_widen(Dst, Op, LocMap, Vmap, Fr, DataMap, St) ->
    Dx = xa_be_a64_op_fpr_id(Dst),
    Rd = case (Dx >= 0) of
        true -> Dx;
        false -> 30
    end,
    Sx = xa_be_a64_op_gpr_reg(Op, LocMap, Vmap, Fr),
    Rs = case (Sx >= 0) of
        true -> Sx;
        false -> 16
    end,
    S0 = case (Sx >= 0) of
        true -> St;
        false -> xa_be_a64_load_op_gpr(Op, Rs, LocMap, Vmap, Fr, nil, DataMap, St)
    end,
    _Th1 = S0,
    _Th2 = xa_be_a64_emit(['fmov-sx', Rd, Rs], _Th1),
    _Th3 = xa_be_a64_emit(['fcvt-sh', Rd, Rd], _Th2),
    xa_be_a64_store_fpr(Dst, Rd, Fr, _Th3).

%% Narrow with one IEEE rounding, replacing every unordered input with the positive canonical half NaN.
% local
xa_be_a64_emit_f16_narrow(Dst, Op, LocMap, Vmap, Fr, DataMap, St) ->
    Dx = xa_be_a64_op_gpr_id(Dst),
    Rd = case (Dx >= 0) of
        true -> Dx;
        false -> 16
    end,
    Rc = case (Rd =:= 17) of
        true -> 16;
        false -> 17
    end,
    Sx = xa_be_a64_op_fpr_reg(Op, LocMap, Vmap, Fr),
    Rs = case (Sx >= 0) of
        true -> Sx;
        false -> 30
    end,
    S0 = case (Sx >= 0) of
        true -> St;
        false -> xa_be_a64_load_op_fpr_typed(Op, "f32", Rs, LocMap, Vmap, Fr, DataMap, St)
    end,
    _Th1 = S0,
    _Th2 = xa_be_a64_emit(['fcmp-s', Rs, Rs], _Th1),
    _Th3 = xa_be_a64_emit(['fcvt-hs', 30, Rs], _Th2),
    _Th4 = xa_be_a64_emit(['v-umov-h', Rd, 30, 0], _Th3),
    _Th5 = xa_be_a64_emit([movz, Rc, 32256, 0], _Th4),
    _Th6 = xa_be_a64_emit([csel, Rd, Rc, Rd, "vs"], _Th5),
    xa_be_a64_store_gpr(Dst, Rd, _Th6).

%% Emit `fcmp-d` (promoting f32 operands via `fcvt-ds`) into NZCV flags and return the normalized predicate.
xa_be_a64_emit_fcmp_flags(Args, Valtbl, LocMap, Vmap, Fr, DataMap, St) ->
    HasPred = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')),
    Pred0 = case al_truthy(HasPred) of
        true -> string:lowercase(xa_air_v_op_arg1(al_car(Args)));
        false -> "eq"
    end,
    Pred = case (Pred0 =:= "==") of
        true -> "eq";
        false -> case (Pred0 =:= "!=") of
            true -> "une";
            false -> case (Pred0 =:= "<") of
                true -> "olt";
                false -> case (Pred0 =:= "<=") of
                    true -> "ole";
                    false -> case (Pred0 =:= ">") of
                        true -> "ogt";
                        false -> case (Pred0 =:= ">=") of
                            true -> "oge";
                            false -> Pred0
                        end
                    end
                end
            end
        end
    end,
    Rem = case al_truthy(HasPred) of
        true -> al_cdr(Args);
        false -> Args
    end,
    OpA = al_nth(0, Rem),
    OpB = al_nth(1, Rem),
    F32P = case xa_air_v_type_is_p(xa_air_v_op_type(OpA, Valtbl), "f32") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_v_type_is_p(xa_air_v_op_type(OpB, Valtbl), "f32")
    end,
    Ax = case (xa_air_v_op_tag(OpA) =:= var) of
        true -> xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr));
        false -> -1
    end,
    Bx = case (xa_air_v_op_tag(OpB) =:= var) of
        true -> xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpB), LocMap, Vmap, Fr));
        false -> -1
    end,
    La = case ((Ax >= 0) andalso (not al_truthy(F32P))) of
        true -> Ax;
        false -> 30
    end,
    Rb = case ((Bx >= 0) andalso (not al_truthy(F32P))) of
        true -> Bx;
        false -> 31
    end,
    S0 = case (La =:= 30) of
        true ->
            xa_be_a64_load_op_fpr_typed(
                OpA,
                case al_truthy(F32P) of
                    true -> "f32";
                    false -> "f64"
                end,
                30,
                LocMap,
                Vmap,
                Fr,
                DataMap,
                St
            );
        false -> St
    end,
    S0b = case al_truthy(F32P) of
        true -> xa_be_a64_emit(['fcvt-ds', 30, 30], S0);
        false -> S0
    end,
    S1 = case (Rb =:= 31) of
        true ->
            xa_be_a64_load_op_fpr_typed(
                OpB,
                case al_truthy(F32P) of
                    true -> "f32";
                    false -> "f64"
                end,
                31,
                LocMap,
                Vmap,
                Fr,
                DataMap,
                S0b
            );
        false -> S0b
    end,
    _Th1 = case al_truthy(F32P) of
        true -> xa_be_a64_emit(['fcvt-ds', 31, 31], S1);
        false -> S1
    end,
    _Th2 = xa_be_a64_emit(['fcmp-d', La, Rb], _Th1),
    al_cons(Pred, _Th2).

%% Map IEEE-754 float predicates representable by a single ARMv8 condition code after `fcmp-d` (all except `ueq`/`one`).
xa_be_a64_fcmp_single_cc(Pred) ->
    case ((Pred =:= "oeq") orelse (Pred =:= "eq")) of
        true -> "eq";
        false -> case ((Pred =:= "une") orelse (Pred =:= "ne")) of
            true -> "ne";
            false -> case ((Pred =:= "olt") orelse (Pred =:= "lt")) of
                true -> "mi";
                false -> case ((Pred =:= "ole") orelse (Pred =:= "le")) of
                    true -> "ls";
                    false -> case ((Pred =:= "ogt") orelse (Pred =:= "gt")) of
                        true -> "gt";
                        false -> case ((Pred =:= "oge") orelse (Pred =:= "ge")) of
                            true -> "ge";
                            false -> case (Pred =:= "ult") of
                                true -> "lt";
                                false -> case (Pred =:= "ule") of
                                    true -> "le";
                                    false -> case (Pred =:= "ugt") of
                                        true -> "hi";
                                        false -> case (Pred =:= "uge") of
                                            true -> "pl";
                                            false -> case (Pred =:= "ord") of
                                                true -> "vc";
                                                false -> case (Pred =:= "uno") of
                                                    true -> "vs";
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
    end.

%% Materialize an IEEE-754 floating-point comparison to 0/1 via `cset` (combining two `cset`s for `ueq`/`one`).
xa_be_a64_emit_fcmp(DstXloc, Args, Valtbl, LocMap, Vmap, Fr, DataMap, St) ->
    Res = xa_be_a64_emit_fcmp_flags(Args, Valtbl, LocMap, Vmap, Fr, DataMap, St),
    Pred = al_car(Res),
    S0 = al_cdr(Res),
    Dg = xa_be_a64_op_gpr_id(DstXloc),
    RD = case (Dg >= 0) of
        true -> Dg;
        false -> 16
    end,
    Cc1 = xa_be_a64_fcmp_single_cc(Pred),
    S1 = case (not (Cc1 =:= nil orelse Cc1 =:= [])) of
        true -> xa_be_a64_emit([cset, RD, Cc1], S0);
        false -> case (Pred =:= "ueq") of
            true -> _Th1 = S0,
            _Th2 = xa_be_a64_emit([cset, 17, "eq"], _Th1),
            _Th3 = xa_be_a64_emit([cset, RD, "vs"], _Th2),
            xa_be_a64_emit(['orr-r', RD, RD, 17], _Th3);
            false -> _Th1_1 = S0,
            _Th2_1 = xa_be_a64_emit([cset, 17, "mi"], _Th1_1),
            _Th3_1 = xa_be_a64_emit([cset, RD, "gt"], _Th2_1),
            xa_be_a64_emit(['orr-r', RD, RD, 17], _Th3_1)
        end
    end,
    xa_be_a64_store_gpr(DstXloc, RD, S1).

%% Parse leading decimal digits from `s` starting at `i` until `.` or end of string.
% local
xa_be_a64_parse_major_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true ->
                    xa_be_a64_parse_major_loop(
                        S,
                        al_wrap((I + 1)),
                        N,
                        al_wrap((al_wrap((Acc * 10)) + al_wrap((C - 48))))
                    );
                false -> Acc
            end
    end.

%% Extract the major version integer from a packed `major<<16|...` minos int or `"major.minor..."` string (default 17).
xa_be_a64_minos_major(V) ->
    case (V =:= nil orelse V =:= []) of
        true -> 17;
        false -> case is_number(V) of
            true -> case (V > 0) of
                true -> (V bsr 16);
                false -> 17
            end;
            false -> case (is_list(V) andalso (al_len(V) > 0)) of
                true -> xa_be_a64_parse_major_loop(V, 0, al_len(V), 0);
                false -> 17
            end
        end
    end.

%% Return `mt-opts` with slot 6 (`a64-lse-mode`: `'on` or `'off`) set when `lse-mode` is non-nil; else `mo` unchanged.
xa_be_a64_mt_opts_with_lse(Mo, LseMode) ->
    case (LseMode =:= nil orelse LseMode =:= []) of
        true -> Mo;
        false ->
            StrictC = case (is_list(Mo) andalso Mo =/= []) of
                true -> xa_nth_safe(7, Mo);
                false -> nil
            end,
            DpMode = case (is_list(Mo) andalso Mo =/= []) of
                true -> xa_nth_safe(8, Mo);
                false -> nil
            end,
            Base = [
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(0, Mo);
                    false -> nil
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(1, Mo);
                    false -> nil
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(2, Mo);
                    false -> nil
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(3, Mo);
                    false -> ""
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(4, Mo);
                    false -> 0
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(5, Mo);
                    false -> 0
                end,
                case (LseMode =:= off) of
                    true -> off;
                    false -> on
                end
            ],
            case (not (DpMode =:= nil orelse DpMode =:= [])) of
                true -> xa_append_fast(Base, [StrictC, DpMode]);
                false -> case (StrictC =:= nil orelse StrictC =:= []) of
                    true -> Base;
                    false -> xa_append_fast(Base, [StrictC])
                end
            end
    end.

%% Return `mt-opts` with slot 8 (`a64-dotprod-mode`: `'on` or `'off`) set when `dp-mode` is non-nil; else `mo`.
xa_be_a64_mt_opts_with_dotprod(Mo, DpMode) ->
    case (DpMode =:= nil orelse DpMode =:= []) of
        true -> Mo;
        false ->
            [
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(0, Mo);
                    false -> nil
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(1, Mo);
                    false -> nil
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(2, Mo);
                    false -> nil
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(3, Mo);
                    false -> ""
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(4, Mo);
                    false -> 0
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(5, Mo);
                    false -> 0
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(6, Mo);
                    false -> nil
                end,
                case (is_list(Mo) andalso Mo =/= []) of
                    true -> xa_nth_safe(7, Mo);
                    false -> nil
                end,
                case (DpMode =:= off) of
                    true -> off;
                    false -> on
                end
            ]
    end.

%% Return `cmod` with ARMv8.2-A `+dotprod` override (`'on`/`'off`) stored in `mt-opts` slot 8 when `dp-mode` is non-nil.
xa_be_a64_cmod_with_dotprod(Cmod, DpMode) ->
    case ((DpMode =:= nil orelse DpMode =:= []) orelse (Cmod =:= nil orelse Cmod =:= [])) of
        true -> Cmod;
        false ->
            Cf = xa_cmod_cflags(Cmod),
            Mo1 = xa_be_a64_mt_opts_with_dotprod(xa_cmod_mt_opts(Cmod), DpMode),
            xa_cmod_set_cflags(Cmod, xa_cflags_with_mt(Cf, Mo1))
    end.

%% Return `cmod` with ARMv8.1-A LSE override (`'on`/`'off`) stored in `mt-opts` slot 6 when `lse-mode` is non-nil.
xa_be_a64_cmod_with_lse(Cmod, LseMode) ->
    case ((LseMode =:= nil orelse LseMode =:= []) orelse (Cmod =:= nil orelse Cmod =:= [])) of
        true -> Cmod;
        false ->
            Cf = xa_cmod_cflags(Cmod),
            Mo1 = xa_be_a64_mt_opts_with_lse(xa_cmod_mt_opts(Cmod), LseMode),
            xa_cmod_set_cflags(Cmod, xa_cflags_with_mt(Cf, Mo1))
    end.

%% Return true when `cmod` should emit ARMv8.1-A LSE atomics (explicit `--a64-lse`/`--no-a64-lse`, else auto on
%% Darwin, iOS-sim, and iOS with `minos >= 16`; iOS `< 16` and Linux/Android default to ARMv8.0 LL/SC).
xa_be_a64_use_lse_p(Cmod) ->
    case (Cmod =:= nil orelse Cmod =:= []) of
        true -> nil;
        false ->
            Mo = xa_cmod_mt_opts(Cmod),
            Mode = case (is_list(Mo) andalso Mo =/= []) of
                true -> xa_nth_safe(6, Mo);
                false -> nil
            end,
            case (Mode =:= off) of
                true -> nil;
                false -> case (not (Mode =:= nil orelse Mode =:= [])) of
                    true -> true;
                    false -> Td = xa_cmod_target_desc(Cmod),
                    case (Td =:= nil orelse Td =:= []) of
                        true -> nil;
                        false ->
                            Os = xa_tgt_os(Td),
                            case ((Os =:= "darwin") orelse (Os =:= "ios-sim")) of
                                true -> true;
                                false -> case (Os =:= "ios") of
                                    true -> (xa_be_a64_minos_major(
    case (is_list(Mo) andalso Mo =/= []) of
        true -> xa_nth_safe(4, Mo);
        false -> nil
    end
) >= 16);
                                    false -> nil
                                end
                            end
                    end
                end
            end
    end.

%% Scan argv tail after `--` for `--a64-lse` (`'on`) / `--no-a64-lse` (`'off`), skipping value-taking object flags;
%% last flag wins, else `nil`.
xa_be_a64_cli_lse_after_dd_p(Argv, SeenDd, Mode) ->
    case (not (is_list(Argv) andalso Argv =/= [])) of
        true -> Mode;
        false ->
            A = al_car(Argv),
            Rest = al_cdr(Argv),
            case (not al_truthy(SeenDd)) of
                true -> xa_be_a64_cli_lse_after_dd_p(Rest, (A =:= "--"), Mode);
                false -> case (A =:= "--a64-lse") of
                    true -> xa_be_a64_cli_lse_after_dd_p(Rest, true, on);
                    false -> case (A =:= "--no-a64-lse") of
                        true -> xa_be_a64_cli_lse_after_dd_p(Rest, true, off);
                        false -> case al_truthy(xa_ffi_cli_obj_val_flag_p(A)) of
                            true -> case (is_list(Rest) andalso Rest =/= []) of
                                true -> xa_be_a64_cli_lse_after_dd_p(al_cdr(Rest), true, Mode);
                                false -> Mode
                            end;
                            false -> xa_be_a64_cli_lse_after_dd_p(Rest, true, Mode)
                        end
                    end
                end
            end
    end.

%% Return `'on`, `'off`, or `nil` based on `--a64-lse` / `--no-a64-lse` after `--` in compiler process argv.
% !caps: (!io !try)
xa_be_a64_cli_lse_p() ->
    R = al_try(fun() -> sys_argv() end),
    case ((al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1))) of
        true -> xa_be_a64_cli_lse_after_dd_p(al_cdr(al_at(R, 1)), nil, nil);
        false -> nil
    end.

%% Scan argv tail after `--` for `--a64-dotprod` (`'on`) / `--no-a64-dotprod` (`'off`), skipping value flags.
% local
xa_be_a64_cli_dp_after_dd_p(Argv, SeenDd, Mode) ->
    case (not (is_list(Argv) andalso Argv =/= [])) of
        true -> Mode;
        false ->
            A = al_car(Argv),
            Rest = al_cdr(Argv),
            case (not al_truthy(SeenDd)) of
                true -> xa_be_a64_cli_dp_after_dd_p(Rest, (A =:= "--"), Mode);
                false -> case (A =:= "--a64-dotprod") of
                    true -> xa_be_a64_cli_dp_after_dd_p(Rest, true, on);
                    false -> case (A =:= "--no-a64-dotprod") of
                        true -> xa_be_a64_cli_dp_after_dd_p(Rest, true, off);
                        false -> case al_truthy(xa_ffi_cli_obj_val_flag_p(A)) of
                            true -> case (is_list(Rest) andalso Rest =/= []) of
                                true -> xa_be_a64_cli_dp_after_dd_p(al_cdr(Rest), true, Mode);
                                false -> Mode
                            end;
                            false -> xa_be_a64_cli_dp_after_dd_p(Rest, true, Mode)
                        end
                    end
                end
            end
    end.

%% Return `'on`, `'off`, or `nil` based on `--a64-dotprod` / `--no-a64-dotprod` after `--` in compiler process argv.
% !caps: (!io !try)
xa_be_a64_cli_dotprod_p() ->
    R = al_try(fun() -> sys_argv() end),
    case ((al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1))) of
        true -> xa_be_a64_cli_dp_after_dd_p(al_cdr(al_at(R, 1)), nil, nil);
        false -> nil
    end.

%% Return true when AArch64 ARMv8.2-A `+dotprod` `sdot` should be emitted (pure: OFF by default on every AArch64
%% target, including Apple iOS/macOS, enabled only when explicit `--a64-dotprod` sets `mt-opts` slot 8).
xa_be_a64_use_dotprod_p(Cmod) ->
    case (Cmod =:= nil orelse Cmod =:= []) of
        true -> nil;
        false ->
            Mo = xa_cmod_mt_opts(Cmod),
            Mode = case (is_list(Mo) andalso Mo =/= []) of
                true -> xa_nth_safe(8, Mo);
                false -> nil
            end,
            ((not (Mode =:= nil orelse Mode =:= [])) andalso (not (Mode =:= off)))
    end.

%% Select the width-specific ARMv8.1-A LSE opcode for `kind` (`"cas"`, `"xadd"`, or `"xchg"`) and `mty`.
% local
xa_be_a64_lse_op(Kind, Mty) ->
    case (Kind =:= "cas") of
        true -> case ((Mty =:= "b1") orelse (Mty =:= "i8")) of
            true -> 'casal-b';
            false -> case (Mty =:= "i16") of
                true -> 'casal-h';
                false -> case ((Mty =:= "i32") orelse (Mty =:= "f32")) of
                    true -> 'casal-w';
                    false -> 'casal-x'
                end
            end
        end;
        false -> case (Kind =:= "xadd") of
            true -> case ((Mty =:= "b1") orelse (Mty =:= "i8")) of
                true -> 'ldaddal-b';
                false -> case (Mty =:= "i16") of
                    true -> 'ldaddal-h';
                    false -> case ((Mty =:= "i32") orelse (Mty =:= "f32")) of
                        true -> 'ldaddal-w';
                        false -> 'ldaddal-x'
                    end
                end
            end;
            false -> case ((Mty =:= "b1") orelse (Mty =:= "i8")) of
                true -> 'swpal-b';
                false -> case (Mty =:= "i16") of
                    true -> 'swpal-h';
                    false -> case ((Mty =:= "i32") orelse (Mty =:= "f32")) of
                        true -> 'swpal-w';
                        false -> 'swpal-x'
                    end
                end
            end
        end
    end.

%% Lower atomic `cas`, `xadd`, or `xchg` via single-instruction ARMv8.1-A LSE (`casal`/`ldaddal`/`swpal`).
% local
xa_be_a64_emit_atomic_lse(Kind, Mty, Dsts, Args, LocMap, Vmap, Fr, DataMap, St) ->
    OpBase = al_nth(0, Args),
    OpOff = al_nth(1, Args),
    IsCas = (Kind =:= "cas"),
    OpOld = case al_truthy(IsCas) of
        true -> al_nth(2, Args);
        false -> nil
    end,
    OpVal = case al_truthy(IsCas) of
        true -> al_nth(3, Args);
        false -> al_nth(2, Args)
    end,
    D0Xloc = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> xa_be_a64_vreg_loc(xa_air_v_dst_name(al_nth(0, Dsts)), LocMap, Vmap, Fr);
        false -> nil
    end,
    D1Xloc = case (al_truthy(IsCas) andalso (xa_list_len(Dsts) >= 2)) of
        true -> xa_be_a64_vreg_loc(xa_air_v_dst_name(al_nth(1, Dsts)), LocMap, Vmap, Fr);
        false -> nil
    end,
    Bg = case (xa_air_v_op_tag(OpBase) =:= var) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpBase), LocMap, Vmap, Fr));
        false -> -1
    end,
    Og = case (xa_air_v_op_tag(OpOff) =:= var) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpOff), LocMap, Vmap, Fr));
        false -> -1
    end,
    Oldg = case (al_truthy(IsCas) andalso (xa_air_v_op_tag(OpOld) =:= var)) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpOld), LocMap, Vmap, Fr));
        false -> -1
    end,
    Vg = case (xa_air_v_op_tag(OpVal) =:= var) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpVal), LocMap, Vmap, Fr));
        false -> -1
    end,
    F0 = case (Bg >= 0) of
        true -> [Bg];
        false -> nil
    end,
    F1 = case (Og >= 0) of
        true -> al_cons(Og, F0);
        false -> F0
    end,
    F2 = case (Oldg >= 0) of
        true -> al_cons(Oldg, F1);
        false -> F1
    end,
    ForbIn = case (Vg >= 0) of
        true -> al_cons(Vg, F2);
        false -> F2
    end,
    T0 = xa_be_a64_pick_gpr_temp(ForbIn),
    T1 = xa_be_a64_pick_gpr_temp(al_cons(T0, ForbIn)),
    T2 = xa_be_a64_pick_gpr_temp([T1 | al_cons(T0, ForbIn)]),
    Tmp0 = xa_be_a64_fr_tmp0(Fr),
    Tmp1 = xa_be_a64_fr_tmp1(Fr),
    Tmp2 = xa_be_a64_fr_tmp2(Fr),
    Tmp3 = xa_be_a64_fr_tmp3(Fr),
    LseOp = xa_be_a64_lse_op(Kind, Mty),
    S0 = begin
        _Th1 = St,
        _Th2 = xa_be_a64_emit_store_off(x, T0, 29, Tmp0, 17, _Th1),
        _Th3 = xa_be_a64_emit_store_off(x, T1, 29, Tmp1, 17, _Th2),
        xa_be_a64_emit_store_off(x, T2, 29, Tmp2, 17, _Th3)
    end,
    S1 = case (Mty =:= "f32") of
        true -> _Th1_1 = S0,
        _Th2_1 = xa_be_a64_load_op_fpr_typed(OpVal, "f32", 30, LocMap, Vmap, Fr, DataMap, _Th1_1),
        xa_be_a64_emit(['fmov-xs', T0, 30], _Th2_1);
        false -> case (Mty =:= "f64") of
            true -> _Th1_2 = S0,
            _Th2_2 = xa_be_a64_load_op_fpr(OpVal, 30, LocMap, Vmap, Fr, DataMap, _Th1_2),
            xa_be_a64_emit(['fmov-xd', T0, 30], _Th2_2);
            false -> xa_be_a64_load_op_gpr(OpVal, T0, LocMap, Vmap, Fr, nil, DataMap, S0)
        end
    end,
    S1b = case (Mty =:= "b1") of
        true ->
            _Th1_3 = S1,
            _Th2_3 = xa_be_a64_emit(['cmp-i', T0, 0], _Th1_3),
            xa_be_a64_emit([cset, T0, "ne"], _Th2_3);
        false -> S1
    end,
    S2 = case al_truthy(IsCas) of
        true ->
            StO = case (Mty =:= "f32") of
                true -> _Th1_4 = S1b,
                _Th2_4 = xa_be_a64_load_op_fpr_typed(OpOld, "f32", 30, LocMap, Vmap, Fr, DataMap, _Th1_4),
                xa_be_a64_emit(['fmov-xs', T1, 30], _Th2_4);
                false -> case (Mty =:= "f64") of
                    true -> _Th1_5 = S1b,
                    _Th2_5 = xa_be_a64_load_op_fpr(OpOld, 30, LocMap, Vmap, Fr, DataMap, _Th1_5),
                    xa_be_a64_emit(['fmov-xd', T1, 30], _Th2_5);
                    false -> xa_be_a64_load_op_gpr(OpOld, T1, LocMap, Vmap, Fr, nil, DataMap, S1b)
                end
            end,
            case (Mty =:= "b1") of
                true -> _Th1_6 = StO,
                _Th2_6 = xa_be_a64_emit(['cmp-i', T1, 0], _Th1_6),
                xa_be_a64_emit([cset, T1, "ne"], _Th2_6);
                false -> case (Mty =:= "i8") of
                    true -> xa_be_a64_emit(['and-bm', T1, T1, 0, 7], StO);
                    false -> case (Mty =:= "i16") of
                        true -> xa_be_a64_emit(['and-bm', T1, T1, 0, 15], StO);
                        false -> case ((Mty =:= "i32") orelse (Mty =:= "f32")) of
                            true -> xa_be_a64_emit(['and-bm', T1, T1, 0, 31], StO);
                            false -> StO
                        end
                    end
                end
            end;
        false -> S1b
    end,
    S3 = xa_be_a64_emit_addr_add(T2, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, S2),
    S4 = case al_truthy(IsCas) of
        true ->
            _Th1_7 = S3,
            _Th2_7 = xa_be_a64_emit(['mov-rr', 16, T1], _Th1_7),
            _Th3_1 = xa_be_a64_emit([LseOp, 16, T0, T2], _Th2_7),
            _Th4 = xa_be_a64_emit(['cmp-r', 16, T1], _Th3_1),
            xa_be_a64_emit([cset, 17, "eq"], _Th4);
        false -> xa_be_a64_emit([LseOp, T0, 16, T2], S3)
    end,
    S5a = begin
        _Th1_8 = S4,
        _Th2_8 = xa_be_a64_emit(['mov-rr', T2, 16], _Th1_8),
        xa_be_a64_emit_store_off(x, T2, 29, Tmp3, 16, _Th2_8)
    end,
    S5b = case al_truthy(IsCas) of
        true ->
            _Th1_9 = S5a,
            _Th2_9 = xa_be_a64_emit(['mov-rr', T2, 17], _Th1_9),
            _Th3_2 = xa_be_a64_emit_load_off(x, T0, 29, Tmp0, 17, _Th2_9),
            xa_be_a64_emit_store_off(x, T2, 29, Tmp0, 17, _Th3_2);
        false -> xa_be_a64_emit_load_off(x, T0, 29, Tmp0, 17, S5a)
    end,
    S5 = begin
        _Th1_10 = S5b,
        _Th2_10 = xa_be_a64_emit_load_off(x, T1, 29, Tmp1, 17, _Th1_10),
        xa_be_a64_emit_load_off(x, T2, 29, Tmp2, 17, _Th2_10)
    end,
    S6 = case (D0Xloc =:= nil orelse D0Xloc =:= []) of
        true -> S5;
        false ->
            Sr = xa_be_a64_emit_load_off(x, 16, 29, Tmp3, 17, S5),
            case (Mty =:= "f32") of
                true -> _Th1_11 = Sr,
                _Th2_11 = xa_be_a64_emit(['fmov-sx', 30, 16], _Th1_11),
                xa_be_a64_store_fpr(D0Xloc, 30, Fr, _Th2_11);
                false -> case (Mty =:= "f64") of
                    true -> _Th1_12 = Sr,
                    _Th2_12 = xa_be_a64_emit(['fmov-dx', 30, 16], _Th1_12),
                    xa_be_a64_store_fpr(D0Xloc, 30, Fr, _Th2_12);
                    false -> _Th1_13 = Sr,
                    _Th2_13 = xa_be_a64_wrap_reg_width(16, Mty, (not (Mty =:= "b1")), _Th1_13),
                    xa_be_a64_store_gpr(D0Xloc, 16, _Th2_13)
                end
            end
    end,
    case (D1Xloc =:= nil orelse D1Xloc =:= []) of
        true -> S6;
        false ->
            _Th1_14 = S6,
            _Th2_14 = xa_be_a64_emit_load_off(x, 16, 29, Tmp0, 17, _Th1_14),
            xa_be_a64_store_gpr(D1Xloc, 16, _Th2_14)
    end.

%% Atomic ops (<64b or 64b via ARMv8.1-A LSE when active, else baseline ARMv8.0 ldaxr/stlxr).
xa_be_a64_emit_atomic(Kind, Mty, Dsts, Args, LocMap, Vmap, Fr, DataMap, St) ->
    case al_truthy(xa_be_a64_use_lse_p(al_nth(2, St))) of
        true -> xa_be_a64_emit_atomic_lse(Kind, Mty, Dsts, Args, LocMap, Vmap, Fr, DataMap, St);
        false ->
            OpBase = al_nth(0, Args),
            OpOff = al_nth(1, Args),
            IsCas = (Kind =:= "cas"),
            IsXadd = (Kind =:= "xadd"),
            OpOld = case al_truthy(IsCas) of
                true -> al_nth(2, Args);
                false -> nil
            end,
            OpVal = case al_truthy(IsCas) of
                true -> al_nth(3, Args);
                false -> al_nth(2, Args)
            end,
            D0Xloc = case (is_list(Dsts) andalso Dsts =/= []) of
                true -> xa_be_a64_vreg_loc(xa_air_v_dst_name(al_nth(0, Dsts)), LocMap, Vmap, Fr);
                false -> nil
            end,
            D1Xloc = case (al_truthy(IsCas) andalso (xa_list_len(Dsts) >= 2)) of
                true -> xa_be_a64_vreg_loc(xa_air_v_dst_name(al_nth(1, Dsts)), LocMap, Vmap, Fr);
                false -> nil
            end,
            Bg = case (xa_air_v_op_tag(OpBase) =:= var) of
                true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpBase), LocMap, Vmap, Fr));
                false -> -1
            end,
            Og = case (xa_air_v_op_tag(OpOff) =:= var) of
                true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpOff), LocMap, Vmap, Fr));
                false -> -1
            end,
            Oldg = case (al_truthy(IsCas) andalso (xa_air_v_op_tag(OpOld) =:= var)) of
                true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpOld), LocMap, Vmap, Fr));
                false -> -1
            end,
            Vg = case (xa_air_v_op_tag(OpVal) =:= var) of
                true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpVal), LocMap, Vmap, Fr));
                false -> -1
            end,
            F0 = case (Bg >= 0) of
                true -> [Bg];
                false -> nil
            end,
            F1 = case (Og >= 0) of
                true -> al_cons(Og, F0);
                false -> F0
            end,
            F2 = case (Oldg >= 0) of
                true -> al_cons(Oldg, F1);
                false -> F1
            end,
            ForbIn = case (Vg >= 0) of
                true -> al_cons(Vg, F2);
                false -> F2
            end,
            T0 = xa_be_a64_pick_gpr_temp(ForbIn),
            T1 = xa_be_a64_pick_gpr_temp(al_cons(T0, ForbIn)),
            T2 = xa_be_a64_pick_gpr_temp([T1 | al_cons(T0, ForbIn)]),
            T3 = xa_be_a64_pick_gpr_temp([T2 | [T1 | al_cons(T0, ForbIn)]]),
            Tmp0 = xa_be_a64_fr_tmp0(Fr),
            Tmp1 = xa_be_a64_fr_tmp1(Fr),
            Tmp2 = xa_be_a64_fr_tmp2(Fr),
            Tmp3 = xa_be_a64_fr_tmp3(Fr),
            LdaxrOp = case ((Mty =:= "b1") orelse (Mty =:= "i8")) of
                true -> 'ldaxr-b';
                false -> case (Mty =:= "i16") of
                    true -> 'ldaxr-h';
                    false -> case ((Mty =:= "i32") orelse (Mty =:= "f32")) of
                        true -> 'ldaxr-w';
                        false -> 'ldaxr-x'
                    end
                end
            end,
            StlxrOp = case ((Mty =:= "b1") orelse (Mty =:= "i8")) of
                true -> 'stlxr-b';
                false -> case (Mty =:= "i16") of
                    true -> 'stlxr-h';
                    false -> case ((Mty =:= "i32") orelse (Mty =:= "f32")) of
                        true -> 'stlxr-w';
                        false -> 'stlxr-x'
                    end
                end
            end,
            LloopR = xa_be_a64_new_lbl(".Latlp_", St),
            Lloop = al_car(LloopR),
            LfailR = xa_be_a64_new_lbl(".Latfl_", al_cdr(LloopR)),
            Lfail = al_car(LfailR),
            LdoneR = xa_be_a64_new_lbl(".Latdn_", al_cdr(LfailR)),
            Ldone = al_car(LdoneR),
            S0 = begin
                _Th1 = al_cdr(LdoneR),
                _Th2 = xa_be_a64_emit(['stp-pre', T2, T3, 31, -2], _Th1),
                _Th3 = xa_be_a64_emit_store_off(x, T0, 29, Tmp0, 17, _Th2),
                xa_be_a64_emit_store_off(x, T1, 29, Tmp1, 17, _Th3)
            end,
            S1 = case (Mty =:= "f32") of
                true -> _Th1_1 = S0,
                _Th2_1 = xa_be_a64_load_op_fpr_typed(OpVal, "f32", 30, LocMap, Vmap, Fr, DataMap, _Th1_1),
                xa_be_a64_emit(['fmov-xs', T0, 30], _Th2_1);
                false -> case (Mty =:= "f64") of
                    true -> _Th1_2 = S0,
                    _Th2_2 = xa_be_a64_load_op_fpr(OpVal, 30, LocMap, Vmap, Fr, DataMap, _Th1_2),
                    xa_be_a64_emit(['fmov-xd', T0, 30], _Th2_2);
                    false -> xa_be_a64_load_op_gpr(OpVal, T0, LocMap, Vmap, Fr, nil, DataMap, S0)
                end
            end,
            S1b = case (Mty =:= "b1") of
                true ->
                    _Th1_3 = S1,
                    _Th2_3 = xa_be_a64_emit(['cmp-i', T0, 0], _Th1_3),
                    xa_be_a64_emit([cset, T0, "ne"], _Th2_3);
                false -> S1
            end,
            S2 = case al_truthy(IsCas) of
                true ->
                    StO = case (Mty =:= "f32") of
                        true -> _Th1_4 = S1b,
                        _Th2_4 = xa_be_a64_load_op_fpr_typed(OpOld, "f32", 30, LocMap, Vmap, Fr, DataMap, _Th1_4),
                        xa_be_a64_emit(['fmov-xs', T1, 30], _Th2_4);
                        false -> case (Mty =:= "f64") of
                            true -> _Th1_5 = S1b,
                            _Th2_5 = xa_be_a64_load_op_fpr(OpOld, 30, LocMap, Vmap, Fr, DataMap, _Th1_5),
                            xa_be_a64_emit(['fmov-xd', T1, 30], _Th2_5);
                            false -> xa_be_a64_load_op_gpr(OpOld, T1, LocMap, Vmap, Fr, nil, DataMap, S1b)
                        end
                    end,
                    case (Mty =:= "b1") of
                        true -> _Th1_6 = StO,
                        _Th2_6 = xa_be_a64_emit(['cmp-i', T1, 0], _Th1_6),
                        xa_be_a64_emit([cset, T1, "ne"], _Th2_6);
                        false -> case (Mty =:= "i8") of
                            true -> xa_be_a64_emit(['and-bm', T1, T1, 0, 7], StO);
                            false -> case (Mty =:= "i16") of
                                true -> xa_be_a64_emit(['and-bm', T1, T1, 0, 15], StO);
                                false -> case ((Mty =:= "i32") orelse (Mty =:= "f32")) of
                                    true -> xa_be_a64_emit(['and-bm', T1, T1, 0, 31], StO);
                                    false -> StO
                                end
                            end
                        end
                    end;
                false -> S1b
            end,
            S3 = begin
                _Th1_7 = S2,
                _Th2_7 = xa_be_a64_emit_addr_add(T2, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, _Th1_7),
                _Th3_1 = xa_be_a64_emit([lbl, Lloop], _Th2_7),
                xa_be_a64_emit([LdaxrOp, 16, T2], _Th3_1)
            end,
            S4 = case al_truthy(IsCas) of
                true -> _Th1_8 = S3,
                _Th2_8 = xa_be_a64_emit(['cmp-r', 16, T1], _Th1_8),
                _Th3_2 = xa_be_a64_emit([bcond, "ne", Lfail], _Th2_8),
                xa_be_a64_emit(['mov-rr', 17, T0], _Th3_2);
                false -> case al_truthy(IsXadd) of
                    true -> xa_be_a64_emit(['add-r', 17, 16, T0], S3);
                    false -> xa_be_a64_emit(['mov-rr', 17, T0], S3)
                end
            end,
            S5 = begin
                _Th1_9 = S4,
                _Th2_9 = xa_be_a64_emit([StlxrOp, T3, 17, T2], _Th1_9),
                _Th3_3 = xa_be_a64_emit([cbnz, T3, Lloop], _Th2_9),
                _Th4 = xa_be_a64_emit([movz, 17, 1, 0], _Th3_3),
                _Th5 = xa_be_a64_emit([b, Ldone], _Th4),
                _Th6 = xa_be_a64_emit([lbl, Lfail], _Th5),
                _Th7 = xa_be_a64_emit([clrex], _Th6),
                _Th8 = xa_be_a64_emit([movz, 17, 0, 0], _Th7),
                _Th9 = xa_be_a64_emit([lbl, Ldone], _Th8),
                _Th10 = xa_be_a64_emit(['dmb-ish'], _Th9),
                _Th11 = xa_be_a64_emit(['ldp-post', T2, T3, 31, 2], _Th10),
                _Th12 = xa_be_a64_emit(['mov-rr', T0, 16], _Th11),
                _Th13 = xa_be_a64_emit(['mov-rr', T1, 17], _Th12),
                _Th14 = xa_be_a64_emit_store_off(x, T0, 29, Tmp3, 17, _Th13),
                _Th15 = xa_be_a64_emit_load_off(x, T0, 29, Tmp0, 17, _Th14),
                _Th16 = xa_be_a64_emit_store_off(x, T1, 29, Tmp0, 17, _Th15),
                xa_be_a64_emit_load_off(x, T1, 29, Tmp1, 17, _Th16)
            end,
            S6 = case (D0Xloc =:= nil orelse D0Xloc =:= []) of
                true -> S5;
                false ->
                    Sr = begin
                        _Th1_10 = S5,
                        xa_be_a64_emit_load_off(x, 16, 29, Tmp3, 17, _Th1_10)
                    end,
                    case (Mty =:= "f32") of
                        true -> _Th1_11 = Sr,
                        _Th2_10 = xa_be_a64_emit(['fmov-sx', 30, 16], _Th1_11),
                        xa_be_a64_store_fpr(D0Xloc, 30, Fr, _Th2_10);
                        false -> case (Mty =:= "f64") of
                            true -> _Th1_12 = Sr,
                            _Th2_11 = xa_be_a64_emit(['fmov-dx', 30, 16], _Th1_12),
                            xa_be_a64_store_fpr(D0Xloc, 30, Fr, _Th2_11);
                            false -> _Th1_13 = Sr,
                            _Th2_12 = xa_be_a64_wrap_reg_width(16, Mty, (not (Mty =:= "b1")), _Th1_13),
                            xa_be_a64_store_gpr(D0Xloc, 16, _Th2_12)
                        end
                    end
            end,
            case (D1Xloc =:= nil orelse D1Xloc =:= []) of
                true -> S6;
                false ->
                    _Th1_14 = S6,
                    _Th2_13 = xa_be_a64_emit_load_off(x, 16, 29, Tmp0, 17, _Th1_14),
                    xa_be_a64_store_gpr(D1Xloc, 16, _Th2_13)
            end
    end.

%% SIMD: AIR-L `v.*` ops lower to AArch64 AdvSIMD (NEON). Vector operands stay in their allocated V registers;
%% v30/v31 (never allocated) stage spilled operands and results, x16/x17 are the GPR scratch. Every vector is at
%% most 16 bytes (wider ones fail closed in xa-be-a64-v-chk-inst). 4- and 8-byte vectors use the 64-bit
%% arrangement (i64/f64 lanes always 2D) and lanes past a vector's own are don't-care. Forms without a NEON
%% instruction (i64 multiply, most horizontal reductions) keep the lane-by-lane emulation on [x29+tmp0..tmp2].
%% Decode an AIR `(vec elem lanes)` type into `(elem-type lanes elem-bytes total-bytes)`.
xa_be_a64_vec_info(Vty) ->
    case ((is_list(Vty) andalso Vty =/= []) andalso (al_car(Vty) =:= vec)) of
        true ->
            Ety = al_str(al_nth(1, Vty)),
            Lanes = al_nth(2, Vty),
            Eb = xa_air_scalar_type_bytes(Ety),
            [Ety, Lanes, Eb, al_wrap((Lanes * Eb))];
        false -> ["f64", 2, 8, 16]
    end.

%% NEON arrangement of an AIR vector type: the Q form for vectors over 8 bytes, the 64-bit form otherwise (i64/f64
%% lanes are always 2D, whose second lane a narrower vector ignores).
xa_be_a64_v_arr_of(Vty) ->
    Vi = xa_be_a64_vec_info(Vty),
    Eb = al_nth(2, Vi),
    Q = (al_nth(3, Vi) > 8),
    case (Eb =:= 1) of
        true -> case al_truthy(Q) of
            true -> b16;
            false -> b8
        end;
        false -> case (Eb =:= 2) of
            true -> case al_truthy(Q) of
                true -> h8;
                false -> h4
            end;
            false -> case (Eb =:= 4) of
                true -> case al_truthy(Q) of
                    true -> s4;
                    false -> s2
                end;
                false -> d2
            end
        end
    end.

%% Load/store width kind for a vector's bytes (4 -> S, 8 -> D, else Q: the 4/8/16-byte forms the backends share).
xa_be_a64_v_mem_wk(Vty) ->
    Tb = al_nth(3, xa_be_a64_vec_info(Vty)),
    case (Tb =< 4) of
        true -> s;
        false -> case (Tb =< 8) of
            true -> d;
            false -> q
        end
    end.

%% V register holding a vector operand: its allocated register, else `scratch` after loading it. Returns (reg . st).
xa_be_a64_v_src(Op, Scratch, LocMap, Vmap, Fr, DataMap, St) ->
    R = xa_be_a64_op_fpr_reg(Op, LocMap, Vmap, Fr),
    case (R >= 0) of
        true -> al_cons(R, St);
        false -> al_cons(Scratch, xa_be_a64_load_op_fpr(Op, Scratch, LocMap, Vmap, Fr, DataMap, St))
    end.

%% Register a vector result is computed into: its allocated V register, else `scratch` (see xa-be-a64-v-put).
xa_be_a64_v_dst_reg(D0Xloc, Scratch) ->
    Dx = xa_be_a64_op_fpr_id(D0Xloc),
    case (Dx >= 0) of
        true -> Dx;
        false -> Scratch
    end.

%% Move a result computed in V register `reg` to its destination unless it already is that register.
xa_be_a64_v_put(D0Xloc, Reg, Fr, St) ->
    case (xa_be_a64_op_fpr_id(D0Xloc) =:= Reg) of
        true -> St;
        false -> xa_be_a64_store_fpr(D0Xloc, Reg, Fr, St)
    end.

%% GPR id of an AIR operand when it is a GPR-resident variable, else -1.
xa_be_a64_op_gpr_reg(Op, LocMap, Vmap, Fr) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(Op), LocMap, Vmap, Fr));
        false -> -1
    end.

%% Resolve a `v.load`/`v.store` address: `(base disp nil)` for a GPR base plus an immediate offset, `(base nil off)`
%% for a GPR base and GPR offset, else the sum computed into x16 as `(16 0 nil)`. Returns (form . st).
xa_be_a64_v_addr(OpBase, OpOff, LocMap, Vmap, Fr, DataMap, St) ->
    Bg = xa_be_a64_op_gpr_reg(OpBase, LocMap, Vmap, Fr),
    Og = xa_be_a64_op_gpr_reg(OpOff, LocMap, Vmap, Fr),
    case ((Bg >= 0) andalso (xa_air_v_op_tag(OpOff) =:= 'imm-i')) of
        true -> al_cons([Bg, xa_air_v_op_arg1(OpOff), nil], St);
        false -> case ((Bg >= 0) andalso (Og >= 0)) of
            true -> al_cons([Bg, nil, Og], St);
            false -> al_cons([16, 0, nil], xa_be_a64_emit_addr_add(16, OpBase, OpOff, LocMap, Vmap, Fr, DataMap, St))
        end
    end.

%% Lower `v.load` of a 4/8/16-byte vector: one LDR S/D/Q from `[base, #disp]` or `[base, off]` into the result
%% register (or v30 for a spilled result).
xa_be_a64_emit_v_load(D0Xloc, D0Ty, Rem, LocMap, Vmap, Fr, DataMap, St) ->
    Wk = xa_be_a64_v_mem_wk(D0Ty),
    Rd = xa_be_a64_v_dst_reg(D0Xloc, 30),
    Pa = xa_be_a64_v_addr(al_nth(0, Rem), al_nth(1, Rem), LocMap, Vmap, Fr, DataMap, St),
    Ad = al_car(Pa),
    xa_be_a64_v_put(
        D0Xloc,
        Rd,
        Fr,
        case al_null(al_nth(2, Ad)) of
            true -> xa_be_a64_emit_load_off(Wk, Rd, al_nth(0, Ad), al_nth(1, Ad), 17, al_cdr(Pa));
            false ->
                xa_be_a64_emit(
                    [
                        case Wk of
                            s -> 'ldr-rs';
                            d -> 'ldr-rd';
                            _ -> 'ldr-rq'
                        end,
                        Rd,
                        al_nth(0, Ad),
                        al_nth(2, Ad),
                        0
                    ],
                    al_cdr(Pa)
                )
        end
    ).

%% Lower `v.store` of a 4/8/16-byte vector: one STR S/D/Q of the value's V register (or v30 when spilled).
xa_be_a64_emit_v_store(Vty, Rem, LocMap, Vmap, Fr, DataMap, St) ->
    Wk = xa_be_a64_v_mem_wk(Vty),
    Pv = xa_be_a64_v_src(al_nth(2, Rem), 30, LocMap, Vmap, Fr, DataMap, St),
    Pa = xa_be_a64_v_addr(al_nth(0, Rem), al_nth(1, Rem), LocMap, Vmap, Fr, DataMap, al_cdr(Pv)),
    Ad = al_car(Pa),
    case al_null(al_nth(2, Ad)) of
        true -> xa_be_a64_emit_store_off(Wk, al_car(Pv), al_nth(0, Ad), al_nth(1, Ad), 17, al_cdr(Pa));
        false ->
            xa_be_a64_emit(
                [
                    case Wk of
                        s -> 'str-rs';
                        d -> 'str-rd';
                        _ -> 'str-rq'
                    end,
                    al_car(Pv),
                    al_nth(0, Ad),
                    al_nth(2, Ad),
                    0
                ],
                al_cdr(Pa)
            )
    end.

%% Lower `v.broadcast`: MOVI for a zero literal, DUP from the scalar's V register (float lanes) or GPR (integer
%% lanes, truncated to the lane width), staging other sources in v31 (f32 literals narrowed) or x16.
%% Lower `v.pack` / `v.packh`: pack low (`hi-p=nil`) or high (`hi-p=t`) `f64` lanes into `(vec f64 2)` via NEON `zip1.2d`.
%% Stages spilled scalar `f64` operands with 8-byte `ldr d` (never 16-byte over-reading an 8-byte scalar slot!).
xa_be_a64_emit_v_pack(D0Xloc, AOp, BOp, HiP, Valtbl, LocMap, Vmap, Fr, DataMap, St) ->
    Rd = xa_be_a64_v_dst_reg(D0Xloc, 30),
    Ax = xa_be_a64_op_fpr_reg(AOp, LocMap, Vmap, Fr),
    Bx = xa_be_a64_op_fpr_reg(BOp, LocMap, Vmap, Fr),
    VecP = case HiP of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_v_vec_type_p(xa_air_v_op_type(AOp, Valtbl))
    end,
    Ra = case (Ax >= 0) of
        true -> Ax;
        false -> 30
    end,
    Rb = case (Bx >= 0) of
        true -> Bx;
        false -> 31
    end,
    S0 = case (Ax >= 0) of
        true -> St;
        false -> case al_truthy(VecP) of
            true -> al_cdr(xa_be_a64_v_src(AOp, 30, LocMap, Vmap, Fr, DataMap, St));
            false -> xa_be_a64_load_op_fpr_typed(AOp, "f64", 30, LocMap, Vmap, Fr, DataMap, St)
        end
    end,
    S1 = case (Bx >= 0) of
        true -> S0;
        false -> case al_truthy(VecP) of
            true -> al_cdr(xa_be_a64_v_src(BOp, 31, LocMap, Vmap, Fr, DataMap, S0));
            false -> xa_be_a64_load_op_fpr_typed(BOp, "f64", 31, LocMap, Vmap, Fr, DataMap, S0)
        end
    end,
    S2 = case al_truthy(HiP) of
        true ->
            _Th1 = S1,
            _Th2 = xa_be_a64_emit(['v-dup-d', 30, Ra, 1], _Th1),
            _Th3 = xa_be_a64_emit(['v-dup-d', 31, Rb, 1], _Th2),
            xa_be_a64_emit(['v-zip1-d', Rd, 30, 31], _Th3);
        false -> xa_be_a64_emit(['v-zip1-d', Rd, Ra, Rb], S1)
    end,
    xa_be_a64_v_put(D0Xloc, Rd, Fr, S2).

%% Lower `v.broadcast`: splat a scalar (zero, float, or integer) across every lane of `d0-ty`.
xa_be_a64_emit_v_broadcast(D0Xloc, D0Ty, SrcOp, LocMap, Vmap, Fr, DataMap, St) ->
    Ety = al_nth(0, xa_be_a64_vec_info(D0Ty)),
    Arr = xa_be_a64_v_arr_of(D0Ty),
    Tag = xa_air_v_op_tag(SrcOp),
    ZeroP = (((Tag =:= 'imm-i') andalso (xa_air_v_op_arg1(SrcOp) =:= 0)) orelse
        ((Tag =:= 'imm-f') andalso (xa_air_v_op_arg1(SrcOp) =:= "0.0"))),
    Rd = xa_be_a64_v_dst_reg(D0Xloc, 30),
    xa_be_a64_v_put(
        D0Xloc,
        Rd,
        Fr,
        case al_truthy(ZeroP) of
            true -> xa_be_a64_emit(['v-movi0', Rd], St);
            false -> case ((Ety =:= "f64") orelse (Ety =:= "f32")) of
                true -> Sx = xa_be_a64_op_fpr_reg(SrcOp, LocMap, Vmap, Fr),
                Rs = case (Sx >= 0) of
                    true -> Sx;
                    false -> 31
                end,
                S0 = case (Sx >= 0) of
                    true -> St;
                    false -> xa_be_a64_load_op_fpr_typed(SrcOp, Ety, 31, LocMap, Vmap, Fr, DataMap, St)
                end,
                xa_be_a64_emit(['v-dup-elt', Arr, Rd, Rs, 0], S0);
                false -> Sg = xa_be_a64_op_gpr_reg(SrcOp, LocMap, Vmap, Fr),
                Rs_1 = case (Sg >= 0) of
                    true -> Sg;
                    false -> 16
                end,
                S0_1 = case (Sg >= 0) of
                    true -> St;
                    false -> xa_be_a64_load_op_gpr(SrcOp, 16, LocMap, Vmap, Fr, nil, DataMap, St)
                end,
                xa_be_a64_emit(['v-dup-gpr', Arr, Rd, Rs_1], S0_1)
            end
        end
    ).

%% Emit the scalar emulation of one i64 lane of `v.mul` / `v.fma` (a*b, or a*b + c, wrapping) in `tmp0..tmp2`.
xa_be_a64_simd_lane_step(Opstr, Off, Tmp0, Tmp1, Tmp2, T0, St) ->
    DA = al_wrap((Tmp0 + Off)),
    S1 = begin
        _Th1 = St,
        _Th2 = xa_be_a64_emit_load_off(x, 16, 29, DA, 17, _Th1),
        _Th3 = xa_be_a64_emit_load_off(x, T0, 29, al_wrap((Tmp1 + Off)), 17, _Th2),
        xa_be_a64_emit([mul, 16, 16, T0], _Th3)
    end,
    S2 = case (Opstr =:= "v.fma") of
        true ->
            _Th1_1 = S1,
            _Th2_1 = xa_be_a64_emit_load_off(x, T0, 29, al_wrap((Tmp2 + Off)), 17, _Th1_1),
            xa_be_a64_emit(['add-r', 16, 16, T0], _Th2_1);
        false -> S1
    end,
    xa_be_a64_emit_store_off(x, 16, 29, DA, 17, S2).

%% Unroll the i64 lane emulation across lanes `0..lanes-1`.
xa_be_a64_simd_lane_loop(Opstr, Idx, Lanes, Tmp0, Tmp1, Tmp2, T0, St) ->
    case (Idx >= Lanes) of
        true -> St;
        false ->
            xa_be_a64_simd_lane_loop(
                Opstr,
                al_wrap((Idx + 1)),
                Lanes,
                Tmp0,
                Tmp1,
                Tmp2,
                T0,
                xa_be_a64_simd_lane_step(Opstr, al_wrap((Idx * 8)), Tmp0, Tmp1, Tmp2, T0, St)
            )
    end.

%% Lower `v.mul`/`v.fma` on i64 lanes via staged scalar emulation in `tmp0..tmp2` (NEON lacks 64x64->64 `mul.2d`),
%% keeping every emitted instruction inside the post-emission A64 mnemonic whitelist.
xa_be_a64_emit_v_lane_op(Opstr, D0Xloc, Vty, OpA, OpB, OpC, LocMap, Vmap, Fr, DataMap, St) ->
    Vi = xa_be_a64_vec_info(Vty),
    Ety = al_nth(0, Vi),
    Chk = case (Ety =:= "i64") of
        true -> true;
        false -> error(("xa_be_a64: no lane emulation for " ++ Opstr ++ " on " ++ Ety))
    end,
    Tmp0 = xa_be_a64_fr_tmp0(Fr),
    Tmp1 = xa_be_a64_fr_tmp1(Fr),
    Tmp2 = xa_be_a64_fr_tmp2(Fr),
    Tmp3 = xa_be_a64_fr_tmp3(Fr),
    T0 = xa_be_a64_pick_gpr_temp(nil),
    S0 = begin
        _Th1 = St,
        _Th2 = xa_be_a64_load_op_fpr(OpA, 30, LocMap, Vmap, Fr, DataMap, _Th1),
        _Th3 = xa_be_a64_emit_store_off(q, 30, 29, Tmp0, 17, _Th2),
        _Th4 = xa_be_a64_load_op_fpr(OpB, 30, LocMap, Vmap, Fr, DataMap, _Th3),
        xa_be_a64_emit_store_off(q, 30, 29, Tmp1, 17, _Th4)
    end,
    S1 = case (OpC =:= nil orelse OpC =:= []) of
        true -> S0;
        false ->
            _Th1_1 = S0,
            _Th2_1 = xa_be_a64_load_op_fpr(OpC, 30, LocMap, Vmap, Fr, DataMap, _Th1_1),
            xa_be_a64_emit_store_off(q, 30, 29, Tmp2, 17, _Th2_1)
    end,
    S2a = xa_be_a64_emit_store_off(x, T0, 29, Tmp3, 17, S1),
    S2b = xa_be_a64_simd_lane_loop(Opstr, 0, al_nth(1, Vi), Tmp0, Tmp1, Tmp2, T0, S2a),
    S2 = xa_be_a64_emit_load_off(x, T0, 29, Tmp3, 17, S2b),
    Dx = xa_be_a64_op_fpr_id(D0Xloc),
    case (Dx >= 0) of
        true -> xa_be_a64_emit_load_off(q, Dx, 29, Tmp0, 17, S2);
        false -> xa_be_a64_mov_xloc(D0Xloc, al_cons('mem-simd', Tmp0), Fr, S2)
    end.

%% Fails closed (raises) when a `v.*` instruction's result or any operand (variable or `imm-type`) is a vector wider
%% than 128 bits: the AArch64 lowering stages vectors through 16-byte temps. Returns t otherwise.
xa_be_a64_v_chk_inst(Opstr, Args, D0Ty, Valtbl) ->
    case (al_truthy(xa_be_a64_v_wide_ty_p(D0Ty)) orelse al_truthy(xa_be_a64_v_wide_ops_p(Args, Valtbl))) of
        true -> error(("xa_be_a64: " ++ (Opstr ++ " of a vector wider than 128 bits is x86-64 AVX only")));
        false -> true
    end.

%% Whether an AIR type is a vector wider than 16 bytes.
xa_be_a64_v_wide_ty_p(Ty) ->
    ((is_list(Ty) andalso Ty =/= []) andalso
        (al_car(Ty) =:= vec) andalso
        (al_nth(3, xa_be_a64_vec_info(Ty)) > 16)).

%% Whether any operand is a vector wider than 16 bytes (an `imm-type` payload or a variable's declared type).
xa_be_a64_v_wide_ops_p(Ops, Valtbl) ->
    case (not (is_list(Ops) andalso Ops =/= [])) of
        true -> nil;
        false -> case al_truthy(begin
            Op = al_car(Ops),
            case (is_list(Op) andalso Op =/= []) of
                true ->
                    case case (xa_air_v_op_tag(Op) =:= 'imm-type') of
                        true ->
                            xa_be_a64_v_wide_ty_p(xa_air_v_op_arg1(Op));
                        false -> nil
                    end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (xa_air_v_op_tag(Op) =:= var) of
                                true ->
                                    xa_be_a64_v_wide_ty_p(xa_air_v_op_type(Op, Valtbl));
                                false -> nil
                            end
                    end;
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_be_a64_v_wide_ops_p(al_cdr(Ops), Valtbl)
        end
    end.

%% NEON mnemonic for a lane-wise `v.add`/`v.mul`/`v.div`/`v.cmpeq`/`v.fma`/`v.or` on element type `ety`, or nil
%% where NEON has no instruction (64-bit integer multiply), which keeps the lane emulation.
xa_be_a64_v_neon_mn(Opstr, Ety) ->
    Fl = ((Ety =:= "f64") orelse (Ety =:= "f32")),
    case (Opstr =:= "v.add") of
        true -> case al_truthy(Fl) of
            true -> 'v-fadd';
            false -> 'v-add'
        end;
        false -> case (Opstr =:= "v.sub") of
            true -> case al_truthy(Fl) of
                true -> 'v-fsub';
                false -> 'v-sub'
            end;
            false -> case (Opstr =:= "v.mul") of
                true -> case al_truthy(Fl) of
                    true -> 'v-fmul';
                    false -> case (Ety =:= "i64") of
                        true -> nil;
                        false -> 'v-mul'
                    end
                end;
                false -> case (Opstr =:= "v.div") of
                    true -> case al_truthy(Fl) of
                        true -> 'v-fdiv';
                        false -> nil
                    end;
                    false -> case (Opstr =:= "v.min") of
                        true -> case (al_truthy(Fl) orelse (Ety =:= "i64")) of
                            true -> nil;
                            false -> 'v-smin'
                        end;
                        false -> case (Opstr =:= "v.max") of
                            true -> case (al_truthy(Fl) orelse (Ety =:= "i64")) of
                                true -> nil;
                                false -> 'v-smax'
                            end;
                            false -> case (Opstr =:= "v.cmpeq") of
                                true -> case al_truthy(Fl) of
                                    true -> 'v-fcmeq';
                                    false -> 'v-cmeq'
                                end;
                                false -> case (Opstr =:= "v.cmpgt") of
                                    true -> case al_truthy(Fl) of
                                        true -> 'v-fcmgt';
                                        false -> 'v-cmgt'
                                    end;
                                    false -> case (Opstr =:= "v.fma") of
                                        true -> case al_truthy(Fl) of
                                            true -> 'v-fmla';
                                            false -> case (Ety =:= "i64") of
                                                true -> nil;
                                                false -> 'v-mla'
                                            end
                                        end;
                                        false -> case (Opstr =:= "v.or") of
                                            true -> 'v-orr';
                                            false -> case (Opstr =:= "v.and") of
                                                true -> 'v-and';
                                                false -> case (Opstr =:= "v.xor") of
                                                    true -> 'v-eor';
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
    end.

%% Arrangement operand of a lane-wise NEON op: bytes (b8/b16) for the bitwise ORR, else the vector's lanes.
xa_be_a64_v_op_arr(Opstr, Vty) ->
    case ((Opstr =:= "v.or") orelse (Opstr =:= "v.and") orelse (Opstr =:= "v.xor")) of
        true ->
            case (al_nth(3, xa_be_a64_vec_info(Vty)) > 8) of
                true -> b16;
                false -> b8
            end;
        false -> xa_be_a64_v_arr_of(Vty)
    end.

%% Lower `v.min`/`v.max` on f32/f64/i64 lanes via NEON `fcmgt`/`cmgt` + `bsl` so float NaN and -0.0/+0.0 match
%% scalar `(if (< a b) a b)` / `(if (> a b) a b)` and x86-64 SSE `minps`/`minpd`/`maxps`/`maxpd` bit-for-bit.
xa_be_a64_emit_v_neon_minmax(MinP, Vty, D0Xloc, OpA, OpB, LocMap, Vmap, Fr, DataMap, St) ->
    Vi = xa_be_a64_vec_info(Vty),
    Ety = al_nth(0, Vi),
    Fl = ((Ety =:= "f64") orelse (Ety =:= "f32")),
    CmpMn = case al_truthy(Fl) of
        true -> 'v-fcmgt';
        false -> 'v-cmgt'
    end,
    Arr = xa_be_a64_v_arr_of(Vty),
    Barr = case (al_nth(3, Vi) > 8) of
        true -> b16;
        false -> b8
    end,
    Pa = xa_be_a64_v_src(OpA, 30, LocMap, Vmap, Fr, DataMap, St),
    Pb = xa_be_a64_v_src(OpB, 31, LocMap, Vmap, Fr, DataMap, al_cdr(Pa)),
    Ra = al_car(Pa),
    Rb = al_car(Pb),
    Dx = xa_be_a64_op_fpr_id(D0Xloc),
    Borrow = (((Dx < 0) orelse (Dx =:= Ra) orelse (Dx =:= Rb)) andalso
        ((Ra =:= 30) orelse (Rb =:= 30)) andalso
        ((Ra =:= 31) orelse (Rb =:= 31))),
    Rm = case ((Dx >= 0) andalso (not (Dx =:= Ra)) andalso (not (Dx =:= Rb))) of
        true -> Dx;
        false -> case ((not (Ra =:= 30)) andalso (not (Rb =:= 30))) of
            true -> 30;
            false -> case ((not (Ra =:= 31)) andalso (not (Rb =:= 31))) of
                true -> 31;
                false -> xa_be_a64_pick_fpr_temp([Dx, 30, 31])
            end
        end
    end,
    S0 = case al_truthy(Borrow) of
        true ->
            _Th1 = al_cdr(Pb),
            _Th2 = xa_be_a64_emit(['sub-i', 31, 31, 16], _Th1),
            xa_be_a64_emit(['str-q', Rm, 31, 0], _Th2);
        false -> al_cdr(Pb)
    end,
    S1 = begin
        _Th1_1 = S0,
        _Th2_1 = xa_be_a64_emit(
            case al_truthy(MinP) of
                true -> [CmpMn, Arr, Rm, Rb, Ra];
                false -> [CmpMn, Arr, Rm, Ra, Rb]
            end,
            _Th1_1
        ),
        _Th3 = xa_be_a64_emit(['v-bsl', Barr, Rm, Ra, Rb], _Th2_1),
        xa_be_a64_v_put(D0Xloc, Rm, Fr, _Th3)
    end,
    case al_truthy(Borrow) of
        true ->
            _Th1_2 = S1,
            _Th2_2 = xa_be_a64_emit(['ldr-q', Rm, 31, 0], _Th1_2),
            xa_be_a64_emit(['add-i', 31, 31, 16], _Th2_2);
        false -> S1
    end.

%% Lower `v.add`/`v.mul`/`v.cmpeq`/`v.or` as one NEON instruction vD = vA op vB (float lanes keep the a op b order,
%% so NaN-payload selection matches the scalar FADD/FMUL path); spilled operands stage in v30/v31.
xa_be_a64_emit_v_neon_bin(Mn, Arr, D0Xloc, OpA, OpB, LocMap, Vmap, Fr, DataMap, St) ->
    Pa = xa_be_a64_v_src(OpA, 30, LocMap, Vmap, Fr, DataMap, St),
    Pb = xa_be_a64_v_src(OpB, 31, LocMap, Vmap, Fr, DataMap, al_cdr(Pa)),
    Rd = xa_be_a64_v_dst_reg(D0Xloc, 30),
    xa_be_a64_v_put(D0Xloc, Rd, Fr, xa_be_a64_emit([Mn, Arr, Rd, al_car(Pa), al_car(Pb)], al_cdr(Pb))).

%% Lower `v.sqrt` as one NEON FSQRT vD = sqrt(vA) (the result register is write-only, so any aliasing is exact); a
%% spilled operand stages in v30.
xa_be_a64_emit_v_neon_un(Mn, Arr, D0Xloc, OpA, LocMap, Vmap, Fr, DataMap, St) ->
    Pa = xa_be_a64_v_src(OpA, 30, LocMap, Vmap, Fr, DataMap, St),
    Rd = xa_be_a64_v_dst_reg(D0Xloc, 30),
    xa_be_a64_v_put(D0Xloc, Rd, Fr, xa_be_a64_emit([Mn, Arr, Rd, al_car(Pa)], al_cdr(Pa))).

%% Widen the products and reduce adjacent lanes without overflowing an i16 intermediate.
% local
xa_be_a64_vsdot_partials(ByteP, R0, R1, Ra, Rb, St) ->
    S0 = xa_be_a64_emit(
        [
            case al_truthy(ByteP) of
                true -> 'v-smull-h8';
                false -> 'v-smull-s4'
            end,
            R0,
            Ra,
            Rb
        ],
        St
    ),
    S1 = xa_be_a64_emit(
        [
            case al_truthy(ByteP) of
                true -> 'v-smull2-h8';
                false -> 'v-smull2-s4'
            end,
            R1,
            Ra,
            Rb
        ],
        S0
    ),
    S2 = case al_truthy(ByteP) of
        true ->
            _Th1 = S1,
            _Th2 = xa_be_a64_emit(['v-saddlp-s4', R0, R0], _Th1),
            xa_be_a64_emit(['v-saddlp-s4', R1, R1], _Th2);
        false -> S1
    end,
    xa_be_a64_emit(['v-addp-s4', R0, R0, R1], S2).

%% Lower signed byte dot using ARMv8.2-A `+dotprod` `sdot vD.4s, vA.16b, vB.16b` in place when possible.
% local
xa_be_a64_emit_vsdot_dp(Dst, Acc, A, B, LocMap, Vmap, Fr, DataMap, St) ->
    Pa = xa_be_a64_v_src(A, 30, LocMap, Vmap, Fr, DataMap, St),
    Pb = xa_be_a64_v_src(B, 31, LocMap, Vmap, Fr, DataMap, al_cdr(Pa)),
    Ra = al_car(Pa),
    Rb = al_car(Pb),
    Dx = xa_be_a64_op_fpr_id(Dst),
    Cx = xa_be_a64_op_fpr_reg(Acc, LocMap, Vmap, Fr),
    InDst = ((Dx >= 0) andalso ((Dx =:= Cx) orelse ((not (Dx =:= Ra)) andalso (not (Dx =:= Rb))))),
    FreeSc = case ((not (Ra =:= 30)) andalso (not (Rb =:= 30))) of
        true -> 30;
        false -> case ((not (Ra =:= 31)) andalso (not (Rb =:= 31))) of
            true -> 31;
            false -> -1
        end
    end,
    Borrow = ((not al_truthy(InDst)) andalso (FreeSc < 0)),
    Rc = case al_truthy(InDst) of
        true -> Dx;
        false -> case (FreeSc >= 0) of
            true -> FreeSc;
            false -> xa_be_a64_pick_fpr_temp([Dx, Cx, Ra, Rb, 30, 31])
        end
    end,
    S0 = case al_truthy(Borrow) of
        true ->
            _Th1 = al_cdr(Pb),
            _Th2 = xa_be_a64_emit(['sub-i', 31, 31, 16], _Th1),
            xa_be_a64_emit(['str-q', Rc, 31, 0], _Th2);
        false -> al_cdr(Pb)
    end,
    S1 = case (Cx =:= Rc) of
        true -> S0;
        false -> case (Cx >= 0) of
            true -> xa_be_a64_emit(['v-mov', Rc, Cx], S0);
            false -> xa_be_a64_load_op_fpr(Acc, Rc, LocMap, Vmap, Fr, DataMap, S0)
        end
    end,
    S2 = xa_be_a64_emit(['v-sdot-s4', Rc, Ra, Rb], S1),
    S3 = case al_truthy(InDst) of
        true -> S2;
        false -> xa_be_a64_v_put(Dst, Rc, Fr, S2)
    end,
    case al_truthy(Borrow) of
        true ->
            _Th1_1 = S3,
            _Th2_1 = xa_be_a64_emit(['ldr-q', Rc, 31, 0], _Th1_1),
            xa_be_a64_emit(['add-i', 31, 31, 16], _Th2_1);
        false -> S3
    end.

%% Lower signed byte or halfword dots: uses ARMv8.2-A `sdot` when `+dotprod` is enabled, else baseline NEON.
% local
xa_be_a64_emit_vsdot(Dst, Args, Valtbl, LocMap, Vmap, Fr, DataMap, St) ->
    Acc = al_car(Args),
    A = al_nth(1, Args),
    B = al_nth(2, Args),
    ByteP = (al_nth(0, xa_be_a64_vec_info(xa_air_v_op_type(A, Valtbl))) =:= "i8"),
    case (al_truthy(ByteP) andalso al_truthy(xa_be_a64_use_dotprod_p(al_nth(2, St)))) of
        true -> xa_be_a64_emit_vsdot_dp(Dst, Acc, A, B, LocMap, Vmap, Fr, DataMap, St);
        false ->
            Pa = xa_be_a64_v_src(A, 30, LocMap, Vmap, Fr, DataMap, St),
            Pb = xa_be_a64_v_src(B, 31, LocMap, Vmap, Fr, DataMap, al_cdr(Pa)),
            Rd = xa_be_a64_v_dst_reg(Dst, 30),
            Avoid = [Rd, al_car(Pa), al_car(Pb), xa_be_a64_op_fpr_reg(Acc, LocMap, Vmap, Fr)],
            R0 = xa_be_a64_pick_fpr_temp(Avoid),
            R1 = xa_be_a64_pick_fpr_temp(al_cons(R0, Avoid)),
            S0 = begin
                _Th1 = al_cdr(Pb),
                _Th2 = xa_be_a64_emit(['sub-i', 31, 31, 32], _Th1),
                xa_be_a64_emit(['stp-q-off', R0, R1, 31, 0], _Th2)
            end,
            S1 = xa_be_a64_vsdot_partials(ByteP, R0, R1, al_car(Pa), al_car(Pb), S0),
            Pc = xa_be_a64_v_src(Acc, 31, LocMap, Vmap, Fr, DataMap, S1),
            _Th1_1 = al_cdr(Pc),
            _Th2_1 = xa_be_a64_emit(['v-add', s4, Rd, R0, al_car(Pc)], _Th1_1),
            _Th3 = xa_be_a64_emit(['ldp-q-off', R0, R1, 31, 0], _Th2_1),
            _Th4 = xa_be_a64_emit(['add-i', 31, 31, 32], _Th3),
            xa_be_a64_v_put(Dst, Rd, Fr, _Th4)
    end.

%% Lower `v.fma` (a*b + c: FMLA single-rounding for float lanes, MLA wrapping for integer lanes) accumulating into
%% c's value: in place when the result shares c's register, else in the result register when it aliases neither
%% multiplicand, else in v31. A spilled multiplicand loads into v30; when both are spilled the second borrows a
%% caller-saved V register saved below sp.
xa_be_a64_emit_v_neon_fma(Mn, Arr, D0Xloc, OpA, OpB, OpC, LocMap, Vmap, Fr, DataMap, St) ->
    Dx = xa_be_a64_op_fpr_id(D0Xloc),
    Ax = xa_be_a64_op_fpr_reg(OpA, LocMap, Vmap, Fr),
    Bx = xa_be_a64_op_fpr_reg(OpB, LocMap, Vmap, Fr),
    Cx = xa_be_a64_op_fpr_reg(OpC, LocMap, Vmap, Fr),
    Acc = case ((Dx >= 0) andalso ((Dx =:= Cx) orelse ((not (Dx =:= Ax)) andalso (not (Dx =:= Bx))))) of
        true -> Dx;
        false -> 31
    end,
    S0 = case (Cx =:= Acc) of
        true -> St;
        false -> case (Cx >= 0) of
            true -> xa_be_a64_emit(['v-mov', Acc, Cx], St);
            false -> xa_be_a64_load_op_fpr(OpC, Acc, LocMap, Vmap, Fr, DataMap, St)
        end
    end,
    Ra = case (Ax >= 0) of
        true -> Ax;
        false -> 30
    end,
    S1 = case (Ax >= 0) of
        true -> S0;
        false -> xa_be_a64_load_op_fpr(OpA, 30, LocMap, Vmap, Fr, DataMap, S0)
    end,
    SameAb = ((Ax < 0) andalso (Bx < 0) andalso (OpA =:= OpB)),
    Borrow = ((Ax < 0) andalso (Bx < 0) andalso (not al_truthy(SameAb))),
    Tf = case al_truthy(Borrow) of
        true -> xa_be_a64_pick_fpr_temp([Cx, Dx, Acc, 30, 31]);
        false -> -1
    end,
    Rb = case (Bx >= 0) of
        true -> Bx;
        false -> case (Ax < 0) of
            true -> case al_truthy(SameAb) of
                true -> 30;
                false -> Tf
            end;
            false -> 30
        end
    end,
    S2 = case ((Bx >= 0) orelse al_truthy(SameAb)) of
        true -> S1;
        false -> case al_truthy(Borrow) of
            true -> _Th1 = S1,
            _Th2 = xa_be_a64_emit(['sub-i', 31, 31, 16], _Th1),
            _Th3 = xa_be_a64_emit(['str-q', Tf, 31, 0], _Th2),
            xa_be_a64_load_op_fpr(OpB, Tf, LocMap, Vmap, Fr, DataMap, _Th3);
            false -> xa_be_a64_load_op_fpr(OpB, 30, LocMap, Vmap, Fr, DataMap, S1)
        end
    end,
    S3 = xa_be_a64_emit([Mn, Arr, Acc, Ra, Rb], S2),
    S4 = case al_truthy(Borrow) of
        true ->
            _Th1_1 = S3,
            _Th2_1 = xa_be_a64_emit(['ldr-q', Tf, 31, 0], _Th1_1),
            xa_be_a64_emit(['add-i', 31, 31, 16], _Th2_1);
        false -> S3
    end,
    xa_be_a64_v_put(D0Xloc, Acc, Fr, S4).

%% Widen the selected half with baseline NEON, including exact subnormals and quieted NaN payloads.
% local
xa_be_a64_emit_vf16_widen(Dst, Args, LocMap, Vmap, Fr, DataMap, St) ->
    HiP = (xa_air_v_op_arg1(al_nth(1, Args)) =:= 1),
    Ps = xa_be_a64_v_src(al_car(Args), 30, LocMap, Vmap, Fr, DataMap, St),
    Rd = xa_be_a64_v_dst_reg(Dst, 30),
    xa_be_a64_v_put(
        Dst,
        Rd,
        Fr,
        xa_be_a64_emit(
            [
                case al_truthy(HiP) of
                    true -> 'v-fcvtl2-h';
                    false -> 'v-fcvtl-h'
                end,
                Rd,
                al_car(Ps)
            ],
            al_cdr(Ps)
        )
    ).

%% After IEEE half conversion, a lane is NaN iff its sign-cleared bits exceed +infinity.
%% Classifying the packed result handles both halves with one mask and preserves signed zero and infinity.
% local
xa_be_a64_vf16_narrow_nan(Rc, St) ->
    _Th1 = St,
    _Th2 = xa_be_a64_emit([movz, 16, 32767, 0], _Th1),
    _Th3 = xa_be_a64_emit(['v-dup-gpr', h8, 31, 16], _Th2),
    _Th4 = xa_be_a64_emit(['v-and', b16, 31, 30, 31], _Th3),
    _Th5 = xa_be_a64_emit([movz, 16, 31744, 0], _Th4),
    _Th6 = xa_be_a64_emit(['v-dup-gpr', h8, Rc, 16], _Th5),
    _Th7 = xa_be_a64_emit(['v-cmgt', h8, 31, 31, Rc], _Th6),
    _Th8 = xa_be_a64_emit([movz, 16, 32256, 0], _Th7),
    _Th9 = xa_be_a64_emit(['v-dup-gpr', h8, Rc, 16], _Th8),
    xa_be_a64_emit(['v-bsl', b16, 31, Rc, 30], _Th9).

%% Pack into v30 before touching the allocated destination (which may alias either input).
%% For a spilled destination borrow and restore one full V register for the NaN mask constants.
% local
xa_be_a64_emit_vf16_narrow(Dst, Args, LocMap, Vmap, Fr, DataMap, St) ->
    Lo = xa_be_a64_v_src(al_car(Args), 30, LocMap, Vmap, Fr, DataMap, St),
    Hi = xa_be_a64_v_src(al_nth(1, Args), 31, LocMap, Vmap, Fr, DataMap, al_cdr(Lo)),
    Dx = xa_be_a64_op_fpr_id(Dst),
    SpillP = (Dx < 0),
    Rc = case al_truthy(SpillP) of
        true -> xa_be_a64_pick_fpr_temp([30, 31]);
        false -> Dx
    end,
    S0 = begin
        _Th1 = al_cdr(Hi),
        _Th2 = xa_be_a64_emit(['v-fcvtn-h', 30, al_car(Lo)], _Th1),
        xa_be_a64_emit(['v-fcvtn2-h', 30, al_car(Hi)], _Th2)
    end,
    S1 = case al_truthy(SpillP) of
        true ->
            _Th1_1 = S0,
            _Th2_1 = xa_be_a64_emit(['sub-i', 31, 31, 16], _Th1_1),
            xa_be_a64_emit(['str-q', Rc, 31, 0], _Th2_1);
        false -> S0
    end,
    S2 = xa_be_a64_vf16_narrow_nan(Rc, S1),
    S3 = case al_truthy(SpillP) of
        true ->
            _Th1_2 = S2,
            _Th2_2 = xa_be_a64_emit(['ldr-q', Rc, 31, 0], _Th1_2),
            xa_be_a64_emit(['add-i', 31, 31, 16], _Th2_2);
        false -> S2
    end,
    xa_be_a64_v_put(Dst, 31, Fr, S3).

%% Lower `v.widen` of the low lanes: f32 -> f64 exactly with FCVTL, i32 -> i64 sign-extended with SXTL.
xa_be_a64_emit_v_widen(D0Xloc, D0Ty, SrcOp, LocMap, Vmap, Fr, DataMap, St) ->
    Fl = (al_nth(0, xa_be_a64_vec_info(D0Ty)) =:= "f64"),
    Ps = xa_be_a64_v_src(SrcOp, 30, LocMap, Vmap, Fr, DataMap, St),
    Rd = xa_be_a64_v_dst_reg(D0Xloc, 30),
    xa_be_a64_v_put(
        D0Xloc,
        Rd,
        Fr,
        xa_be_a64_emit(
            [
                case al_truthy(Fl) of
                    true -> 'v-fcvtl';
                    false -> 'v-sxtl'
                end,
                Rd,
                al_car(Ps)
            ],
            al_cdr(Ps)
        )
    ).

%% Lower `v.extract` of lane k (scalar) or of the k-th 4/8/16-byte part (vector): from a V register by SMOV/UMOV
%% (integer lanes sign-extended like the scalar loads) or a scalar DUP / register copy; from a spill slot by one load.
xa_be_a64_emit_v_extract(D0Xloc, D0Ty, SrcOp, K, Valtbl, LocMap, Vmap, Fr, DataMap, St) ->
    Sty = xa_air_v_op_type(SrcOp, Valtbl),
    Svi = xa_be_a64_vec_info(Sty),
    Ety = al_nth(0, Svi),
    Eb = al_nth(2, Svi),
    VecP = ((is_list(D0Ty) andalso D0Ty =/= []) andalso (al_car(D0Ty) =:= vec)),
    Db = case al_truthy(VecP) of
        true -> al_nth(3, xa_be_a64_vec_info(D0Ty));
        false -> Eb
    end,
    FpP = case VecP of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Ety =:= "f64") orelse (Ety =:= "f32"))
    end,
    Chk = case ((not al_truthy(FpP)) orelse (Db =:= 4) orelse (Db =:= 8) orelse (Db =:= 16)) of
        true -> true;
        false -> error(("xa_be_a64: v.extract of a " ++ (al_str(Db) ++ "-byte part is unsupported")))
    end,
    Sx = xa_be_a64_op_fpr_reg(SrcOp, LocMap, Vmap, Fr),
    Sxl = case (xa_air_v_op_tag(SrcOp) =:= var) of
        true -> xa_be_a64_vreg_loc(xa_air_v_op_arg1(SrcOp), LocMap, Vmap, Fr);
        false -> nil
    end,
    Moff = case ((Sx < 0) andalso
        (is_list(Sxl) andalso Sxl =/= []) andalso
        ((al_car(Sxl) =:= 'mem-simd') orelse (al_car(Sxl) =:= 'mem-16tmp'))) of
        true -> al_cdr(Sxl);
        false -> nil
    end,
    case ((not (Moff =:= nil orelse Moff =:= [])) andalso al_truthy(FpP)) of
        true -> Rd = xa_be_a64_v_dst_reg(D0Xloc, 30),
        xa_be_a64_v_put(
            D0Xloc,
            Rd,
            Fr,
            xa_be_a64_emit_load_off(
                case (Db =:= 16) of
                    true -> q;
                    false -> case (Db =:= 8) of
                        true -> d;
                        false -> s
                    end
                end,
                Rd,
                29,
                al_wrap((Moff + al_wrap((K * Db)))),
                17,
                St
            )
        );
        false -> case (not (Moff =:= nil orelse Moff =:= [])) of
            true -> Dg = xa_be_a64_op_gpr_id(D0Xloc),
            Rd_1 = case (Dg >= 0) of
                true -> Dg;
                false -> 16
            end,
            _Th1 = St,
            _Th2 = xa_be_a64_emit_load_off(
                case (Eb =:= 1) of
                    true -> sb;
                    false -> case (Eb =:= 2) of
                        true -> sh;
                        false -> case (Eb =:= 4) of
                            true -> sw;
                            false -> x
                        end
                    end
                end,
                Rd_1,
                29,
                al_wrap((Moff + al_wrap((K * Eb)))),
                17,
                _Th1
            ),
            xa_be_a64_store_gpr(D0Xloc, Rd_1, _Th2);
            false -> case al_truthy(FpP) of
                true -> Ps = xa_be_a64_v_src(SrcOp, 30, LocMap, Vmap, Fr, DataMap, St),
                Rs = al_car(Ps),
                Rd_2 = xa_be_a64_v_dst_reg(D0Xloc, 31),
                xa_be_a64_v_put(
                    D0Xloc,
                    Rd_2,
                    Fr,
                    case (Db =:= 16) of
                        true -> case (Rd_2 =:= Rs) of
                            true -> al_cdr(Ps);
                            false -> xa_be_a64_emit(['v-mov', Rd_2, Rs], al_cdr(Ps))
                        end;
                        false -> case (Db =:= 8) of
                            true -> xa_be_a64_emit(['v-dup-d', Rd_2, Rs, K], al_cdr(Ps));
                            false -> xa_be_a64_emit(['v-dup-s', Rd_2, Rs, K], al_cdr(Ps))
                        end
                    end
                );
                false -> Ps_1 = xa_be_a64_v_src(SrcOp, 30, LocMap, Vmap, Fr, DataMap, St),
                Dg_1 = xa_be_a64_op_gpr_id(D0Xloc),
                Rd_3 = case (Dg_1 >= 0) of
                    true -> Dg_1;
                    false -> 16
                end,
                Mn = case (Eb =:= 1) of
                    true -> 'v-smov-b';
                    false -> case (Eb =:= 2) of
                        true -> 'v-smov-h';
                        false -> case (Eb =:= 4) of
                            true -> 'v-smov-s';
                            false -> 'v-umov-d'
                        end
                    end
                end,
                _Th1_1 = al_cdr(Ps_1),
                _Th2_1 = xa_be_a64_emit([Mn, Rd_3, al_car(Ps_1), K], _Th1_1),
                xa_be_a64_store_gpr(D0Xloc, Rd_3, _Th2_1)
            end
        end
    end.

%% Fold movemask bits in v31: each step merges adjacent s-byte lanes (each holding s/eb mask bits in its low bits)
%% into 2s-byte lanes with USRA by 8s - s/eb, until each 64-bit lane holds its lanes' bits in its low byte.
xa_be_a64_v_mask_fold_loop(S, Eb, Q, St) ->
    case (S >= 8) of
        true -> St;
        false ->
            S2 = al_wrap((S * 2)),
            Arr = case (S2 =:= 8) of
                true -> d2;
                false -> case (S2 =:= 4) of
                    true -> case al_truthy(Q) of
                        true -> s4;
                        false -> s2
                    end;
                    false -> case al_truthy(Q) of
                        true -> h8;
                        false -> h4
                    end
                end
            end,
            xa_be_a64_v_mask_fold_loop(
                S2,
                Eb,
                Q,
                xa_be_a64_emit(['v-usra', Arr, 31, 31, al_wrap((al_wrap((8 * S)) - al_div(S, Eb)))], St)
            )
    end.

%% Lower `v.movemask` (lane sign bits packed into the low bits of a GPR): USHR isolates each sign bit, USRA folds
%% lane pairs, then the low bytes of the two 64-bit halves are joined (masked to the vector's lane count).
xa_be_a64_emit_v_movemask(D0Xloc, SrcOp, Valtbl, LocMap, Vmap, Fr, DataMap, St) ->
    Vty = xa_air_v_op_type(SrcOp, Valtbl),
    Vi = xa_be_a64_vec_info(Vty),
    Lanes = al_nth(1, Vi),
    Eb = al_nth(2, Vi),
    Q = (al_nth(3, Vi) > 8),
    Half = al_div(8, Eb),
    All = case al_truthy(Q) of
        true -> al_wrap((2 * Half));
        false -> Half
    end,
    Ps = xa_be_a64_v_src(SrcOp, 30, LocMap, Vmap, Fr, DataMap, St),
    Dg = xa_be_a64_op_gpr_id(D0Xloc),
    Rd = case (Dg >= 0) of
        true -> Dg;
        false -> 16
    end,
    S0 = begin
        _Th1 = al_cdr(Ps),
        _Th2 = xa_be_a64_emit(
            ['v-ushr', xa_be_a64_v_arr_of(Vty), 31, al_car(Ps), al_wrap((al_wrap((8 * Eb)) - 1))],
            _Th1
        ),
        _Th3 = xa_be_a64_v_mask_fold_loop(Eb, Eb, Q, _Th2),
        xa_be_a64_emit(['v-umov-b', Rd, 31, 0], _Th3)
    end,
    S1 = case al_truthy(Q) of
        true ->
            _Th1_1 = S0,
            _Th2_1 = xa_be_a64_emit(['v-umov-b', 17, 31, 8], _Th1_1),
            xa_be_a64_emit(['add-r-lsl', Rd, Rd, 17, Half], _Th2_1);
        false -> S0
    end,
    S2 = case (Lanes < All) of
        true ->
            xa_be_a64_emit_bitm(
                'and-bm',
                'and-r',
                Rd,
                Rd,
                al_wrap((al_wrap((1 bsl (Lanes band 63))) - 1)),
                17,
                S1
            );
        false -> S1
    end,
    xa_be_a64_store_gpr(D0Xloc, Rd, S2).

%% Lower `v.reduce` with an across-lanes NEON form where it computes the lane fold's exact value: integer add
%% (ADDV; ADDP for i64x2) and signed min/max (SMINV/SMAXV), sign-extended by SMOV; f64x2 add (FADDP); f32x4 add in
%% f64 (FCVTL halves, sequential lane order, one final rounding). Returns nil for every other form.
xa_be_a64_emit_v_neon_reduce(D0Xloc, Args, Valtbl, LocMap, Vmap, Fr, DataMap, St) ->
    A0 = al_car(Args),
    HasRop = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(A0) =:= 'imm-sym')),
    Rop = case al_truthy(HasRop) of
        true -> string:lowercase(xa_air_v_op_arg1(A0));
        false -> "add"
    end,
    Rem = case al_truthy(HasRop) of
        true -> al_cdr(Args);
        false -> Args
    end,
    HasTy = ((is_list(Rem) andalso Rem =/= []) andalso (xa_air_v_op_tag(al_car(Rem)) =:= 'imm-type')),
    SrcOp = case al_truthy(HasTy) of
        true -> al_nth(1, Rem);
        false -> al_car(Rem)
    end,
    Vty = xa_air_v_op_type(SrcOp, Valtbl),
    Vi = xa_be_a64_vec_info(Vty),
    Ety = al_nth(0, Vi),
    Eb = al_nth(2, Vi),
    Tb = al_nth(3, Vi),
    IntP = (not ((Ety =:= "f64") orelse (Ety =:= "f32"))),
    Across = case al_truthy(IntP) of
        true ->
            ((Eb < 8) andalso ((Tb =:= 16) orelse ((Tb =:= 8) andalso (Eb < 4))));
        false -> nil
    end,
    Kind = case (al_truthy(Across) andalso (Rop =:= "add")) of
        true -> 'v-addv';
        false -> case (al_truthy(Across) andalso (Rop =:= "min")) of
            true -> 'v-sminv';
            false -> case (al_truthy(Across) andalso (Rop =:= "max")) of
                true -> 'v-smaxv';
                false -> case ((Ety =:= "i64") andalso (Tb =:= 16) andalso (Rop =:= "add")) of
                    true -> 'i64-add';
                    false -> case ((Ety =:= "i64") andalso
                        (Tb =:= 16) andalso
                        ((Rop =:= "mul") orelse
                            (Rop =:= "and") orelse
                            (Rop =:= "or") orelse
                            (Rop =:= "xor") orelse
                            (Rop =:= "min") orelse
                            (Rop =:= "max"))) of
                        true -> 'i64-lane2';
                        false -> case ((Ety =:= "f64") andalso (Tb =:= 16) andalso (Rop =:= "add")) of
                            true -> 'f64-add';
                            false -> case ((Ety =:= "f64") andalso (Tb =:= 16) andalso (Rop =:= "mul")) of
                                true -> 'f64-mul';
                                false -> case ((Ety =:= "f32") andalso (Tb =:= 16) andalso (Rop =:= "add")) of
                                    true -> 'f32-add';
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end,
    case (Kind =:= nil orelse Kind =:= []) of
        true -> nil;
        false ->
            Ps = xa_be_a64_v_src(SrcOp, 30, LocMap, Vmap, Fr, DataMap, St),
            Rs = al_car(Ps),
            S0 = al_cdr(Ps),
            case ((Kind =:= 'v-addv') orelse
                (Kind =:= 'v-sminv') orelse
                (Kind =:= 'v-smaxv') orelse
                (Kind =:= 'i64-add')) of
                true -> Dg = xa_be_a64_op_gpr_id(D0Xloc),
                Rd = case (Dg >= 0) of
                    true -> Dg;
                    false -> 16
                end,
                S1 = case (Kind =:= 'i64-add') of
                    true ->
                        _Th1 = S0,
                        _Th2 = xa_be_a64_emit(['v-addp-d', 31, Rs], _Th1),
                        xa_be_a64_emit(['v-umov-d', Rd, 31, 0], _Th2);
                    false ->
                        _Th1_1 = S0,
                        _Th2_1 = xa_be_a64_emit([Kind, xa_be_a64_v_arr_of(Vty), 31, Rs], _Th1_1),
                        xa_be_a64_emit(
                            [
                                case (Eb =:= 1) of
                                    true -> 'v-smov-b';
                                    false -> case (Eb =:= 2) of
                                        true -> 'v-smov-h';
                                        false -> 'v-smov-s'
                                    end
                                end,
                                Rd,
                                31,
                                0
                            ],
                            _Th2_1
                        )
                end,
                xa_be_a64_store_gpr(D0Xloc, Rd, S1);
                false -> case (Kind =:= 'i64-lane2') of
                    true -> Dg_1 = xa_be_a64_op_gpr_id(D0Xloc),
                    Rd_1 = case (Dg_1 >= 0) of
                        true -> Dg_1;
                        false -> 16
                    end,
                    R1 = case (Rd_1 =:= 16) of
                        true -> 17;
                        false -> 16
                    end,
                    S1_1 = begin
                        _Th1_2 = S0,
                        _Th2_2 = xa_be_a64_emit(['v-umov-d', Rd_1, Rs, 0], _Th1_2),
                        xa_be_a64_emit(['v-umov-d', R1, Rs, 1], _Th2_2)
                    end,
                    S2 = case (Rop =:= "mul") of
                        true -> xa_be_a64_emit([mul, Rd_1, Rd_1, R1], S1_1);
                        false -> case (Rop =:= "and") of
                            true -> xa_be_a64_emit(['and-r', Rd_1, Rd_1, R1], S1_1);
                            false -> case (Rop =:= "or") of
                                true -> xa_be_a64_emit(['orr-r', Rd_1, Rd_1, R1], S1_1);
                                false -> case (Rop =:= "xor") of
                                    true -> xa_be_a64_emit(['eor-r', Rd_1, Rd_1, R1], S1_1);
                                    false -> case (Rop =:= "min") of
                                        true -> _Th1_3 = S1_1,
                                        _Th2_3 = xa_be_a64_emit(['cmp-r', R1, Rd_1], _Th1_3),
                                        xa_be_a64_emit([csel, Rd_1, R1, Rd_1, "lt"], _Th2_3);
                                        false -> _Th1_4 = S1_1,
                                        _Th2_4 = xa_be_a64_emit(['cmp-r', R1, Rd_1], _Th1_4),
                                        xa_be_a64_emit([csel, Rd_1, R1, Rd_1, "gt"], _Th2_4)
                                    end
                                end
                            end
                        end
                    end,
                    xa_be_a64_store_gpr(D0Xloc, Rd_1, S2);
                    false -> case (Kind =:= 'f64-add') of
                        true -> Rd_2 = xa_be_a64_v_dst_reg(D0Xloc, 31),
                        xa_be_a64_v_put(D0Xloc, Rd_2, Fr, xa_be_a64_emit(['v-faddp-d', Rd_2, Rs], S0));
                        false -> case (Kind =:= 'f64-mul') of
                            true -> Rd_3 = xa_be_a64_v_dst_reg(D0Xloc, 31),
                            xa_be_a64_v_put(
                                D0Xloc,
                                Rd_3,
                                Fr,
                                begin
                                    _Th1_5 = S0,
                                    _Th2_5 = xa_be_a64_emit(['v-dup-d', 31, Rs, 1], _Th1_5),
                                    xa_be_a64_emit(['fmul-d', Rd_3, Rs, 31], _Th2_5)
                                end
                            );
                            false -> Rd_4 = xa_be_a64_v_dst_reg(D0Xloc, 31),
                            xa_be_a64_v_put(
                                D0Xloc,
                                Rd_4,
                                Fr,
                                begin
                                    _Th1_6 = S0,
                                    _Th2_6 = xa_be_a64_emit(['v-fcvtl', 31, Rs], _Th1_6),
                                    _Th3 = xa_be_a64_emit(['v-faddp-d', 31, 31], _Th2_6),
                                    _Th4 = xa_be_a64_emit(['v-fcvtl2', 30, Rs], _Th3),
                                    _Th5 = xa_be_a64_emit(['fadd-d', 31, 31, 30], _Th4),
                                    _Th6 = xa_be_a64_emit(['v-dup-d', 30, 30, 1], _Th5),
                                    _Th7 = xa_be_a64_emit(['fadd-d', 31, 31, 30], _Th6),
                                    xa_be_a64_emit(['fcvt-sd', Rd_4, 31], _Th7)
                                end
                            )
                        end
                    end
                end
            end
    end.

%% Emit one horizontal float reduction step (add, mul, or NaN-propagating min/max) on FPR accumulators.
xa_be_a64_simd_red_float_step(Rop, Ety, DX, Tf, St) ->
    F32P = (Ety =:= "f32"),
    S0 = case al_truthy(F32P) of
        true ->
            _Th1 = St,
            _Th2 = xa_be_a64_emit_load_off(s, 31, 29, DX, 17, _Th1),
            xa_be_a64_emit(['fcvt-ds', 31, 31], _Th2);
        false -> xa_be_a64_emit_load_off(d, 31, 29, DX, 17, St)
    end,
    case (Rop =:= "mul") of
        true -> xa_be_a64_emit(['fmul-d', Tf, Tf, 31], S0);
        false -> case ((Rop =:= "min") orelse (Rop =:= "max")) of
            true -> LskR = xa_be_a64_new_lbl(".Lvrfs_", S0),
            Lsk = al_car(LskR),
            LcpR = xa_be_a64_new_lbl(".Lvrfc_", al_cdr(LskR)),
            Lcp = al_car(LcpR),
            Cc = case (Rop =:= "min") of
                true -> "le";
                false -> "ge"
            end,
            _Th1_1 = al_cdr(LcpR),
            _Th2_1 = xa_be_a64_emit(['fcmp-d', Tf, Tf], _Th1_1),
            _Th3 = xa_be_a64_emit([bcond, "vs", Lsk], _Th2_1),
            _Th4 = xa_be_a64_emit(['fcmp-d', 31, 31], _Th3),
            _Th5 = xa_be_a64_emit([bcond, "vs", Lcp], _Th4),
            _Th6 = xa_be_a64_emit(['fcmp-d', Tf, 31], _Th5),
            _Th7 = xa_be_a64_emit([bcond, Cc, Lsk], _Th6),
            _Th8 = xa_be_a64_emit([lbl, Lcp], _Th7),
            _Th9 = xa_be_a64_emit(['fmov-dd', Tf, 31], _Th8),
            xa_be_a64_emit([lbl, Lsk], _Th9);
            false -> xa_be_a64_emit(['fadd-d', Tf, Tf, 31], S0)
        end
    end.

%% Unroll horizontal floating-point vector reduction across lanes `1..lanes-1`.
xa_be_a64_simd_red_float_loop(Rop, Ety, Idx, Lanes, Eb, Tmp0, Tf, St) ->
    case (Idx >= Lanes) of
        true -> St;
        false ->
            xa_be_a64_simd_red_float_loop(
                Rop,
                Ety,
                al_wrap((Idx + 1)),
                Lanes,
                Eb,
                Tmp0,
                Tf,
                xa_be_a64_simd_red_float_step(Rop, Ety, al_wrap((Tmp0 + al_wrap((Idx * Eb)))), Tf, St)
            )
    end.

%% Unroll horizontal integer vector reduction (add/mul/and/or/xor/signed min/max) across lanes `1..lanes-1`.
xa_be_a64_simd_red_int_loop(Rop, Ety, Idx, Lanes, Eb, Tmp0, RAcc, St) ->
    case (Idx >= Lanes) of
        true -> St;
        false ->
            DX = al_wrap((Tmp0 + al_wrap((Idx * Eb)))),
            SignedP = ((Rop =:= "min") orelse (Rop =:= "max")),
            Wk = case (Ety =:= "i8") of
                true -> case al_truthy(SignedP) of
                    true -> sb;
                    false -> b
                end;
                false -> case (Ety =:= "i16") of
                    true -> case al_truthy(SignedP) of
                        true -> sh;
                        false -> h
                    end;
                    false -> case (Ety =:= "i32") of
                        true -> case al_truthy(SignedP) of
                            true -> sw;
                            false -> w
                        end;
                        false -> x
                    end
                end
            end,
            S1 = xa_be_a64_emit_load_off(Wk, 16, 29, DX, 17, St),
            S2 = case (Rop =:= "mul") of
                true -> xa_be_a64_emit([mul, RAcc, RAcc, 16], S1);
                false -> case (Rop =:= "and") of
                    true -> xa_be_a64_emit(['and-r', RAcc, RAcc, 16], S1);
                    false -> case (Rop =:= "or") of
                        true -> xa_be_a64_emit(['orr-r', RAcc, RAcc, 16], S1);
                        false -> case (Rop =:= "xor") of
                            true -> xa_be_a64_emit(['eor-r', RAcc, RAcc, 16], S1);
                            false -> case (Rop =:= "min") of
                                true -> _Th1 = S1,
                                _Th2 = xa_be_a64_emit(['cmp-r', 16, RAcc], _Th1),
                                xa_be_a64_emit([csel, RAcc, 16, RAcc, "lt"], _Th2);
                                false -> case (Rop =:= "max") of
                                    true -> _Th1_1 = S1,
                                    _Th2_1 = xa_be_a64_emit(['cmp-r', 16, RAcc], _Th1_1),
                                    xa_be_a64_emit([csel, RAcc, 16, RAcc, "gt"], _Th2_1);
                                    false -> xa_be_a64_emit(['add-r', RAcc, RAcc, 16], S1)
                                end
                            end
                        end
                    end
                end
            end,
            xa_be_a64_simd_red_int_loop(Rop, Ety, al_wrap((Idx + 1)), Lanes, Eb, Tmp0, RAcc, S2)
    end.

%% Lower `v.reduce` by spilling the vector to `tmp0` and folding all lanes into a scalar GPR or FPR.
xa_be_a64_emit_v_reduce(D0Xloc, Args, Valtbl, LocMap, Vmap, Fr, DataMap, St) ->
    A0 = al_car(Args),
    HasRop = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(A0) =:= 'imm-sym')),
    Rop = case al_truthy(HasRop) of
        true -> string:lowercase(xa_air_v_op_arg1(A0));
        false -> "add"
    end,
    Rem = case al_truthy(HasRop) of
        true -> al_cdr(Args);
        false -> Args
    end,
    HasTy = ((is_list(Rem) andalso Rem =/= []) andalso (xa_air_v_op_tag(al_car(Rem)) =:= 'imm-type')),
    SrcOp = case al_truthy(HasTy) of
        true -> al_nth(1, Rem);
        false -> al_car(Rem)
    end,
    Vty = xa_air_v_op_type(SrcOp, Valtbl),
    Vi = xa_be_a64_vec_info(Vty),
    Ety = al_nth(0, Vi),
    Lanes = al_nth(1, Vi),
    Eb = al_nth(2, Vi),
    IsFl = ((Ety =:= "f64") orelse (Ety =:= "f32")),
    Tmp0 = xa_be_a64_fr_tmp0(Fr),
    Tmp1 = xa_be_a64_fr_tmp1(Fr),
    case al_truthy(IsFl) of
        true ->
            Dx = xa_be_a64_op_fpr_id(D0Xloc),
            Tf = case (Dx >= 0) of
                true -> Dx;
                false -> 30
            end,
            S0 = begin
                _Th1 = St,
                _Th2 = xa_be_a64_load_op_fpr(SrcOp, 30, LocMap, Vmap, Fr, DataMap, _Th1),
                _Th3 = xa_be_a64_emit_store_off(q, 30, 29, Tmp0, 17, _Th2),
                xa_be_a64_emit_load_off(
                    case (Ety =:= "f32") of
                        true -> s;
                        false -> d
                    end,
                    Tf,
                    29,
                    Tmp0,
                    17,
                    _Th3
                )
            end,
            S1 = case (Ety =:= "f32") of
                true -> xa_be_a64_emit(['fcvt-ds', Tf, Tf], S0);
                false -> S0
            end,
            S2 = xa_be_a64_simd_red_float_loop(Rop, Ety, 1, Lanes, Eb, Tmp0, Tf, S1),
            S3 = case (Ety =:= "f32") of
                true -> xa_be_a64_emit(['fcvt-sd', Tf, Tf], S2);
                false -> S2
            end,
            xa_be_a64_store_fpr(D0Xloc, Tf, Fr, S3);
        false ->
            Dg = xa_be_a64_op_gpr_id(D0Xloc),
            RD = case (Dg >= 0) of
                true -> Dg;
                false -> xa_be_a64_pick_gpr_temp(nil)
            end,
            SignedP = ((Rop =:= "min") orelse (Rop =:= "max")),
            Wk = case (Ety =:= "i8") of
                true -> case al_truthy(SignedP) of
                    true -> sb;
                    false -> b
                end;
                false -> case (Ety =:= "i16") of
                    true -> case al_truthy(SignedP) of
                        true -> sh;
                        false -> h
                    end;
                    false -> case (Ety =:= "i32") of
                        true -> case al_truthy(SignedP) of
                            true -> sw;
                            false -> w
                        end;
                        false -> x
                    end
                end
            end,
            S0_1 = case (Dg < 0) of
                true -> xa_be_a64_emit_store_off(x, RD, 29, Tmp1, 17, St);
                false -> St
            end,
            S1_1 = begin
                _Th1_1 = S0_1,
                _Th2_1 = xa_be_a64_load_op_fpr(SrcOp, 30, LocMap, Vmap, Fr, DataMap, _Th1_1),
                _Th3_1 = xa_be_a64_emit_store_off(q, 30, 29, Tmp0, 17, _Th2_1),
                xa_be_a64_emit_load_off(Wk, RD, 29, Tmp0, 17, _Th3_1)
            end,
            S2_1 = xa_be_a64_simd_red_int_loop(Rop, Ety, 1, Lanes, Eb, Tmp0, RD, S1_1),
            S3_1 = xa_be_a64_wrap_reg_width(RD, Ety, true, S2_1),
            S4 = xa_be_a64_store_gpr(D0Xloc, RD, S3_1),
            case (Dg < 0) of
                true -> xa_be_a64_emit_load_off(x, RD, 29, Tmp1, 17, S4);
                false -> S4
            end
    end.

%% Linux AArch64 (asm-generic/unistd.h) syscall table
xa_be_a64_sys_num(Sname) ->
    case (Sname =:= "getcwd") of
        true -> 17;
        false -> case (Sname =:= "dup") of
            true -> 23;
            false -> case (Sname =:= "dup3") of
                true -> 24;
                false -> case (Sname =:= "fcntl") of
                    true -> 25;
                    false -> case (Sname =:= "ioctl") of
                        true -> 29;
                        false -> case (Sname =:= "flock") of
                            true -> 32;
                            false -> case (Sname =:= "mkdirat") of
                                true -> 34;
                                false -> case (Sname =:= "unlinkat") of
                                    true -> 35;
                                    false -> case (Sname =:= "renameat") of
                                        true -> 38;
                                        false -> case (Sname =:= "ftruncate") of
                                            true -> 46;
                                            false -> case (Sname =:= "fallocate") of
                                                true -> 47;
                                                false -> case (Sname =:= "chdir") of
                                                    true -> 49;
                                                    false -> case (Sname =:= "fchmod") of
                                                        true -> 52;
                                                        false -> case (Sname =:= "fchmodat") of
                                                            true -> 53;
                                                            false -> case (Sname =:= "openat") of
                                                                true -> 56;
                                                                false -> case (Sname =:= "close") of
                                                                    true -> 57;
                                                                    false -> case (Sname =:= "pipe2") of
                                                                        true -> 59;
                                                                        false -> case (Sname =:= "getdents64") of
                                                                            true -> 61;
                                                                            false -> case (Sname =:= "lseek") of
                                                                                true -> 62;
                                                                                false -> case (Sname =:= "read") of
                                                                                    true -> 63;
                                                                                    false -> case (Sname =:= "write") of
                                                                                        true -> 64;
                                                                                        false -> case (Sname =:= "readv") of
                                                                                            true -> 65;
                                                                                            false -> case (Sname =:= "writev") of
                                                                                                true -> 66;
                                                                                                false -> case (Sname =:= "pread64") of
                                                                                                    true -> 67;
                                                                                                    false -> case (Sname =:= "pwrite64") of
                                                                                                        true -> 68;
                                                                                                        false -> case (Sname =:= "ppoll") of
                                                                                                            true -> 73;
                                                                                                            false -> case (Sname =:= "readlinkat") of
                                                                                                                true -> 78;
                                                                                                                false -> case (Sname =:= "newfstatat") of
                                                                                                                    true -> 79;
                                                                                                                    false -> case (Sname =:= "fstat") of
                                                                                                                        true -> 80;
                                                                                                                        false -> case (Sname =:= "fsync") of
                                                                                                                            true -> 82;
                                                                                                                            false -> case (Sname =:= "fdatasync") of
                                                                                                                                true -> 83;
                                                                                                                                false -> case (Sname =:= "io_uring_setup") of
                                                                                                                                    true -> 425;
                                                                                                                                    false -> case (Sname =:= "io_uring_enter") of
                                                                                                                                        true -> 426;
                                                                                                                                        false -> case (Sname =:= "exit") of
                                                                                                                                            true -> 93;
                                                                                                                                            false -> case (Sname =:= "exit_group") of
                                                                                                                                                true -> 94;
                                                                                                                                                false -> case (Sname =:= "futex") of
                                                                                                                                                    true -> 98;
                                                                                                                                                    false -> case (Sname =:= "nanosleep") of
                                                                                                                                                        true -> 101;
                                                                                                                                                        false -> case (Sname =:= "clock_gettime") of
                                                                                                                                                            true -> 113;
                                                                                                                                                            false -> case (Sname =:= "sched_yield") of
                                                                                                                                                                true -> 124;
                                                                                                                                                                false -> case (Sname =:= "kill") of
                                                                                                                                                                    true -> 129;
                                                                                                                                                                    false -> case (Sname =:= "rt_sigaction") of
                                                                                                                                                                        true -> 134;
                                                                                                                                                                        false -> case (Sname =:= "setpgid") of
                                                                                                                                                                            true -> 154;
                                                                                                                                                                            false -> case (Sname =:= "waitid") of
                                                                                                                                                                                true -> 95;
                                                                                                                                                                                false -> case (Sname =:= "getrlimit") of
                                                                                                                                                                                    true -> 163;
                                                                                                                                                                                    false -> case (Sname =:= "umask") of
                                                                                                                                                                                        true -> 166;
                                                                                                                                                                                        false -> case (Sname =:= "prctl") of
                                                                                                                                                                                            true -> 167;
                                                                                                                                                                                            false -> case (Sname =:= "getpid") of
                                                                                                                                                                                                true -> 172;
                                                                                                                                                                                                false -> case (Sname =:= "getppid") of
                                                                                                                                                                                                    true -> 173;
                                                                                                                                                                                                    false -> case (Sname =:= "getuid") of
                                                                                                                                                                                                        true -> 174;
                                                                                                                                                                                                        false -> case (Sname =:= "geteuid") of
                                                                                                                                                                                                            true -> 175;
                                                                                                                                                                                                            false -> case (Sname =:= "getgid") of
                                                                                                                                                                                                                true -> 176;
                                                                                                                                                                                                                false -> case (Sname =:= "getegid") of
                                                                                                                                                                                                                    true -> 177;
                                                                                                                                                                                                                    false -> case (Sname =:= "gettid") of
                                                                                                                                                                                                                        true -> 178;
                                                                                                                                                                                                                        false -> case (Sname =:= "socket") of
                                                                                                                                                                                                                            true -> 198;
                                                                                                                                                                                                                            false -> case (Sname =:= "bind") of
                                                                                                                                                                                                                                true -> 200;
                                                                                                                                                                                                                                false -> case (Sname =:= "listen") of
                                                                                                                                                                                                                                    true -> 201;
                                                                                                                                                                                                                                    false -> case (Sname =:= "accept") of
                                                                                                                                                                                                                                        true -> 202;
                                                                                                                                                                                                                                        false -> case (Sname =:= "connect") of
                                                                                                                                                                                                                                            true -> 203;
                                                                                                                                                                                                                                            false -> case (Sname =:= "sendto") of
                                                                                                                                                                                                                                                true -> 206;
                                                                                                                                                                                                                                                false -> case (Sname =:= "recvfrom") of
                                                                                                                                                                                                                                                    true -> 207;
                                                                                                                                                                                                                                                    false -> case (Sname =:= "setsockopt") of
                                                                                                                                                                                                                                                        true -> 208;
                                                                                                                                                                                                                                                        false -> case (Sname =:= "getsockopt") of
                                                                                                                                                                                                                                                            true -> 209;
                                                                                                                                                                                                                                                            false -> case (Sname =:= "shutdown") of
                                                                                                                                                                                                                                                                true -> 210;
                                                                                                                                                                                                                                                                false -> case (Sname =:= "brk") of
                                                                                                                                                                                                                                                                    true -> 214;
                                                                                                                                                                                                                                                                    false -> case (Sname =:= "munmap") of
                                                                                                                                                                                                                                                                        true -> 215;
                                                                                                                                                                                                                                                                        false -> case (Sname =:= "madvise") of
                                                                                                                                                                                                                                                                            true -> 233;
                                                                                                                                                                                                                                                                            false -> case (Sname =:= "mlock") of
                                                                                                                                                                                                                                                                                true -> 228;
                                                                                                                                                                                                                                                                                false -> case (Sname =:= "clone") of
                                                                                                                                                                                                                                                                                    true -> 220;
                                                                                                                                                                                                                                                                                    false -> case (Sname =:= "execve") of
                                                                                                                                                                                                                                                                                        true -> 221;
                                                                                                                                                                                                                                                                                        false -> case (Sname =:= "mmap") of
                                                                                                                                                                                                                                                                                            true -> 222;
                                                                                                                                                                                                                                                                                            false -> case (Sname =:= "mprotect") of
                                                                                                                                                                                                                                                                                                true -> 226;
                                                                                                                                                                                                                                                                                                false -> case (Sname =:= "accept4") of
                                                                                                                                                                                                                                                                                                    true -> 242;
                                                                                                                                                                                                                                                                                                    false -> case (Sname =:= "wait4") of
                                                                                                                                                                                                                                                                                                        true -> 260;
                                                                                                                                                                                                                                                                                                        false -> case (Sname =:= "prlimit64") of
                                                                                                                                                                                                                                                                                                            true -> 261;
                                                                                                                                                                                                                                                                                                            false -> case (Sname =:= "renameat2") of
                                                                                                                                                                                                                                                                                                                true -> 276;
                                                                                                                                                                                                                                                                                                                false -> case (Sname =:= "seccomp") of
                                                                                                                                                                                                                                                                                                                    true -> 277;
                                                                                                                                                                                                                                                                                                                    false -> case (Sname =:= "getrandom") of
                                                                                                                                                                                                                                                                                                                        true -> 278;
                                                                                                                                                                                                                                                                                                                        false -> case (Sname =:= "statx") of
                                                                                                                                                                                                                                                                                                                            true -> 291;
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
    end.

%% Test whether an AIR opcode name is one of the 10 integer comparison ops (`l.eq`..`l.uge`).
xa_be_a64_cmp_op_p(Opstr) ->
    N = al_len(Opstr),
    case ((N < 4) orelse (N > 5) orelse (not (al_at(Opstr, 0) =:= 108))) of
        true -> nil;
        false ->
            case al_at(Opstr, 2) of
                101 -> (Opstr =:= "l.eq");
                110 -> (Opstr =:= "l.ne");
                108 -> ((Opstr =:= "l.lt") orelse (Opstr =:= "l.le"));
                103 -> ((Opstr =:= "l.gt") orelse (Opstr =:= "l.ge"));
                117 -> ((Opstr =:= "l.ult") orelse
                    (Opstr =:= "l.ule") orelse
                    (Opstr =:= "l.ugt") orelse
                    (Opstr =:= "l.uge"));
                _ -> nil
            end
    end.

%% Map an AIR integer comparison opcode to its ARMv8 condition code (`eq/ne/lt/le/gt/ge/cc/ls/hi/cs`).
xa_be_a64_cmp_op_cc(Opstr) ->
    case (Opstr =:= "l.eq") of
        true -> "eq";
        false -> case (Opstr =:= "l.ne") of
            true -> "ne";
            false -> case (Opstr =:= "l.lt") of
                true -> "lt";
                false -> case (Opstr =:= "l.le") of
                    true -> "le";
                    false -> case (Opstr =:= "l.gt") of
                        true -> "gt";
                        false -> case (Opstr =:= "l.ge") of
                            true -> "ge";
                            false -> case (Opstr =:= "l.ult") of
                                true -> "cc";
                                false -> case (Opstr =:= "l.ule") of
                                    true -> "ls";
                                    false -> case (Opstr =:= "l.ugt") of
                                        true -> "hi";
                                        false -> "cs"
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Emit 2-insn `movz/movn` + `csinc`/`csneg`/`csinv` for related 1-insn constant select arms (`c` vs `c+1`, `-c`, `~c`), or nil.
% local
xa_be_a64_try_select_imm_pair(Dg, Cc, TImm, FImm, St) ->
    case ((TImm =:= nil orelse TImm =:= []) orelse
        (FImm =:= nil orelse FImm =:= []) orelse
        (Dg >= 29) orelse
        (xa_be_a64_cc_code(Cc) >= 14)) of
        true -> nil;
        false ->
            TOk = ((TImm >= -65536) andalso (TImm =< 65535)),
            FOk = ((FImm >= -65536) andalso (FImm =< 65535)),
            case (al_truthy(TOk) andalso (FImm =:= (TImm + 1))) of
                true -> _Th1 = St,
                _Th2 = xa_be_a64_emit_imm64(Dg, TImm, _Th1),
                xa_be_a64_emit([csinc, Dg, Dg, Dg, Cc], _Th2);
                false -> case (al_truthy(FOk) andalso (TImm =:= (FImm + 1))) of
                    true -> _Th1_1 = St,
                    _Th2_1 = xa_be_a64_emit_imm64(Dg, FImm, _Th1_1),
                    xa_be_a64_emit([csinc, Dg, Dg, Dg, xa_be_a64_invert_cc(Cc)], _Th2_1);
                    false -> case (al_truthy(TOk) andalso (FImm =:= (0 - TImm))) of
                        true -> _Th1_2 = St,
                        _Th2_2 = xa_be_a64_emit_imm64(Dg, TImm, _Th1_2),
                        xa_be_a64_emit([csneg, Dg, Dg, Dg, Cc], _Th2_2);
                        false -> case (al_truthy(TOk) andalso (FImm =:= (-1 - TImm))) of
                            true -> _Th1_3 = St,
                            _Th2_3 = xa_be_a64_emit_imm64(Dg, TImm, _Th1_3),
                            xa_be_a64_emit([csinv, Dg, Dg, Dg, Cc], _Th2_3);
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Emit branchless conditional select (`cset`, `csinc`, `csinv`, `csneg`, or `csel`) into GPR `dg` after NZCV flags are set.
xa_be_a64_emit_select_csel(Dg, Cc, Kt, Kf, OpT, OpF, LocMap, Vmap, Fr, DataMap, St) ->
    TImm = case ((xa_air_v_op_tag(OpT) =:= 'imm-i') andalso
        is_number(xa_air_v_op_arg1(OpT)) andalso
        (not is_float(xa_air_v_op_arg1(OpT)))) of
        true -> xa_air_v_op_arg1(OpT);
        false -> nil
    end,
    FImm = case ((xa_air_v_op_tag(OpF) =:= 'imm-i') andalso
        is_number(xa_air_v_op_arg1(OpF)) andalso
        (not is_float(xa_air_v_op_arg1(OpF)))) of
        true -> xa_air_v_op_arg1(OpF);
        false -> nil
    end,
    case (OpT =:= OpF) of
        true -> xa_be_a64_load_op_gpr(OpT, Dg, LocMap, Vmap, Fr, nil, DataMap, St);
        false -> case ((TImm =:= 1) andalso (FImm =:= 0)) of
            true -> xa_be_a64_emit([cset, Dg, Cc], St);
            false -> case ((TImm =:= 0) andalso (FImm =:= 1)) of
                true -> xa_be_a64_emit([cset, Dg, xa_be_a64_invert_cc(Cc)], St);
                false -> case ((TImm =:= -1) andalso (FImm =:= 0)) of
                    true -> xa_be_a64_emit([csinv, Dg, 31, 31, xa_be_a64_invert_cc(Cc)], St);
                    false -> case ((TImm =:= 0) andalso (FImm =:= -1)) of
                        true -> xa_be_a64_emit([csinv, Dg, 31, 31, Cc], St);
                        false -> case ((TImm =:= 1) andalso (al_car(Kf) =:= gpr)) of
                            true -> xa_be_a64_emit([csinc, Dg, al_cdr(Kf), 31, xa_be_a64_invert_cc(Cc)], St);
                            false -> case ((FImm =:= 1) andalso (al_car(Kt) =:= gpr)) of
                                true -> xa_be_a64_emit([csinc, Dg, al_cdr(Kt), 31, Cc], St);
                                false -> case ((TImm =:= -1) andalso (al_car(Kf) =:= gpr)) of
                                    true -> xa_be_a64_emit([csinv, Dg, al_cdr(Kf), 31, xa_be_a64_invert_cc(Cc)], St);
                                    false -> case ((FImm =:= -1) andalso (al_car(Kt) =:= gpr)) of
                                        true -> xa_be_a64_emit([csinv, Dg, al_cdr(Kt), 31, Cc], St);
                                        false -> Ip = xa_be_a64_try_select_imm_pair(Dg, Cc, TImm, FImm, St),
                                        case (not (Ip =:= nil orelse Ip =:= [])) of
                                            true -> Ip;
                                            false ->
                                                Rt = case (al_car(Kt) =:= gpr) of
                                                    true -> al_cdr(Kt);
                                                    false -> case (al_car(Kt) =:= zero) of
                                                        true -> 31;
                                                        false -> 16
                                                    end
                                                end,
                                                Rf = case (al_car(Kf) =:= gpr) of
                                                    true -> al_cdr(Kf);
                                                    false -> case (al_car(Kf) =:= zero) of
                                                        true -> 31;
                                                        false -> 17
                                                    end
                                                end,
                                                St2 = case (al_car(Kf) =:= mem) of
                                                    true ->
                                                        SF = xa_be_a64_load_op_gpr(OpF, 17, LocMap, Vmap, Fr, nil, DataMap, St),
                                                        case (Rt =:= 16) of
                                                            true -> xa_be_a64_load_op_gpr(OpT, 16, LocMap, Vmap, Fr, nil, DataMap, SF);
                                                            false -> SF
                                                        end;
                                                    false ->
                                                        ST = case (Rt =:= 16) of
                                                            true -> xa_be_a64_load_op_gpr(OpT, 16, LocMap, Vmap, Fr, nil, DataMap, St);
                                                            false -> St
                                                        end,
                                                        case (Rf =:= 17) of
                                                            true -> xa_be_a64_load_op_gpr(OpF, 17, LocMap, Vmap, Fr, nil, DataMap, ST);
                                                            false -> ST
                                                        end
                                                end,
                                                case (Rt =:= Rf) of
                                                    true ->
                                                        case (Rt =:= 31) of
                                                            true -> xa_be_a64_emit([movz, Dg, 0, 0], St2);
                                                            false -> case (Dg =:= Rt) of
                                                                true -> St2;
                                                                false -> xa_be_a64_emit(['mov-rr', Dg, Rt], St2)
                                                            end
                                                        end;
                                                    false -> xa_be_a64_emit([csel, Dg, Rt, Rf, Cc], St2)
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

%% Emit branchless `fcsel-d` selecting between two f64 operands into FPR `dx` after NZCV flags are set (flag-preserving loads).
xa_be_a64_emit_select_fcsel(Dx, Cc, OpT, OpF, LocMap, Vmap, Fr, DataMap, St) ->
    case (OpT =:= OpF) of
        true -> xa_be_a64_load_op_fpr(OpT, Dx, LocMap, Vmap, Fr, DataMap, St);
        false ->
            Tx = case (xa_air_v_op_tag(OpT) =:= var) of
                true -> xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpT), LocMap, Vmap, Fr));
                false -> -1
            end,
            Fx = case (xa_air_v_op_tag(OpF) =:= var) of
                true -> xa_be_a64_op_fpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpF), LocMap, Vmap, Fr));
                false -> -1
            end,
            Rt = case (Tx >= 0) of
                true -> Tx;
                false -> 30
            end,
            Rf = case (Fx >= 0) of
                true -> Fx;
                false -> 31
            end,
            St1 = case (Tx >= 0) of
                true -> St;
                false -> xa_be_a64_load_op_fpr(OpT, 30, LocMap, Vmap, Fr, DataMap, St)
            end,
            St2 = case (Fx >= 0) of
                true -> St1;
                false -> xa_be_a64_load_op_fpr(OpF, 31, LocMap, Vmap, Fr, DataMap, St1)
            end,
            case (Rt =:= Rf) of
                true ->
                    case (Dx =:= Rt) of
                        true -> St2;
                        false -> xa_be_a64_emit(['fmov-dd', Dx, Rt], St2)
                    end;
                false -> xa_be_a64_emit(['fcsel-d', Dx, Rt, Rf, Cc], St2)
            end
    end.

%% Main per-instruction lowering dispatcher
%% Classify a `l.select` arm (`gpr`, `zero` for XZR, `dmem`, `mem`, or `imm`) to choose branchless `csel` vs branch.
xa_be_a64_sel_arm_kind(Op, LocMap, Vmap, Fr) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true -> Xloc = xa_be_a64_vreg_loc(xa_air_v_op_arg1(Op), LocMap, Vmap, Fr),
        case (al_car(Xloc) =:= gpr) of
            true -> al_cons(gpr, al_cdr(Xloc));
            false -> case ((al_car(Xloc) =:= mem) andalso al_truthy(xa_be_a64_off_direct_p(al_cdr(Xloc), 8))) of
                true -> [dmem];
                false -> [mem]
            end
        end;
        false -> case ((xa_air_v_op_tag(Op) =:= 'imm-i') andalso (xa_air_v_op_arg1(Op) =:= 0)) of
            true -> al_cons(zero, 31);
            false -> [imm]
        end
    end.

%% Emit a load-all-before-store copy for constant `l.memcpy` <= 32B (using only x0..x3/x16/x17 already clobbered by
%% `l.memcpy` for cross-target overlap consistency), and unrolled 16B/8B/4B/2B/1B chunks for 33..64B.
xa_be_a64_emit_memcpy_unroll(Off, Rem, St) ->
    case (Rem =< 0) of
        true -> St;
        false -> case (Rem =:= 1) of
            true -> _Th1 = St,
            _Th2 = xa_be_a64_emit(['ldr-b', 16, 1, Off], _Th1),
            xa_be_a64_emit(['str-b', 16, 0, Off], _Th2);
            false -> case (Rem =:= 2) of
                true -> _Th1_1 = St,
                _Th2_1 = xa_be_a64_emit(['ldur-h', 16, 1, Off], _Th1_1),
                xa_be_a64_emit(['stur-h', 16, 0, Off], _Th2_1);
                false -> case (Rem =:= 3) of
                    true -> _Th1_2 = St,
                    _Th2_2 = xa_be_a64_emit(['ldur-h', 16, 1, Off], _Th1_2),
                    _Th3 = xa_be_a64_emit(['ldur-b', 17, 1, al_wrap((Off + 2))], _Th2_2),
                    _Th4 = xa_be_a64_emit(['stur-h', 16, 0, Off], _Th3),
                    xa_be_a64_emit(['stur-b', 17, 0, al_wrap((Off + 2))], _Th4);
                    false -> case (Rem =:= 4) of
                        true -> _Th1_3 = St,
                        _Th2_3 = xa_be_a64_emit(['ldur-w', 16, 1, Off], _Th1_3),
                        xa_be_a64_emit(['stur-w', 16, 0, Off], _Th2_3);
                        false -> case (Rem =< 7) of
                            true -> T4 = al_wrap((Off + al_wrap((Rem - 4)))),
                            _Th1_4 = St,
                            _Th2_4 = xa_be_a64_emit(['ldur-w', 16, 1, Off], _Th1_4),
                            _Th3_1 = xa_be_a64_emit(['ldur-w', 17, 1, T4], _Th2_4),
                            _Th4_1 = xa_be_a64_emit(['stur-w', 16, 0, Off], _Th3_1),
                            xa_be_a64_emit(['stur-w', 17, 0, T4], _Th4_1);
                            false -> case (Rem =:= 8) of
                                true -> _Th1_5 = St,
                                _Th2_5 = xa_be_a64_emit(['ldr-x', 16, 1, Off], _Th1_5),
                                xa_be_a64_emit(['str-x', 16, 0, Off], _Th2_5);
                                false -> case (Rem =< 15) of
                                    true -> T8 = al_wrap((Off + al_wrap((Rem - 8)))),
                                    _Th1_6 = St,
                                    _Th2_6 = xa_be_a64_emit(['ldur-x', 16, 1, Off], _Th1_6),
                                    _Th3_2 = xa_be_a64_emit(['ldur-x', 17, 1, T8], _Th2_6),
                                    _Th4_2 = xa_be_a64_emit(['stur-x', 16, 0, Off], _Th3_2),
                                    xa_be_a64_emit(['stur-x', 17, 0, T8], _Th4_2);
                                    false -> case (Rem =:= 16) of
                                        true -> Q = al_div(Off, 8),
                                        _Th1_7 = St,
                                        _Th2_7 = xa_be_a64_emit(['ldp-off', 16, 17, 1, Q], _Th1_7),
                                        xa_be_a64_emit(['stp-off', 16, 17, 0, Q], _Th2_7);
                                        false -> case (Rem =< 24) of
                                            true -> Q_1 = al_div(Off, 8),
                                            T8_1 = al_wrap((Off + al_wrap((Rem - 8)))),
                                            _Th1_8 = St,
                                            _Th2_8 = xa_be_a64_emit(['ldp-off', 16, 17, 1, Q_1], _Th1_8),
                                            _Th3_3 = xa_be_a64_emit(
                                                case (Rem =:= 24) of
                                                    true -> ['ldr-x', 2, 1, T8_1];
                                                    false -> ['ldur-x', 2, 1, T8_1]
                                                end,
                                                _Th2_8
                                            ),
                                            _Th4_3 = xa_be_a64_emit(['stp-off', 16, 17, 0, Q_1], _Th3_3),
                                            xa_be_a64_emit(
                                                case (Rem =:= 24) of
                                                    true -> ['str-x', 2, 0, T8_1];
                                                    false -> ['stur-x', 2, 0, T8_1]
                                                end,
                                                _Th4_3
                                            );
                                            false -> case (Rem =:= 32) of
                                                true -> Q_2 = al_div(Off, 8),
                                                _Th1_9 = St,
                                                _Th2_9 = xa_be_a64_emit(['ldp-off', 16, 17, 1, Q_2], _Th1_9),
                                                _Th3_4 = xa_be_a64_emit(['ldp-off', 2, 3, 1, al_wrap((Q_2 + 2))], _Th2_9),
                                                _Th4_4 = xa_be_a64_emit(['stp-off', 16, 17, 0, Q_2], _Th3_4),
                                                xa_be_a64_emit(['stp-off', 2, 3, 0, al_wrap((Q_2 + 2))], _Th4_4);
                                                false -> case (Rem =< 31) of
                                                    true -> Q_3 = al_div(Off, 8),
                                                    T8_2 = al_wrap((Off + al_wrap((Rem - 8)))),
                                                    _Th1_10 = St,
                                                    _Th2_10 = xa_be_a64_emit(['ldp-off', 16, 17, 1, Q_3], _Th1_10),
                                                    _Th3_5 = xa_be_a64_emit(['ldr-x', 2, 1, al_wrap((Off + 16))], _Th2_10),
                                                    _Th4_5 = xa_be_a64_emit(['ldur-x', 3, 1, T8_2], _Th3_5),
                                                    _Th5 = xa_be_a64_emit(['stp-off', 16, 17, 0, Q_3], _Th4_5),
                                                    _Th6 = xa_be_a64_emit(['str-x', 2, 0, al_wrap((Off + 16))], _Th5),
                                                    xa_be_a64_emit(['stur-x', 3, 0, T8_2], _Th6);
                                                    false -> Q_4 = al_div(Off, 8),
                                                    _Th1_11 = St,
                                                    _Th2_11 = xa_be_a64_emit(['ldp-off', 16, 17, 1, Q_4], _Th1_11),
                                                    _Th3_6 = xa_be_a64_emit(['stp-off', 16, 17, 0, Q_4], _Th2_11),
                                                    xa_be_a64_emit_memcpy_unroll(al_wrap((Off + 16)), al_wrap((Rem - 16)), _Th3_6)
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

%% Fold an immediate integer truncation to Alien's canonical signed sub-64-bit / b1 representation.
xa_be_a64_fold_trunc_imm(V, Wty) ->
    case (Wty =:= "i8") of
        true -> B = (V band 255),
        case (B >= 128) of
            true -> al_wrap((B - 256));
            false -> B
        end;
        false -> case (Wty =:= "i16") of
            true -> H = (V band 65535),
            case (H >= 32768) of
                true -> al_wrap((H - 65536));
                false -> H
            end;
            false -> case (Wty =:= "i32") of
                true -> W = (V band 4294967295),
                case (W >= 2147483648) of
                    true -> al_wrap((W - 4294967296));
                    false -> W
                end;
                false -> case (Wty =:= "b1") of
                    true -> (V band 1);
                    false -> V
                end
            end
        end
    end.

%% Main per-instruction AArch64 lowering dispatcher for callers without a pre-decoded opcode.
xa_be_a64_lower_inst(Ins, Ipos, AirFn, Ctx, St) ->
    Opstr = xa_be_a64_op_str(xa_air_inst_op(Ins)),
    C0 = case (al_len(Opstr) > 0) of
        true -> al_at(Opstr, 0);
        false -> 0
    end,
    xa_be_a64_lower_inst_op(Ins, Ipos, AirFn, Ctx, St, Opstr, C0).

%% Select the private pre-RA packed negative product, preserving the scalar operand and NaN order.
% local
xa_be_a64_lower_fmls(Ins, Ctx, St) ->
    D = al_car(xa_air_inst_dsts(Ins)),
    Args = xa_air_inst_args(Ins),
    Lm = al_at(Ctx, 2),
    Vm = al_at(Ctx, 3),
    Fr = al_at(Ctx, 4),
    Dst = xa_be_a64_vreg_loc(xa_air_v_dst_name(D), Lm, Vm, Fr),
    xa_be_a64_emit_v_neon_fma(
        'v-fmls',
        xa_be_a64_v_arr_of(xa_air_v_dst_type(D)),
        Dst,
        al_car(Args),
        al_nth(1, Args),
        al_nth(2, Args),
        Lm,
        Vm,
        Fr,
        al_at(Ctx, 1),
        St
    ).

%% Dispatch private packed subtraction separately from portable AIR-L operations.
xa_be_a64_lower_inst_op(Ins, Ipos, AirFn, Ctx, St, Opstr, C0) ->
    case (Opstr =:= "v.a64.fmls") of
        true -> xa_be_a64_lower_fmls(Ins, Ctx, St);
        false -> xa_be_a64_lower_inst_portable(Ins, Ipos, AirFn, Ctx, St, Opstr, C0)
    end.

%% Dispatch one portable AIR-L instruction on its pre-decoded opcode and leading byte.
% local
xa_be_a64_lower_inst_portable(Ins, Ipos, AirFn, Ctx, St, Opstr, C0) ->
    Args = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    FnLblMap = al_at(Ctx, 0),
    DataMap = al_at(Ctx, 1),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Fr = al_at(Ctx, 4),
    RaRes = al_at(Ctx, 5),
    BlkLblMap = al_at(Ctx, 6),
    Bmap = al_at(Ctx, 7),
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
        true -> xa_be_a64_vreg_loc(xa_air_v_dst_name(D0), LocMap, Vmap, Fr);
        false -> nil
    end,
    case (C0 =:= 108) of
        true -> xa_be_a64_lower_inst_op_low(
            Ins,
            Ipos,
            Ctx,
            St,
            Opstr,
            Args,
            Dsts,
            DataMap,
            LocMap,
            Vmap,
            Fr,
            Valtbl,
            D0,
            D0Ty,
            D0Xloc
        );
        false -> case (C0 =:= 99) of
            true -> xa_be_a64_lower_inst_op_c(Ins, Ctx, St, Opstr, Args, Dsts, Valtbl);
            false -> case (C0 =:= 104) of
                true -> case (Opstr =:= "h.const") of
                    true -> xa_be_a64_store_const_xloc(D0Xloc, al_car(Args), true, DataMap, St);
                    false -> case (Opstr =:= "h.refine") of
                        true -> xa_be_a64_move_op_to_xloc(D0Xloc, al_car(Args), LocMap, Vmap, Fr, nil, DataMap, St);
                        false -> case (Opstr =:= "h.mv.call") of
                            true -> xa_be_a64_emit_call_clo_ex(Dsts, Args, LocMap, Vmap, Fr, Valtbl, DataMap, al_at(Ctx, 8), St);
                            false -> case (Opstr =:= "h.clo.new") of
                                true -> xa_be_a64_emit_clo_new(D0Xloc, Args, FnLblMap, LocMap, Vmap, Fr, DataMap, St);
                                false -> case (Opstr =:= "h.arena.enter") of
                                    true -> xa_be_a64_emit([bl, "rt_arena_enter"], St);
                                    false -> case (Opstr =:= "h.arena.exit") of
                                        true -> xa_be_a64_emit_arena_exit(Dsts, Args, Ipos, RaRes, LocMap, Vmap, Fr, DataMap, St);
                                        false -> case (Opstr =:= "h.catch.enter") of
                                            true -> xa_be_a64_emit_catch_enter(Args, BlkLblMap, Bmap, St);
                                            false -> case (Opstr =:= "h.catch.exit") of
                                                true -> _Th1 = St,
                                                _Th2 = xa_be_a64_emit(['ldr-x', 16, 28, 208], _Th1),
                                                _Th3 = xa_be_a64_emit(['ldr-x', 16, 16, 0], _Th2),
                                                xa_be_a64_emit(['str-x', 16, 28, 208], _Th3);
                                                false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> case (C0 =:= 118) of
                    true -> case (not al_truthy(xa_be_a64_v_chk_inst(Opstr, Args, D0Ty, Valtbl))) of
                        true -> St;
                        false -> case (Opstr =:= "v.load") of
                            true -> HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                            Rem = case al_truthy(HasTy) of
                                true -> al_cdr(Args);
                                false -> Args
                            end,
                            xa_be_a64_emit_v_load(D0Xloc, D0Ty, Rem, LocMap, Vmap, Fr, DataMap, St);
                            false -> case (Opstr =:= "v.store") of
                                true -> HasTy_1 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                Rem_1 = case al_truthy(HasTy_1) of
                                    true -> al_cdr(Args);
                                    false -> Args
                                end,
                                Vty = case al_truthy(HasTy_1) of
                                    true -> xa_air_v_op_arg1(al_car(Args));
                                    false -> xa_air_v_op_type(al_nth(2, Rem_1), Valtbl)
                                end,
                                xa_be_a64_emit_v_store(Vty, Rem_1, LocMap, Vmap, Fr, DataMap, St);
                                false -> case ((Opstr =:= "v.add") orelse
                                    (Opstr =:= "v.sub") orelse
                                    (Opstr =:= "v.mul") orelse
                                    (Opstr =:= "v.min") orelse
                                    (Opstr =:= "v.max") orelse
                                    (Opstr =:= "v.cmpeq") orelse
                                    (Opstr =:= "v.cmpgt") orelse
                                    (Opstr =:= "v.or") orelse
                                    (Opstr =:= "v.and") orelse
                                    (Opstr =:= "v.xor") orelse
                                    (Opstr =:= "v.div")) of
                                    true -> OpA = al_nth(0, Args),
                                    OpB = al_nth(1, Args),
                                    Vty_1 = xa_air_v_op_type(OpA, Valtbl),
                                    Mn = xa_be_a64_v_neon_mn(Opstr, al_nth(0, xa_be_a64_vec_info(Vty_1))),
                                    case (not (Mn =:= nil orelse Mn =:= [])) of
                                        true -> xa_be_a64_emit_v_neon_bin(
                                            Mn,
                                            xa_be_a64_v_op_arr(Opstr, Vty_1),
                                            D0Xloc,
                                            OpA,
                                            OpB,
                                            LocMap,
                                            Vmap,
                                            Fr,
                                            DataMap,
                                            St
                                        );
                                        false -> case ((Opstr =:= "v.min") orelse (Opstr =:= "v.max")) of
                                            true -> xa_be_a64_emit_v_neon_minmax(
                                                (Opstr =:= "v.min"),
                                                Vty_1,
                                                D0Xloc,
                                                OpA,
                                                OpB,
                                                LocMap,
                                                Vmap,
                                                Fr,
                                                DataMap,
                                                St
                                            );
                                            false -> xa_be_a64_emit_v_lane_op(Opstr, D0Xloc, Vty_1, OpA, OpB, nil, LocMap, Vmap, Fr, DataMap, St)
                                        end
                                    end;
                                    false -> case (Opstr =:= "v.sqrt") of
                                        true -> xa_be_a64_emit_v_neon_un(
                                            'v-fsqrt',
                                            xa_be_a64_v_arr_of(D0Ty),
                                            D0Xloc,
                                            al_car(Args),
                                            LocMap,
                                            Vmap,
                                            Fr,
                                            DataMap,
                                            St
                                        );
                                        false -> case (Opstr =:= "v.sdot") of
                                            true -> xa_be_a64_emit_vsdot(D0Xloc, Args, Valtbl, LocMap, Vmap, Fr, DataMap, St);
                                            false -> case (Opstr =:= "v.f16.widen") of
                                                true -> xa_be_a64_emit_vf16_widen(D0Xloc, Args, LocMap, Vmap, Fr, DataMap, St);
                                                false -> case (Opstr =:= "v.f16.narrow") of
                                                    true -> xa_be_a64_emit_vf16_narrow(D0Xloc, Args, LocMap, Vmap, Fr, DataMap, St);
                                                    false -> case (Opstr =:= "v.fma") of
                                                        true -> OpA_1 = al_nth(0, Args),
                                                        OpB_1 = al_nth(1, Args),
                                                        OpC = al_nth(2, Args),
                                                        Vty_2 = xa_air_v_op_type(OpA_1, Valtbl),
                                                        Mn_1 = xa_be_a64_v_neon_mn(Opstr, al_nth(0, xa_be_a64_vec_info(Vty_2))),
                                                        case (Mn_1 =:= nil orelse Mn_1 =:= []) of
                                                            true -> xa_be_a64_emit_v_lane_op(Opstr, D0Xloc, Vty_2, OpA_1, OpB_1, OpC, LocMap, Vmap, Fr, DataMap, St);
                                                            false ->
                                                                xa_be_a64_emit_v_neon_fma(
                                                                    Mn_1,
                                                                    xa_be_a64_v_arr_of(Vty_2),
                                                                    D0Xloc,
                                                                    OpA_1,
                                                                    OpB_1,
                                                                    OpC,
                                                                    LocMap,
                                                                    Vmap,
                                                                    Fr,
                                                                    DataMap,
                                                                    St
                                                                )
                                                        end;
                                                        false -> case (Opstr =:= "v.movemask") of
                                                            true -> HasTy_2 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                                            SrcOp = case al_truthy(HasTy_2) of
                                                                true -> al_nth(1, Args);
                                                                false -> al_car(Args)
                                                            end,
                                                            xa_be_a64_emit_v_movemask(D0Xloc, SrcOp, Valtbl, LocMap, Vmap, Fr, DataMap, St);
                                                            false -> case ((Opstr =:= "v.pack") orelse (Opstr =:= "v.packh")) of
                                                                true -> Rem_2 = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')) of
                                                                    true -> al_cdr(Args);
                                                                    false -> Args
                                                                end,
                                                                xa_be_a64_emit_v_pack(
                                                                    D0Xloc,
                                                                    al_nth(0, Rem_2),
                                                                    al_nth(1, Rem_2),
                                                                    (Opstr =:= "v.packh"),
                                                                    Valtbl,
                                                                    LocMap,
                                                                    Vmap,
                                                                    Fr,
                                                                    DataMap,
                                                                    St
                                                                );
                                                                false -> case (Opstr =:= "v.broadcast") of
                                                                    true -> HasTy_3 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                                                    SrcOp_1 = case al_truthy(HasTy_3) of
                                                                        true -> al_nth(1, Args);
                                                                        false -> al_car(Args)
                                                                    end,
                                                                    xa_be_a64_emit_v_broadcast(D0Xloc, D0Ty, SrcOp_1, LocMap, Vmap, Fr, DataMap, St);
                                                                    false -> case (Opstr =:= "v.reduce") of
                                                                        true -> R = xa_be_a64_emit_v_neon_reduce(D0Xloc, Args, Valtbl, LocMap, Vmap, Fr, DataMap, St),
                                                                        case (R =:= nil orelse R =:= []) of
                                                                            true -> xa_be_a64_emit_v_reduce(D0Xloc, Args, Valtbl, LocMap, Vmap, Fr, DataMap, St);
                                                                            false -> R
                                                                        end;
                                                                        false -> case (Opstr =:= "v.widen") of
                                                                            true -> HasTy_4 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                                                            SrcOp_2 = case al_truthy(HasTy_4) of
                                                                                true -> al_nth(1, Args);
                                                                                false -> al_car(Args)
                                                                            end,
                                                                            xa_be_a64_emit_v_widen(D0Xloc, D0Ty, SrcOp_2, LocMap, Vmap, Fr, DataMap, St);
                                                                            false -> case (Opstr =:= "v.extract") of
                                                                                true -> HasTy_5 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                                                                Rem_3 = case al_truthy(HasTy_5) of
                                                                                    true -> al_cdr(Args);
                                                                                    false -> Args
                                                                                end,
                                                                                xa_be_a64_emit_v_extract(
                                                                                    D0Xloc,
                                                                                    D0Ty,
                                                                                    al_nth(0, Rem_3),
                                                                                    xa_air_v_op_arg1(al_nth(1, Rem_3)),
                                                                                    Valtbl,
                                                                                    LocMap,
                                                                                    Vmap,
                                                                                    Fr,
                                                                                    DataMap,
                                                                                    St
                                                                                );
                                                                                false -> case (Opstr =:= "v.zeroupper") of
                                                                                    true -> St;
                                                                                    false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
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
                    end;
                    false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
                end
            end
        end
    end.

%% Lower the `l.*` low-level AIR-L opcodes, dispatching on the opcode's third byte (groups chain through `-g2`..`-g6`).
% local
xa_be_a64_lower_inst_op_low(Ins, Ipos, Ctx, St, Opstr, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, D0, D0Ty, D0Xloc) ->
    case case (al_len(Opstr) > 2) of
    true -> al_at(Opstr, 2);
    false -> 0
end of
        108 -> case (Opstr =:= "l.load") of
            true -> xa_be_a64_emit_load(D0Xloc, Args, D0Ty, nil, LocMap, Vmap, Fr, DataMap, St);
            false -> case ((Opstr =:= "l.load.imm") orelse
                (Opstr =:= "l.load.vol") orelse
                (Opstr =:= "l.load.acq") orelse
                (Opstr =:= "l.load.sc")) of
                true -> xa_be_a64_emit_load(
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
                false -> case (Opstr =:= "l.loadx") of
                    true -> xa_be_a64_emit_loadx(D0Xloc, Args, D0Ty, LocMap, Vmap, Fr, DataMap, St);
                    false -> case (Opstr =:= "l.lt") of
                        true -> xa_be_a64_emit_cmp_b1("lt", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
                        false -> case (Opstr =:= "l.le") of
                            true -> xa_be_a64_emit_cmp_b1("le", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
                            false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
                        end
                    end
                end
            end
        end;
        115 -> case ((Opstr =:= "l.store") orelse (Opstr =:= "l.store.vol")) of
            true -> xa_be_a64_emit_store(Args, nil, LocMap, Vmap, Fr, DataMap, St);
            false -> case (Opstr =:= "l.sub") of
                true -> xa_be_a64_emit_alu_gpr(
                    'sub-r',
                    sub,
                    D0Xloc,
                    al_nth(0, Args),
                    al_nth(1, Args),
                    D0Ty,
                    LocMap,
                    Vmap,
                    Fr,
                    DataMap,
                    St
                );
                false -> case ((Opstr =:= "l.store.rel") orelse (Opstr =:= "l.store.sc")) of
                    true -> xa_be_a64_emit_store(Args, true, LocMap, Vmap, Fr, DataMap, St);
                    false -> case (Opstr =:= "l.storex") of
                        true -> xa_be_a64_emit_storex(Args, Valtbl, LocMap, Vmap, Fr, DataMap, St);
                        false -> case (Opstr =:= "l.store.wb") of
                            true -> xa_be_a64_emit_store_wb(Args, LocMap, Vmap, Fr, DataMap, St);
                            false -> case (Opstr =:= "l.shl") of
                                true -> xa_be_a64_emit_shift(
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
                                    true -> xa_be_a64_emit_shift(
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
                                        true -> xa_be_a64_emit_shift(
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
                                        false -> case ((Opstr =:= "l.sdiv") orelse (Opstr =:= "l.srem")) of
                                            true -> xa_be_a64_leaf_tag_div(
                                                DataMap,
                                                D0,
                                                al_nth(0, Args),
                                                al_nth(1, Args),
                                                LocMap,
                                                Vmap,
                                                Fr,
                                                St,
                                                xa_be_a64_emit_divrem(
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
                                            false -> case (Opstr =:= "l.sext") of
                                                true -> HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                                                SrcOp = case al_truthy(HasTy) of
                                                    true -> al_nth(1, Args);
                                                    false -> al_car(Args)
                                                end,
                                                Sty = al_str(xa_air_v_op_type(SrcOp, Valtbl)),
                                                RD = case (xa_be_a64_op_gpr_id(D0Xloc) >= 0) of
                                                    true -> xa_be_a64_op_gpr_id(D0Xloc);
                                                    false -> 16
                                                end,
                                                _Th1 = St,
                                                _Th2 = xa_be_a64_load_op_gpr(SrcOp, RD, LocMap, Vmap, Fr, nil, DataMap, _Th1),
                                                _Th3 = xa_be_a64_wrap_reg_width(RD, Sty, true, _Th2),
                                                xa_be_a64_store_gpr(D0Xloc, RD, _Th3);
                                                false -> case ((Opstr =:= "l.sub.ovf") orelse (Opstr =:= "l.sub.c")) of
                                                    true -> D1Xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(al_nth(1, Dsts)), LocMap, Vmap, Fr),
                                                    al_cdr(xa_be_a64_emit_alu_ovf_core(
    case (Opstr =:= "l.sub.ovf") of
        true -> 'sub-ovf';
        false -> 'sub-c'
    end,
    D0Xloc,
    D1Xloc,
    true,
    al_nth(0, Args),
    al_nth(1, Args),
    LocMap,
    Vmap,
    Fr,
    DataMap,
    St
));
                                                    false -> case (Opstr =:= "l.select") of
                                                        true -> OpC = al_nth(0, Args),
                                                        OpT = al_nth(1, Args),
                                                        OpF = al_nth(2, Args),
                                                        Dg = xa_be_a64_op_gpr_id(D0Xloc),
                                                        Dx = xa_be_a64_op_fpr_id(D0Xloc),
                                                        GprOk = (not al_truthy(xa_be_a64_rep_fp_simd_p(xa_air_ra_norm_rep(D0Ty)))),
                                                        Kt = case al_truthy(GprOk) of
                                                            true -> xa_be_a64_sel_arm_kind(OpT, LocMap, Vmap, Fr);
                                                            false -> nil
                                                        end,
                                                        Kf = case al_truthy(GprOk) of
                                                            true -> xa_be_a64_sel_arm_kind(OpF, LocMap, Vmap, Fr);
                                                            false -> nil
                                                        end,
                                                        case (OpT =:= OpF) of
                                                            true -> xa_be_a64_move_op_to_xloc(D0Xloc, OpT, LocMap, Vmap, Fr, nil, DataMap, St);
                                                            false -> case (al_truthy(GprOk) andalso (not ((al_car(Kt) =:= mem) andalso (al_car(Kf) =:= mem)))) of
                                                                true -> Cg = case (xa_air_v_op_tag(OpC) =:= var) of
                                                                    true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpC), LocMap, Vmap, Fr));
                                                                    false -> -1
                                                                end,
                                                                St1 = case (Cg >= 0) of
                                                                    true -> xa_be_a64_emit(['cmp-i', Cg, 0], St);
                                                                    false ->
                                                                        _Th1_1 = St,
                                                                        _Th2_1 = xa_be_a64_load_op_gpr(OpC, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                                                                        xa_be_a64_emit(['cmp-i', 16, 0], _Th2_1)
                                                                end,
                                                                RD_1 = case (Dg >= 0) of
                                                                    true -> Dg;
                                                                    false -> 16
                                                                end,
                                                                St2 = xa_be_a64_emit_select_csel(RD_1, "ne", Kt, Kf, OpT, OpF, LocMap, Vmap, Fr, DataMap, St1),
                                                                case (Dg >= 0) of
                                                                    true -> St2;
                                                                    false -> xa_be_a64_store_gpr(D0Xloc, 16, St2)
                                                                end;
                                                                false -> case ((Dx >= 0) andalso (al_str(D0Ty) =:= "f64")) of
                                                                    true -> Cg_1 = case (xa_air_v_op_tag(OpC) =:= var) of
                                                                        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpC), LocMap, Vmap, Fr));
                                                                        false -> -1
                                                                    end,
                                                                    St1_1 = case (Cg_1 >= 0) of
                                                                        true -> xa_be_a64_emit(['cmp-i', Cg_1, 0], St);
                                                                        false ->
                                                                            _Th1_2 = St,
                                                                            _Th2_2 = xa_be_a64_load_op_gpr(OpC, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                                                                            xa_be_a64_emit(['cmp-i', 16, 0], _Th2_2)
                                                                    end,
                                                                    xa_be_a64_emit_select_fcsel(Dx, "ne", OpT, OpF, LocMap, Vmap, Fr, DataMap, St1_1);
                                                                    false -> LfR = xa_be_a64_new_lbl(".Lself_", St),
                                                                    Lf = al_car(LfR),
                                                                    LdnR = xa_be_a64_new_lbl(".Lseldn_", al_cdr(LfR)),
                                                                    Ldn = al_car(LdnR),
                                                                    _Th1_3 = al_cdr(LdnR),
                                                                    _Th2_3 = xa_be_a64_load_op_gpr(OpC, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                                                                    _Th3_1 = xa_be_a64_emit([cbz, 16, Lf], _Th2_3),
                                                                    _Th4 = xa_be_a64_move_op_to_xloc(D0Xloc, OpT, LocMap, Vmap, Fr, nil, DataMap, _Th3_1),
                                                                    _Th5 = xa_be_a64_emit([b, Ldn], _Th4),
                                                                    _Th6 = xa_be_a64_emit([lbl, Lf], _Th5),
                                                                    _Th7 = xa_be_a64_move_op_to_xloc(D0Xloc, OpF, LocMap, Vmap, Fr, nil, DataMap, _Th6),
                                                                    xa_be_a64_emit([lbl, Ldn], _Th7)
                                                                end
                                                            end
                                                        end;
                                                        false -> case (Opstr =:= "l.sym.addr") of
                                                            true -> Lbl = al_str(xa_air_v_op_arg1(al_nth(0, Args))),
                                                            Dg_1 = xa_be_a64_op_gpr_id(D0Xloc),
                                                            RD_2 = case (Dg_1 >= 0) of
                                                                true -> Dg_1;
                                                                false -> 16
                                                            end,
                                                            _Th1_4 = St,
                                                            _Th2_4 = xa_be_a64_emit(['adr-lbl', RD_2, Lbl], _Th1_4),
                                                            xa_be_a64_store_gpr(D0Xloc, RD_2, _Th2_4);
                                                            false -> case (Opstr =:= "l.sys") of
                                                                true -> CmodC = case (al_len(Ctx) > 13) of
                                                                    true -> al_at(Ctx, 13);
                                                                    false -> nil
                                                                end,
                                                                Td = case (CmodC =:= nil orelse CmodC =:= []) of
                                                                    true -> nil;
                                                                    false -> xa_cmod_target_desc(CmodC)
                                                                end,
                                                                case ((not (Td =:= nil orelse Td =:= [])) andalso al_truthy(xa_tgt_apple_p(Td))) of
                                                                    true -> error("Apple targets forbid raw Linux l.sys/svc instruction");
                                                                    false ->
                                                                        SysRegs = ["x8", "x0", "x1", "x2", "x3", "x4", "x5"],
                                                                        A0 = al_car(Args),
                                                                        SysArgs = case (xa_air_v_op_tag(A0) =:= 'imm-sym') of
                                                                            true ->
                                                                                Sname = string:lowercase(xa_air_v_op_arg1(A0)),
                                                                                Snum = xa_be_a64_sys_num(Sname),
                                                                                case (Snum =:= nil orelse Snum =:= []) of
                                                                                    true -> error(("Unknown Linux AArch64 syscall name in l.sys: " ++ Sname));
                                                                                    false -> al_cons(['imm-i', Snum], al_cdr(Args))
                                                                                end;
                                                                            false -> Args
                                                                        end,
                                                                        Sp = xa_be_a64_mv_reg_pairs_typed(SysArgs, SysRegs, nil, LocMap, Vmap, nil, nil),
                                                                        Movs = case al_null(al_car(Sp)) of
                                                                            true -> nil;
                                                                            false -> xa_air_ra_resolve_parcopy(al_car(Sp), "x16")
                                                                        end,
                                                                        _Th1_5 = case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
                                                                            true -> error(("A64 syscall parcopy error: " ++ al_nth(1, Movs)));
                                                                            false -> xa_be_a64_emit_parcopy_movs(Movs, Fr, St)
                                                                        end,
                                                                        _Th2_5 = xa_be_a64_load_imm_typed_args(al_cdr(Sp), LocMap, Vmap, Fr, DataMap, _Th1_5),
                                                                        _Th3_2 = xa_be_a64_emit([svc, 0], _Th2_5),
                                                                        xa_be_a64_store_gpr(D0Xloc, 0, _Th3_2)
                                                                end;
                                                                false -> case (Opstr =:= "l.spin-hint") of
                                                                    true -> xa_be_a64_emit([yield], St);
                                                                    false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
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
        end;
        _ -> xa_be_a64_lower_inst_op_g2(
            Ins,
            Ipos,
            Ctx,
            St,
            Opstr,
            Args,
            Dsts,
            DataMap,
            LocMap,
            Vmap,
            Fr,
            Valtbl,
            D0,
            D0Ty,
            D0Xloc
        )
    end.

%% Dispatch group 2 of `xa-be-a64-lower-inst-op-low` covering the `97` through `112` arms, split out to
%% respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g3`.
% local
xa_be_a64_lower_inst_op_g2(Ins, Ipos, Ctx, St, Opstr, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, D0, D0Ty, D0Xloc) ->
    case case (al_len(Opstr) > 2) of
    true -> al_at(Opstr, 2);
    false -> 0
end of
        97 -> case (Opstr =:= "l.add") of
            true -> xa_be_a64_emit_alu_gpr(
                'add-r',
                add,
                D0Xloc,
                al_nth(0, Args),
                al_nth(1, Args),
                D0Ty,
                LocMap,
                Vmap,
                Fr,
                DataMap,
                St
            );
            false -> case (Opstr =:= "l.and") of
                true -> xa_be_a64_emit_alu_gpr(
                    'and-r',
                    'and',
                    D0Xloc,
                    al_nth(0, Args),
                    al_nth(1, Args),
                    D0Ty,
                    LocMap,
                    Vmap,
                    Fr,
                    DataMap,
                    St
                );
                false -> case (Opstr =:= "l.alloc") of
                    true -> xa_be_a64_emit_alloc(
                        D0Xloc,
                        Args,
                        xa_air_inst_attrs(Ins),
                        nil,
                        Valtbl,
                        LocMap,
                        Vmap,
                        Fr,
                        DataMap,
                        xa_be_a64_csp_saves(Ctx, Ipos),
                        St
                    );
                    false -> case (Opstr =:= "l.alloc.fill") of
                        true -> xa_be_a64_emit_alloc(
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
                        false -> case (Opstr =:= "l.addr") of
                            true -> RD = case (xa_be_a64_op_gpr_id(D0Xloc) >= 0) of
                                true -> xa_be_a64_op_gpr_id(D0Xloc);
                                false -> 16
                            end,
                            _Th1 = St,
                            _Th2 = xa_be_a64_load_op_gpr(al_nth(0, Args), RD, LocMap, Vmap, Fr, nil, DataMap, _Th1),
                            _Th3 = xa_be_a64_emit_bitm('and-bm', 'and-r', RD, RD, -8, 17, _Th2),
                            xa_be_a64_store_gpr(D0Xloc, RD, _Th3);
                            false -> case (Opstr =:= "l.alloca") of
                                true -> Dname = al_str(xa_air_v_dst_name(D0)),
                                Aoff = maps:get(Dname, xa_be_a64_fr_alloca_map(Fr), nil),
                                case (Aoff =:= nil orelse Aoff =:= []) of
                                    true -> error(("Missing A64 alloca frame slot for: " ++ Dname));
                                    false ->
                                        EffOff = (xa_be_a64_fr_alloca_base(Fr) + Aoff),
                                        Dg = xa_be_a64_op_gpr_id(D0Xloc),
                                        RD_1 = case (Dg >= 0) of
                                            true -> Dg;
                                            false -> 16
                                        end,
                                        St1 = xa_be_a64_emit_add_off(RD_1, 29, EffOff, 17, St),
                                        xa_be_a64_store_gpr(D0Xloc, RD_1, St1)
                                end;
                                false -> case ((Opstr =:= "l.add.ovf") orelse (Opstr =:= "l.add.c")) of
                                    true -> D1Xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(al_nth(1, Dsts)), LocMap, Vmap, Fr),
                                    al_cdr(xa_be_a64_emit_alu_ovf_core(
    case (Opstr =:= "l.add.ovf") of
        true -> 'add-ovf';
        false -> 'add-c'
    end,
    D0Xloc,
    D1Xloc,
    true,
    al_nth(0, Args),
    al_nth(1, Args),
    LocMap,
    Vmap,
    Fr,
    DataMap,
    St
));
                                    false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
                                end
                            end
                        end
                    end
                end
            end
        end;
        101 -> case (Opstr =:= "l.eq") of
            true -> xa_be_a64_emit_cmp_b1("eq", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
            false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
        end;
        110 -> case (Opstr =:= "l.ne") of
            true -> xa_be_a64_emit_cmp_b1("ne", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
            false -> case (Opstr =:= "l.not") of
                true -> RD_2 = case (xa_be_a64_op_gpr_id(D0Xloc) >= 0) of
                    true -> xa_be_a64_op_gpr_id(D0Xloc);
                    false -> 16
                end,
                _Th1_1 = St,
                _Th2_1 = xa_be_a64_load_op_gpr(al_car(Args), RD_2, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                _Th3_1 = xa_be_a64_emit(['mvn-r', RD_2, RD_2], _Th2_1),
                _Th4 = xa_be_a64_wrap_reg_width(RD_2, al_str(D0Ty), true, _Th3_1),
                xa_be_a64_store_gpr(D0Xloc, RD_2, _Th4);
                false -> case (Opstr =:= "l.neg") of
                    true -> RD_3 = case (xa_be_a64_op_gpr_id(D0Xloc) >= 0) of
                        true -> xa_be_a64_op_gpr_id(D0Xloc);
                        false -> 16
                    end,
                    _Th1_2 = St,
                    _Th2_2 = xa_be_a64_load_op_gpr(al_car(Args), RD_3, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                    _Th3_2 = xa_be_a64_emit(['neg-r', RD_3, RD_3], _Th2_2),
                    _Th4_1 = xa_be_a64_wrap_reg_width(RD_3, al_str(D0Ty), true, _Th3_2),
                    xa_be_a64_store_gpr(D0Xloc, RD_3, _Th4_1);
                    false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
                end
            end
        end;
        103 -> case (Opstr =:= "l.gt") of
            true -> xa_be_a64_emit_cmp_b1("gt", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
            false -> case (Opstr =:= "l.ge") of
                true -> xa_be_a64_emit_cmp_b1("ge", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
                false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
            end
        end;
        117 -> case (Opstr =:= "l.ult") of
            true -> xa_be_a64_emit_cmp_b1("cc", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
            false -> case (Opstr =:= "l.ule") of
                true -> xa_be_a64_emit_cmp_b1("ls", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
                false -> case (Opstr =:= "l.ugt") of
                    true -> xa_be_a64_emit_cmp_b1("hi", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
                    false -> case (Opstr =:= "l.uge") of
                        true -> xa_be_a64_emit_cmp_b1("cs", D0Xloc, al_nth(0, Args), al_nth(1, Args), LocMap, Vmap, Fr, DataMap, St);
                        false -> case ((Opstr =:= "l.udiv") orelse (Opstr =:= "l.urem")) of
                            true -> xa_be_a64_leaf_tag_div(
                                DataMap,
                                D0,
                                al_nth(0, Args),
                                al_nth(1, Args),
                                LocMap,
                                Vmap,
                                Fr,
                                St,
                                xa_be_a64_emit_divrem(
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
                                true -> OpA = al_nth(0, Args),
                                OpB = al_nth(1, Args),
                                Dg_1 = xa_be_a64_op_gpr_id(D0Xloc),
                                Ag = case (xa_air_v_op_tag(OpA) =:= var) of
                                    true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr));
                                    false -> -1
                                end,
                                Bg = case (xa_air_v_op_tag(OpB) =:= var) of
                                    true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpB), LocMap, Vmap, Fr));
                                    false -> -1
                                end,
                                RD_4 = case (Dg_1 >= 0) of
                                    true -> Dg_1;
                                    false -> 16
                                end,
                                Ra = case (Ag >= 0) of
                                    true -> Ag;
                                    false -> 16
                                end,
                                Rb = case (Bg >= 0) of
                                    true -> Bg;
                                    false -> 17
                                end,
                                St1_1 = case (Ag >= 0) of
                                    true -> St;
                                    false -> xa_be_a64_load_op_gpr(OpA, 16, LocMap, Vmap, Fr, nil, DataMap, St)
                                end,
                                St2 = case (Bg >= 0) of
                                    true -> St1_1;
                                    false -> xa_be_a64_load_op_gpr(OpB, 17, LocMap, Vmap, Fr, nil, DataMap, St1_1)
                                end,
                                _Th1_3 = St2,
                                _Th2_3 = xa_be_a64_emit([umulh, RD_4, Ra, Rb], _Th1_3),
                                xa_be_a64_store_gpr(D0Xloc, RD_4, _Th2_3);
                                false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
                            end
                        end
                    end
                end
            end
        end;
        118 -> case ((Opstr =:= "l.val.bits") orelse (Opstr =:= "l.val.from.i64")) of
            true -> xa_be_a64_move_op_to_xloc(D0Xloc, al_car(Args), LocMap, Vmap, Fr, nil, DataMap, St);
            false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
        end;
        112 -> case (Opstr =:= "l.ptr.add") of
            true -> xa_be_a64_emit_alu_gpr(
                'add-r',
                add,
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
                true -> xa_be_a64_move_op_to_xloc(D0Xloc, al_car(Args), LocMap, Vmap, Fr, nil, DataMap, St);
                false -> case (Opstr =:= "l.popcnt") of
                    true -> RD_5 = case (xa_be_a64_op_gpr_id(D0Xloc) >= 0) of
                        true -> xa_be_a64_op_gpr_id(D0Xloc);
                        false -> 16
                    end,
                    Dty = al_str(D0Ty),
                    S0 = xa_be_a64_load_op_gpr(al_car(Args), 16, LocMap, Vmap, Fr, nil, DataMap, St),
                    S1 = case (Dty =:= "i8") of
                        true -> xa_be_a64_emit(['and-bm', 16, 16, 0, 7], S0);
                        false -> case (Dty =:= "i16") of
                            true -> xa_be_a64_emit(['and-bm', 16, 16, 0, 15], S0);
                            false -> case (Dty =:= "i32") of
                                true -> xa_be_a64_emit(['and-bm', 16, 16, 0, 31], S0);
                                false -> S0
                            end
                        end
                    end,
                    _Th1_4 = S1,
                    _Th2_4 = xa_be_a64_emit(['fmov-dx', 31, 16], _Th1_4),
                    _Th3_3 = xa_be_a64_emit(['cnt-8b', 31, 31], _Th2_4),
                    _Th4_2 = xa_be_a64_emit(['addv-8b', 31, 31], _Th3_3),
                    _Th5 = xa_be_a64_emit(['fmov-xd', RD_5, 31], _Th4_2),
                    xa_be_a64_store_gpr(D0Xloc, RD_5, _Th5);
                    false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
                end
            end
        end;
        _ -> xa_be_a64_lower_inst_op_g3(
            Ins,
            St,
            Opstr,
            Args,
            Dsts,
            DataMap,
            LocMap,
            Vmap,
            Fr,
            Valtbl,
            D0Ty,
            D0Xloc
        )
    end.

%% Dispatch group 3 of `xa-be-a64-lower-inst-op-low` covering the `116` through `104` arms, split out to
%% respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g4`.
% local
xa_be_a64_lower_inst_op_g3(Ins, St, Opstr, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, D0Ty, D0Xloc) ->
    case case (al_len(Opstr) > 2) of
    true -> al_at(Opstr, 2);
    false -> 0
end of
        116 -> case (Opstr =:= "l.tag") of
            true -> Tg = xa_air_v_op_arg1(al_nth(1, Args)),
            RD = case (xa_be_a64_op_gpr_id(D0Xloc) >= 0) of
                true -> xa_be_a64_op_gpr_id(D0Xloc);
                false -> 16
            end,
            _Th1 = St,
            _Th2 = xa_be_a64_load_op_gpr(al_nth(0, Args), RD, LocMap, Vmap, Fr, nil, DataMap, _Th1),
            _Th3 = xa_be_a64_emit_add_off(RD, RD, Tg, 17, _Th2),
            xa_be_a64_store_gpr(D0Xloc, RD, _Th3);
            false -> case (Opstr =:= "l.trunc") of
                true -> HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                SrcOp = case al_truthy(HasTy) of
                    true -> al_nth(1, Args);
                    false -> al_car(Args)
                end,
                Wty = al_str(D0Ty),
                case ((xa_air_v_op_tag(SrcOp) =:= 'imm-i') andalso
                    is_number(xa_air_v_op_arg1(SrcOp)) andalso
                    (not is_float(xa_air_v_op_arg1(SrcOp))) andalso
                    al_truthy(xa_be_a64_fixnum_fits(xa_air_v_op_arg1(SrcOp)))) of
                    true ->
                        xa_be_a64_store_const_xloc(
                            D0Xloc,
                            ['imm-i', xa_be_a64_fold_trunc_imm(xa_air_v_op_arg1(SrcOp), Wty)],
                            nil,
                            DataMap,
                            St
                        );
                    false ->
                        RD_1 = case (xa_be_a64_op_gpr_id(D0Xloc) >= 0) of
                            true -> xa_be_a64_op_gpr_id(D0Xloc);
                            false -> 16
                        end,
                        _Th1_1 = St,
                        _Th2_1 = xa_be_a64_load_op_gpr(SrcOp, RD_1, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                        _Th3_1 = xa_be_a64_wrap_reg_width(RD_1, Wty, true, _Th2_1),
                        xa_be_a64_store_gpr(D0Xloc, RD_1, _Th3_1)
                end;
                false -> case (Opstr =:= "l.tc.load") of
                    true -> HasTy_1 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                    Rem = case al_truthy(HasTy_1) of
                        true -> al_cdr(Args);
                        false -> Args
                    end,
                    Sname = xa_air_v_tc_slot_name(al_car(Rem)),
                    Sinfo = xa_air_tc_slot_info(Sname),
                    Off = al_nth(0, Sinfo),
                    HasIdx = (xa_list_len(Rem) >= 2),
                    OpIdx = case al_truthy(HasIdx) of
                        true -> al_nth(1, Rem);
                        false -> nil
                    end,
                    IdxImm = case al_truthy(HasIdx) of true -> (xa_air_v_op_tag(OpIdx) =:= 'imm-i'); false -> nil end,
                    EffOff = case al_truthy(IdxImm) of
                        true -> (Off + (8 * xa_air_v_op_arg1(OpIdx)));
                        false -> Off
                    end,
                    Mty = case al_truthy(xa_air_v_float_type_p(D0Ty)) of
                        true -> "f64";
                        false -> "i64"
                    end,
                    case ((not al_truthy(HasIdx)) orelse al_truthy(IdxImm)) of
                        true -> xa_be_a64_load_from_mem(D0Xloc, Mty, 28, EffOff, Fr, St);
                        false ->
                            _Th1_2 = St,
                            _Th2_2 = xa_be_a64_load_op_gpr(OpIdx, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                            _Th3_2 = xa_be_a64_emit(['add-r-lsl', 16, 28, 16, 3], _Th2_2),
                            xa_be_a64_load_from_mem(D0Xloc, Mty, 16, Off, Fr, _Th3_2)
                    end;
                    false -> case (Opstr =:= "l.tc.store") of
                        true -> HasTy_2 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                        Rem_1 = case al_truthy(HasTy_2) of
                            true -> al_cdr(Args);
                            false -> Args
                        end,
                        Sname_1 = xa_air_v_tc_slot_name(al_car(Rem_1)),
                        Sinfo_1 = xa_air_tc_slot_info(Sname_1),
                        Off_1 = al_nth(0, Sinfo_1),
                        Nrem = xa_list_len(Rem_1),
                        Mty_1 = case al_truthy(HasTy_2) of
                            true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                            false -> "i64"
                        end,
                        case (Nrem =:= 2) of
                            true -> xa_be_a64_store_to_mem(Mty_1, 28, Off_1, al_nth(1, Rem_1), nil, LocMap, Vmap, Fr, DataMap, St);
                            false ->
                                OpIdx_1 = al_nth(1, Rem_1),
                                OpV = al_nth(2, Rem_1),
                                case (xa_air_v_op_tag(OpIdx_1) =:= 'imm-i') of
                                    true ->
                                        xa_be_a64_store_to_mem(
                                            Mty_1,
                                            28,
                                            (Off_1 + (8 * xa_air_v_op_arg1(OpIdx_1))),
                                            OpV,
                                            nil,
                                            LocMap,
                                            Vmap,
                                            Fr,
                                            DataMap,
                                            St
                                        );
                                    false ->
                                        _Th1_3 = St,
                                        _Th2_3 = xa_be_a64_load_op_gpr(OpIdx_1, 16, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                                        _Th3_3 = xa_be_a64_emit(['add-r-lsl', 16, 28, 16, 3], _Th2_3),
                                        xa_be_a64_store_to_mem(Mty_1, 16, Off_1, OpV, nil, LocMap, Vmap, Fr, DataMap, _Th3_3)
                                end
                        end;
                        false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
                    end
                end
            end
        end;
        105 -> case (Opstr =:= "l.i64.to.ptr") of
            true -> xa_be_a64_move_op_to_xloc(D0Xloc, al_car(Args), LocMap, Vmap, Fr, nil, DataMap, St);
            false -> case (Opstr =:= "l.isa") of
                true -> xa_be_a64_lower_isa(Ins, Dsts, Args, LocMap, Vmap, Fr, DataMap, St);
                false -> case (Opstr =:= "l.icache.flush") of
                    true -> LdcR = xa_be_a64_new_lbl(".La_icdc_", St),
                    Ldc = al_car(LdcR),
                    LdcdR = xa_be_a64_new_lbl(".La_icdcd_", al_cdr(LdcR)),
                    Ldcd = al_car(LdcdR),
                    LicR = xa_be_a64_new_lbl(".La_icic_", al_cdr(LdcdR)),
                    Lic = al_car(LicR),
                    LicdR = xa_be_a64_new_lbl(".La_icicd_", al_cdr(LicR)),
                    Licd = al_car(LicdR),
                    LdnR = xa_be_a64_new_lbl(".La_icdn_", al_cdr(LicdR)),
                    Ldn = al_car(LdnR),
                    _Th1_4 = al_cdr(LdnR),
                    _Th2_4 = xa_be_a64_emit(['stp-pre', 9, 10, 31, -4], _Th1_4),
                    _Th3_4 = xa_be_a64_emit(['stp-off', 11, 12, 31, 2], _Th2_4),
                    _Th4 = xa_be_a64_load_op_gpr(al_nth(0, Args), 16, LocMap, Vmap, Fr, nil, DataMap, _Th3_4),
                    _Th5 = xa_be_a64_load_op_gpr(al_nth(1, Args), 10, LocMap, Vmap, Fr, nil, DataMap, _Th4),
                    _Th6 = xa_be_a64_emit(['mov-rr', 9, 16], _Th5),
                    _Th7 = xa_be_a64_emit(['cmp-i', 10, 0], _Th6),
                    _Th8 = xa_be_a64_emit([bcond, "le", Ldn], _Th7),
                    _Th9 = xa_be_a64_emit(['add-r', 10, 9, 10], _Th8),
                    _Th10 = xa_be_a64_emit(['mrs-ctr-el0', 11], _Th9),
                    _Th11 = xa_be_a64_emit([ubfm, 12, 11, 16, 19], _Th10),
                    _Th12 = xa_be_a64_emit([movz, 16, 4, 0], _Th11),
                    _Th13 = xa_be_a64_emit([lslv, 12, 16, 12], _Th12),
                    _Th14 = xa_be_a64_emit(['sub-i', 16, 12, 1], _Th13),
                    _Th15 = xa_be_a64_emit(['mvn-r', 16, 16], _Th14),
                    _Th16 = xa_be_a64_emit(['and-r', 16, 9, 16], _Th15),
                    _Th17 = xa_be_a64_emit([lbl, Ldc], _Th16),
                    _Th18 = xa_be_a64_emit(['cmp-r', 16, 10], _Th17),
                    _Th19 = xa_be_a64_emit([bcond, "cs", Ldcd], _Th18),
                    _Th20 = xa_be_a64_emit(['dc-cvau', 16], _Th19),
                    _Th21 = xa_be_a64_emit(['add-r', 16, 16, 12], _Th20),
                    _Th22 = xa_be_a64_emit([b, Ldc], _Th21),
                    _Th23 = xa_be_a64_emit([lbl, Ldcd], _Th22),
                    _Th24 = xa_be_a64_emit(['dsb-ish'], _Th23),
                    _Th25 = xa_be_a64_emit(['and-bm', 12, 11, 0, 3], _Th24),
                    _Th26 = xa_be_a64_emit([movz, 16, 4, 0], _Th25),
                    _Th27 = xa_be_a64_emit([lslv, 12, 16, 12], _Th26),
                    _Th28 = xa_be_a64_emit(['sub-i', 16, 12, 1], _Th27),
                    _Th29 = xa_be_a64_emit(['mvn-r', 16, 16], _Th28),
                    _Th30 = xa_be_a64_emit(['and-r', 16, 9, 16], _Th29),
                    _Th31 = xa_be_a64_emit([lbl, Lic], _Th30),
                    _Th32 = xa_be_a64_emit(['cmp-r', 16, 10], _Th31),
                    _Th33 = xa_be_a64_emit([bcond, "cs", Licd], _Th32),
                    _Th34 = xa_be_a64_emit(['ic-ivau', 16], _Th33),
                    _Th35 = xa_be_a64_emit(['add-r', 16, 16, 12], _Th34),
                    _Th36 = xa_be_a64_emit([b, Lic], _Th35),
                    _Th37 = xa_be_a64_emit([lbl, Licd], _Th36),
                    _Th38 = xa_be_a64_emit(['dsb-ish'], _Th37),
                    _Th39 = xa_be_a64_emit([isb], _Th38),
                    _Th40 = xa_be_a64_emit([lbl, Ldn], _Th39),
                    _Th41 = xa_be_a64_emit(['ldp-off', 11, 12, 31, 2], _Th40),
                    xa_be_a64_emit(['ldp-post', 9, 10, 31, 4], _Th41);
                    false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
                end
            end
        end;
        104 -> case (Opstr =:= "l.hp.get") of
            true -> xa_be_a64_store_gpr(D0Xloc, 27, St);
            false -> case (Opstr =:= "l.hp.set") of
                true -> xa_be_a64_load_op_gpr(al_car(Args), 27, LocMap, Vmap, Fr, nil, DataMap, St);
                false -> case (Opstr =:= "l.hl.get") of
                    true -> xa_be_a64_store_gpr(D0Xloc, 26, St);
                    false -> case (Opstr =:= "l.hl.set") of
                        true -> xa_be_a64_load_op_gpr(al_car(Args), 26, LocMap, Vmap, Fr, nil, DataMap, St);
                        false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
                    end
                end
            end
        end;
        _ -> xa_be_a64_lower_inst_op_g4(
            Ins,
            St,
            Opstr,
            Args,
            Dsts,
            DataMap,
            LocMap,
            Vmap,
            Fr,
            Valtbl,
            D0Ty,
            D0Xloc
        )
    end.

%% Dispatch group 4 of `xa-be-a64-lower-inst-op-low` covering the `102` through `122` arms, split out to
%% respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g5`.
% local
xa_be_a64_lower_inst_op_g4(Ins, St, Opstr, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, D0Ty, D0Xloc) ->
    case case (al_len(Opstr) > 2) of
    true -> al_at(Opstr, 2);
    false -> 0
end of
        102 -> case (Opstr =:= "l.fix.word") of
            true -> case al_truthy(xa_be_a64_attr_flag_p(xa_air_inst_attrs(Ins), "tag0")) of
                true -> xa_be_a64_move_op_to_xloc(D0Xloc, al_car(Args), LocMap, Vmap, Fr, nil, DataMap, St);
                false ->
                    RD = case (xa_be_a64_op_gpr_id(D0Xloc) >= 0) of
                        true -> xa_be_a64_op_gpr_id(D0Xloc);
                        false -> 16
                    end,
                    _Th1 = St,
                    _Th2 = xa_be_a64_load_op_gpr(al_car(Args), RD, LocMap, Vmap, Fr, nil, DataMap, _Th1),
                    _Th3 = xa_be_a64_emit_bitm('and-bm', 'and-r', RD, RD, -8, 17, _Th2),
                    xa_be_a64_store_gpr(D0Xloc, RD, _Th3)
            end;
            false -> case (Opstr =:= "l.fp.get") of
                true -> xa_be_a64_store_gpr(D0Xloc, 29, St);
                false -> case ((Opstr =:= "l.fadd") orelse
                    (Opstr =:= "l.fsub") orelse
                    (Opstr =:= "l.fmul") orelse
                    (Opstr =:= "l.fdiv")) of
                    true -> F32P = (al_str(D0Ty) =:= "f32"),
                    Fop = case (Opstr =:= "l.fadd") of
                        true -> 'fadd-d';
                        false -> case (Opstr =:= "l.fsub") of
                            true -> 'fsub-d';
                            false -> case (Opstr =:= "l.fmul") of
                                true -> 'fmul-d';
                                false -> 'fdiv-d'
                            end
                        end
                    end,
                    xa_be_a64_emit_fpr_binop(
                        Fop,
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
                        F32P
                    );
                    false -> case (Opstr =:= "l.fsqrt") of
                        true -> F32P_1 = (al_str(D0Ty) =:= "f32"),
                        Ety = case al_truthy(F32P_1) of
                            true -> "f32";
                            false -> "f64"
                        end,
                        Dx = xa_be_a64_op_fpr_id(D0Xloc),
                        Tx = case (Dx >= 0) of
                            true -> Dx;
                            false -> 30
                        end,
                        S0 = xa_be_a64_load_op_fpr_typed(al_car(Args), Ety, Tx, LocMap, Vmap, Fr, DataMap, St),
                        S1 = case al_truthy(F32P_1) of
                            true ->
                                _Th1_1 = S0,
                                _Th2_1 = xa_be_a64_emit(['fcvt-ds', Tx, Tx], _Th1_1),
                                _Th3_1 = xa_be_a64_emit(['fsqrt-d', Tx, Tx], _Th2_1),
                                xa_be_a64_emit(['fcvt-sd', Tx, Tx], _Th3_1);
                            false -> xa_be_a64_emit(['fsqrt-d', Tx, Tx], S0)
                        end,
                        xa_be_a64_store_fpr(D0Xloc, Tx, Fr, S1);
                        false -> case ((Opstr =:= "l.ffloor") orelse (Opstr =:= "l.fceil") orelse (Opstr =:= "l.ftrunc")) of
                            true -> Aop = case (Opstr =:= "l.ffloor") of
                                true -> 'frintm-d';
                                false -> case (Opstr =:= "l.fceil") of
                                    true -> 'frintp-d';
                                    false -> 'frintz-d'
                                end
                            end,
                            Dx_1 = xa_be_a64_op_fpr_id(D0Xloc),
                            Tx_1 = case (Dx_1 >= 0) of
                                true -> Dx_1;
                                false -> 30
                            end,
                            S0_1 = xa_be_a64_load_op_fpr_typed(al_car(Args), "f64", Tx_1, LocMap, Vmap, Fr, DataMap, St),
                            S1_1 = xa_be_a64_emit([Aop, Tx_1, Tx_1], S0_1),
                            xa_be_a64_store_fpr(D0Xloc, Tx_1, Fr, S1_1);
                            false -> case (Opstr =:= "l.fma") of
                                true -> xa_be_a64_emit_fma(
                                    D0Xloc,
                                    D0Ty,
                                    al_nth(0, Args),
                                    al_nth(1, Args),
                                    al_nth(2, Args),
                                    LocMap,
                                    Vmap,
                                    Fr,
                                    DataMap,
                                    St
                                );
                                false -> case (Opstr =:= "l.fmsub") of
                                    true -> xa_be_a64_emit_fma_op(
                                        true,
                                        D0Xloc,
                                        D0Ty,
                                        al_nth(0, Args),
                                        al_nth(1, Args),
                                        al_nth(2, Args),
                                        LocMap,
                                        Vmap,
                                        Fr,
                                        DataMap,
                                        St
                                    );
                                    false -> case (Opstr =:= "l.f16.widen") of
                                        true -> xa_be_a64_emit_f16_widen(D0Xloc, al_car(Args), LocMap, Vmap, Fr, DataMap, St);
                                        false -> case (Opstr =:= "l.f16.narrow") of
                                            true -> xa_be_a64_emit_f16_narrow(D0Xloc, al_car(Args), LocMap, Vmap, Fr, DataMap, St);
                                            false -> case (Opstr =:= "l.fcmp") of
                                                true -> xa_be_a64_emit_fcmp(D0Xloc, Args, Valtbl, LocMap, Vmap, Fr, DataMap, St);
                                                false -> case ((Opstr =:= "l.fmin") orelse (Opstr =:= "l.fmax")) of
                                                    true -> xa_be_a64_emit_fminmax(
                                                        Opstr,
                                                        D0Xloc,
                                                        al_nth(0, Args),
                                                        al_nth(1, Args),
                                                        LocMap,
                                                        Vmap,
                                                        Fr,
                                                        DataMap,
                                                        St
                                                    );
                                                    false -> case (Opstr =:= "l.fence") of
                                                        true -> IoOrd = xa_air_v_io_fence_ord(Args, xa_air_inst_attrs(Ins)),
                                                        case (IoOrd =:= "io-acq") of
                                                            true -> xa_be_a64_emit(['dmb-oshld'], St);
                                                            false -> case (IoOrd =:= "io-rel") of
                                                                true -> xa_be_a64_emit(['dmb-osh'], St);
                                                                false -> case (IoOrd =:= "io-seq") of
                                                                    true -> xa_be_a64_emit(['dsb-sy'], St);
                                                                    false -> Ord = begin
                                                                        H = xa_air_v_get_attr(xa_air_inst_attrs(Ins), "ord"),
                                                                        case (H =:= nil orelse H =:= []) of
                                                                            true -> "sc";
                                                                            false -> al_str(al_cdr(H))
                                                                        end
                                                                    end,
                                                                    case ((Ord =:= "sc") orelse (Ord =:= "acqrel")) of
                                                                        true -> xa_be_a64_emit(['dmb-ish'], St);
                                                                        false -> St
                                                                    end
                                                                end
                                                            end
                                                        end;
                                                        false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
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
        end;
        122 -> case (Opstr =:= "l.zext") of
            true ->
                HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
                SrcOp = case al_truthy(HasTy) of
                    true -> al_nth(1, Args);
                    false -> al_car(Args)
                end,
                Sty = al_str(xa_air_v_op_type(SrcOp, Valtbl)),
                RD_1 = case (xa_be_a64_op_gpr_id(D0Xloc) >= 0) of
                    true -> xa_be_a64_op_gpr_id(D0Xloc);
                    false -> 16
                end,
                St1 = xa_be_a64_load_op_gpr(SrcOp, RD_1, LocMap, Vmap, Fr, nil, DataMap, St),
                _Th1_2 = case (not (Sty =:= "b1")) of
                    true -> xa_be_a64_wrap_reg_width(RD_1, Sty, nil, St1);
                    false -> case al_truthy(xa_air_opt_l_cmp_result_p(SrcOp, Valtbl)) of
                        true -> St1;
                        false -> xa_be_a64_emit(['and-bm', RD_1, RD_1, 0, 0], St1)
                    end
                end,
                _Th2_2 = xa_be_a64_wrap_reg_width(RD_1, al_str(D0Ty), true, _Th1_2),
                xa_be_a64_store_gpr(D0Xloc, RD_1, _Th2_2);
            false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
        end;
        _ -> xa_be_a64_lower_inst_op_g5(St, Opstr, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, D0Ty, D0Xloc)
    end.

%% Dispatch group 5 of `xa-be-a64-lower-inst-op-low` covering the `109` through `120` arms, split out to
%% respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g6`.
% local
xa_be_a64_lower_inst_op_g5(St, Opstr, Args, Dsts, DataMap, LocMap, Vmap, Fr, Valtbl, D0Ty, D0Xloc) ->
    case case (al_len(Opstr) > 2) of
    true -> al_at(Opstr, 2);
    false -> 0
end of
        109 -> case (Opstr =:= "l.mul") of
            true -> xa_be_a64_emit_alu_gpr(
                mul,
                mul,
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
                true -> D1Xloc = xa_be_a64_vreg_loc(xa_air_v_dst_name(al_nth(1, Dsts)), LocMap, Vmap, Fr),
                al_cdr(xa_be_a64_emit_alu_ovf_core(
    'mul-ovf',
    D0Xloc,
    D1Xloc,
    true,
    al_nth(0, Args),
    al_nth(1, Args),
    LocMap,
    Vmap,
    Fr,
    DataMap,
    St
));
                false -> case (Opstr =:= "l.mulh") of
                    true -> OpA = al_nth(0, Args),
                    OpB = al_nth(1, Args),
                    Dg = xa_be_a64_op_gpr_id(D0Xloc),
                    Ag = case (xa_air_v_op_tag(OpA) =:= var) of
                        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpA), LocMap, Vmap, Fr));
                        false -> -1
                    end,
                    Bg = case (xa_air_v_op_tag(OpB) =:= var) of
                        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(OpB), LocMap, Vmap, Fr));
                        false -> -1
                    end,
                    RD = case (Dg >= 0) of
                        true -> Dg;
                        false -> 16
                    end,
                    Ra = case (Ag >= 0) of
                        true -> Ag;
                        false -> 16
                    end,
                    Rb = case (Bg >= 0) of
                        true -> Bg;
                        false -> 17
                    end,
                    St1 = case (Ag >= 0) of
                        true -> St;
                        false -> xa_be_a64_load_op_gpr(OpA, 16, LocMap, Vmap, Fr, nil, DataMap, St)
                    end,
                    St2 = case (Bg >= 0) of
                        true -> St1;
                        false -> xa_be_a64_load_op_gpr(OpB, 17, LocMap, Vmap, Fr, nil, DataMap, St1)
                    end,
                    _Th1 = St2,
                    _Th2 = xa_be_a64_emit([smulh, RD, Ra, Rb], _Th1),
                    xa_be_a64_store_gpr(D0Xloc, RD, _Th2);
                    false -> case (Opstr =:= "l.memcpy") of
                        true -> OpLen = al_nth(2, Args),
                        ImmP = ((xa_air_v_op_tag(OpLen) =:= 'imm-i') andalso
                            is_number(xa_air_v_op_arg1(OpLen)) andalso
                            (not is_float(xa_air_v_op_arg1(OpLen)))),
                        ImmN = case al_truthy(ImmP) of
                            true -> xa_air_v_op_arg1(OpLen);
                            false -> -1
                        end,
                        case (al_truthy(ImmP) andalso (ImmN =< 0)) of
                            true -> St;
                            false -> case (al_truthy(ImmP) andalso (ImmN =< 64)) of
                                true -> _Th1_1 = St,
                                _Th2_1 = xa_be_a64_emit_fixed_args_setup(
                                    [al_nth(0, Args), al_nth(1, Args)],
                                    nil,
                                    Valtbl,
                                    LocMap,
                                    Vmap,
                                    Fr,
                                    DataMap,
                                    _Th1_1
                                ),
                                xa_be_a64_emit_memcpy_unroll(0, ImmN, _Th2_1);
                                false -> L8R = xa_be_a64_new_lbl(".Lmcp8_", St),
                                L8 = al_car(L8R),
                                LtR = xa_be_a64_new_lbl(".Lmcpt_", al_cdr(L8R)),
                                Lt = al_car(LtR),
                                LtlR = xa_be_a64_new_lbl(".Lmcptl_", al_cdr(LtR)),
                                Ltl = al_car(LtlR),
                                LdnR = xa_be_a64_new_lbl(".Lmcdn_", al_cdr(LtlR)),
                                Ldn = al_car(LdnR),
                                _Th1_2 = al_cdr(LdnR),
                                _Th2_2 = xa_be_a64_emit_fixed_args_setup(Args, nil, Valtbl, LocMap, Vmap, Fr, DataMap, _Th1_2),
                                _Th3 = xa_be_a64_emit(['cmp-i', 2, 0], _Th2_2),
                                _Th4 = xa_be_a64_emit([bcond, "le", Ldn], _Th3),
                                _Th5 = xa_be_a64_emit(['cmp-i', 2, 8], _Th4),
                                _Th6 = xa_be_a64_emit([bcond, "lo", Lt], _Th5),
                                _Th7 = xa_be_a64_emit([lbl, L8], _Th6),
                                _Th8 = xa_be_a64_emit(['ldr-x', 16, 1, 0], _Th7),
                                _Th9 = xa_be_a64_emit(['str-x', 16, 0, 0], _Th8),
                                _Th10 = xa_be_a64_emit(['add-i', 1, 1, 8], _Th9),
                                _Th11 = xa_be_a64_emit(['add-i', 0, 0, 8], _Th10),
                                _Th12 = xa_be_a64_emit(['sub-i', 2, 2, 8], _Th11),
                                _Th13 = xa_be_a64_emit(['cmp-i', 2, 8], _Th12),
                                _Th14 = xa_be_a64_emit([bcond, "cs", L8], _Th13),
                                _Th15 = xa_be_a64_emit([lbl, Lt], _Th14),
                                _Th16 = xa_be_a64_emit([cbz, 2, Ldn], _Th15),
                                _Th17 = xa_be_a64_emit([lbl, Ltl], _Th16),
                                _Th18 = xa_be_a64_emit(['ldr-b', 16, 1, 0], _Th17),
                                _Th19 = xa_be_a64_emit(['str-b', 16, 0, 0], _Th18),
                                _Th20 = xa_be_a64_emit(['add-i', 1, 1, 1], _Th19),
                                _Th21 = xa_be_a64_emit(['add-i', 0, 0, 1], _Th20),
                                _Th22 = xa_be_a64_emit(['subs-i', 2, 2, 1], _Th21),
                                _Th23 = xa_be_a64_emit([bcond, "ne", Ltl], _Th22),
                                xa_be_a64_emit([lbl, Ldn], _Th23)
                            end
                        end;
                        false -> case (Opstr =:= "l.memset") of
                            true -> L8R_1 = xa_be_a64_new_lbl(".Lmset8_", St),
                            L8_1 = al_car(L8R_1),
                            LtR_1 = xa_be_a64_new_lbl(".Lmsett_", al_cdr(L8R_1)),
                            Lt_1 = al_car(LtR_1),
                            LtlR_1 = xa_be_a64_new_lbl(".Lmsettl_", al_cdr(LtR_1)),
                            Ltl_1 = al_car(LtlR_1),
                            LdnR_1 = xa_be_a64_new_lbl(".Lmsdn_", al_cdr(LtlR_1)),
                            Ldn_1 = al_car(LdnR_1),
                            _Th1_3 = al_cdr(LdnR_1),
                            _Th2_3 = xa_be_a64_emit_fixed_args_setup(Args, nil, Valtbl, LocMap, Vmap, Fr, DataMap, _Th1_3),
                            _Th3_1 = xa_be_a64_emit(['cmp-i', 2, 0], _Th2_3),
                            _Th4_1 = xa_be_a64_emit([bcond, "le", Ldn_1], _Th3_1),
                            _Th5_1 = xa_be_a64_emit(['cmp-i', 2, 8], _Th4_1),
                            _Th6_1 = xa_be_a64_emit([bcond, "lo", Lt_1], _Th5_1),
                            _Th7_1 = xa_be_a64_emit(['and-bm', 1, 1, 0, 7], _Th6_1),
                            _Th8_1 = xa_be_a64_emit_imm64(16, 72340172838076673, _Th7_1),
                            _Th9_1 = xa_be_a64_emit([mul, 3, 1, 16], _Th8_1),
                            _Th10_1 = xa_be_a64_emit([lbl, L8_1], _Th9_1),
                            _Th11_1 = xa_be_a64_emit(['str-x', 3, 0, 0], _Th10_1),
                            _Th12_1 = xa_be_a64_emit(['add-i', 0, 0, 8], _Th11_1),
                            _Th13_1 = xa_be_a64_emit(['sub-i', 2, 2, 8], _Th12_1),
                            _Th14_1 = xa_be_a64_emit(['cmp-i', 2, 8], _Th13_1),
                            _Th15_1 = xa_be_a64_emit([bcond, "cs", L8_1], _Th14_1),
                            _Th16_1 = xa_be_a64_emit([lbl, Lt_1], _Th15_1),
                            _Th17_1 = xa_be_a64_emit([cbz, 2, Ldn_1], _Th16_1),
                            _Th18_1 = xa_be_a64_emit([lbl, Ltl_1], _Th17_1),
                            _Th19_1 = xa_be_a64_emit(['str-b', 1, 0, 0], _Th18_1),
                            _Th20_1 = xa_be_a64_emit(['add-i', 0, 0, 1], _Th19_1),
                            _Th21_1 = xa_be_a64_emit(['subs-i', 2, 2, 1], _Th20_1),
                            _Th22_1 = xa_be_a64_emit([bcond, "ne", Ltl_1], _Th21_1),
                            xa_be_a64_emit([lbl, Ldn_1], _Th22_1);
                            false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
                        end
                    end
                end
            end
        end;
        111 -> case (Opstr =:= "l.or") of
            true ->
                xa_be_a64_emit_alu_gpr(
                    'orr-r',
                    'or',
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
            false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
        end;
        120 -> case (Opstr =:= "l.xor") of
            true -> xa_be_a64_emit_alu_gpr(
                'eor-r',
                'xor',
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
                xa_be_a64_emit_atomic(
                    case (Opstr =:= "l.xadd") of
                        true -> "xadd";
                        false -> "xchg"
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
                false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
            end
        end;
        _ -> xa_be_a64_lower_inst_op_g6(St, Opstr, Args, Dsts, DataMap, LocMap, Vmap, Fr, D0Ty, D0Xloc)
    end.

%% Dispatch group 6 of `xa-be-a64-lower-inst-op-low` covering the `99` through `114` arms, split out to
%% respect the function size cap; it also holds the original fallback.
% local
xa_be_a64_lower_inst_op_g6(St, Opstr, Args, Dsts, DataMap, LocMap, Vmap, Fr, D0Ty, D0Xloc) ->
    case case (al_len(Opstr) > 2) of
    true -> al_at(Opstr, 2);
    false -> 0
end of
        99 -> case (Opstr =:= "l.clo.self") of
            true -> St;
            false -> case (Opstr =:= "l.cvt.i64.f64") of
                true -> Dg = xa_be_a64_op_gpr_id(D0Xloc),
                RD = case (Dg >= 0) of
                    true -> Dg;
                    false -> 17
                end,
                Sx = xa_be_a64_op_fpr_reg(al_car(Args), LocMap, Vmap, Fr),
                Rs = case (Sx >= 0) of
                    true -> Sx;
                    false -> 30
                end,
                _Th1 = case (Sx >= 0) of
                    true -> St;
                    false -> xa_be_a64_load_op_fpr(al_car(Args), 30, LocMap, Vmap, Fr, DataMap, St)
                end,
                _Th2 = xa_be_a64_emit(['fcvtzs-xd', RD, Rs], _Th1),
                _Th3 = xa_be_a64_emit([movz, 16, 32768, 3], _Th2),
                _Th4 = xa_be_a64_emit(['adds-i', 31, RD, 1], _Th3),
                _Th5 = xa_be_a64_emit([csel, RD, 16, RD, "vs"], _Th4),
                _Th6 = xa_be_a64_emit(['fcmp-d', Rs, Rs], _Th5),
                _Th7 = xa_be_a64_emit([csel, RD, 16, RD, "vs"], _Th6),
                xa_be_a64_store_gpr(D0Xloc, RD, _Th7);
                false -> case (Opstr =:= "l.cvt.f64.i64") of
                    true -> Dx = xa_be_a64_op_fpr_id(D0Xloc),
                    Tx = case (Dx >= 0) of
                        true -> Dx;
                        false -> 30
                    end,
                    Ag = xa_be_a64_op_gpr_reg(al_car(Args), LocMap, Vmap, Fr),
                    Ra = case (Ag >= 0) of
                        true -> Ag;
                        false -> 16
                    end,
                    _Th1_1 = case (Ag >= 0) of
                        true -> St;
                        false -> xa_be_a64_load_op_gpr(al_car(Args), 16, LocMap, Vmap, Fr, nil, DataMap, St)
                    end,
                    _Th2_1 = xa_be_a64_emit(['scvtf-dx', Tx, Ra], _Th1_1),
                    xa_be_a64_store_fpr(D0Xloc, Tx, Fr, _Th2_1);
                    false -> case (Opstr =:= "l.cvt.f32.f64") of
                        true -> xa_be_a64_emit_fcvt('fcvt-sd', "f64", D0Xloc, al_car(Args), LocMap, Vmap, Fr, DataMap, St);
                        false -> case (Opstr =:= "l.cvt.f64.f32") of
                            true -> xa_be_a64_emit_fcvt('fcvt-ds', "f32", D0Xloc, al_car(Args), LocMap, Vmap, Fr, DataMap, St);
                            false -> case (Opstr =:= "l.ctz") of
                                true -> A0 = al_car(Args),
                                RD_1 = case (xa_be_a64_op_gpr_id(D0Xloc) >= 0) of
                                    true -> xa_be_a64_op_gpr_id(D0Xloc);
                                    false -> 16
                                end,
                                Ag_1 = case (xa_air_v_op_tag(A0) =:= var) of
                                    true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(A0), LocMap, Vmap, Fr));
                                    false -> -1
                                end,
                                case (Ag_1 >= 0) of
                                    true ->
                                        _Th1_2 = St,
                                        _Th2_2 = xa_be_a64_emit([rbit, RD_1, Ag_1], _Th1_2),
                                        _Th3_1 = xa_be_a64_emit([clz, RD_1, RD_1], _Th2_2),
                                        xa_be_a64_store_gpr(D0Xloc, RD_1, _Th3_1);
                                    false ->
                                        _Th1_3 = St,
                                        _Th2_3 = xa_be_a64_load_op_gpr(A0, RD_1, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                                        _Th3_2 = xa_be_a64_emit([rbit, RD_1, RD_1], _Th2_3),
                                        _Th4_1 = xa_be_a64_emit([clz, RD_1, RD_1], _Th3_2),
                                        xa_be_a64_store_gpr(D0Xloc, RD_1, _Th4_1)
                                end;
                                false -> case (Opstr =:= "l.clz") of
                                    true -> A0_1 = al_car(Args),
                                    RD_2 = case (xa_be_a64_op_gpr_id(D0Xloc) >= 0) of
                                        true -> xa_be_a64_op_gpr_id(D0Xloc);
                                        false -> 16
                                    end,
                                    Ag_2 = case (xa_air_v_op_tag(A0_1) =:= var) of
                                        true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(A0_1), LocMap, Vmap, Fr));
                                        false -> -1
                                    end,
                                    case (Ag_2 >= 0) of
                                        true ->
                                            _Th1_4 = St,
                                            _Th2_4 = xa_be_a64_emit([clz, RD_2, Ag_2], _Th1_4),
                                            xa_be_a64_store_gpr(D0Xloc, RD_2, _Th2_4);
                                        false ->
                                            _Th1_5 = St,
                                            _Th2_5 = xa_be_a64_load_op_gpr(A0_1, RD_2, LocMap, Vmap, Fr, nil, DataMap, _Th1_5),
                                            _Th3_3 = xa_be_a64_emit([clz, RD_2, RD_2], _Th2_5),
                                            xa_be_a64_store_gpr(D0Xloc, RD_2, _Th3_3)
                                    end;
                                    false -> case (Opstr =:= "l.cycles") of
                                        true -> RD_3 = case (xa_be_a64_op_gpr_id(D0Xloc) >= 0) of
                                            true -> xa_be_a64_op_gpr_id(D0Xloc);
                                            false -> 16
                                        end,
                                        _Th1_6 = St,
                                        _Th2_6 = xa_be_a64_emit(['mrs-cntvct', RD_3], _Th1_6),
                                        xa_be_a64_store_gpr(D0Xloc, RD_3, _Th2_6);
                                        false -> case (Opstr =:= "l.cpu.has") of
                                            true -> A0_2 = case (is_list(Args) andalso Args =/= []) of
                                                true -> al_car(Args);
                                                false -> nil
                                            end,
                                            Raw = case ((not (A0_2 =:= nil orelse A0_2 =:= [])) andalso is_list(xa_air_v_op_arg1(A0_2))) of
                                                true -> string:lowercase(xa_air_v_op_arg1(A0_2));
                                                false -> ""
                                            end,
                                            V = case ((Raw =:= "asimd") orelse (Raw =:= "neon") orelse (Raw =:= "fp")) of
                                                true -> 1;
                                                false -> 0
                                            end,
                                            xa_be_a64_store_const_xloc(D0Xloc, ['imm-i', V], nil, nil, St);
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
                                                xa_be_a64_emit_atomic("cas", Mty, Dsts, Rem, LocMap, Vmap, Fr, DataMap, St);
                                                false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end;
        98 -> case (Opstr =:= "l.bitcast") of
            true -> HasTy_1 = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
            SrcOp = case al_truthy(HasTy_1) of
                true -> al_nth(1, Args);
                false -> al_car(Args)
            end,
            Dty = al_str(D0Ty),
            case ((Dty =:= "f32") andalso (xa_air_v_op_tag(SrcOp) =:= 'imm-f')) of
                true -> Dx_1 = xa_be_a64_op_fpr_id(D0Xloc),
                Tx_1 = case (Dx_1 >= 0) of
                    true -> Dx_1;
                    false -> 30
                end,
                _Th1_7 = St,
                _Th2_7 = xa_be_a64_load_op_fpr_typed(SrcOp, "f32", Tx_1, LocMap, Vmap, Fr, DataMap, _Th1_7),
                xa_be_a64_store_fpr(D0Xloc, Tx_1, Fr, _Th2_7);
                false -> case ((Dty =:= "f64") andalso al_truthy(xa_be_a64_f64_imm_to_fpr_p(D0Xloc, SrcOp))) of
                    true -> xa_be_a64_emit_f64_imm_to_fpr(D0Xloc, SrcOp, St);
                    false -> case (Dty =:= "i32") of
                        true -> S1 = xa_be_a64_move_op_to_xloc(D0Xloc, SrcOp, LocMap, Vmap, Fr, nil, DataMap, St),
                        Dg_1 = xa_be_a64_op_gpr_id(D0Xloc),
                        case (Dg_1 >= 0) of
                            true -> xa_be_a64_wrap_reg_width(Dg_1, "i32", true, S1);
                            false ->
                                _Th1_8 = S1,
                                _Th2_8 = xa_be_a64_load_gpr(D0Xloc, 16, _Th1_8),
                                _Th3_4 = xa_be_a64_wrap_reg_width(16, "i32", true, _Th2_8),
                                xa_be_a64_store_gpr(D0Xloc, 16, _Th3_4)
                        end;
                        false -> xa_be_a64_move_op_to_xloc(D0Xloc, SrcOp, LocMap, Vmap, Fr, nil, DataMap, St)
                    end
                end
            end;
            false -> case (Opstr =:= "l.bswap") of
                true -> RD_4 = case (xa_be_a64_op_gpr_id(D0Xloc) >= 0) of
                    true -> xa_be_a64_op_gpr_id(D0Xloc);
                    false -> 16
                end,
                Dty_1 = al_str(D0Ty),
                S0 = xa_be_a64_load_op_gpr(al_car(Args), RD_4, LocMap, Vmap, Fr, nil, DataMap, St),
                S1_1 = case (Dty_1 =:= "i8") of
                    true -> xa_be_a64_wrap_reg_width(RD_4, "i8", true, S0);
                    false -> case (Dty_1 =:= "i16") of
                        true -> _Th1_9 = S0,
                        _Th2_9 = xa_be_a64_emit([rev, RD_4, RD_4], _Th1_9),
                        _Th3_5 = xa_be_a64_emit([ubfm, RD_4, RD_4, 48, 63], _Th2_9),
                        xa_be_a64_wrap_reg_width(RD_4, "i16", true, _Th3_5);
                        false -> case (Dty_1 =:= "i32") of
                            true -> _Th1_10 = S0,
                            _Th2_10 = xa_be_a64_emit([rev32, RD_4, RD_4], _Th1_10),
                            xa_be_a64_wrap_reg_width(RD_4, "i32", true, _Th2_10);
                            false -> xa_be_a64_emit([rev, RD_4, RD_4], S0)
                        end
                    end
                end,
                xa_be_a64_store_gpr(D0Xloc, RD_4, S1_1);
                false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
            end
        end;
        114 -> case (Opstr =:= "l.rotr32") of
            true ->
                Dg_2 = xa_be_a64_op_gpr_id(D0Xloc),
                RD_5 = case (Dg_2 >= 0) of
                    true -> Dg_2;
                    false -> 16
                end,
                WrapTy = case (al_str(D0Ty) =:= "i32") of
                    true -> "i32";
                    false -> "i64"
                end,
                case (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') of
                    true ->
                        _Th1_11 = St,
                        _Th2_11 = xa_be_a64_load_op_gpr(al_nth(0, Args), RD_5, LocMap, Vmap, Fr, nil, DataMap, _Th1_11),
                        _Th3_6 = xa_be_a64_emit(['ror-i32', RD_5, RD_5, al_mod(xa_air_v_op_arg1(al_nth(1, Args)), 32)], _Th2_11),
                        _Th4_2 = xa_be_a64_wrap_reg_width(RD_5, WrapTy, true, _Th3_6),
                        xa_be_a64_store_gpr(D0Xloc, RD_5, _Th4_2);
                    false ->
                        Ag_3 = case (xa_air_v_op_tag(al_nth(0, Args)) =:= var) of
                            true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(al_nth(0, Args)), LocMap, Vmap, Fr));
                            false -> -1
                        end,
                        Bg = case (xa_air_v_op_tag(al_nth(1, Args)) =:= var) of
                            true -> xa_be_a64_op_gpr_id(xa_be_a64_vreg_loc(xa_air_v_op_arg1(al_nth(1, Args)), LocMap, Vmap, Fr));
                            false -> -1
                        end,
                        Ra_1 = case (Ag_3 >= 0) of
                            true -> Ag_3;
                            false -> 16
                        end,
                        Rb = case (Bg >= 0) of
                            true -> Bg;
                            false -> 17
                        end,
                        S0_1 = case (Ag_3 < 0) of
                            true -> xa_be_a64_load_op_gpr(al_nth(0, Args), Ra_1, LocMap, Vmap, Fr, nil, DataMap, St);
                            false -> St
                        end,
                        S1_2 = case (Bg < 0) of
                            true -> xa_be_a64_load_op_gpr(al_nth(1, Args), Rb, LocMap, Vmap, Fr, nil, DataMap, S0_1);
                            false -> S0_1
                        end,
                        _Th1_12 = S1_2,
                        _Th2_12 = xa_be_a64_emit([rorv32, RD_5, Ra_1, Rb], _Th1_12),
                        _Th3_7 = xa_be_a64_wrap_reg_width(RD_5, WrapTy, true, _Th2_12),
                        xa_be_a64_store_gpr(D0Xloc, RD_5, _Th3_7)
                end;
            false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
        end;
        _ -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
    end.

%% Return exact shift count `k` in `1..62` when integer `c` equals `2^k`, else `-1`.
% -spec xa_be_a64_imm_pow2_k62(any()) -> integer().
xa_be_a64_imm_pow2_k62(C) ->
    case ((not is_number(C)) orelse is_float(C) orelse (C < 2)) of
        true -> -1;
        false -> case (C =< 576460752303423488) of
            true -> xa_be_a64_imm_pow2_k(C);
            false -> case (C =:= 1152921504606846976) of
                true -> 60;
                false -> case (C =:= 2305843009213693952) of
                    true -> 61;
                    false -> case (C =:= 4611686018427387904) of
                        true -> 62;
                        false -> -1
                    end
                end
            end
        end
    end.

%% Materialize optional overflow flag `d-flag` from NZCV condition `cc` and return `(cc . st)`.
% local
xa_be_a64_mul_ovf_finish(Cc, DFlag, MatFlagP, Fg, St) ->
    case (not al_truthy(MatFlagP)) of
        true -> al_cons(Cc, St);
        false ->
            RFlg = case (Fg >= 0) of
                true -> Fg;
                false -> 16
            end,
            al_cons(Cc, begin
    _Th1 = St,
    _Th2 = xa_be_a64_emit([cset, RFlg, Cc], _Th1),
    xa_be_a64_store_gpr(DFlag, RFlg, _Th2)
end)
    end.

%% Emit zero-flag / constant-zero overflow result for `l.mul.ovf` by `0` or `1` without touching `smulh`/`x11`.
%% Returns `("never" . st)` when `mat-flag-p` is nil so fused `br` jumps/falls through directly to the non-overflow block.
% local
xa_be_a64_mul_ovf_noovf(DFlag, MatFlagP, Fg, St) ->
    case (not al_truthy(MatFlagP)) of
        true -> al_cons("never", St);
        false ->
            RFlg = case (Fg >= 0) of
                true -> Fg;
                false -> 16
            end,
            al_cons("ne", begin
    _Th1 = St,
    _Th2 = xa_be_a64_emit([movz, RFlg, 0, 0], _Th1),
    xa_be_a64_store_gpr(DFlag, RFlg, _Th2)
end)
    end.

%% Strength-reduce `l.mul.ovf` by `0`, `1`, `-1` (`negs` + `vs`), or `2^k` (`ubfm` + `cmp-r-asr`), or return nil.
% local
xa_be_a64_emit_mul_ovf_imm(DRes, DFlag, MatFlagP, Dg, Fg, Lhs, Ag, C, LocMap, Vmap, Fr, DataMap, St) ->
    case (C =:= 0) of
        true -> RRes = case (Dg >= 0) of
            true -> Dg;
            false -> 16
        end,
        S1 = xa_be_a64_emit([movz, RRes, 0, 0], St),
        S2 = case (Dg < 0) of
            true -> xa_be_a64_store_gpr(DRes, RRes, S1);
            false -> S1
        end,
        xa_be_a64_mul_ovf_noovf(DFlag, MatFlagP, Fg, S2);
        false -> case (C =:= 1) of
            true -> S1_1 = case al_null(al_car(DRes)) of
                true -> St;
                false -> xa_be_a64_move_op_to_xloc(DRes, Lhs, LocMap, Vmap, Fr, nil, DataMap, St)
            end,
            xa_be_a64_mul_ovf_noovf(DFlag, MatFlagP, Fg, S1_1);
            false -> case (C =:= -1) of
                true -> Ra = case (Ag >= 0) of
                    true -> Ag;
                    false -> 16
                end,
                RRes_1 = case (Dg >= 0) of
                    true -> Dg;
                    false -> 16
                end,
                S0 = case (Ag >= 0) of
                    true -> St;
                    false -> xa_be_a64_load_op_gpr(Lhs, 16, LocMap, Vmap, Fr, nil, DataMap, St)
                end,
                S1_2 = xa_be_a64_emit(['subs-r', RRes_1, 31, Ra], S0),
                S2_1 = case (Dg < 0) of
                    true -> xa_be_a64_store_gpr(DRes, RRes_1, S1_2);
                    false -> S1_2
                end,
                xa_be_a64_mul_ovf_finish("vs", DFlag, MatFlagP, Fg, S2_1);
                false -> K = xa_be_a64_imm_pow2_k62(C),
                case (K =< 0) of
                    true -> nil;
                    false -> case ((Ag >= 0) andalso (Dg >= 0) andalso (not (Dg =:= Ag))) of
                        true -> xa_be_a64_mul_ovf_finish(
                            "ne",
                            DFlag,
                            MatFlagP,
                            Fg,
                            begin
                                _Th1 = St,
                                _Th2 = xa_be_a64_emit([ubfm, Dg, Ag, al_wrap((64 - K)), al_wrap((63 - K))], _Th1),
                                xa_be_a64_emit(['cmp-r-asr', Ag, Dg, K], _Th2)
                            end
                        );
                        false -> Ra_1 = case (Ag >= 0) of
                            true -> Ag;
                            false -> 17
                        end,
                        S0_1 = case (Ag >= 0) of
                            true -> St;
                            false -> xa_be_a64_load_op_gpr(Lhs, 17, LocMap, Vmap, Fr, nil, DataMap, St)
                        end,
                        S1_3 = begin
                            _Th1_1 = S0_1,
                            _Th2_1 = xa_be_a64_emit([ubfm, 16, Ra_1, al_wrap((64 - K)), al_wrap((63 - K))], _Th1_1),
                            _Th3 = xa_be_a64_emit(['cmp-r-asr', Ra_1, 16, K], _Th2_1),
                            xa_be_a64_store_gpr(DRes, 16, _Th3)
                        end,
                        xa_be_a64_mul_ovf_finish("ne", DFlag, MatFlagP, Fg, S1_3)
                    end
                end
            end
        end
    end.

%% Lower `l.mul.ovf` using power-of-2/`±1`/`0` strength reduction and zero-spill `x17`/`x16` scratch when any operand is in a GPR.
xa_be_a64_emit_mul_ovf_core(DRes, DFlag, MatFlagP, Dg, Fg, Lhs, Rhs, Ag, Bg, LocMap, Vmap, Fr, DataMap, St) ->
    RImmP = (xa_air_v_op_tag(Rhs) =:= 'imm-i'),
    ImmRes = case al_truthy(RImmP) of
        true ->
            xa_be_a64_emit_mul_ovf_imm(
                DRes,
                DFlag,
                MatFlagP,
                Dg,
                Fg,
                Lhs,
                Ag,
                xa_air_v_op_arg1(Rhs),
                LocMap,
                Vmap,
                Fr,
                DataMap,
                St
            );
        false -> nil
    end,
    case (not (ImmRes =:= nil orelse ImmRes =:= [])) of
        true -> ImmRes;
        false ->
            RRes = case (Dg >= 0) of
                true -> Dg;
                false -> 17
            end,
            SCore = case ((Ag >= 0) andalso (Bg >= 0)) of
                true -> _Th1 = St,
                _Th2 = xa_be_a64_emit([smulh, 16, Ag, Bg], _Th1),
                _Th3 = xa_be_a64_emit([mul, RRes, Ag, Bg], _Th2),
                xa_be_a64_emit(['cmp-r-asr63', 16, RRes], _Th3);
                false -> case (Ag >= 0) of
                    true -> _Th1_1 = St,
                    _Th2_1 = xa_be_a64_load_op_gpr(Rhs, 17, LocMap, Vmap, Fr, nil, DataMap, _Th1_1),
                    _Th3_1 = xa_be_a64_emit([smulh, 16, Ag, 17], _Th2_1),
                    _Th4 = xa_be_a64_emit([mul, RRes, Ag, 17], _Th3_1),
                    xa_be_a64_emit(['cmp-r-asr63', 16, RRes], _Th4);
                    false -> case (Bg >= 0) of
                        true -> _Th1_2 = St,
                        _Th2_2 = xa_be_a64_load_op_gpr(Lhs, 17, LocMap, Vmap, Fr, nil, DataMap, _Th1_2),
                        _Th3_2 = xa_be_a64_emit([smulh, 16, 17, Bg], _Th2_2),
                        _Th4_1 = xa_be_a64_emit([mul, RRes, 17, Bg], _Th3_2),
                        xa_be_a64_emit(['cmp-r-asr63', 16, RRes], _Th4_1);
                        false -> case (Dg >= 0) of
                            true -> _Th1_3 = St,
                            _Th2_3 = xa_be_a64_load_op_gpr(Lhs, 17, LocMap, Vmap, Fr, nil, DataMap, _Th1_3),
                            _Th3_3 = xa_be_a64_load_op_gpr(Rhs, 16, LocMap, Vmap, Fr, nil, DataMap, _Th2_3),
                            _Th4_2 = xa_be_a64_emit([mul, Dg, 17, 16], _Th3_3),
                            _Th5 = xa_be_a64_emit([smulh, 16, 17, 16], _Th4_2),
                            xa_be_a64_emit(['cmp-r-asr63', 16, Dg], _Th5);
                            false -> T0 = xa_be_a64_pick_gpr_temp(nil),
                            Tmp0 = xa_be_a64_fr_tmp0(Fr),
                            _Th1_4 = St,
                            _Th2_4 = xa_be_a64_emit_store_off(x, T0, 29, Tmp0, 17, _Th1_4),
                            _Th3_4 = xa_be_a64_load_op_gpr(Lhs, T0, LocMap, Vmap, Fr, nil, DataMap, _Th2_4),
                            _Th4_3 = xa_be_a64_load_op_gpr(Rhs, 17, LocMap, Vmap, Fr, nil, DataMap, _Th3_4),
                            _Th5_1 = xa_be_a64_emit([smulh, 16, T0, 17], _Th4_3),
                            _Th6 = xa_be_a64_emit([mul, 17, T0, 17], _Th5_1),
                            _Th7 = xa_be_a64_emit(['cmp-r-asr63', 16, 17], _Th6),
                            xa_be_a64_emit_load_off(x, T0, 29, Tmp0, 17, _Th7)
                        end
                    end
                end
            end,
            SSt = case (Dg < 0) of
                true ->
                    _Th1_5 = SCore,
                    _Th2_5 = xa_be_a64_emit(['mov-rr', 16, 17], _Th1_5),
                    xa_be_a64_store_gpr(DRes, 16, _Th2_5);
                false -> SCore
            end,
            xa_be_a64_mul_ovf_finish("ne", DFlag, MatFlagP, Fg, SSt)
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

