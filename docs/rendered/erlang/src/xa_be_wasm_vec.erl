% [Alien pure view (erlang) | 190 fns, 0 structs | 2 effectful]
-module(alien_mod).
-export([xa_be_wasm_vec_ready_p/0, xa_be_wasm_emit_fma/5, xa_be_wasm_emit_f16/5, xa_be_wasm_emit_vfma/4, xa_be_wasm_emit_vf16/5, xa_be_wasm_has_v128_local_p/1, xa_be_wasm_fn_has_sdot_p/3, xa_be_wasm_emit_vsdot/4, xa_be_wasm_sdot_fixture_bytes/1, xa_be_wasm_sdot_fixture_cli/0, xa_be_wasm_mem_plan/4, xa_be_wasm_init_heap_pages/1, xa_be_wasm_env_import_p/2, xa_be_wasm_scan_rec_body/5, xa_be_wasm_scan_recs/6, xa_be_wasm_split_data_blocks/6, xa_be_wasm_flatten_live_blks/3, xa_be_wasm_dedup_loop/5, xa_be_wasm_layout_data_shaken/5, xa_obj_shake_user_lmod_pair/7, xa_be_wasm_shake_user_lmod/6, xa_be_wasm_analyze_caps/5, xa_be_wasm_gen_init_program_diet/3, xa_be_wasm_prune_fn/1, xa_be_wasm_build_trees/5, xa_be_wasm_tree_of/2, xa_be_wasm_push_alu/6, xa_be_wasm_lh_match_v128/12, xa_be_wasm_mcu_marshals_nogc_p/2, xa_be_wasm_exp_nogc_int_p/1, xa_be_wasm_exps_scalar_only_p/1, xa_be_wasm_fns_no_high_tc_p/1, xa_be_wasm_mcu_cand_p/7, xa_be_wasm_shadow_lo_mc/1, xa_be_wasm_shadow_soft_mc/1, xa_be_wasm_mcu_exp_params/4, xa_be_wasm_init_sync_memlim/2, xa_be_wasm_gen_export_mcu/7, xa_be_wasm_dtree_to_switch_fn/1, xa_be_wasm_g_leaf_err/0, xa_be_wasm_msg_i64ovf/0, xa_be_wasm_lasterr_append_vec/5, xa_be_wasm_last_error_body/1, xa_be_wasm_leaf_cold_body/1, xa_be_wasm_prep_leaf_mod/3, xa_be_wasm_index_wleaf_recs/2, xa_be_wasm_init_ffi_arena/2, xa_be_wasm_save_state/3, xa_be_wasm_build_rt_checked/10, xa_be_wasm_mc_nogrow/1, xa_be_wasm_nogrow_set/1]).

%% Keep the scaffolding readiness query until all SIMD128 lowering has moved to this shard.
xa_be_wasm_vec_ready_p() ->
    nil.

%% Select the exact fused helper at the AIR precision; subtraction is a distinct operation, not a negation.
% local
xa_be_wasm_fma_helper(F32p, SubP) ->
    case al_truthy(SubP) of
        true -> case al_truthy(F32p) of
            true -> "rt_fmsub_soft_f32";
            false -> "rt_fmsub_soft_f64"
        end;
        false -> case al_truthy(F32p) of
            true -> "rt_fma_soft_f32";
            false -> "rt_fma_soft_f64"
        end
    end.

%% Lower scalar fused add or c - a*b without an intermediate floating-point operation or width change.
xa_be_wasm_emit_fma(Ins, SubP, Fx, Mc, Acc) ->
    D = al_car(xa_air_inst_dsts(Ins)),
    F32p = (xa_be_wasm_tyname(xa_air_v_dst_type(D)) =:= "f32"),
    Vt = case al_truthy(F32p) of
        true -> 125;
        false -> 124
    end,
    R = xa_be_wasm_ops(xa_air_inst_args(Ins), [Vt, Vt, Vt], Fx, Mc, Acc),
    A = xa_obj_wasm_call(xa_be_wasm_fidx(xa_be_wasm_fma_helper(F32p, SubP), al_cdr(R)), al_car(R)),
    al_cons(xa_be_wasm_set(xa_air_v_dst_name(D), Vt, Fx, A), al_cdr(R)).

%% Map both FP16 shapes to the same exact bit-conversion ABI.
% local
xa_be_wasm_f16_helper(WidenP) ->
    case al_truthy(WidenP) of
        true -> "rt_f16_to_f32";
        false -> "rt_f32_to_f16"
    end.

%% Convert a raw half word or a binary32 value without routing through binary64.
xa_be_wasm_emit_f16(Ins, WidenP, Fx, Mc, Acc) ->
    D = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
    R = xa_be_wasm_op(
        al_car(xa_air_inst_args(Ins)),
        case al_truthy(WidenP) of
            true -> 126;
            false -> 125
        end,
        nil,
        Fx,
        Mc,
        Acc
    ),
    A = xa_obj_wasm_call(xa_be_wasm_fidx(xa_be_wasm_f16_helper(WidenP), al_cdr(R)), al_car(R)),
    al_cons(xa_be_wasm_set(
    D,
    case al_truthy(WidenP) of
        true -> 125;
        false -> 126
    end,
    Fx,
    A
), al_cdr(R)).

%% Push one native-width lane without promoting f32 or altering its bit pattern.
% local
xa_be_wasm_lane(Op, Code, K, Fx, Mc, Acc) ->
    R = xa_be_wasm_op(Op, 123, nil, Fx, Mc, Acc),
    al_cons(xa_obj_wasm_simd_lane(Code, K, al_car(R)), al_cdr(R)).

%% Rebuild a fused float vector by applying the exact scalar helper independently to each lane.
% local
xa_be_wasm_vfma_lanes(Args, F32p, K, N, CallIdx, Fx, Mc, Acc) ->
    case (K >= N) of
        true -> al_cons(Acc, Mc);
        false ->
            Code = case al_truthy(F32p) of
                true -> 31;
                false -> 33
            end,
            Ra = xa_be_wasm_lane(al_nth(0, Args), Code, K, Fx, Mc, Acc),
            Rb = xa_be_wasm_lane(al_nth(1, Args), Code, K, Fx, al_cdr(Ra), al_car(Ra)),
            Rc = xa_be_wasm_lane(al_nth(2, Args), Code, K, Fx, al_cdr(Rb), al_car(Rb)),
            A = xa_obj_wasm_simd_lane(
                case al_truthy(F32p) of
                    true -> 32;
                    false -> 34
                end,
                K,
                xa_obj_wasm_call(CallIdx, al_car(Rc))
            ),
            xa_be_wasm_vfma_lanes(Args, F32p, al_wrap((K + 1)), N, CallIdx, Fx, al_cdr(Rc), A)
    end.

%% Lower integer v.fma lanes as a wrapping product and wrapping sum.
% local
xa_be_wasm_vfma_int(Args, Ety, Fx, Mc, Acc) ->
    A = al_nth(0, Args),
    B = al_nth(1, Args),
    R0 = case (Ety =:= "i8") of
        true -> xa_be_wasm_emit_v_i8mul(A, B, Fx, Mc, Acc);
        false -> xa_be_wasm_vpush2(A, B, xa_be_wasm_vbin_code("v.mul", Ety), Fx, Mc, Acc)
    end,
    R1 = xa_be_wasm_op(al_nth(2, Args), 123, nil, Fx, al_cdr(R0), al_car(R0)),
    al_cons(xa_obj_wasm_simd(xa_be_wasm_vbin_code("v.add", Ety), al_car(R1)), al_cdr(R1)).

%% Select lane-wise exact float fusion or the existing wrapping integer behavior for v.fma.
xa_be_wasm_emit_vfma(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    D = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
    Vi = xa_be_wasm_vinfo(xa_be_wasm_vop_ty(al_car(Args), Fx)),
    Ety = al_car(Vi),
    R = case al_truthy(xa_be_wasm_vfl_p(Ety)) of
        true ->
            F32p = (Ety =:= "f32"),
            Idx = xa_be_wasm_fidx(xa_be_wasm_fma_helper(F32p, nil), Mc),
            R0 = xa_be_wasm_op(al_car(Args), 123, nil, Fx, Mc, Acc),
            xa_be_wasm_vfma_lanes(Args, F32p, 0, al_nth(1, Vi), Idx, Fx, al_cdr(R0), al_car(R0));
        false -> xa_be_wasm_vfma_int(Args, Ety, Fx, Mc, Acc)
    end,
    al_cons(xa_be_wasm_set(D, 123, Fx, al_car(R)), al_cdr(R)).

%% Widen four unsigned half-word patterns from the selected half of the source vector.
% local
xa_be_wasm_vf16_widen(Src, Base, K, Idx, Fx, Mc, Acc) ->
    case (K >= 4) of
        true -> al_cons(Acc, Mc);
        false ->
            R = xa_be_wasm_lane(Src, 25, al_wrap((Base + K)), Fx, Mc, Acc),
            A = xa_obj_wasm_simd_lane(32, K, xa_obj_wasm_call(Idx, al_cons(173, al_car(R)))),
            xa_be_wasm_vf16_widen(Src, Base, al_wrap((K + 1)), Idx, Fx, al_cdr(R), A)
    end.

%% Round four binary32 lanes and insert the returned half words at the given result offset.
% local
xa_be_wasm_vf16_narrow(Src, Base, K, Idx, Fx, Mc, Acc) ->
    case (K >= 4) of
        true -> al_cons(Acc, Mc);
        false ->
            R = xa_be_wasm_lane(Src, 31, K, Fx, Mc, Acc),
            A = xa_obj_wasm_simd_lane(26, al_wrap((Base + K)), al_cons(167, xa_obj_wasm_call(Idx, al_car(R)))),
            xa_be_wasm_vf16_narrow(Src, Base, al_wrap((K + 1)), Idx, Fx, al_cdr(R), A)
    end.

%% Build the FP16 SIMD result entirely on the operand stack, without raw shadow-stack scratch.
xa_be_wasm_emit_vf16(Ins, WidenP, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    D = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
    Idx = xa_be_wasm_fidx(xa_be_wasm_f16_helper(WidenP), Mc),
    A0 = xa_obj_wasm_simd_bytes(12, xa_be_wasm_vconst_rep(0, 8, 2, nil), Acc),
    R = case al_truthy(WidenP) of
        true ->
            xa_be_wasm_vf16_widen(
                al_car(Args),
                al_wrap((4 * xa_air_v_op_arg1(al_nth(1, Args)))),
                0,
                Idx,
                Fx,
                Mc,
                A0
            );
        false ->
            Lo = xa_be_wasm_vf16_narrow(al_car(Args), 0, 0, Idx, Fx, Mc, A0),
            xa_be_wasm_vf16_narrow(al_nth(1, Args), 4, 0, Idx, Fx, al_cdr(Lo), al_car(Lo))
    end,
    al_cons(xa_be_wasm_set(D, 123, Fx, al_car(R)), al_cdr(R)).

%% True when reversed local-type list `lts` contains at least one `v128` (123) local.
xa_be_wasm_has_v128_local_p(Lts) ->
    case (Lts =:= nil orelse Lts =:= []) of
        true -> nil;
        false -> case (al_car(Lts) =:= 123) of
            true -> true;
            false -> xa_be_wasm_has_v128_local_p(al_cdr(Lts))
        end
    end.

%% Push a signed byte dot's four pair sums from the selected half of both inputs.
% local
xa_be_wasm_sdot_byte_half(A, B, Extend, Fx, Mc, Acc) ->
    Ra = xa_be_wasm_op(A, 123, nil, Fx, Mc, Acc),
    Rb = xa_be_wasm_op(B, 123, nil, Fx, al_cdr(Ra), xa_obj_wasm_simd(Extend, al_car(Ra))),
    al_cons(xa_obj_wasm_simd(186, xa_obj_wasm_simd(Extend, al_car(Rb))), al_cdr(Rb)).

%% True when any instruction in block `insts` is `v.sdot` (needs `tv0`/`tv1` v128 scratch locals).
% local
xa_be_wasm_insts_has_sdot_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case (al_str(xa_air_inst_op(xa_air_v_inst_at(Insts, I))) =:= "v.sdot") of
            true -> true;
            false -> xa_be_wasm_insts_has_sdot_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% True when any block in `blks` contains a `v.sdot` instruction.
xa_be_wasm_fn_has_sdot_p(Blks, Bi, Nb) ->
    case (Bi >= Nb) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, Bi)),
            case al_truthy(xa_be_wasm_insts_has_sdot_p(Insts, 0, xa_air_v_ninsts(Insts))) of
                true -> true;
                false -> xa_be_wasm_fn_has_sdot_p(Blks, al_wrap((Bi + 1)), Nb)
            end
    end.

%% Combine cached low/high pair-sum locals (`tv0`, `tv1`) via an `i8x16.shuffle` mask.
% local
xa_be_wasm_sdot_shuf_locals(Tv0, Tv1, Mask, Acc) ->
    xa_obj_wasm_simd_bytes(13, Mask, xa_obj_wasm_local_get(Tv1, xa_obj_wasm_local_get(Tv0, Acc))).

