% [Alien pure view (erlang) | 107 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_x64_tramp_nil_slots/3, xa_be_x64_tramp_save_tc/4, xa_be_x64_tramp_restore_tc/4, xa_be_x64_tramp_emit_gs_restore/3, xa_be_x64_tramp_save_gprs/3, xa_be_x64_tramp_save_fprs/3, xa_be_x64_tramp_leaf_chk_args/4, xa_be_x64_tramp_leaf_tag_args/3, xa_be_x64_tramp_load_alien_args/3, xa_be_x64_tramp_unmarshal_ret/4, xa_be_x64_emit_export_c_tramp_lbl_opts/3, xa_be_x64_emit_export_c_tramp_lbl/3, xa_be_x64_emit_export_c_tramp/2, xa_be_x64_emit_eb_lifecycle_wrappers/1, xa_be_x64_emit_lib_lifecycle_wrappers_opt/2, xa_be_x64_emit_lib_lifecycle_wrappers/1, xa_be_x64_emit_pthread_start_tramp/1, xa_be_x64_emit_pthread_start_tramp_r15/1, xa_be_x64_emit_tc_r15_run_init/0, xa_be_x64_emit_posix_r15_lib_helpers/0, xa_be_x64_emit_win64_lib_helpers/0, xa_be_x64_standalone_cb_enter_sysv_ir/0, xa_be_x64_standalone_cb_enter_tcr15_ir/0, xa_be_x64_sa_anchor_ins/1, xa_be_x64_emit_x64_c_main/2, xa_be_x64_compile_fn_td_nhr/10, xa_be_x64_compile_fn_td_nogc/9, xa_be_x64_compile_fn_td/8, xa_be_x64_param_fty/1, xa_be_x64_tramp_marshal_args_sysv/8, xa_be_x64_tramp_marshal_args_win64/4, xa_be_x64_tramp_unmarshal_ret_off/4, xa_be_x64_win64_save_xmms/2, xa_be_x64_win64_restore_xmms/2, xa_be_x64_tramp_err_ret_onto/3, xa_be_x64_emit_export_c_tramp_win64_err/5, xa_be_x64_emit_export_c_tramp_win64/4, xa_be_x64_tramp_shared_helpers/1, xa_be_x64_tramp_sysv_entry_onto_opt/6, xa_be_x64_tramp_sysv_entry_onto/5, xa_be_x64_tramp_sysv_exit_onto_opt/8, xa_be_x64_tramp_sysv_exit_onto/7, xa_be_x64_tramp_sysv_catch_onto_opt/7, xa_be_x64_tramp_sysv_catch_onto/6, xa_be_x64_emit_export_c_tramp_sysv_v2_opt/7, xa_be_x64_emit_export_c_tramp_sysv_v2_err/6, xa_be_x64_emit_export_c_tramp_sysv_v2/5, xa_be_x64_count_param_tys/3, xa_be_x64_emit_export_c_tramp_lbl_td_opt/5, xa_be_x64_emit_export_c_tramp_lbl_td/4, xa_be_x64_tramp_catch_barrier_onto/2, xa_be_x64_tramp_clear_err_onto/2, xa_be_x64_peep_sext_selftest/0, xa_be_x64_peep_ctz_selftest/0, xa_be_x64_rot_selftest_src/0, xa_be_x64_rotate_selftest/0, xa_be_x64_nhr_harden_selftest/0, xa_be_x64_mmio_selftest_src/0, xa_be_x64_mmio_selftest/0, xa_be_x64_crf_demote_selftest/0, xa_be_x64_dss_nhr_selftest/0, xa_be_x64_vsib_selftest/0, xa_be_x64_avx2_dual_selftest/0, xa_be_x64_raw_mv_peep_selftest/0, xa_be_x64_noop_tmpsave_selftest/0, xa_be_x64_lv_setcc_ztest_selftest/0, xa_be_x64_avx_exit_live_selftest/0, xa_be_x64_nosb2_imm_selftest/0]).

%% Emit nil-fill (tagged 7) for all M counted GC slots [rbp-16 .. rbp-8*(M+1)] in one non-allocating block.
xa_be_x64_tramp_nil_slots(Idx, M, Acc) ->
    case (Idx >= M) of
        true -> Acc;
        false ->
            xa_be_x64_tramp_nil_slots(
                al_wrap((Idx + 1)),
                M,
                al_cons([142, 5, al_wrap((-16 - al_wrap((Idx * 8)))), 7], Acc)
            )
    end.

%% Save a list of TC offsets into [rbp + base-off - idx*8] onto reversed IR accumulator.
xa_be_x64_tramp_save_tc(Offs, Idx, BaseOff, Acc) ->
    case (Offs =:= nil orelse Offs =:= []) of
        true -> Acc;
        false ->
            TcOff = al_car(Offs),
            SlotOff = al_wrap((BaseOff - al_wrap((Idx * 8)))),
            _Th1 = Acc,
            _Th2 = al_cons([70, 11, TcOff], _Th1),
            _Th3 = al_cons([3, 5, SlotOff, 11], _Th2),
            xa_be_x64_tramp_save_tc(al_cdr(Offs), al_wrap((Idx + 1)), BaseOff, _Th3)
    end.

%% Restore a list of TC offsets from [rbp + base-off - idx*8] onto reversed IR accumulator.
xa_be_x64_tramp_restore_tc(Offs, Idx, BaseOff, Acc) ->
    case (Offs =:= nil orelse Offs =:= []) of
        true -> Acc;
        false ->
            TcOff = al_car(Offs),
            SlotOff = al_wrap((BaseOff - al_wrap((Idx * 8)))),
            _Th1 = Acc,
            _Th2 = al_cons([2, 11, 5, SlotOff], _Th1),
            _Th3 = al_cons([71, TcOff, 11], _Th2),
            xa_be_x64_tramp_restore_tc(al_cdr(Offs), al_wrap((Idx + 1)), BaseOff, _Th3)
    end.