%% Lower signed dot and add the i32x4 accumulator with wrapping SIMD128 addition; caches each i8 half once in tv0/tv1.
xa_be_wasm_emit_vsdot(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    A = al_nth(1, Args),
    B = al_nth(2, Args),
    D0 = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
    Ety = al_car(xa_be_wasm_vinfo(xa_be_wasm_vop_ty(A, Fx))),
    case (Ety =:= "i16") of
        true ->
            R0 = xa_be_wasm_op(al_car(Args), 123, nil, Fx, Mc, Acc),
            R = xa_be_wasm_vpush2(A, B, 186, Fx, al_cdr(R0), al_car(R0)),
            al_cons(xa_be_wasm_set(D0, 123, Fx, xa_obj_wasm_simd(174, al_car(R))), al_cdr(R));
        false ->
            Tv0 = maps:get("tv0", Fx, nil),
            Tv1 = maps:get("tv1", Fx, nil),
            Lo = xa_be_wasm_sdot_byte_half(A, B, 135, Fx, Mc, Acc),
            Hi = xa_be_wasm_sdot_byte_half(A, B, 136, Fx, al_cdr(Lo), xa_obj_wasm_local_set(Tv0, al_car(Lo))),
            R0_1 = xa_be_wasm_op(al_car(Args), 123, nil, Fx, al_cdr(Hi), xa_obj_wasm_local_set(Tv1, al_car(Hi))),
            Ev = xa_be_wasm_sdot_shuf_locals(
                Tv0,
                Tv1,
                [0, 1, 2, 3, 8, 9, 10, 11, 16, 17, 18, 19, 24, 25, 26, 27],
                al_car(R0_1)
            ),
            Od = xa_be_wasm_sdot_shuf_locals(
                Tv0,
                Tv1,
                [4, 5, 6, 7, 12, 13, 14, 15, 20, 21, 22, 23, 28, 29, 30, 31],
                Ev
            ),
            al_cons(xa_be_wasm_set(D0, 123, Fx, xa_obj_wasm_simd(174, xa_obj_wasm_simd(174, Od))), al_cdr(R0_1))
    end.

%% Lower one zero-argument AIR-L SIMD test body with the ordinary function encoder and memory-check stub.
xa_be_wasm_sdot_fixture_bytes(Src) ->
    Parsed = xa_air_parse_str(Src),
    M = case al_truthy(xa_air_err_p(Parsed)) of
        true -> error(al_cdr(Parsed));
        false -> al_cdr(Parsed)
    end,
    Ok = xa_air_verify_mod_opts(M, true),
    Fns = case al_truthy(al_car(Ok)) of
        true -> xa_air_mod_funcs(M);
        false -> error(xa_air_drv_join_errs(al_nth(1, Ok), ""))
    end,
    Infos = al_put(al_put(al_put(#{}, "rt_wasm_oob_trap", [0]), "rt_wasm_stack_trap", [0]), "__wasm_chk16_off", [2]),
    Mc = al_put(al_put(#{}, "nogc", #{}), "fns", Infos),
    Chk = al_nth(1, xa_be_wasm_stub_body("__wasm_chk16_off", Mc)),
    xa_obj_wasm_emit(
        [
            al_cons(types, [[nil, [126]], [nil, nil], [[126, 126], [127]]]),
            al_cons(imports, [["host", "trap", 1], ["host", "unused", 1]]),
            [funcs | [[2, nil, lists:reverse(Chk)], xa_be_wasm_simd_fn(al_car(Fns), 0, 0, Mc)]],
            al_cons(memory, [19, 19]),
            al_cons(globals, xa_be_wasm_globals(1245184, 0, 0, Mc)),
            al_cons(exports, [["check", 0, 3], ["memory", 2, 0]])
        ]
    ).

%% Use the production shaker and emitter for raw SIMD tests that require exact runtime fallbacks.
% local
% !caps: (!io !fs-ro !exec !try !jit)
xa_be_wasm_fpx_fixture_bytes(Src) ->
    Parsed = xa_air_parse_str(Src),
    Raw = case al_truthy(xa_air_err_p(Parsed)) of
        true -> error(al_cdr(Parsed));
        false -> al_cdr(Parsed)
    end,
    Verified = xa_air_m4b_require_verified(xa_air_verify_mod_opts(Raw, true)),
    Td = xa_tgt_lookup("wasm32-unknown-unknown"),
    P = xa_obj_prep_lmod(
        [['extern-c', dummy, "dummy", nil, '->', i64], [def, noop, nil, '!ffi', [dummy]]],
        Td,
        nil,
        "",
        nil,
        nil,
        "all",
        true,
        nil,
        nil,
        nil,
        nil
    ),
    Prepared = al_nth(1, P),
    M = xa_air_mk_mod(
        "fixture",
        xa_air_mod_data(Prepared),
        xa_append_fast(xa_air_mod_funcs(Raw), xa_air_mod_funcs(Prepared)),
        al_cons("privileged", xa_air_mod_attrs(Prepared))
    ),
    xa_be_wasm_compile_mod(
        al_nth(0, P),
        M,
        al_nth(2, P),
        al_nth(3, P),
        al_nth(4, P),
        nil,
        "",
        nil,
        al_nth(6, P),
        Td,
        65536
    ).

%% Write the signed-dot encoding fixture or a full-runtime FP regression fixture.
% !caps: (!io !fs !exec !try !jit)
xa_be_wasm_sdot_fixture_cli() ->
    Args = xa_obj_cli_after_dd(sys_argv()),
    Src = read_file(al_car(Args)),
    xa_obj_write_file(
        al_nth(1, Args),
        case al_truthy(al_nth(2, Args)) of
            true -> xa_be_wasm_fpx_fixture_bytes(Src);
            false -> xa_be_wasm_sdot_fixture_bytes(Src)
        end
    ),
    0.

%% Resolve and validate wasm32 linear-memory limits and import mode, returning `(list init-pages max-pages import-p)`.
%% The maximum must hold the static image plus the startup heap (xa-be-wasm-init-heap-pages), and an imported memory
%% owns the `env.memory` import name, which no function import of `imports` may reuse (the module could never link).
%% Placed in this shard to keep xa_be_wasm.aln below the 3,000-line file cap.
xa_be_wasm_mem_plan(ImagePages, Wasi, Imports, Mc) ->
    RawMax = xa_be_wasm_o(Mc, "max-pages"),
    MaxPages = case is_number(RawMax) of
        true -> RawMax;
        false -> xa_be_wasm_max_pages()
    end,
    _Mchk = case ((MaxPages < 1) orelse (MaxPages > 65536)) of
        true -> error(("xa-be-wasm: invalid max-pages " ++ al_str(MaxPages) ++ " (expected 1..65536)"));
        false -> true
    end,
    ImpMem = (not al_null(xa_be_wasm_o(Mc, "import-memory"))),
    _Ichk = case (al_truthy(ImpMem) andalso al_truthy(Wasi)) of
        true -> error("xa-be-wasm: --wasm-import-memory is only supported on wasm32-web (wasm32-unknown-unknown)");
        false -> true
    end,
    _Cchk = case (al_truthy(ImpMem) andalso al_truthy(xa_be_wasm_env_import_p(Imports, "memory"))) of
        true -> error(("xa-be-wasm: --wasm-import-memory reserves the env.memory import, but extern-c symbol " ++ "\"memory\" also imports env.memory (rename the extern-c symbol)"));
        false -> true
    end,
    RawMin = xa_be_wasm_o(Mc, "min-pages"),
    MinPages = case is_number(RawMin) of
        true -> RawMin;
        false -> case (MaxPages < 128) of
            true -> MaxPages;
            false -> 128
        end
    end,
    _Nchk = case ((MinPages < 1) orelse (MinPages > MaxPages)) of
        true -> error(("xa-be-wasm: min-pages (" ++ al_str(MinPages) ++ ") exceeds max-pages (" ++ al_str(MaxPages) ++ ")"));
        false -> true
    end,
    InitPages = case (ImagePages > MinPages) of
        true -> ImagePages;
        false -> MinPages
    end,
    HeapPages = xa_be_wasm_init_heap_pages(Mc),
    NeedPages = al_wrap((ImagePages + HeapPages)),
    case al_truthy(case (HeapPages =:= 0) of
        true -> (ImagePages > MaxPages);
        false -> (ImagePages >= MaxPages)
    end) of
        true -> error(("xa-be-wasm: static image (" ++ al_str(ImagePages) ++ " pages) meets or exceeds wasm32 memory maximum (" ++ al_str(MaxPages) ++ " pages)"));
        false -> case (NeedPages > MaxPages) of
            true -> error(("xa-be-wasm: wasm32 memory maximum (" ++ al_str(MaxPages) ++ " pages) cannot hold the static image (" ++ al_str(ImagePages) ++ " pages) plus the runtime startup heap; it needs at least " ++ al_str(NeedPages) ++ " pages"));
            false -> [InitPages, MaxPages, ImpMem]
        end
    end.

%% Whole 64 KiB pages the runtime maps above the static image while it starts (rt_init_main_tc): the --gc-size
%% nursery and the 135168-byte symbol table (0 when proven zero-heap & zero-syms).
xa_be_wasm_init_heap_pages(Mc) ->
    Caps = maps:get("caps", Mc, nil),
    case ((not (Caps =:= nil orelse Caps =:= [])) andalso
        al_null(maps:get("uses-heap", Caps, nil)) andalso
        al_null(maps:get("uses-syms", Caps, nil))) of
        true -> 0;
        false ->
            Nb = xa_be_wasm_mg(Mc, "nursery"),
            al_div(al_wrap((al_wrap((case is_number(Nb) of
    true -> Nb;
    false -> 4194304
end + 135168)) + 65535)), 65536)
    end.

%% True when an import entry of `imps` (`(module field ...)`) is `env.<field>`.
xa_be_wasm_env_import_p(Imps, Field) ->
    case (Imps =:= nil orelse Imps =:= []) of
        true -> nil;
        false -> case ((al_nth(0, al_car(Imps)) =:= "env") andalso (al_nth(1, al_car(Imps)) =:= Field)) of
            true -> true;
            false -> xa_be_wasm_env_import_p(al_cdr(Imps), Field)
        end
    end.

%% Scan one forward unresolved Wasm body for direct call/ref targets (`call`/`return_call`/`ref.func`/`tbr`),
%% data-label placeholders (`a32`/`a64`), and lazy thunk-slot placeholders (`tslot`).
xa_be_wasm_scan_rec_body(Xs, OobFidx, Tgs, Refs, Tns) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Tgs, Refs, Tns];
        false -> case al_pairp(al_car(Xs)) of
            true -> H = al_car(al_car(Xs)),
            case ((H =:= a32) orelse (H =:= a64)) of
                true -> xa_be_wasm_scan_rec_body(al_cdr(Xs), OobFidx, Tgs, al_cons(al_nth(1, al_car(Xs)), Refs), Tns);
                false -> case (H =:= tslot) of
                    true -> xa_be_wasm_scan_rec_body(al_cdr(Xs), OobFidx, Tgs, Refs, al_cons(al_nth(1, al_car(Xs)), Tns));
                    false -> case (H =:= tbr) of
                        true -> xa_be_wasm_scan_rec_body(al_cdr(Xs), OobFidx, al_cons(OobFidx, Tgs), Refs, Tns);
                        false -> xa_be_wasm_scan_rec_body(al_cdr(Xs), OobFidx, Tgs, Refs, Tns)
                    end
                end
            end;
            false -> case ((al_car(Xs) =:= 16) orelse (al_car(Xs) =:= 18) orelse (al_car(Xs) =:= 210)) of
                true -> R = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                xa_be_wasm_scan_rec_body(al_cdr(R), OobFidx, al_cons(al_car(R), Tgs), Refs, Tns);
                false -> xa_be_wasm_scan_rec_body(
                    al_car(xa_obj_wasm_pp_copy_imm(al_car(Xs), al_cdr(Xs), nil)),
                    OobFidx,
                    Tgs,
                    Refs,
                    Tns
                )
            end
        end
    end.

%% Scan all pre-finished records starting at index `idx`, building `(list callmap refmap tslotmap)`.
xa_be_wasm_scan_recs(Recs, Idx, OobFidx, Cmap, Rmap, Tmap) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> [Cmap, Rmap, Tmap];
        false ->
            Sr = xa_be_wasm_scan_rec_body(lists:reverse(al_nth(4, al_car(Recs))), OobFidx, nil, nil, nil),
            xa_be_wasm_scan_recs(
                al_cdr(Recs),
                al_wrap((Idx + 1)),
                OobFidx,
                al_put(Cmap, Idx, al_nth(0, Sr)),
                al_put(Rmap, Idx, al_nth(1, Sr)),
                al_put(Tmap, Idx, al_nth(2, Sr))
            )
    end.

%% First non-label opcode in a forward data block, or -1 if none.
% local
xa_be_wasm_blk_first_op(Ins) ->
    case (Ins =:= nil orelse Ins =:= []) of
        true -> -1;
        false -> case (al_car(al_car(Ins)) =:= 0) of
            true -> xa_be_wasm_blk_first_op(al_cdr(Ins));
            false -> al_car(al_car(Ins))
        end
    end.

%% Finalize one reversed data block with its leading align directives, enforcing align8 before quad/zero payloads.
% local
xa_be_wasm_finalize_blk(AlRev, BodyRev) ->
    Body = lists:reverse(BodyRev),
    Fop = xa_be_wasm_blk_first_op(Body),
    case (is_list(AlRev) andalso AlRev =/= []) of
        true -> xa_append_fast(lists:reverse(AlRev), Body);
        false -> case ((Fop =:= 46) orelse (Fop =:= 47) orelse (Fop =:= 49)) of
            true -> al_cons([50], Body);
            false -> Body
        end
    end.

%% True when reversed block body `body` contains any data payload op (anything other than label/align8/align16).
% local
xa_be_wasm_body_has_payload_p(Body) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> nil;
        false ->
            Op = al_car(al_car(Body)),
            case ((Op =:= 0) orelse (Op =:= 50) orelse (Op =:= 51)) of
                true -> xa_be_wasm_body_has_payload_p(al_cdr(Body));
                false -> true
            end
    end.

%% Split normalized data IR into atomic `(list labels insts)` blocks, keeping `rt_static_roots_start..end` contiguous.
%% Fails closed if any data payload appears without a preceding label.
xa_be_wasm_split_data_blocks(Ins, Al, Lbls, Body, InRoots, Acc) ->
    case (Ins =:= nil orelse Ins =:= []) of
        true ->
            case ((is_list(Body) andalso Body =/= []) andalso (Lbls =:= nil orelse Lbls =:= [])) of
                true -> error("xa-be-wasm-split-data-blocks: unlabeled data item");
                false -> lists:reverse(case (is_list(Lbls) andalso Lbls =/= []) of
    true -> al_cons([Lbls, xa_be_wasm_finalize_blk(Al, Body)], Acc);
    false -> Acc
end)
            end;
        false ->
            X = al_car(Ins),
            Op = al_car(X),
            case al_truthy(InRoots) of
                true -> Lbls1 = case (Op =:= 0) of
                    true -> al_cons(al_nth(1, X), Lbls);
                    false -> Lbls
                end,
                Body1 = al_cons(X, Body),
                case ((Op =:= 0) andalso (al_nth(1, X) =:= "rt_static_roots_end")) of
                    true ->
                        xa_be_wasm_split_data_blocks(
                            al_cdr(Ins),
                            nil,
                            nil,
                            nil,
                            nil,
                            al_cons([Lbls1, xa_be_wasm_finalize_blk(Al, Body1)], Acc)
                        );
                    false -> xa_be_wasm_split_data_blocks(al_cdr(Ins), Al, Lbls1, Body1, true, Acc)
                end;
                false -> case ((Op =:= 50) orelse (Op =:= 51)) of
                    true -> case al_truthy(xa_be_wasm_body_has_payload_p(Body)) of
                        true -> case (Lbls =:= nil orelse Lbls =:= []) of
                            true -> error("xa-be-wasm-split-data-blocks: unlabeled data item");
                            false ->
                                xa_be_wasm_split_data_blocks(
                                    al_cdr(Ins),
                                    [X],
                                    nil,
                                    nil,
                                    nil,
                                    al_cons([Lbls, xa_be_wasm_finalize_blk(Al, Body)], Acc)
                                )
                        end;
                        false -> case (is_list(Body) andalso Body =/= []) of
                            true -> xa_be_wasm_split_data_blocks(al_cdr(Ins), Al, Lbls, al_cons(X, Body), nil, Acc);
                            false -> xa_be_wasm_split_data_blocks(al_cdr(Ins), al_cons(X, Al), Lbls, Body, nil, Acc)
                        end
                    end;
                    false -> case (Op =:= 0) of
                        true -> Nm = al_nth(1, X),
                        case (Nm =:= "rt_static_roots_start") of
                            true -> case ((is_list(Body) andalso Body =/= []) andalso (Lbls =:= nil orelse Lbls =:= [])) of
                                true -> error("xa-be-wasm-split-data-blocks: unlabeled data item");
                                false ->
                                    Acc1 = case (is_list(Lbls) andalso Lbls =/= []) of
                                        true -> al_cons([Lbls, xa_be_wasm_finalize_blk(Al, Body)], Acc);
                                        false -> Acc
                                    end,
                                    xa_be_wasm_split_data_blocks(
                                        al_cdr(Ins),
                                        case (is_list(Body) andalso Body =/= []) of
                                            true -> nil;
                                            false -> Al
                                        end,
                                        [Nm],
                                        [X],
                                        true,
                                        Acc1
                                    )
                            end;
                            false -> case al_truthy(xa_be_wasm_body_has_payload_p(Body)) of
                                true -> case (Lbls =:= nil orelse Lbls =:= []) of
                                    true -> error("xa-be-wasm-split-data-blocks: unlabeled data item");
                                    false ->
                                        xa_be_wasm_split_data_blocks(
                                            al_cdr(Ins),
                                            nil,
                                            [Nm],
                                            [X],
                                            nil,
                                            al_cons([Lbls, xa_be_wasm_finalize_blk(Al, Body)], Acc)
                                        )
                                end;
                                false -> xa_be_wasm_split_data_blocks(al_cdr(Ins), Al, al_cons(Nm, Lbls), al_cons(X, Body), nil, Acc)
                            end
                        end;
                        false -> case (Lbls =:= nil orelse Lbls =:= []) of
                            true -> error(("xa-be-wasm-split-data-blocks: unlabeled data item op " ++ al_str(Op)));
                            false -> xa_be_wasm_split_data_blocks(al_cdr(Ins), Al, Lbls, al_cons(X, Body), nil, Acc)
                        end
                    end
                end
            end
    end.

%% True when any label in `lbls` is present in `ref`.
% local
xa_be_wasm_blk_live_p(Lbls, Ref) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> nil;
        false -> case (not al_null(maps:get(al_car(Lbls), Ref, nil))) of
            true -> true;
            false -> xa_be_wasm_blk_live_p(al_cdr(Lbls), Ref)
        end
    end.

%% Collect quad-label references from every block in `blks` that is currently live in `ref`.
% local
xa_be_wasm_filter_blks_refs(Blks, Ref) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> Ref;
        false ->
            B = al_car(Blks),
            xa_be_wasm_filter_blks_refs(
                al_cdr(Blks),
                case al_truthy(xa_be_wasm_blk_live_p(al_car(B), Ref)) of
                    true -> xa_be_wasm_collect_data_refs(al_nth(1, B), Ref);
                    false -> Ref
                end
            )
    end.

%% Flatten instructions of all live blocks in `blks` in original emission order.
xa_be_wasm_flatten_live_blks(Blks, Ref, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Blks),
            xa_be_wasm_flatten_live_blks(
                al_cdr(Blks),
                Ref,
                case al_truthy(xa_be_wasm_blk_live_p(al_car(B), Ref)) of
                    true -> xa_rev_prepend(al_nth(1, B), Acc);
                    false -> Acc
                end
            )
    end.

%% Insert every string in `xs` into label-set map `m`.
% local
xa_be_wasm_put_lbls(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xa_be_wasm_put_lbls(al_cdr(Xs), al_put(M, al_car(Xs), true))
    end.

%% Add all data-label references of reachable function indices `ks` from `rmap` into `ref`.
% local
xa_be_wasm_add_fidx_refs(Ks, Rmap, Ref) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ref;
        false ->
            xa_be_wasm_add_fidx_refs(
                al_cdr(Ks),
                Rmap,
                xa_be_wasm_put_lbls(maps:get(al_car(Ks), Rmap, nil), Ref)
            )
    end.

%% Compute least-fixpoint data reachability across `rt-blks`, `raw-blks`, `fnclos`, and `strs`.
% local
xa_be_wasm_data_fix(Mod, Funord, Strord, RtBlks, RawBlks, Ref) ->
    Ref1 = xa_be_wasm_filter_blks_refs(RtBlks, Ref),
    Ref2 = xa_be_wasm_filter_blks_refs(RawBlks, Ref1),
    UsedClos = xa_be_wasm_used_fnclos(Funord, Mod, Ref2, nil),
    UsedStrs = xa_be_wasm_used_strs(Strord, Mod, Ref2, nil),
    Ref3 = xa_be_wasm_collect_data_refs(
        xa_norm_insts(lists:reverse(xa_emit_data_fnclos(UsedClos, Mod, nil))),
        Ref2
    ),
    Ref4 = xa_be_wasm_collect_data_refs(
        xa_norm_insts(lists:reverse(xa_emit_data_strs(UsedStrs, Mod, nil))),
        Ref3
    ),
    case (al_len(Ref4) > al_len(Ref)) of
        true -> xa_be_wasm_data_fix(Mod, Funord, Strord, RtBlks, RawBlks, Ref4);
        false -> [Ref4, UsedStrs, UsedClos]
    end.

%% Collect all lazy thunk-slot function names referenced by reachable function indices `ks` via `tmap`.
% local
xa_be_wasm_add_fidx_thunks(Ks, Tmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xa_be_wasm_add_fidx_thunks(al_cdr(Ks), Tmap, xa_rev_prepend(maps:get(al_car(Ks), Tmap, nil), Acc))
    end.

%% Scan closure-thunk bodies for newly reached function names `fnms`, threading `(list seen-th ord-rev tgs refs)`.
% local
xa_be_wasm_scan_thunks_list(Fnms, Mc3, OobFidx, SeenTh, OrdRev, Tgs, Refs) ->
    case (Fnms =:= nil orelse Fnms =:= []) of
        true -> [SeenTh, OrdRev, Tgs, Refs];
        false ->
            Fnm = al_car(Fnms),
            case ((Fnm =:= nil orelse Fnm =:= []) orelse (not al_null(maps:get(Fnm, SeenTh, nil)))) of
                true -> xa_be_wasm_scan_thunks_list(al_cdr(Fnms), Mc3, OobFidx, SeenTh, OrdRev, Tgs, Refs);
                false ->
                    Sr = xa_be_wasm_scan_rec_body(lists:reverse(xa_be_wasm_thunk_body(Fnm, Mc3)), OobFidx, Tgs, Refs, nil),
                    xa_be_wasm_scan_thunks_list(
                        xa_append_fast(al_nth(2, Sr), al_cdr(Fnms)),
                        Mc3,
                        OobFidx,
                        al_put(SeenTh, Fnm, true),
                        al_cons(Fnm, OrdRev),
                        al_nth(0, Sr),
                        al_nth(1, Sr)
                    )
            end
    end.

%% Map reachable data labels `ks` that name code labels to their AIR function names onto `acc`.
% local
xa_be_wasm_code_lbls_to_fnms(Ks, Mc3, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Fnm = xa_be_wasm_code_lbl_name(al_car(Ks), Mc3),
            xa_be_wasm_code_lbls_to_fnms(
                al_cdr(Ks),
                Mc3,
                case (Fnm =:= nil orelse Fnm =:= []) of
                    true -> Acc;
                    false -> al_cons(Fnm, Acc)
                end
            )
    end.

%% Filter `tgs` to function indices not yet present in `seen`.
% local
xa_be_wasm_unseen_tgs(Tgs, Seen, Acc) ->
    case (Tgs =:= nil orelse Tgs =:= []) of
        true -> Acc;
        false -> case (not al_null(maps:get(al_car(Tgs), Seen, nil))) of
            true -> xa_be_wasm_unseen_tgs(al_cdr(Tgs), Seen, Acc);
            false -> xa_be_wasm_unseen_tgs(al_cdr(Tgs), Seen, al_cons(al_car(Tgs), Acc))
        end
    end.

%% Iterate joint function + data + lazy closure-thunk reachability to a fixed point.
% local
xa_be_wasm_joint_loop(Roots, Seen, SeenTh, OrdRev, Ref, Cmap, Rmap, Tmap, Mod, Funord, Strord, RtBlks, RawBlks, Mc3, OobFidx) ->
    Seen1 = xa_obj_wasm_pp_reach(Roots, Cmap, Seen),
    Ks = maps:keys(Seen1),
    Ref1 = xa_be_wasm_add_fidx_refs(Ks, Rmap, Ref),
    Df = xa_be_wasm_data_fix(Mod, Funord, Strord, RtBlks, RawBlks, Ref1),
    Ref2 = al_nth(0, Df),
    ThCands = xa_be_wasm_code_lbls_to_fnms(maps:keys(Ref2), Mc3, xa_be_wasm_add_fidx_thunks(Ks, Tmap, nil)),
    Tr = xa_be_wasm_scan_thunks_list(ThCands, Mc3, OobFidx, SeenTh, OrdRev, nil, nil),
    SeenTh2 = al_nth(0, Tr),
    OrdRev2 = al_nth(1, Tr),
    NewTgs = xa_be_wasm_unseen_tgs(al_nth(2, Tr), Seen1, nil),
    Ref3 = xa_be_wasm_put_lbls(al_nth(3, Tr), Ref2),
    case ((is_list(NewTgs) andalso NewTgs =/= []) orelse
        (al_len(Ref3) > al_len(Ref2)) orelse
        (al_len(SeenTh2) > al_len(SeenTh))) of
        true ->
            xa_be_wasm_joint_loop(
                NewTgs,
                Seen1,
                SeenTh2,
                OrdRev2,
                Ref3,
                Cmap,
                Rmap,
                Tmap,
                Mod,
                Funord,
                Strord,
                RtBlks,
                RawBlks,
                Mc3,
                OobFidx
            );
        false -> [Seen1, Ref3, al_nth(1, Df), al_nth(2, Df), lists:reverse(OrdRev2)]
    end.

%% Allocate final closure table slots 1..N in deterministic order for all surviving reached thunks.
% local
xa_be_wasm_alloc_thunks(Fnms, Mc) ->
    case (Fnms =:= nil orelse Fnms =:= []) of
        true -> Mc;
        false -> xa_be_wasm_alloc_thunks(al_cdr(Fnms), al_cdr(xa_be_wasm_thunk_slot(al_car(Fnms), Mc)))
    end.

%% Filter public export names to functions whose static closure label is already live in `ref-final`.
% local
xa_be_wasm_filter_live_exports(Names, Mod, RefFinal, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fname = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fname, xa_cmod_xcmfuns(Mod))),
            Clbl = xa_clo_lbl_of(al_car(Frec), Fname, Mod),
            xa_be_wasm_filter_live_exports(
                al_cdr(Names),
                Mod,
                RefFinal,
                case (not al_null(maps:get(Clbl, RefFinal, nil))) of
                    true -> al_cons(Fname, Acc);
                    false -> Acc
                end
            )
    end.

%% Emit zero-initialized 8-byte slots for `xsym_*` / `xq_*` so the active data segment skips the zero run.
% local
xa_be_wasm_emit_zero_slots(Ents, Pfx, Mod, Acc) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> Acc;
        false ->
            xa_be_wasm_emit_zero_slots(
                al_cdr(Ents),
                Pfx,
                Mod,
                xa_asm(Acc, label(xa_obj_sym(Pfx, al_car(al_car(Ents)), Mod)), quad_data(0))
            )
    end.

%% Emit a packed byte blob of `(u32-le len, raw bytes)` entries for startup symbol or BigInt loops.
% local
xa_be_wasm_emit_packed_blob(Ents, Acc) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> Acc;
        false ->
            S = al_cdr(al_car(Ents)),
            N = al_len(S),
            B0 = (N band 255),
            B1 = ((N bsr 8) band 255),
            B2 = ((N bsr 16) band 255),
            B3 = ((N bsr 24) band 255),
            Hdr = bytes_concat([bytes_byte(B0), bytes_byte(B1), bytes_byte(B2), bytes_byte(B3)]),
            xa_be_wasm_emit_packed_blob(al_cdr(Ents), [[48, S] | al_cons([48, Hdr], Acc)])
    end.

%% Build the globals/slots/blobs prefix `d7` for live BigInts, quotes, symbols, static-quote DAGs, and mutable globals.
% local
xa_be_wasm_build_d7(Mod, Lbigs, Lquos, Lsyms, Qbss, Qdata) ->
    D0a = begin
        _Th1 = xa_asm(nil, label("xa_user_globals_start"), label("xa_const_globals_start")),
        _Th2 = xa_asm_lbl("xa_wasm_big_slots_start", _Th1),
        _Th3 = xa_be_wasm_emit_zero_slots(Lbigs, "xbig_", Mod, _Th2),
        _Th4 = xa_be_wasm_emit_zero_slots(Lquos, "xq_", Mod, _Th3),
        _Th5 = xa_asm_lbl("xa_wasm_sym_slots_start", _Th4),
        xa_be_wasm_emit_zero_slots(Lsyms, "xsym_", Mod, _Th5)
    end,
    D0b = case (Qbss =:= nil orelse Qbss =:= []) of
        true -> D0a;
        false -> xa_append_fast(Qbss, D0a)
    end,
    D0 = begin
        _Th1_1 = D0b,
        _Th2_1 = xa_asm_lbl("xa_const_globals_end", _Th1_1),
        _Th3_1 = xa_asm_lbl("xa_mut_globals_start", _Th2_1),
        _Th4_1 = xa_emit_data_globs(lists:reverse(xa_cmod_xcmglobord(Mod)), Mod, _Th3_1),
        _Th5_1 = xa_asm_lbl("xa_mut_globals_end", _Th4_1),
        xa_asm_lbl("xa_user_globals_end", _Th5_1)
    end,
    D1 = case (Lsyms =:= nil orelse Lsyms =:= []) of
        true -> D0;
        false -> al_cons([50], xa_be_wasm_emit_packed_blob(Lsyms, xa_asm(D0, label("xa_wasm_sym_blob"))))
    end,
    D2 = case (Lbigs =:= nil orelse Lbigs =:= []) of
        true -> D1;
        false -> al_cons([50], xa_be_wasm_emit_packed_blob(Lbigs, xa_asm(D1, label("xa_wasm_big_blob"))))
    end,
    case (Qdata =:= nil orelse Qdata =:= []) of
        true -> D2;
        false -> xa_append_fast(Qdata, D2)
    end.

%% Build `xa_exports_table` (only for live static closures) and `xa_prof_table` strictly when referenced in `ref-final`.
% local
xa_be_wasm_build_tail_rev(Mod, RefFinal) ->
    T0 = case al_null(maps:get("xa_exports_table", RefFinal, nil)) of
        true -> nil;
        false ->
            _Th1 = xa_asm(nil, label("xa_exports_table")),
            _Th2 = xa_emit_data_exports_body(
                xa_be_wasm_filter_live_exports(xa_export_names_for(Mod), Mod, RefFinal, nil),
                Mod,
                _Th1
            ),
            xa_emit_exports_term_onto(_Th2)
    end,
    case al_null(maps:get("xa_prof_table", RefFinal, nil)) of
        true -> T0;
        false -> xa_emit_data_prof_table(Mod, T0)
    end.

%% True when data label `nm` belongs to a strictly immutable, read-only static constant family safe to deduplicate.
% local
xa_be_wasm_imm_lbl_p(Nm) ->
    case is_list(Nm) of
        true ->
            case string_eq_at(Nm, 0, "xstr_") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case string_eq_at(Nm, 0, "xsymn_") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case string_eq_at(Nm, 0, "xbign_") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case string_eq_at(Nm, 0, "xen_") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case string_eq_at(Nm, 0, "xbw_df64_") of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case string_eq_at(Nm, 0, "xbw_qsf64_") of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            string_eq_at(Nm, 0, "xbw_dtv_")
                                                    end
                                            end
                                    end
                            end
                    end
            end;
        false -> nil
    end.

%% Collect pure payload ops (`46`/`48`/`49`) immediately following an immutable label, returning `(list ok? payload rest)`.
% local
xa_be_wasm_dedup_take(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [(not (Acc =:= nil orelse Acc =:= [])), lists:reverse(Acc), nil];
        false ->
            Op = al_car(al_car(Xs)),
            case ((Op =:= 0) orelse (Op =:= 50) orelse (Op =:= 51)) of
                true -> [(not (Acc =:= nil orelse Acc =:= [])), lists:reverse(Acc), Xs];
                false -> case ((Op =:= 46) orelse (Op =:= 48) orelse (Op =:= 49)) of
                    true -> xa_be_wasm_dedup_take(al_cdr(Xs), al_cons(al_car(Xs), Acc));
                    false -> [nil, nil, Xs]
                end
            end
    end.

%% Deduplicate identical immutable static data blobs in normalized forward data IR `xs`, returning `(cons new-xs aliases)`.
xa_be_wasm_dedup_loop(Xs, PendAl, Seen, Aliases, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), Aliases);
        false ->
            X = al_car(Xs),
            Op = al_car(X),
            case ((Op =:= 50) orelse (Op =:= 51)) of
                true -> xa_be_wasm_dedup_loop(al_cdr(Xs), Op, Seen, Aliases, al_cons(X, Acc));
                false -> case ((Op =:= 0) andalso al_truthy(xa_be_wasm_imm_lbl_p(al_nth(1, X)))) of
                    true -> Lbl = al_nth(1, X),
                    Tk = xa_be_wasm_dedup_take(al_cdr(Xs), nil),
                    case (not al_truthy(al_nth(0, Tk))) of
                        true -> xa_be_wasm_dedup_loop(al_cdr(Xs), 0, Seen, Aliases, al_cons(X, Acc));
                        false ->
                            Al = case (PendAl > 0) of
                                true -> PendAl;
                                false -> case al_truthy(string_eq_at(Lbl, 0, "xstr_")) of
                                    true -> 50;
                                    false -> 0
                                end
                            end,
                            Key = format_sexp(al_cons(Al, al_nth(1, Tk))),
                            Canon = maps:get(Key, Seen, nil),
                            case (Canon =:= nil orelse Canon =:= []) of
                                true ->
                                    xa_be_wasm_dedup_loop(
                                        al_nth(2, Tk),
                                        0,
                                        al_put(Seen, Key, Lbl),
                                        Aliases,
                                        xa_rev_prepend(al_nth(1, Tk), al_cons(X, Acc))
                                    );
                                false -> xa_be_wasm_dedup_loop(al_nth(2, Tk), 0, Seen, al_put(Aliases, Lbl, Canon), Acc)
                            end
                    end;
                    false -> xa_be_wasm_dedup_loop(al_cdr(Xs), 0, Seen, Aliases, al_cons(X, Acc))
                end
            end
    end.

%% Bind deduplicated alias labels in `aliases` to their canonical label addresses in `amap`.
% local
xa_be_wasm_apply_aliases(Ks, Aliases, Amap) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Amap;
        false ->
            Lbl = al_car(Ks),
            A = maps:get(maps:get(Lbl, Aliases, nil), Amap, nil),
            xa_be_wasm_apply_aliases(
                al_cdr(Ks),
                Aliases,
                case (A =:= nil orelse A =:= []) of
                    true -> Amap;
                    false -> al_put(Amap, Lbl, A)
                end
            )
    end.

%% Jointly shake wasm32 functions, runtime `.data`, pooled raw data, static closures, and interned strings.
%% Deduplicates identical immutable static data blobs and returns `(list segs amap ffi-base ffi-limit mmap-base mc4 live-seen)`.
xa_be_wasm_layout_data_shaken(PreRecs, Nimp, ExportFidxs, BcloRefs, Mc3) ->
    Mod = maps:get("cmod", Mc3, nil),
    OobFidx = xa_be_wasm_fidx("rt_wasm_oob_trap", Mc3),
    Sr = xa_be_wasm_scan_recs(PreRecs, Nimp, OobFidx, #{}, #{}, #{}),
    RtBlks = xa_be_wasm_split_data_blocks(xa_norm_insts(xa_be_wasm_rt_data(BcloRefs)), nil, nil, nil, nil, nil),
    Owndata = xa_be_wasm_own_data(),
    D7 = xa_be_wasm_build_d7(
        Mod,
        maps:get("live-bigs", Mc3, nil),
        maps:get("live-quos", Mc3, nil),
        maps:get("live-syms", Mc3, nil),
        maps:get("qs-bss", Mc3, nil),
        maps:get("qs-data", Mc3, nil)
    ),
    RawBlks = xa_be_wasm_split_data_blocks(
        xa_norm_insts(xa_air_pool_raw_data(xa_cmod_xcmdata(Mod))),
        nil,
        nil,
        nil,
        nil,
        nil
    ),
    BaseRef = begin
        _Th1 = al_put(al_put(al_put(#{}, "rt_static_roots_start", true), "rt_str_empty", true), "rt_semi_size", true),
        _Th2 = xa_be_wasm_collect_data_refs(Owndata, _Th1),
        xa_be_wasm_collect_data_refs(xa_norm_insts(lists:reverse(D7)), _Th2)
    end,
    Jf = xa_be_wasm_joint_loop(
        ExportFidxs,
        #{},
        #{},
        nil,
        BaseRef,
        al_nth(0, Sr),
        al_nth(1, Sr),
        al_nth(2, Sr),
        Mod,
        xa_cmod_xcmfunord(Mod),
        lists:reverse(xa_cmod_xcmstrord(Mod)),
        RtBlks,
        RawBlks,
        Mc3,
        OobFidx
    ),
    LiveSeen = al_nth(0, Jf),
    RefFinal = al_nth(1, Jf),
    Mc3b = xa_be_wasm_alloc_thunks(al_nth(4, Jf), Mc3),
    TailRev = xa_be_wasm_build_tail_rev(Mod, RefFinal),
    Rtdata = xa_be_wasm_flatten_live_blks(RtBlks, RefFinal, nil),
    RawKept = xa_be_wasm_flatten_live_blks(RawBlks, RefFinal, nil),
    OwnKept = case al_truthy(maps:get("mcu-nogc", Mc3b, nil)) of
        true -> xa_be_wasm_shake_own_data(Owndata, RefFinal, al_pairp(maps:get("thunk-ord", Mc3b, nil)), nil);
        false -> Owndata
    end,
    Udata = begin
        _Th1_1 = D7,
        _Th2_1 = xa_emit_data_strs(al_nth(2, Jf), Mod, _Th1_1),
        _Th3 = xa_rev_prepend(RawKept, _Th2_1),
        _Th4 = xa_emit_data_fnclos(al_nth(3, Jf), Mod, _Th3),
        _Th5 = xa_rev_prepend(lists:reverse(TailRev), _Th4),
        _Th6 = lists:reverse(_Th5),
        xa_norm_insts(_Th6)
    end,
    DataRaw = xa_append_fast(Rtdata, xa_append_fast(Udata, OwnKept)),
    Dd = xa_be_wasm_dedup_loop(DataRaw, 0, #{}, #{}, nil),
    DataAll = al_car(Dd),
    Daliases = al_cdr(Dd),
    Base = xa_be_wasm_data_base(Mc3b),
    P1 = xa_be_wasm_data_pass1(DataAll, Base, #{}),
    FfiBase = xa_be_wasm_align(
        case al_truthy(maps:get("mcu-nogc", Mc3b, nil)) of
            true -> al_wrap((al_car(P1) + 4096));
            false -> al_car(P1)
        end,
        65536
    ),
    FfiLimit = (FfiBase + xa_be_wasm_ffi_size(Mc3b)),
    MmapBase = FfiLimit,
    Amap0 = xa_be_wasm_apply_aliases(maps:keys(Daliases), Daliases, al_cdr(P1)),
    Amap = begin
        _Th1_2 = Amap0,
        _Th2_2 = xa_be_wasm_mput("rt_wasm_scratch_cells", xa_be_wasm_scratch(Mc3b), _Th1_2),
        _Th3_1 = xa_be_wasm_mput("rt_wasm_mmap_base", MmapBase, _Th2_2),
        _Th4_1 = xa_be_wasm_mput("rt_wasm_ffi_base", FfiBase, _Th3_1),
        xa_be_wasm_mput("rt_wasm_ffi_limit", FfiLimit, _Th4_1)
    end,
    P2 = xa_be_wasm_data_pass2(DataAll, Base, Amap, Mc3b, nil),
    Segs = xa_be_wasm_segments(lists:reverse(al_car(P2)), Base),
    [Segs, Amap, FfiBase, FfiLimit, MmapBase, al_cdr(P2), LiveSeen].

%% Map every user function label (flbl and clbl) in `fn-lbl-map` back to its AIR function name.
% local
xa_be_wasm_ufn_lbl_rev(Flm, Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            Nm = al_car(Ks),
            H = maps:get(Nm, Flm, nil),
            case (H =:= nil orelse H =:= []) of
                true -> xa_be_wasm_ufn_lbl_rev(Flm, al_cdr(Ks), M);
                false ->
                    M1 = case is_list(al_nth(0, H)) of
                        true -> al_put(M, al_nth(0, H), Nm);
                        false -> M
                    end,
                    M2 = case is_list(al_nth(1, H)) of
                        true -> al_put(M1, al_nth(1, H), Nm);
                        false -> M1
                    end,
                    xa_be_wasm_ufn_lbl_rev(Flm, al_cdr(Ks), M2)
            end
    end.

%% Resolve an AIR callee or label string `s` to a user function name in `ufn-set`, or nil.
% local
xa_be_wasm_ufn_resolve(S, UfnSet, LblRev) ->
    case (not is_list(S)) of
        true -> nil;
        false -> case (not al_null(maps:get(S, UfnSet, nil))) of
            true -> S;
            false -> Hit = maps:get(S, LblRev, nil),
            case (is_list(Hit) andalso (not al_null(maps:get(Hit, UfnSet, nil)))) of
                true -> Hit;
                false -> nil
            end
        end
    end.

%% Collect user function names referenced by instructions `i..n-1` of a block.
% local
xa_be_wasm_ufn_scan_insts(Insts, I, N, UfnSet, LblRev, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Cand = case ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "h.clo.new")) of
                true -> xa_air_v_callee_name(Args);
                false -> case (Op =:= "l.sym.addr") of
                    true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                    false -> nil
                end
            end,
            Hit = case (Cand =:= nil orelse Cand =:= []) of
                true -> nil;
                false -> xa_be_wasm_ufn_resolve(Cand, UfnSet, LblRev)
            end,
            xa_be_wasm_ufn_scan_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                UfnSet,
                LblRev,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Acc;
                    false -> al_cons(Hit, Acc)
                end
            )
    end.

%% Collect user function names referenced by blocks `bi..nb-1` (instructions and terminators).
% local
xa_be_wasm_ufn_scan_blks(Blks, Bi, Nb, UfnSet, LblRev, Acc) ->
    case (Bi >= Nb) of
        true -> Acc;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Insts = xa_air_blk_insts(B),
            A1 = xa_be_wasm_ufn_scan_insts(Insts, 0, xa_air_v_ninsts(Insts), UfnSet, LblRev, Acc),
            Tm = xa_air_blk_term(B),
            Op = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Hit = case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u")) of
                true -> xa_be_wasm_ufn_resolve(xa_air_v_callee_name(xa_air_term_args(Tm)), UfnSet, LblRev);
                false -> nil
            end,
            xa_be_wasm_ufn_scan_blks(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                UfnSet,
                LblRev,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> A1;
                    false -> al_cons(Hit, A1)
                end
            )
    end.

%% Worklist DFS marking every user function transitively reachable from `wl`.
% local
xa_be_wasm_ufn_reach(Wl, Seen, FnMap, UfnSet, LblRev) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false -> case (not al_null(maps:get(al_car(Wl), Seen, nil))) of
            true -> xa_be_wasm_ufn_reach(al_cdr(Wl), Seen, FnMap, UfnSet, LblRev);
            false -> Nm = al_car(Wl),
            F = maps:get(Nm, FnMap, nil),
            Blks = case (F =:= nil orelse F =:= []) of
                true -> nil;
                false -> xa_air_fn_blocks(F)
            end,
            Refs = case (Blks =:= nil orelse Blks =:= []) of
                true -> nil;
                false -> xa_be_wasm_ufn_scan_blks(Blks, 0, xa_air_v_nblks(Blks), UfnSet, LblRev, nil)
            end,
            xa_be_wasm_ufn_reach(
                xa_rev_prepend(Refs, al_cdr(Wl)),
                al_put(Seen, Nm, true),
                FnMap,
                UfnSet,
                LblRev
            )
        end
    end.

%% Index AIR functions by name into `(cons name->fn name->t)`.
% local
xa_be_wasm_index_fns(Fns, FnM, SetM) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(FnM, SetM);
        false ->
            F = al_car(Fns),
            Nm = xa_air_fn_name(F),
            xa_be_wasm_index_fns(al_cdr(Fns), al_put(FnM, Nm, F), al_put(SetM, Nm, true))
    end.

%% Collect export-c Alien target names into root list `acc`.
% local
xa_be_wasm_exp_targets(Exps, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> Acc;
        false -> xa_be_wasm_exp_targets(al_cdr(Exps), al_cons(xa_ffi_exp_alien_fn(al_car(Exps)), Acc))
    end.

%% Filter AIR functions to those marked in `seen`, preserving module order.
% local
xa_be_wasm_filter_air_fns(Fns, Seen, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fns),
            xa_be_wasm_filter_air_fns(
                al_cdr(Fns),
                Seen,
                case al_null(maps:get(xa_air_fn_name(F), Seen, nil)) of
                    true -> Acc;
                    false -> al_cons(F, Acc)
                end
            )
    end.

%% Collect callback Alien target names from `cbs` into root list `acc`.
% local
xa_be_wasm_cb_targets(Cbs, Acc) ->
    case (Cbs =:= nil orelse Cbs =:= []) of
        true -> Acc;
        false -> xa_be_wasm_cb_targets(al_cdr(Cbs), al_cons(al_nth(1, al_car(Cbs)), Acc))
    end.

%% Map every live AIR function name in `kept` to its function code label `flbl` via `fn-lbl-map`.
% local
xa_obj_kept_flbls(Kept, Flm, M) ->
    case (Kept =:= nil orelse Kept =:= []) of
        true -> M;
        false ->
            Nm = xa_air_fn_name(al_car(Kept)),
            H = maps:get(Nm, Flm, nil),
            xa_obj_kept_flbls(
                al_cdr(Kept),
                Flm,
                case ((is_list(H) andalso H =/= []) andalso is_list(al_nth(0, H))) of
                    true -> al_put(M, al_nth(0, H), true);
                    false -> M
                end
            )
    end.

%% Shake dead user AIR functions from entry roots (`main`/`xa-cli-main`, `top-fn`, `export-c` and `ffi-callback`
%% targets) before codegen & runtime lowering. Returns `(list shaken-lmod kept-fn-map kept-flbl-map)`.
xa_obj_shake_user_lmod_pair(Lmod, Cmod, TopFn, FnLblMap, LibP, Exps, Cbs) ->
    Ufns = xa_air_mod_funcs(Lmod),
    Idx = xa_be_wasm_index_fns(Ufns, #{}, #{}),
    FnM = al_car(Idx),
    UfnSet = al_cdr(Idx),
    LblRev = xa_be_wasm_ufn_lbl_rev(FnLblMap, maps:keys(FnLblMap), #{}),
    R0 = xa_be_wasm_cb_targets(Cbs, xa_be_wasm_exp_targets(Exps, nil)),
    R1 = case (is_list(TopFn) andalso (not al_null(maps:get(TopFn, UfnSet, nil)))) of
        true -> al_cons(TopFn, R0);
        false -> R0
    end,
    R2 = case al_truthy(LibP) of
        true -> R1;
        false ->
            Ra = case (not al_null(maps:get("xa-cli-main", UfnSet, nil))) of
                true -> al_cons("xa-cli-main", R1);
                false -> R1
            end,
            case (not al_null(maps:get("main", UfnSet, nil))) of
                true -> al_cons("main", Ra);
                false -> Ra
            end
    end,
    Seen = xa_be_wasm_ufn_reach(R2, #{}, FnM, UfnSet, LblRev),
    Kept = xa_be_wasm_filter_air_fns(Ufns, Seen, nil),
    Kflbls = xa_obj_kept_flbls(Kept, FnLblMap, #{}),
    [
        xa_air_mk_mod(xa_air_mod_name(Lmod), xa_air_mod_data(Lmod), Kept, xa_air_mod_attrs(Lmod)),
        Seen,
        Kflbls
    ].

%% Shake dead user AIR functions from Wasm32 entry roots (`main`/`xa-cli-main`, `top-fn`, `export-c` targets) before
%% runtime lowering so dead user modules never pull in runtime routines, symbols, or quotes.
xa_be_wasm_shake_user_lmod(Lmod, Cmod, TopFn, FnLblMap, LibP, Exps) ->
    Ufns = xa_air_mod_funcs(Lmod),
    Idx = xa_be_wasm_index_fns(Ufns, #{}, #{}),
    FnM = al_car(Idx),
    UfnSet = al_cdr(Idx),
    LblRev = xa_be_wasm_ufn_lbl_rev(FnLblMap, maps:keys(FnLblMap), #{}),
    R0 = xa_be_wasm_exp_targets(Exps, nil),
    R1 = case ((not al_null(xa_cmod_xcmtops(Cmod))) andalso
        is_list(TopFn) andalso
        (not al_null(maps:get(TopFn, UfnSet, nil)))) of
        true -> al_cons(TopFn, R0);
        false -> R0
    end,
    R2 = case al_truthy(LibP) of
        true -> R1;
        false -> case (not al_null(maps:get("xa-cli-main", UfnSet, nil))) of
            true -> al_cons("xa-cli-main", R1);
            false -> case (not al_null(maps:get("main", UfnSet, nil))) of
                true -> al_cons("main", R1);
                false -> R1
            end
        end
    end,
    Seen = xa_be_wasm_ufn_reach(R2, #{}, FnM, UfnSet, LblRev),
    Kept = xa_be_wasm_filter_air_fns(Ufns, Seen, nil),
    xa_air_mk_mod(xa_air_mod_name(Lmod), xa_air_mod_data(Lmod), Kept, xa_air_mod_attrs(Lmod)).

%% True when string `s` contains substring `needle`.
% local
xa_be_wasm_str_has_p(S, Needle) ->
    (is_list(S) andalso (string_find(S, Needle, 0) >= 0)).

%% Mark all optional subtypes conservatively present (used when a dynamic allocation header is seen).
% local
xa_be_wasm_caps_all_subtypes(M) ->
    _Th1 = M,
    _Th2 = xa_be_wasm_mput("uses-heap", true, _Th1),
    _Th3 = xa_be_wasm_mput("has-f64", true, _Th2),
    _Th4 = xa_be_wasm_mput("has-f32v", true, _Th3),
    _Th5 = xa_be_wasm_mput("has-f64v", true, _Th4),
    _Th6 = xa_be_wasm_mput("has-i32v", true, _Th5),
    _Th7 = xa_be_wasm_mput("has-i64v", true, _Th6),
    _Th8 = xa_be_wasm_mput("has-u8v", true, _Th7),
    _Th9 = xa_be_wasm_mput("has-f64s", true, _Th8),
    _Th10 = xa_be_wasm_mput("has-i64s", true, _Th9),
    _Th11 = xa_be_wasm_mput("has-slice", true, _Th10),
    _Th12 = xa_be_wasm_mput("has-map", true, _Th11),
    _Th13 = xa_be_wasm_mput("has-vec", true, _Th12),
    _Th14 = xa_be_wasm_mput("has-big", true, _Th13),
    _Th15 = xa_be_wasm_mput("has-pid", true, _Th14),
    _Th16 = xa_be_wasm_mput("has-ext-bytes", true, _Th15),
    xa_be_wasm_mput("has-mut-bytes", true, _Th16).

%% Update capability flags from an immediate `l.alloc` / `l.alloc.fill` header word.
% local
xa_be_wasm_caps_alloc_hdr(OpH, M) ->
    case (not (xa_air_v_op_tag(OpH) =:= 'imm-i')) of
        true -> xa_be_wasm_caps_all_subtypes(M);
        false ->
            Sub = (xa_air_v_op_arg1(OpH) band 248),
            case (Sub =:= 24) of
                true -> al_put(al_put(M, "uses-heap", true), "uses-syms", true);
                false -> case (Sub =:= 48) of
                    true -> al_put(al_put(M, "uses-heap", true), "has-big", true);
                    false -> case (Sub =:= 56) of
                        true -> al_put(al_put(M, "uses-heap", true), "has-f64v", true);
                        false -> case (Sub =:= 72) of
                            true -> al_put(al_put(M, "uses-heap", true), "has-pid", true);
                            false -> case (Sub =:= 88) of
                                true -> al_put(al_put(M, "uses-heap", true), "has-f32v", true);
                                false -> case (Sub =:= 104) of
                                    true -> al_put(al_put(M, "uses-heap", true), "has-vec", true);
                                    false -> case (Sub =:= 120) of
                                        true -> al_put(al_put(al_put(M, "uses-heap", true), "has-f64s", true), "has-f64", true);
                                        false -> case (Sub =:= 136) of
                                            true -> al_put(al_put(M, "uses-heap", true), "has-i64v", true);
                                            false -> case (Sub =:= 64) of
                                                true -> al_put(al_put(M, "uses-heap", true), "has-ext-bytes", true);
                                                false -> case (Sub =:= 96) of
                                                    true -> al_put(al_put(M, "uses-heap", true), "has-mut-bytes", true);
                                                    false -> case (Sub =:= 152) of
                                                        true -> al_put(al_put(M, "uses-heap", true), "has-i64s", true);
                                                        false -> case (Sub =:= 168) of
                                                            true -> al_put(al_put(M, "uses-heap", true), "has-map", true);
                                                            false -> case (Sub =:= 184) of
                                                                true -> al_put(al_put(M, "uses-heap", true), "has-i32v", true);
                                                                false -> case (Sub =:= 200) of
                                                                    true -> al_put(al_put(M, "uses-heap", true), "has-slice", true);
                                                                    false -> case (Sub =:= 216) of
                                                                        true -> al_put(al_put(M, "uses-heap", true), "has-f64", true);
                                                                        false -> case (Sub =:= 248) of
                                                                            true -> al_put(al_put(M, "uses-heap", true), "has-u8v", true);
                                                                            false -> al_put(M, "uses-heap", true)
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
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

%% Update capability flags from a runtime callee or builtin-closure target name `nm`.
% local
xa_be_wasm_caps_rt_name(Nm, M) ->
    case ((not is_list(Nm)) orelse (not al_truthy(string_eq_at(Nm, 0, "rt_")))) of
        true -> M;
        false ->
            M0 = case (al_truthy(xa_be_wasm_rt_nogc_p(Nm)) orelse
                al_truthy(string_eq_at(Nm, 0, "rt_err_")) orelse
                (Nm =:= "rt_fatal_str") orelse
                (Nm =:= "rt_div_zero") orelse
                (Nm =:= "rt_prim_oob") orelse
                (Nm =:= "rt_sb_stack_err")) of
                true -> M;
                false -> al_put(M, "uses-heap", true)
            end,
            M1 = case ((Nm =:= "rt_intern_buf") orelse
                (Nm =:= "rt_intern_buf_ptr") orelse
                (Nm =:= "rt_b_string_to_symbol") orelse
                (Nm =:= "rt_b_sym") orelse
                (Nm =:= "rt_str_range_to_sym") orelse
                (Nm =:= "rt_b_slice_to_symbol") orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "parse_lisp")) orelse
                (Nm =:= "rt_b_format_program") orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "wire_dec"))) of
                true -> al_put(M0, "uses-syms", true);
                false -> M0
            end,
            M2 = case (al_truthy(string_eq_at(Nm, 0, "rt_arena_")) orelse
                (Nm =:= "rt_b_pmap_vec") orelse
                (Nm =:= "rt_b_pfold") orelse
                (Nm =:= "rt_b_par_run") orelse
                (Nm =:= "rt_b_future") orelse
                (Nm =:= "rt_b_force")) of
                true -> al_put(M1, "uses-arena", true);
                false -> M1
            end,
            M3 = case (al_truthy(xa_be_wasm_str_has_p(Nm, "ffi_cleanup")) orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "val_to_cstr"))) of
                true -> al_put(M2, "uses-ffi-cleanup", true);
                false -> M2
            end,
            M4 = case (al_truthy(xa_be_wasm_str_has_p(Nm, "f64")) orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "f32")) orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "f16")) orelse
                (Nm =:= "rt_b_sys_wall_seconds") orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "parse_lisp")) orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "wire_dec"))) of
                true -> al_put(M3, "has-f64", true);
                false -> M3
            end,
            M5 = case (al_truthy(xa_be_wasm_str_has_p(Nm, "f32_vec")) orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "ext_bytes_f32"))) of
                true -> al_put(M4, "has-f32v", true);
                false -> M4
            end,
            M6 = case (al_truthy(xa_be_wasm_str_has_p(Nm, "f64_vec")) orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "ext_bytes_f32_dot_batch")) orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "ext_bytes_f32_beam_search")) orelse
                (Nm =:= "rt_b_f32_vec_dot_batch") orelse
                (Nm =:= "rt_b_f32_vec_dot_rows")) of
                true -> al_put(M5, "has-f64v", true);
                false -> M5
            end,
            M7 = case (al_truthy(xa_be_wasm_str_has_p(Nm, "i32_vec")) orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "ext_bytes_f32_dot_batch"))) of
                true -> al_put(M6, "has-i32v", true);
                false -> M6
            end,
            M8 = case (al_truthy(xa_be_wasm_str_has_p(Nm, "i64_vec")) orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "ext_bytes_f32_beam_search"))) of
                true -> al_put(M7, "has-i64v", true);
                false -> M7
            end,
            M9 = case (al_truthy(xa_be_wasm_str_has_p(Nm, "u8_vec")) orelse
                (Nm =:= "rt_b_bytes_from_tvec") orelse
                (Nm =:= "rt_b_fd_pread_u8")) of
                true -> al_put(M8, "has-u8v", true);
                false -> M8
            end,
            M10 = case al_truthy(xa_be_wasm_str_has_p(Nm, "slice")) of
                true -> al_put(M9, "has-slice", true);
                false -> M9
            end,
            M10b = case al_truthy(xa_be_wasm_str_has_p(Nm, "ext_bytes")) of
                true -> al_put(M10, "has-ext-bytes", true);
                false -> M10
            end,
            M10c = case al_truthy(xa_be_wasm_str_has_p(Nm, "mut_bytes")) of
                true -> al_put(M10b, "has-mut-bytes", true);
                false -> M10b
            end,
            M11 = case (al_truthy(xa_be_wasm_str_has_p(Nm, "_map")) orelse
                (Nm =:= "rt_b_make_map") orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "parse_lisp")) orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "wire_dec"))) of
                true -> al_put(M10c, "has-map", true);
                false -> M10c
            end,
            M12 = case (al_truthy(xa_be_wasm_str_has_p(Nm, "_vec")) orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "vecx")) orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "parse_lisp")) orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "wire_dec"))) of
                true -> al_put(M11, "has-vec", true);
                false -> M11
            end,
            M12b = case ((Nm =:= "rt_b_spawn") orelse (Nm =:= "rt_b_self") orelse (Nm =:= "rt_b_make_pid")) of
                true -> al_put(M12, "has-pid", true);
                false -> M12
            end,
            M13 = case al_truthy(xa_be_wasm_str_has_p(Nm, "wire_dec")) of
                true -> xa_be_wasm_caps_all_subtypes(M12b);
                false -> M12b
            end,
            case (al_truthy(xa_be_wasm_str_has_p(Nm, "big")) orelse
                (Nm =:= "rt_cstr_to_num") orelse
                (Nm =:= "rt_i64_to_val") orelse
                (Nm =:= "rt_u64_to_val") orelse
                (Nm =:= "rt_w1d_u64_to_val") orelse
                (Nm =:= "rt_w1d_i64_to_val") orelse
                (Nm =:= "rt_w1d_i128_to_val") orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "rt_b_u64")) orelse
                (Nm =:= "rt_w1d_raws_at") orelse
                (Nm =:= "rt_add2") orelse
                (Nm =:= "rt_sub2") orelse
                (Nm =:= "rt_mul2") orelse
                (Nm =:= "rt_div2") orelse
                (Nm =:= "rt_mod2") orelse
                (Nm =:= "rt_add2_fold") orelse
                (Nm =:= "rt_sub2_fold") orelse
                (Nm =:= "rt_mul2_fold") orelse
                (Nm =:= "rt_neg") orelse
                (Nm =:= "rt_b_add") orelse
                (Nm =:= "rt_b_sub") orelse
                (Nm =:= "rt_b_mul") orelse
                (Nm =:= "rt_b_int") orelse
                (Nm =:= "rt_b_string_to_number") orelse
                (Nm =:= "rt_b_f64_to_int") orelse
                (Nm =:= "rt_b_f64_to_bits") orelse
                (Nm =:= "rt_b_sys_time_ns") orelse
                (Nm =:= "rt_b_bytes_u64_at") orelse
                (Nm =:= "rt_b_bytes_i64_at") orelse
                (Nm =:= "rt_b_bytes_xxh64") orelse
                (Nm =:= "rt_b_i32_vec_sum") orelse
                (Nm =:= "rt_b_i32_vec_dot") orelse
                (Nm =:= "rt_vref_i64s") orelse
                (Nm =:= "rt_ext_bytes_u64_at") orelse
                (Nm =:= "rt_ext_bytes_i64_at") orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "parse_lisp")) orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "wire_dec")) orelse
                (Nm =:= "rt_ffi_i64_to_val") orelse
                (Nm =:= "rt_ffi_u64_to_val") orelse
                (Nm =:= "rt_ffi_read_i64") orelse
                (Nm =:= "rt_ffi_read_u64_be") orelse
                al_truthy(xa_be_wasm_str_has_p(Nm, "i64_vec"))) of
                true -> al_put(M13, "has-big", true);
                false -> M13
            end
    end.

%% Push vector elements `0..i` of `v` onto worklist `wl`.
% local
xa_be_wasm_caps_push_vec(V, I, Wl) ->
    case (I < 0) of
        true -> Wl;
        false -> xa_be_wasm_caps_push_vec(V, al_wrap((I - 1)), al_cons(al_at(V, I), Wl))
    end.

%% Push map keys and values of `mp` onto worklist `wl`.
% local
xa_be_wasm_caps_push_map(Ks, Mp, Wl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Wl;
        false ->
            K = al_car(Ks),
            xa_be_wasm_caps_push_map(al_cdr(Ks), Mp, [K | al_cons(maps:get(K, Mp, nil), Wl)])
    end.

%% Recursively scan quoted/data constant payloads on worklist `wl` for floats, BigInts, symbols, vecs, and maps.
% local
xa_be_wasm_caps_scan_qval(Wl, M) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> M;
        false ->
            X = al_car(Wl),
            Rem = al_cdr(Wl),
            case (X =:= nil orelse X =:= []) of
                true -> xa_be_wasm_caps_scan_qval(Rem, M);
                false -> case is_float(X) of
                    true -> xa_be_wasm_caps_scan_qval(Rem, al_put(M, "has-f64", true));
                    false -> case is_number(X) of
                        true -> xa_be_wasm_caps_scan_qval(
                            Rem,
                            case al_truthy(xa_be_a64_fixnum_fits(X)) of
                                true -> M;
                                false -> al_put(al_put(M, "has-big", true), "uses-heap", true)
                            end
                        );
                        false -> case is_atom(X) of
                            true -> xa_be_wasm_caps_scan_qval(
                                Rem,
                                case (string:lowercase(al_str(X)) =:= "t") of
                                    true -> M;
                                    false -> al_put(al_put(M, "uses-syms", true), "uses-heap", true)
                                end
                            );
                            false -> case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= '__xa_vec_lit')) of
                                true -> xa_be_wasm_caps_scan_qval(
                                    al_cons(al_cdr(X), Rem),
                                    al_put(al_put(M, "has-vec", true), "uses-heap", true)
                                );
                                false -> case ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= '__xa_map_lit')) of
                                    true -> xa_be_wasm_caps_scan_qval(
                                        al_cons(al_cdr(X), Rem),
                                        al_put(al_put(M, "has-map", true), "uses-heap", true)
                                    );
                                    false -> case (is_list(X) andalso X =/= []) of
                                        true -> xa_be_wasm_caps_scan_qval([al_car(X) | al_cons(al_cdr(X), Rem)], al_put(M, "uses-heap", true));
                                        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                                            true -> xa_be_wasm_caps_scan_qval(
                                                xa_be_wasm_caps_push_vec(X, al_wrap((al_len(X) - 1)), Rem),
                                                al_put(al_put(al_put(M, "has-vec", true), "uses-syms", true), "uses-heap", true)
                                            );
                                            false -> case is_map(X) of
                                                true -> xa_be_wasm_caps_scan_qval(
                                                    xa_be_wasm_caps_push_map(maps:keys(X), X, Rem),
                                                    al_put(al_put(al_put(M, "has-map", true), "uses-syms", true), "uses-heap", true)
                                                );
                                                false -> xa_be_wasm_caps_scan_qval(Rem, M)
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

%% Update capability flags from an `imm-data` label looked up in `dm` (scanning vector/map/pair payloads recursively).
% local
xa_be_wasm_caps_data_lbl(Lbl, Dm, M) ->
    E = case (Dm =:= nil orelse Dm =:= []) of
        true -> nil;
        false -> maps:get(Lbl, Dm, nil)
    end,
    case (E =:= nil orelse E =:= []) of
        true -> M;
        false ->
            Kd = al_nth(0, E),
            Pl = al_nth(1, E),
            case (Kd =:= "symbol") of
                true -> al_put(al_put(M, "uses-syms", true), "uses-heap", true);
                false -> case (Kd =:= "bigint") of
                    true -> al_put(al_put(M, "has-big", true), "uses-heap", true);
                    false -> case (Kd =:= "f64") of
                        true -> al_put(M, "has-f64", true);
                        false -> case (Kd =:= "u8-vec") of
                            true -> al_put(M, "has-u8v", true);
                            false -> case (Kd =:= "i32-vec") of
                                true -> al_put(M, "has-i32v", true);
                                false -> case (Kd =:= "i64-vec") of
                                    true -> al_put(M, "has-i64v", true);
                                    false -> case (Kd =:= "map") of
                                        true -> xa_be_wasm_caps_scan_qval(
                                            [Pl],
                                            al_put(al_put(al_put(M, "has-map", true), "uses-syms", true), "uses-heap", true)
                                        );
                                        false -> case (Kd =:= "vec") of
                                            true -> xa_be_wasm_caps_scan_qval(
                                                [Pl],
                                                al_put(al_put(al_put(M, "has-vec", true), "uses-syms", true), "uses-heap", true)
                                            );
                                            false -> case (Kd =:= "pair") of
                                                true -> xa_be_wasm_caps_scan_qval([Pl], al_put(M, "uses-heap", true));
                                                false -> M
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

%% Update capability flags from one operand list `ops` (`const-p` true only for `h.const` where `imm-sym`/`imm-i` are values).
% local
xa_be_wasm_caps_ops(Ops, Dm, ConstP, M) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> M;
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            A1 = xa_air_v_op_arg1(Op),
            M1 = case (al_truthy(ConstP) andalso (Tg =:= 'imm-sym')) of
                true -> case (string:lowercase(al_str(A1)) =:= "t") of
                    true -> M;
                    false -> al_put(al_put(M, "uses-syms", true), "uses-heap", true)
                end;
                false -> case (Tg =:= 'imm-f') of
                    true -> al_put(M, "has-f64", true);
                    false -> case (al_truthy(ConstP) andalso
                        (Tg =:= 'imm-i') andalso
                        is_number(A1) andalso
                        (not is_float(A1)) andalso
                        (not al_truthy(xa_be_a64_fixnum_fits(A1)))) of
                        true -> al_put(al_put(M, "has-big", true), "uses-heap", true);
                        false -> case (Tg =:= 'imm-data') of
                            true -> xa_be_wasm_caps_data_lbl(A1, Dm, M);
                            false -> M
                        end
                    end
                end
            end,
            xa_be_wasm_caps_ops(al_cdr(Ops), Dm, ConstP, M1)
    end.