%% Emit host gs: restoration sequence (restoring previous TC[70032] and host old_gs) using r10 = outer_c_rsp;
%% skips wrgsbase / arch_prctl when old_gs == tc (already installed).
xa_be_x64_tramp_emit_gs_restore(Lprctl, Ldone, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([2, 11, 10, 128], _Th1),
    _Th3 = al_cons([71, 70032, 11], _Th2),
    _Th4 = al_cons([2, 6, 10, 112], _Th3),
    _Th5 = al_cons([2, 11, 10, 120], _Th4),
    _Th6 = al_cons([22, 6, 11], _Th5),
    _Th7 = al_cons([5, "e", Ldone], _Th6),
    _Th8 = al_cons([16, 11, "rt_has_fsgsbase"], _Th7),
    _Th9 = al_cons([10, 11, 0], _Th8),
    _Th10 = al_cons([5, "e", Lprctl], _Th9),
    _Th11 = al_cons([178, 6], _Th10),
    _Th12 = al_cons([7, Ldone], _Th11),
    _Th13 = al_cons([0, Lprctl], _Th12),
    _Th14 = al_cons([4, 0, 158], _Th13),
    _Th15 = al_cons([4, 7, 4097], _Th14),
    _Th16 = al_cons([53], _Th15),
    al_cons([0, Ldone], _Th16).

%% Save only the incoming C GPR argument registers (0..ngpr-1) into [rsp + 0..40].
xa_be_x64_tramp_save_gprs(I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Reg = al_nth(I, [7, 6, 2, 1, 8, 9]),
            xa_be_x64_tramp_save_gprs(al_wrap((I + 1)), N, al_cons([3, 4, al_wrap((I * 8)), Reg], Acc))
    end.

%% Save only the incoming C XMM argument registers (0..nfpr-1) into [rsp + 48..104].
xa_be_x64_tramp_save_fprs(I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_be_x64_tramp_save_fprs(
                al_wrap((I + 1)),
                N,
                al_cons([96, 4, al_wrap((48 + al_wrap((I * 8)))), I], Acc)
            )
    end.

%% Accumulate 61-bit fixnum range failures for i64/int/u64/c-ptr leaf-entry C arguments into r11 without
%% branching per argument; all C argument registers remain intact until the single guard branch completes.
% local
xa_be_x64_tramp_leaf_cnt_i64(Params, N) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> N;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            xa_be_x64_tramp_leaf_cnt_i64(
                al_cdr(Params),
                case ((Fty =:= "i64") orelse (Fty =:= "int")) of
                    true -> al_wrap((N + 1));
                    false -> N
                end
            )
    end.

% local
xa_be_x64_tramp_leaf_chk_loop(Params, Gi, UseBias, Lslow, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            Reg = al_nth(Gi, [7, 6, 2, 1, 8, 9]),
            case (al_truthy(UseBias) andalso ((Fty =:= "i64") orelse (Fty =:= "int"))) of
                true -> _Th1 = Acc,
                _Th2 = al_cons([148, 0, Reg, 10, 0, 0], _Th1),
                _Th3 = al_cons([35, 0, 61], _Th2),
                _Th4 = al_cons([25, 11, 0], _Th3),
                xa_be_x64_tramp_leaf_chk_loop(al_cdr(Params), al_wrap((Gi + 1)), UseBias, Lslow, _Th4);
                false -> case ((Fty =:= "i64") orelse (Fty =:= "int")) of
                    true -> _Th1_1 = Acc,
                    _Th2_1 = al_cons([1, 0, Reg], _Th1_1),
                    _Th3_1 = al_cons([34, 0, 3], _Th2_1),
                    _Th4_1 = al_cons([36, 0, 3], _Th3_1),
                    _Th5 = al_cons([27, 0, Reg], _Th4_1),
                    _Th6 = al_cons([25, 11, 0], _Th5),
                    xa_be_x64_tramp_leaf_chk_loop(al_cdr(Params), al_wrap((Gi + 1)), UseBias, Lslow, _Th6);
                    false -> case ((Fty =:= "u64") orelse (Fty =:= "c-ptr")) of
                        true -> _Th1_2 = Acc,
                        _Th2_2 = al_cons([1, 0, Reg], _Th1_2),
                        _Th3_2 = al_cons([35, 0, 60], _Th2_2),
                        _Th4_2 = al_cons([25, 11, 0], _Th3_2),
                        xa_be_x64_tramp_leaf_chk_loop(al_cdr(Params), al_wrap((Gi + 1)), UseBias, Lslow, _Th4_2);
                        false -> xa_be_x64_tramp_leaf_chk_loop(al_cdr(Params), al_wrap((Gi + 1)), UseBias, Lslow, Acc)
                    end
                end
            end
    end.

xa_be_x64_tramp_leaf_chk_args(Params, Gi, Lslow, Acc) ->
    UseBias = ((Gi =:= 0) andalso (xa_be_x64_tramp_leaf_cnt_i64(Params, 0) >= 2)),
    Acc0 = case al_truthy(UseBias) of
        true -> al_cons([4, 10, 1152921504606846976], Acc);
        false -> Acc
    end,
    xa_be_x64_tramp_leaf_chk_loop(Params, Gi, UseBias, Lslow, Acc0).

%% Tag range-checked leaf-entry C scalar arguments in place in the SysV GPRs (rdi..r9) exactly as the general
%% trampoline marshals them: integers become x << 3 fixnums (i32 sign- and u32 zero-extended from the low 32 bits),
%% a C _Bool becomes nil/t from its low byte only (r10/r11 scratch).
xa_be_x64_tramp_leaf_tag_args(Params, Gi, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            Reg = al_nth(Gi, [7, 6, 2, 1, 8, 9]),
            case ((Fty =:= "i64") orelse (Fty =:= "int") orelse (Fty =:= "u64") orelse (Fty =:= "c-ptr")) of
                true -> xa_be_x64_tramp_leaf_tag_args(al_cdr(Params), al_wrap((Gi + 1)), al_cons([34, Reg, 3], Acc));
                false -> case (Fty =:= "i32") of
                    true -> _Th1 = Acc,
                    _Th2 = al_cons([145, 32, Reg, Reg], _Th1),
                    _Th3 = al_cons([34, Reg, 3], _Th2),
                    xa_be_x64_tramp_leaf_tag_args(al_cdr(Params), al_wrap((Gi + 1)), _Th3);
                    false -> case (Fty =:= "u32") of
                        true -> _Th1_1 = Acc,
                        _Th2_1 = al_cons([56, Reg, Reg], _Th1_1),
                        _Th3_1 = al_cons([34, Reg, 3], _Th2_1),
                        xa_be_x64_tramp_leaf_tag_args(al_cdr(Params), al_wrap((Gi + 1)), _Th3_1);
                        false -> case (Fty =:= "bool") of
                            true -> _Th1_2 = Acc,
                            _Th2_2 = al_cons([141, Reg], _Th1_2),
                            _Th3_2 = al_cons([28, Reg, Reg], _Th2_2),
                            _Th4 = al_cons([4, 11, 7], _Th3_2),
                            _Th5 = al_cons([16, 10, "rt_val_t"], _Th4),
                            _Th6 = al_cons([76, "ne", 11, 10], _Th5),
                            _Th7 = al_cons([1, Reg, 11], _Th6),
                            xa_be_x64_tramp_leaf_tag_args(al_cdr(Params), al_wrap((Gi + 1)), _Th7);
                            false -> error(("xa-be-x64-tramp-leaf-tag-args: unsupported type: " ++ Fty))
                        end
                    end
                end
            end
    end.

%% Load marshaled Alien val arguments from GC slots [rbp - 16 - idx*8] into Alien SysV GPR arg registers (and gs:[512..] if >6 args).
xa_be_x64_tramp_load_alien_args(Idx, N, Acc) ->
    case (Idx >= N) of
        true ->
            case (N > 6) of
                true -> al_cons([150, 200, al_wrap((N - 6))], Acc);
                false -> Acc
            end;
        false ->
            SlotOff = al_wrap((-16 - al_wrap((Idx * 8)))),
            case (Idx < 6) of
                true ->
                    Reg = al_nth(Idx, [7, 6, 2, 1, 8, 9]),
                    xa_be_x64_tramp_load_alien_args(al_wrap((Idx + 1)), N, al_cons([2, Reg, 5, SlotOff], Acc));
                false ->
                    ExOff = al_wrap((512 + al_wrap((al_wrap((Idx - 6)) * 8)))),
                    _Th1 = Acc,
                    _Th2 = al_cons([2, 11, 5, SlotOff], _Th1),
                    _Th3 = al_cons([71, ExOff, 11], _Th2),
                    xa_be_x64_tramp_load_alien_args(al_wrap((Idx + 1)), N, _Th3)
            end
    end.

%% Emit return-value unmarshaling from GC slot [rbp - 16] into C-side save slot [outer_c_rsp + 0],
%% inlining the fixnum fast path for i64/int/u64/c-ptr returns.
xa_be_x64_tramp_unmarshal_ret(RetTy, OuterOff, CSym, Acc) ->
    case (RetTy =:= "void") of
        true -> Acc;
        false -> case ((RetTy =:= "i64") orelse (RetTy =:= "int")) of
            true -> LSl = (".Ltramp_ri64s_" ++ CSym),
            LDn = (".Ltramp_ri64d_" ++ CSym),
            _Th1 = Acc,
            _Th2 = al_cons([2, 7, 5, -16], _Th1),
            _Th3 = al_cons([1, 11, 7], _Th2),
            _Th4 = al_cons([4, 10, 7], _Th3),
            _Th5 = al_cons([28, 11, 10], _Th4),
            _Th6 = al_cons([5, "ne", LSl], _Th5),
            _Th7 = al_cons([1, 0, 7], _Th6),
            _Th8 = al_cons([36, 0, 3], _Th7),
            _Th9 = al_cons([7, LDn], _Th8),
            _Th10 = al_cons([0, LSl], _Th9),
            _Th11 = al_cons([9, "rt_ffi_val_to_i64"], _Th10),
            _Th12 = al_cons([0, LDn], _Th11),
            _Th13 = al_cons([2, 10, 5, OuterOff], _Th12),
            al_cons([3, 10, 0, 0], _Th13);
            false -> case ((RetTy =:= "u64") orelse (RetTy =:= "c-ptr")) of
                true -> LSl_1 = (".Ltramp_ru64s_" ++ CSym),
                LDn_1 = (".Ltramp_ru64d_" ++ CSym),
                _Th1_1 = Acc,
                _Th2_1 = al_cons([2, 7, 5, -16], _Th1_1),
                _Th3_1 = al_cons([1, 11, 7], _Th2_1),
                _Th4_1 = al_cons([4, 10, 7], _Th3_1),
                _Th5_1 = al_cons([28, 11, 10], _Th4_1),
                _Th6_1 = al_cons([5, "ne", LSl_1], _Th5_1),
                _Th7_1 = al_cons([10, 7, 0], _Th6_1),
                _Th8_1 = al_cons([5, "l", LSl_1], _Th7_1),
                _Th9_1 = al_cons([1, 0, 7], _Th8_1),
                _Th10_1 = al_cons([36, 0, 3], _Th9_1),
                _Th11_1 = al_cons([7, LDn_1], _Th10_1),
                _Th12_1 = al_cons([0, LSl_1], _Th11_1),
                _Th13_1 = al_cons([9, "rt_ffi_val_to_u64"], _Th12_1),
                _Th14 = al_cons([0, LDn_1], _Th13_1),
                _Th15 = al_cons([2, 10, 5, OuterOff], _Th14),
                al_cons([3, 10, 0, 0], _Th15);
                false -> case (RetTy =:= "i32") of
                    true -> _Th1_2 = Acc,
                    _Th2_2 = al_cons([2, 7, 5, -16], _Th1_2),
                    _Th3_2 = al_cons([9, "rt_ffi_val_to_i32"], _Th2_2),
                    _Th4_2 = al_cons([2, 10, 5, OuterOff], _Th3_2),
                    al_cons([3, 10, 0, 0], _Th4_2);
                    false -> case (RetTy =:= "u32") of
                        true -> _Th1_3 = Acc,
                        _Th2_3 = al_cons([2, 7, 5, -16], _Th1_3),
                        _Th3_3 = al_cons([9, "rt_ffi_val_to_u32"], _Th2_3),
                        _Th4_3 = al_cons([2, 10, 5, OuterOff], _Th3_3),
                        al_cons([3, 10, 0, 0], _Th4_3);
                        false -> case (RetTy =:= "bool") of
                            true -> _Th1_4 = Acc,
                            _Th2_4 = al_cons([2, 11, 5, -16], _Th1_4),
                            _Th3_4 = al_cons([10, 11, 7], _Th2_4),
                            _Th4_4 = al_cons([140, "ne", 0], _Th3_4),
                            _Th5_2 = al_cons([141, 0], _Th4_4),
                            _Th6_2 = al_cons([2, 10, 5, OuterOff], _Th5_2),
                            al_cons([3, 10, 0, 0], _Th6_2);
                            false -> case (RetTy =:= "f64") of
                                true -> _Th1_5 = Acc,
                                _Th2_5 = al_cons([2, 7, 5, -16], _Th1_5),
                                _Th3_5 = al_cons([9, "rt_ffi_val_to_f64"], _Th2_5),
                                _Th4_5 = al_cons([2, 10, 5, OuterOff], _Th3_5),
                                al_cons([96, 10, 0, 0], _Th4_5);
                                false -> case (RetTy =:= "f32") of
                                    true -> _Th1_6 = Acc,
                                    _Th2_6 = al_cons([2, 7, 5, -16], _Th1_6),
                                    _Th3_6 = al_cons([9, "rt_ffi_val_to_f64"], _Th2_6),
                                    _Th4_6 = al_cons([117, 0, 0], _Th3_6),
                                    _Th5_3 = al_cons([2, 10, 5, OuterOff], _Th4_6),
                                    al_cons([115, 10, 0, 0], _Th5_3);
                                    false -> error(("xa-be-x64-emit-export-c-tramp: unsupported FFI return type: " ++ RetTy))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Emit SysV gs: x86-64 C-ABI export trampoline IR by delegating to the unified FFI v2 trampoline.
xa_be_x64_emit_export_c_tramp_lbl_opts(ExportDecl, LibPfx, AlienFnLbl) ->
    xa_be_x64_emit_export_c_tramp_sysv_v2_err(
        xa_ffi_exp_c_sym(ExportDecl),
        case is_list(AlienFnLbl) of
            true -> AlienFnLbl;
            false -> al_str(xa_ffi_exp_alien_fn(ExportDecl))
        end,
        xa_ffi_exp_params(ExportDecl),
        al_str(xa_ffi_exp_ret(ExportDecl)),
        nil,
        xa_ffi_exp_on_error(ExportDecl)
    ).

%% Emit x86-64 C-ABI export trampoline IR for one export-c declaration targeting resolved AIR label alien-fn-lbl.
xa_be_x64_emit_export_c_tramp_lbl(ExportDecl, LibPfx, AlienFnLbl) ->
    xa_be_x64_emit_export_c_tramp_lbl_opts(ExportDecl, LibPfx, AlienFnLbl).

%% Emit x86-64 C-ABI export trampoline IR for one export-c declaration per §§5.3-5.4.
xa_be_x64_emit_export_c_tramp(ExportDecl, LibPfx) ->
    xa_be_x64_emit_export_c_tramp_lbl(ExportDecl, LibPfx, al_str(xa_ffi_exp_alien_fn(ExportDecl))).

%% Emit the 13 R2 ext-bytes C-ABI tail-jump wrappers with `--lib-prefix` applied.
xa_be_x64_emit_eb_lifecycle_wrappers(Pfx) ->
    [
        [0, (Pfx ++ "alien_ext_bytes_registry_init")],
        [7, "rt_lib_ext_bytes_registry_init"],
        [0, (Pfx ++ "alien_ext_bytes_bind_registry")],
        [7, "rt_lib_ext_bytes_bind_registry"],
        [0, (Pfx ++ "alien_ext_bytes_disable_host_reg")],
        [7, "rt_lib_ext_bytes_disable_host_reg"],
        [0, (Pfx ++ "alien_ext_bytes_set_va_cap")],
        [7, "rt_lib_ext_bytes_set_va_cap"],
        [0, (Pfx ++ "alien_ext_bytes_va_reserve")],
        [7, "rt_lib_ext_bytes_va_reserve"],
        [0, (Pfx ++ "alien_ext_bytes_va_release")],
        [7, "rt_lib_ext_bytes_va_release"],
        [0, (Pfx ++ "alien_ext_bytes_va_quarantine_raw")],
        [7, "rt_lib_ext_bytes_va_quarantine_raw"],
        [0, (Pfx ++ "alien_ext_bytes_register")],
        [7, "rt_lib_ext_bytes_register"],
        [0, (Pfx ++ "alien_ext_bytes_pin")],
        [7, "rt_lib_ext_bytes_pin"],
        [0, (Pfx ++ "alien_ext_bytes_unpin")],
        [7, "rt_lib_ext_bytes_unpin"],
        [0, (Pfx ++ "alien_ext_bytes_revoke")],
        [7, "rt_lib_ext_bytes_revoke"],
        [0, (Pfx ++ "alien_ext_bytes_force_revoke_tag")],
        [7, "rt_lib_ext_bytes_force_revoke_tag"],
        [0, (Pfx ++ "alien_ext_bytes_force_revoke_thread")],
        [7, "rt_lib_ext_bytes_force_revoke_thread"]
    ].

%% Emit the 5 core C-ABI library lifecycle wrappers (plus 13 R2 ext-bytes wrappers when `eb-p`), `rt_lib_enter`, and `rt_lib_run_init_on_tc`.
xa_be_x64_emit_lib_lifecycle_wrappers_opt(LibPfx, EbP) ->
    Pfx = case is_list(LibPfx) of
        true -> LibPfx;
        false -> ""
    end,
    xa_append_fast(
        case al_truthy(EbP) of
            true -> xa_be_x64_emit_eb_lifecycle_wrappers(Pfx);
            false -> nil
        end,
        [
            [0, (Pfx ++ "alien_abi_version")],
            [4, 0, 1],
            [21],
            [0, (Pfx ++ "alien_lib_init")],
            [7, "rt_lib_init"],
            [0, (Pfx ++ "alien_lib_thread_detach")],
            [7, "rt_lib_thread_detach"],
            [0, (Pfx ++ "alien_lib_shutdown")],
            [7, "rt_lib_shutdown"],
            [0, (Pfx ++ "alien_last_error")],
            [7, "rt_lib_last_error"],
            [0, "rt_lib_enter"],
            [12, 4, 8],
            [16, 0, "rt_lib_init_state"],
            [10, 0, 1],
            [5, "ne", ".Lrt_lib_enter_slow"],
            [16, 7, "rt_lib_tc_key"],
            [9, "pthread_getspecific"],
            [28, 0, 0],
            [5, "e", ".Lrt_lib_enter_slow"],
            [0, ".Lrt_lib_enter_got"],
            [16, 11, "rt_has_fsgsbase"],
            [28, 11, 11],
            [5, "e", ".Lrt_lib_enter_prctl"],
            [177, 2],
            [22, 0, 2],
            [5, "e", ".Lrt_lib_enter_gs_done"],
            [178, 0],
            [0, ".Lrt_lib_enter_gs_done"],
            [11, 4, 8],
            [21],
            [0, ".Lrt_lib_enter_slow"],
            [9, "rt_lib_attach_tc_slow"],
            [28, 0, 0],
            [5, "ne", ".Lrt_lib_enter_got"],
            [163, 2, 2],
            [11, 4, 8],
            [21],
            [0, ".Lrt_lib_enter_prctl"],
            [1, 8, 0],
            [12, 4, 16],
            [4, 0, 158],
            [4, 7, 4100],
            [1, 6, 4],
            [53],
            [2, 2, 4, 0],
            [22, 8, 2],
            [5, "e", ".Lrt_lib_enter_prdone"],
            [4, 0, 158],
            [4, 7, 4097],
            [1, 6, 8],
            [53],
            [2, 2, 4, 0],
            [0, ".Lrt_lib_enter_prdone"],
            [1, 0, 8],
            [11, 4, 24],
            [21],
            [0, "rt_lib_run_init_on_tc"],
            [18, 3],
            [18, 5],
            [18, 12],
            [18, 13],
            [18, 14],
            [18, 15],
            [12, 4, 24],
            [3, 4, 8, 7],
            [16, 11, "rt_has_fsgsbase"],
            [10, 11, 0],
            [5, "e", ".Lrt_init_gs_prctl"],
            [177, 2],
            [3, 4, 0, 2],
            [178, 7],
            [7, ".Lrt_init_gs_done"],
            [0, ".Lrt_init_gs_prctl"],
            [4, 0, 158],
            [4, 7, 4100],
            [1, 6, 4],
            [53],
            [4, 0, 158],
            [4, 7, 4097],
            [2, 6, 4, 8],
            [53],
            [0, ".Lrt_init_gs_done"],
            [2, 2, 4, 0],
            [71, 70032, 2],
            [70, 12, 70016],
            [70, 13, 70024],
            [4, 3, 7],
            [4, 14, 7],
            [4, 15, 7],
            [1, 10, 4],
            [20, 0],
            [1, 5, 4],
            [20, 0],
            [12, 4, 16],
            [3, 5, -16, 10],
            [71, 344, 5],
            [71, 352, 4],
            [15, 11, ".Lrt_init_catch"],
            [71, 360, 11],
            [150, 320, 3],
            [9, "rt_lib_init_globals_on_tc"],
            [71, 70016, 12],
            [71, 70024, 13],
            [2, 10, 5, -16],
            [1, 4, 10],
            [4, 3, 0],
            [7, ".Lrt_init_restore_gs"],
            [0, ".Lrt_init_catch"],
            [4, 3, 7],
            [4, 14, 7],
            [4, 15, 7],
            [1, 7, 0],
            [9, "rt_ffi_set_last_err_val"],
            [4, 7, 0],
            [9, "rt_ffi_cleanup_unwind"],
            [71, 70016, 12],
            [71, 70024, 13],
            [2, 10, 5, -16],
            [1, 4, 10],
            [4, 3, -1],
            [0, ".Lrt_init_restore_gs"],
            [2, 6, 4, 0],
            [16, 11, "rt_has_fsgsbase"],
            [10, 11, 0],
            [5, "e", ".Lrt_init_rs_prctl"],
            [178, 6],
            [7, ".Lrt_init_done"],
            [0, ".Lrt_init_rs_prctl"],
            [4, 0, 158],
            [4, 7, 4097],
            [53],
            [0, ".Lrt_init_done"],
            [1, 0, 3],
            [11, 4, 24],
            [19, 15],
            [19, 14],
            [19, 13],
            [19, 12],
            [19, 5],
            [19, 3],
            [21]
        ]
    ).

%% Compatibility wrapper emitting all 18 x86-64 `--lib` lifecycle wrappers (5 core + 13 ext-bytes).
xa_be_x64_emit_lib_lifecycle_wrappers(LibPfx) ->
    xa_be_x64_emit_lib_lifecycle_wrappers_opt(LibPfx, true).

%% Link a newly started standalone pthread's TC (`rbx`) into `rt_sa_thr_head` under `rt_sa_thr_lock`.
% local
xa_be_x64_pthread_sa_link_ir() ->
    [
        [3, 3, 70088, 4],
        [15, 11, "rt_sa_thr_lock"],
        [0, ".Lrt_thr_sa_lk1"],
        [4, 0, 1],
        [73, 11, 0, 0],
        [28, 0, 0],
        [5, "e", ".Lrt_thr_sa_in"],
        [75],
        [7, ".Lrt_thr_sa_lk1"],
        [0, ".Lrt_thr_sa_in"],
        [16, 10, "rt_sa_thr_head"],
        [3, 3, 70096, 10],
        [142, 3, 70104, 0],
        [28, 10, 10],
        [5, "e", ".Lrt_thr_sa_h1"],
        [3, 10, 70104, 3],
        [0, ".Lrt_thr_sa_h1"],
        [17, "rt_sa_thr_head", 3],
        [142, 11, 0, 0]
    ].

%% Unlink an exiting standalone pthread's TC (`rbx`) from `rt_sa_thr_head` under `rt_sa_thr_lock`.
% local
xa_be_x64_pthread_sa_unlink_ir() ->
    [
        [15, 11, "rt_sa_thr_lock"],
        [0, ".Lrt_thr_sa_lk2"],
        [4, 0, 1],
        [73, 11, 0, 0],
        [28, 0, 0],
        [5, "e", ".Lrt_thr_sa_out"],
        [75],
        [7, ".Lrt_thr_sa_lk2"],
        [0, ".Lrt_thr_sa_out"],
        [2, 10, 3, 70104],
        [2, 9, 3, 70096],
        [28, 10, 10],
        [5, "e", ".Lrt_thr_sa_unh"],
        [3, 10, 70096, 9],
        [7, ".Lrt_thr_sa_unn"],
        [0, ".Lrt_thr_sa_unh"],
        [17, "rt_sa_thr_head", 9],
        [0, ".Lrt_thr_sa_unn"],
        [28, 9, 9],
        [5, "e", ".Lrt_thr_sa_done"],
        [3, 9, 70104, 10],
        [0, ".Lrt_thr_sa_done"],
        [142, 3, 70096, 0],
        [142, 3, 70104, 0],
        [142, 11, 0, 0]
    ].

%% Emit SysV x86-64 pthread start trampoline (`rt_thr_pthread_start(void *desc)`), registering/unlinking the thread in
%% `rt_sa_thr_head` when `sa-p` (standalone object with export-c/ffi-callback) so standalone `rt_lib_enter` finds actors.
xa_be_x64_emit_pthread_start_tramp(SaP) ->
    xa_append_fast(
        [
            [0, "rt_thr_pthread_start"],
            [18, 3],
            [18, 5],
            [18, 12],
            [18, 13],
            [18, 14],
            [18, 15],
            [12, 4, 24],
            [3, 4, 8, 7],
            [2, 3, 7, 16],
            [3, 3, 0, 3],
            [2, 0, 7, 24],
            [3, 3, 70032, 0],
            [16, 11, "rt_has_fsgsbase"],
            [10, 11, 0],
            [5, "e", ".Lrt_thr_start_prctl"],
            [178, 3],
            [7, ".Lrt_thr_start_gs"],
            [0, ".Lrt_thr_start_prctl"],
            [4, 0, 158],
            [4, 7, 4097],
            [1, 6, 3],
            [53],
            [0, ".Lrt_thr_start_gs"],
            [70, 12, 16],
            [70, 13, 24],
            [70, 0, 504],
            [10, 0, 0],
            [5, "ne", ".Lrt_thr_start_slok"],
            [1, 0, 4],
            [12, 0, 262144],
            [71, 504, 0],
            [0, ".Lrt_thr_start_slok"]
        ],
        xa_append_fast(
            case al_truthy(SaP) of
                true -> xa_be_x64_pthread_sa_link_ir();
                false -> nil
            end,
            xa_append_fast(
                [
                    [2, 10, 4, 8],
                    [2, 0, 10, 0],
                    [2, 7, 10, 8],
                    [4, 5, 0],
                    [4, 3, 7],
                    [4, 14, 7],
                    [4, 15, 7],
                    [59, 0],
                    [70, 3, 0]
                ],
                xa_append_fast(
                    case al_truthy(SaP) of
                        true -> xa_be_x64_pthread_sa_unlink_ir();
                        false -> nil
                    end,
                    [
                        [2, 6, 3, 70032],
                        [16, 11, "rt_has_fsgsbase"],
                        [10, 11, 0],
                        [5, "e", ".Lrt_thr_end_prctl"],
                        [178, 6],
                        [7, ".Lrt_thr_end_gs"],
                        [0, ".Lrt_thr_end_prctl"],
                        [4, 0, 158],
                        [4, 7, 4097],
                        [53],
                        [0, ".Lrt_thr_end_gs"],
                        [11, 4, 24],
                        [19, 15],
                        [19, 14],
                        [19, 13],
                        [19, 12],
                        [19, 5],
                        [19, 3],
                        [163, 0, 0],
                        [21]
                    ]
                )
            )
        )
    ).

%% Emit Linux tc-r15 pthread start trampoline (`rt_thr_pthread_start(void *desc)`): pins r15=tc with zero %gs,
%% rdgsbase, wrgsbase, or arch_prctl touches and never scrubs r15=7.
xa_be_x64_emit_pthread_start_tramp_r15(SaP) ->
    xa_append_fast(
        [
            [0, "rt_thr_pthread_start"],
            [18, 3],
            [18, 5],
            [18, 12],
            [18, 13],
            [18, 14],
            [18, 15],
            [12, 4, 24],
            [3, 4, 8, 7],
            [2, 15, 7, 16],
            [3, 15, 0, 15],
            [2, 0, 7, 24],
            [3, 15, 70032, 0],
            [70, 12, 16],
            [70, 13, 24],
            [70, 0, 504],
            [10, 0, 0],
            [5, "ne", ".Lrt_thr_start_slok"],
            [1, 0, 4],
            [12, 0, 262144],
            [71, 504, 0],
            [0, ".Lrt_thr_start_slok"]
        ],
        xa_append_fast(
            case al_truthy(SaP) of
                true -> al_cons([1, 3, 15], xa_be_x64_pthread_sa_link_ir());
                false -> nil
            end,
            xa_append_fast(
                [[2, 10, 4, 8], [2, 0, 10, 0], [2, 7, 10, 8], [4, 5, 0], [4, 3, 7], [4, 14, 7], [59, 0]],
                xa_append_fast(
                    case al_truthy(SaP) of
                        true -> al_cons([1, 3, 15], xa_be_x64_pthread_sa_unlink_ir());
                        false -> nil
                    end,
                    [[11, 4, 24], [19, 15], [19, 14], [19, 13], [19, 12], [19, 5], [19, 3], [163, 0, 0], [21]]
                )
            )
        )
    ).

%% Emit tc-r15 internal `rt_lib_run_init_on_tc(rdi=tc) -> 0/-1` (shared by POSIX tc-r15 and Win64).
xa_be_x64_emit_tc_r15_run_init() ->
    [
        [0, "rt_lib_run_init_on_tc"],
        [18, 3],
        [18, 5],
        [18, 12],
        [18, 13],
        [18, 14],
        [18, 15],
        [12, 4, 8],
        [1, 5, 4],
        [1, 15, 7],
        [70, 12, 70016],
        [70, 13, 70024],
        [4, 3, 7],
        [4, 14, 7],
        [1, 10, 4],
        [4, 11, 0],
        [3, 4, 0, 11],
        [20, 0],
        [12, 4, 24],
        [3, 5, -16, 10],
        [71, 344, 5],
        [71, 352, 4],
        [15, 11, ".Lrt_init_catch"],
        [71, 360, 11],
        [150, 320, 3],
        [9, "rt_lib_init_globals_on_tc"],
        [71, 70016, 12],
        [71, 70024, 13],
        [2, 10, 5, -16],
        [1, 4, 10],
        [4, 0, 0],
        [7, ".Lrt_init_done"],
        [0, ".Lrt_init_catch"],
        [4, 3, 7],
        [4, 14, 7],
        [1, 7, 0],
        [9, "rt_ffi_set_last_err_val"],
        [4, 7, 0],
        [9, "rt_ffi_cleanup_unwind"],
        [71, 70016, 12],
        [71, 70024, 13],
        [2, 10, 5, -16],
        [1, 4, 10],
        [4, 0, -1],
        [0, ".Lrt_init_done"],
        [11, 4, 8],
        [19, 15],
        [19, 14],
        [19, 13],
        [19, 12],
        [19, 5],
        [19, 3],
        [21]
    ].

%% Emit POSIX tc-r15 internal `rt_lib_enter` (inline rt_lib_init_state==1 -> pthread_getspecific fast path,
%% tail-jumping to rt_lib_attach_tc_slow on miss; zero %gs/FSGSBASE/arch_prctl) and `rt_lib_run_init_on_tc`.
xa_be_x64_emit_posix_r15_lib_helpers() ->
    xa_append_fast(
        [
            [0, "rt_lib_enter"],
            [12, 4, 8],
            [16, 0, "rt_lib_init_state"],
            [10, 0, 1],
            [5, "ne", ".Lrt_lib_enter_slow"],
            [16, 7, "rt_lib_tc_key"],
            [9, "pthread_getspecific"],
            [28, 0, 0],
            [5, "e", ".Lrt_lib_enter_slow"],
            [11, 4, 8],
            [21],
            [0, ".Lrt_lib_enter_slow"],
            [11, 4, 8],
            [7, "rt_lib_attach_tc_slow"]
        ],
        xa_be_x64_emit_tc_r15_run_init()
    ).

%% Emit Win64 COFF internal `rt_lib_enter` (inline rt_lib_init_state==1 -> TlsGetValue(rcx) with 32B shadow space
%% + 8B alignment, tail-jumping to rt_lib_attach_tc_slow on miss; called inside GetLastError/SetLastError) and
%% `rt_lib_run_init_on_tc`.
xa_be_x64_emit_win64_lib_helpers() ->
    xa_append_fast(
        [
            [0, "rt_lib_enter"],
            [12, 4, 40],
            [16, 0, "rt_lib_init_state"],
            [10, 0, 1],
            [5, "ne", ".Lrt_lib_enter_slow"],
            [16, 1, "rt_lib_tc_key"],
            [9, "TlsGetValue"],
            [28, 0, 0],
            [5, "e", ".Lrt_lib_enter_slow"],
            [11, 4, 40],
            [21],
            [0, ".Lrt_lib_enter_slow"],
            [11, 4, 40],
            [7, "rt_lib_attach_tc_slow"]
        ],
        xa_be_x64_emit_tc_r15_run_init()
    ).

%% Emit SysV standalone `rt_lib_enter` stub: checks the main-thread stack anchor (`rt_sa_main_tc`/`rt_sa_main_sp_hi`)
%% lock-free and falls back to live spawned threads in `rt_sa_thr_head` under `rt_sa_thr_lock`, returning `old_gs` in
%% `rdx` and installing `gs: = tc` when needed (failing closed with 0 on foreign pthreads and before `main`).
xa_be_x64_standalone_cb_enter_sysv_ir() ->
    [
        [0, "rt_lib_enter"],
        [16, 0, "rt_sa_main_tc"],
        [10, 0, 0],
        [5, "e", ".Lrt_sa_enter_fail"],
        [16, 1, "rt_sa_main_sp_hi"],
        [22, 4, 1],
        [5, "ae", ".Lrt_sa_enter_thr"],
        [2, 1, 0, 504],
        [12, 1, 65536],
        [5, "b", ".Lrt_sa_enter_ok"],
        [22, 4, 1],
        [5, "ae", ".Lrt_sa_enter_ok"],
        [0, ".Lrt_sa_enter_thr"],
        [16, 0, "rt_sa_thr_head"],
        [28, 0, 0],
        [5, "e", ".Lrt_sa_enter_fail"],
        [15, 11, "rt_sa_thr_lock"],
        [0, ".Lrt_sa_enter_lk"],
        [4, 1, 1],
        [73, 11, 0, 1],
        [28, 1, 1],
        [5, "e", ".Lrt_sa_enter_scan"],
        [75],
        [7, ".Lrt_sa_enter_lk"],
        [0, ".Lrt_sa_enter_scan"],
        [16, 0, "rt_sa_thr_head"],
        [0, ".Lrt_sa_enter_lp"],
        [28, 0, 0],
        [5, "e", ".Lrt_sa_enter_unlk_fail"],
        [2, 1, 0, 70088],
        [22, 4, 1],
        [5, "ae", ".Lrt_sa_enter_nxt"],
        [2, 1, 0, 504],
        [12, 1, 65536],
        [5, "b", ".Lrt_sa_enter_found"],
        [22, 4, 1],
        [5, "ae", ".Lrt_sa_enter_found"],
        [0, ".Lrt_sa_enter_nxt"],
        [2, 0, 0, 70096],
        [7, ".Lrt_sa_enter_lp"],
        [0, ".Lrt_sa_enter_found"],
        [142, 11, 0, 0],
        [0, ".Lrt_sa_enter_ok"],
        [16, 11, "rt_has_fsgsbase"],
        [10, 11, 0],
        [5, "e", ".Lrt_sa_enter_prctl"],
        [177, 2],
        [22, 2, 0],
        [5, "e", ".Lrt_sa_enter_ret"],
        [178, 0],
        [0, ".Lrt_sa_enter_ret"],
        [21],
        [0, ".Lrt_sa_enter_prctl"],
        [1, 8, 0],
        [12, 4, 16],
        [4, 0, 158],
        [4, 7, 4100],
        [1, 6, 4],
        [53],
        [2, 2, 4, 0],
        [22, 2, 8],
        [5, "e", ".Lrt_sa_enter_prdone"],
        [4, 0, 158],
        [4, 7, 4097],
        [1, 6, 8],
        [53],
        [2, 2, 4, 0],
        [0, ".Lrt_sa_enter_prdone"],
        [1, 0, 8],
        [11, 4, 16],
        [21],
        [0, ".Lrt_sa_enter_unlk_fail"],
        [142, 11, 0, 0],
        [0, ".Lrt_sa_enter_fail"],
        [163, 0, 0],
        [163, 2, 2],
        [21]
    ].

%% Emit tc-r15/Win64 standalone `rt_lib_enter` stub checking the registered main-thread stack range lock-free.
xa_be_x64_standalone_cb_enter_tcr15_ir() ->
    [
        [0, "rt_lib_enter"],
        [16, 0, "rt_sa_main_tc"],
        [10, 0, 0],
        [5, "e", ".Lrt_sa_enter_fail"],
        [16, 1, "rt_sa_main_sp_hi"],
        [22, 4, 1],
        [5, "ae", ".Lrt_sa_enter_fail"],
        [2, 1, 0, 504],
        [12, 1, 65536],
        [5, "b", ".Lrt_sa_enter_ok"],
        [22, 4, 1],
        [5, "b", ".Lrt_sa_enter_fail"],
        [0, ".Lrt_sa_enter_ok"],
        [21],
        [0, ".Lrt_sa_enter_fail"],
        [4, 0, 0],
        [21]
    ].

%% Return the x86-64 IR instructions that store the main TC (`r15` under tc-r15/Win64, else `gs:[0]`) and main rsp.
xa_be_x64_sa_anchor_ins(TcR15P) ->
    case al_truthy(TcR15P) of
        true -> [[17, "rt_sa_main_tc", 15], [17, "rt_sa_main_sp_hi", 4]];
        false -> [[70, 0, 0], [17, "rt_sa_main_tc", 0], [17, "rt_sa_main_sp_hi", 4]]
    end.

%% Emit C-ABI main(argc, argv) wrapper for x86-64-linux --out-obj standalone (non---lib) executables.
xa_be_x64_emit_x64_c_main(EntryFnLbl, NurseryBytes) ->
    A0 = [
        [0, "main"],
        [18, 3],
        [18, 5],
        [18, 12],
        [18, 13],
        [18, 14],
        [18, 15],
        [12, 4, 40],
        [3, 4, 0, 7],
        [3, 4, 8, 6],
        [9, "rt_pal_init_fsgsbase"],
        [4, 7, 131072],
        [9, "rt_pal_mmap_anon_raw"],
        [10, 0, 0],
        [5, "le", ".Lx64_cmain_fail"],
        [3, 4, 24, 0],
        [3, 0, 0, 0],
        [16, 11, "rt_has_fsgsbase"],
        [10, 11, 0],
        [5, "e", ".Lx64_cmain_prctl"],
        [177, 2],
        [3, 4, 16, 2],
        [178, 0],
        [7, ".Lx64_cmain_gs_ok"],
        [0, ".Lx64_cmain_prctl"],
        [4, 0, 158],
        [4, 7, 4100],
        [1, 6, 4],
        [11, 6, 16],
        [53],
        [4, 0, 158],
        [4, 7, 4097],
        [2, 6, 4, 24],
        [53],
        [0, ".Lx64_cmain_gs_ok"],
        [2, 2, 4, 16],
        [71, 70032, 2],
        [1, 0, 4],
        [12, 0, 6291456],
        [71, 504, 0],
        [2, 7, 4, 0],
        [2, 6, 4, 8],
        [4, 2, NurseryBytes],
        [9, "rt_init_main_tc"],
        [70, 12, 70016],
        [70, 13, 70024],
        [4, 3, 7],
        [4, 14, 7],
        [4, 15, 7],
        [20, 0],
        [1, 5, 4],
        [20, 0],
        [9, "xa_init_program"]
    ],
    A1 = case (is_list(EntryFnLbl) andalso (al_len(EntryFnLbl) > 0)) of
        true -> xa_append_fast(A0, [[9, "rt_freeze_const_globals"], [9, EntryFnLbl]]);
        false -> xa_append_fast(A0, [[163, 0, 0]])
    end,
    A2 = [
        [1, 11, 0],
        [31, 11, 7],
        [10, 11, 0],
        [5, "ne", ".Lx64_cmain_zret"],
        [36, 0, 3],
        [7, ".Lx64_cmain_ret"],
        [0, ".Lx64_cmain_zret"],
        [163, 0, 0],
        [0, ".Lx64_cmain_ret"],
        [1, 3, 0],
        [11, 4, 16],
        [2, 6, 4, 16],
        [16, 11, "rt_has_fsgsbase"],
        [10, 11, 0],
        [5, "e", ".Lx64_cmain_rs_prctl"],
        [178, 6],
        [7, ".Lx64_cmain_done"],
        [0, ".Lx64_cmain_rs_prctl"],
        [4, 0, 158],
        [4, 7, 4097],
        [53],
        [0, ".Lx64_cmain_done"],
        [1, 0, 3],
        [11, 4, 40],
        [19, 15],
        [19, 14],
        [19, 13],
        [19, 12],
        [19, 5],
        [19, 3],
        [21],
        [0, ".Lx64_cmain_fail"],
        [4, 0, 1],
        [11, 4, 40],
        [19, 15],
        [19, 14],
        [19, 13],
        [19, 12],
        [19, 5],
        [19, 3],
        [21]
    ],
    xa_append_fast(A1, A2).

%% Compile one AIR-L function to x86-64 IR with explicit RA target, target descriptor td, nogc set, and no-heap-regs context.
xa_be_x64_compile_fn_td_nhr(Fn, FnLblMap, DataMap, Cmod, FastRaP, CheckP, RaTgt, Td, NogcFns, NhrCtx) ->
    WideSite = xa_be_x64_wide_abi_site(Fn),
    case (WideSite =:= nil orelse WideSite =:= []) of
        true ->
            xa_be_x64_compile_fn_ra_sv_td_nhr(
                Fn,
                FnLblMap,
                DataMap,
                Cmod,
                FastRaP,
                CheckP,
                RaTgt,
                nil,
                Td,
                NogcFns,
                NhrCtx
            );
        false -> xa_air_err(("x64 SIMD: 256-bit vector crosses a function boundary as " ++ (WideSite ++ (" in " ++ al_str(xa_air_fn_name(Fn))))))
    end.

%% Compile one AIR-L function to x86-64 IR with explicit RA target and target descriptor td.
xa_be_x64_compile_fn_td_nogc(Fn, FnLblMap, DataMap, Cmod, FastRaP, CheckP, RaTgt, Td, NogcFns) ->
    xa_be_x64_compile_fn_td_nhr(Fn, FnLblMap, DataMap, Cmod, FastRaP, CheckP, RaTgt, Td, NogcFns, local).

%% Compile one AIR-L function to x86-64 IR with explicit RA target and target descriptor td.
xa_be_x64_compile_fn_td(Fn, FnLblMap, DataMap, Cmod, FastRaP, CheckP, RaTgt, Td) ->
    xa_be_x64_compile_fn_td_nogc(Fn, FnLblMap, DataMap, Cmod, FastRaP, CheckP, RaTgt, Td, nil).

%% Extract FFI type string from a parameter entry (supporting (name . ty), (name ty), or bare ty).
xa_be_x64_param_fty(P) ->
    case (not (is_list(P) andalso P =/= [])) of
        true -> al_str(P);
        false -> case al_pairp(al_cdr(P)) of
            true -> al_str(al_car(al_cdr(P)));
            false -> al_str(al_cdr(P))
        end
    end.

%% Emit SysV FFI v2 argument marshaling (0..16 params: GPR 0..5 at [r10+gi*8], FPR 0..7 at [r10+48+fi*8],
%% stack at [r10+208+so]), inlining the 61-bit/60-bit fixnum fast path for i64/int/u64/c-ptr arguments.
xa_be_x64_tramp_marshal_args_sysv(Params, Idx, Gi, Fi, So, OuterOff, CSym, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            GcOff = al_wrap((-16 - al_wrap((Idx * 8)))),
            IsFp = ((Fty =:= "f64") orelse (Fty =:= "f32")),
            InStack = case al_truthy(IsFp) of
                true -> (Fi >= 8);
                false -> (Gi >= 6)
            end,
            SrcOff = case al_truthy(InStack) of
                true -> al_wrap((208 + So));
                false -> case al_truthy(IsFp) of
                    true -> al_wrap((48 + al_wrap((Fi * 8))));
                    false -> al_wrap((Gi * 8))
                end
            end,
            Ngi = case (al_truthy(IsFp) orelse al_truthy(InStack)) of
                true -> Gi;
                false -> al_wrap((Gi + 1))
            end,
            Nfi = case ((not al_truthy(IsFp)) orelse al_truthy(InStack)) of
                true -> Fi;
                false -> al_wrap((Fi + 1))
            end,
            Nso = case al_truthy(InStack) of
                true -> al_wrap((So + 8));
                false -> So
            end,
            A0 = al_cons([2, 10, 5, OuterOff], Acc),
            case ((Fty =:= "i64") orelse (Fty =:= "int")) of
                true -> LDn = (".Ltramp_ai64_" ++ (CSym ++ ("_" ++ al_str(Idx)))),
                _Th1 = A0,
                _Th2 = al_cons([2, 7, 10, SrcOff], _Th1),
                _Th3 = al_cons([1, 0, 7], _Th2),
                _Th4 = al_cons([34, 0, 3], _Th3),
                _Th5 = al_cons([1, 11, 0], _Th4),
                _Th6 = al_cons([36, 11, 3], _Th5),
                _Th7 = al_cons([22, 7, 11], _Th6),
                _Th8 = al_cons([5, "e", LDn], _Th7),
                _Th9 = al_cons([9, "rt_ffi_i64_to_val"], _Th8),
                _Th10 = al_cons([0, LDn], _Th9),
                _Th11 = al_cons([3, 5, GcOff, 0], _Th10),
                xa_be_x64_tramp_marshal_args_sysv(
                    al_cdr(Params),
                    al_wrap((Idx + 1)),
                    Ngi,
                    Nfi,
                    Nso,
                    OuterOff,
                    CSym,
                    _Th11
                );
                false -> case ((Fty =:= "u64") orelse (Fty =:= "c-ptr")) of
                    true -> LDn_1 = (".Ltramp_au64_" ++ (CSym ++ ("_" ++ al_str(Idx)))),
                    _Th1_1 = A0,
                    _Th2_1 = al_cons([2, 7, 10, SrcOff], _Th1_1),
                    _Th3_1 = al_cons([1, 11, 7], _Th2_1),
                    _Th4_1 = al_cons([35, 11, 60], _Th3_1),
                    _Th5_1 = al_cons([1, 0, 7], _Th4_1),
                    _Th6_1 = al_cons([34, 0, 3], _Th5_1),
                    _Th7_1 = al_cons([28, 11, 11], _Th6_1),
                    _Th8_1 = al_cons([5, "e", LDn_1], _Th7_1),
                    _Th9_1 = al_cons([9, "rt_ffi_u64_to_val"], _Th8_1),
                    _Th10_1 = al_cons([0, LDn_1], _Th9_1),
                    _Th11_1 = al_cons([3, 5, GcOff, 0], _Th10_1),
                    xa_be_x64_tramp_marshal_args_sysv(
                        al_cdr(Params),
                        al_wrap((Idx + 1)),
                        Ngi,
                        Nfi,
                        Nso,
                        OuterOff,
                        CSym,
                        _Th11_1
                    );
                    false -> case (Fty =:= "i32") of
                        true -> _Th1_2 = A0,
                        _Th2_2 = al_cons([2, 0, 10, SrcOff], _Th1_2),
                        _Th3_2 = al_cons([145, 32, 0, 0], _Th2_2),
                        _Th4_2 = al_cons([34, 0, 3], _Th3_2),
                        _Th5_2 = al_cons([3, 5, GcOff, 0], _Th4_2),
                        xa_be_x64_tramp_marshal_args_sysv(
                            al_cdr(Params),
                            al_wrap((Idx + 1)),
                            Ngi,
                            Nfi,
                            Nso,
                            OuterOff,
                            CSym,
                            _Th5_2
                        );
                        false -> case (Fty =:= "u32") of
                            true -> _Th1_3 = A0,
                            _Th2_3 = al_cons([2, 0, 10, SrcOff], _Th1_3),
                            _Th3_3 = al_cons([56, 0, 0], _Th2_3),
                            _Th4_3 = al_cons([34, 0, 3], _Th3_3),
                            _Th5_3 = al_cons([3, 5, GcOff, 0], _Th4_3),
                            xa_be_x64_tramp_marshal_args_sysv(
                                al_cdr(Params),
                                al_wrap((Idx + 1)),
                                Ngi,
                                Nfi,
                                Nso,
                                OuterOff,
                                CSym,
                                _Th5_3
                            );
                            false -> case (Fty =:= "bool") of
                                true -> _Th1_4 = A0,
                                _Th2_4 = al_cons([38, 0, 10, SrcOff], _Th1_4),
                                _Th3_4 = al_cons([141, 0], _Th2_4),
                                _Th4_4 = al_cons([10, 0, 0], _Th3_4),
                                _Th5_4 = al_cons([4, 11, 7], _Th4_4),
                                _Th6_2 = al_cons([16, 10, "rt_val_t"], _Th5_4),
                                _Th7_2 = al_cons([76, "ne", 11, 10], _Th6_2),
                                _Th8_2 = al_cons([3, 5, GcOff, 11], _Th7_2),
                                xa_be_x64_tramp_marshal_args_sysv(
                                    al_cdr(Params),
                                    al_wrap((Idx + 1)),
                                    Ngi,
                                    Nfi,
                                    Nso,
                                    OuterOff,
                                    CSym,
                                    _Th8_2
                                );
                                false -> case (Fty =:= "f64") of
                                    true -> _Th1_5 = A0,
                                    _Th2_5 = al_cons([95, 0, 10, SrcOff], _Th1_5),
                                    _Th3_5 = al_cons([9, "rt_ffi_box_f64"], _Th2_5),
                                    _Th4_5 = al_cons([3, 5, GcOff, 0], _Th3_5),
                                    xa_be_x64_tramp_marshal_args_sysv(
                                        al_cdr(Params),
                                        al_wrap((Idx + 1)),
                                        Ngi,
                                        Nfi,
                                        Nso,
                                        OuterOff,
                                        CSym,
                                        _Th4_5
                                    );
                                    false -> case (Fty =:= "f32") of
                                        true -> _Th1_6 = A0,
                                        _Th2_6 = al_cons([114, 0, 10, SrcOff], _Th1_6),
                                        _Th3_6 = al_cons([116, 0, 0], _Th2_6),
                                        _Th4_6 = al_cons([9, "rt_ffi_box_f64"], _Th3_6),
                                        _Th5_5 = al_cons([3, 5, GcOff, 0], _Th4_6),
                                        xa_be_x64_tramp_marshal_args_sysv(
                                            al_cdr(Params),
                                            al_wrap((Idx + 1)),
                                            Ngi,
                                            Nfi,
                                            Nso,
                                            OuterOff,
                                            CSym,
                                            _Th5_5
                                        );
                                        false -> case (Fty =:= "c-str") of
                                            true -> _Th1_7 = A0,
                                            _Th2_7 = al_cons([2, 7, 10, SrcOff], _Th1_7),
                                            _Th3_7 = al_cons([9, "rt_ffi_cstr_to_val"], _Th2_7),
                                            _Th4_7 = al_cons([3, 5, GcOff, 0], _Th3_7),
                                            xa_be_x64_tramp_marshal_args_sysv(
                                                al_cdr(Params),
                                                al_wrap((Idx + 1)),
                                                Ngi,
                                                Nfi,
                                                Nso,
                                                OuterOff,
                                                CSym,
                                                _Th4_7
                                            );
                                            false -> case ((Fty =:= "c-bytes") orelse (Fty =:= "c-mut-bytes")) of
                                                true -> LenInStk = (Ngi >= 6),
                                                LenOff = case al_truthy(LenInStk) of
                                                    true -> al_wrap((208 + Nso));
                                                    false -> al_wrap((Ngi * 8))
                                                end,
                                                Ngi2 = case al_truthy(LenInStk) of
                                                    true -> Ngi;
                                                    false -> al_wrap((Ngi + 1))
                                                end,
                                                Nso2 = case al_truthy(LenInStk) of
                                                    true -> al_wrap((Nso + 8));
                                                    false -> Nso
                                                end,
                                                RtFn = case (Fty =:= "c-mut-bytes") of
                                                    true -> "rt_ffi_cmutbytes_to_val";
                                                    false -> "rt_ffi_cbytes_to_val"
                                                end,
                                                _Th1_8 = A0,
                                                _Th2_8 = al_cons([2, 7, 10, SrcOff], _Th1_8),
                                                _Th3_8 = al_cons([2, 6, 10, LenOff], _Th2_8),
                                                _Th4_8 = al_cons([9, RtFn], _Th3_8),
                                                _Th5_6 = al_cons([3, 5, GcOff, 0], _Th4_8),
                                                xa_be_x64_tramp_marshal_args_sysv(
                                                    al_cdr(Params),
                                                    al_wrap((Idx + 1)),
                                                    Ngi2,
                                                    Nfi,
                                                    Nso2,
                                                    OuterOff,
                                                    CSym,
                                                    _Th5_6
                                                );
                                                false -> error(("xa-be-x64-emit-export-c-tramp: unsupported FFI param type: " ++ Fty))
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

%% Compute Win64 trampoline saved-arg / stack-arg offset from outer_c_rsp for positional slot `slot`.
% local
xa_be_x64_win64_slot_off(Slot, IsFp) ->
    case (Slot < 4) of
        true ->
            al_wrap((case al_truthy(IsFp) of
    true -> 224;
    false -> 192
end + al_wrap((Slot * 8))));
        false -> al_wrap((368 + al_wrap((al_wrap((Slot - 4)) * 8))))
    end.

%% Emit Win64 FFI v2 argument marshaling tracking positional `slot` separately from GC slot `idx` (`c-bytes` uses 2 slots).
% local
xa_be_x64_tramp_marshal_args_win64_at(Params, Idx, Slot, OuterOff, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            GcOff = al_wrap((-16 - al_wrap((Idx * 8)))),
            IsFp = ((Fty =:= "f64") orelse (Fty =:= "f32")),
            SrcOff = xa_be_x64_win64_slot_off(Slot, IsFp),
            A0 = al_cons([2, 10, 5, OuterOff], Acc),
            case ((Fty =:= "i64") orelse (Fty =:= "int")) of
                true -> _Th1 = A0,
                _Th2 = al_cons([2, 7, 10, SrcOff], _Th1),
                _Th3 = al_cons([9, "rt_ffi_i64_to_val"], _Th2),
                _Th4 = al_cons([3, 5, GcOff, 0], _Th3),
                xa_be_x64_tramp_marshal_args_win64_at(
                    al_cdr(Params),
                    al_wrap((Idx + 1)),
                    al_wrap((Slot + 1)),
                    OuterOff,
                    _Th4
                );
                false -> case ((Fty =:= "u64") orelse (Fty =:= "c-ptr")) of
                    true -> _Th1_1 = A0,
                    _Th2_1 = al_cons([2, 7, 10, SrcOff], _Th1_1),
                    _Th3_1 = al_cons([9, "rt_ffi_u64_to_val"], _Th2_1),
                    _Th4_1 = al_cons([3, 5, GcOff, 0], _Th3_1),
                    xa_be_x64_tramp_marshal_args_win64_at(
                        al_cdr(Params),
                        al_wrap((Idx + 1)),
                        al_wrap((Slot + 1)),
                        OuterOff,
                        _Th4_1
                    );
                    false -> case (Fty =:= "i32") of
                        true -> _Th1_2 = A0,
                        _Th2_2 = al_cons([2, 0, 10, SrcOff], _Th1_2),
                        _Th3_2 = al_cons([145, 32, 0, 0], _Th2_2),
                        _Th4_2 = al_cons([34, 0, 3], _Th3_2),
                        _Th5 = al_cons([3, 5, GcOff, 0], _Th4_2),
                        xa_be_x64_tramp_marshal_args_win64_at(
                            al_cdr(Params),
                            al_wrap((Idx + 1)),
                            al_wrap((Slot + 1)),
                            OuterOff,
                            _Th5
                        );
                        false -> case (Fty =:= "u32") of
                            true -> _Th1_3 = A0,
                            _Th2_3 = al_cons([2, 0, 10, SrcOff], _Th1_3),
                            _Th3_3 = al_cons([56, 0, 0], _Th2_3),
                            _Th4_3 = al_cons([34, 0, 3], _Th3_3),
                            _Th5_1 = al_cons([3, 5, GcOff, 0], _Th4_3),
                            xa_be_x64_tramp_marshal_args_win64_at(
                                al_cdr(Params),
                                al_wrap((Idx + 1)),
                                al_wrap((Slot + 1)),
                                OuterOff,
                                _Th5_1
                            );
                            false -> case (Fty =:= "bool") of
                                true -> _Th1_4 = A0,
                                _Th2_4 = al_cons([38, 0, 10, SrcOff], _Th1_4),
                                _Th3_4 = al_cons([141, 0], _Th2_4),
                                _Th4_4 = al_cons([10, 0, 0], _Th3_4),
                                _Th5_2 = al_cons([4, 11, 7], _Th4_4),
                                _Th6 = al_cons([16, 10, "rt_val_t"], _Th5_2),
                                _Th7 = al_cons([76, "ne", 11, 10], _Th6),
                                _Th8 = al_cons([3, 5, GcOff, 11], _Th7),
                                xa_be_x64_tramp_marshal_args_win64_at(
                                    al_cdr(Params),
                                    al_wrap((Idx + 1)),
                                    al_wrap((Slot + 1)),
                                    OuterOff,
                                    _Th8
                                );
                                false -> case (Fty =:= "f64") of
                                    true -> _Th1_5 = A0,
                                    _Th2_5 = al_cons([95, 0, 10, SrcOff], _Th1_5),
                                    _Th3_5 = al_cons([9, "rt_ffi_box_f64"], _Th2_5),
                                    _Th4_5 = al_cons([3, 5, GcOff, 0], _Th3_5),
                                    xa_be_x64_tramp_marshal_args_win64_at(
                                        al_cdr(Params),
                                        al_wrap((Idx + 1)),
                                        al_wrap((Slot + 1)),
                                        OuterOff,
                                        _Th4_5
                                    );
                                    false -> case (Fty =:= "f32") of
                                        true -> _Th1_6 = A0,
                                        _Th2_6 = al_cons([114, 0, 10, SrcOff], _Th1_6),
                                        _Th3_6 = al_cons([116, 0, 0], _Th2_6),
                                        _Th4_6 = al_cons([9, "rt_ffi_box_f64"], _Th3_6),
                                        _Th5_3 = al_cons([3, 5, GcOff, 0], _Th4_6),
                                        xa_be_x64_tramp_marshal_args_win64_at(
                                            al_cdr(Params),
                                            al_wrap((Idx + 1)),
                                            al_wrap((Slot + 1)),
                                            OuterOff,
                                            _Th5_3
                                        );
                                        false -> case (Fty =:= "c-str") of
                                            true -> _Th1_7 = A0,
                                            _Th2_7 = al_cons([2, 7, 10, SrcOff], _Th1_7),
                                            _Th3_7 = al_cons([9, "rt_ffi_cstr_to_val"], _Th2_7),
                                            _Th4_7 = al_cons([3, 5, GcOff, 0], _Th3_7),
                                            xa_be_x64_tramp_marshal_args_win64_at(
                                                al_cdr(Params),
                                                al_wrap((Idx + 1)),
                                                al_wrap((Slot + 1)),
                                                OuterOff,
                                                _Th4_7
                                            );
                                            false -> case ((Fty =:= "c-bytes") orelse (Fty =:= "c-mut-bytes")) of
                                                true -> LenOff = xa_be_x64_win64_slot_off(al_wrap((Slot + 1)), nil),
                                                RtFn = case (Fty =:= "c-mut-bytes") of
                                                    true -> "rt_ffi_cmutbytes_to_val";
                                                    false -> "rt_ffi_cbytes_to_val"
                                                end,
                                                _Th1_8 = A0,
                                                _Th2_8 = al_cons([2, 7, 10, SrcOff], _Th1_8),
                                                _Th3_8 = al_cons([2, 6, 10, LenOff], _Th2_8),
                                                _Th4_8 = al_cons([9, RtFn], _Th3_8),
                                                _Th5_4 = al_cons([3, 5, GcOff, 0], _Th4_8),
                                                xa_be_x64_tramp_marshal_args_win64_at(
                                                    al_cdr(Params),
                                                    al_wrap((Idx + 1)),
                                                    al_wrap((Slot + 2)),
                                                    OuterOff,
                                                    _Th5_4
                                                );
                                                false -> error(("xa-be-x64-emit-export-c-tramp-win64: unsupported FFI param type: " ++ Fty))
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

%% Emit Win64 FFI v2 argument marshaling (0..16 params: slots 0..3 from [r10+192/224+slot*8], 4..15 from [r10+368+(slot-4)*8]).
xa_be_x64_tramp_marshal_args_win64(Params, Idx, OuterOff, Acc) ->
    xa_be_x64_tramp_marshal_args_win64_at(Params, Idx, Idx, OuterOff, Acc).

%% Emit Win64 return-value unmarshaling from GC slot [rbp - 16] into [outer_c_rsp + 192].
xa_be_x64_tramp_unmarshal_ret_off(RetTy, OuterOff, DstOff, Acc) ->
    case (RetTy =:= "void") of
        true -> Acc;
        false -> case ((RetTy =:= "i64") orelse (RetTy =:= "int")) of
            true -> _Th1 = Acc,
            _Th2 = al_cons([2, 7, 5, -16], _Th1),
            _Th3 = al_cons([9, "rt_ffi_val_to_i64"], _Th2),
            _Th4 = al_cons([2, 10, 5, OuterOff], _Th3),
            al_cons([3, 10, DstOff, 0], _Th4);
            false -> case ((RetTy =:= "u64") orelse (RetTy =:= "c-ptr")) of
                true -> _Th1_1 = Acc,
                _Th2_1 = al_cons([2, 7, 5, -16], _Th1_1),
                _Th3_1 = al_cons([9, "rt_ffi_val_to_u64"], _Th2_1),
                _Th4_1 = al_cons([2, 10, 5, OuterOff], _Th3_1),
                al_cons([3, 10, DstOff, 0], _Th4_1);
                false -> case (RetTy =:= "i32") of
                    true -> _Th1_2 = Acc,
                    _Th2_2 = al_cons([2, 7, 5, -16], _Th1_2),
                    _Th3_2 = al_cons([9, "rt_ffi_val_to_i32"], _Th2_2),
                    _Th4_2 = al_cons([2, 10, 5, OuterOff], _Th3_2),
                    al_cons([3, 10, DstOff, 0], _Th4_2);
                    false -> case (RetTy =:= "u32") of
                        true -> _Th1_3 = Acc,
                        _Th2_3 = al_cons([2, 7, 5, -16], _Th1_3),
                        _Th3_3 = al_cons([9, "rt_ffi_val_to_u32"], _Th2_3),
                        _Th4_3 = al_cons([2, 10, 5, OuterOff], _Th3_3),
                        al_cons([3, 10, DstOff, 0], _Th4_3);
                        false -> case (RetTy =:= "bool") of
                            true -> _Th1_4 = Acc,
                            _Th2_4 = al_cons([2, 11, 5, -16], _Th1_4),
                            _Th3_4 = al_cons([10, 11, 7], _Th2_4),
                            _Th4_4 = al_cons([140, "ne", 0], _Th3_4),
                            _Th5 = al_cons([141, 0], _Th4_4),
                            _Th6 = al_cons([2, 10, 5, OuterOff], _Th5),
                            al_cons([3, 10, DstOff, 0], _Th6);
                            false -> case (RetTy =:= "f64") of
                                true -> _Th1_5 = Acc,
                                _Th2_5 = al_cons([2, 7, 5, -16], _Th1_5),
                                _Th3_5 = al_cons([9, "rt_ffi_val_to_f64"], _Th2_5),
                                _Th4_5 = al_cons([2, 10, 5, OuterOff], _Th3_5),
                                al_cons([96, 10, DstOff, 0], _Th4_5);
                                false -> case (RetTy =:= "f32") of
                                    true -> _Th1_6 = Acc,
                                    _Th2_6 = al_cons([2, 7, 5, -16], _Th1_6),
                                    _Th3_6 = al_cons([9, "rt_ffi_val_to_f64"], _Th2_6),
                                    _Th4_6 = al_cons([117, 0, 0], _Th3_6),
                                    _Th5_1 = al_cons([2, 10, 5, OuterOff], _Th4_6),
                                    al_cons([115, 10, DstOff, 0], _Th5_1);
                                    false -> error(("xa-be-x64-emit-export-c-tramp: unsupported FFI return type: " ++ RetTy))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Emit Win64 movdqu saves for xmm6..xmm15 into [rsp + 32..176] onto reversed accumulator.
xa_be_x64_win64_save_xmms(K, Acc) ->
    case (K > 15) of
        true -> Acc;
        false ->
            xa_be_x64_win64_save_xmms(
                al_wrap((K + 1)),
                al_cons([151, 4, al_wrap((32 + al_wrap((al_wrap((K - 6)) * 16)))), K], Acc)
            )
    end.

%% Emit Win64 movdqu restores for xmm6..xmm15 from [rsp + 32..176] onto reversed accumulator.
xa_be_x64_win64_restore_xmms(K, Acc) ->
    case (K > 15) of
        true -> Acc;
        false ->
            xa_be_x64_win64_restore_xmms(
                al_wrap((K + 1)),
                al_cons([81, K, 4, al_wrap((32 + al_wrap((al_wrap((K - 6)) * 16))))], Acc)
            )
    end.

%% Emit the C-ABI error return sentinel into rax (plus xmm0=0 for f32/f64); on-err=0 keeps xor eax, eax byte-identical.
xa_be_x64_tramp_err_ret_onto(RetTy, OnErr, Acc) ->
    FpRetP = ((RetTy =:= "f64") orelse (RetTy =:= "f32")),
    R0 = case ((OnErr =:= nil orelse OnErr =:= []) orelse (OnErr =:= 0)) of
        true -> al_cons([163, 0, 0], Acc);
        false -> al_cons([4, 0, OnErr], Acc)
    end,
    case al_truthy(FpRetP) of
        true -> al_cons([168, 0, 0], R0);
        false -> R0
    end.

%% Emit Win64 FFI v2 TC entry setup (4-slot fast path when TC[70040]==TC[70072]==TC[70064]==0, else 15-slot
%% reentrant path); reuses SEH-described [r10+256] strictly after SetLastError finishes as the fast/reentrant flag.
% local
xa_be_x64_tramp_win64_entry_onto(CSym, TcOffs, BaseOff, Acc) ->
    LReentIn = (".Ltramp_rin_" ++ CSym),
    LBody = (".Ltramp_body_" ++ CSym),
    LCatchF = (".Ltramp_catf_" ++ CSym),
    LCatchR = (".Ltramp_catr_" ++ CSym),
    LClrIn = (".Ltramp_clrin_" ++ CSym),
    _Th1_1 = begin
        _Th1 = Acc,
        _Th2 = al_cons([70, 0, 70040], _Th1),
        _Th3 = al_cons([70, 11, 70072], _Th2),
        _Th4 = al_cons([25, 11, 0], _Th3),
        _Th5 = al_cons([70, 1, 70064], _Th4),
        _Th6 = al_cons([25, 11, 1], _Th5),
        _Th7 = al_cons([5, "ne", LReentIn], _Th6),
        _Th8 = al_cons([142, 10, 256, 0], _Th7),
        _Th9 = al_cons([150, 70040, 1], _Th8),
        _Th10 = al_cons([70, 11, 320], _Th9),
        _Th11 = al_cons([3, 5, al_wrap((BaseOff - 16)), 11], _Th10),
        _Th12 = al_cons([70, 11, 504], _Th11),
        _Th13 = al_cons([3, 5, al_wrap((BaseOff - 24)), 11], _Th12),
        _Th14 = al_cons([70, 11, 65496], _Th13),
        _Th15 = al_cons([3, 5, al_wrap((BaseOff - 80)), 11], _Th14),
        _Th16 = al_cons([70, 11, 216], _Th15),
        _Th17 = al_cons([3, 5, al_wrap((BaseOff - 96)), 11], _Th16),
        _Th18 = al_cons([71, 344, 5], _Th17),
        _Th19 = al_cons([71, 352, 4], _Th18),
        _Th20 = al_cons([15, 11, LCatchF], _Th19),
        _Th21 = al_cons([71, 360, 11], _Th20),
        _Th22 = al_cons([14, 2, 15, 8704], _Th21),
        _Th23 = al_cons([142, 2, 0, 0], _Th22),
        _Th24 = al_cons([3, 2, 8, 5], _Th23),
        _Th25 = al_cons([3, 2, 16, 4], _Th24),
        _Th26 = al_cons([15, 0, "rt_bad_ret"], _Th25),
        _Th27 = al_cons([3, 2, 24, 0], _Th26),
        _Th28 = al_cons([71, 208, 2], _Th27),
        _Th29 = al_cons([7, LBody], _Th28),
        _Th30 = al_cons([0, LReentIn], _Th29),
        _Th31 = al_cons([142, 10, 256, 1], _Th30),
        _Th32 = al_cons([11, 0, 1], _Th31),
        al_cons([71, 70040, 0], _Th32)
    end,
    _Th2_1 = xa_be_x64_tramp_save_tc(TcOffs, 0, BaseOff, _Th1_1),
    _Th3_1 = al_cons([150, 63392, 0], _Th2_1),
    _Th4_1 = al_cons([150, 320, 3], _Th3_1),
    _Th5_1 = al_cons([150, 200, 0], _Th4_1),
    _Th6_1 = al_cons([150, 224, 0], _Th5_1),
    _Th7_1 = al_cons([71, 344, 5], _Th6_1),
    _Th8_1 = al_cons([71, 352, 4], _Th7_1),
    _Th9_1 = al_cons([15, 11, LCatchR], _Th8_1),
    _Th10_1 = al_cons([71, 360, 11], _Th9_1),
    _Th11_1 = xa_be_x64_tramp_catch_barrier_onto(CSym, _Th10_1),
    _Th12_1 = al_cons([0, LBody], _Th11_1),
    _Th13_1 = al_cons([70, 11, 70048], _Th12_1),
    _Th14_1 = al_cons([28, 11, 11], _Th13_1),
    _Th15_1 = al_cons([5, "e", LClrIn], _Th14_1),
    _Th16_1 = al_cons([9, "rt_ffi_clear_last_err"], _Th15_1),
    al_cons([0, LClrIn], _Th16_1).

%% Emit Win64 FFI v2 normal-return TC restoration with inline TC[70064] cleanup guards (4-slot fast vs 15-slot reentrant).
% local
xa_be_x64_tramp_win64_exit_onto(CSym, TcOffs, BaseOff, OuterOff, Acc) ->
    LReentEx = (".Ltramp_rex_" ++ CSym),
    LClnF = (".Ltramp_clnf_" ++ CSym),
    LClnR = (".Ltramp_clnr_" ++ CSym),
    LEpiOk = (".Ltramp_epok_" ++ CSym),
    LClrEx = (".Ltramp_clrex_" ++ CSym),
    _Th1_1 = begin
        _Th1 = Acc,
        _Th2 = al_cons([2, 10, 5, OuterOff], _Th1),
        _Th3 = al_cons([2, 11, 10, 256], _Th2),
        _Th4 = al_cons([28, 11, 11], _Th3),
        _Th5 = al_cons([5, "ne", LReentEx], _Th4),
        _Th6 = al_cons([70, 11, 70064], _Th5),
        _Th7 = al_cons([28, 11, 11], _Th6),
        _Th8 = al_cons([5, "e", LClnF], _Th7),
        _Th9 = al_cons([163, 7, 7], _Th8),
        _Th10 = al_cons([9, "rt_ffi_cleanup_unwind"], _Th9),
        _Th11 = al_cons([0, LClnF], _Th10),
        _Th12 = al_cons([150, 208, 0], _Th11),
        _Th13 = al_cons([150, 200, 0], _Th12),
        _Th14 = al_cons([150, 224, 0], _Th13),
        _Th15 = al_cons([2, 11, 5, al_wrap((BaseOff - 16))], _Th14),
        _Th16 = al_cons([71, 320, 11], _Th15),
        _Th17 = al_cons([2, 11, 5, al_wrap((BaseOff - 24))], _Th16),
        _Th18 = al_cons([71, 504, 11], _Th17),
        _Th19 = al_cons([2, 11, 5, al_wrap((BaseOff - 80))], _Th18),
        _Th20 = al_cons([71, 65496, 11], _Th19),
        _Th21 = al_cons([2, 11, 5, al_wrap((BaseOff - 96))], _Th20),
        _Th22 = al_cons([71, 216, 11], _Th21),
        _Th23 = al_cons([150, 70040, 0], _Th22),
        _Th24 = al_cons([7, LEpiOk], _Th23),
        _Th25 = al_cons([0, LReentEx], _Th24),
        _Th26 = al_cons([2, 7, 5, al_wrap((BaseOff - 112))], _Th25),
        _Th27 = al_cons([70, 11, 70064], _Th26),
        _Th28 = al_cons([22, 11, 7], _Th27),
        _Th29 = al_cons([5, "e", LClnR], _Th28),
        _Th30 = al_cons([9, "rt_ffi_cleanup_unwind"], _Th29),
        al_cons([0, LClnR], _Th30)
    end,
    _Th2_1 = xa_be_x64_tramp_restore_tc(TcOffs, 0, BaseOff, _Th1_1),
    _Th3_1 = al_cons([70, 11, 70040], _Th2_1),
    _Th4_1 = al_cons([12, 11, 1], _Th3_1),
    _Th5_1 = al_cons([71, 70040, 11], _Th4_1),
    _Th6_1 = al_cons([0, LEpiOk], _Th5_1),
    _Th7_1 = al_cons([70, 11, 70048], _Th6_1),
    _Th8_1 = al_cons([28, 11, 11], _Th7_1),
    _Th9_1 = al_cons([5, "e", LClrEx], _Th8_1),
    _Th10_1 = al_cons([9, "rt_ffi_clear_last_err"], _Th9_1),
    _Th11_1 = al_cons([0, LClrEx], _Th10_1),
    _Th12_1 = al_cons([71, 70016, 12], _Th11_1),
    _Th13_1 = al_cons([71, 70024, 13], _Th12_1),
    al_cons([2, 10, 5, OuterOff], _Th13_1).

%% Emit Win64 FFI v2 nogc fast and reentrant catch handlers (2-root: scrub rbx, r14; never touch r15).
% local
xa_be_x64_tramp_win64_catch_onto(CSym, TcOffs, BaseOff, OuterOff, Acc) ->
    LCatchF = (".Ltramp_catf_" ++ CSym),
    LCatchR = (".Ltramp_catr_" ++ CSym),
    LEpiEr = (".Ltramp_eper_" ++ CSym),
    Af = begin
        _Th1 = Acc,
        _Th2 = al_cons([0, LCatchF], _Th1),
        _Th3 = al_cons([4, 3, 7], _Th2),
        _Th4 = al_cons([4, 14, 7], _Th3),
        _Th5 = al_cons([1, 7, 0], _Th4),
        _Th6 = al_cons([9, "rt_ffi_set_last_err_val"], _Th5),
        _Th7 = al_cons([2, 7, 5, al_wrap((BaseOff - 80))], _Th6),
        _Th8 = al_cons([4, 6, 1], _Th7),
        _Th9 = al_cons([9, "rt_arena_unwind_to_depth"], _Th8),
        _Th10 = al_cons([163, 7, 7], _Th9),
        _Th11 = al_cons([9, "rt_ffi_cleanup_unwind"], _Th10),
        _Th12 = al_cons([150, 208, 0], _Th11),
        _Th13 = al_cons([150, 63392, 0], _Th12),
        _Th14 = al_cons([150, 200, 0], _Th13),
        _Th15 = al_cons([150, 224, 0], _Th14),
        _Th16 = al_cons([2, 11, 5, al_wrap((BaseOff - 16))], _Th15),
        _Th17 = al_cons([71, 320, 11], _Th16),
        _Th18 = al_cons([2, 11, 5, al_wrap((BaseOff - 24))], _Th17),
        _Th19 = al_cons([71, 504, 11], _Th18),
        _Th20 = al_cons([2, 11, 5, al_wrap((BaseOff - 80))], _Th19),
        _Th21 = al_cons([71, 65496, 11], _Th20),
        _Th22 = al_cons([2, 11, 5, al_wrap((BaseOff - 96))], _Th21),
        _Th23 = al_cons([71, 216, 11], _Th22),
        _Th24 = al_cons([71, 70016, 12], _Th23),
        _Th25 = al_cons([71, 70024, 13], _Th24),
        _Th26 = al_cons([150, 70040, 0], _Th25),
        _Th27 = al_cons([2, 10, 5, OuterOff], _Th26),
        al_cons([7, LEpiEr], _Th27)
    end,
    Ar = begin
        _Th1_1 = Af,
        _Th2_1 = al_cons([0, LCatchR], _Th1_1),
        _Th3_1 = al_cons([4, 3, 7], _Th2_1),
        _Th4_1 = al_cons([4, 14, 7], _Th3_1),
        _Th5_1 = al_cons([1, 7, 0], _Th4_1),
        _Th6_1 = al_cons([9, "rt_ffi_set_last_err_val"], _Th5_1),
        _Th7_1 = al_cons([2, 7, 5, al_wrap((BaseOff - 80))], _Th6_1),
        _Th8_1 = al_cons([4, 6, 1], _Th7_1),
        _Th9_1 = al_cons([9, "rt_arena_unwind_to_depth"], _Th8_1),
        _Th10_1 = al_cons([2, 7, 5, al_wrap((BaseOff - 112))], _Th9_1),
        al_cons([9, "rt_ffi_cleanup_unwind"], _Th10_1)
    end,
    _Th1_2 = xa_be_x64_tramp_restore_tc(TcOffs, 0, BaseOff, Ar),
    _Th2_2 = al_cons([150, 70048, 1], _Th1_2),
    _Th3_2 = al_cons([71, 70016, 12], _Th2_2),
    _Th4_2 = al_cons([71, 70024, 13], _Th3_2),
    _Th5_2 = al_cons([70, 11, 70040], _Th4_2),
    _Th6_2 = al_cons([12, 11, 1], _Th5_2),
    _Th7_2 = al_cons([71, 70040, 11], _Th6_2),
    _Th8_2 = al_cons([2, 10, 5, OuterOff], _Th7_2),
    al_cons([0, LEpiEr], _Th8_2).

%% Emit Win64 C-ABI export-c / callback trampoline with explicit `:on-error` sentinel (saves nonvol GPRs + xmm6..15,
%% preserves LastError, pins r15=tc, uses 4-slot fast path when TC[70040]==TC[70072]==TC[70064]==0).
xa_be_x64_emit_export_c_tramp_win64_err(CSym, AlienFn, Params, RetTy, OnErr) ->
    Nparams = xa_list_len(Params),
    MSlots = case (Nparams > 0) of
        true -> Nparams;
        false -> 1
    end,
    BaseOff = al_wrap((-16 - al_wrap((MSlots * 8)))),
    OuterOff = al_wrap((BaseOff - 120)),
    RawFrame = al_wrap((al_wrap((MSlots * 8)) + 128)),
    FrameSz = case ((RawFrame band 15) =:= 0) of
        true -> RawFrame;
        false -> al_wrap((RawFrame + 8))
    end,
    TcOffs = [208, 63392, 320, 504, 344, 352, 360, 376, 384, 392, 65496, 200, 216, 224, 70064],
    LFail = (".Ltramp_fail_" ++ CSym),
    A0 = xa_be_x64_win64_save_xmms(
        6,
        [
            [12, 4, 264],
            [18, 15],
            [18, 14],
            [18, 13],
            [18, 12],
            [18, 6],
            [18, 7],
            [18, 5],
            [18, 3],
            [0, CSym]
        ]
    ),
    A1 = begin
        _Th1 = A0,
        _Th2 = al_cons([1, 5, 4], _Th1),
        _Th3 = al_cons([3, 4, 192, 1], _Th2),
        _Th4 = al_cons([3, 4, 200, 2], _Th3),
        _Th5 = al_cons([3, 4, 208, 8], _Th4),
        _Th6 = al_cons([3, 4, 216, 9], _Th5),
        _Th7 = al_cons([96, 4, 224, 0], _Th6),
        _Th8 = al_cons([96, 4, 232, 1], _Th7),
        _Th9 = al_cons([96, 4, 240, 2], _Th8),
        _Th10 = al_cons([96, 4, 248, 3], _Th9),
        _Th11 = al_cons([9, "GetLastError"], _Th10),
        _Th12 = al_cons([3, 4, 256, 0], _Th11),
        _Th13 = al_cons([9, "rt_lib_enter"], _Th12),
        _Th14 = al_cons([1, 15, 0], _Th13),
        _Th15 = al_cons([2, 1, 4, 256], _Th14),
        _Th16 = al_cons([9, "SetLastError"], _Th15),
        _Th17 = al_cons([10, 15, 0], _Th16),
        _Th18 = al_cons([5, "e", LFail], _Th17),
        _Th19 = al_cons([70, 12, 70016], _Th18),
        _Th20 = al_cons([70, 13, 70024], _Th19),
        _Th21 = al_cons([4, 3, 7], _Th20),
        _Th22 = al_cons([4, 14, 7], _Th21),
        _Th23 = al_cons([1, 10, 4], _Th22),
        _Th24 = al_cons([4, 11, 0], _Th23),
        _Th25 = al_cons([3, 4, 0, 11], _Th24),
        _Th26 = al_cons([20, MSlots], _Th25),
        _Th27 = al_cons([12, 4, al_wrap((FrameSz + 8))], _Th26),
        al_cons([3, 5, OuterOff, 10], _Th27)
    end,
    A2 = xa_be_x64_tramp_nil_slots(0, MSlots, A1),
    A4 = xa_be_x64_tramp_win64_entry_onto(CSym, TcOffs, BaseOff, A2),
    A5 = xa_be_x64_tramp_marshal_args_win64(Params, 0, OuterOff, A4),
    A6 = xa_be_x64_tramp_load_alien_args(0, Nparams, A5),
    A7 = begin
        _Th1_1 = A6,
        _Th2_1 = al_cons([9, AlienFn], _Th1_1),
        al_cons([3, 5, -16, 0], _Th2_1)
    end,
    A8 = xa_be_x64_tramp_unmarshal_ret_off(RetTy, OuterOff, 192, A7),
    A11 = xa_be_x64_tramp_win64_exit_onto(CSym, TcOffs, BaseOff, OuterOff, A8),
    A12 = case (RetTy =:= "void") of
        true -> A11;
        false -> case (RetTy =:= "f64") of
            true -> al_cons([95, 0, 10, 192], A11);
            false -> case (RetTy =:= "f32") of
                true -> al_cons([114, 0, 10, 192], A11);
                false -> al_cons([2, 0, 10, 192], A11)
            end
        end
    end,
    A13 = xa_be_x64_win64_restore_xmms(6, al_cons([1, 4, 10], A12)),
    A14 = begin
        _Th1_2 = A13,
        _Th2_2 = al_cons([11, 4, 264], _Th1_2),
        _Th3_1 = al_cons([19, 15], _Th2_2),
        _Th4_1 = al_cons([19, 14], _Th3_1),
        _Th5_1 = al_cons([19, 13], _Th4_1),
        _Th6_1 = al_cons([19, 12], _Th5_1),
        _Th7_1 = al_cons([19, 6], _Th6_1),
        _Th8_1 = al_cons([19, 7], _Th7_1),
        _Th9_1 = al_cons([19, 5], _Th8_1),
        _Th10_1 = al_cons([19, 3], _Th9_1),
        al_cons([21], _Th10_1)
    end,
    A17 = xa_be_x64_tramp_win64_catch_onto(CSym, TcOffs, BaseOff, OuterOff, A14),
    A18 = xa_be_x64_tramp_err_ret_onto(RetTy, OnErr, A17),
    A19 = xa_be_x64_win64_restore_xmms(6, al_cons([1, 4, 10], A18)),
    A20 = begin
        _Th1_3 = A19,
        _Th2_3 = al_cons([11, 4, 264], _Th1_3),
        _Th3_2 = al_cons([19, 15], _Th2_3),
        _Th4_2 = al_cons([19, 14], _Th3_2),
        _Th5_2 = al_cons([19, 13], _Th4_2),
        _Th6_2 = al_cons([19, 12], _Th5_2),
        _Th7_2 = al_cons([19, 6], _Th6_2),
        _Th8_2 = al_cons([19, 7], _Th7_2),
        _Th9_2 = al_cons([19, 5], _Th8_2),
        _Th10_2 = al_cons([19, 3], _Th9_2),
        al_cons([21], _Th10_2)
    end,
    A22 = xa_be_x64_tramp_err_ret_onto(RetTy, OnErr, al_cons([0, LFail], A20)),
    A23 = xa_be_x64_win64_restore_xmms(6, A22),
    A24 = begin
        _Th1_4 = A23,
        _Th2_4 = al_cons([11, 4, 264], _Th1_4),
        _Th3_3 = al_cons([19, 15], _Th2_4),
        _Th4_3 = al_cons([19, 14], _Th3_3),
        _Th5_3 = al_cons([19, 13], _Th4_3),
        _Th6_3 = al_cons([19, 12], _Th5_3),
        _Th7_3 = al_cons([19, 6], _Th6_3),
        _Th8_3 = al_cons([19, 7], _Th7_3),
        _Th9_3 = al_cons([19, 5], _Th8_3),
        _Th10_3 = al_cons([19, 3], _Th9_3),
        al_cons([21], _Th10_3)
    end,
    lists:reverse(A24).

%% Emit Win64 C-ABI export-c / callback trampoline with default zero error sentinel.
xa_be_x64_emit_export_c_tramp_win64(CSym, AlienFn, Params, RetTy) ->
    xa_be_x64_emit_export_c_tramp_win64_err(CSym, AlienFn, Params, RetTy, 0).

%% Save 15 TC offsets into `[rdi - idx*8]` using `r11` for the shared outlined `__xa_x64_tramp_tc_save` helper.
% local
xa_be_x64_tramp_save_tc_ptr(Offs, Idx, Acc) ->
    case (Offs =:= nil orelse Offs =:= []) of
        true -> al_cons([21], Acc);
        false ->
            _Th1 = Acc,
            _Th2 = al_cons([70, 11, al_car(Offs)], _Th1),
            _Th3 = al_cons([3, 7, al_wrap((0 - al_wrap((Idx * 8)))), 11], _Th2),
            xa_be_x64_tramp_save_tc_ptr(al_cdr(Offs), al_wrap((Idx + 1)), _Th3)
    end.

%% Restore 15 TC offsets from `[rdi - idx*8]` using `r11` for the shared outlined `__xa_x64_tramp_tc_rest` helper.
% local
xa_be_x64_tramp_rest_tc_ptr(Offs, Idx, Acc) ->
    case (Offs =:= nil orelse Offs =:= []) of
        true -> al_cons([21], Acc);
        false ->
            _Th1 = Acc,
            _Th2 = al_cons([2, 11, 7, al_wrap((0 - al_wrap((Idx * 8))))], _Th1),
            _Th3 = al_cons([71, al_car(Offs), 11], _Th2),
            xa_be_x64_tramp_rest_tc_ptr(al_cdr(Offs), al_wrap((Idx + 1)), _Th3)
    end.

%% Emit once-per-object shared SysV export-c TC save/restore (and `gs:` restore) leaf helpers.
xa_be_x64_tramp_shared_helpers(TcR15P) ->
    TcOffs = [208, 63392, 320, 504, 344, 352, 360, 376, 384, 392, 65496, 200, 216, 224, 70064],
    A1 = xa_be_x64_tramp_save_tc_ptr(TcOffs, 0, [[0, "__xa_x64_tramp_tc_save"]]),
    A2 = xa_be_x64_tramp_rest_tc_ptr(TcOffs, 0, al_cons([0, "__xa_x64_tramp_tc_rest"], A1)),
    A3 = case al_truthy(TcR15P) of
        true -> A2;
        false ->
            al_cons([21], xa_be_x64_tramp_emit_gs_restore(
    ".Ltramp_sh_gsp",
    ".Ltramp_sh_gsd",
    al_cons([0, "__xa_x64_tramp_gs_rest"], A2)
))
    end,
    lists:reverse(A3).

%% Emit inline or outlined 15-slot TC save onto reversed IR accumulator `acc`.
% local
xa_be_x64_tramp_save_tc_opt(TcOffs, BaseOff, OutP, Acc) ->
    case al_truthy(OutP) of
        true -> [[9, "__xa_x64_tramp_tc_save"] | al_cons([14, 7, 5, BaseOff], Acc)];
        false -> xa_be_x64_tramp_save_tc(TcOffs, 0, BaseOff, Acc)
    end.

%% Emit inline or outlined 15-slot TC restore onto reversed IR accumulator `acc`.
% local
xa_be_x64_tramp_rest_tc_opt(TcOffs, BaseOff, OutP, Acc) ->
    case al_truthy(OutP) of
        true -> [[9, "__xa_x64_tramp_tc_rest"] | al_cons([14, 7, 5, BaseOff], Acc)];
        false -> xa_be_x64_tramp_restore_tc(TcOffs, 0, BaseOff, Acc)
    end.

%% Emit SysV FFI v2 TC entry setup with optional outlined TC-save helper (`out-p`). Both `gs:` and `tc-r15`
%% admit the 4-slot fast path strictly when TC[70040]==TC[70072]==TC[70064]==0 and clear ffi-last-err through
%% `xa-be-x64-tramp-clear-err-onto`, keeping rt_lib_err_active balanced on every export and callback.
xa_be_x64_tramp_sysv_entry_onto_opt(CSym, TcOffs, BaseOff, TcR15P, OutP, Acc) ->
    LCatchR = (".Ltramp_catr_" ++ CSym),
    LReentIn = (".Ltramp_rin_" ++ CSym),
    LBody = (".Ltramp_body_" ++ CSym),
    LCatchF = (".Ltramp_catf_" ++ CSym),
    AF0 = begin
        _Th1 = Acc,
        _Th2 = al_cons([70, 0, 70040], _Th1),
        _Th3 = al_cons([70, 11, 70072], _Th2),
        _Th4 = al_cons([25, 11, 0], _Th3),
        _Th5 = al_cons([70, 1, 70064], _Th4),
        _Th6 = al_cons([25, 11, 1], _Th5),
        _Th7 = al_cons([5, "ne", LReentIn], _Th6),
        _Th8 = al_cons([142, 10, 136, 0], _Th7),
        al_cons([150, 70040, 1], _Th8)
    end,
    AF1 = xa_be_x64_tramp_clear_err_onto((".Ltramp_clrf_" ++ CSym), AF0),
    AF2 = begin
        _Th1_1 = AF1,
        _Th2_1 = al_cons([70, 11, 320], _Th1_1),
        _Th3_1 = al_cons([3, 5, al_wrap((BaseOff - 16)), 11], _Th2_1),
        _Th4_1 = al_cons([70, 11, 504], _Th3_1),
        _Th5_1 = al_cons([3, 5, al_wrap((BaseOff - 24)), 11], _Th4_1),
        _Th6_1 = al_cons([70, 11, 65496], _Th5_1),
        _Th7_1 = al_cons([3, 5, al_wrap((BaseOff - 80)), 11], _Th6_1),
        _Th8_1 = al_cons([70, 11, 216], _Th7_1),
        _Th9 = al_cons([3, 5, al_wrap((BaseOff - 96)), 11], _Th8_1),
        _Th10 = al_cons([71, 344, 5], _Th9),
        _Th11 = al_cons([71, 352, 4], _Th10),
        _Th12 = al_cons([15, 11, LCatchF], _Th11),
        al_cons([71, 360, 11], _Th12)
    end,
    AF3 = case al_truthy(TcR15P) of
        true -> al_cons([14, 2, 15, 8704], AF2);
        false -> [[11, 2, 8704] | al_cons([70, 2, 0], AF2)]
    end,
    AR0 = begin
        _Th1_2 = AF3,
        _Th2_2 = al_cons([142, 2, 0, 0], _Th1_2),
        _Th3_2 = al_cons([3, 2, 8, 5], _Th2_2),
        _Th4_2 = al_cons([3, 2, 16, 4], _Th3_2),
        _Th5_2 = al_cons([15, 0, "rt_bad_ret"], _Th4_2),
        _Th6_2 = al_cons([3, 2, 24, 0], _Th5_2),
        _Th7_2 = al_cons([71, 208, 2], _Th6_2),
        _Th8_2 = al_cons([7, LBody], _Th7_2),
        _Th9_1 = al_cons([0, LReentIn], _Th8_2),
        _Th10_1 = al_cons([142, 10, 136, 1], _Th9_1),
        _Th11_1 = al_cons([11, 0, 1], _Th10_1),
        al_cons([71, 70040, 0], _Th11_1)
    end,
    AR1 = xa_be_x64_tramp_save_tc_opt(TcOffs, BaseOff, OutP, AR0),
    AR2 = begin
        _Th1_3 = AR1,
        _Th2_3 = al_cons([150, 63392, 0], _Th1_3),
        _Th3_3 = al_cons([150, 320, 3], _Th2_3),
        _Th4_3 = al_cons([150, 200, 0], _Th3_3),
        _Th5_3 = al_cons([150, 224, 0], _Th4_3),
        xa_be_x64_tramp_clear_err_onto((".Ltramp_clrr_" ++ CSym), _Th5_3)
    end,
    _Th1_4 = AR2,
    _Th2_4 = al_cons([71, 344, 5], _Th1_4),
    _Th3_4 = al_cons([71, 352, 4], _Th2_4),
    _Th4_4 = al_cons([15, 11, LCatchR], _Th3_4),
    _Th5_4 = al_cons([71, 360, 11], _Th4_4),
    _Th6_3 = xa_be_x64_tramp_catch_barrier_onto(CSym, _Th5_4),
    al_cons([0, LBody], _Th6_3).

%% Self-contained wrapper for `xa-be-x64-tramp-sysv-entry-onto-opt`.
xa_be_x64_tramp_sysv_entry_onto(CSym, TcOffs, BaseOff, TcR15P, Acc) ->
    xa_be_x64_tramp_sysv_entry_onto_opt(CSym, TcOffs, BaseOff, TcR15P, nil, Acc).

%% Emit SysV FFI v2 normal-return TC restoration with optional outlined TC-restore helper (`out-p`). Both `gs:` and
%% `tc-r15` run the 4-slot fast exit (inline TC[70064]==0 guard) or 15-slot reentrant exit (inline TC[70064]==saved
%% guard), clearing ffi-last-err through `xa-be-x64-tramp-clear-err-onto`.
xa_be_x64_tramp_sysv_exit_onto_opt(CSym, TcOffs, BaseOff, OuterOff, Nparams, TcR15P, OutP, Acc) ->
    LClnR = (".Ltramp_clnr_" ++ CSym),
    LReentEx = (".Ltramp_rex_" ++ CSym),
    LClnF = (".Ltramp_clnf_" ++ CSym),
    LEpiOk = (".Ltramp_epok_" ++ CSym),
    Af0 = begin
        _Th1 = Acc,
        _Th2 = al_cons([2, 10, 5, OuterOff], _Th1),
        _Th3 = al_cons([2, 11, 10, 136], _Th2),
        _Th4 = al_cons([28, 11, 11], _Th3),
        _Th5 = al_cons([5, "ne", LReentEx], _Th4),
        _Th6 = al_cons([70, 11, 70064], _Th5),
        _Th7 = al_cons([28, 11, 11], _Th6),
        _Th8 = al_cons([5, "e", LClnF], _Th7),
        _Th9 = al_cons([163, 7, 7], _Th8),
        _Th10 = al_cons([9, "rt_ffi_cleanup_unwind"], _Th9),
        _Th11 = al_cons([0, LClnF], _Th10),
        _Th12 = xa_be_x64_tramp_clear_err_onto((".Ltramp_cexf_" ++ CSym), _Th11),
        _Th13 = al_cons([150, 208, 0], _Th12),
        _Th14 = al_cons([150, 200, 0], _Th13),
        al_cons([150, 224, 0], _Th14)
    end,
    _Th1_2 = begin
        _Th1_1 = Af0,
        _Th2_1 = al_cons([2, 11, 5, al_wrap((BaseOff - 16))], _Th1_1),
        _Th3_1 = al_cons([71, 320, 11], _Th2_1),
        _Th4_1 = al_cons([2, 11, 5, al_wrap((BaseOff - 24))], _Th3_1),
        _Th5_1 = al_cons([71, 504, 11], _Th4_1),
        _Th6_1 = al_cons([2, 11, 5, al_wrap((BaseOff - 80))], _Th5_1),
        _Th7_1 = al_cons([71, 65496, 11], _Th6_1),
        _Th8_1 = al_cons([2, 11, 5, al_wrap((BaseOff - 96))], _Th7_1),
        _Th9_1 = al_cons([71, 216, 11], _Th8_1),
        _Th10_1 = al_cons([71, 70016, 12], _Th9_1),
        _Th11_1 = al_cons([71, 70024, 13], _Th10_1),
        _Th12_1 = al_cons([150, 70040, 0], _Th11_1),
        _Th13_1 = al_cons([2, 10, 5, OuterOff], _Th12_1),
        _Th14_1 = al_cons([7, LEpiOk], _Th13_1),
        _Th15 = al_cons([0, LReentEx], _Th14_1),
        _Th16 = al_cons([2, 7, 5, al_wrap((BaseOff - 112))], _Th15),
        _Th17 = al_cons([70, 11, 70064], _Th16),
        _Th18 = al_cons([22, 11, 7], _Th17),
        _Th19 = al_cons([5, "e", LClnR], _Th18),
        _Th20 = al_cons([9, "rt_ffi_cleanup_unwind"], _Th19),
        al_cons([0, LClnR], _Th20)
    end,
    _Th2_2 = xa_be_x64_tramp_rest_tc_opt(TcOffs, BaseOff, OutP, _Th1_2),
    _Th3_2 = xa_be_x64_tramp_clear_err_onto((".Ltramp_cexr_" ++ CSym), _Th2_2),
    _Th4_2 = al_cons([71, 70016, 12], _Th3_2),
    _Th5_2 = al_cons([71, 70024, 13], _Th4_2),
    _Th6_2 = al_cons([70, 11, 70040], _Th5_2),
    _Th7_2 = al_cons([12, 11, 1], _Th6_2),
    _Th8_2 = al_cons([71, 70040, 11], _Th7_2),
    _Th9_2 = al_cons([2, 10, 5, OuterOff], _Th8_2),
    al_cons([0, LEpiOk], _Th9_2).

%% Self-contained wrapper for `xa-be-x64-tramp-sysv-exit-onto-opt`.
xa_be_x64_tramp_sysv_exit_onto(CSym, TcOffs, BaseOff, OuterOff, Nparams, TcR15P, Acc) ->
    xa_be_x64_tramp_sysv_exit_onto_opt(CSym, TcOffs, BaseOff, OuterOff, Nparams, TcR15P, nil, Acc).

%% Emit SysV FFI v2 nogc fast and reentrant catch handlers with optional outlined TC-restore helper (`out-p`);
%% guards `mov r15, 7` on `(not tc-r15-p)` in BOTH fast and reentrant catch arms so r15=TC is never clobbered.
xa_be_x64_tramp_sysv_catch_onto_opt(CSym, TcOffs, BaseOff, OuterOff, TcR15P, OutP, Acc) ->
    LCatchF = (".Ltramp_catf_" ++ CSym),
    LCatchR = (".Ltramp_catr_" ++ CSym),
    LEpiEr = (".Ltramp_eper_" ++ CSym),
    Af0 = begin
        _Th1 = Acc,
        _Th2 = al_cons([0, LCatchF], _Th1),
        _Th3 = al_cons([4, 3, 7], _Th2),
        al_cons([4, 14, 7], _Th3)
    end,
    Af1 = case al_truthy(TcR15P) of
        true -> Af0;
        false -> al_cons([4, 15, 7], Af0)
    end,
    Af = begin
        _Th1_1 = Af1,
        _Th2_1 = al_cons([1, 7, 0], _Th1_1),
        _Th3_1 = al_cons([9, "rt_ffi_set_last_err_val"], _Th2_1),
        _Th4 = al_cons([2, 7, 5, al_wrap((BaseOff - 80))], _Th3_1),
        _Th5 = al_cons([4, 6, 1], _Th4),
        _Th6 = al_cons([9, "rt_arena_unwind_to_depth"], _Th5),
        _Th7 = al_cons([163, 7, 7], _Th6),
        _Th8 = al_cons([9, "rt_ffi_cleanup_unwind"], _Th7),
        _Th9 = al_cons([150, 208, 0], _Th8),
        _Th10 = al_cons([150, 63392, 0], _Th9),
        _Th11 = al_cons([150, 200, 0], _Th10),
        _Th12 = al_cons([150, 224, 0], _Th11),
        _Th13 = al_cons([2, 11, 5, al_wrap((BaseOff - 16))], _Th12),
        _Th14 = al_cons([71, 320, 11], _Th13),
        _Th15 = al_cons([2, 11, 5, al_wrap((BaseOff - 24))], _Th14),
        _Th16 = al_cons([71, 504, 11], _Th15),
        _Th17 = al_cons([2, 11, 5, al_wrap((BaseOff - 80))], _Th16),
        _Th18 = al_cons([71, 65496, 11], _Th17),
        _Th19 = al_cons([2, 11, 5, al_wrap((BaseOff - 96))], _Th18),
        _Th20 = al_cons([71, 216, 11], _Th19),
        _Th21 = al_cons([71, 70016, 12], _Th20),
        _Th22 = al_cons([71, 70024, 13], _Th21),
        _Th23 = al_cons([150, 70040, 0], _Th22),
        _Th24 = al_cons([2, 10, 5, OuterOff], _Th23),
        al_cons([7, LEpiEr], _Th24)
    end,
    Ar0 = begin
        _Th1_2 = Af,
        _Th2_2 = al_cons([0, LCatchR], _Th1_2),
        _Th3_2 = al_cons([4, 3, 7], _Th2_2),
        al_cons([4, 14, 7], _Th3_2)
    end,
    Ar1 = case al_truthy(TcR15P) of
        true -> Ar0;
        false -> al_cons([4, 15, 7], Ar0)
    end,
    _Th1_4 = begin
        _Th1_3 = Ar1,
        _Th2_3 = al_cons([1, 7, 0], _Th1_3),
        _Th3_3 = al_cons([9, "rt_ffi_set_last_err_val"], _Th2_3),
        _Th4_1 = al_cons([2, 7, 5, al_wrap((BaseOff - 80))], _Th3_3),
        _Th5_1 = al_cons([4, 6, 1], _Th4_1),
        _Th6_1 = al_cons([9, "rt_arena_unwind_to_depth"], _Th5_1),
        _Th7_1 = al_cons([2, 7, 5, al_wrap((BaseOff - 112))], _Th6_1),
        al_cons([9, "rt_ffi_cleanup_unwind"], _Th7_1)
    end,
    _Th2_4 = xa_be_x64_tramp_rest_tc_opt(TcOffs, BaseOff, OutP, _Th1_4),
    _Th3_4 = al_cons([150, 70048, 1], _Th2_4),
    _Th4_2 = al_cons([71, 70016, 12], _Th3_4),
    _Th5_2 = al_cons([71, 70024, 13], _Th4_2),
    _Th6_2 = al_cons([70, 11, 70040], _Th5_2),
    _Th7_2 = al_cons([12, 11, 1], _Th6_2),
    _Th8_1 = al_cons([71, 70040, 11], _Th7_2),
    _Th9_1 = al_cons([2, 10, 5, OuterOff], _Th8_1),
    al_cons([0, LEpiEr], _Th9_1).

%% Self-contained wrapper for `xa-be-x64-tramp-sysv-catch-onto-opt`.
xa_be_x64_tramp_sysv_catch_onto(CSym, TcOffs, BaseOff, OuterOff, TcR15P, Acc) ->
    xa_be_x64_tramp_sysv_catch_onto_opt(CSym, TcOffs, BaseOff, OuterOff, TcR15P, nil, Acc).

%% Emit SysV x86-64 FFI v2 (0..16 params) export-c / callback trampoline with optional outlined cold helpers (`out-p`).
xa_be_x64_emit_export_c_tramp_sysv_v2_opt(CSym, AlienFn, Params, RetTy, TcR15P, OnErr, OutP) ->
    Nparams = xa_list_len(Params),
    ArgCnts = xa_be_x64_count_param_tys(Params, 0, 0),
    Ngpr = al_car(ArgCnts),
    Nfpr = al_cdr(ArgCnts),
    MSlots = case (Nparams > 0) of
        true -> Nparams;
        false -> 1
    end,
    BaseOff = al_wrap((-16 - al_wrap((MSlots * 8)))),
    OuterOff = al_wrap((BaseOff - 120)),
    RawFrame = al_wrap((al_wrap((MSlots * 8)) + 128)),
    FrameSz = case ((RawFrame band 15) =:= 0) of
        true -> RawFrame;
        false -> al_wrap((RawFrame + 8))
    end,
    TcOffs = [208, 63392, 320, 504, 344, 352, 360, 376, 384, 392, 65496, 200, 216, 224, 70064],
    LFail = (".Ltramp_fail_" ++ CSym),
    LPrOk = (".Ltramp_prok_" ++ CSym),
    LDnOk = (".Ltramp_dnok_" ++ CSym),
    LPrEr = (".Ltramp_prer_" ++ CSym),
    LDnEr = (".Ltramp_dner_" ++ CSym),
    LGsKeep = (".Ltramp_gsk_" ++ CSym),
    A0Pre = begin
        _Th1 = [[0, CSym]],
        _Th2 = al_cons([18, 3], _Th1),
        _Th3 = al_cons([18, 5], _Th2),
        _Th4 = al_cons([18, 12], _Th3),
        _Th5 = al_cons([18, 13], _Th4),
        _Th6 = al_cons([18, 14], _Th5),
        _Th7 = al_cons([18, 15], _Th6),
        al_cons([12, 4, 152], _Th7)
    end,
    A0G = xa_be_x64_tramp_save_gprs(
        0,
        case (Ngpr > 6) of
            true -> 6;
            false -> Ngpr
        end,
        A0Pre
    ),
    A0F = xa_be_x64_tramp_save_fprs(
        0,
        case (Nfpr > 8) of
            true -> 8;
            false -> Nfpr
        end,
        A0G
    ),
    A0 = al_cons([9, "rt_lib_enter"], A0F),
    A1a = begin
        _Th1_1 = A0,
        _Th2_1 = al_cons([10, 0, 0], _Th1_1),
        al_cons([5, "e", LFail], _Th2_1)
    end,
    A1b = case al_truthy(TcR15P) of
        true ->
            _Th1_2 = A1a,
            _Th2_2 = al_cons([1, 15, 0], _Th1_2),
            _Th3_1 = al_cons([70, 12, 70016], _Th2_2),
            _Th4_1 = al_cons([70, 13, 70024], _Th3_1),
            _Th5_1 = al_cons([4, 3, 7], _Th4_1),
            al_cons([4, 14, 7], _Th5_1);
        false ->
            _Th1_3 = A1a,
            _Th2_3 = al_cons([3, 4, 112, 2], _Th1_3),
            _Th3_2 = al_cons([3, 4, 120, 0], _Th2_3),
            _Th4_2 = al_cons([70, 11, 70032], _Th3_2),
            _Th5_2 = al_cons([3, 4, 128, 11], _Th4_2),
            _Th6_1 = al_cons([22, 2, 0], _Th5_2),
            _Th7_1 = al_cons([5, "e", LGsKeep], _Th6_1),
            _Th8 = al_cons([71, 70032, 2], _Th7_1),
            _Th9 = al_cons([0, LGsKeep], _Th8),
            _Th10 = al_cons([70, 12, 70016], _Th9),
            _Th11 = al_cons([70, 13, 70024], _Th10),
            _Th12 = al_cons([4, 3, 7], _Th11),
            _Th13 = al_cons([4, 14, 7], _Th12),
            al_cons([4, 15, 7], _Th13)
    end,
    A1 = begin
        _Th1_4 = A1b,
        _Th2_4 = al_cons([1, 10, 4], _Th1_4),
        _Th3_3 = al_cons([20, 0], _Th2_4),
        _Th4_3 = al_cons([1, 5, 4], _Th3_3),
        _Th5_3 = al_cons([20, MSlots], _Th4_3),
        _Th6_2 = al_cons([12, 4, FrameSz], _Th5_3),
        al_cons([3, 5, OuterOff, 10], _Th6_2)
    end,
    A2 = xa_be_x64_tramp_nil_slots(0, MSlots, A1),
    A4 = xa_be_x64_tramp_sysv_entry_onto_opt(CSym, TcOffs, BaseOff, TcR15P, OutP, A2),
    A5 = xa_be_x64_tramp_marshal_args_sysv(Params, 0, 0, 0, 0, OuterOff, CSym, A4),
    A6 = xa_be_x64_tramp_load_alien_args(0, Nparams, A5),
    A7 = begin
        _Th1_5 = A6,
        _Th2_5 = al_cons([9, AlienFn], _Th1_5),
        al_cons([3, 5, -16, 0], _Th2_5)
    end,
    A8 = xa_be_x64_tramp_unmarshal_ret(RetTy, OuterOff, CSym, A7),
    A11 = xa_be_x64_tramp_sysv_exit_onto_opt(CSym, TcOffs, BaseOff, OuterOff, Nparams, TcR15P, OutP, A8),
    A12 = case al_truthy(TcR15P) of
        true -> A11;
        false -> case al_truthy(OutP) of
            true -> al_cons([9, "__xa_x64_tramp_gs_rest"], A11);
            false -> xa_be_x64_tramp_emit_gs_restore(LPrOk, LDnOk, A11)
        end
    end,
    A13 = case (RetTy =:= "void") of
        true -> A12;
        false -> case (RetTy =:= "f64") of
            true -> al_cons([95, 0, 10, 0], A12);
            false -> case (RetTy =:= "f32") of
                true -> al_cons([114, 0, 10, 0], A12);
                false -> al_cons([2, 0, 10, 0], A12)
            end
        end
    end,
    A14 = begin
        _Th1_6 = A13,
        _Th2_6 = al_cons([1, 4, 10], _Th1_6),
        _Th3_4 = al_cons([11, 4, 152], _Th2_6),
        _Th4_4 = al_cons([19, 15], _Th3_4),
        _Th5_4 = al_cons([19, 14], _Th4_4),
        _Th6_3 = al_cons([19, 13], _Th5_4),
        _Th7_2 = al_cons([19, 12], _Th6_3),
        _Th8_1 = al_cons([19, 5], _Th7_2),
        _Th9_1 = al_cons([19, 3], _Th8_1),
        al_cons([21], _Th9_1)
    end,
    A17 = xa_be_x64_tramp_sysv_catch_onto_opt(CSym, TcOffs, BaseOff, OuterOff, TcR15P, OutP, A14),
    A18 = case al_truthy(TcR15P) of
        true -> A17;
        false -> case al_truthy(OutP) of
            true -> al_cons([9, "__xa_x64_tramp_gs_rest"], A17);
            false -> xa_be_x64_tramp_emit_gs_restore(LPrEr, LDnEr, A17)
        end
    end,
    A19 = xa_be_x64_tramp_err_ret_onto(RetTy, OnErr, A18),
    A20 = begin
        _Th1_7 = A19,
        _Th2_7 = al_cons([1, 4, 10], _Th1_7),
        _Th3_5 = al_cons([11, 4, 152], _Th2_7),
        _Th4_5 = al_cons([19, 15], _Th3_5),
        _Th5_5 = al_cons([19, 14], _Th4_5),
        _Th6_4 = al_cons([19, 13], _Th5_5),
        _Th7_3 = al_cons([19, 12], _Th6_4),
        _Th8_2 = al_cons([19, 5], _Th7_3),
        _Th9_2 = al_cons([19, 3], _Th8_2),
        al_cons([21], _Th9_2)
    end,
    A22 = xa_be_x64_tramp_err_ret_onto(RetTy, OnErr, al_cons([0, LFail], A20)),
    A23 = begin
        _Th1_8 = A22,
        _Th2_8 = al_cons([11, 4, 152], _Th1_8),
        _Th3_6 = al_cons([19, 15], _Th2_8),
        _Th4_6 = al_cons([19, 14], _Th3_6),
        _Th5_6 = al_cons([19, 13], _Th4_6),
        _Th6_5 = al_cons([19, 12], _Th5_6),
        _Th7_4 = al_cons([19, 5], _Th6_5),
        _Th8_3 = al_cons([19, 3], _Th7_4),
        al_cons([21], _Th8_3)
    end,
    lists:reverse(A23).

%% Emit self-contained SysV x86-64 FFI v2 export-c / callback trampoline with explicit `:on-error` sentinel.
xa_be_x64_emit_export_c_tramp_sysv_v2_err(CSym, AlienFn, Params, RetTy, TcR15P, OnErr) ->
    xa_be_x64_emit_export_c_tramp_sysv_v2_opt(CSym, AlienFn, Params, RetTy, TcR15P, OnErr, nil).

%% Emit SysV x86-64 FFI v2 (0..16 params) export-c / callback trampoline with default zero error sentinel.
xa_be_x64_emit_export_c_tramp_sysv_v2(CSym, AlienFn, Params, RetTy, TcR15P) ->
    xa_be_x64_emit_export_c_tramp_sysv_v2_err(CSym, AlienFn, Params, RetTy, TcR15P, 0).

%% Count GPR and FP parameters in an export-c parameter list (`c-bytes` consumes 2 GPR slots), returning (cons ng nf).
xa_be_x64_count_param_tys(Params, Ng, Nf) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> al_cons(Ng, Nf);
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            case ((Fty =:= "f64") orelse (Fty =:= "f32")) of
                true -> xa_be_x64_count_param_tys(al_cdr(Params), Ng, al_wrap((Nf + 1)));
                false -> case ((Fty =:= "c-bytes") orelse (Fty =:= "c-mut-bytes")) of
                    true -> xa_be_x64_count_param_tys(al_cdr(Params), al_wrap((Ng + 2)), Nf);
                    false -> xa_be_x64_count_param_tys(al_cdr(Params), al_wrap((Ng + 1)), Nf)
                end
            end
    end.

%% Emit x86-64 export-c trampoline IR with optional shared-helper outlining (`out-p`).
xa_be_x64_emit_export_c_tramp_lbl_td_opt(ExportDecl, LibPfx, Flbl, Td, OutP) ->
    CSym = xa_ffi_exp_c_sym(ExportDecl),
    AlienFn = case is_list(Flbl) of
        true -> Flbl;
        false -> al_str(xa_ffi_exp_alien_fn(ExportDecl))
    end,
    Params = xa_ffi_exp_params(ExportDecl),
    RetTy = al_str(xa_ffi_exp_ret(ExportDecl)),
    OnErr = xa_ffi_exp_on_error(ExportDecl),
    Win64P = case (not (Td =:= nil orelse Td =:= [])) of true -> xa_tgt_win64_abi_p(Td); false -> nil end,
    TcR15P = case (not (Td =:= nil orelse Td =:= [])) of true -> xa_tgt_tc_r15_p(Td); false -> nil end,
    case al_truthy(Win64P) of
        true -> xa_be_x64_emit_export_c_tramp_win64_err(CSym, AlienFn, Params, RetTy, OnErr);
        false -> case al_truthy(TcR15P) of
            true -> xa_be_x64_emit_export_c_tramp_sysv_v2_opt(CSym, AlienFn, Params, RetTy, true, OnErr, OutP);
            false -> xa_be_x64_emit_export_c_tramp_sysv_v2_opt(CSym, AlienFn, Params, RetTy, nil, OnErr, OutP)
        end
    end.

%% Emit x86-64 export-c trampoline IR for target descriptor td (SysV 0..16, Android-x64 tc-r15, Win64).
xa_be_x64_emit_export_c_tramp_lbl_td(ExportDecl, LibPfx, Flbl, Td) ->
    xa_be_x64_emit_export_c_tramp_lbl_td_opt(ExportDecl, LibPfx, Flbl, Td, nil).

%% Push a catch-return barrier record {prev, rbp, rsp, rt_bad_ret} above the outer frames' records onto the reversed
%% trampoline IR (gs:[208] is saved and restored by the caller on both exits), matching the SysV v1 export-c trampoline:
%% nested catch-return frames never overwrite outer records and an escaping return-val traps into the catch path.
xa_be_x64_tramp_catch_barrier_onto(CSym, Acc) ->
    LCbZero = (".Ltramp_cbz_" ++ CSym),
    LCbChk = (".Ltramp_cbc_" ++ CSym),
    LCbPush = (".Ltramp_cbp_" ++ CSym),
    _Th1 = Acc,
    _Th2 = al_cons([70, 1, 208], _Th1),
    _Th3 = al_cons([10, 1, 0], _Th2),
    _Th4 = al_cons([5, "e", LCbZero], _Th3),
    _Th5 = al_cons([14, 2, 1, 32], _Th4),
    _Th6 = al_cons([70, 0, 0], _Th5),
    _Th7 = al_cons([11, 0, 63392], _Th6),
    _Th8 = al_cons([22, 2, 0], _Th7),
    _Th9 = al_cons([5, "ne", LCbChk], _Th8),
    _Th10 = al_cons([70, 2, 0], _Th9),
    _Th11 = al_cons([11, 2, 66624], _Th10),
    _Th12 = al_cons([7, LCbPush], _Th11),
    _Th13 = al_cons([0, LCbChk], _Th12),
    _Th14 = al_cons([70, 0, 0], _Th13),
    _Th15 = al_cons([11, 0, 69632], _Th14),
    _Th16 = al_cons([22, 2, 0], _Th15),
    _Th17 = al_cons([5, "ae", "rt_err_catch_depth"], _Th16),
    _Th18 = al_cons([7, LCbPush], _Th17),
    _Th19 = al_cons([0, LCbZero], _Th18),
    _Th20 = al_cons([70, 2, 0], _Th19),
    _Th21 = al_cons([11, 2, 8704], _Th20),
    _Th22 = al_cons([0, LCbPush], _Th21),
    _Th23 = al_cons([3, 2, 0, 1], _Th22),
    _Th24 = al_cons([3, 2, 8, 5], _Th23),
    _Th25 = al_cons([3, 2, 16, 4], _Th24),
    _Th26 = al_cons([15, 0, "rt_bad_ret"], _Th25),
    _Th27 = al_cons([3, 2, 24, 0], _Th26),
    al_cons([71, 208, 2], _Th27).

%% Clear this thread's ffi-last-err (TC[70048]) and, only on its 1 -> 0 transition, lock-decrement rt_lib_err_active
%% inline (r10/r11 scratch, flags clobbered) as rt_ffi_clear_last_err does, with no call or extra runtime root: the
%% count then equals the number of TCs holding an unread alien_last_error, which the TC-free leaf entry guard needs.
%% Every SysV v2 entry and normal exit (`gs:` and `tc-r15`, exports and static callbacks) clears through it.
xa_be_x64_tramp_clear_err_onto(LSkip, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([70, 11, 70048], _Th1),
    _Th3 = al_cons([28, 11, 11], _Th2),
    _Th4 = al_cons([5, "e", LSkip], _Th3),
    _Th5 = al_cons([150, 70048, 0], _Th4),
    _Th6 = al_cons([15, 11, "rt_lib_err_active"], _Th5),
    _Th7 = al_cons([4, 10, -1], _Th6),
    _Th8 = al_cons([72, 11, 0, 10], _Th7),
    al_cons([0, LSkip], _Th8).

%% Helper: true if any instruction in `ir` has opcode `op`.
% local
xa_be_x64_st_has_op_p(Ir, Op) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Ir)) =:= Op) of
            true -> true;
            false -> xa_be_x64_st_has_op_p(al_cdr(Ir), Op)
        end
    end.

%% Unit tests (positive and negative) for generalized dead in-place `movs{b,w,l}q` before equal/narrower stores.
xa_be_x64_peep_sext_selftest() ->
    P1 = xa_be_x64_liveness_opt(
        [
            [135, 2, 0, 0],
            [145, 32, 2, 2],
            [14, 6, 1, -4],
            [148, 11, 0, 6, 1, 0],
            [135, 0, 11, 0],
            [136, 7, 0, 2],
            [21]
        ]
    ),
    P2 = xa_be_x64_liveness_opt([[143, 2, 0, 0], [145, 16, 2, 2], [144, 7, 0, 2], [21]]),
    P3 = xa_be_x64_liveness_opt([[135, 2, 0, 0], [145, 32, 2, 2], [43, 7, 6, 2], [21]]),
    N1 = xa_be_x64_liveness_opt([[135, 2, 0, 0], [145, 32, 2, 2], [136, 7, 0, 2], [23, 0, 2], [21]]),
    N2 = xa_be_x64_liveness_opt([[135, 2, 0, 0], [145, 32, 2, 2], [136, 2, 0, 2], [21]]),
    N3 = xa_be_x64_liveness_opt([[135, 2, 0, 0], [145, 32, 2, 2], [3, 7, 0, 2], [21]]),
    N4 = xa_be_x64_liveness_opt([[143, 2, 0, 0], [145, 16, 2, 2], [136, 7, 0, 2], [21]]),
    N5 = xa_be_x64_liveness_opt([[135, 2, 0, 0], [145, 32, 2, 2], [43, 7, 2, 2], [21]]),
    case ((not al_truthy(xa_be_x64_st_has_op_p(P1, 145))) andalso
        (not al_truthy(xa_be_x64_st_has_op_p(P2, 145))) andalso
        (not al_truthy(xa_be_x64_st_has_op_p(P3, 145))) andalso
        al_truthy(xa_be_x64_st_has_op_p(N1, 145)) andalso
        al_truthy(xa_be_x64_st_has_op_p(N2, 145)) andalso
        al_truthy(xa_be_x64_st_has_op_p(N3, 145)) andalso
        al_truthy(xa_be_x64_st_has_op_p(N4, 145)) andalso
        al_truthy(xa_be_x64_st_has_op_p(N5, 145))) of
        true -> true;
        false -> error("x64 selftest: dead movs{b,w,l}q peephole regression")
    end.

%% Unit tests (positive and negative) for non-zero guarded `bsf`/`bsr` `mov $imm, r11; cmove` elimination.
xa_be_x64_peep_ctz_selftest() ->
    P1 = xa_be_x64_liveness_opt(
        [
            [28, 2, 2],
            [5, "e", ".Lz"],
            [4, 11, 64],
            [78, 0, 2],
            [76, "e", 0, 11],
            [21],
            [0, ".Lz"],
            [4, 0, 0],
            [21]
        ]
    ),
    P2 = xa_be_x64_liveness_opt(
        [
            [10, 2, 0],
            [5, "e", ".Lz"],
            [4, 11, 127],
            [139, 0, 2],
            [76, "e", 0, 11],
            [33, 0, 63],
            [21],
            [0, ".Lz"],
            [4, 0, 64],
            [21]
        ]
    ),
    P3 = xa_be_x64_liveness_opt(
        [
            [28, 1, 1],
            [5, "ne", ".Lhit"],
            [4, 0, 0],
            [21],
            [0, ".Lhit"],
            [4, 11, 64],
            [78, 0, 1],
            [76, "e", 0, 11],
            [21]
        ]
    ),
    N1 = xa_be_x64_liveness_opt(
        [
            [28, 2, 2],
            [5, "ne", ".Lz"],
            [4, 11, 64],
            [78, 0, 2],
            [76, "e", 0, 11],
            [21],
            [0, ".Lz"],
            [4, 0, 0],
            [21]
        ]
    ),
    N2 = xa_be_x64_liveness_opt(
        [
            [28, 6, 6],
            [5, "e", ".Lmid"],
            [28, 2, 2],
            [5, "e", ".Lz"],
            [0, ".Lmid"],
            [4, 11, 64],
            [78, 0, 2],
            [76, "e", 0, 11],
            [21],
            [0, ".Lz"],
            [4, 0, 0],
            [21]
        ]
    ),
    N3 = xa_be_x64_liveness_opt(
        [
            [28, 6, 6],
            [5, "e", ".Lz"],
            [4, 11, 64],
            [78, 0, 2],
            [76, "e", 0, 11],
            [21],
            [0, ".Lz"],
            [4, 0, 0],
            [21]
        ]
    ),
    N4 = xa_be_x64_liveness_opt(
        [
            [28, 2, 2],
            [5, "e", ".Lz"],
            [4, 11, 64],
            [78, 0, 2],
            [76, "e", 0, 11],
            [23, 0, 11],
            [21],
            [0, ".Lz"],
            [4, 0, 0],
            [21]
        ]
    ),
    N5 = xa_be_x64_liveness_opt(
        [
            [28, 1, 1],
            [5, "ne", ".Lhit"],
            [7, ".Lhit"],
            [0, ".Lhit"],
            [4, 11, 64],
            [78, 0, 1],
            [76, "e", 0, 11],
            [21]
        ]
    ),
    case ((not al_truthy(xa_be_x64_st_has_op_p(P1, 76))) andalso
        (not al_truthy(xa_be_x64_st_has_op_p(P2, 76))) andalso
        (not al_truthy(xa_be_x64_st_has_op_p(P3, 76))) andalso
        al_truthy(xa_be_x64_st_has_op_p(N1, 76)) andalso
        al_truthy(xa_be_x64_st_has_op_p(N2, 76)) andalso
        al_truthy(xa_be_x64_st_has_op_p(N3, 76)) andalso
        al_truthy(xa_be_x64_st_has_op_p(N4, 76)) andalso
        al_truthy(xa_be_x64_st_has_op_p(N5, 76))) of
        true -> true;
        false -> error("x64 selftest: non-zero bsf/bsr cmove peephole regression")
    end.

%% AIR-L module for the 64-bit rotate idiom selftests (shared shape on both backends): three rotates (or, xor, add
%% combines, both half orders) and seven near misses (counts not summing to 64, a half with a second use, two
%% sources, an arithmetic shift, 32-bit operands, and BigInt `imm-i` counts past the fixnum range in either half,
%% Neon 98cef53d MEDIUM-1) that must keep their shifts.
xa_be_x64_rot_selftest_src() ->
    "(air-module rot_mod\n     (func rot_p1 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_p2 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (b i64) (l.shr x (i 1)))\n         (= (a i64) (l.shl x (i 63)))\n         (= (d i64) (l.xor b a))\n         (ret d)))\n     (func rot_p3 ((x i64) (y i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64) (y i64))\n         (= (a i64) (l.shl x (i 7)))\n         (= (b i64) (l.shr x (i 57)))\n         (= (d i64) (l.add b a))\n         (= (e i64) (l.mul d y))\n         (ret e)))\n     (func rot_n1 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 32)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n2 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (= (e i64) (l.add d a))\n         (ret e)))\n     (func rot_n3 ((x i64) (y i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64) (y i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr y (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n4 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.sar x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n5 ((x i32)) -> (i32)\n       (attrs (effects) (caps))\n       (block entry ((x i32))\n         (= (a i32) (l.shl x (i 31)))\n         (= (b i32) (l.shr x (i 1)))\n         (= (d i32) (l.or a b))\n         (ret d)))\n     (func rot_n6 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 4611686018427387904)))\n         (= (b i64) (l.shr x (i 33)))\n         (= (d i64) (l.or a b))\n         (ret d)))\n     (func rot_n7 ((x i64)) -> (i64)\n       (attrs (effects) (caps))\n       (block entry ((x i64))\n         (= (a i64) (l.shl x (i 31)))\n         (= (b i64) (l.shr x (i -9223372036854775808)))\n         (= (d i64) (l.or a b))\n         (ret d))))".

%% Counts of the 64-bit rotates `(183 r k)` in an x86-64 IR list, in order.
% local
xa_be_x64_st_ror64_cnts(Ir, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Ir)) andalso (al_car(al_car(Ir)) =:= 183)) of
            true -> xa_be_x64_st_ror64_cnts(al_cdr(Ir), al_cons(al_nth(2, al_car(Ir)), Acc));
            false -> xa_be_x64_st_ror64_cnts(al_cdr(Ir), Acc)
        end
    end.

%% The rotate idiom lowers to one `ror r64, 64-k` with no shift left over (full and fast RA), and every near miss
%% keeps its shifts and gets no rotate. Op 183 sizes and encodes identically with the Win64 and tc-r15 (Android
%% x86-64) object options, where op 182 is the 8-byte page-probe pseudo-op (Neon 98cef53d CRITICAL-1).
xa_be_x64_rotate_selftest() ->
    Pr = xa_air_parse_str(xa_be_x64_rot_selftest_src()),
    Full = case al_truthy(al_car(Pr)) of
        true -> xa_be_x64_compile_mod(al_cdr(Pr), #{}, xa_cmod_new(), nil);
        false -> xa_air_err("rot parse")
    end,
    Fast = case al_truthy(al_car(Pr)) of
        true -> xa_be_x64_compile_mod(al_cdr(Pr), #{}, xa_cmod_new(), true);
        false -> xa_air_err("rot parse")
    end,
    Fi = case al_truthy(xa_air_err_p(Full)) of
        true -> nil;
        false -> al_nth(0, al_cdr(Full))
    end,
    Ai = case al_truthy(xa_air_err_p(Fast)) of
        true -> nil;
        false -> al_nth(0, al_cdr(Fast))
    end,
    R9 = [183, 9, 33],
    case ((not al_truthy(xa_air_err_p(Full))) andalso
        (not al_truthy(xa_air_err_p(Fast))) andalso
        (xa_be_x64_st_ror64_cnts(al_nth(0, Fi), nil) =:= [33]) andalso
        (xa_be_x64_st_ror64_cnts(al_nth(1, Fi), nil) =:= [1]) andalso
        (xa_be_x64_st_ror64_cnts(al_nth(2, Fi), nil) =:= [57]) andalso
        (xa_be_x64_st_ror64_cnts(al_nth(0, Ai), nil) =:= [33]) andalso
        (xa_be_x64_st_ror64_cnts(al_nth(2, Ai), nil) =:= [57]) andalso
        (not al_truthy(xa_be_x64_st_has_op_p(al_nth(0, Fi), 34))) andalso
        (not al_truthy(xa_be_x64_st_has_op_p(al_nth(0, Fi), 35))) andalso
        (not al_truthy(xa_be_x64_st_has_op_p(al_nth(1, Fi), 34))) andalso
        (not al_truthy(xa_be_x64_st_has_op_p(al_nth(1, Fi), 35))) andalso
        al_null(xa_be_x64_st_ror64_cnts(al_nth(3, Fi), nil)) andalso
        al_truthy(xa_be_x64_st_has_op_p(al_nth(3, Fi), 35)) andalso
        al_null(xa_be_x64_st_ror64_cnts(al_nth(4, Fi), nil)) andalso
        al_truthy(xa_be_x64_st_has_op_p(al_nth(4, Fi), 35)) andalso
        al_null(xa_be_x64_st_ror64_cnts(al_nth(5, Fi), nil)) andalso
        al_truthy(xa_be_x64_st_has_op_p(al_nth(5, Fi), 35)) andalso
        al_null(xa_be_x64_st_ror64_cnts(al_nth(6, Fi), nil)) andalso
        al_truthy(xa_be_x64_st_has_op_p(al_nth(6, Fi), 36)) andalso
        al_null(xa_be_x64_st_ror64_cnts(al_nth(7, Fi), nil)) andalso
        al_null(xa_be_x64_st_ror64_cnts(al_nth(8, Fi), nil)) andalso
        al_null(xa_be_x64_st_ror64_cnts(al_nth(9, Fi), nil)) andalso
        al_null(xa_be_x64_st_ror64_cnts(al_nth(8, Ai), nil)) andalso
        al_null(xa_be_x64_st_ror64_cnts(al_nth(9, Ai), nil)) andalso
        (xa_inst_size(R9, 0) =:= 4) andalso
        (xa_inst_size_opts(R9, 0, true) =:= 4) andalso
        (xa_enc_inst_raw_opts(R9, 0, #{}, nil, true, true) =:= xa_enc_ror64_raw(9, 33, nil)) andalso
        (xa_enc_inst_raw_opts(R9, 0, #{}, nil, nil, true) =:= xa_enc_inst_raw(R9, 0, #{}, nil))) of
        true -> true;
        false -> error("x64 selftest: 64-bit rotate idiom (ror r64) regression")
    end.

%% Helper: build a stub AIR-L instruction with op and optional symbolic callee arg.
% local
xa_be_x64_st_nhr_ins(Op, Callee) ->
    xa_air_mk_inst(
        nil,
        Op,
        case (Callee =:= nil orelse Callee =:= []) of
            true -> nil;
            false -> [['imm-sym', Callee]]
        end,
        nil,
        nil,
        nil
    ).

%% Helper: build a minimal one-block AIR-L function from an explicit instruction list.
% local
xa_be_x64_st_nhr_fn(Name, Insts) ->
    xa_air_mk_fn(
        Name,
        nil,
        nil,
        nil,
        nil,
        [xa_air_mk_blk(nil, nil, nil, Insts, xa_air_mk_term(ret, nil, nil, nil), nil)],
        nil,
        nil,
        nil,
        nil
    ).

%% Selftest: no-heap-regs GFP rejects hp/hl-reading RT helpers, l.arena.*, and transitive non-tail callers.
xa_be_x64_nhr_harden_selftest() ->
    FnPure = xa_be_x64_st_nhr_fn("nhr_pure", nil),
    FnOkcall = xa_be_x64_st_nhr_fn("nhr_okcall", [xa_be_x64_st_nhr_ins(call, "nhr_pure")]),
    FnSbuf = xa_be_x64_st_nhr_fn("nhr_sbuf", [xa_be_x64_st_nhr_ins('call.rt', "rt_w1d_strbuf_writable")]),
    FnEq = xa_be_x64_st_nhr_fn("nhr_eq", [xa_be_x64_st_nhr_ins('call.rt', "rt_b_equal")]),
    FnMap = xa_be_x64_st_nhr_fn("nhr_map", [xa_be_x64_st_nhr_ins('call.rt', "rt_b_map_get")]),
    FnAr = xa_be_x64_st_nhr_fn("nhr_ar", [xa_be_x64_st_nhr_ins('l.arena.enter', nil)]),
    FnBadcall = xa_be_x64_st_nhr_fn("nhr_badcall", [xa_be_x64_st_nhr_ins(call, "nhr_eq")]),
    FnDot = xa_be_x64_st_nhr_fn(
        "nhr_dot",
        [
            xa_be_x64_st_nhr_ins('call.rt', "rt_b_f64_vec_dot_u"),
            xa_be_x64_st_nhr_ins('call.rt', "rt_b_f64_vec_sum_u")
        ]
    ),
    FnAxpy = xa_be_x64_st_nhr_fn("nhr_axpy", [xa_be_x64_st_nhr_ins('call.rt', "rt_fbip_f64_vec_axpy_u")]),
    M = xa_be_x64_compute_nhr_fns([FnPure, FnOkcall, FnSbuf, FnEq, FnMap, FnAr, FnBadcall, FnDot, FnAxpy]),
    case (al_truthy(M) andalso
        maps:is_key("nhr_pure", M) andalso
        maps:is_key("nhr_okcall", M) andalso
        (not maps:is_key("nhr_sbuf", M)) andalso
        (not maps:is_key("nhr_eq", M)) andalso
        (not maps:is_key("nhr_map", M)) andalso
        (not maps:is_key("nhr_ar", M)) andalso
        (not maps:is_key("nhr_badcall", M)) andalso
        maps:is_key("nhr_dot", M) andalso
        (not maps:is_key("nhr_axpy", M))) of
        true -> true;
        false -> error("x64 selftest: no-heap-regs hardening regression")
    end.

%% Shared AIR-L fixture exercising exact-width volatile load/store, hardware I/O fences, and legacy fences.
xa_be_x64_mmio_selftest_src() ->
    "(air-module mmio_be_st\n     (func mmio_rw32 ((p ptr) (v i32)) -> (i64)\n       (attrs (effects read write sync) (caps))\n       (block entry ((p ptr) (v i32))\n         (l.store.vol (type i32) p (i 4) v)\n         (l.fence io-rel)\n         (= (r32 i32) (l.load.vol (type i32) p (i 0)))\n         (= (r64 i64) (l.zext (type i64) r32))\n         (l.fence (ord io-acq))\n         (ret r64)))\n     (func mmio_rw64 ((p ptr) (v0 i64) (v1 i64)) -> (i64)\n       (attrs (effects read write sync) (caps))\n       (block entry ((p ptr) (v0 i64) (v1 i64))\n         (l.store.vol (type i64) p (i 0) v0)\n         (l.store.vol (type i64) p (i 8) v1)\n         (l.fence (attr ordering \"io-seq\"))\n         (= (d0 i64) (l.load.vol (type i64) p (i 0)))\n         (= (d1 i64) (l.load.vol (type i64) p (i 0)))\n         (ret d1)))\n     (func mmio_pair64 ((p ptr)) -> (i64)\n       (attrs (effects read sync) (caps))\n       (block entry ((p ptr))\n         (= (a i64) (l.load.vol (type i64) p (i 0)))\n         (= (b i64) (l.load.vol (type i64) p (i 8)))\n         (= (s i64) (l.add a b))\n         (ret s)))\n     (func fence_legacy ((p ptr)) -> (i64)\n       (attrs (effects write sync) (caps))\n       (block entry ((p ptr))\n         (l.fence (ord sc))\n         (l.fence (ord acq))\n         (l.fence (ord rel))\n         (ret (i 0)))))".

%% Count non-rbp x86-64 loads (`op 2`) or stores (`op 3`/`142`) in an IR list for MMIO preservation checks.
% local
xa_be_x64_st_nonfp_mem_cnt(Ir, StoreP, N) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> N;
        false ->
            Ins = al_car(Ir),
            Op = al_car(Ins),
            Hit = case al_truthy(StoreP) of
                true -> (((Op =:= 3) orelse (Op =:= 142)) andalso (not (al_nth(1, Ins) =:= 5)));
                false -> ((Op =:= 2) andalso (not (al_nth(2, Ins) =:= 5)))
            end,
            xa_be_x64_st_nonfp_mem_cnt(
                al_cdr(Ir),
                StoreP,
                case al_truthy(Hit) of
                    true -> al_wrap((N + 1));
                    false -> N
                end
            )
    end.

%% Collect opcode-186 fence kinds in order from an x86-64 IR list.
% local
xa_be_x64_st_fence_kinds(Ir, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Ir)) andalso (al_car(al_car(Ir)) =:= 186)) of
            true -> xa_be_x64_st_fence_kinds(al_cdr(Ir), al_cons(al_nth(1, al_car(Ir)), Acc));
            false -> xa_be_x64_st_fence_kinds(al_cdr(Ir), Acc)
        end
    end.

%% Verify x86-64 lowering, peephole preservation, encoding, and sanity checks for volatile MMIO ops and op 186 fences.
xa_be_x64_mmio_selftest() ->
    Pr = xa_air_parse_str(xa_be_x64_mmio_selftest_src()),
    Full = case al_truthy(al_car(Pr)) of
        true -> xa_be_x64_compile_mod(al_cdr(Pr), #{}, xa_cmod_new(), nil);
        false -> xa_air_err("mmio parse")
    end,
    Fast = case al_truthy(al_car(Pr)) of
        true -> xa_be_x64_compile_mod(al_cdr(Pr), #{}, xa_cmod_new(), true);
        false -> xa_air_err("mmio parse")
    end,
    Fi = case al_truthy(xa_air_err_p(Full)) of
        true -> nil;
        false -> al_nth(0, al_cdr(Full))
    end,
    Ai = case al_truthy(xa_air_err_p(Fast)) of
        true -> nil;
        false -> al_nth(0, al_cdr(Fast))
    end,
    Rw32 = case (Fi =:= nil orelse Fi =:= []) of
        true -> nil;
        false -> al_nth(0, Fi)
    end,
    Rw64 = case (Fi =:= nil orelse Fi =:= []) of
        true -> nil;
        false -> al_nth(1, Fi)
    end,
    Rw64P = case (Rw64 =:= nil orelse Rw64 =:= []) of
        true -> nil;
        false -> xa_peephole_o2(Rw64)
    end,
    Leg = case (Fi =:= nil orelse Fi =:= []) of
        true -> nil;
        false -> al_nth(3, Fi)
    end,
    case ((not al_truthy(xa_air_err_p(Full))) andalso
        (not al_truthy(xa_air_err_p(Fast))) andalso
        al_truthy(xa_be_x64_st_has_op_p(Rw32, 136)) andalso
        al_truthy(xa_be_x64_st_has_op_p(Rw32, 135)) andalso
        (not al_truthy(xa_be_x64_st_has_op_p(Rw32, 73))) andalso
        (xa_be_x64_st_fence_kinds(Rw32, nil) =:= [1, 0]) andalso
        (xa_be_x64_st_fence_kinds(al_nth(0, Ai), nil) =:= [1, 0]) andalso
        (xa_be_x64_st_fence_kinds(Rw64, nil) =:= [2]) andalso
        (xa_be_x64_st_nonfp_mem_cnt(Rw64, true, 0) =:= 2) andalso
        (xa_be_x64_st_nonfp_mem_cnt(Rw64, nil, 0) =:= 2) andalso
        (xa_be_x64_st_nonfp_mem_cnt(Rw64P, nil, 0) =:= 2) andalso
        al_truthy(xa_be_x64_st_has_op_p(Leg, 73)) andalso
        al_null(xa_be_x64_st_fence_kinds(Leg, nil)) andalso
        (xa_op_id("fence") =:= 186) andalso
        (xa_inst_size([186, 0], 0) =:= 3) andalso
        (xa_inst_size_opts([186, 2], 0, true) =:= 3) andalso
        (xa_enc_inst_raw([186, 0], 0, #{}, nil) =:= [xa_pk3(15, 174, 232)]) andalso
        (xa_enc_inst_raw([186, 1], 0, #{}, nil) =:= [xa_pk3(15, 174, 248)]) andalso
        (xa_enc_inst_raw([186, 2], 0, #{}, nil) =:= [xa_pk3(15, 174, 240)]) andalso
        (xa_gas_inst([186, 0]) =:= "  lfence\n") andalso
        (xa_gas_inst([186, 1]) =:= "  sfence\n") andalso
        (xa_gas_inst([186, 2]) =:= "  mfence\n") andalso
        al_null(xa_be_x64_chk_one_inst([186, 0], 0, nil)) andalso
        al_null(xa_be_x64_chk_one_inst([186, 1], 0, nil)) andalso
        al_null(xa_be_x64_chk_one_inst([186, 2], 0, nil)) andalso
        (not al_null(xa_be_x64_chk_one_inst([186, 3], 0, nil))) andalso
        al_null(xa_be_x64_chk_one_inst([184, 0, 1], 0, nil)) andalso
        al_null(xa_be_x64_chk_one_inst([185, 8, 1], 0, nil)) andalso
        (xa_inst_size([184, 0, 1], 0) =:= 4) andalso
        (xa_inst_size([185, 8, 1], 0) =:= 5)) of
        true -> true;
        false -> error("x64 selftest: MMIO volatile load/store and op 186 fence regression")
    end.

%% Verify exact CFG-sound CRF `cs -> r11` demotion across positive (loop, disjoint r11, dead-before-call)
%% and negative (live-across-call, live-on-entry, r11 overlap, dead-write clobber, same-ins, mov-ripr) shapes.
xa_be_x64_crf_demote_selftest() ->
    Kept = [al_cons(-16, 3)],
    PLoop = [
        [0, "f1"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [1, 3, 7],
        [0, 1],
        [23, 0, 3],
        [12, 6, 1],
        [28, 6, 6],
        [5, "g", 1],
        [14, 11, 7, 8],
        [2, 0, 11, 0],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    PCall = [
        [0, "f2"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [148, 3, 7, 6, 0, 0],
        [3, 3, 8, 0],
        [9, "xfn_cal"],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    NCall = [
        [0, "f3"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [1, 3, 7],
        [9, "xfn_cal"],
        [23, 0, 3],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    NEnt = [
        [0, "f4"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [23, 0, 3],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    NOvl = [
        [0, "f5"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [1, 3, 7],
        [1, 11, 6],
        [23, 0, 3],
        [23, 0, 11],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    NDwcs = [
        [0, "f6"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [1, 11, 6],
        [4, 3, 9],
        [1, 0, 11],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    NDw11 = [
        [0, "f7"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [1, 3, 7],
        [4, 11, 9],
        [1, 0, 3],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    NBoth = [
        [0, "f8"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [1, 11, 7],
        [1, 3, 11],
        [1, 0, 3],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    NRipr = [
        [0, "f9"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [1, 3, 7],
        [17, "xg", 3],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    R1 = xa_be_x64_crf_demote_loop(PLoop, Kept, #{}, nil),
    R2 = xa_be_x64_crf_demote_loop(PCall, Kept, #{}, nil),
    case (al_null(al_cdr(R1)) andalso
        (al_nth(6, al_car(R1)) =:= [1, 11, 7]) andalso
        (al_nth(8, al_car(R1)) =:= [23, 0, 11]) andalso
        al_null(al_cdr(R2)) andalso
        (al_nth(6, al_car(R2)) =:= [148, 11, 7, 6, 0, 0]) andalso
        (al_nth(7, al_car(R2)) =:= [3, 11, 8, 0]) andalso
        (al_cdr(xa_be_x64_crf_demote_loop(NCall, Kept, #{}, nil)) =:= Kept) andalso
        (al_cdr(xa_be_x64_crf_demote_loop(NEnt, Kept, #{}, nil)) =:= Kept) andalso
        (al_cdr(xa_be_x64_crf_demote_loop(NOvl, Kept, #{}, nil)) =:= Kept) andalso
        (al_cdr(xa_be_x64_crf_demote_loop(NDwcs, Kept, #{}, nil)) =:= Kept) andalso
        (al_cdr(xa_be_x64_crf_demote_loop(NDw11, Kept, #{}, nil)) =:= Kept) andalso
        (al_cdr(xa_be_x64_crf_demote_loop(NBoth, Kept, #{}, nil)) =:= Kept) andalso
        (al_cdr(xa_be_x64_crf_demote_loop(NRipr, Kept, #{}, nil)) =:= Kept)) of
        true -> true;
        false -> error("x64 selftest: CRF cs->r11 demotion regression")
    end.

%% Fixture: a framed allocation-free leaf after the forward peephole folded its epilogue reloads of the never-written
%% `r12`/`r13`, behind a prologue `push-i hdr`. It saves `rbx` (reloaded), `r12`, `r13` and a scratch `rbx` copy at
%% `-56` (never read), then guard-traps to rt_err_i64_val.
% local
xa_be_x64_st_dss_nhr_ir(Hdr) ->
    [
        [0, "f_nhr"],
        [18, 5],
        [1, 5, 4],
        [20, Hdr],
        [12, 4, 56],
        [3, 5, -16, 3],
        [3, 5, -40, 12],
        [3, 5, -48, 13],
        [3, 5, -56, 3],
        [13, 6, 7],
        [5, "ne", 1],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21],
        [0, 1],
        [1, 7, 6],
        [9, "rt_err_i64_val"],
        [75]
    ].

%% Dead-slot-store elimination over xa-be-x64-st-dss-nhr-ir `hdr`: the kept-store flags of slots -40, -48 and -56.
% local
xa_be_x64_st_dss_nhr_kept(Hdr) ->
    Ir = xa_be_x64_st_dss_nhr_ir(Hdr),
    Out = xa_be_x64_dss_filter(Ir, -8, -1000000000, xa_be_x64_dss_scan(Ir, #{}), nil),
    [
        xa_be_x64_ir_has_exact_op_p(Out, [3, 5, -40, 12]),
        xa_be_x64_ir_has_exact_op_p(Out, [3, 5, -48, 13]),
        xa_be_x64_ir_has_exact_op_p(Out, [3, 5, -56, 3])
    ].

%% Selftest: dead-slot-store elimination keeps the `r12`/`r13` save slots a no-heap-regs header declares (an error trap
%% makes rt_restore_heap_regs reload them, so dropping a save leaves it loading stale stack bytes into r12/r13), drops
%% them under a plain `push-i 0` header, drops dead local emergency scratch saves even with variadic GC-slot `lea` or
%% another block's `movsd` scratch reuse, and still bails on `lea` into `[safe-slot-min, gc-floor)`.
xa_be_x64_dss_nhr_selftest() ->
    EmgIr = [
        [0, "f_emg"],
        [18, 5],
        [1, 5, 4],
        [20, 2],
        [12, 4, 48],
        [3, 5, -48, 1],
        [1, 1, 7],
        [3, 5, -40, 1],
        [2, 1, 5, -48],
        [3, 5, -48, 1],
        [1, 1, 6],
        [3, 5, -32, 1],
        [2, 1, 5, -48],
        [14, 6, 5, -24],
        [4, 7, 1],
        [9, "rt_b_string_append"],
        [0, 9],
        [96, 5, -48, 0],
        [95, 0, 5, -48],
        [2, 0, 5, -40],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    EmgOut = xa_be_x64_liveness_opt_r3(EmgIr, nil, nil, nil, -1000000000, nil),
    DssGcLea = xa_be_x64_dss_scan_ex([[14, 6, 5, -24], [3, 5, -48, 1], [21]], -24, -1000000000, #{}),
    DssRawLea = xa_be_x64_dss_scan_ex([[14, 6, 5, -48], [3, 5, -48, 1], [21]], -24, -1000000000, #{}),
    DssFr = al_vec([
        'x64-frame',
        true,
        nil,
        4,
        0,
        5,
        0,
        nil,
        nil,
        #{},
        -80,
        -96,
        -112,
        -128,
        144,
        144,
        #{},
        nil,
        #{},
        nil,
        0,
        0,
        #{},
        0,
        0,
        #{},
        nil,
        0,
        true
    ]),
    DssCatchStr = xa_be_x64_dead_slot_stores(
        [
            [0, "f_dss_catch_s"],
            [3, 5, -56, 3],
            [15, 0, ".Lh"],
            [9, "xfn_risky"],
            [7, ".Lok"],
            [0, ".Lok"],
            [21],
            [0, ".Lh"],
            [2, 0, 5, -56],
            [21]
        ],
        DssFr,
        -1000000000,
        nil
    ),
    DssCatchInt = xa_be_x64_dead_slot_stores(
        [
            [0, "f_dss_catch_i"],
            [3, 5, -56, 3],
            [15, 0, 7],
            [9, "xfn_risky"],
            [7, 8],
            [0, 8],
            [21],
            [0, 7],
            [2, 0, 5, -56],
            [21]
        ],
        DssFr,
        -1000000000,
        nil
    ),
    DssCfgDead = xa_be_x64_dead_slot_stores(
        [
            [0, "f_dss_cfg_dead"],
            [3, 5, -56, 3],
            [7, ".Lb1"],
            [0, ".Lb1"],
            [3, 5, -56, 1],
            [2, 0, 5, -56],
            [21]
        ],
        DssFr,
        -1000000000,
        nil
    ),
    DssUfr = al_vec([
        'x64-frame',
        nil,
        nil,
        0,
        0,
        0,
        0,
        ["rbx", "r14", "r15"],
        [["rbx" | -16], ["r14" | -24], ["r15" | -32]],
        #{},
        -48,
        -64,
        -80,
        -96,
        96,
        104,
        #{},
        nil,
        #{},
        nil,
        0,
        0,
        #{},
        0,
        8,
        #{},
        nil,
        0,
        true
    ]),
    DssTrap = xa_be_x64_dead_slot_stores(
        [
            [0, "f_dss_trap"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [12, 4, 96],
            [3, 5, -16, 3],
            [3, 5, -24, 14],
            [3, 5, -32, 15],
            [3, 5, -40, 1],
            [70, 3, 528],
            [9, "rt_err_type"],
            [75]
        ],
        DssUfr,
        -1000000000,
        nil
    ),
    case ((xa_be_x64_st_dss_nhr_kept(1515870806) =:= [true, true, nil]) andalso
        (xa_be_x64_st_dss_nhr_kept(1515870800) =:= [true, nil, nil]) andalso
        (xa_be_x64_st_dss_nhr_kept(1515870726) =:= [nil, true, nil]) andalso
        (xa_be_x64_st_dss_nhr_kept(0) =:= [nil, nil, nil]) andalso
        (not al_truthy(xa_be_x64_ir_has_exact_op_p(EmgOut, [3, 5, -48, 1]))) andalso
        (not al_truthy(xa_be_x64_ir_has_exact_op_p(EmgOut, [2, 1, 5, -48]))) andalso
        (not (DssGcLea =:= bail)) andalso
        (DssRawLea =:= bail) andalso
        al_truthy(xa_be_x64_ir_has_exact_op_p(DssCatchStr, [3, 5, -56, 3])) andalso
        al_truthy(xa_be_x64_ir_has_exact_op_p(DssCatchInt, [3, 5, -56, 3])) andalso
        (not al_truthy(xa_be_x64_ir_has_exact_op_p(DssCfgDead, [3, 5, -56, 3]))) andalso
        al_truthy(xa_be_x64_ir_has_exact_op_p(DssCfgDead, [3, 5, -56, 1])) andalso
        al_truthy(xa_be_x64_ir_has_exact_op_p(DssTrap, [3, 5, -16, 3])) andalso
        al_truthy(xa_be_x64_ir_has_exact_op_p(DssTrap, [3, 5, -24, 14])) andalso
        al_truthy(xa_be_x64_ir_has_exact_op_p(DssTrap, [3, 5, -32, 15])) andalso
        (not al_truthy(xa_be_x64_ir_has_exact_op_p(DssTrap, [3, 5, -40, 1])))) of
        true -> true;
        false -> error("x64 selftest: dead-slot-store / emergency-scratch liveness regression failed")
    end.

%% Golden SIB vector move encodings `(ins . hex)` (xa-enc-vsib-raw): rbp / r13 bases at disp 0 keep a disp8 0, rsp /
%% r12 bases and r12 / r13 indexes, REX.R/X/B and VEX ~R/~X/~B, disp8 and disp32, both SSE and both VEX.256 kinds.
% local
xa_be_x64_st_vsib_golden() ->
    [
        al_cons([210, 0, 0, 1, 0, 0, 0], "660f100408"),
        al_cons([210, 15, 5, 1, 0, 0, 0], "66440f107c0d00"),
        al_cons([210, 0, 13, 0, 0, 0, 1], "f3410f6f440500"),
        al_cons([210, 8, 13, 12, -129, 3, 1], "f3470f6f84e57fffffff"),
        al_cons([211, 4, 0, 7, 127, 3, 0], "660f117cc47f"),
        al_cons([211, 12, 13, 15, 128, 0, 3], "c4017e7fbc2c80000000"),
        al_cons([210, 0, 0, 1, 0, 0, 2], "c4e17d100408")
    ].

%% True when every golden case of `gs` passes the MIR checker and encodes to its bytes at its size-table length.
% local
xa_be_x64_st_vsib_golden_ok(Gs) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Chs = xa_enc_inst_raw(al_car(al_car(Gs)), 0, #{}, nil),
            ((xa_chunks_to_hex_safe(lists:reverse(Chs)) =:= al_cdr(al_car(Gs))) andalso
                (xa_inst_size(al_car(al_car(Gs)), 0) =:= xa_enc_chunks_len(Chs, 0)) andalso
                al_null(xa_be_x64_chk_one_inst(al_car(al_car(Gs)), 0, nil)))
        end) of
            true -> xa_be_x64_st_vsib_golden_ok(al_cdr(Gs));
            false -> nil
        end
    end.

%% Size-table mismatches (from `bad`) over encodings n..16127 of the SIB vector move matrix: bases {rax, rbp, rsp, r8,
%% r12, r13} x indexes {rax, rcx, rbp, r8, r12, r13} x xmm {0, 7, 8, 15} x scales {1, 8} x displacements {0, 8, 127,
%% 128, -128, -129, 4096} x kinds 0..3 x load / store.
% local
xa_be_x64_st_vsib_matrix(N, Bad) ->
    case (N >= 16128) of
        true -> Bad;
        false ->
            Q1 = al_wrap(al_div(N, 6)),
            Q2 = al_wrap(al_div(Q1, 6)),
            Q3 = al_wrap(al_div(Q2, 4)),
            Q4 = al_wrap(al_div(Q3, 2)),
            Q5 = al_wrap(al_div(Q4, 7)),
            B = al_nth(al_mod(N, 6), [0, 5, 4, 8, 12, 13]),
            I = al_nth(al_mod(Q1, 6), [0, 1, 5, 8, 12, 13]),
            X = al_nth(al_mod(Q2, 4), [0, 7, 8, 15]),
            Sc = al_wrap((3 * al_mod(Q3, 2))),
            D = al_nth(al_mod(Q4, 7), [0, 8, 127, 128, -128, -129, 4096]),
            K = al_mod(Q5, 4),
            Ins = case (al_wrap(al_div(Q5, 4)) =:= 0) of
                true -> [210, X, B, I, D, Sc, K];
                false -> [211, B, I, X, D, Sc, K]
            end,
            xa_be_x64_st_vsib_matrix(
                al_wrap((N + 1)),
                case (xa_inst_size(Ins, 0) =:= xa_enc_chunks_len(xa_enc_inst_raw(Ins, 0, #{}, nil), 0)) of
                    true -> Bad;
                    false -> al_wrap((Bad + 1))
                end
            )
    end.

%% Vector address selection (xa-be-x64-v-mem-addr) over vregs b (r13), i (r12), sp (rsp) and a spilled s: `(base idx
%% disp sc)` with the scratch-r11 load it emits, or nil when the address needs the slow path.
% local
xa_be_x64_st_vsib_addr(Ob, Oo, Ext) ->
    Fr = al_vec([
        'x64-frame',
        nil,
        nil,
        0,
        0,
        0,
        0,
        nil,
        nil,
        #{},
        -16,
        -24,
        -32,
        -40,
        48,
        48,
        #{},
        nil,
        #{},
        nil,
        0,
        0,
        #{},
        0,
        0,
        #{}
    ]),
    Vm = al_put(al_put(al_put(al_put(#{}, "s", 3), "sp", 2), "i", 1), "b", 0),
    Lm = al_put(al_put(al_put(al_put(#{}, 3, ['gc-slot', 2]), 2, "rsp"), 1, "r12"), 0, "r13"),
    Ad = xa_be_x64_v_mem_addr(Ob, Oo, Ext, Lm, Vm, Fr, [nil, nil, xa_cmod_new()]),
    case (Ad =:= nil orelse Ad =:= []) of
        true -> nil;
        false -> [al_nth(0, Ad), al_nth(1, Ad), al_nth(2, Ad), al_nth(3, Ad), al_nth(0, al_nth(4, Ad))]
    end.

%% AIR fixture for the vector offset fold (xa-be-x64-vsib-fold-fn): o and p fold into their vector uses, q keeps a
%% non-vector use and r is returned, so both stay.
% local
xa_be_x64_st_vsib_fold_src() ->
    "(air-module vf\n     (func vf ((b val) (x i64) (y i64)) -> (i64)\n       (attrs (effects read write) (caps))\n       (block entry ((b val) (x i64) (y i64))\n         (= (o i64) (l.add x (i 24)))\n         (= (p i64) (l.sub x (i 8)))\n         (= (q i64) (l.add (i 16) y))\n         (= (r i64) (l.add y (i 8)))\n         (= (v (v f64 2)) (v.load (type (v f64 2)) b o))\n         (v.store (type (v f64 2)) b p v)\n         (= (w (v f64 2)) (v.load (type (v f64 2)) b q))\n         (= (z i64) (l.add r q))\n         (ret z))))".

%% Selftest of the SIB vector moves 210 / 211: golden encodings, the size table over the whole encoding matrix, MIR
%% checker rejections (rsp index, kind, scale), address selection (swap, spill, displacement limits) and the fold.
xa_be_x64_vsib_selftest() ->
    Pr = xa_air_parse_str(xa_be_x64_st_vsib_fold_src()),
    Fn0 = case al_truthy(al_car(Pr)) of
        true -> al_car(xa_air_mod_funcs(al_cdr(Pr)));
        false -> nil
    end,
    Fn1 = case (Fn0 =:= nil orelse Fn0 =:= []) of
        true -> nil;
        false -> xa_be_x64_vsib_fold_fn(Fn0)
    end,
    Ins1 = case (Fn1 =:= nil orelse Fn1 =:= []) of
        true -> nil;
        false -> xa_air_blk_insts(al_at(xa_air_fn_blocks(Fn1), 0))
    end,
    Vt1 = case (Fn1 =:= nil orelse Fn1 =:= []) of
        true -> nil;
        false -> xa_air_fn_valtbl(Fn1)
    end,
    case (al_truthy(xa_be_x64_st_vsib_golden_ok(xa_be_x64_st_vsib_golden())) andalso
        (xa_be_x64_st_vsib_matrix(0, 0) =:= 0) andalso
        (not al_null(xa_be_x64_chk_one_inst([210, 0, 8, 4, 0, 0, 0], 0, nil))) andalso
        (not al_null(xa_be_x64_chk_one_inst([211, 8, 4, 0, 0, 0, 1], 0, nil))) andalso
        (not al_null(xa_be_x64_chk_one_inst([210, 0, 8, 1, 0, 0, 4], 0, nil))) andalso
        (not al_null(xa_be_x64_chk_one_inst([211, 8, 1, 0, 0, 4, 0], 0, nil))) andalso
        (xa_be_x64_st_vsib_addr([var, "b"], [var, "i"], nil) =:= [13, 12, 0, 0, nil]) andalso
        (xa_be_x64_st_vsib_addr([var, "b"], [var, "i"], [['imm-i', -129]]) =:= [13, 12, -129, 0, nil]) andalso
        (xa_be_x64_st_vsib_addr([var, "b"], [var, "sp"], nil) =:= [4, 13, 0, 0, nil]) andalso
        (xa_be_x64_st_vsib_addr([var, "s"], [var, "i"], [['imm-i', 8]]) =:= [11, 12, 8, 0, [[2, 11, 5, -32]]]) andalso
        (xa_be_x64_st_vsib_addr([var, "b"], ['imm-i', 4096], nil) =:= [13, -1, 4096, 0, nil]) andalso
        al_null(xa_be_x64_st_vsib_addr([var, "b"], ['imm-i', 4294967296], nil)) andalso
        al_null(xa_be_x64_st_vsib_addr([var, "b"], [var, "i"], [['imm-i', 2147483648]])) andalso
        al_null(xa_be_x64_st_vsib_addr([var, "s"], [var, "s"], nil)) andalso
        (not (Ins1 =:= nil orelse Ins1 =:= [])) andalso
        (al_len(Ins1) =:= 6) andalso
        (al_cdr(xa_air_inst_args(al_at(Ins1, 2))) =:= [[var, "b"], [var, "x"], ['imm-i', 24]]) andalso
        (al_cdr(xa_air_inst_args(al_at(Ins1, 3))) =:= [[var, "b"], [var, "x"], [var, "v"], ['imm-i', -8]]) andalso
        (al_cdr(xa_air_inst_args(al_at(Ins1, 4))) =:= [[var, "b"], [var, "q"]]) andalso
        al_null(xa_air_v_val_entry("o", Vt1)) andalso
        (al_nth(4, xa_air_v_val_entry("z", Vt1)) =:= 5)) of
        true -> true;
        false -> error("x64 selftest: SIB vector move (210 / 211) encoding, selection or offset fold regression")
    end.

%% AIR fixture of the 256-bit `f64` lowerings the dual-width loop vectorizer emits: loads, broadcasts of a parameter and
%% of an immediate, `v.sub`, `v.div`, `v.sqrt`, `v.mul`, a store, `v.zeroupper`, and the `avx2-fma` CPU select.
% local
xa_be_x64_st_avx2_src() ->
    "(air-module avx2_ops (attrs privileged)\n     (func t_v4 ((p ptr) (k f64)) -> (i64)\n       (attrs (effects read write sync) noguard)\n       (block b0 ((p ptr) (k f64))\n         (= (h b1) (l.cpu.has (sym avx2-fma)))\n         (= (a (vec f64 4)) (v.load (type (vec f64 4)) p (i 0)))\n         (= (b (vec f64 4)) (v.load (type (vec f64 4)) p (i 32)))\n         (= (c (vec f64 4)) (v.broadcast (type (vec f64 4)) k))\n         (= (d (vec f64 4)) (v.broadcast (type (vec f64 4)) (f 0.5)))\n         (= (e (vec f64 4)) (v.sub a b))\n         (= (f (vec f64 4)) (v.div e c))\n         (= (g (vec f64 4)) (v.sqrt f))\n         (= (q (vec f64 4)) (v.mul g d))\n         (v.store (type (vec f64 4)) p (i 64) q)\n         (v.zeroupper)\n         (= (r i64) (l.zext (type i64) h))\n         (ret r))))".

%% True when some IR list of `irs` contains opcode `op`.
% local
% -spec xa_be_x64_st_irs_op_p(any(), integer()) -> any().
xa_be_x64_st_irs_op_p(Irs, Op) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_ir_has_op_p(al_car(Irs), Op)) of
            true -> true;
            false -> xa_be_x64_st_irs_op_p(al_cdr(Irs), Op)
        end
    end.

%% True when IR list `ir` loads the cached `rt_has_avx2_fma` flag into a GPR (`(16 r "rt_has_avx2_fma")`).
% local
xa_be_x64_st_avx2_flag_p(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ir)) andalso
            (al_car(al_car(Ir)) =:= 16) andalso
            (al_nth(2, al_car(Ir)) =:= "rt_has_avx2_fma")) of
            true -> true;
            false -> xa_be_x64_st_avx2_flag_p(al_cdr(Ir))
        end
    end.

%% Golden encodings `(ins . hex)` of the 256-bit `vsubpd` / `vdivpd` (VEX.256 66 0F 5C / 5E) and `vsqrtpd` (51) forms,
%% low and high registers (VEX ~R / ~X / ~B), each equal to the GNU as encoding of the same instruction.
% local
xa_be_x64_st_avx2_golden() ->
    [
        al_cons([212, 0, 1, 2], "c4e1755cc2"),
        al_cons([212, 8, 9, 10], "c441355cc2"),
        al_cons([213, 15, 0, 15], "c4417d5eff"),
        al_cons([213, 3, 12, 4], "c4e11d5edc"),
        al_cons([214, 0, 1], "c4e17d51c1"),
        al_cons([214, 12, 9], "c4417d51e1"),
        al_cons([214, 2, 15], "c4c17d51d7")
    ].

%% The loop self-test fixtures of xa-air-opt-lv-st-ms-src after the loop pass (dual-width `f64` rewrites), or nil.
% local
xa_be_x64_st_avx2_loop_mod() ->
    Pr = xa_air_parse_str(("(air-module lv_st (attrs privileged)\n" ++ (xa_air_opt_lv_st_ms_src() ++ ")\n"))),
    case al_truthy(al_car(Pr)) of
        true -> xa_air_opt_loop_mod(al_cdr(Pr));
        false -> nil
    end.

%% Address forms (xa-be-x64-v-mem-form) of `(bg og b-var otag oimm d0)` cases and their expected forms: every form, a
%% spilled base and offset (the dual-width compile crash), an rsp pair, a non-variable spilled base and displacements
%% outside the signed 32-bit range.
% local
xa_be_x64_st_avx2_forms() ->
    [
        al_cons([0, -1, true, 'imm-i', 8, 0], imm),
        al_cons([-1, -1, true, 'imm-i', 8, 0], 'imm-r11'),
        [[-1, -1, nil, 'imm-i', 8, 0]],
        al_cons([0, 1, true, var, nil, 0], sib),
        al_cons([0, 4, true, var, nil, 0], 'sib-swap'),
        [[4, 4, true, var, nil, 0]],
        al_cons([-1, 1, true, var, nil, 0], b11),
        al_cons([-1, 4, true, var, nil, 0], 'b11-swap'),
        [[-1, 1, nil, var, nil, 0]],
        al_cons([0, -1, true, var, nil, 0], o11),
        [[-1, -1, true, var, nil, 0]],
        [[0, 1, true, var, nil, 2147483648]],
        [[0, -1, true, 'imm-i', 2147483648, 0]],
        [[0, 1, true, 'imm-f', nil, 0]]
    ].

%% True when every case of `cs` (xa-be-x64-st-avx2-forms) gets its expected address form.
% local
xa_be_x64_st_avx2_forms_ok(Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> true;
        false -> case al_truthy(begin
            A = al_car(al_car(Cs)),
            (xa_be_x64_v_mem_form(
            al_nth(0, A),
            al_nth(1, A),
            al_nth(2, A),
            al_nth(3, A),
            al_nth(4, A),
            al_nth(5, A)
        ) =:= al_cdr(al_car(Cs)))
        end) of
            true -> xa_be_x64_st_avx2_forms_ok(al_cdr(Cs));
            false -> nil
        end
    end.

%% AIR fixture for the synthetic-allocation checks of xa-be-x64-st-avx2-unlowered: a 256-bit load, `f64` broadcast, add
%% and store, a 128-bit load and a 256-bit `i64` broadcast.
% local
xa_be_x64_st_avx2_alloc_src() ->
    "(air-module avx2_alloc (attrs privileged)\n     (func t_al ((p ptr) (q ptr) (o i64) (k f64)) -> ()\n       (attrs (effects read write) noguard)\n       (block b0 ((p ptr) (q ptr) (o i64) (k f64))\n         (= (a (vec f64 4)) (v.load (type (vec f64 4)) p o))\n         (= (b (vec f64 4)) (v.broadcast (type (vec f64 4)) k))\n         (= (c (vec f64 4)) (v.add a b))\n         (v.store (type (vec f64 4)) q o c)\n         (= (h (vec f64 2)) (v.load (type (vec f64 2)) p o))\n         (= (n (vec f64 4)) (v.min a c))\n         (= (m (vec i64 4)) (v.broadcast (type (vec i64 4)) o))\n         (= (g (vec i8 32)) (v.broadcast (type (vec i8 32)) o))\n         (= (e (vec f32 8)) (v.broadcast (type (vec f32 8)) (f 1.5)))\n         (ret))))".

%% Name -> vreg id map giving the names of `ns` the ids i, i + 1, ... in order.
% local
% -spec xa_be_x64_st_avx2_vmap(any(), integer(), any()) -> any().
xa_be_x64_st_avx2_vmap(Ns, I, M) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> M;
        false -> xa_be_x64_st_avx2_vmap(al_cdr(Ns), al_wrap((I + 1)), al_put(M, al_car(Ns), I))
    end.

%% Location map (vreg id -> location) of the fixture's values p q o k a b c h n m g e (ids 0..11) from `locs`, nil
%% entries left unallocated.
% local
% -spec xa_be_x64_st_avx2_locs(any(), integer(), any()) -> any().
xa_be_x64_st_avx2_locs(Locs, I, M) ->
    case (Locs =:= nil orelse Locs =:= []) of
        true -> M;
        false -> case al_null(al_car(Locs)) of
            true -> xa_be_x64_st_avx2_locs(al_cdr(Locs), al_wrap((I + 1)), M);
            false -> xa_be_x64_st_avx2_locs(al_cdr(Locs), al_wrap((I + 1)), al_put(M, I, al_car(Locs)))
        end
    end.

%% Which fixture instructions (indexes 0..8) xa-be-x64-wide-inst-bad-p reports under the locations `locs`, as a list
%% of booleans.
% local
xa_be_x64_st_avx2_bad(Insts, Valtbl, Vmap, Locs) ->
    xa_be_x64_st_avx2_bad_go(Insts, Valtbl, Vmap, xa_be_x64_st_avx2_locs(Locs, 0, #{}), 8, nil).

%% Reports of fixture instructions 0..k under the location map `lm`, consed onto `acc` in index order.
% local
% -spec xa_be_x64_st_avx2_bad_go(any(), any(), any(), any(), integer(), any()) -> any().
xa_be_x64_st_avx2_bad_go(Insts, Valtbl, Vmap, Lm, K, Acc) ->
    case (K < 0) of
        true -> Acc;
        false ->
            xa_be_x64_st_avx2_bad_go(
                Insts,
                Valtbl,
                Vmap,
                Lm,
                al_wrap((K - 1)),
                al_cons(xa_be_x64_wide_inst_bad_p(al_at(Insts, K), Valtbl, Vmap, Lm), Acc)
            )
    end.

%% Synthetic-allocation checks of the AVX2 dual-width fallback test (xa-be-x64-wide-inst-bad-p): with everything in
%% registers only the 256-bit min (no dual-width arm emits one) and the `f32` splat of a literal are reported; a load
%% whose base and offset both sit in stack slots is reported while one spilled address operand (loaded into r11) is
%% not; an `i64` splat lowers from a register or a slot (through r11) but a `u8` splat only from a register; a spilled
%% 256-bit result or operand and an unallocated stored value are reported; a 128-bit load never is. Returns the
%% failure list.
% local
xa_be_x64_st_avx2_unlowered() ->
    Pr = xa_air_parse_str(xa_be_x64_st_avx2_alloc_src()),
    Fn = case al_truthy(al_car(Pr)) of
        true -> al_car(xa_air_mod_funcs(al_cdr(Pr)));
        false -> nil
    end,
    Insts = case (Fn =:= nil orelse Fn =:= []) of
        true -> nil;
        false -> xa_air_blk_insts(al_at(xa_air_fn_blocks(Fn), 0))
    end,
    Vt = case (Fn =:= nil orelse Fn =:= []) of
        true -> nil;
        false -> xa_air_fn_valtbl(Fn)
    end,
    Vm = xa_be_x64_st_avx2_vmap(["p", "q", "o", "k", "a", "b", "c", "h", "n", "m", "g", "e"], 0, #{}),
    Rs = ["rdi", "rsi", "rdx", "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"],
    Sl0 = ['raw-slot', 0],
    Sl1 = ['raw-slot', 1],
    Sl2 = ['raw-slot', 2, simd],
    case (Insts =:= nil orelse Insts =:= []) of
        true -> ['avx2-alloc-parse'];
        false ->
            _Th1 = nil,
            _Th2 = al_cons(case al_truthy(xa_be_x64_st_avx2_forms_ok(xa_be_x64_st_avx2_forms())) of
    true -> nil;
    false -> ['avx2-mem-forms']
end, _Th1),
            _Th3 = al_cons(case (xa_be_x64_st_avx2_bad(Insts, Vt, Vm, Rs) =:= [nil, nil, nil, nil, nil, true, nil, nil, true]) of
    true -> nil;
    false -> ['avx2-alloc-regs']
end, _Th2),
            _Th4 = al_cons(case (xa_be_x64_st_avx2_bad(
    Insts,
    Vt,
    Vm,
    [Sl0, "rsi", Sl1, "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"]
) =:= [true, nil, nil, nil, nil, true, nil, true, true]) of
    true -> nil;
    false -> ['avx2-alloc-both-spilled']
end, _Th3),
            _Th5 = al_cons(case (xa_be_x64_st_avx2_bad(
    Insts,
    Vt,
    Vm,
    [Sl0, "rsi", "rdx", "xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"]
) =:= [nil, nil, nil, nil, nil, true, nil, nil, true]) of
    true -> nil;
    false -> ['avx2-alloc-base-spilled']
end, _Th4),
            al_cons(case (xa_be_x64_st_avx2_bad(
    Insts,
    Vt,
    Vm,
    ["rdi", "rsi", "rdx", "xmm0", Sl2, "xmm2", nil, "xmm4", "xmm5", "xmm6", "xmm7", "xmm8"]
) =:= [true, nil, true, true, nil, true, nil, nil, true]) of
    true -> nil;
    false -> ['avx2-alloc-vector-spilled']
end, _Th5)
    end.

%% AVX2 dual-width regression checks (part of xa-be-x64-simd-selftest): golden 212 / 213 / 214 encodings, the checked
%% 256-bit lowering of every op the vectorizer emits (the `avx2-fma` select as one flag load), the fallback test on
%% synthetic allocations (xa-be-x64-st-avx2-unlowered), and a vectorized dual-width loop module that keeps its 256-bit
%% arm under the full allocator and, under the fast allocator (no spill-free proof), compiles with every select sent to
%% its 128-bit arm. Returns the failure list (nil when all pass).
xa_be_x64_avx2_dual_selftest() ->
    Pr = xa_air_parse_str(xa_be_x64_st_avx2_src()),
    Res = case al_truthy(al_car(Pr)) of
        true -> xa_be_x64_compile_mod_full_opts(al_cdr(Pr), #{}, xa_cmod_new(), nil, true, true, true);
        false -> xa_air_err("parse")
    end,
    Ir = case al_truthy(xa_air_err_p(Res)) of
        true -> nil;
        false -> al_nth(0, al_nth(0, al_cdr(Res)))
    end,
    Lm = xa_be_x64_st_avx2_loop_mod(),
    Full = case (Lm =:= nil orelse Lm =:= []) of
        true -> xa_air_err("loop");
        false -> xa_be_x64_compile_mod_full_opts(Lm, #{}, xa_cmod_new(), nil, true, true, true)
    end,
    Fast = case (Lm =:= nil orelse Lm =:= []) of
        true -> xa_air_err("loop");
        false -> xa_be_x64_compile_mod_full_opts(Lm, #{}, xa_cmod_new(), true, true, true, true)
    end,
    Firs = case al_truthy(xa_air_err_p(Full)) of
        true -> nil;
        false -> al_nth(0, al_cdr(Full))
    end,
    Sirs = case al_truthy(xa_air_err_p(Fast)) of
        true -> nil;
        false -> al_nth(0, al_cdr(Fast))
    end,
    _Th1 = xa_be_x64_st_avx2_unlowered(),
    _Th2 = al_cons(case al_truthy(xa_be_x64_st_vsib_golden_ok(xa_be_x64_st_avx2_golden())) of
    true -> nil;
    false -> ['avx2-golden']
end, _Th1),
    _Th3 = al_cons(case al_truthy(xa_air_err_p(Res)) of
    true -> ['avx2-ops', al_cdr(Res)];
    false -> nil
end, _Th2),
    _Th4 = al_cons(case (al_truthy(xa_be_x64_ir_has_op_p(Ir, 212)) andalso
    al_truthy(xa_be_x64_ir_has_op_p(Ir, 213)) andalso
    al_truthy(xa_be_x64_ir_has_op_p(Ir, 214)) andalso
    al_truthy(xa_be_x64_ir_has_op_p(Ir, 165)) andalso
    al_truthy(xa_be_x64_ir_has_op_p(Ir, 109)) andalso
    al_truthy(xa_be_x64_ir_has_op_p(Ir, 105)) andalso
    al_truthy(xa_be_x64_st_avx2_flag_p(Ir))) of
    true -> nil;
    false -> ['avx2-lowering', Ir]
end, _Th3),
    _Th5 = al_cons(case al_truthy(xa_air_err_p(Full)) of
    true -> ['avx2-loop-full', al_cdr(Full)];
    false -> nil
end, _Th4),
    _Th6 = al_cons(case al_truthy(xa_air_err_p(Fast)) of
    true -> ['avx2-loop-fast', al_cdr(Fast)];
    false -> nil
end, _Th5),
    _Th7 = al_cons(case (al_truthy(xa_be_x64_st_irs_op_p(Firs, 105)) andalso
    al_truthy(xa_be_x64_st_irs_op_p(Firs, 108)) andalso
    al_truthy(xa_be_x64_st_irs_op_p(Firs, 109))) of
    true -> nil;
    false -> ['avx2-loop-ymm']
end, _Th6),
    al_cons(case ((Sirs =:= nil orelse Sirs =:= []) orelse
    al_truthy(xa_be_x64_st_irs_op_p(Sirs, 105)) orelse
    al_truthy(xa_be_x64_st_irs_op_p(Sirs, 108)) orelse
    al_truthy(xa_be_x64_st_irs_op_p(Sirs, 109)) orelse
    al_truthy(xa_be_x64_st_irs_op_p(Sirs, 212))) of
    true -> ['avx2-loop-fast-strip'];
    false -> nil
end, _Th7).

%% Verify x86-64 `raw-mv` / multi-return liveness and callee-saved remapping invariants: with `mv-ret-p = t` and zero
%% TC ops, `liveness-opt-r3` preserves `rdx`/`rcx`/`r8` defs before `ret` and `remap-callee-saved-ex` refuses to remap
%% `rbx` onto a live `r8` return value (while `mv-ret-p = nil` drops/remaps them, keeping the check non-vacuous).
xa_be_x64_raw_mv_peep_selftest() ->
    LvIr = [[0, "xfn_rmv_lv"], [4, 0, 8], [4, 2, 16], [4, 1, 24], [4, 8, 32], [21]],
    LvMv = xa_be_x64_liveness_opt_r3(LvIr, nil, nil, nil, nil, true),
    LvSv = xa_be_x64_liveness_opt_r3(LvIr, nil, nil, nil, nil, nil),
    FrCs = al_vec([
        'x64-frame',
        nil,
        nil,
        0,
        0,
        0,
        1,
        nil,
        [al_cons("rbx", -16)],
        #{},
        -32,
        -48,
        -64,
        -80,
        96,
        96,
        #{},
        nil,
        #{},
        nil,
        0,
        0,
        #{},
        0,
        0,
        #{}
    ]),
    RcsIr = [
        [0, "xfn_rmv_rcs"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 8],
        [3, 5, -16, 3],
        [4, 8, 7],
        [4, 10, 1],
        [4, 9, 2],
        [4, 0, 3],
        [4, 1, 4],
        [4, 2, 5],
        [1, 3, 7],
        [23, 0, 6],
        [23, 0, 7],
        [23, 0, 9],
        [23, 0, 10],
        [23, 1, 2],
        [23, 0, 1],
        [23, 0, 2],
        [1, 2, 3],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    RcsMv = xa_be_x64_remap_callee_saved_ex(RcsIr, FrCs, nil, nil, nil, true),
    RcsSv = xa_be_x64_remap_callee_saved_ex(RcsIr, FrCs, nil, nil, nil, nil),
    PpK63 = xa_be_x64_post_peep_raw(
        [
            [0, "xfn_pp_k63"],
            [4, 0, 9223372036854775808],
            [28, 0, 0],
            [5, "s", 1],
            [4, 0, 222],
            [21],
            [0, 1],
            [4, 0, 111],
            [21]
        ]
    ),
    PpK64 = xa_be_x64_post_peep_raw(
        [
            [0, "xfn_pp_k64"],
            [4, 0, 18446744073709551616],
            [28, 0, 0],
            [5, "e", 1],
            [4, 0, 222],
            [21],
            [0, 1],
            [4, 0, 111],
            [21]
        ]
    ),
    PpPos = xa_be_x64_post_peep_raw(
        [
            [0, "xfn_pp_pos"],
            [4, 0, 42],
            [28, 0, 0],
            [5, "s", 1],
            [4, 0, 222],
            [21],
            [0, 1],
            [4, 0, 111],
            [21]
        ]
    ),
    Ok = case al_truthy(xa_be_x64_ir_has_exact_op_p(LvMv, [4, 2, 16])) of
        true ->
            case al_truthy(xa_be_x64_ir_has_exact_op_p(LvMv, [4, 1, 24])) of
                true ->
                    case al_truthy(xa_be_x64_ir_has_exact_op_p(LvMv, [4, 8, 32])) of
                        true ->
                            case (not al_truthy(xa_be_x64_ir_has_exact_op_p(LvSv, [4, 8, 32]))) of
                                true ->
                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(RcsMv, [3, 5, -16, 3])) of
                                        true ->
                                            case (not al_truthy(xa_be_x64_ir_has_exact_op_p(RcsMv, [1, 8, 7]))) of
                                                true ->
                                                    case (not al_truthy(xa_be_x64_ir_has_exact_op_p(RcsSv, [3, 5, -16, 3]))) of
                                                        true ->
                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(RcsSv, [1, 8, 7])) of
                                                                true ->
                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(PpK63, [5, "s", 1])) of
                                                                        true ->
                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(PpK64, [5, "e", 1])) of
                                                                                true ->
                                                                                    ((not al_truthy(xa_be_x64_ir_has_exact_op_p(PpPos, [5, "s", 1]))) andalso
                                                                                        (xa_be_x64_peep_static_jcc("e", ['test-rr', 0, 0], [al_cons(0, 18446744073709551616)]) =:= taken) andalso
                                                                                        (xa_be_x64_rt_fixed_arity_1("rt_b_sys_random_bytes") == 1));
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
        true -> true;
        false -> error("x64 raw-mv peephole/RCS selftest failed")
    end.

%% Verify `xa-be-x64-drop-noop-tmpsave` drops closed no-op scratch brackets for unwritten GPRs while keeping writes,
%% post-bracket reads, upward-exposed block reads, below-gc-floor rbp escapes, and already-defined GPRs untouched.
xa_be_x64_noop_tmpsave_selftest() ->
    Fr = al_vec([
        'x64-frame',
        true,
        nil,
        4,
        0,
        5,
        0,
        nil,
        nil,
        al_put(al_put(#{}, 1, -48), 0, -56),
        -80,
        -96,
        -112,
        -128,
        144,
        144,
        #{},
        nil,
        #{},
        nil,
        0,
        0,
        #{},
        0,
        0,
        #{},
        nil,
        0,
        true
    ]),
    IrPos = [[0, "xfn_nts_pos"], [14, 2, 5, -40], [3, 5, -96, 1], [148, 0, 2, 11, 0, 11], [2, 1, 5, -96], [21]],
    OutPos = xa_be_x64_drop_noop_tmpsave(IrPos, Fr, -1000000000, nil),
    IrWr = [[0, "xfn_nts_wr"], [3, 5, -96, 1], [4, 1, 7], [2, 1, 5, -96], [21]],
    OutWr = xa_be_x64_drop_noop_tmpsave(IrWr, Fr, -1000000000, nil),
    IrRd = [[0, "xfn_nts_rd"], [3, 5, -96, 1], [148, 0, 2, 11, 0, 11], [2, 1, 5, -96], [2, 6, 5, -96], [21]],
    OutRd = xa_be_x64_drop_noop_tmpsave(IrRd, Fr, -1000000000, nil),
    IrUe = [
        [0, "xfn_nts_ue"],
        [3, 5, -96, 1],
        [148, 0, 2, 11, 0, 11],
        [2, 1, 5, -96],
        [0, 1],
        [2, 6, 5, -96],
        [21]
    ],
    OutUe = xa_be_x64_drop_noop_tmpsave(IrUe, Fr, -1000000000, nil),
    IrEsc = [[0, "xfn_nts_esc"], [14, 2, 5, -96], [3, 5, -96, 1], [148, 0, 2, 11, 0, 11], [2, 1, 5, -96], [21]],
    OutEsc = xa_be_x64_drop_noop_tmpsave(IrEsc, Fr, -1000000000, nil),
    IrDef = [[0, "xfn_nts_def"], [4, 1, 9], [3, 5, -96, 1], [148, 0, 2, 11, 0, 11], [2, 1, 5, -96], [21]],
    OutDef = xa_be_x64_drop_noop_tmpsave(IrDef, Fr, -1000000000, nil),
    Ok = case (not al_truthy(xa_be_x64_ir_has_exact_op_p(OutPos, [3, 5, -96, 1]))) of
        true ->
            case (not al_truthy(xa_be_x64_ir_has_exact_op_p(OutPos, [2, 1, 5, -96]))) of
                true ->
                    case al_truthy(xa_be_x64_ir_has_exact_op_p(OutPos, [148, 0, 2, 11, 0, 11])) of
                        true ->
                            case al_truthy(xa_be_x64_ir_has_exact_op_p(OutWr, [3, 5, -96, 1])) of
                                true ->
                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(OutWr, [2, 1, 5, -96])) of
                                        true ->
                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(OutRd, [3, 5, -96, 1])) of
                                                true ->
                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(OutRd, [2, 1, 5, -96])) of
                                                        true ->
                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(OutUe, [3, 5, -96, 1])) of
                                                                true ->
                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(OutUe, [2, 1, 5, -96])) of
                                                                        true ->
                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(OutEsc, [3, 5, -96, 1])) of
                                                                                true ->
                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(OutEsc, [2, 1, 5, -96])) of
                                                                                        true ->
                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(OutDef, [3, 5, -96, 1])) of
                                                                                                true ->
                                                                                                    xa_be_x64_ir_has_exact_op_p(OutDef, [2, 1, 5, -96]);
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
    case (al_truthy(Ok) andalso
        al_truthy(xa_be_x64_lv_setcc_ztest_selftest()) andalso
        al_truthy(xa_be_x64_nosb2_imm_selftest())) of
        true -> true;
        false -> error("x64 noop-tmpsave selftest failed")
    end.

%% Verify `xa-be-x64-lv-rw-setcc` skips non-invertible parity `setp`+`cmove` without crashing and
%% `xa-be-x64-lv-ztest-scan` preserves `test r, r; je L` when target `L` reads RFLAGS.
xa_be_x64_lv_setcc_ztest_selftest() ->
    IrSetp = [[0, "xfn_setp_cmove"], [140, "p", 8], [141, 8], [28, 8, 8], [76, "e", 0, 1], [21]],
    OutSetp = xa_be_x64_liveness_opt(IrSetp),
    IrZfl = [
        [0, "xfn_ztest_fl"],
        [4, 8, 0],
        [11, 0, 1],
        [28, 8, 8],
        [5, "e", 10],
        [4, 0, 99],
        [21],
        [0, 10],
        [76, "e", 0, 1],
        [21]
    ],
    OutZfl = xa_be_x64_liveness_opt(IrZfl),
    IrZok = [
        [0, "xfn_ztest_ok"],
        [4, 8, 0],
        [11, 0, 1],
        [28, 8, 8],
        [5, "e", 10],
        [4, 0, 99],
        [21],
        [0, 10],
        [4, 0, 7],
        [21]
    ],
    OutZok = xa_be_x64_liveness_opt(IrZok),
    case (al_truthy(xa_be_x64_ir_has_exact_op_p(OutSetp, [140, "p", 8])) andalso
        al_truthy(xa_be_x64_ir_has_exact_op_p(OutSetp, [76, "e", 0, 1])) andalso
        al_truthy(xa_be_x64_ir_has_exact_op_p(OutZfl, [28, 8, 8])) andalso
        al_truthy(xa_be_x64_ir_has_exact_op_p(OutZfl, [5, "e", 10])) andalso
        (not al_truthy(xa_be_x64_ir_has_exact_op_p(OutZok, [28, 8, 8]))) andalso
        al_truthy(xa_be_x64_ir_has_exact_op_p(OutZok, [7, 10]))) of
        true -> true;
        false -> error("x64 lv setcc-parity / ztest live-flags selftest failed")
    end.

%% Verify `xa-be-x64-avx-exit-live` steps to the exact first backedge in a multi-backedge block and fails closed on mismatch.
xa_be_x64_avx_exit_live_selftest() ->
    Rev = [[21], [5, "g", 9], [12, 7, 1], [4, 6, 0], [23, 0, 6], [5, "l", 9], [10, 3, 8000], [11, 3, 8]],
    L2b = al_put(#{}, 9, 0),
    Lim = al_vec(lists:duplicate(1, 1)),
    El = xa_be_x64_avx_exit_live(Rev, 5, 1, [5, "l", 9], L2b, Lim, 1),
    Mis = xa_be_x64_avx_exit_live(Rev, 1, 1, [5, "l", 9], L2b, Lim, 1),
    Neg = xa_be_x64_avx_exit_live(Rev, -1, 1, [5, "l", 9], L2b, Lim, 1),
    case ((not ((El band 64) =:= 0)) andalso
        (not ((El band 128) =:= 0)) andalso
        (Mis =:= -1) andalso
        (Neg =:= -1)) of
        true -> true;
        false -> error("x64 avx-exit-live selftest failed")
    end.

%% Verify `xa-air-opt-no-sb2-mod` preserves instruction `facts`/`attrs` order on non-branch `l.eq sb 2` rewrites
%% (passing `xa-air-verify-str` round-trip) and `xa-be-x64-imm-op-p` rejects out-of-range BigInt `imm-i` literals.
xa_be_x64_nosb2_imm_selftest() ->
    Src = ("(air-module m_nosb2_st\n" ++ "  (func f ((a val) (b val)) -> (val)\n" ++ "    (block entry ((a val) (b val))\n" ++ "      (= (sb i64) (l.tc.load (type i64) (sym sandbox)))\n" ++ "      (= (c b1) (l.eq sb (i 2)) (attr k0 \"fix\"))\n" ++ "      (= (r val) (l.select c a b))\n" ++ "      (ret r))))"),
    Pr = xa_air_parse_str(Src),
    M1 = case al_truthy(xa_air_err_p(Pr)) of
        true -> nil;
        false -> xa_air_opt_no_sb2_mod(al_cdr(Pr))
    end,
    V1 = case (M1 =:= nil orelse M1 =:= []) of
        true -> nil;
        false -> xa_air_verify_mod_opts(M1, nil)
    end,
    V2 = case (M1 =:= nil orelse M1 =:= []) of
        true -> nil;
        false -> xa_air_verify_str(xa_air_print_mod(M1))
    end,
    Ins0 = case (M1 =:= nil orelse M1 =:= []) of
        true -> nil;
        false -> al_at(xa_air_blk_insts(al_at(xa_air_fn_blocks(al_car(xa_air_mod_funcs(M1))), 0)), 0)
    end,
    OkSb = case (not (Ins0 =:= nil orelse Ins0 =:= [])) of
        true ->
            case al_truthy(al_car(V1)) of
                true ->
                    case al_truthy(al_car(V2)) of
                        true ->
                            case al_null(xa_air_inst_facts(Ins0)) of
                                true ->
                                    xa_air_v_has_attr_p(xa_air_inst_attrs(Ins0), "k0");
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    OkImm = case al_truthy(xa_be_x64_imm_op_p(['imm-i', 42], #{})) of
        true ->
            case al_truthy(xa_be_x64_imm_op_p(['imm-bool', true], #{})) of
                true ->
                    case al_truthy(xa_be_x64_imm_op_p(['imm-nil'], #{})) of
                        true ->
                            (not al_truthy(xa_be_x64_imm_op_p(['imm-i', 100000000000000000000], #{})));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case (al_truthy(OkSb) andalso al_truthy(OkImm)) of
        true -> true;
        false -> error("x64 nosb2 facts/attrs or imm-op bigint selftest failed")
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