%% Scan instructions `i..n-1` of a user AIR block updating capability flags `m`.
% local
xa_be_wasm_caps_insts(Insts, I, N, Dm, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            M1 = xa_be_wasm_caps_ops(Args, Dm, (Op =:= "h.const"), M),
            M2 = case ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")) of
                true -> xa_be_wasm_caps_rt_name(xa_air_v_callee_name(Args), M1);
                false -> case ((Op =:= "l.alloc") orelse (Op =:= "l.alloc.fill")) of
                    true -> xa_be_wasm_caps_alloc_hdr(al_nth(1, Args), M1);
                    false -> case (Op =:= "h.clo.new") of
                        true -> M1b = case (xa_list_len(Args) > 1) of
                            true -> al_put(M1, "uses-heap", true);
                            false -> M1
                        end,
                        Bi = xa_builtin_info(xa_air_v_callee_name(Args)),
                        case (Bi =:= nil orelse Bi =:= []) of
                            true -> M1b;
                            false -> xa_be_wasm_caps_rt_name(al_nth(1, Bi), M1b)
                        end;
                        false -> case ((Op =:= "h.arena.enter") orelse (Op =:= "h.arena.exit")) of
                            true -> al_put(al_put(M1, "uses-arena", true), "uses-heap", true);
                            false -> case ((Op =:= "call.clo") orelse (Op =:= "h.mv.call")) of
                                true -> al_put(M1, "uses-heap", true);
                                false -> M1
                            end
                        end
                    end
                end
            end,
            xa_be_wasm_caps_insts(Insts, al_wrap((I + 1)), N, Dm, M2)
    end.

%% Scan all blocks and terminators of one user AIR function updating capability flags `m`.
% local
xa_be_wasm_caps_blks(Blks, Bi, Nb, Dm, M) ->
    case (Bi >= Nb) of
        true -> M;
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Insts = xa_air_blk_insts(B),
            M1 = xa_be_wasm_caps_insts(Insts, 0, xa_air_v_ninsts(Insts), Dm, M),
            Tm = xa_air_blk_term(B),
            Op = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Args = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            M2 = xa_be_wasm_caps_ops(Args, Dm, nil, M1),
            M3 = case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u") orelse (Op =:= "tailcall.rt")) of
                true -> xa_be_wasm_caps_rt_name(xa_air_v_callee_name(Args), M2);
                false -> M2
            end,
            xa_be_wasm_caps_blks(Blks, al_wrap((Bi + 1)), Nb, Dm, M3)
    end.

%% Scan all user functions `fns` for capability flags.
% local
xa_be_wasm_caps_fns(Fns, Dm, M) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> M;
        false ->
            Blks = xa_air_fn_blocks(al_car(Fns)),
            xa_be_wasm_caps_fns(al_cdr(Fns), Dm, xa_be_wasm_caps_blks(Blks, 0, xa_air_v_nblks(Blks), Dm, M))
    end.

%% Update capability flags from export-c parameter types (which allocate strings/f64/BigInts on entry).
% local
xa_be_wasm_caps_exp_params(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            Ty = al_str(al_cdr(al_car(Ps))),
            M1 = case ((Ty =:= "f64") orelse (Ty =:= "f32")) of
                true -> al_put(al_put(M, "has-f64", true), "uses-heap", true);
                false -> case ((Ty =:= "i64") orelse (Ty =:= "u64") orelse (Ty =:= "int")) of
                    true -> al_put(al_put(M, "has-big", true), "uses-heap", true);
                    false -> case ((Ty =:= "c-str") orelse (Ty =:= "c-bytes")) of
                        true -> al_put(M, "uses-heap", true);
                        false -> case (Ty =:= "c-mut-bytes") of
                            true -> al_put(al_put(al_put(M, "uses-heap", true), "uses-ffi-cleanup", true), "has-mut-bytes", true);
                            false -> M
                        end
                    end
                end
            end,
            xa_be_wasm_caps_exp_params(al_cdr(Ps), M1)
    end.

%% Update capability flags across all export-c descriptors `exps`.
% local
xa_be_wasm_caps_exps(Exps, M) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> M;
        false -> xa_be_wasm_caps_exps(al_cdr(Exps), xa_be_wasm_caps_exp_params(xa_ffi_exp_params(al_car(Exps)), M))
    end.

%% Update capability flags from all referenced builtin-closure target names `flbls`.
% local
xa_be_wasm_caps_flbls(Flbls, M) ->
    case (Flbls =:= nil orelse Flbls =:= []) of
        true -> M;
        false -> xa_be_wasm_caps_flbls(al_cdr(Flbls), xa_be_wasm_caps_rt_name(al_car(Flbls), M))
    end.

%% Update capability flags from extern-c return types (host imports returning f64/f32/i64/u64 can introduce floats/BigInts).
% local
xa_be_wasm_caps_exts(Exts, M) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> M;
        false ->
            Rt = al_str(xa_ffi_ext_ret(al_car(Exts))),
            M1 = case ((Rt =:= "f64") orelse (Rt =:= "f32")) of
                true -> al_put(al_put(M, "has-f64", true), "uses-heap", true);
                false -> case ((Rt =:= "i64") orelse (Rt =:= "u64") orelse (Rt =:= "int")) of
                    true -> al_put(al_put(M, "has-big", true), "uses-heap", true);
                    false -> M
                end
            end,
            xa_be_wasm_caps_exts(al_cdr(Exts), M1)
    end.

%% Compute closed-world capability and constructible-subtype flags for a shaken wasm32 user module.
xa_be_wasm_analyze_caps(Lmod, Dm, Exps, Exts, BcloFlbls) ->
    M0 = case (is_list(Exts) andalso Exts =/= []) of
        true -> xa_be_wasm_caps_exts(Exts, al_put(#{}, "uses-ffi-cleanup", true));
        false -> #{}
    end,
    M1 = xa_be_wasm_caps_exps(Exps, M0),
    M2 = xa_be_wasm_caps_flbls(BcloFlbls, M1),
    M3 = xa_be_wasm_caps_fns(xa_air_mod_funcs(Lmod), Dm, M2),
    case al_truthy(maps:get("uses-syms", M3, nil)) of
        true -> al_put(M3, "uses-heap", true);
        false -> M3
    end.

%% Scan compiled record bodies for referenced `xsym_*`, `xbig_*`, and `xq_*` data labels into set `m`.
% local
xa_be_wasm_rec_data_lbls(Rev, M) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> M;
        false ->
            X = al_car(Rev),
            xa_be_wasm_rec_data_lbls(
                al_cdr(Rev),
                case ((is_list(X) andalso X =/= []) andalso ((al_car(X) =:= a32) orelse (al_car(X) =:= a64))) of
                    true -> al_put(M, al_nth(1, X), true);
                    false -> M
                end
            )
    end.

%% Collect referenced data labels across a list of compiled function records.
% local
xa_be_wasm_recs_data_lbls(Recs, M) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> M;
        false -> xa_be_wasm_recs_data_lbls(al_cdr(Recs), xa_be_wasm_rec_data_lbls(al_nth(4, al_car(Recs)), M))
    end.

%% Filter `(id . val)` entries to those whose `<pfx><id>` label appears in `ref`.
% local
xa_be_wasm_filter_id_ents(Ents, Pfx, Mod, Ref, Acc) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ent = al_car(Ents),
            Lbl = xa_obj_sym(Pfx, al_car(Ent), Mod),
            xa_be_wasm_filter_id_ents(
                al_cdr(Ents),
                Pfx,
                Mod,
                Ref,
                case al_null(maps:get(Lbl, Ref, nil)) of
                    true -> Acc;
                    false -> al_cons(Ent, Acc)
                end
            )
    end.

%% Collect symbol and BigInt labels needed by quoted literal `qv` onto set `ref`.
% local
xa_be_wasm_quote_refs(Qv, Mod, Ref) ->
    case (Qv =:= nil orelse Qv =:= []) of
        true -> Ref;
        false -> case is_atom(Qv) of
            true -> Low = string:lowercase(al_str(Qv)),
            case (Low =:= "t") of
                true -> Ref;
                false ->
                    Hit = xa_sb_get(Low, xa_cmod_xcmsyms(Mod)),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> Ref;
                        false -> al_put(Ref, xa_obj_sym("xsym_", al_cdr(Hit), Mod), true)
                    end
            end;
            false -> case (is_number(Qv) andalso (not is_float(Qv)) andalso (not al_truthy(xa_be_a64_fixnum_fits(Qv)))) of
                true -> Hit_1 = xa_sb_get(al_str(Qv), xa_cmod_xcmbigs(Mod)),
                case (Hit_1 =:= nil orelse Hit_1 =:= []) of
                    true -> Ref;
                    false -> al_put(Ref, xa_obj_sym("xbig_", al_cdr(Hit_1), Mod), true)
                end;
                false -> case (is_list(Qv) andalso Qv =/= []) of
                    true -> xa_be_wasm_quote_refs_list(Qv, Mod, Ref);
                    false -> Ref
                end
            end
        end
    end.

%% Collect symbol and BigInt labels across a quoted list spine (including dotted tails).
% local
xa_be_wasm_quote_refs_list(Xs, Mod, Ref) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Ref;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_be_wasm_quote_refs_list(al_cdr(Xs), Mod, xa_be_wasm_quote_refs(al_car(Xs), Mod, Ref));
            false -> xa_be_wasm_quote_refs(Xs, Mod, Ref)
        end
    end.

%% Collect symbol and BigInt labels across all live quotes `quos`.
% local
xa_be_wasm_quotes_refs(Quos, Mod, Ref) ->
    case (Quos =:= nil orelse Quos =:= []) of
        true -> Ref;
        false -> xa_be_wasm_quotes_refs(al_cdr(Quos), Mod, xa_be_wasm_quote_refs(al_cdr(al_car(Quos)), Mod, Ref))
    end.

%% Generate compact `xa_init_program`: loops over packed symbol/BigInt blobs and initializes only live quotes/tops.
%% Records `(live-syms live-bigs live-quos has-init)` in `mc3`; returns `(cons record mc3)`.
xa_be_wasm_gen_init_program_diet(TopFn, Recs, Mc0) ->
    Ref0 = xa_be_wasm_recs_data_lbls(Recs, #{}),
    Cm0 = maps:get("cmod", Mc0, nil),
    Lquos = xa_be_wasm_filter_id_ents(lists:reverse(xa_cmod_xcmquos(Cm0)), "xq_", Cm0, Ref0, nil),
    Mc = xa_be_wasm_q_intern_all(Lquos, Mc0),
    Cm = maps:get("cmod", Mc, nil),
    Ref1 = xa_be_wasm_quotes_refs(Lquos, Cm, Ref0),
    Lsyms = xa_be_wasm_filter_id_ents(lists:reverse(xa_cmod_xcmsymord(Cm)), "xsym_", Cm, Ref1, nil),
    Lbigs = xa_be_wasm_filter_id_ents(lists:reverse(xa_cmod_xcmbigord(Cm)), "xbig_", Cm, Ref1, nil),
    HasTop = ((not al_null(xa_cmod_xcmtops(Cm))) andalso (not al_null(xa_be_wasm_fn_info(TopFn, Mc)))),
    Nsyms = xa_list_len(Lsyms),
    Nbigs = xa_list_len(Lbigs),
    EmptyP = ((Nsyms =:= 0) andalso
        (Nbigs =:= 0) andalso
        (Lquos =:= nil orelse Lquos =:= []) andalso
        (not al_truthy(HasTop))),
    case al_truthy(EmptyP) of
        true ->
            al_cons(["xa_init_program", nil, nil, nil, nil], begin
    _Th1 = Mc,
    _Th2 = xa_be_wasm_mput("live-syms", nil, _Th1),
    _Th3 = xa_be_wasm_mput("live-bigs", nil, _Th2),
    _Th4 = xa_be_wasm_mput("live-quos", nil, _Th3),
    xa_be_wasm_mput("has-init", nil, _Th4)
end);
        false ->
            Qsr = xa_be_wasm_qs_build(Lquos, Mc),
            Equos = al_nth(0, Qsr),
            Qbss = al_nth(1, Qsr),
            Qdata = al_nth(2, Qsr),
            Qnc = al_nth(3, Qsr),
            Qnr = al_nth(4, Qsr),
            Mc1 = al_nth(5, Qsr),
            NeedQ = (is_list(Equos) andalso Equos =/= []),
            Nslots = case al_truthy(NeedQ) of
                true -> xa_be_wasm_q_need_slots(Equos);
                false -> 0
            end,
            _Chk = case al_truthy(NeedQ) of
                true -> xa_be_wasm_q_check_cap(Nslots, Mc1);
                false -> true
            end,
            Fx = case al_truthy(NeedQ) of
                true -> xa_be_wasm_gen_fx(0, Nslots);
                false -> nil
            end,
            A0 = case al_truthy(NeedQ) of
                true -> xa_be_wasm_pro(Fx, Mc1, nil);
                false -> nil
            end,
            A1 = case (Nsyms =:= 0) of
                true -> A0;
                false ->
                    _Th1_1 = A0,
                    _Th2_1 = xa_be_wasm_addr64("xa_wasm_sym_slots_start", 0, _Th1_1),
                    _Th3_1 = xa_obj_wasm_i64_const(Nsyms, _Th2_1),
                    _Th4_1 = xa_be_wasm_addr64("xa_wasm_sym_blob", 0, _Th3_1),
                    xa_obj_wasm_call(xa_be_wasm_fidx("rt_init_syms_wasm", Mc1), _Th4_1)
            end,
            A2 = case (Nbigs =:= 0) of
                true -> A1;
                false ->
                    _Th1_2 = A1,
                    _Th2_2 = xa_be_wasm_addr64("xa_wasm_big_slots_start", 0, _Th1_2),
                    _Th3_2 = xa_obj_wasm_i64_const(Nbigs, _Th2_2),
                    _Th4_2 = xa_be_wasm_addr64("xa_wasm_big_blob", 0, _Th3_2),
                    xa_obj_wasm_call(xa_be_wasm_fidx("rt_init_bigs_wasm", Mc1), _Th4_2)
            end,
            A2q = case (Qnc =:= 0) of
                true -> A2;
                false ->
                    _Th1_3 = A2,
                    _Th2_3 = xa_be_wasm_addr32("xa_qs_cells", 0, _Th1_3),
                    _Th3_3 = xa_be_wasm_addr32("xqp_all", 0, _Th2_3),
                    _Th4_3 = xa_obj_wasm_i32_const(Qnc, _Th3_3),
                    _Th5 = xa_be_wasm_addr32("xa_qs_src", 0, _Th4_3),
                    _Th6 = xa_be_wasm_addr32("xa_qs_roots", 0, _Th5),
                    _Th7 = xa_obj_wasm_i32_const(Qnr, _Th6),
                    xa_obj_wasm_call(xa_be_wasm_fidx("rt_wasm_qs_unpack", Mc1), _Th7)
            end,
            R3 = case al_truthy(NeedQ) of
                true -> xa_be_wasm_init_quotes(Equos, Fx, Mc1, A2q);
                false -> al_cons(A2q, Mc1)
            end,
            Mc3 = al_cdr(R3),
            A4 = case al_truthy(HasTop) of
                true ->
                    A = xa_obj_wasm_call(xa_be_wasm_fidx(TopFn, Mc3), al_car(R3)),
                    Info = xa_be_wasm_fn_info(TopFn, Mc3),
                    case al_null(xa_be_wasm_info_rvt(Info)) of
                        true -> A;
                        false -> xa_obj_wasm_drop(xa_be_wasm_call_legacy(Info, A))
                    end;
                false -> al_car(R3)
            end,
            A5 = case al_truthy(NeedQ) of
                true -> xa_be_wasm_epi(Fx, Mc3, A4);
                false -> A4
            end,
            al_cons([
    "xa_init_program",
    nil,
    nil,
    case al_truthy(NeedQ) of
        true -> xa_be_wasm_gen_locals();
        false -> nil
    end,
    A5
], begin
    _Th1_4 = Mc3,
    _Th2_4 = xa_be_wasm_mput("live-syms", Lsyms, _Th1_4),
    _Th3_4 = xa_be_wasm_mput("live-bigs", Lbigs, _Th2_4),
    _Th4_4 = xa_be_wasm_mput("live-quos", Lquos, _Th3_4),
    _Th5_1 = xa_be_wasm_mput("qs-bss", Qbss, _Th4_4),
    _Th6_1 = xa_be_wasm_mput("qs-data", Qdata, _Th5_1),
    xa_be_wasm_mput("has-init", true, _Th6_1)
end)
    end.

%% Wrap integer `v` to signed two's-complement width of AIR type `ty` (`0`/`1` for `b1`), or nil for other types.
% local
xa_be_wasm_pconst_wrap(V, Ty) ->
    case (Ty =:= "b1") of
        true -> case (al_mod(V, 2) == 0) of
            true -> 0;
            false -> 1
        end;
        false -> case (Ty =:= "i8") of
            true -> U = al_mod(V, 256),
            case (U >= 128) of
                true -> (U - 256);
                false -> U
            end;
            false -> case (Ty =:= "i16") of
                true -> U_1 = al_mod(V, 65536),
                case (U_1 >= 32768) of
                    true -> (U_1 - 65536);
                    false -> U_1
                end;
                false -> case (Ty =:= "i32") of
                    true -> U_2 = al_mod(V, 4294967296),
                    case (U_2 >= 2147483648) of
                        true -> (U_2 - 4294967296);
                        false -> U_2
                    end;
                    false -> case ((Ty =:= "i64") orelse (Ty =:= "ptr") orelse (Ty =:= "val")) of
                        true -> xa_obj_wasm_norm_i64(V);
                        false -> nil
                    end
                end
            end
        end
    end.

%% AIR type name of operand `op` using function value table `valtbl`.
% local
xa_be_wasm_pconst_opty(Op, Valtbl) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true -> xa_be_wasm_vty(xa_air_v_op_arg1(Op), Valtbl);
        false -> xa_be_wasm_tyname(xa_air_v_op_type(Op, nil))
    end.

%% Look up signed 64-bit integer constant value of operand `op` under known-constant map `cm`, or nil.
% local
xa_be_wasm_pconst_of(Op, Cm) ->
    Tg = xa_air_v_op_tag(Op),
    case (Tg =:= 'imm-i') of
        true -> V = xa_air_v_op_arg1(Op),
        case is_number(V) of
            true -> xa_obj_wasm_norm_i64(V);
            false -> nil
        end;
        false -> case (Tg =:= var) of
            true -> maps:get(xa_air_v_op_arg1(Op), Cm, nil);
            false -> nil
        end
    end.

%% Constant-fold binary integer ALU (width-wrapped) and full signed i64 compare ops under Wasm32/AIR semantics.
% local
xa_be_wasm_pconst_bin(Op, Ins, Args, Cm) ->
    A = xa_be_wasm_pconst_of(al_nth(0, Args), Cm),
    B = xa_be_wasm_pconst_of(al_nth(1, Args), Cm),
    Dt = xa_be_wasm_tyname(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))),
    CmpP = ((Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.ge")),
    case ((Op =:= "l.and") andalso
        ((is_number(A) andalso (A == 0)) orelse (is_number(B) andalso (B == 0)))) of
        true -> 0;
        false -> case ((Op =:= "l.or") andalso
            (Dt =:= "b1") andalso
            ((is_number(A) andalso (not (xa_obj_wasm_norm_i32(A) == 0))) orelse
                (is_number(B) andalso (not (xa_obj_wasm_norm_i32(B) == 0))))) of
            true -> 1;
            false -> case ((not is_number(A)) orelse (not is_number(B))) of
                true -> nil;
                false -> case al_truthy(CmpP) of
                    true -> Wa = xa_obj_wasm_norm_i64(A),
                    Wb = xa_obj_wasm_norm_i64(B),
                    case (Op =:= "l.eq") of
                        true -> case (Wa == Wb) of
                            true -> 1;
                            false -> 0
                        end;
                        false -> case (Op =:= "l.ne") of
                            true -> case (not (Wa == Wb)) of
                                true -> 1;
                                false -> 0
                            end;
                            false -> case (Op =:= "l.lt") of
                                true -> case (Wa < Wb) of
                                    true -> 1;
                                    false -> 0
                                end;
                                false -> case (Op =:= "l.le") of
                                    true -> case (Wa =< Wb) of
                                        true -> 1;
                                        false -> 0
                                    end;
                                    false -> case (Op =:= "l.gt") of
                                        true -> case (Wa > Wb) of
                                            true -> 1;
                                            false -> 0
                                        end;
                                        false -> case (Wa >= Wb) of
                                            true -> 1;
                                            false -> 0
                                        end
                                    end
                                end
                            end
                        end
                    end;
                    false -> case (Dt =:= "b1") of
                        true -> Ba = xa_obj_wasm_norm_i32(A),
                        Bb = xa_obj_wasm_norm_i32(B),
                        case (Op =:= "l.and") of
                            true -> xa_obj_wasm_norm_i32((Ba band Bb));
                            false -> case (Op =:= "l.or") of
                                true -> xa_obj_wasm_norm_i32((Ba bor Bb));
                                false -> case (Op =:= "l.xor") of
                                    true -> xa_obj_wasm_norm_i32((Ba bxor Bb));
                                    false -> nil
                                end
                            end
                        end;
                        false -> Wa_1 = xa_be_wasm_pconst_wrap(A, Dt),
                        Wb_1 = xa_be_wasm_pconst_wrap(B, Dt),
                        case ((Wa_1 =:= nil orelse Wa_1 =:= []) orelse (Wb_1 =:= nil orelse Wb_1 =:= [])) of
                            true -> nil;
                            false -> case (Op =:= "l.add") of
                                true -> xa_be_wasm_pconst_wrap((Wa_1 + Wb_1), Dt);
                                false -> case (Op =:= "l.sub") of
                                    true -> xa_be_wasm_pconst_wrap((Wa_1 - Wb_1), Dt);
                                    false -> case ((Op =:= "l.and") andalso
                                        al_truthy(xa_be_a64_fixnum_fits(Wa_1)) andalso
                                        al_truthy(xa_be_a64_fixnum_fits(Wb_1))) of
                                        true -> xa_be_wasm_pconst_wrap((Wa_1 band Wb_1), Dt);
                                        false -> case ((Op =:= "l.or") andalso
                                            al_truthy(xa_be_a64_fixnum_fits(Wa_1)) andalso
                                            al_truthy(xa_be_a64_fixnum_fits(Wb_1))) of
                                            true -> xa_be_wasm_pconst_wrap((Wa_1 bor Wb_1), Dt);
                                            false -> case ((Op =:= "l.xor") andalso
                                                al_truthy(xa_be_a64_fixnum_fits(Wa_1)) andalso
                                                al_truthy(xa_be_a64_fixnum_fits(Wb_1))) of
                                                true -> xa_be_wasm_pconst_wrap((Wa_1 bxor Wb_1), Dt);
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

%% Evaluate a constant-foldable Wasm32 instruction under `cm` (TC[base]=4096, TC[sandbox]=0, cpu.has=0); returns int or nil.
% local
xa_be_wasm_pconst_inst(Ins, Cm, Valtbl) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    case (Op =:= "l.tc.load") of
        true -> Ty = xa_be_wasm_imm_type(Args),
        Rem = case (Ty =:= nil orelse Ty =:= []) of
            true -> Args;
            false -> al_cdr(Args)
        end,
        Sn = xa_air_v_tc_slot_name(al_car(Rem)),
        case al_pairp(al_cdr(Rem)) of
            true -> nil;
            false -> case (Sn =:= "base") of
                true -> 4096;
                false -> case (Sn =:= "sandbox") of
                    true -> 0;
                    false -> nil
                end
            end
        end;
        false -> case (Op =:= "l.cpu.has") of
            true -> 0;
            false -> case ((Op =:= "l.load") orelse
                (Op =:= "l.load.imm") orelse
                (Op =:= "l.load.acq") orelse
                (Op =:= "l.load.sc")) of
                true -> Ty_1 = xa_be_wasm_imm_type(Args),
                Rem_1 = case (Ty_1 =:= nil orelse Ty_1 =:= []) of
                    true -> Args;
                    false -> al_cdr(Args)
                end,
                Ba = xa_be_wasm_pconst_of(al_nth(0, Rem_1), Cm),
                Oa = case al_pairp(al_cdr(Rem_1)) of
                    true -> xa_be_wasm_pconst_of(al_nth(1, Rem_1), Cm);
                    false -> 0
                end,
                case (is_number(Ba) andalso is_number(Oa) andalso (xa_obj_wasm_norm_i64((Ba + Oa)) == 4416)) of
                    true -> 0;
                    false -> nil
                end;
                false -> case ((Op =:= "l.i64.to.ptr") orelse (Op =:= "l.ptr.to.i64") orelse (Op =:= "h.refine")) of
                    true -> xa_be_wasm_pconst_of(al_car(Args), Cm);
                    false -> case ((Op =:= "l.zext") orelse (Op =:= "l.sext") orelse (Op =:= "l.trunc")) of
                        true -> Ty_2 = xa_be_wasm_imm_type(Args),
                        Src = case (Ty_2 =:= nil orelse Ty_2 =:= []) of
                            true -> al_car(Args);
                            false -> al_nth(1, Args)
                        end,
                        V = xa_be_wasm_pconst_of(Src, Cm),
                        Dt = xa_be_wasm_tyname(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))),
                        Sty = xa_be_wasm_pconst_opty(Src, Valtbl),
                        case (not is_number(V)) of
                            true -> nil;
                            false -> case (V == 0) of
                                true -> 0;
                                false -> case ((Op =:= "l.sext") andalso (Sty =:= "b1")) of
                                    true -> case (V == 1) of
                                        true -> -1;
                                        false -> nil
                                    end;
                                    false -> case (V == 1) of
                                        true -> xa_be_wasm_pconst_wrap(1, Dt);
                                        false -> nil
                                    end
                                end
                            end
                        end;
                        false -> case (Op =:= "l.not") of
                            true -> D = al_car(xa_air_inst_dsts(Ins)),
                            Dt_1 = xa_be_wasm_tyname(xa_air_v_dst_type(D)),
                            V_1 = xa_be_wasm_pconst_of(al_car(Args), Cm),
                            case ((Dt_1 =:= "b1") andalso is_number(V_1)) of
                                true ->
                                    case (V_1 == 0) of
                                        true -> 1;
                                        false -> 0
                                    end;
                                false -> nil
                            end;
                            false -> case (Op =:= "l.select") of
                                true -> C = xa_be_wasm_pconst_of(al_nth(0, Args), Cm),
                                case is_number(C) of
                                    true ->
                                        V_2 = xa_be_wasm_pconst_of(
                                            case (C == 0) of
                                                true -> al_nth(2, Args);
                                                false -> al_nth(1, Args)
                                            end,
                                            Cm
                                        ),
                                        case is_number(V_2) of
                                            true -> xa_be_wasm_pconst_wrap(V_2, xa_be_wasm_tyname(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins)))));
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                                false -> case ((Op =:= "l.add") orelse
                                    (Op =:= "l.sub") orelse
                                    (Op =:= "l.and") orelse
                                    (Op =:= "l.or") orelse
                                    (Op =:= "l.xor") orelse
                                    (Op =:= "l.eq") orelse
                                    (Op =:= "l.ne") orelse
                                    (Op =:= "l.lt") orelse
                                    (Op =:= "l.le") orelse
                                    (Op =:= "l.gt") orelse
                                    (Op =:= "l.ge")) of
                                    true -> xa_be_wasm_pconst_bin(Op, Ins, Args, Cm);
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Scan instructions `i..n-1` of a block, recording constant results into `cm`.
% local
xa_be_wasm_pconst_insts(Insts, I, N, Cm, Valtbl) ->
    case (I >= N) of
        true -> Cm;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            V = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_be_wasm_pconst_inst(Ins, Cm, Valtbl);
                false -> nil
            end,
            xa_be_wasm_pconst_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                case (V =:= nil orelse V =:= []) of
                    true -> Cm;
                    false -> al_put(Cm, xa_air_v_dst_name(al_car(Ds)), V)
                end,
                Valtbl
            )
    end.

%% Collect known Wasm32 constants across all blocks of a function (instruction defs only, never block params).
% local
xa_be_wasm_pconst_blks(Blks, Bi, Nb, Cm, Valtbl) ->
    case (Bi >= Nb) of
        true -> Cm;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, Bi)),
            xa_be_wasm_pconst_blks(
                Blks,
                al_wrap((Bi + 1)),
                Nb,
                xa_be_wasm_pconst_insts(Insts, 0, xa_air_v_ninsts(Insts), Cm, Valtbl),
                Valtbl
            )
    end.

%% Fold constant `br` terminators to `jump` across blocks `bi..nb-1`; returns `(cons blocks-rev folded-p)`.
% local
xa_be_wasm_prune_fold_blks(Blks, Bi, Nb, Cm, Acc, Folded) ->
    case (Bi >= Nb) of
        true -> al_cons(Acc, Folded);
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Tm = xa_air_blk_term(B),
            case ((not (Tm =:= nil orelse Tm =:= [])) andalso (al_str(xa_air_term_op(Tm)) =:= "br")) of
                true ->
                    Args = xa_air_term_args(Tm),
                    Cv = xa_be_wasm_pconst_of(al_nth(0, Args), Cm),
                    case is_number(Cv) of
                        true ->
                            Tgt = case (Cv == 0) of
                                true -> al_nth(2, Args);
                                false -> al_nth(1, Args)
                            end,
                            Ntm = xa_air_mk_term("jump", [Tgt], nil, xa_air_term_attrs(Tm)),
                            Nb1 = xa_air_mk_blk(
                                xa_air_blk_id(B),
                                xa_air_blk_name(B),
                                xa_air_blk_params(B),
                                xa_air_blk_insts(B),
                                Ntm,
                                xa_air_blk_attrs(B)
                            ),
                            xa_be_wasm_prune_fold_blks(Blks, al_wrap((Bi + 1)), Nb, Cm, al_cons(Nb1, Acc), true);
                        false -> xa_be_wasm_prune_fold_blks(Blks, al_wrap((Bi + 1)), Nb, Cm, al_cons(B, Acc), Folded)
                    end;
                false -> xa_be_wasm_prune_fold_blks(Blks, al_wrap((Bi + 1)), Nb, Cm, al_cons(B, Acc), Folded)
            end
    end.

%% Index block list by block name.
% local
xa_be_wasm_prune_blk_map(Blks, M) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> M;
        false -> xa_be_wasm_prune_blk_map(al_cdr(Blks), al_put(M, xa_air_blk_name(al_car(Blks)), al_car(Blks)))
    end.

%% BFS marking every block name reachable from `wl`.
% local
xa_be_wasm_prune_reach(Wl, Seen, Bmap) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false -> case (not al_null(maps:get(al_car(Wl), Seen, nil))) of
            true -> xa_be_wasm_prune_reach(al_cdr(Wl), Seen, Bmap);
            false -> B = maps:get(al_car(Wl), Bmap, nil),
            Succs = case (B =:= nil orelse B =:= []) of
                true -> nil;
                false -> xa_be_wasm_term_succs(xa_air_blk_term(B))
            end,
            xa_be_wasm_prune_reach(xa_rev_prepend(Succs, al_cdr(Wl)), al_put(Seen, al_car(Wl), true), Bmap)
        end
    end.

%% Filter block list to those present in `seen`, preserving original order.
% local
xa_be_wasm_prune_keep_blks(Blks, Seen, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Blks),
            xa_be_wasm_prune_keep_blks(
                al_cdr(Blks),
                Seen,
                case al_null(maps:get(xa_air_blk_name(B), Seen, nil)) of
                    true -> Acc;
                    false -> al_cons(B, Acc)
                end
            )
    end.

%% True when an instruction is pure and safe to delete if its single result has zero uses.
% local
xa_be_wasm_prune_dce_op_p(Ins, Cm, Valtbl) ->
    Op = al_str(xa_air_inst_op(Ins)),
    case ((Op =:= "l.tc.load") orelse
        (Op =:= "l.cpu.has") orelse
        (Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.mul") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.xor") orelse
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
        (Op =:= "l.not") orelse
        (Op =:= "l.neg") orelse
        (Op =:= "l.select") orelse
        (Op =:= "l.zext") orelse
        (Op =:= "l.sext") orelse
        (Op =:= "l.trunc") orelse
        (Op =:= "l.i64.to.ptr") orelse
        (Op =:= "l.ptr.to.i64") orelse
        (Op =:= "l.val.bits") orelse
        (Op =:= "l.val.from.i64") orelse
        (Op =:= "h.refine") orelse
        (Op =:= "h.const")) of
        true -> true;
        false -> case ((Op =:= "l.load") orelse
            (Op =:= "l.load.imm") orelse
            (Op =:= "l.load.acq") orelse
            (Op =:= "l.load.sc")) of
            true -> (not al_null(xa_be_wasm_pconst_inst(Ins, Cm, Valtbl)));
            false -> nil
        end
    end.

%% Drop dead pure instructions in one block whose single destination has zero uses in `uses`.
% local
xa_be_wasm_prune_dce_insts(Insts, I, N, Uses, Cm, Valtbl, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            DropP = case (is_list(Ds) andalso Ds =/= []) of
                true ->
                    case al_null(al_cdr(Ds)) of
                        true ->
                            case al_null(maps:get(xa_air_v_dst_name(al_car(Ds)), Uses, nil)) of
                                true ->
                                    xa_be_wasm_prune_dce_op_p(Ins, Cm, Valtbl);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_be_wasm_prune_dce_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Uses,
                Cm,
                Valtbl,
                case al_truthy(DropP) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end
            )
    end.

%% Run one DCE sweep across block list `blks`.
% local
xa_be_wasm_prune_dce_pass(Blks, Uses, Cm, Valtbl, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Blks),
            Insts = xa_air_blk_insts(B),
            Ni = xa_be_wasm_prune_dce_insts(Insts, 0, xa_air_v_ninsts(Insts), Uses, Cm, Valtbl, nil),
            Nb1 = xa_air_mk_blk(
                xa_air_blk_id(B),
                xa_air_blk_name(B),
                xa_air_blk_params(B),
                xa_air_list_to_vec(Ni),
                xa_air_blk_term(B),
                xa_air_blk_attrs(B)
            ),
            xa_be_wasm_prune_dce_pass(al_cdr(Blks), Uses, Cm, Valtbl, al_cons(Nb1, Acc))
    end.

%% Prune Wasm32 dead sandbox (`TC[320] == 0`) and CPU-feature (`l.cpu.has == 0`) branches and unreachable blocks.
xa_be_wasm_prune_fn(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = xa_air_v_nblks(Blks),
    Valtbl = xa_air_fn_valtbl(Fn),
    case (Nb =< 0) of
        true -> Fn;
        false ->
            Cm = xa_be_wasm_pconst_blks(Blks, 0, Nb, #{}, Valtbl),
            Fr = case (al_len(Cm) =:= 0) of
                true -> [nil];
                false -> xa_be_wasm_prune_fold_blks(Blks, 0, Nb, Cm, nil, nil)
            end,
            case (not al_truthy(al_cdr(Fr))) of
                true -> Fn;
                false ->
                    Blks1 = lists:reverse(al_car(Fr)),
                    Bmap = xa_be_wasm_prune_blk_map(Blks1, #{}),
                    Seen = xa_be_wasm_prune_reach([xa_air_blk_name(al_car(Blks1))], #{}, Bmap),
                    Kept = xa_be_wasm_prune_keep_blks(Blks1, Seen, nil),
                    V1 = xa_air_list_to_vec(Kept),
                    U1 = xa_be_wasm_kconst_uses(V1, 0, xa_air_v_nblks(V1), #{}),
                    K2 = xa_be_wasm_prune_dce_pass(Kept, U1, Cm, Valtbl, nil),
                    V2 = xa_air_list_to_vec(K2),
                    U2 = xa_be_wasm_kconst_uses(V2, 0, xa_air_v_nblks(V2), #{}),
                    K3 = xa_be_wasm_prune_dce_pass(K2, U2, Cm, Valtbl, nil),
                    xa_air_mk_fn(
                        xa_air_fn_name(Fn),
                        xa_air_fn_params(Fn),
                        xa_air_fn_rets(Fn),
                        xa_air_fn_effects(Fn),
                        xa_air_fn_caps(Fn),
                        xa_air_list_to_vec(K3),
                        Valtbl,
                        xa_air_fn_valord(Fn),
                        xa_air_fn_blkidx(Fn),
                        xa_air_fn_attrs(Fn)
                    )
            end
    end.

%% True when `ins` is a zero-temp, pure, non-trapping single-result op safe to tree inline at its sole same-block use.
% local
xa_be_wasm_treeable_op_p(Op) ->
    xa_be_wasm_str_case(
        Op,
        (("l.add")("l.sub", "l.mul", "l.and", "l.or", "l.xor", "l.eq", "l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge", "l.shl", "l.shr", "l.sar", "l.not", "l.neg", "l.clz", "l.ctz", "l.popcnt", "l.zext", "l.sext", "l.trunc", "l.bitcast", "l.fadd", "l.fsub", "l.fmul", "l.fdiv", "l.fsqrt", "l.ffloor", "l.fceil", "l.ftrunc", "l.cvt.f64.i64", "l.cvt.f32.f64", "l.cvt.f64.f32", "l.tag", "l.addr", "l.fix.word", "l.val.bits", "l.ptr.to.i64", "l.i64.to.ptr", "l.val.from.i64", "h.refine", "l.select", "l.rotr32", "l.alloca", "l.sym.addr", "v.add", "v.sub", "v.mul", "v.div", "v.sqrt", "v.min", "v.max", "v.and", "v.or", "v.xor", "v.cmpeq", "v.cmpgt"))(true),
        else_(nil)
    ).

%% Exclude multi-eval SIMD expansions (`v.mul` on `i8`, `v.min`/`v.max` on `i64`) from expression treeing.
% local
xa_be_wasm_treeable_inst_p(Op, Dty) ->
    case al_truthy(xa_be_wasm_treeable_op_p(Op)) of
        true ->
            ((not ((Op =:= "v.mul") andalso
                    (is_list(Dty) andalso Dty =/= []) andalso
                    (al_str(al_nth(1, Dty)) =:= "i8"))) andalso
                (not (((Op =:= "v.min") orelse (Op =:= "v.max")) andalso
                    (is_list(Dty) andalso Dty =/= []) andalso
                    (al_str(al_nth(1, Dty)) =:= "i64"))));
        false -> nil
    end.

%% True when an instruction is a safepoint barrier for expression treeing.
% local
xa_be_wasm_tree_barrier_p(Op) ->
    ((Op =:= "call") orelse
        (Op =:= "call.u") orelse
        (Op =:= "call.rt") orelse
        (Op =:= "call.clo") orelse
        (Op =:= "h.mv.call") orelse
        (Op =:= "call.ext") orelse
        (Op =:= "call.ext.raw") orelse
        (Op =:= "h.clo.new") orelse
        (Op =:= "l.alloc") orelse
        (Op =:= "l.alloc.fill") orelse
        (Op =:= "h.arena.enter") orelse
        (Op =:= "h.arena.exit")).

%% True when an instruction evaluates operands AFTER an embedded safepoint (bump epoch before recording its uses).
% local
xa_be_wasm_tree_pre_barrier_p(Op) ->
    ((Op =:= "l.alloc") orelse
        (Op =:= "l.alloc.fill") orelse
        (Op =:= "h.clo.new") orelse
        (Op =:= "h.arena.exit")).

%% Record variable uses `vs` occurring in block `bi` at safepoint epoch `ep` onto `(list ucnt ublk uep)`.
% local
xa_be_wasm_tree_rec_uses(Vs, Bi, Ep, St) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> St;
        false ->
            V = al_car(Vs),
            Uc = al_nth(0, St),
            C = maps:get(V, Uc, nil),
            xa_be_wasm_tree_rec_uses(
                al_cdr(Vs),
                Bi,
                Ep,
                [
                    al_put(Uc, V, case (C =:= nil orelse C =:= []) of
                        true -> 1;
                        false -> al_wrap((C + 1))
                    end),
                    al_put(al_nth(1, St), V, Bi),
                    al_put(al_nth(2, St), V, Ep)
                ]
            )
    end.

%% True when lowering evaluates `op`'s operands multiple times (disqualifying their producers from expression treeing).
% local
xa_be_wasm_tree_multieval_p(Op) ->
    ((Op =:= "v.fma") orelse
        (Op =:= "v.f16.widen") orelse
        (Op =:= "v.f16.narrow") orelse
        (Op =:= "v.sdot") orelse
        (Op =:= "v.reduce") orelse
        (Op =:= "l.fmin") orelse
        (Op =:= "l.fmax")).

%% Scan instructions `i..n-1` of block `bi`, recording treeable defs and safepoint-epoch uses.
% local
xa_be_wasm_tree_scan_insts(Insts, I, N, Bi, Ep, Ust, Dst) ->
    case (I >= N) of
        true -> [Ep, Ust, Dst];
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ep0 = case al_truthy(xa_be_wasm_tree_pre_barrier_p(Op)) of
                true -> al_wrap((Ep + 1));
                false -> Ep
            end,
            Avs = xa_be_wasm_ops_vars(xa_air_inst_args(Ins), nil),
            Ust0 = xa_be_wasm_tree_rec_uses(Avs, Bi, Ep0, Ust),
            Ust1 = case al_truthy(xa_be_wasm_tree_multieval_p(Op)) of
                true -> xa_be_wasm_tree_rec_uses(Avs, Bi, Ep0, Ust0);
                false -> Ust0
            end,
            Ep1 = case al_truthy(xa_be_wasm_tree_barrier_p(Op)) of
                true -> al_wrap((Ep0 + 1));
                false -> Ep0
            end,
            Ds = xa_air_inst_dsts(Ins),
            Dst1 = case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                al_truthy(xa_be_wasm_treeable_inst_p(Op, xa_air_v_dst_type(al_car(Ds)))) andalso
                (not ((Op =:= "l.fix.word") andalso
                    (not al_null(xa_air_v_get_attr(xa_air_inst_attrs(Ins), "tag0"))) andalso
                    (not al_truthy(xa_be_a64_attr_flag_p(xa_air_inst_attrs(Ins), "tag0")))))) of
                true ->
                    Nm = xa_air_v_dst_name(al_car(Ds)),
                    [al_put(al_nth(0, Dst), Nm, Bi), al_put(al_nth(1, Dst), Nm, Ep1), al_put(al_nth(2, Dst), Nm, Ins)];
                false -> Dst
            end,
            xa_be_wasm_tree_scan_insts(Insts, al_wrap((I + 1)), N, Bi, Ep1, Ust1, Dst1)
    end.

%% Scan all blocks for single-use same-block same-epoch treeable expressions.
% local
xa_be_wasm_tree_scan_blks(Blks, Bi, Nb, Ust, Dst) ->
    case (Bi >= Nb) of
        true -> al_cons(Ust, Dst);
        false ->
            B = xa_air_v_blk_at(Blks, Bi),
            Insts = xa_air_blk_insts(B),
            R = xa_be_wasm_tree_scan_insts(Insts, 0, xa_air_v_ninsts(Insts), Bi, 0, Ust, Dst),
            Tm = xa_air_blk_term(B),
            Ep = al_nth(0, R),
            Ust1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> al_nth(1, R);
                false ->
                    Op = al_str(xa_air_term_op(Tm)),
                    Args = xa_air_term_args(Tm),
                    U0 = xa_be_wasm_tree_rec_uses(xa_be_wasm_ops_vars(Args, nil), Bi, Ep, al_nth(1, R)),
                    case ((Op =:= "switch") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                        true -> xa_be_wasm_tree_rec_uses([xa_air_v_op_arg1(al_car(Args))], Bi, Ep, U0);
                        false -> U0
                    end
            end,
            xa_be_wasm_tree_scan_blks(Blks, al_wrap((Bi + 1)), Nb, Ust1, al_nth(2, R))
    end.

%% Filter candidate defs `ks` to valid treed instructions `(name -> ins)`.
% local
xa_be_wasm_tree_select(Ks, Ucnt, Ublk, Uep, Dblk, Dep, Dins, Kc, Srm, Slots, Out) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Out;
        false ->
            K = al_car(Ks),
            Ok = ((maps:get(K, Ucnt, nil) =:= 1) andalso
                (maps:get(K, Dblk, nil) =:= maps:get(K, Ublk, nil)) andalso
                (maps:get(K, Dep, nil) =:= maps:get(K, Uep, nil)) andalso
                al_null(maps:get(K, Kc, nil)) andalso
                al_null(maps:get(K, Srm, nil)) andalso
                al_null(maps:get(K, Slots, nil))),
            xa_be_wasm_tree_select(
                al_cdr(Ks),
                Ucnt,
                Ublk,
                Uep,
                Dblk,
                Dep,
                Dins,
                Kc,
                Srm,
                Slots,
                case al_truthy(Ok) of
                    true -> al_put(Out, K, maps:get(K, Dins, nil));
                    false -> Out
                end
            )
    end.

%% Build intra-block single-use pure expression tree map `(ssa-name -> inst)` for `xa-be-wasm-mk-fx`.
xa_be_wasm_build_trees(Blks, Nb, Kc, Srm, Slots) ->
    Sc = xa_be_wasm_tree_scan_blks(Blks, 0, Nb, [#{}, #{}, #{}], [#{}, #{}, #{}]),
    Ust = al_car(Sc),
    Dst = al_cdr(Sc),
    xa_be_wasm_tree_select(
        maps:keys(al_nth(2, Dst)),
        al_nth(0, Ust),
        al_nth(1, Ust),
        al_nth(2, Ust),
        al_nth(0, Dst),
        al_nth(1, Dst),
        al_nth(2, Dst),
        Kc,
        Srm,
        Slots,
        #{}
    ).

%% Return the treed defining instruction of SSA name `nm`, or nil.
xa_be_wasm_tree_of(Nm, Fx) ->
    Tm = maps:get("tree", Fx, nil),
    case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false -> maps:get(Nm, Tm, nil)
    end.

%% Match a treed `l.shl`/`l.shr` half of a 64-bit rotate (`(list kind x k)` with `1 <= k <= 63`), else nil.
% local
xa_be_wasm_rot_half(Opnd, Fx) ->
    case (not (xa_air_v_op_tag(Opnd) =:= var)) of
        true -> nil;
        false ->
            Tr = xa_be_wasm_tree_of(xa_air_v_op_arg1(Opnd), Fx),
            case (Tr =:= nil orelse Tr =:= []) of
                true -> nil;
                false ->
                    Op = al_str(xa_air_inst_op(Tr)),
                    Args = xa_air_inst_args(Tr),
                    Ds = xa_air_inst_dsts(Tr),
                    case (((Op =:= "l.shl") orelse (Op =:= "l.shr")) andalso
                        (is_list(Ds) andalso Ds =/= []) andalso
                        (xa_be_wasm_tyname(xa_air_v_dst_type(al_car(Ds))) =:= "i64") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args)) andalso
                        (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                        is_number(xa_air_v_op_arg1(al_nth(1, Args))) andalso
                        (xa_air_v_op_arg1(al_nth(1, Args)) >= 1) andalso
                        (xa_air_v_op_arg1(al_nth(1, Args)) =< 63)) of
                        true ->
                            [
                                case (Op =:= "l.shl") of
                                    true -> shl;
                                    false -> shr
                                end,
                                al_car(Args),
                                xa_air_v_op_arg1(al_nth(1, Args))
                            ];
                        false -> nil
                    end
            end
    end.

%% Match `(l.or|l.xor|l.add (l.shl x k) (l.shr x (64-k)))` over treed shift halves, returning `(x . k)` or nil.
% local
xa_be_wasm_rotl_pair(Op64, A0, A1, Fx) ->
    case (not ((Op64 =:= 132) orelse (Op64 =:= 133) orelse (Op64 =:= 124))) of
        true -> nil;
        false ->
            H0 = xa_be_wasm_rot_half(A0, Fx),
            H1 = case (H0 =:= nil orelse H0 =:= []) of
                true -> nil;
                false -> xa_be_wasm_rot_half(A1, Fx)
            end,
            case ((not (H1 =:= nil orelse H1 =:= [])) andalso
                (not (al_car(H0) =:= al_car(H1))) andalso
                (al_nth(1, H0) =:= al_nth(1, H1)) andalso
                (al_wrap((al_nth(2, H0) + al_nth(2, H1))) =:= 64)) of
                true ->
                    al_cons(al_nth(1, H0), al_nth(2, case (al_car(H0) =:= shl) of
    true -> H0;
    false -> H1
end));
                false -> nil
            end
    end.

%% Tail-recursively verify every leaf in worklist `wl` is a treed `l.zext (imm-type "i64") b1` over `l.and`.
% local
xa_be_wasm_zext_b1_wl_p(Wl, Fx, Rem) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false -> case (Rem =< 0) of
            true -> nil;
            false -> Opnd = al_car(Wl),
            Rest = al_cdr(Wl),
            case (not (xa_air_v_op_tag(Opnd) =:= var)) of
                true -> nil;
                false ->
                    Tr = xa_be_wasm_tree_of(xa_air_v_op_arg1(Opnd), Fx),
                    case (Tr =:= nil orelse Tr =:= []) of
                        true -> nil;
                        false ->
                            Op = al_str(xa_air_inst_op(Tr)),
                            As = xa_air_inst_args(Tr),
                            case ((Op =:= "l.zext") andalso
                                (xa_list_len(As) =:= 2) andalso
                                (xa_be_wasm_opty(al_nth(1, As), Fx) =:= "b1")) of
                                true -> xa_be_wasm_zext_b1_wl_p(Rest, Fx, al_wrap((Rem - 1)));
                                false -> case ((Op =:= "l.and") andalso (xa_list_len(As) =:= 2)) of
                                    true -> xa_be_wasm_zext_b1_wl_p([al_nth(0, As) | al_cons(al_nth(1, As), Rest)], Fx, al_wrap((Rem - 1)));
                                    false -> nil
                                end
                            end
                    end
            end
        end
    end.

%% Tail-recursively flatten treed `l.zext b1` / `l.and` conjunction into its `b1` leaf operands (left-to-right).
% local
xa_be_wasm_zext_b1_leaves(Wl, Fx, Acc) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Opnd = al_car(Wl),
            Rest = al_cdr(Wl),
            Tr = xa_be_wasm_tree_of(xa_air_v_op_arg1(Opnd), Fx),
            Op = al_str(xa_air_inst_op(Tr)),
            As = xa_air_inst_args(Tr),
            case (Op =:= "l.zext") of
                true -> xa_be_wasm_zext_b1_leaves(Rest, Fx, al_cons(al_nth(1, As), Acc));
                false -> xa_be_wasm_zext_b1_leaves([al_nth(0, As) | al_cons(al_nth(1, As), Rest)], Fx, Acc)
            end
    end.

%% Emit `b1` leaf operands combined with `i32.and` onto `acc`, leaving an `i32` 0/1 result on stack.
% local
xa_be_wasm_emit_b1_and_i32(Bs, FirstP, Fx, Mc, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(Acc, Mc);
        false ->
            R = xa_be_wasm_op(al_car(Bs), 127, nil, Fx, Mc, Acc),
            A1 = case al_truthy(FirstP) of
                true -> al_car(R);
                false -> al_cons(113, al_car(R))
            end,
            xa_be_wasm_emit_b1_and_i32(al_cdr(Bs), nil, Fx, al_cdr(R), A1)
    end.

%% Push a binary integer ALU expression onto the Wasm stack (peepholes `i64.rotl`, `i32.and` of `zext b1`, `& 0xffffffff`, `+ 0`, `- 0`).
xa_be_wasm_push_alu(Ins, Op64, Op32, Fx, Mc, Acc) ->
    D = al_car(xa_air_inst_dsts(Ins)),
    Dt = xa_be_wasm_tyname(xa_air_v_dst_type(D)),
    B1p = (Dt =:= "b1"),
    Args = xa_air_inst_args(Ins),
    A0 = al_nth(0, Args),
    A1 = al_nth(1, Args),
    Rot = case (Dt =:= "i64") of
        true -> xa_be_wasm_rotl_pair(Op64, A0, A1, Fx);
        false -> nil
    end,
    case al_truthy(B1p) of
        true -> R = xa_be_wasm_op2(Args, 127, Fx, Mc, Acc),
        [al_cons(Op32, al_car(R)), al_cdr(R), 127];
        false -> case (not (Rot =:= nil orelse Rot =:= [])) of
            true -> R_1 = xa_be_wasm_op(al_car(Rot), 126, nil, Fx, Mc, Acc),
            [al_cons(137, xa_obj_wasm_i64_const(al_cdr(Rot), al_car(R_1))), al_cdr(R_1), 126];
            false -> case ((Dt =:= "i64") andalso
                (Op64 =:= 131) andalso
                al_truthy(xa_be_wasm_zext_b1_wl_p([A0, A1], Fx, 16))) of
                true -> Bs = xa_be_wasm_zext_b1_leaves([A0, A1], Fx, nil),
                R_2 = xa_be_wasm_emit_b1_and_i32(Bs, true, Fx, Mc, Acc),
                [al_cons(173, al_car(R_2)), al_cdr(R_2), 126];
                false -> case ((Op64 =:= 131) andalso
                    (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(A1) == 4294967295)) of
                    true -> R_3 = xa_be_wasm_op(A0, 126, nil, Fx, Mc, Acc),
                    [xa_be_wasm_wrap(Dt, [173 | al_cons(167, al_car(R_3))]), al_cdr(R_3), 126];
                    false -> case ((Op64 =:= 131) andalso
                        (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(A0) == 4294967295)) of
                        true -> R_4 = xa_be_wasm_op(A1, 126, nil, Fx, Mc, Acc),
                        [xa_be_wasm_wrap(Dt, [173 | al_cons(167, al_car(R_4))]), al_cdr(R_4), 126];
                        false -> case ((Dt =:= "i64") andalso
                            ((Op64 =:= 124) orelse (Op64 =:= 125)) andalso
                            (xa_air_v_op_tag(A1) =:= 'imm-i') andalso
                            (xa_air_v_op_arg1(A1) == 0)) of
                            true -> R_5 = xa_be_wasm_op(A0, 126, nil, Fx, Mc, Acc),
                            [al_car(R_5), al_cdr(R_5), 126];
                            false -> case ((Dt =:= "i64") andalso
                                (Op64 =:= 124) andalso
                                (xa_air_v_op_tag(A0) =:= 'imm-i') andalso
                                (xa_air_v_op_arg1(A0) == 0)) of
                                true -> R_6 = xa_be_wasm_op(A1, 126, nil, Fx, Mc, Acc),
                                [al_car(R_6), al_cdr(R_6), 126];
                                false -> R_7 = xa_be_wasm_op2(Args, 126, Fx, Mc, Acc),
                                [xa_be_wasm_wrap(Dt, al_cons(Op64, al_car(R_7))), al_cdr(R_7), 126]
                            end
                        end
                    end
                end
            end
        end
    end.

%% Match a single 16-byte `v.load`/`v.store` whose offset is affine in `iv-nm` (`(l.add iv k)`), recording its
%% instruction key in `nth 5` (`skip`) so `xa-be-wasm-emit-vmem` emits an unchecked `v128.load`/`v128.store`.
xa_be_wasm_lh_match_v128(Ins, Ii, Bi, IsBody, IvNm, Defs, Hpm, InvMap, Valtbl, Aff, Sar3, Cands) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    V128Ok = case (Op =:= "v.load") of
        true ->
            case al_pairp(xa_air_inst_dsts(Ins)) of
                true ->
                    xa_be_wasm_v128_ty_p(xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins))));
                false -> nil
            end;
        false ->
            case (xa_list_len(Args) >= 4) of
                true ->
                    xa_be_wasm_v128_ty_p(xa_air_v_op_type(al_nth(3, Args), Valtbl));
                false -> nil
            end
    end,
    case ((not al_truthy(V128Ok)) orelse (xa_list_len(Args) < 3)) of
        true -> nil;
        false ->
            Bop = al_nth(1, Args),
            Oop = al_nth(2, Args),
            case (not ((xa_air_v_op_tag(Bop) =:= var) andalso (xa_air_v_op_tag(Oop) =:= var))) of
                true -> nil;
                false ->
                    Bsym = xa_air_v_op_arg1(Bop),
                    Bnm = al_str(Bsym),
                    Onm = al_str(xa_air_v_op_arg1(Oop)),
                    M0 = xa_be_wasm_lh_match_idx(Onm, 1, 0, IvNm, Aff, Sar3),
                    case ((not (M0 =:= nil orelse M0 =:= [])) andalso
                        al_truthy(xa_be_wasm_lh_inv_p(Bnm, Defs, Hpm, InvMap))) of
                        true ->
                            Sh = al_car(M0),
                            K = al_cdr(M0),
                            E = (K + 16),
                            Key = al_wrap((al_wrap((Bi * 4294967296)) + Ii)),
                            Ck = (Bnm ++ (bytes_byte(0) ++ ("1:" ++ al_str(Sh)))),
                            Prev = maps:get(Ck, Cands, nil),
                            Ent = case (Prev =:= nil orelse Prev =:= []) of
                                true -> [Bsym, 1, Sh, K, E, [Key], IsBody, nil];
                                false ->
                                    [
                                        Bsym,
                                        1,
                                        Sh,
                                        case (K < al_nth(3, Prev)) of
                                            true -> K;
                                            false -> al_nth(3, Prev)
                                        end,
                                        case (E > al_nth(4, Prev)) of
                                            true -> E;
                                            false -> al_nth(4, Prev)
                                        end,
                                        al_cons(Key, al_nth(5, Prev)),
                                        case al_nth(6, Prev) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsBody end,
                                        al_nth(7, Prev)
                                    ]
                            end,
                            al_put(Cands, Ck, Ent);
                        false -> nil
                    end
            end
    end.

%% True when scalar-only FFI type `ty` is an unboxed integer/bool (never calls `rt_ffi_box_f64` heap allocator).
% local
xa_be_wasm_mcu_int_ty_p(Ty) ->
    S = al_str(Ty),
    ((S =:= "i64") orelse
        (S =:= "int") orelse
        (S =:= "u64") orelse
        (S =:= "i32") orelse
        (S =:= "u32") orelse
        (S =:= "bool")).

%% True when every runtime FFI marshaler possibly called by `xa-be-wasm-gen-export-mcu` is itself proven `nogc` (zero heap allocation).
xa_be_wasm_mcu_marshals_nogc_p(Nogc, Mc) ->
    ((al_null(xa_be_wasm_fn_info("rt_ffi_i64_to_val", Mc)) orelse
            (not al_null(maps:get("rt_ffi_i64_to_val", Nogc, nil)))) andalso
        (al_null(xa_be_wasm_fn_info("rt_ffi_u64_to_val", Mc)) orelse
            (not al_null(maps:get("rt_ffi_u64_to_val", Nogc, nil)))) andalso
        (al_null(xa_be_wasm_fn_info("rt_ffi_bool_to_val", Mc)) orelse
            (not al_null(maps:get("rt_ffi_bool_to_val", Nogc, nil)))) andalso
        (al_null(xa_be_wasm_fn_info("rt_ffi_val_to_i64", Mc)) orelse
            (not al_null(maps:get("rt_ffi_val_to_i64", Nogc, nil))))).

%% True when export `d` has only non-allocating integer/bool params and scalar/void return.
xa_be_wasm_exp_nogc_int_p(D) ->
    Rt = al_str(xa_ffi_exp_ret(D)),
    case al_truthy(xa_be_wasm_mcu_int_params_ok_p(xa_ffi_exp_params(D))) of
        true ->
            case (Rt =:= "void") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_be_wasm_mcu_scalar_ty_p(Rt)
            end;
        false -> nil
    end.

% local
xa_be_wasm_mcu_int_params_ok_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_wasm_mcu_int_ty_p(al_cdr(al_car(Ps)))) of
            true -> xa_be_wasm_mcu_int_params_ok_p(al_cdr(Ps));
            false -> nil
        end
    end.

%% True when scalar-only FFI type `ty` needs no host-memory exchange pointer (`alien_wasm_alloc`).
% local
xa_be_wasm_mcu_scalar_ty_p(Ty) ->
    S = al_str(Ty),
    case xa_be_wasm_mcu_int_ty_p(S) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((S =:= "f64") orelse (S =:= "f32"))
    end.

%% True when every export parameter in `ps` is pure scalar (no `c-ptr`, `c-str`, `c-bytes`).
% local
xa_be_wasm_mcu_params_ok_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(xa_be_wasm_mcu_scalar_ty_p(al_cdr(al_car(Ps)))) of
            true -> xa_be_wasm_mcu_params_ok_p(al_cdr(Ps));
            false -> nil
        end
    end.

%% True when every export in `exps` uses only scalar params and scalar/void return.
xa_be_wasm_exps_scalar_only_p(Exps) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> true;
        false -> D = al_car(Exps),
        Rt = al_str(xa_ffi_exp_ret(D)),
        case (al_truthy(xa_be_wasm_mcu_params_ok_p(xa_ffi_exp_params(D))) andalso
            ((Rt =:= "void") orelse al_truthy(xa_be_wasm_mcu_scalar_ty_p(Rt)))) of
            true -> xa_be_wasm_exps_scalar_only_p(al_cdr(Exps));
            false -> nil
        end
    end.

%% Verify all instructions `i..n-1` of a block never touch a TC slot >= 4096 nor `rt_wasm_ffi_*`.
% local
xa_be_wasm_mcu_insts_ok_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            case (Op =:= "l.tc.addr") of
                true -> nil;
                false -> case ((Op =:= "l.tc.load") orelse (Op =:= "l.tc.store")) of
                    true -> A0 = case (is_list(Args) andalso Args =/= []) of
                        true -> al_car(Args);
                        false -> nil
                    end,
                    Sinfo = case ((not (A0 =:= nil orelse A0 =:= [])) andalso (xa_air_v_op_tag(A0) =:= 'imm-sym')) of
                        true -> xa_air_tc_slot_info(al_str(xa_air_v_op_arg1(A0)));
                        false -> nil
                    end,
                    case ((is_list(Sinfo) andalso Sinfo =/= []) andalso
                        is_number(al_nth(0, Sinfo)) andalso
                        (al_nth(0, Sinfo) >= 0) andalso
                        (al_wrap((al_nth(0, Sinfo) + 8)) =< 4096)) of
                        true -> xa_be_wasm_mcu_insts_ok_p(Insts, al_wrap((I + 1)), N);
                        false -> nil
                    end;
                    false -> case (((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")) andalso
                        al_truthy(begin
                            Cn = xa_air_v_callee_name(Args),
                            (is_list(Cn) andalso
                                ((Cn =:= "rt_wasm_ffi_alloc") orelse
                                    (Cn =:= "rt_wasm_ffi_free") orelse
                                    (Cn =:= "rt_wasm_ffi_grow") orelse
                                    (Cn =:= "rt_wasm_ffi_take")))
                        end)) of
                        true -> nil;
                        false -> xa_be_wasm_mcu_insts_ok_p(Insts, al_wrap((I + 1)), N)
                    end
                end
            end
    end.

%% Verify all blocks `bi..nb-1` of a function obey the compact 4 KiB TC & zero-FFI-alloc invariant.
% local
xa_be_wasm_mcu_blks_ok_p(Blks, Bi, Nb) ->
    case (Bi >= Nb) of
        true -> true;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, Bi)),
            case al_truthy(xa_be_wasm_mcu_insts_ok_p(Insts, 0, xa_air_v_ninsts(Insts))) of
                true -> xa_be_wasm_mcu_blks_ok_p(Blks, al_wrap((Bi + 1)), Nb);
                false -> nil
            end
    end.

%% Verify every AIR-L function in `fns` never touches TC offset >= 4096 nor `rt_wasm_ffi_*`.
xa_be_wasm_fns_no_high_tc_p(Fns) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> true;
        false ->
            Blks = xa_air_fn_blocks(al_car(Fns)),
            case al_truthy(xa_be_wasm_mcu_blks_ok_p(Blks, 0, xa_air_v_nblks(Blks))) of
                true -> xa_be_wasm_fns_no_high_tc_p(al_cdr(Fns));
                false -> nil
            end
    end.

%% Pre-RT MCU candidate gate: explicit `--wasm-embedded` `--lib` module (keeps ordinary `--wasm-compact` FFI arena intact)
%% with zero heap/syms/arena/ffi-cleanup/imports and scalar-only exports.
xa_be_wasm_mcu_cand_p(Td, LibP, Caps, Exps, Exts, BcloFlbls, Ufns) ->
    Wo = al_nth(8, Td),
    case al_truthy(LibP) of
        true ->
            case (is_list(Exps) andalso Exps =/= []) of
                true ->
                    case (not (Wo =:= nil orelse Wo =:= [])) of
                        true ->
                            case (not al_null(maps:get("compact", Wo, nil))) of
                                true ->
                                    case (not al_null(maps:get("no-eh", Wo, nil))) of
                                        true ->
                                            case (not al_null(maps:get("no-simd", Wo, nil))) of
                                                true ->
                                                    case (not al_null(maps:get("no-tail-call", Wo, nil))) of
                                                        true ->
                                                            case (not al_null(maps:get("strip", Wo, nil))) of
                                                                true ->
                                                                    case (maps:get("min-pages", Wo, nil) =:= 1) of
                                                                        true ->
                                                                            case al_null(maps:get("stack-kib", Wo, nil)) of
                                                                                true ->
                                                                                    case al_null(maps:get("uses-heap", Caps, nil)) of
                                                                                        true ->
                                                                                            case al_null(maps:get("uses-syms", Caps, nil)) of
                                                                                                true ->
                                                                                                    case al_null(maps:get("uses-arena", Caps, nil)) of
                                                                                                        true ->
                                                                                                            case al_null(maps:get("uses-ffi-cleanup", Caps, nil)) of
                                                                                                                true ->
                                                                                                                    case (Exts =:= nil orelse Exts =:= []) of
                                                                                                                        true ->
                                                                                                                            case (BcloFlbls =:= nil orelse BcloFlbls =:= []) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xa_be_wasm_exps_scalar_only_p(Exps)) of
                                                                                                                                        true ->
                                                                                                                                            xa_be_wasm_fns_no_high_tc_p(Ufns);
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
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Context-aware lowest shadow-stack address (8 KiB in 1-page MCU zero-GC mode, 135168 otherwise).
xa_be_wasm_shadow_lo_mc(Mc) ->
    case al_truthy(maps:get("mcu-nogc", Mc, nil)) of
        true -> 8192;
        false -> xa_be_wasm_shadow_lo()
    end.

%% Context-aware soft shadow-stack limit (12 KiB in 1-page MCU zero-GC mode, 200704 otherwise).
xa_be_wasm_shadow_soft_mc(Mc) ->
    case al_truthy(maps:get("mcu-nogc", Mc, nil)) of
        true -> 12288;
        false -> xa_be_wasm_shadow_soft()
    end.

%% Inline 61-bit fixnum tagging for scalar MCU export-c params (zero call on the hot path; exact `rt_ffi_*` slow path on overflow).
% local
xa_be_wasm_mcu_ffi_in_fast(I, Ty, Mc, Acc) ->
    S = al_str(Ty),
    case ((S =:= "i64") orelse (S =:= "int")) of
        true -> xa_be_wasm_asm(
            Acc,
            lget(I),
            i64(1152921504606846976),
            op(124),
            i64(61),
            op(136),
            op(80),
            nil,
            lget(I),
            i64(3),
            op(134),
            else_(),
            lget(I),
            call_fn("rt_ffi_i64_to_val", Mc),
            end_()
        );
        false -> case (S =:= "u64") of
            true -> xa_be_wasm_asm(
                Acc,
                lget(I),
                i64(60),
                op(136),
                op(80),
                nil,
                lget(I),
                i64(3),
                op(134),
                else_(),
                lget(I),
                call_fn("rt_ffi_u64_to_val", Mc),
                end_()
            );
            false -> case (S =:= "i32") of
                true -> xa_be_wasm_asm(Acc, lget(I), op(172), i64(3), op(134));
                false -> case (S =:= "u32") of
                    true -> xa_be_wasm_asm(Acc, lget(I), op(173), i64(3), op(134));
                    false -> xa_be_wasm_ffi_in(Ty, Mc, xa_obj_wasm_local_get(I, Acc))
                end
            end
        end
    end.

%% Directly marshal scalar export-c params `i..` onto the Wasm operand stack (no shadow-stack frame, for nogc MCU exports).
xa_be_wasm_mcu_exp_params(Ps, I, Mc, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            xa_be_wasm_mcu_exp_params(
                al_cdr(Ps),
                al_wrap((I + 1)),
                Mc,
                xa_be_wasm_mcu_ffi_in_fast(I, al_cdr(al_car(Ps)), Mc, Acc)
            )
    end.

%% Inline fixnum return unboxing for `i64`/`int` MCU exports using scratch i64 local `rloc` (falls back to `rt_ffi_val_to_i64`).
% local
xa_be_wasm_mcu_ffi_out_fast(Ret, Rloc, Mc, Acc) ->
    S = al_str(Ret),
    case ((S =:= "i64") orelse (S =:= "int")) of
        true ->
            xa_be_wasm_asm(
                Acc,
                ltee(Rloc),
                i64(7),
                op(131),
                op(80),
                nil,
                lget(Rloc),
                i64(3),
                op(135),
                else_(),
                lget(Rloc),
                call_fn("rt_ffi_val_to_i64", Mc),
                end_()
            );
        false -> xa_be_wasm_ffi_out(Ret, Mc, Acc)
    end.

%% Refresh bounds-check globals during `__wasm_rt_init` in 1-page MCU mode so hot exports skip `memory.size`.
xa_be_wasm_init_sync_memlim(Mc, Acc) ->
    case al_truthy(maps:get("mcu-nogc", Mc, nil)) of
        true -> xa_be_wasm_asm(Acc, call_fn("rt_wasm_sync_memlim", Mc));
        false -> Acc
    end.

%% Emit a compact zero-frame export-c wrapper for `mcu-nogc` + `--wasm-no-eh` when `afn` is `nogc`.
%% Uses a single cold-path branch for init/reset/lasterr-clear and inline 61-bit fixnum marshaling (zero runtime calls on hot path).
xa_be_wasm_gen_export_mcu(Csym, Pvts, Rvt, Ps, Info, Ret, Mc) ->
    Wlm = maps:get("wleaf-map", Mc, nil),
    Wle = case ((not (Wlm =:= nil orelse Wlm =:= [])) andalso
        al_null(maps:get("has-big", maps:get("caps", Mc, nil), nil))) of
        true -> maps:get(Csym, Wlm, nil);
        false -> nil
    end,
    case (not (Wle =:= nil orelse Wle =:= [])) of
        true -> xa_be_wasm_gen_export_leaf(Csym, Pvts, Rvt, Ps, Wle, Ret, Mc);
        false ->
            Rloc = xa_list_len(Pvts),
            NeedRloc = begin
                S = al_str(Ret),
                ((S =:= "i64") orelse (S =:= "int"))
            end,
            Call0 = xa_obj_wasm_call(al_nth(0, Info), xa_be_wasm_mcu_exp_params(Ps, 0, Mc, nil)),
            Call = case al_null(xa_be_wasm_info_rvt(Info)) of
                true -> xa_obj_wasm_i64_const(7, Call0);
                false -> xa_be_wasm_conv(xa_be_wasm_info_rvt(Info), 126, xa_be_wasm_call_legacy(Info, Call0))
            end,
            Wo = maps:get("wo", Mc, nil),
            Fixed1P = ((not (Wo =:= nil orelse Wo =:= [])) andalso (maps:get("max-pages", Wo, nil) =:= 1)),
            Le = xa_be_wasm_lasterr(Mc),
            Scr24 = (xa_be_wasm_scratch(Mc) + 24),
            A0 = xa_be_wasm_asm(
                nil,
                gget(xa_be_wasm_g_inited()),
                i32(2),
                op(115),
                gget(xa_be_wasm_g_act()),
                op(114),
                gget(xa_be_wasm_g_leaf_err()),
                i64(0),
                op(82),
                op(114),
                i32(Le),
                mem(45, 0, 0),
                op(114),
                i32(Scr24),
                mem(40, 2, 0),
                op(114),
                nil,
                gget(xa_be_wasm_g_act()),
                nil,
                call_fn("rt_wasm_reset_state", Mc),
                end_(),
                i32(1),
                gset(xa_be_wasm_g_act()),
                gget(xa_be_wasm_g_inited()),
                i32(2),
                op(72),
                nil,
                call_fn("__wasm_rt_init", Mc),
                end_(),
                i32(Le),
                i32(0),
                mem(58, 0, 0),
                i32(Scr24),
                i32(0),
                mem(54, 2, 0),
                i32(2),
                gset(xa_be_wasm_g_inited()),
                i64(0),
                gset(xa_be_wasm_g_leaf_err()),
                end_(),
                i32(1),
                gset(xa_be_wasm_g_act())
            ),
            A1 = case al_truthy(Fixed1P) of
                true -> A0;
                false -> xa_be_wasm_asm(A0, call_fn("rt_wasm_sync_memlim", Mc))
            end,
            A2 = xa_be_wasm_asm(
                A1,
                xa_be_wasm_acc_append(Call),
                xa_be_wasm_mcu_ffi_out_fast(Ret, Rloc, Mc),
                xa_be_wasm_leave()
            ),
            [
                Csym,
                Pvts,
                case (Rvt =:= nil orelse Rvt =:= []) of
                    true -> nil;
                    false -> [Rvt]
                end,
                case al_truthy(NeedRloc) of
                    true -> [126];
                    false -> nil
                end,
                A2
            ]
    end.

%% Match one pure 1-inst `l.lt`/`l.eq`/`l.ne` decision node on `scrut` (`i64`) in `blk`.
%% Returns `(list kind scrut key tref eref)` where `kind` is `'lt` or `'eq`, or nil.
% local
xa_be_wasm_dt_match_blk(Blk, B, Scrut, Fdef, Valtbl, SingleP) ->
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
        al_truthy(case al_truthy(SingleP) of
            true -> (Ni =:= 1);
            false -> (Ni >= 1)
        end))) of
        true -> nil;
        false ->
            Cn = xa_air_v_op_arg1(al_nth(0, Ta)),
            Ci = case al_truthy(SingleP) of
                true -> al_at(Insts, 0);
                false -> maps:get(Cn, Fdef, nil)
            end,
            Ds = case (Ci =:= nil orelse Ci =:= []) of
                true -> nil;
                false -> xa_air_inst_dsts(Ci)
            end,
            DstOk = ((not al_truthy(SingleP)) orelse
                ((is_list(Ds) andalso Ds =/= []) andalso
                    al_null(al_cdr(Ds)) andalso
                    (xa_air_v_dst_name(al_car(Ds)) =:= Cn))),
            Cop = case ((Ci =:= nil orelse Ci =:= []) orelse (not al_truthy(DstOk))) of
                true -> "";
                false -> al_str(xa_air_inst_op(Ci))
            end,
            As = case ((Ci =:= nil orelse Ci =:= []) orelse (not al_truthy(DstOk))) of
                true -> nil;
                false -> xa_air_inst_args(Ci)
            end,
            case ((Cop =:= "l.lt") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                ((Scrut =:= nil orelse Scrut =:= []) orelse (xa_air_v_op_arg1(al_nth(0, As)) =:= Scrut)) andalso
                al_truthy(xa_air_opt_l_af_s60_p(xa_air_v_op_arg1(al_nth(1, As)))) andalso
                (al_str(xa_air_v_op_type(al_nth(0, As), Valtbl)) =:= "i64") andalso
                al_null(al_nth(2, al_nth(1, Ta))) andalso
                al_null(al_nth(2, al_nth(2, Ta)))) of
                true -> [lt, xa_air_v_op_arg1(al_nth(0, As)), xa_air_v_op_arg1(al_nth(1, As)), al_nth(1, Ta), al_nth(2, Ta)];
                false -> case (((Cop =:= "l.eq") orelse (Cop =:= "l.ne")) andalso
                    (xa_list_len(As) =:= 2) andalso
                    al_null(al_nth(2, al_nth(1, Ta))) andalso
                    al_null(al_nth(2, al_nth(2, Ta)))) of
                    true -> Vi = xa_air_opt_l_af_var_imm(As),
                    case ((not (Vi =:= nil orelse Vi =:= [])) andalso
                        ((Scrut =:= nil orelse Scrut =:= []) orelse (al_car(Vi) =:= Scrut)) andalso
                        al_truthy(xa_air_opt_l_af_s60_p(al_cdr(Vi))) andalso
                        (al_str(xa_air_v_op_type([var, al_car(Vi)], Valtbl)) =:= "i64")) of
                        true ->
                            case (Cop =:= "l.eq") of
                                true -> [eq, al_car(Vi), al_cdr(Vi), al_nth(1, Ta), al_nth(2, Ta)];
                                false -> [eq, al_car(Vi), al_cdr(Vi), al_nth(2, Ta), al_nth(1, Ta)]
                            end;
                        false -> nil
                    end;
                    false -> nil
                end
            end
    end.

%% Tail-recursively walk internal single-pred decision-tree blocks `wl` (items `(list nid lo hi)`) on `scrut`,
%% enforcing that every `l.eq` arm key lies strictly within the `[lo, hi]` interval implied by dominating `l.lt` edges.
% local
xa_be_wasm_dt_walk(Wl, Scrut, Blks, Blkidx, Ic, Fdef, Vt, Ublk, Dref, Arms, Keys, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true ->
            case (Dref =:= nil orelse Dref =:= []) of
                true -> nil;
                false -> [Arms, Dref, Seen]
            end;
        false ->
            It = al_car(Wl),
            Rest = al_cdr(Wl),
            Nid = al_nth(0, It),
            Lo = al_nth(1, It),
            Hi = al_nth(2, It),
            case ((Nid =:= 0) orelse
                maps:is_key(Nid, Seen) orelse
                (not (maps:get(Nid, Ic, nil) =:= 1)) orelse
                ((not (Lo =:= nil orelse Lo =:= [])) andalso
                    (not (Hi =:= nil orelse Hi =:= [])) andalso
                    (Lo > Hi))) of
                true -> nil;
                false ->
                    Blk = al_at(Blks, Nid),
                    case (not al_null(xa_air_blk_params(Blk))) of
                        true -> nil;
                        false ->
                            M = xa_be_wasm_dt_match_blk(Blk, Nid, Scrut, Fdef, Vt, true),
                            case (M =:= nil orelse M =:= []) of
                                true -> nil;
                                false ->
                                    Ds = xa_air_inst_dsts(al_at(xa_air_blk_insts(Blk), 0)),
                                    Cn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                                        true -> xa_air_v_dst_name(al_car(Ds));
                                        false -> nil
                                    end,
                                    U = case (Cn =:= nil orelse Cn =:= []) of
                                        true -> -1;
                                        false -> maps:get(Cn, Ublk, nil)
                                    end,
                                    case (not ((U =:= nil orelse U =:= []) orelse (U =:= Nid))) of
                                        true -> nil;
                                        false ->
                                            Seen1 = al_put(Seen, Nid, true),
                                            case (al_nth(0, M) =:= lt) of
                                                true -> Piv = al_nth(2, M),
                                                Lid = maps:get(al_nth(1, al_nth(3, M)), Blkidx, nil),
                                                Rid = maps:get(al_nth(1, al_nth(4, M)), Blkidx, nil),
                                                LHi = case ((Hi =:= nil orelse Hi =:= []) orelse ((Piv - 1) < Hi)) of
                                                    true -> (Piv - 1);
                                                    false -> Hi
                                                end,
                                                RLo = case ((Lo =:= nil orelse Lo =:= []) orelse (Piv > Lo)) of
                                                    true -> Piv;
                                                    false -> Lo
                                                end,
                                                case ((Lid =:= nil orelse Lid =:= []) orelse (Rid =:= nil orelse Rid =:= [])) of
                                                    true -> nil;
                                                    false ->
                                                        xa_be_wasm_dt_walk(
                                                            [[Lid, Lo, LHi] | al_cons([Rid, RLo, Hi], Rest)],
                                                            Scrut,
                                                            Blks,
                                                            Blkidx,
                                                            Ic,
                                                            Fdef,
                                                            Vt,
                                                            Ublk,
                                                            Dref,
                                                            Arms,
                                                            Keys,
                                                            Seen1
                                                        )
                                                end;
                                                false -> Kv = al_nth(2, M),
                                                Aref = al_nth(3, M),
                                                Eref = al_nth(4, M),
                                                case (maps:is_key(Kv, Keys) orelse
                                                    ((not (Lo =:= nil orelse Lo =:= [])) andalso (Kv < Lo)) orelse
                                                    ((not (Hi =:= nil orelse Hi =:= [])) andalso (Kv > Hi))) of
                                                    true -> nil;
                                                    false ->
                                                        Arms1 = al_cons(al_cons(Kv, Aref), Arms),
                                                        Keys1 = al_put(Keys, Kv, true),
                                                        case (al_null(al_nth(2, Eref)) andalso
                                                            al_truthy(begin
                                                                Eid = maps:get(al_nth(1, Eref), Blkidx, nil),
                                                                ((not (Eid =:= nil orelse Eid =:= [])) andalso
                                                                    (maps:get(Eid, Ic, nil) =:= 1) andalso
                                                                    (not maps:is_key(Eid, Seen1)) andalso
                                                                    (not al_null(xa_be_wasm_dt_match_blk(al_at(Blks, Eid), Eid, Scrut, Fdef, Vt, true))))
                                                            end)) of
                                                            true -> xa_be_wasm_dt_walk(
                                                                al_cons([maps:get(al_nth(1, Eref), Blkidx, nil), Lo, Hi], Rest),
                                                                Scrut,
                                                                Blks,
                                                                Blkidx,
                                                                Ic,
                                                                Fdef,
                                                                Vt,
                                                                Ublk,
                                                                Dref,
                                                                Arms1,
                                                                Keys1,
                                                                Seen1
                                                            );
                                                            false -> case ((Dref =:= nil orelse Dref =:= []) orelse (Dref =:= Eref)) of
                                                                true -> xa_be_wasm_dt_walk(Rest, Scrut, Blks, Blkidx, Ic, Fdef, Vt, Ublk, Eref, Arms1, Keys1, Seen1);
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

%% Check whether all keys in `arms` are multiples of 8 (and find `lo, hi` bounds).
% local
xa_be_wasm_dt_keys_info(Arms, All8, Lo, Hi) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> [All8, Lo, Hi];
        false ->
            K = al_car(al_car(Arms)),
            D8 = case al_truthy(All8) of true -> (al_mod(K, 8) == 0); false -> nil end,
            xa_be_wasm_dt_keys_info(
                al_cdr(Arms),
                D8,
                case ((Lo =:= nil orelse Lo =:= []) orelse (K < Lo)) of
                    true -> K;
                    false -> Lo
                end,
                case ((Hi =:= nil orelse Hi =:= []) orelse (K > Hi)) of
                    true -> K;
                    false -> Hi
                end
            )
    end.

%% Build `(sw-arm key bref)` list from `(key . bref)` pairs, optionally dividing keys by 8 for `val` switch.
% local
xa_be_wasm_dt_mk_arms(Arms, Div8, Acc) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Arms),
            K = case al_truthy(Div8) of
                true -> al_div(al_car(P), 8);
                false -> al_car(P)
            end,
            xa_be_wasm_dt_mk_arms(al_cdr(Arms), Div8, al_cons(['sw-arm', K, al_cdr(P)], Acc))
    end.

%% Scan blocks `b..nb-1` for a pure `l.lt`/`l.eq` decision tree convertible to a dense Wasm `switch` (`br_table`).
% local
xa_be_wasm_dt_scan(Blks, B, Nb, Blkidx, Ic, Fdef, Vt, Ublk) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blks, B),
            M = xa_be_wasm_dt_match_blk(Blk, B, nil, Fdef, Vt, nil),
            case (M =:= nil orelse M =:= []) of
                true -> xa_be_wasm_dt_scan(Blks, al_wrap((B + 1)), Nb, Blkidx, Ic, Fdef, Vt, Ublk);
                false ->
                    Scrut = al_nth(1, M),
                    Wk = case (al_nth(0, M) =:= lt) of
                        true ->
                            Piv = al_nth(2, M),
                            Lid = maps:get(al_nth(1, al_nth(3, M)), Blkidx, nil),
                            Rid = maps:get(al_nth(1, al_nth(4, M)), Blkidx, nil),
                            case ((Lid =:= nil orelse Lid =:= []) orelse (Rid =:= nil orelse Rid =:= [])) of
                                true -> nil;
                                false ->
                                    xa_be_wasm_dt_walk(
                                        [[Lid, nil, (Piv - 1)], [Rid, Piv, nil]],
                                        Scrut,
                                        Blks,
                                        Blkidx,
                                        Ic,
                                        Fdef,
                                        Vt,
                                        Ublk,
                                        nil,
                                        nil,
                                        #{},
                                        al_put(#{}, B, true)
                                    )
                            end;
                        false ->
                            Eref = al_nth(4, M),
                            case (not al_null(al_nth(2, Eref))) of
                                true -> nil;
                                false ->
                                    Eid = maps:get(al_nth(1, Eref), Blkidx, nil),
                                    case (Eid =:= nil orelse Eid =:= []) of
                                        true -> nil;
                                        false ->
                                            xa_be_wasm_dt_walk(
                                                [[Eid, nil, nil]],
                                                Scrut,
                                                Blks,
                                                Blkidx,
                                                Ic,
                                                Fdef,
                                                Vt,
                                                Ublk,
                                                nil,
                                                [al_cons(al_nth(2, M), al_nth(3, M))],
                                                al_put(#{}, al_nth(2, M), true),
                                                al_put(#{}, B, true)
                                            )
                                    end
                            end
                    end,
                    case (Wk =:= nil orelse Wk =:= []) of
                        true -> xa_be_wasm_dt_scan(Blks, al_wrap((B + 1)), Nb, Blkidx, Ic, Fdef, Vt, Ublk);
                        false ->
                            Arms = al_nth(0, Wk),
                            Dref = al_nth(1, Wk),
                            Seen = al_nth(2, Wk),
                            Narms = xa_list_len(Arms),
                            case ((Narms < 4) orelse (not al_truthy(xa_air_opt_l_af_targets_safe_p(Arms, Dref, Seen, Blkidx)))) of
                                true -> xa_be_wasm_dt_scan(Blks, al_wrap((B + 1)), Nb, Blkidx, Ic, Fdef, Vt, Ublk);
                                false ->
                                    Ki = xa_be_wasm_dt_keys_info(Arms, true, nil, nil),
                                    Si = maps:get(Scrut, Fdef, nil),
                                    VScrut = case (al_truthy(al_nth(0, Ki)) andalso
                                        (not (Si =:= nil orelse Si =:= [])) andalso
                                        (al_str(xa_air_inst_op(Si)) =:= "l.val.bits") andalso
                                        al_pairp(xa_air_inst_args(Si)) andalso
                                        (xa_air_v_op_tag(al_car(xa_air_inst_args(Si))) =:= var)) of
                                        true -> al_car(xa_air_inst_args(Si));
                                        false -> nil
                                    end,
                                    Div8 = (not (VScrut =:= nil orelse VScrut =:= [])),
                                    Lo = case al_truthy(Div8) of
                                        true -> al_div(al_nth(1, Ki), 8);
                                        false -> al_nth(1, Ki)
                                    end,
                                    Hi = case al_truthy(Div8) of
                                        true -> al_div(al_nth(2, Ki), 8);
                                        false -> al_nth(2, Ki)
                                    end,
                                    Span = (Hi - Lo),
                                    case ((Span =< 255) andalso (Span =< al_wrap((3 * Narms)))) of
                                        true ->
                                            [
                                                B,
                                                case al_truthy(Div8) of
                                                    true -> VScrut;
                                                    false -> [var, Scrut]
                                                end,
                                                xa_be_wasm_dt_mk_arms(xa_air_opt_l_af_sort_arms(Arms, nil), Div8, nil),
                                                Dref
                                            ];
                                        false -> xa_be_wasm_dt_scan(Blks, al_wrap((B + 1)), Nb, Blkidx, Ic, Fdef, Vt, Ublk)
                                    end
                            end
                    end
            end
    end.

%% Convert dense `l.lt`/`l.eq` decision trees in `fn` into O(1) `switch` (`br_table`) for Wasm32.
xa_be_wasm_dtree_to_switch_fn(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blks),
    case ((Nb < 5) orelse
        al_truthy(xa_air_opt_has_handler_p(Blks, 0, Nb)) orelse
        al_truthy(xa_air_opt_l_ic_has_hcase_p(Blks, 0, Nb))) of
        true -> Fn;
        false ->
            Bi = xa_air_fn_blkidx(Fn),
            Vt = xa_air_fn_valtbl(Fn),
            Ic = xa_air_opt_l_ic_incnts(Blks, 0, Nb, Bi, #{}),
            Fdef = xa_air_opt_l_af_fdef_blks(Blks, 0, Nb, #{}),
            Ub = xa_air_opt_l_af_var_ublk(Blks, 0, Nb, #{}),
            Hit = xa_be_wasm_dt_scan(Blks, 0, Nb, Bi, Ic, Fdef, Vt, Ub),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> Fn;
                false ->
                    B0 = al_nth(0, Hit),
                    Blk = al_at(Blks, B0),
                    Nterm = xa_air_mk_term(
                        "switch",
                        al_cons(al_nth(1, Hit), xa_append_fast(al_nth(2, Hit), [al_nth(3, Hit)])),
                        xa_air_term_src(xa_air_blk_term(Blk)),
                        nil
                    ),
                    Nblk = xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        xa_air_blk_insts(Blk),
                        Nterm,
                        xa_air_blk_attrs(Blk)
                    ),
                    Nb2 = xa_air_opt_l_fd_rebuild(Blks, 0, Nb, al_put(#{}, B0, Nblk), nil),
                    xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn_bi(Fn, Nb2, Bi)))
            end
    end.

%% Peel linear entry fixnum guards off pure-scalar leaf `fn` into a guard-free tagged clone named `cnm`, or nil.
% local
xa_be_wasm_peel_tagged_leaf(Fn, Cnm, Params, RetTy) ->
    case (not (((RetTy =:= "i64") orelse (RetTy =:= "int")) andalso
        al_truthy(xa_be_x64_leaf_air_ok_p(Fn, Params, RetTy)))) of
        true -> nil;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Bi = xa_air_fn_blkidx(Fn),
            Ic = xa_air_opt_l_ic_incnts(Blks, 0, Nb, Bi, #{}),
            Pl = xa_be_leaf_ut_peel(0, Blks, Bi, Ic, #{}, 8, nil),
            BodyBid = al_nth(0, Pl),
            Aliases = lists:reverse(al_nth(1, Pl)),
            Rc = xa_be_leaf_ut_reach([BodyBid], Blks, Bi, #{}, nil),
            Ord = al_cdr(Rc),
            case ((BodyBid =:= 0) orelse (not al_truthy(xa_be_leaf_ut_cfg_ok_p(Ord, BodyBid, Blks)))) of
                true -> nil;
                false ->
                    AlI = xa_be_wasm_peel_bits_insts(Aliases, nil),
                    Nblks = xa_be_wasm_peel_rebuild(Ord, 0, Blks, BodyBid, xa_air_fn_params(Fn), AlI, nil),
                    Fn0 = xa_air_mk_fn(
                        Cnm,
                        xa_air_fn_params(Fn),
                        xa_air_fn_rets(Fn),
                        0,
                        0,
                        Nblks,
                        nil,
                        nil,
                        nil,
                        ["loop-opt"]
                    ),
                    Fn1 = xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn(Fn0, Nblks))),
                    Chk = xa_air_verify_mod_opts(xa_air_mk_mod("wlt_chk", nil, [Fn1], nil), nil),
                    case al_truthy(al_car(Chk)) of
                        true -> Fn1;
                        false -> nil
                    end
            end
    end.

% local
xa_be_wasm_peel_bits_insts(Aliases, Acc) ->
    case (Aliases =:= nil orelse Aliases =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Aliases),
            xa_be_wasm_peel_bits_insts(
                al_cdr(Aliases),
                al_cons(xa_air_mk_inst([[al_car(A), "i64"]], "l.val.bits", [[var, al_cdr(A)]], nil, nil, nil), Acc)
            )
    end.

% local
xa_be_wasm_peel_rebuild(Ord, Idx, Blks, BodyBid, Fps, AlI, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            B = al_car(Ord),
            Blk = al_at(Blks, B),
            IsE = (B =:= BodyBid),
            Bi = xa_air_blk_insts(Blk),
            Ni = case al_truthy(IsE) of
                true -> xa_air_list_to_vec(xa_append_fast(AlI, lists:reverse(xa_air_opt_l_ic_push_vec(Bi, 0, al_len(Bi), nil))));
                false -> Bi
            end,
            Nb = xa_air_mk_blk(
                Idx,
                xa_air_blk_name(Blk),
                case al_truthy(IsE) of
                    true -> Fps;
                    false -> nil
                end,
                Ni,
                xa_air_blk_term(Blk),
                xa_air_blk_attrs(Blk)
            ),
            xa_be_wasm_peel_rebuild(al_cdr(Ord), al_wrap((Idx + 1)), Blks, BodyBid, Fps, nil, al_cons(Nb, Acc))
    end.

%% Map all user functions through `xa-be-wasm-dtree-to-switch-fn`.
% local
xa_be_wasm_dtree_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_dtree_fns(al_cdr(Fns), al_cons(xa_be_wasm_dtree_to_switch_fn(al_car(Fns)), Acc))
    end.

%% True when every param type in `ps` is an inline-checkable integer for `xa-be-wasm-gen-export-leaf`.
% local
xa_be_wasm_leaf_ps_ok_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(begin
            S = al_str(al_cdr(al_car(Ps))),
            ((S =:= "i64") orelse
                (S =:= "int") orelse
                (S =:= "u64") orelse
                (S =:= "i32") orelse
                (S =:= "u32"))
        end) of
            true -> xa_be_wasm_leaf_ps_ok_p(al_cdr(Ps));
            false -> nil
        end
    end.

%% Global index of the pure-leaf error/init-state flag (`$g_leaf_err`, i64 with bit 60 set when dirty):
%% 0=clean, (1<<60)|1=i64/u64 ovf, (1<<60)|3=lasterr-buf, (1<<60)|4=init-bad.
xa_be_wasm_g_leaf_err() ->
    27.

%% Raw 61-bit overflow string matching `rt_d_msg_i64ovf` (reused at `xstr_<sid>+16` when already interned).
% local
xa_be_wasm_msg_i64ovf_raw() ->
    "i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\n".

%% Static NUL-terminated overflow message returned by `alien_last_error` when `rt_d_msg_i64ovf` was shaken out.
xa_be_wasm_msg_i64ovf() ->
    ("LispError: " ++ xa_be_wasm_msg_i64ovf_raw()).

%% Append bytes to the linear-memory `lasterr` buffer, resetting stale length if a zero-call leaf cleared `$g_leaf_err`.
xa_be_wasm_lasterr_append_vec(Lsrc, Ln, Lt, Mc, Acc) ->
    Scr24 = (xa_be_wasm_scratch(Mc) + 24),
    xa_be_wasm_asm(
        xa_be_wasm_buf_append(
            xa_be_wasm_lasterr(Mc),
            4095,
            Scr24,
            Lsrc,
            Ln,
            Lt,
            true,
            xa_be_wasm_asm(
                Acc,
                gget(xa_be_wasm_g_leaf_err()),
                i64(1152921504606846979),
                op(82),
                nil,
                i32(Scr24),
                i32(0),
                mem(54, 2, 0),
                end_()
            )
        ),
        gget(xa_be_wasm_g_inited()),
        i32(2),
        op(70),
        nil,
        i32(3),
        gset(xa_be_wasm_g_inited()),
        end_(),
        i64(1152921504606846979),
        gset(xa_be_wasm_g_leaf_err())
    ).

%% Build the Wasm body of `alien_last_error`, preserving the `"LispError: "` prefix on `$g_leaf_err == (1<<60)|1`:
%% when both `"LispError: "` and `rt_d_msg_i64ovf` are already interned, stitches them into `lasterr` via `memory.copy`
%% (avoiding duplicating the 107 B string); otherwise returns static `rt_wasm_msg_i64ovf` directly.
xa_be_wasm_last_error_body(Mc) ->
    HasWl = al_pairp(maps:keys(maps:get("wleaf-map", Mc, nil))),
    Le = xa_be_wasm_lasterr(Mc),
    Cm = maps:get("cmod", Mc, nil),
    OvfSid = case (al_truthy(HasWl) andalso (not (Cm =:= nil orelse Cm =:= []))) of
        true -> xa_sb_get_val(xa_be_wasm_msg_i64ovf_raw(), xa_cmod_xcmstrs(Cm));
        false -> nil
    end,
    PfxSid = case (not (OvfSid =:= nil orelse OvfSid =:= [])) of
        true -> xa_sb_get_val("LispError: ", xa_cmod_xcmstrs(Cm));
        false -> nil
    end,
    ReuseP = ((not (OvfSid =:= nil orelse OvfSid =:= [])) andalso
        (not (PfxSid =:= nil orelse PfxSid =:= []))),
    OvfArm = case al_truthy(ReuseP) of
        true ->
            xa_be_wasm_asm(
                nil,
                i32(Le),
                xa_be_wasm_addr32(xa_obj_sym("xstr_", PfxSid, Cm), 16),
                i32(11),
                mcopy(),
                i32((Le + 11)),
                xa_be_wasm_addr32(xa_obj_sym("xstr_", OvfSid, Cm), 16),
                i32((al_len(xa_be_wasm_msg_i64ovf_raw()) + 1)),
                mcopy(),
                i32(Le)
            );
        false -> xa_be_wasm_addr32("rt_wasm_msg_i64ovf", 0, nil)
    end,
    case al_truthy(HasWl) of
        true ->
            xa_be_wasm_asm(
                xa_append_fast(
                    OvfArm,
                    xa_be_wasm_asm(nil, gget(xa_be_wasm_g_leaf_err()), i64(1152921504606846977), op(81), nil)
                ),
                else_(),
                gget(xa_be_wasm_g_leaf_err()),
                i64(1152921504606846979),
                op(81),
                nil,
                i32(Le),
                mem(45, 0, 0),
                nil,
                i32(Le),
                else_(),
                i32(0),
                end_(),
                else_(),
                i32(0),
                end_(),
                end_()
            );
        false -> xa_be_wasm_asm(nil, i32(Le), mem(45, 0, 0), nil, i32(Le), else_(), i32(0), end_())
    end.

%% Build the shared outlined cold helper `rt_wasm_leaf_cold(ov: i32)` for non-inlined leaf exports.
%% Reports 61-bit overflow via `$g_leaf_err = (1<<60)|1` + `unreachable` so `rt_ffi_i64_to_val` / `rt_d_msg_i64ovf` can shake out.
xa_be_wasm_leaf_cold_body(Mc) ->
    Le = xa_be_wasm_lasterr(Mc),
    Scr24 = (xa_be_wasm_scratch(Mc) + 24),
    xa_be_wasm_asm(
        nil,
        gget(xa_be_wasm_g_act()),
        nil,
        call_fn("rt_wasm_reset_state", Mc),
        end_(),
        i32(1),
        gset(xa_be_wasm_g_act()),
        gget(xa_be_wasm_g_inited()),
        i32(2),
        op(72),
        nil,
        call_fn("__wasm_rt_init", Mc),
        end_(),
        i32(Le),
        i32(0),
        mem(58, 0, 0),
        i32(Scr24),
        i32(0),
        mem(54, 2, 0),
        i32(2),
        gset(xa_be_wasm_g_inited()),
        i64(0),
        gset(xa_be_wasm_g_leaf_err()),
        lget(0),
        nil,
        i64(1152921504606846977),
        gset(xa_be_wasm_g_leaf_err()),
        unreach(),
        end_(),
        i32(0),
        gset(xa_be_wasm_g_act())
    ).

%% Re-fold single-use `(l.add (l.shl x (i k)) x)` (`k in 4..16`) into 1-insn `(l.mul x (i (2^k+1)))` for compact Wasm32 leaves.
% local
xa_be_wasm_fold_mul2k1_insts(Insts, I, N, ShM, Uc, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            case ((not (Dn =:= nil orelse Dn =:= [])) andalso
                (Op =:= "l.shl") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                is_number(xa_air_v_op_arg1(al_nth(1, As))) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) >= 4) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =< 16) andalso
                (maps:get(Dn, Uc, nil) =:= 1)) of
                true -> xa_be_wasm_fold_mul2k1_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    al_put(ShM, Dn, al_cons(xa_air_v_op_arg1(al_nth(0, As)), xa_air_v_op_arg1(al_nth(1, As)))),
                    Uc,
                    al_cons(Ins, Acc)
                );
                false -> case ((not (Dn =:= nil orelse Dn =:= [])) andalso
                    (Op =:= "l.add") andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                    true -> V0 = xa_air_v_op_arg1(al_nth(0, As)),
                    V1 = xa_air_v_op_arg1(al_nth(1, As)),
                    H0 = maps:get(V0, ShM, nil),
                    H1 = maps:get(V1, ShM, nil),
                    Hit = case ((not (H0 =:= nil orelse H0 =:= [])) andalso (al_car(H0) =:= V1)) of
                        true -> H0;
                        false -> case ((not (H1 =:= nil orelse H1 =:= [])) andalso (al_car(H1) =:= V0)) of
                            true -> H1;
                            false -> nil
                        end
                    end,
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> xa_be_wasm_fold_mul2k1_insts(Insts, al_wrap((I + 1)), N, ShM, Uc, al_cons(Ins, Acc));
                        false ->
                            Ni = xa_air_mk_inst(
                                Ds,
                                "l.mul",
                                [[var, al_car(Hit)], ['imm-i', al_wrap((al_wrap((1 bsl (al_cdr(Hit) band 63))) + 1))]],
                                xa_air_inst_facts(Ins),
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            ),
                            xa_be_wasm_fold_mul2k1_insts(Insts, al_wrap((I + 1)), N, ShM, Uc, al_cons(Ni, Acc))
                    end;
                    false -> xa_be_wasm_fold_mul2k1_insts(Insts, al_wrap((I + 1)), N, ShM, Uc, al_cons(Ins, Acc))
                end
            end
    end.

% local
xa_be_wasm_fold_mul2k1_fn(Fn) ->
    Blks = xa_air_fn_blocks(Fn),
    case (not (al_len(Blks) =:= 1)) of
        true -> Fn;
        false ->
            Blk = al_at(Blks, 0),
            Insts = xa_air_blk_insts(Blk),
            N = al_len(Insts),
            Uc = al_cdr(xa_be_leaf_ut_scan_insts(Insts, 0, N, #{}, #{})),
            Ni = xa_air_list_to_vec(xa_be_wasm_fold_mul2k1_insts(Insts, 0, N, #{}, Uc, nil)),
            Nblk = xa_air_mk_blk(
                0,
                xa_air_blk_name(Blk),
                xa_air_blk_params(Blk),
                Ni,
                xa_air_blk_term(Blk),
                xa_air_blk_attrs(Blk)
            ),
            Nblks = xa_air_list_to_vec([Nblk]),
            xa_air_opt_dce_fn(xa_air_opt_rebuild_fn(Fn, Nblks))
    end.

%% True when every operand in `as` is a pure scalar (`var`, `imm-i`, `type`, or `blk-ref`) with zero data/global refs.
% local
xa_be_wasm_pure_args_p(As) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Tg = xa_air_v_op_tag(al_car(As)),
            ((Tg =:= var) orelse (Tg =:= 'imm-i') orelse (Tg =:= type) orelse (Tg =:= 'blk-ref'))
        end) of
            true -> xa_be_wasm_pure_args_p(al_cdr(As));
            false -> nil
        end
    end.

%% True when AIR-L op `op` is a pure total scalar ALU/compare/select/copy op reading zero memory, globals, or runtime state.
% local
xa_be_wasm_pure_op_p(Op) ->
    ((Op =:= "l.add") orelse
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
        (Op =:= "l.select") orelse
        (Op =:= "l.zext") orelse
        (Op =:= "l.sext") orelse
        (Op =:= "l.trunc") orelse
        (Op =:= "l.copy") orelse
        (Op =:= "l.val.bits") orelse
        (Op =:= "l.fix.word") orelse
        (Op =:= "h.refine")).

% local
xa_be_wasm_blk_rt_free_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            case (al_truthy(xa_be_wasm_pure_op_p(al_str(xa_air_inst_op(Ins)))) andalso
                al_truthy(xa_be_wasm_pure_args_p(xa_air_inst_args(Ins)))) of
                true -> xa_be_wasm_blk_rt_free_p(Insts, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% True when every block in `fn` is a pure total scalar function reading zero memory/globals/rt_val_t/calls (safe pre-init).
% local
xa_be_wasm_fn_rt_free_p(Blks, B, Nb) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            case (al_truthy(xa_be_wasm_blk_rt_free_p(Insts, 0, al_len(Insts))) andalso
                ((Top =:= "ret") orelse (Top =:= "jump") orelse (Top =:= "br") orelse (Top =:= "switch")) andalso
                al_truthy(xa_be_wasm_pure_args_p(xa_air_term_args(Tm)))) of
                true -> xa_be_wasm_fn_rt_free_p(Blks, al_wrap((B + 1)), Nb);
                false -> nil
            end
    end.

%% Build pure-scalar leaf clones for qualifying `export-c` entries; returns `(cons extra-fns wleaf-map)`.
% local
xa_be_wasm_collect_leaf_clones(Exps, Ufns, Extra, Wlm) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> al_cons(lists:reverse(Extra), Wlm);
        false ->
            D = al_car(Exps),
            Csym = xa_ffi_exp_c_sym(D),
            AfnNm = al_str(xa_ffi_exp_alien_fn(D)),
            Ps = xa_ffi_exp_params(D),
            RetTy = al_str(xa_ffi_exp_ret(D)),
            Fn = case (((RetTy =:= "i64") orelse (RetTy =:= "int")) andalso al_truthy(xa_be_wasm_leaf_ps_ok_p(Ps))) of
                true -> xa_be_wasm_find_fn(AfnNm, Ufns);
                false -> nil
            end,
            case (Fn =:= nil orelse Fn =:= []) of
                true -> xa_be_wasm_collect_leaf_clones(al_cdr(Exps), Ufns, Extra, Wlm);
                false ->
                    Ut = xa_be_leaf_untag_air(Fn, Ps, RetTy),
                    case (not (Ut =:= nil orelse Ut =:= [])) of
                        true ->
                            Nnz = xa_be_leaf_untag_nnz_air(Ut),
                            Ut0 = case (Nnz =:= nil orelse Nnz =:= []) of
                                true -> Ut;
                                false -> Nnz
                            end,
                            Ut1 = xa_be_wasm_fold_mul2k1_fn(Ut0),
                            Cnm = ("xa__wlu_" ++ Csym),
                            Cfn = xa_be_wasm_dtree_to_switch_fn(
                                xa_air_mk_fn(
                                    Cnm,
                                    xa_air_fn_params(Ut1),
                                    xa_air_fn_rets(Ut1),
                                    xa_air_fn_effects(Ut1),
                                    xa_air_fn_caps(Ut1),
                                    xa_air_fn_blocks(Ut1),
                                    xa_air_fn_valtbl(Ut1),
                                    xa_air_fn_valord(Ut1),
                                    xa_air_fn_blkidx(Ut1),
                                    ["loop-opt"]
                                )
                            ),
                            Cblks = xa_air_fn_blocks(Cfn),
                            OneBlkP = (al_len(Cblks) =:= 1),
                            xa_be_wasm_collect_leaf_clones(
                                al_cdr(Exps),
                                Ufns,
                                al_cons(Cfn, Extra),
                                al_put(Wlm, Csym, [untagged, Cnm, (not (Nnz =:= nil orelse Nnz =:= [])), OneBlkP, true])
                            );
                        false ->
                            Tl = xa_be_wasm_peel_tagged_leaf(Fn, ("xa__wlt_" ++ Csym), Ps, RetTy),
                            case (not (Tl =:= nil orelse Tl =:= [])) of
                                true ->
                                    Cfn_1 = xa_be_wasm_dtree_to_switch_fn(Tl),
                                    Cblks_1 = xa_air_fn_blocks(Cfn_1),
                                    RtfP = xa_be_wasm_fn_rt_free_p(Cblks_1, 0, al_len(Cblks_1)),
                                    xa_be_wasm_collect_leaf_clones(
                                        al_cdr(Exps),
                                        Ufns,
                                        al_cons(Cfn_1, Extra),
                                        al_put(Wlm, Csym, [tagged, ("xa__wlt_" ++ Csym), nil, nil, RtfP])
                                    );
                                false -> xa_be_wasm_collect_leaf_clones(al_cdr(Exps), Ufns, Extra, Wlm)
                            end
                    end
            end
    end.

%% Prepare Wasm32 user module before `spec-f64-mod`: attach pure-leaf export clones + convert decision trees to `switch`.
%% Returns `(cons lmod-out wleaf-map)`.
xa_be_wasm_prep_leaf_mod(Lmod, Exps, Td) ->
    Ufns = xa_air_mod_funcs(Lmod),
    Wo = case (Td =:= nil orelse Td =:= []) of
        true -> nil;
        false -> al_nth(8, Td)
    end,
    Cl = case ((is_list(Exps) andalso Exps =/= []) andalso
        (not (Wo =:= nil orelse Wo =:= [])) andalso
        (not al_null(maps:get("no-eh", Wo, nil)))) of
        true -> xa_be_wasm_collect_leaf_clones(Exps, Ufns, nil, #{});
        false -> al_cons(nil, #{})
    end,
    Ufns2 = xa_append_fast(xa_be_wasm_dtree_fns(Ufns, nil), al_car(Cl)),
    al_cons(xa_air_mk_mod(xa_air_mod_name(Lmod), xa_air_mod_data(Lmod), Ufns2, xa_air_mod_attrs(Lmod)), al_cdr(Cl)).

%% Count `i64`/`int` params in `ps` (used to decide whether to share `1<<60` in one cold local).
% local
xa_be_wasm_leaf_cnt_i64(Ps, N) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> N;
        false ->
            S = al_str(al_cdr(al_car(Ps))),
            xa_be_wasm_leaf_cnt_i64(
                al_cdr(Ps),
                case ((S =:= "i64") orelse (S =:= "int")) of
                    true -> al_wrap((N + 1));
                    false -> N
                end
            )
    end.

%% Emit fast non-negative 60-bit filter `i32.wrap_i64((a0 | a1 | ...) >>> 60)` across `i64`/`int`/`u64` params.
% local
xa_be_wasm_leaf_nn_or(Ps, I, Seen, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true ->
            case al_truthy(Seen) of
                true -> al_cons(true, xa_be_wasm_asm(Acc, i64(60), op(136), op(167)));
                false -> al_cons(nil, Acc)
            end;
        false ->
            S = al_str(al_cdr(al_car(Ps))),
            case ((S =:= "i64") orelse (S =:= "int") orelse (S =:= "u64")) of
                true ->
                    A1 = xa_obj_wasm_local_get(I, Acc),
                    xa_be_wasm_leaf_nn_or(
                        al_cdr(Ps),
                        al_wrap((I + 1)),
                        true,
                        case al_truthy(Seen) of
                            true -> al_cons(132, A1);
                            false -> A1
                        end
                    );
                false -> xa_be_wasm_leaf_nn_or(al_cdr(Ps), al_wrap((I + 1)), Seen, Acc)
            end
    end.

%% Emit combined `i32` 61-bit range-overflow check across `i64`/`int` params using `kloc` (`>= 0`) or inline `1<<60`;
%% uses direct `i32.wrap_i64` (`op 167`) after `i64.shr_u 61` (zero `i64.eqz; i32.eqz` double negation).
% local
xa_be_wasm_leaf_i64_or_k(Ps, I, Seen, Kloc, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true ->
            case al_truthy(Seen) of
                true -> al_cons(true, xa_be_wasm_asm(Acc, i64(61), op(136), op(167)));
                false -> al_cons(nil, Acc)
            end;
        false ->
            S = al_str(al_cdr(al_car(Ps))),
            case ((S =:= "i64") orelse (S =:= "int")) of
                true ->
                    A1 = case (Kloc >= 0) of
                        true -> xa_be_wasm_asm(Acc, lget(I), lget(Kloc), op(124));
                        false -> xa_be_wasm_asm(Acc, lget(I), i64(1152921504606846976), op(124))
                    end,
                    xa_be_wasm_leaf_i64_or_k(
                        al_cdr(Ps),
                        al_wrap((I + 1)),
                        true,
                        Kloc,
                        case al_truthy(Seen) of
                            true -> al_cons(132, A1);
                            false -> A1
                        end
                    );
                false -> xa_be_wasm_leaf_i64_or_k(al_cdr(Ps), al_wrap((I + 1)), Seen, Kloc, Acc)
            end
    end.

%% Emit combined `i32` 61-bit range-overflow check across `i64`/`int` params onto `acc`; returns `(cons has-chk acc)`.
% local
xa_be_wasm_leaf_i64_or(Ps, I, Seen, Acc) ->
    xa_be_wasm_leaf_i64_or_k(Ps, I, Seen, -1, Acc).

% local
xa_be_wasm_leaf_u64_or(Ps, I, HasI32, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(HasI32, Acc);
        false -> case (al_str(al_cdr(al_car(Ps))) =:= "u64") of
            true -> A1 = xa_be_wasm_asm(Acc, lget(I), i64(60), op(136), op(167)),
            xa_be_wasm_leaf_u64_or(
                al_cdr(Ps),
                al_wrap((I + 1)),
                true,
                case al_truthy(HasI32) of
                    true -> al_cons(114, A1);
                    false -> A1
                end
            );
            false -> xa_be_wasm_leaf_u64_or(al_cdr(Ps), al_wrap((I + 1)), HasI32, Acc)
        end
    end.

% local
xa_be_wasm_leaf_ovf_i32_k(Ps, Kloc, Acc) ->
    A0 = case (Kloc >= 0) of
        true -> xa_be_wasm_asm(Acc, i64(1152921504606846976), lset(Kloc));
        false -> Acc
    end,
    R1 = xa_be_wasm_leaf_i64_or_k(Ps, 0, nil, Kloc, A0),
    xa_be_wasm_leaf_u64_or(Ps, 0, al_car(R1), al_cdr(R1)).

% local
xa_be_wasm_leaf_ovf_i32(Ps, Acc) ->
    xa_be_wasm_leaf_ovf_i32_k(Ps, -1, Acc).

%% Push leaf-export args onto Wasm stack (`untagged`: raw `local.get`; `tagged`: `shl 3` directly, zero range re-check).
% local
xa_be_wasm_leaf_push_args(Ps, I, UntagP, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            S = al_str(al_cdr(al_car(Ps))),
            case al_truthy(UntagP) of
                true -> xa_be_wasm_leaf_push_args(al_cdr(Ps), al_wrap((I + 1)), true, xa_obj_wasm_local_get(I, Acc));
                false -> case (S =:= "i32") of
                    true -> xa_be_wasm_leaf_push_args(
                        al_cdr(Ps),
                        al_wrap((I + 1)),
                        nil,
                        xa_be_wasm_asm(Acc, lget(I), op(172), i64(3), op(134))
                    );
                    false -> case (S =:= "u32") of
                        true -> xa_be_wasm_leaf_push_args(
                            al_cdr(Ps),
                            al_wrap((I + 1)),
                            nil,
                            xa_be_wasm_asm(Acc, lget(I), op(173), i64(3), op(134))
                        );
                        false -> xa_be_wasm_leaf_push_args(
                            al_cdr(Ps),
                            al_wrap((I + 1)),
                            nil,
                            xa_be_wasm_asm(Acc, lget(I), i64(3), op(134))
                        )
                    end
                end
            end
    end.

%% Index compiled `xa__wlu_*` untagged leaf function records by name for zero-call export-c inlining.
xa_be_wasm_index_wleaf_recs(Recs, M) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> M;
        false ->
            R = al_car(Recs),
            Nm = al_car(R),
            xa_be_wasm_index_wleaf_recs(
                al_cdr(Recs),
                case (is_list(Nm) andalso (al_len(Nm) >= 8) andalso al_truthy(string_eq_at(Nm, 0, "xa__wlu_"))) of
                    true -> al_put(M, Nm, R);
                    false -> M
                end
            )
    end.

%% Emit fast non-negative 60-bit + `$g_leaf_err` filter `((g_leaf_err | a0 | ...) >>> 60) != 0` as a fused branch predicate.
% local
xa_be_wasm_leaf_nn_g64(Ps, I, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> xa_be_wasm_asm(Acc, i64(60), op(136), i64(0), op(82));
        false ->
            S = al_str(al_cdr(al_car(Ps))),
            case ((S =:= "i64") orelse (S =:= "int") orelse (S =:= "u64")) of
                true -> xa_be_wasm_leaf_nn_g64(al_cdr(Ps), al_wrap((I + 1)), al_cons(132, xa_obj_wasm_local_get(I, Acc)));
                false -> xa_be_wasm_leaf_nn_g64(al_cdr(Ps), al_wrap((I + 1)), Acc)
            end
    end.

%% Emit the shared cold guard body (exact 61-bit range check, error clear, optional `nnz` return 0).
%% Safe without a `g_leaf_err == (1<<60)|4` check because callers have `has-init=nil` (init cannot trap).
% local
xa_be_wasm_leaf_zero_cold(Ps, Has64, Kloc, NnzP, Acc) ->
    C1 = case al_truthy(Has64) of
        true ->
            Ov = xa_be_wasm_leaf_ovf_i32_k(Ps, Kloc, Acc),
            xa_be_wasm_asm(
                al_cdr(Ov),
                nil,
                i64(1152921504606846977),
                gset(xa_be_wasm_g_leaf_err()),
                unreach(),
                end_()
            );
        false -> Acc
    end,
    C2 = xa_be_wasm_asm(C1, i64(0), gset(xa_be_wasm_g_leaf_err())),
    case (al_truthy(NnzP) andalso al_truthy(Has64)) of
        true ->
            Nn2 = xa_be_wasm_leaf_nn_or(Ps, 0, nil, C2),
            xa_be_wasm_asm(al_cdr(Nn2), nil, i64(0), ret(), end_());
        false -> C2
    end.

%% Zero-call-guard, zero-memory Wasm32 export-c wrapper for pure-scalar leaves (`has-init=nil`).
%% Emits ZERO guard `call`s and ZERO memory ops so V8 TurboFan drops `sub rsp`, stack-limit checks, hot spills, and `memory_base` loads.
% local
xa_be_wasm_gen_export_leaf_zero(Csym, Pvts, Rvt, Ps, CLocs, BodyRev, NnzP, InlP, UntagP, Cinfo) ->
    Ni64 = xa_be_wasm_leaf_cnt_i64(Ps, 0),
    UseKloc = (Ni64 >= 2),
    Kloc = case al_truthy(UseKloc) of
        true -> al_wrap((xa_list_len(Pvts) + xa_list_len(CLocs)));
        false -> -1
    end,
    St0 = xa_obj_wasm_global_get(xa_be_wasm_g_leaf_err(), nil),
    Has64 = case (Ni64 > 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            al_car(xa_be_wasm_leaf_u64_or(Ps, 0, nil, nil))
    end,
    A0 = case al_truthy(Has64) of
        true -> xa_be_wasm_leaf_nn_g64(Ps, 0, St0);
        false -> xa_be_wasm_asm(St0, i64(0), op(82))
    end,
    ColdEnd = xa_obj_wasm_end(xa_be_wasm_leaf_zero_cold(Ps, Has64, Kloc, NnzP, xa_obj_wasm_if(64, A0))),
    CodeRev = case al_truthy(InlP) of
        true -> xa_append_fast(BodyRev, ColdEnd);
        false ->
            Call0 = xa_obj_wasm_call(al_nth(0, Cinfo), xa_be_wasm_leaf_push_args(Ps, 0, UntagP, ColdEnd)),
            case al_truthy(UntagP) of
                true -> Call0;
                false -> xa_be_wasm_asm(Call0, i64(3), op(135))
            end
    end,
    LocsOut = case al_truthy(UseKloc) of
        true -> xa_append_fast(CLocs, [126]);
        false -> CLocs
    end,
    [
        Csym,
        Pvts,
        case (Rvt =:= nil orelse Rvt =:= []) of
            true -> nil;
            false -> [Rvt]
        end,
        LocsOut,
        CodeRev
    ].

%% Ultra-fast zero-frame Wasm32 export-c wrapper for proven pure-scalar leaves (`--wasm-no-eh`, `uses-heap=nil`, `has-big=nil`).
%% Uses the zero-call-guard path when `has-init=nil`, else outlines cold init/reset/ovf into `rt_wasm_leaf_cold`.
% local
xa_be_wasm_gen_export_leaf(Csym, Pvts, Rvt, Ps, Wle, Ret, Mc) ->
    UntagP = (al_car(Wle) =:= untagged),
    Cnm = al_nth(1, Wle),
    NnzP = al_nth(2, Wle),
    RtfP = al_nth(4, Wle),
    Cinfo = xa_be_wasm_fn_info(Cnm, Mc),
    Wlr = maps:get("wleaf-recs", Mc, nil),
    Crec = case (al_truthy(UntagP) andalso (not (Wlr =:= nil orelse Wlr =:= []))) of
        true -> maps:get(Cnm, Wlr, nil);
        false -> nil
    end,
    InlP = ((not (Crec =:= nil orelse Crec =:= [])) andalso
        (al_nth(1, Crec) =:= Pvts) andalso
        (al_nth(2, Crec) =:= case (Rvt =:= nil orelse Rvt =:= []) of
            true -> nil;
            false -> [Rvt]
        end)),
    CLocs = case al_truthy(InlP) of
        true -> al_nth(3, Crec);
        false -> nil
    end,
    case (al_truthy(RtfP) andalso (not al_truthy(maps:get("has-init", Mc, nil)))) of
        true ->
            xa_be_wasm_gen_export_leaf_zero(
                Csym,
                Pvts,
                Rvt,
                Ps,
                CLocs,
                case al_truthy(InlP) of
                    true -> al_nth(4, Crec);
                    false -> nil
                end,
                NnzP,
                InlP,
                UntagP,
                Cinfo
            );
        false ->
            Ovloc = al_wrap((xa_list_len(Pvts) + xa_list_len(CLocs))),
            St0 = xa_be_wasm_asm(
                nil,
                gget(xa_be_wasm_g_inited()),
                i32(2),
                op(115),
                gget(xa_be_wasm_g_act()),
                op(114),
                gget(xa_be_wasm_g_leaf_err()),
                i64(0),
                op(82),
                op(114)
            ),
            Ov = xa_be_wasm_leaf_ovf_i32(Ps, St0),
            HasOv = al_car(Ov),
            A0a = case al_truthy(HasOv) of
                true -> xa_be_wasm_asm(al_cdr(Ov), ltee(Ovloc), op(114));
                false -> al_cdr(Ov)
            end,
            A0 = case (al_truthy(NnzP) andalso al_truthy(HasOv)) of
                true -> al_cons(114, al_cdr(xa_be_wasm_leaf_nn_or(Ps, 0, nil, A0a)));
                false -> A0a
            end,
            Cold0a = begin
                CIf = xa_obj_wasm_if(64, A0),
                case al_truthy(HasOv) of
                    true -> xa_obj_wasm_local_get(Ovloc, CIf);
                    false -> xa_obj_wasm_i32_const(0, CIf)
                end
            end,
            Cold0 = xa_be_wasm_asm(Cold0a, call_fn("rt_wasm_leaf_cold", Mc)),
            Cold1 = case (al_truthy(NnzP) andalso al_truthy(HasOv)) of
                true -> xa_be_wasm_asm(al_cdr(xa_be_wasm_leaf_nn_or(Ps, 0, nil, Cold0)), nil, i64(0), Ret(), end_());
                false -> Cold0
            end,
            Cold2 = xa_obj_wasm_end(Cold1),
            A2 = case al_truthy(InlP) of
                true -> xa_append_fast(al_nth(4, Crec), Cold2);
                false ->
                    Call0 = xa_obj_wasm_call(al_nth(0, Cinfo), xa_be_wasm_leaf_push_args(Ps, 0, UntagP, Cold2)),
                    case al_truthy(UntagP) of
                        true -> Call0;
                        false -> xa_be_wasm_asm(Call0, i64(3), op(135))
                    end
            end,
            LocsOut = case al_truthy(HasOv) of
                true -> xa_append_fast(CLocs, [127]);
                false -> CLocs
            end,
            [
                Csym,
                Pvts,
                case (Rvt =:= nil orelse Rvt =:= []) of
                    true -> nil;
                    false -> [Rvt]
                end,
                LocsOut,
                A2
            ]
    end.

%% Drop unreferenced large static buffers (`rt_wasm_crc32c_tab` 4 KiB, `rt_wasm_tail_argv` 8 KiB, `rt_wasm_msg_i64ovf`) from `owndata`.
% local
xa_be_wasm_shake_own_data(Xs, RefFinal, HasThunks, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Xs),
            case ((is_list(X) andalso X =/= []) andalso
                (al_car(X) =:= 0) andalso
                (al_nth(1, X) =:= "rt_wasm_crc32c_tab") andalso
                (not maps:is_key("rt_wasm_crc32c_tab", RefFinal)) andalso
                al_pairp(al_cdr(Xs))) of
                true -> xa_be_wasm_shake_own_data(al_cdr(al_cdr(Xs)), RefFinal, HasThunks, Acc);
                false -> case ((is_list(X) andalso X =/= []) andalso
                    (al_car(X) =:= 0) andalso
                    (al_nth(1, X) =:= "rt_wasm_tail_argv") andalso
                    (not al_truthy(HasThunks)) andalso
                    (not maps:is_key("rt_wasm_tail_argv", RefFinal)) andalso
                    al_pairp(al_cdr(Xs))) of
                    true -> xa_be_wasm_shake_own_data(al_cdr(al_cdr(Xs)), RefFinal, HasThunks, Acc);
                    false -> case ((is_list(X) andalso X =/= []) andalso
                        (al_car(X) =:= 0) andalso
                        (al_nth(1, X) =:= "rt_wasm_msg_i64ovf") andalso
                        (not maps:is_key("rt_wasm_msg_i64ovf", RefFinal)) andalso
                        al_pairp(al_cdr(Xs)) andalso
                        al_pairp(al_cdr(al_cdr(Xs)))) of
                        true -> xa_be_wasm_shake_own_data(al_cdr(al_cdr(al_cdr(Xs))), RefFinal, HasThunks, Acc);
                        false -> xa_be_wasm_shake_own_data(al_cdr(Xs), RefFinal, HasThunks, al_cons(X, Acc))
                    end
                end
            end
    end.

%% Initialize the host FFI free-list extent header (omitted in 1-page zero-pointer-FFI MCU mode).
xa_be_wasm_init_ffi_arena(Mc, Acc) ->
    case al_truthy(maps:get("mcu-nogc", Mc, nil)) of
        true -> Acc;
        false ->
            xa_be_wasm_asm(
                Acc,
                xa_be_wasm_addr32("rt_wasm_ffi_extent", 0),
                xa_be_wasm_addr64("rt_wasm_ffi_base", 0),
                mem(55, 3, 0),
                xa_be_wasm_addr32("rt_wasm_ffi_base", 0),
                xa_be_wasm_addr64("rt_wasm_ffi_limit", 0),
                mem(55, 3, 8),
                xa_be_wasm_addr32("rt_wasm_ffi_free_head", 0),
                xa_be_wasm_addr64("rt_wasm_ffi_base", 16),
                mem(55, 3, 0),
                xa_be_wasm_addr32("rt_wasm_ffi_base", 16),
                i64((xa_be_wasm_ffi_size(Mc) - 16)),
                mem(55, 3, 8)
            )
    end.

%% Save activation state into six i64 locals from sv (skips high-TC arena/ffi/cstr reads in MCU zero-GC mode).
xa_be_wasm_save_state(Sv, Mc, Acc) ->
    case al_truthy(maps:get("mcu-nogc", Mc, nil)) of
        true ->
            xa_be_wasm_asm(
                Acc,
                gget(xa_be_wasm_g_ssp()),
                lset(Sv),
                gget(xa_be_wasm_g_fp()),
                lset(al_wrap((Sv + 1))),
                i64(0),
                lset(al_wrap((Sv + 2))),
                i64(0),
                lset(al_wrap((Sv + 3))),
                i64(0),
                lset(al_wrap((Sv + 4))),
                gget(xa_be_wasm_g_imp_rec()),
                lset(al_wrap((Sv + 5)))
            );
        false ->
            xa_be_wasm_asm(
                Acc,
                gget(xa_be_wasm_g_ssp()),
                lset(Sv),
                gget(xa_be_wasm_g_fp()),
                lset(al_wrap((Sv + 1))),
                i32(xa_be_wasm_tc_arena_depth()),
                mem(41, 3, 0),
                lset(al_wrap((Sv + 2))),
                i32(xa_be_wasm_tc_ffi_top()),
                mem(41, 3, 0),
                lset(al_wrap((Sv + 3))),
                i32(xa_be_wasm_tc_cstr_top()),
                mem(41, 3, 0),
                lset(al_wrap((Sv + 4))),
                gget(xa_be_wasm_g_imp_rec()),
                lset(al_wrap((Sv + 5)))
            )
    end.

%% True when a Wasm module satisfies all MCU 1-page zero-heap / zero-FFI-arena constraints.
% local
xa_be_wasm_mcu_ok_p(RtBuilt, Caps, Rfns, OwnFns) ->
    case al_truthy(al_nth(7, RtBuilt)) of
        true ->
            case al_null(maps:get("uses-heap", Caps, nil)) of
                true ->
                    case al_null(maps:get("uses-syms", Caps, nil)) of
                        true ->
                            case al_null(maps:get("uses-arena", Caps, nil)) of
                                true ->
                                    case al_null(maps:get("uses-ffi-cleanup", Caps, nil)) of
                                        true ->
                                            xa_be_wasm_fns_no_high_tc_p(xa_append_fast(Rfns, OwnFns));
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

%% Build and verify the Wasm runtime, falling back cleanly to full non-MCU runtime if late MCU verification rejects.
xa_be_wasm_build_rt_checked(Td, Lmod2, Cmod, DataMap, BcloFlbls, BcloRefs0, Exps, Exts, Caps0, LibP) ->
    R0 = xa_be_wasm_build_rt_mode(
        Td,
        Lmod2,
        Cmod,
        DataMap,
        BcloFlbls,
        BcloRefs0,
        Exps,
        Exts,
        Caps0,
        LibP,
        true
    ),
    Ok0 = xa_be_wasm_mcu_ok_p(R0, al_nth(5, R0), al_nth(0, R0), al_nth(1, R0)),
    case (al_truthy(al_nth(7, R0)) andalso (not al_truthy(Ok0))) of
        true ->
            [xa_be_wasm_build_rt_mode(
    Td,
    Lmod2,
    Cmod,
    DataMap,
    BcloFlbls,
    BcloRefs0,
    Exps,
    Exts,
    Caps0,
    LibP,
    nil
)];
        false -> al_cons(R0, Ok0)
    end.

%% Return the inter-procedural no-memory-growth set from `mc`, defaulting to empty (conservative) in unit fixtures.
xa_be_wasm_mc_nogrow(Mc) ->
    G = maps:get("nogrow", Mc, nil),
    case (G =:= nil orelse G =:= []) of
        true -> #{};
        false -> G
    end.

%% True for synthetic/external Wasm runtime helpers guaranteed neither to grow linear memory nor to resync `$memlim*`.
% local
xa_be_wasm_rt_nogrow_p(Nm) ->
    ((Nm =:= "rt_wasm_host_write") orelse
        (Nm =:= "rt_wasm_host_read") orelse
        (Nm =:= "rt_wasm_host_exit") orelse
        (Nm =:= "rt_wasm_clock_ns") orelse
        (Nm =:= "rt_wasm_wall_ns") orelse
        (Nm =:= "rt_wasm_oob_trap") orelse
        (Nm =:= "rt_wasm_stack_trap") orelse
        (Nm =:= "rt_w1d_vec_writable") orelse
        (Nm =:= "rt_w1d_in_nursery") orelse
        (Nm =:= "rt_w1d_hash_seed")).

%% Classify one direct call/tailcall for `xa-be-wasm-nogrow-set`, scanning known runtime bodies instead of trusting `nogc`.
% local
xa_be_wasm_grow_call(Nm, RtP, Known, Gr, Cs) ->
    case (not is_list(Nm)) of
        true -> al_cons(true, Cs);
        false -> case (not al_null(maps:get(Nm, Known, nil))) of
            true -> [Gr | al_cons(Nm, Cs)];
            false -> case (al_truthy(RtP) andalso al_truthy(xa_be_wasm_rt_nogrow_p(Nm))) of
                true -> al_cons(Gr, Cs);
                false -> al_cons(true, Cs)
            end
        end
    end.

%% Scan instructions `i..n-1` of a block for `xa-be-wasm-nogrow-set` (flagging `l.sys`, `l.store.wb`, `call.ext.raw`, GC).
% local
xa_be_wasm_grow_scan_insts(Insts, I, N, Known, Gr, Cs) ->
    case (I >= N) of
        true -> al_cons(Gr, Cs);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            R = case ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")) of
                true -> xa_be_wasm_grow_call(xa_air_v_callee_name(xa_air_inst_args(Ins)), (Op =:= "call.rt"), Known, Gr, Cs);
                false -> case ((Op =:= "l.sys") orelse
                    (Op =:= "l.store.wb") orelse
                    (Op =:= "call.ext.raw") orelse
                    al_truthy(xa_be_wasm_safepoint_p(Ins, #{}))) of
                    true -> al_cons(true, Cs);
                    false -> al_cons(Gr, Cs)
                end
            end,
            xa_be_wasm_grow_scan_insts(Insts, al_wrap((I + 1)), N, Known, al_car(R), al_cdr(R))
    end.

%% Classify a terminator for `xa-be-wasm-nogrow-set`.
% local
xa_be_wasm_grow_scan_term(Tm, Known, Gr, Cs) ->
    Op = case (Tm =:= nil orelse Tm =:= []) of
        true -> "";
        false -> al_str(xa_air_term_op(Tm))
    end,
    case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u") orelse (Op =:= "tailcall.rt")) of
        true -> R = xa_be_wasm_grow_call(
            xa_air_v_callee_name(xa_air_term_args(Tm)),
            (Op =:= "tailcall.rt"),
            Known,
            Gr,
            Cs
        ),
        al_cons(case al_car(R) of
    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
    _ ->
        (not al_null(xa_be_wasm_retguard(xa_air_term_attrs(Tm))))
end, al_cdr(R));
        false -> case ((Op =:= "jump") orelse
            (Op =:= "br") orelse
            (Op =:= "br.cond") orelse
            (Op =:= "switch") orelse
            (Op =:= "trap") orelse
            (Op =:= "unreachable")) of
            true -> al_cons(Gr, Cs);
            false -> case ((Op =:= "ret") orelse (Op =:= "ret.u")) of
                true -> al_cons(case Gr of
    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
    _ ->
        (not al_null(xa_be_wasm_retguard(xa_air_term_attrs(Tm))))
end, Cs);
                false -> al_cons(true, Cs)
            end
        end
    end.

%% Scan blocks `i..n-1` of one AIR function for `xa-be-wasm-nogrow-set`.
% local
xa_be_wasm_grow_scan_blks(Blks, I, N, Known, Gr, Cs) ->
    case (I >= N) of
        true -> al_cons(Gr, Cs);
        false ->
            B = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(B),
            R = xa_be_wasm_grow_scan_insts(Insts, 0, xa_air_v_ninsts(Insts), Known, Gr, Cs),
            Tr = xa_be_wasm_grow_scan_term(xa_air_blk_term(B), Known, al_car(R), al_cdr(R)),
            xa_be_wasm_grow_scan_blks(Blks, al_wrap((I + 1)), N, Known, al_car(Tr), al_cdr(Tr))
    end.

%% Scan every function for `xa-be-wasm-nogrow-set`, returning `(seed-grow-names . callee->callers)`.
% local
xa_be_wasm_grow_summaries(Fns, Known, Seeds, Rev) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(Seeds, Rev);
        false ->
            F = al_car(Fns),
            Nm = xa_air_fn_name(F),
            Blks = xa_air_fn_blocks(F),
            R = xa_be_wasm_grow_scan_blks(Blks, 0, xa_air_v_nblks(Blks), Known, nil, nil),
            xa_be_wasm_grow_summaries(
                al_cdr(Fns),
                Known,
                case al_truthy(al_car(R)) of
                    true -> al_cons(Nm, Seeds);
                    false -> Seeds
                end,
                xa_be_wasm_gc_add_callers(al_cdr(R), Nm, Rev)
            )
    end.

%% Inter-procedural no-memory-growth set (strict subset of `nogc`): excludes functions that can grow linear memory
%% (via GC, `l.sys`, `l.store.wb`/`rt_rem_slot`, `call.ext.raw`, or `rt_wasm_memory_grow`) so `$tlim8` and loop hoists stay sound.
xa_be_wasm_nogrow_set(Fns) ->
    Known = xa_be_wasm_fn_name_set(Fns, #{}),
    Sm = xa_be_wasm_grow_summaries(Fns, Known, nil, #{}),
    xa_be_wasm_gc_complement(Fns, xa_be_wasm_gc_close(al_car(Sm), al_cdr(Sm), #{}), #{}).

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

