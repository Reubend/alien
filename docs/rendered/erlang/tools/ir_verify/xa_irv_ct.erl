% [Alien pure view (erlang) | 230 fns, 0 structs | 4 effectful]
-module(alien_mod).
-export([xcb_reg/2, xcb_yh_key/1, xcb_yh/2, xcb_ymm/2, xcb_set_yh/3, xcb_set_ymm/4, xcb_vzeroupper/2, xcb_fn_has_jtbl_p/2, xcb_jtbl_span/2, xcb_jtbl_load_lbl/4, xcb_mark_jtb/3, xcb_mark_jtt/3, xcb_jtb_of/2, xcb_jtt_of/2, xcb_set/3, xcb_set_vn/4, xcb_vn/2, xcb_set_sh3/3, xcb_flags/1, xcb_set_flags/3, xcb_set_flags_x/4, xcb_set_flags_xk/5, xcb_flags_k/1, xcb_small_k/1, xcb_ub_refine/4, xcb_sp/1, xcb_cur_sp/2, xcb_active_slot_p/2, xcb_slot/3, xcb_set_slot/4, xcb_set_slot_vn/5, xcb_kill_below_sp/2, xcb_sp_norm/3, xcb_drop_sv/1, xcb_set_sp/2, xcb_join_map/2, xcb_keyset/1, xcb_join/3, xcb_ser_map/1, xcb_ser/1, xcb_where/2, xcb_cc_ok_p/1, xcb_cc/1, xcb_decide/2, xcb_decide_vals/3, xcb_cmp_src/3, xcb_logic_src/1, xcb_arith_src/1, xcb_addr_check/5, xcb_loaded_av/5, xcb_narrow/3, xcb_tc_load_w/6, xcb_tc_self_av/3, xcb_mem_op_err/4, xcb_load/8, xcb_load_sc/9, xcb_access_base/2, xcb_span/2, xcb_span_loop/3, xcb_stack_load/5, xcb_raw_regions_p/2, xcb_idx_nn_p/2, xcb_scaled_idx_nn_p/3, xcb_store/8, xcb_store_sc/9, xcb_store_vn/9, xcb_store_vn_sc/10, xcb_unk_store/3, xcb_sticky/3, xcb_taint_slots/3, xcb_stack_store/5, xcb_stack_store_vn/6, xcb_idx_disp/1, xcb_fresh/1, xcb_so_imm/3, xcb_alu/3, xcb_step_alu/4, xcb_imm_add/2, xcb_off_vn/4, xcb_sgn_refine/3, xcb_vn_map/4, xcb_step_shift_k/4, xcb_step_shift_cl/4, xcb_step_cmp/4, xcb_step_flag_use/4, xcb_step_mov/4, xcb_hp_copy/5, xcb_hp_fresh_norm/5, xcb_movzx8/2, xcb_step_unary/4, xcb_step_rot/4, xcb_step_mem/4, xcb_step_rmw/4, xcb_xmm_load_w/1, xcb_xmm_load_vex256_p/1, xcb_xmm_store_w/1, xcb_ld_x/4, xcb_ld_gpr/9, xcb_bind_stack_ld_vn/9, xcb_ld_gpr_sc/10, xcb_ld_xmm_sc/11, xcb_st/8, xcb_st_sc/9, xcb_st_gpr/8, xcb_st_gpr_sc/9, xcb_st_xmm/8, xcb_st_xmm_sc/9, xcb_st_reg/6, xcb_step_stack/4, xcb_tc_key/1, xcb_tc_path_store/3, xcb_tc_gs_store/4, xct_tc_self_overlap_p/2, xcb_tc_store_check/5, xcb_tc_store_path/4, xcb_tc_path_load/4, xct_tc_widen/1, xcb_seed_tc_args/4, xct_top_like_p/1, xcb_drop_tc/1, xcb_drop_tc_words/1, xcb_step_global/4, xcb_simd_op_err/2, xcb_simd_vex128_p/2, xcb_simd_vex256_p/2, xcb_simd_read/3, xcb_simd_write/5, xcb_step_simd/4, xcb_simd_float_p/1, xcb_fma_p/1, xcb_simd_three_p/1, xcb_simd_op_p/1, xcb_arg_avs/1, xcb_clobber/4, xcb_rt_call/4, xcb_rt_self_check/4, xcb_rt_write_av/2, xcb_rt_unk_write/5, xcb_rt_consume/7, xcb_dangle/2, xcb_dangle_fld/2, xcb_dangle_map/2, xcb_sbfree0/0, xcb_sbfree_ids/1, xcb_sbfree_add/2, xcb_fx_add/2, xcb_fx_sub/2, xcb_rebase/3, xcb_user_call/6, xcb_after_call/2, xcb_add_exit/2, xcb_local_tgt_p/2, xcb_rt_target_p/2, xcb_rt_abort_tgt_p/2, xcb_step_call/4, xcb_tail/4, xcb_pure_tail_p/3, xcb_step_jcc/4, xcb_uub_refine/5, xcb_edge_states/4, xcb_bnd/1, xcb_fall_facts/4, xcb_jcc_out/8, xcb_jtbl_resolve/2, xcb_jtbl_idxs/1, xcb_jtbl_idxs_for/2, xcb_step_jmp/4, xcb_step_rsp/4, xcb_step/4, xcb_loc_eq/4, xcb_loc_eq_loop/7, xcb_eq_rep/2, xcb_eq_inter/3, xcb_eq_inter_loop/6, xcb_ser_eq/1, xcb_propagate/3, xcb_walk/4, xcb_entry_vns/5, xcb_lbl_p/1, xcb_work_loop/2, xcb_check_pass/1, xcb_index_labels/3, xcb_frame_keys/0, xcb_run_fn/4, xcb_widen_map/1, xcb_call_key/3, xcb_call_fn/4, xcb_coord_selftest_ok_p/0, xcb_rounds/4, xcb_fp_param_p/1, xcb_bind_typed_args/5, xcb_mixed_overflow_p/4, xcb_entry_state/2, xcb_entry_yh_loop/2, xcb_bind_arg_regs/3, xcb_index_mir/5, xcb_admit_mir_labels_opts/3, xcb_admit_mir_labels/2, xcb_check_mir_opts/9, xcb_check_mir/8, xcb_nreg/1, xcb_gpr_params_p/1, xcb_seed_extra_args/4, xcb_arch_ctx/2, xcb_digits/3, xcb_raw_kinds/1, xcb_raw_kinds_loop/2, xcb_read_dump/1, xcb_split_dump/1, xcb_check_form/6, xcb_check_form_pre/9, xcb_opt_of/1, xcb_secret_desc/2, xcb_kind_note/2, xcb_level_missing/3, xcb_viol_lines/1, xcb_has_any/2, xcb_viol_class/1, xcb_run_dump_opts/7, xcb_run_dump/6, xcb_run_file/7]).

%% Register accessor (an absent register is fail-closed top).
% -spec xcb_reg(any(), integer()) -> any().
xcb_reg(St, R) ->
    V = maps:get(R, al_at(St, 0), nil),
    case (V =:= nil orelse V =:= []) of
        true -> xct_top();
        false -> V
    end.

%% Pseudo-register key for the upper 128 bits ymm[255:128] of x86-64 vector register x (0..15).
% -spec xcb_yh_key(integer()) -> string().
xcb_yh_key(X) ->
    ("yh" ++ al_str(X)).

%% Upper 128-bit lane abstract value of x86-64 ymm register x (0..15), fail-closed top when absent.
% -spec xcb_yh(any(), integer()) -> any().
xcb_yh(St, X) ->
    V = maps:get(xcb_yh_key(X), al_at(St, 0), nil),
    case (V =:= nil orelse V =:= []) of
        true -> xct_top();
        false -> V
    end.

%% Full 256-bit x86-64 ymm register x (0..15): join of low 128 bits regs[16+x] and upper 128 bits yh[x].
% -spec xcb_ymm(any(), integer()) -> any().
xcb_ymm(St, X) ->
    xct_join(xcb_reg(St, al_wrap((16 + X))), xcb_yh(St, X)).

%% Write the upper 128-bit lane of x86-64 ymm register x (0..15).
% -spec xcb_set_yh(any(), integer(), any()) -> any().
xcb_set_yh(St, X, Av) ->
    al_vec([al_put(al_at(St, 0), xcb_yh_key(X), Av), al_at(St, 1), al_at(St, 2), al_at(St, 3)]).

%% Write both the low 128-bit lane regs[16+x] and the upper 128-bit lane yh[x] of ymm register x (0..15).
% -spec xcb_set_ymm(any(), integer(), any(), any()) -> any().
xcb_set_ymm(St, X, Lo, Hi) ->
    xcb_set_yh(xcb_set(St, al_wrap((16 + X)), Lo), X, Hi).

%% Clear the upper 128-bit lanes of ymm0..ymm15 (x86-64 vzeroupper).
% -spec xcb_vzeroupper(any(), integer()) -> any().
xcb_vzeroupper(St, R) ->
    case (R >= 16) of
        true -> St;
        false -> xcb_vzeroupper(xcb_set_yh(St, R, xct_const(0)), al_wrap((R + 1)))
    end.

%% True when lbl is the table label of an audited jump-table entry belonging to the current function.
% -spec xcb_fn_has_jtbl_p(xai_cfg_map(), any()) -> boolean().
xcb_fn_has_jtbl_p(C, Lbl) ->
    case is_list(Lbl) of
        true ->
            xav_list_any_p(
                fun(Jt) -> ((is_list(Jt) andalso Jt =/= []) andalso (al_car(Jt) =:= Lbl)) end,
                maps:get("jtbls", C, nil)
            );
        false -> nil
    end.

%% Number of target slots in the function's jump table tlbl (0 when absent or empty).
% -spec xcb_jtbl_span(xai_cfg_map(), string()) -> integer().
xcb_jtbl_span(C, Tlbl) ->
    xav_list_fold(
        fun(Acc, Jt) -> case ((is_list(Jt) andalso Jt =/= []) andalso (al_car(Jt) =:= Tlbl)) of
                true -> al_wrap((Acc + xav_list_len(al_cdr(Jt))));
                false -> Acc
            end end,
        0,
        maps:get("jtbls", C, nil)
    ).

%% Jump-table label when [b + ix*8] loads an audited in-range (0 <=u ix < span) entry from a public jtb base, else nil.
% -spec xcb_jtbl_load_lbl(xai_cfg_map(), any(), integer(), integer()) -> any().
xcb_jtbl_load_lbl(C, St, B, Ix) ->
    Tl = xcb_jtb_of(St, B),
    Span = case (Tl =:= nil orelse Tl =:= []) of
        true -> 0;
        false -> xcb_jtbl_span(C, Tl)
    end,
    Bv = xcb_reg(St, B),
    Ixv = xcb_reg(St, Ix),
    Uub = xct_uub_of(Ixv),
    case ((not (Tl =:= nil orelse Tl =:= [])) andalso
        (Span > 0) andalso
        (not al_truthy(xct_s(Bv))) andalso
        (not al_truthy(xct_s(Ixv))) andalso
        al_truthy(xct_scalar_p(Ixv)) andalso
        (not (Uub =:= nil orelse Uub =:= [])) andalso
        (Uub =< Span)) of
        true -> Tl;
        false -> nil
    end.

%% Record in block-local loc that register r's current VN holds the base address of jump table lbl.
% -spec xcb_mark_jtb(any(), integer(), string()) -> any().
xcb_mark_jtb(St, R, Lbl) ->
    Vn = xcb_vn(St, R),
    case (Vn =:= nil orelse Vn =:= []) of
        true -> St;
        false -> al_vec([al_at(St, 0), al_at(St, 1), al_at(St, 2), al_put(al_at(St, 3), ("jtb:" ++ Vn), Lbl)])
    end.

%% Record in block-local loc that register r's current VN holds a target loaded from jump table lbl.
% -spec xcb_mark_jtt(any(), integer(), string()) -> any().
xcb_mark_jtt(St, R, Lbl) ->
    Vn = xcb_vn(St, R),
    case (Vn =:= nil orelse Vn =:= []) of
        true -> St;
        false -> al_vec([al_at(St, 0), al_at(St, 1), al_at(St, 2), al_put(al_at(St, 3), ("jtt:" ++ Vn), Lbl)])
    end.

%% Jump-table label whose base address register r's current VN holds, or nil.
% -spec xcb_jtb_of(any(), integer()) -> any().
xcb_jtb_of(St, R) ->
    Vn = xcb_vn(St, R),
    case (Vn =:= nil orelse Vn =:= []) of
        true -> nil;
        false -> maps:get(("jtb:" ++ Vn), al_at(St, 3), nil)
    end.

%% Jump-table label whose loaded target register r's current VN holds, or nil.
% -spec xcb_jtt_of(any(), integer()) -> any().
xcb_jtt_of(St, R) ->
    Vn = xcb_vn(St, R),
    case (Vn =:= nil orelse Vn =:= []) of
        true -> nil;
        false -> maps:get(("jtt:" ++ Vn), al_at(St, 3), nil)
    end.

%% Write register r, dropping its block-local identity.
% -spec xcb_set(any(), integer(), any()) -> any().
xcb_set(St, R, Av) ->
    al_vec([al_put(al_at(St, 0), R, Av), al_at(St, 1), al_at(St, 2), maps:remove(R, al_at(St, 3))]).

%% Write register r with a known dynamic value number vn (nil = unknown).
% -spec xcb_set_vn(any(), integer(), any(), any()) -> any().
xcb_set_vn(St, R, Av, Vn) ->
    St2 = xcb_set(St, R, Av),
    case (Vn =:= nil orelse Vn =:= []) of
        true -> St2;
        false -> al_vec([al_at(St2, 0), al_at(St2, 1), al_at(St2, 2), al_put(al_at(St2, 3), R, Vn)])
    end.

%% Dynamic value number of register r in the current block, or nil.
% -spec xcb_vn(any(), integer()) -> any().
xcb_vn(St, R) ->
    maps:get(R, al_at(St, 3), nil).

%% Record that value number vn is (shl orig 3) in the current block.
xcb_set_sh3(St, Vn, Orig) ->
    case ((Vn =:= nil orelse Vn =:= []) orelse (Orig =:= nil orelse Orig =:= [])) of
        true -> St;
        false -> al_vec([al_at(St, 0), al_at(St, 1), al_at(St, 2), al_put(al_at(St, 3), ("h" ++ al_str(Vn)), Orig)])
    end.

%% Flags accessor: (vec s src).
xcb_flags(St) ->
    al_at(St, 1).

%% Replace the flags (the optional third flags element records (vn-of-left . right-non-negative) for compares).
xcb_set_flags(St, S, Src) ->
    al_vec([al_at(St, 0), al_vec([S, Src, nil]), al_at(St, 2), al_at(St, 3)]).

%% Replace the flags, recording compare operand facts x.
xcb_set_flags_x(St, S, Src, X) ->
    al_vec([al_at(St, 0), al_vec([S, Src, X]), al_at(St, 2), al_at(St, 3)]).

%% Replace the flags, recording compare operand facts x and the right operand's known value k (see `xcb-small-k`).
xcb_set_flags_xk(St, S, Src, X, K) ->
    al_vec([al_at(St, 0), al_vec([S, Src, X, K]), al_at(St, 2), al_at(St, 3)]).

%% Known right operand value recorded by the last compare, or nil.
xcb_flags_k(Fl) ->
    case (al_len(Fl) > 3) of
        true -> al_at(Fl, 3);
        false -> nil
    end.

%% Upper bound of b when it is a public scalar known to lie in [0, 2^16), else nil.
xcb_small_k(B) ->
    case ((not al_truthy(xct_s(B))) andalso al_null(xct_rs(B)) andalso al_null(xct_so(B))) of
        true ->
            case al_truthy(xct_known_p(B)) of
                true -> xct_ko(B);
                false -> case (al_truthy(xct_nn(B)) andalso is_number(xct_max_of(B)) andalso (xct_max_of(B) =< 65535)) of
                    true -> xct_max_of(B);
                    false -> case al_truthy(xct_hz(B)) of
                        true -> 65535;
                        false -> nil
                    end
                end
            end;
        false -> nil
    end.

%% Signed upper-bound refinement for an edge on which the last public compare x < K or x <= K holds (K below 2^16):
%% every non-negative public pure scalar register or active aligned stack slot holding x's VN lies in [0, 2^16), and
%% when x = orig << 3 for a non-negative fixnum pure scalar orig (0 <= orig < 2^60, so orig << 3 cannot wrap), every
%% public pure scalar register or active slot holding orig lies in [0, 2^16) too.
% -spec xcb_ub_refine(any(), any(), any(), boolean()) -> any().
xcb_ub_refine(St, Sp, Fl, Holds) ->
    X = al_at(Fl, 2),
    case ((not al_truthy(Holds)) orelse
        al_truthy(al_at(Fl, 0)) orelse
        (not (is_list(X) andalso X =/= [])) orelse
        al_null(xcb_flags_k(Fl))) of
        true -> St;
        false ->
            St1 = xcb_vn_map(
                St,
                Sp,
                al_car(X),
                fun(V) -> case (al_truthy(xct_nn(V)) andalso (not al_truthy(xct_s(V)))) of
                        true -> al_put(al_put(xct_with_nn(V), 3, true), 4, true);
                        false -> V
                    end end
            ),
            Orig = maps:get(("h" ++ al_str(al_car(X))), al_at(St1, 3), nil),
            case (Orig =:= nil orelse Orig =:= []) of
                true -> St1;
                false ->
                    xcb_vn_map(
                        St1,
                        Sp,
                        Orig,
                        fun(V_1) -> case (al_truthy(xct_nn(V_1)) andalso al_truthy(xct_fx(V_1)) andalso (not al_truthy(xct_s(V_1)))) of
                                true -> al_put(al_put(xct_with_nn(V_1), 3, true), 4, true);
                                false -> V_1
                            end end
                    )
            end
    end.

%% Current rsp offset relative to the entry rsp, or nil when untracked.
xcb_sp(St) ->
    xct_so(xcb_reg(St, 4)).

%% Current stack pointer offset relative to function entry (rsp = 4 on x86-64, sp = 31 on AArch64), or nil.
% -spec xcb_cur_sp(xai_cfg_map(), any()) -> any().
xcb_cur_sp(C, St) ->
    xct_so(xcb_reg(St, al_map_get_or(C, "spreg", 4))).

%% True when aligned 8-byte slot off lies fully within the currently allocated private frame [sp, 0).
% -spec xcb_active_slot_p(any(), any()) -> boolean().
xcb_active_slot_p(Sp, Off) ->
    case al_truthy(fixnump(Sp)) of
        true ->
            case al_truthy(fixnump(Off)) of
                true ->
                    ((Off >= Sp) andalso (Off < 0) andalso ((Off band 7) =:= 0));
                false -> nil
            end;
        false -> nil
    end.

%% Stack slot read (missing, caller-frame, untracked-sp, or below-sp slots are fail-closed top).
% -spec xcb_slot(any(), any(), integer()) -> any().
xcb_slot(St, Sp, Off) ->
    V = maps:get(Off, al_at(St, 2), nil),
    case ((V =:= nil orelse V =:= []) orelse (not al_truthy(xcb_active_slot_p(Sp, Off)))) of
        true -> xct_top();
        false -> V
    end.

%% Stack slot write, always invalidating any block-local value number attached to slot off; writes outside the
%% active private frame [sp, 0) drop the slot instead of recording stale memory.
% -spec xcb_set_slot(any(), any(), integer(), any()) -> any().
xcb_set_slot(St, Sp, Off, Av) ->
    S = case al_truthy(xcb_active_slot_p(Sp, Off)) of
        true -> al_put(al_at(St, 2), Off, Av);
        false -> maps:remove(Off, al_at(St, 2))
    end,
    al_vec([al_at(St, 0), al_at(St, 1), S, maps:remove(("sv" ++ al_str(Off)), al_at(St, 3))]).

%% Stack slot write recording a block-local value number only for an active aligned private slot holding a pure public scalar.
% -spec xcb_set_slot_vn(any(), any(), integer(), any(), any()) -> any().
xcb_set_slot_vn(St, Sp, Off, Av, Vn) ->
    St2 = xcb_set_slot(St, Sp, Off, Av),
    case (al_truthy(xcb_active_slot_p(Sp, Off)) andalso
        (not (Vn =:= nil orelse Vn =:= [])) andalso
        (not al_truthy(xct_s(Av))) andalso
        al_null(xct_rs(Av)) andalso
        al_null(xct_so(Av))) of
        true ->
            al_vec([
                al_at(St2, 0),
                al_at(St2, 1),
                al_at(St2, 2),
                al_put(al_at(St2, 3), ("sv" ++ al_str(Off)), al_cons(Off, Vn))
            ]);
        false -> St2
    end.

%% Drop every stack slot and block-local slot VN outside the active private frame [sp, 0) (all of them when sp is nil).
xcb_kill_below_sp(St, Sp) ->
    Slots = case (Sp =:= nil orelse Sp =:= []) of
        true -> #{};
        false ->
            xav_list_fold(
                fun(Acc, K) -> case (is_number(K) andalso al_truthy(xcb_active_slot_p(Sp, K))) of
                        true -> Acc;
                        false -> maps:remove(K, Acc)
                    end end,
                al_at(St, 2),
                maps:keys(al_at(St, 2))
            )
    end,
    Loc = xav_list_fold(
        fun(Acc_1, K_1) -> case (is_list(K_1) andalso al_truthy(xav_str_starts_with_p(K_1, "sv"))) of
                true ->
                    E = maps:get(K_1, Acc_1, nil),
                    case ((is_list(E) andalso E =/= []) andalso
                        is_number(al_car(E)) andalso
                        al_truthy(xcb_active_slot_p(Sp, al_car(E)))) of
                        true -> Acc_1;
                        false -> maps:remove(K_1, Acc_1)
                    end;
                false -> Acc_1
            end end,
        al_at(St, 3),
        maps:keys(al_at(St, 3))
    ),
    al_vec([al_at(St, 0), al_at(St, 1), Slots, Loc]).

%% Reconcile stack-slot lifetimes after one instruction stepped st0 -> st1: an untracked or discontinuous stack
%% pointer drops all tracked slots and slot VNs, and any stack shrink drops released slots below the new sp.
% -spec xcb_sp_norm(xai_cfg_map(), any(), any()) -> any().
xcb_sp_norm(C, St0, St1) ->
    case (St1 =:= nil orelse St1 =:= []) of
        true -> nil;
        false ->
            Sp0 = xcb_cur_sp(C, St0),
            Sp1 = xcb_cur_sp(C, St1),
            case ((Sp0 =:= nil orelse Sp0 =:= []) orelse (Sp1 =:= nil orelse Sp1 =:= [])) of
                true -> xcb_kill_below_sp(St1, nil);
                false -> case (Sp1 > Sp0) of
                    true -> xcb_kill_below_sp(St1, Sp1);
                    false -> St1
                end
            end
    end.

%% Drop every block-local stack-slot value number (used across runtime calls, unattributed writes, and fail-closed stores).
xcb_drop_sv(St) ->
    al_vec([
        al_at(St, 0),
        al_at(St, 1),
        al_at(St, 2),
        xav_list_fold(
            fun(Acc, K) -> case (is_list(K) andalso al_truthy(xav_str_starts_with_p(K, "sv"))) of
                    true -> maps:remove(K, Acc);
                    false -> Acc
                end end,
            al_at(St, 3),
            maps:keys(al_at(St, 3))
        )
    ]).

%% Set rsp to offset off.
xcb_set_sp(St, Off) ->
    xcb_set(St, 4, xct_mk(nil, 0, 0, nil, nil, nil, Off)).

%% Join two register/slot maps pointwise; keys missing on one side become top (uninitialized on that path).
% -spec xcb_join_map(xct_amap(), xct_amap()) -> xct_amap().
xcb_join_map(A, B) ->
    Ks = maps:keys(xav_map_union(xcb_keyset(A), xcb_keyset(B))),
    xav_list_fold(
        fun(Acc, K) -> X = maps:get(K, A, nil),
            Y = maps:get(K, B, nil),
            al_put(Acc, K, case ((X =:= nil orelse X =:= []) orelse (Y =:= nil orelse Y =:= [])) of
            true -> xct_top();
            false -> xct_join(X, Y)
        end) end,
        #{},
        Ks
    ).

%% The key set of a map as a set map.
% -spec xcb_keyset(xct_amap()) -> xct_amap().
xcb_keyset(M) ->
    xav_build_set_loop(maps:keys(M), #{}).

%% Join two machine states (nil = unreached), dropping tracked stack slots whenever the joined stack pointer is untracked.
% -spec xcb_join(any(), any(), integer()) -> any().
xcb_join(A, B, Spk) ->
    case (A =:= nil orelse A =:= []) of
        true -> case (B =:= nil orelse B =:= []) of
            true -> nil;
            false -> xcb_kill_below_sp(B, xct_so(xcb_reg(B, Spk)))
        end;
        false -> case (B =:= nil orelse B =:= []) of
            true -> xcb_kill_below_sp(A, xct_so(xcb_reg(A, Spk)));
            false -> Fa = al_at(A, 1),
            Fb = al_at(B, 1),
            Regs = xcb_join_map(al_at(A, 0), al_at(B, 0)),
            Sp = begin
                V = maps:get(Spk, Regs, nil),
                case (V =:= nil orelse V =:= []) of
                    true -> nil;
                    false -> xct_so(V)
                end
            end,
            al_vec([
                Regs,
                al_vec([
                    case al_at(Fa, 0) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            al_at(Fb, 0)
                    end,
                    case (al_at(Fa, 1) =:= al_at(Fb, 1)) of
                        true -> al_at(Fa, 1);
                        false -> nil
                    end,
                    nil
                ]),
                case (Sp =:= nil orelse Sp =:= []) of
                    true -> #{};
                    false -> xcb_join_map(al_at(A, 2), al_at(B, 2))
                end,
                #{}
            ])
        end
    end.

%% Canonical string of a register map (for change detection and call keys).
% -spec xcb_ser_map(xct_amap()) -> string().
xcb_ser_map(M) ->
    xav_list_fold(
        fun(Acc, K) -> (Acc ++ " " ++ al_str(K) ++ "=" ++ xct_ser(maps:get(K, M, nil))) end,
        "",
        maps:keys(M)
    ).

%% Canonical string of a state.
% -spec xcb_ser(any()) -> string().
xcb_ser(St) ->
    case (St =:= nil orelse St =:= []) of
        true -> "_";
        false -> (xcb_ser_map(al_at(St, 0)) ++ "|" ++ al_str(al_at(al_at(St, 1), 0)) ++ al_str(al_at(al_at(St, 1), 1)) ++ "|" ++ xcb_ser_map(al_at(St, 2)))
    end.

%% Location string for violation messages.
% -spec xcb_where(xai_cfg_map(), integer()) -> string().
xcb_where(C, Idx) ->
    Iv = maps:get("iv", C, nil),
    ("[B] " ++ maps:get("fnname", C, nil) ++ " (" ++ maps:get("fn", C, nil) ++ "): inst " ++ al_str(Idx) ++ case ((is_tuple(Iv) andalso element(1, Iv) =:= al_vec) andalso (Idx >= 0) andalso (Idx < al_len(Iv))) of
    true -> (" " ++ al_str(al_at(Iv, Idx)));
    false -> ""
end).

%% True when cc is one of the 14 canonical x86-64 condition-code mnemonics accepted by xa-cc-code.
% -spec xcb_cc_ok_p(any()) -> boolean().
xcb_cc_ok_p(Cc) ->
    (is_list(Cc) andalso
        ((Cc =:= "o") orelse
            (Cc =:= "no") orelse
            (Cc =:= "b") orelse
            (Cc =:= "ae") orelse
            (Cc =:= "e") orelse
            (Cc =:= "ne") orelse
            (Cc =:= "be") orelse
            (Cc =:= "a") orelse
            (Cc =:= "s") orelse
            (Cc =:= "ns") orelse
            (Cc =:= "l") orelse
            (Cc =:= "ge") orelse
            (Cc =:= "le") orelse
            (Cc =:= "g"))).

%% Canonical x86-64 condition-code name (only the 14 names encoded by xa-cc-code are accepted; aliases fail closed).
% -spec xcb_cc(string()) -> string().
xcb_cc(Cc) ->
    case al_truthy(xcb_cc_ok_p(Cc)) of
        true -> Cc;
        false -> ""
    end.

%% Decide condition cc from a flags source: 1 always, 0 never, -1 data dependent. Sources: ("eq") ZF=1 CF=SF=OF=0,
%% ("zf" z) only ZF known, ("vals" x y) a compare of two known small non-negative integers.
% -spec xcb_decide(string(), any()) -> integer().
xcb_decide(Cc0, Src) ->
    Cc = xcb_cc(Cc0),
    K = case (is_list(Src) andalso Src =/= []) of
        true -> al_car(Src);
        false -> nil
    end,
    case (K =:= nil orelse K =:= []) of
        true -> -1;
        false -> case (K =:= "eq") of
            true -> case ((Cc =:= "e") orelse
                (Cc =:= "ae") orelse
                (Cc =:= "be") orelse
                (Cc =:= "ns") orelse
                (Cc =:= "no") orelse
                (Cc =:= "ge") orelse
                (Cc =:= "le")) of
                true -> 1;
                false -> case ((Cc =:= "ne") orelse
                    (Cc =:= "b") orelse
                    (Cc =:= "a") orelse
                    (Cc =:= "s") orelse
                    (Cc =:= "o") orelse
                    (Cc =:= "l") orelse
                    (Cc =:= "g")) of
                    true -> 0;
                    false -> -1
                end
            end;
            false -> case (K =:= "zf") of
                true -> case (Cc =:= "e") of
                    true -> al_nth(1, Src);
                    false -> case (Cc =:= "ne") of
                        true -> al_wrap((1 - al_nth(1, Src)));
                        false -> -1
                    end
                end;
                false -> case (K =:= "no-ovf") of
                    true -> case (Cc =:= "o") of
                        true -> 0;
                        false -> case (Cc =:= "no") of
                            true -> 1;
                            false -> -1
                        end
                    end;
                    false -> case (K =:= "vals") of
                        true -> xcb_decide_vals(Cc, al_nth(1, Src), al_nth(2, Src));
                        false -> -1
                    end
                end
            end
        end
    end.

%% Decide cc for cmp x, y over small non-negative integers (signed and unsigned orders agree, no overflow).
% -spec xcb_decide_vals(string(), integer(), integer()) -> integer().
xcb_decide_vals(Cc, X, Y) ->
    R = case (Cc =:= "e") of
        true -> (X =:= Y);
        false -> case (Cc =:= "ne") of
            true -> (not (X =:= Y));
            false -> case ((Cc =:= "b") orelse (Cc =:= "l") orelse (Cc =:= "s")) of
                true -> (X < Y);
                false -> case ((Cc =:= "ae") orelse (Cc =:= "ge") orelse (Cc =:= "ns")) of
                    true -> (X >= Y);
                    false -> case ((Cc =:= "be") orelse (Cc =:= "le")) of
                        true -> (X =< Y);
                        false -> case ((Cc =:= "a") orelse (Cc =:= "g")) of
                            true -> (X > Y);
                            false -> case (Cc =:= "o") of
                                true -> nil;
                                false -> case (Cc =:= "no") of
                                    true -> true;
                                    false -> unk
                                end
                            end
                        end
                    end
                end
            end
        end
    end,
    case (R =:= unk) of
        true -> -1;
        false -> case al_truthy(R) of
            true -> 1;
            false -> 0
        end
    end.

%% Flags source for a compare of a and b (same-p = same dynamic value).
% -spec xcb_cmp_src(any(), any(), boolean()) -> any().
xcb_cmp_src(A, B, SameP) ->
    case al_truthy(SameP) of
        true -> ["eq"];
        false -> case ((not al_null(xct_so(A))) andalso (not al_null(xct_so(B))) andalso (xct_so(A) =:= xct_so(B))) of
            true -> ["eq"];
            false -> case (al_truthy(xct_known_p(A)) andalso al_truthy(xct_known_p(B))) of
                true -> ["vals", xct_ko(A), xct_ko(B)];
                false -> case (not (((xct_kz(A) band xct_ko(B)) bor (xct_ko(A) band xct_kz(B))) =:= 0)) of
                    true -> ["zf", 0];
                    false -> nil
                end
            end
        end
    end.

%% Flags source for a logic result r (and/or/xor/test: CF=OF=0).
xcb_logic_src(R) ->
    case (al_truthy(xct_known_p(R)) andalso (xct_ko(R) =:= 0)) of
        true -> ["eq"];
        false -> case (not (xct_ko(R) =:= 0)) of
            true -> ["zf", 0];
            false -> nil
        end
    end.

%% Flags source for an arithmetic result r (only ZF can be known).
xcb_arith_src(R) ->
    case (al_truthy(xct_known_p(R)) andalso (xct_ko(R) =:= 0)) of
        true -> ["zf", 1];
        false -> case (not (xct_ko(R) =:= 0)) of
            true -> ["zf", 0];
            false -> nil
        end
    end.

%% Sink checks for a memory operand [base + idx*scale + disp]: secret base or index registers leak the address.
% -spec xcb_addr_check(xai_cfg_map(), any(), integer(), integer(), integer()) -> xai_cfg_map().
xcb_addr_check(C, St, B, Ix, Idx) ->
    C1 = case al_truthy(xct_s(xcb_reg(St, B))) of
        true -> xct_viol(C, (xcb_where(C, Idx) ++ ": secret base address register in memory operand"));
        false -> C
    end,
    case ((Ix >= 0) andalso al_truthy(xct_s(xcb_reg(St, Ix)))) of
        true ->
            xct_viol(
                C1,
                (xcb_where(C, Idx) ++ ": secret index register in memory operand (secret table lookup)")
            );
        false -> C1
    end.

%% Abstract value loaded with width w bytes from taint s and range flag fx (signed-p: sign-extending load); raw-p
%% means the bytes come from raw data or header words, never from a stored pointer. Any other load may carry a
%% pointer's bytes back (a 16- or 32-byte load in a vector lane, or a sub-word load whose halves reassemble a pointer
%% to public data that xor with another pointer would re-attribute), so it is unattributed.
% -spec xcb_loaded_av(any(), any(), integer(), boolean(), boolean()) -> any().
xcb_loaded_av(S, Fx, W, SignedP, RawP) ->
    Rs = case al_truthy(RawP) of
        true -> nil;
        false -> xct_unk_rs()
    end,
    case (W =:= 8) of
        true -> xct_mk(S, 0, 0, nil, Fx, Rs, nil);
        false -> case (W > 8) of
            true -> xct_mk(S, 0, 0, nil, nil, Rs, nil);
            false -> case al_truthy(SignedP) of
                true -> xct_mk(S, 0, 0, nil, true, Rs, nil);
                false -> xct_zext(xct_mk(S, 0, 0, nil, nil, Rs, nil), al_wrap((W * 8)))
            end
        end
    end.

%% Narrow a stack or thread-context slot value to a w-byte load (signed-p: sign-extending). The low bytes of a
%% pointer keep its region set (xct-mem-rs), so a pointer reassembled from partial loads still reaches its regions.
% -spec xcb_narrow(any(), integer(), boolean()) -> any().
xcb_narrow(V, W, SignedP) ->
    case (W >= 8) of
        true -> V;
        false -> case al_truthy(SignedP) of
            true -> xct_mk(xct_s(V), 0, 0, nil, true, xct_mem_rs(V), nil);
            false -> xct_zext(xct_with_rs(V, xct_mem_rs(V), nil), al_wrap((W * 8)))
        end
    end.

%% Width- and alignment-aware TCB load: (values c av). A load outside the 128 KiB block fails closed, and so does any
%% load that overlaps the self-pointer word [0, 8) but the exact word, which reads the TCB address (xcb-tc-self-av).
%% Otherwise an aligned access within one word narrows the path-tracked slot (or its "gs" fallback, xcb-tc-path-load)
%% and any other access joins every overlapped aligned slot (xct-tc-load-span) and narrows a sub-word result; both
%% join the "tcb" region taint.
% -spec xcb_tc_load_w(xai_cfg_map(), any(), integer(), integer(), boolean(), string()) -> any().
xcb_tc_load_w(C, St, Off, W, SignedP, Where) ->
    case (not al_truthy(xct_tc_in_block_p(Off, W))) of
        true -> {values, xct_viol(C, (Where ++ ": thread-context load outside the 128 KiB block (fail closed)")), xcb_narrow(xct_top(), W, SignedP)};
        false -> case ((Off =:= 0) andalso (W =:= 8)) of
            true -> xcb_tc_self_av(C, St, Where);
            false -> case al_truthy(xct_tc_self_overlap_p(Off, W)) of
                true -> {values, xct_viol(
    C,
    (Where ++ ": partial or unaligned load of the TCB self-pointer word [0, 8) (fail closed)")
), xcb_narrow(xct_top(), W, SignedP)};
                false -> case (((Off band 7) =:= 0) andalso (W =< 8)) of
                    true -> {values, C1, V0} = xcb_tc_path_load(C, St, Off, Where),
                    {values, C1, xcb_narrow(xca_tc_region_join(C1, V0), W, SignedP)};
                    false -> {values, C1_1, V0_1} = xct_tc_load_span(C, Off, W, Where),
                    V1 = xca_tc_region_join(C1_1, V0_1),
                    {values, C1_1, case (W < 8) of
    true -> xcb_narrow(V1, W, SignedP);
    false -> V1
end}
                end
            end
        end
    end.

%% The TCB address read from the self-pointer word [0, 8) (`mov r, gs:[0]`, or any exact load of the word through a
%% TCB pointer on either ISA): (values c av), the TCB pointer while this path still holds "tcself" (the entry state
%% seeds it; a store that may overwrite the word drops it, also in a callee whose exit state comes back), else a
%% violation and top. A sticky secret unattributed store ("unkst") joins the "tcb" region taint, as for every TCB read.
% -spec xcb_tc_self_av(xai_cfg_map(), any(), string()) -> any().
xcb_tc_self_av(C, St, Where) ->
    Sv = maps:get("tcself", al_at(St, 0), nil),
    case ((Sv =:= nil orelse Sv =:= []) orelse al_truthy(xct_top_like_p(Sv))) of
        true ->
            {values, xct_viol(
    C,
    (Where ++ ": TCB self-pointer word [0, 8) read after a store that may have overwritten it (fail closed)")
), xct_top()};
        false ->
            {values, C, case al_truthy(maps:get("unkst", C, nil)) of
    true -> xca_tc_region_join(C, xca_tc_av());
    false -> xca_tc_av()
end}
    end.

%% Validate memory operand registers and displacement for the target architecture (x86-64 requires GPRs 0..15,
%% SIB index != rsp, and signed i32 displacement; AArch64 requires base 0..31, index -1 or 0..30, and offset in
%% [-1024, 65520]); returns nil when valid or a fail-closed diagnostic suffix.
% -spec xcb_mem_op_err(xai_cfg_map(), any(), any(), any()) -> string() | nil.
xcb_mem_op_err(C, B, Ix, Disp) ->
    case (maps:get("arch", C, nil) =:= "a64") of
        true -> case (not (al_truthy(fixnump(B)) andalso (B >= 0) andalso (B =< 31))) of
            true -> "invalid AArch64 base register in memory operand (fail closed)";
            false -> case (not ((Ix =:= -1) orelse (al_truthy(fixnump(Ix)) andalso (Ix >= 0) andalso (Ix =< 30)))) of
                true -> "invalid AArch64 index register in memory operand (fail closed)";
                false -> case (not (al_truthy(fixnump(Disp)) andalso (Disp >= -1024) andalso (Disp =< 65520))) of
                    true -> "memory displacement out of AArch64 range (fail closed)";
                    false -> nil
                end
            end
        end;
        false -> case (not al_truthy(xav_reg_ok_p(B))) of
            true -> "invalid base register in memory operand (fail closed)";
            false -> case (not ((Ix =:= -1) orelse (al_truthy(xav_reg_ok_p(Ix)) andalso (not (Ix =:= 4))))) of
                true -> "invalid or rsp SIB index register in memory operand (fail closed)";
                false -> case (not al_truthy(xav_i32_ok_p(Disp))) of
                    true -> "memory displacement out of x86-64 i32 range (fail closed)";
                    false -> nil
                end
            end
        end
    end.

%% Load w bytes from [b + ix + disp] with unscaled index (scale 1, ix = -1 for none): (values c av).
% -spec xcb_load(xai_cfg_map(), any(), any(), any(), any(), integer(), boolean(), integer()) -> any().
xcb_load(C, St, B, Ix, Disp, W, SignedP, Idx) ->
    xcb_load_sc(C, St, B, Ix, 1, Disp, W, SignedP, Idx).

%% Load w bytes from [b + ix*sc + disp] (ix = -1 for none): (values c av). A frame address in either register is a
%% stack access (an indexed one is top), and the regions an index register may point into join the base's
%% (xcb-access-base), so a pointer difference in ix cannot read another region's data as the base's. A load through a
%% TCB pointer at an unknown offset (indexed, or a computed base) may read any word, inside the block or not (a
%% secret stack slot, the self-pointer word, a partial word), so it is fail-closed top and never reads "tcb".
% -spec xcb_load_sc(xai_cfg_map(), any(), any(), any(), integer(), any(), integer(), boolean(), integer()) -> any().
xcb_load_sc(C, St, B, Ix, Sc, Disp, W, SignedP, Idx) ->
    Merr = xcb_mem_op_err(C, B, Ix, Disp),
    case (not (Merr =:= nil orelse Merr =:= [])) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": " ++ Merr)), xcb_narrow(xct_top(), W, SignedP)};
        false ->
            C1 = xcb_addr_check(C, St, B, Ix, Idx),
            Base = xcb_reg(St, B),
            Ixv = case (Ix >= 0) of
                true -> xcb_reg(St, Ix);
                false -> nil
            end,
            So = xct_so(Base),
            TcP = case xca_tc_p(Base) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Ix >= 0) of true -> xca_tc_p(Ixv); false -> nil end
            end,
            Tco = case (al_truthy(TcP) andalso (Ix < 0)) of
                true -> xca_tc_off(Base, Disp);
                false -> nil
            end,
            case ((not (So =:= nil orelse So =:= [])) andalso (Ix < 0)) of
                true -> Off = xcb_fx_add(So, Disp),
                End = case (Off =:= nil orelse Off =:= []) of
                    true -> nil;
                    false -> xcb_fx_add(Off, W)
                end,
                Serr = case ((Off =:= nil orelse Off =:= []) orelse (End =:= nil orelse End =:= [])) of
                    true -> nil;
                    false -> xcb_alloca_spill_err(C1, Off, W)
                end,
                case ((Off =:= nil orelse Off =:= []) orelse (End =:= nil orelse End =:= [])) of
                    true -> {values, xct_viol(C1, (xcb_where(C, Idx) ++ ": stack load offset overflow (fail closed)")), xcb_narrow(xct_top(), W, SignedP)};
                    false -> case (not (Serr =:= nil orelse Serr =:= [])) of
                        true -> {values, xct_viol(C1, (xcb_where(C, Idx) ++ ": " ++ Serr)), xcb_narrow(xct_top(), W, SignedP)};
                        false -> {values, C1, xcb_stack_load(St, xcb_cur_sp(C, St), Off, W, SignedP)}
                    end
                end;
                false -> case ((not (So =:= nil orelse So =:= [])) orelse ((Ix >= 0) andalso (not al_null(xct_so(Ixv))))) of
                    true -> {values, C1, xct_top()};
                    false -> case (not (Tco =:= nil orelse Tco =:= [])) of
                        true -> xcb_tc_load_w(C1, St, Tco, W, SignedP, xcb_where(C, Idx));
                        false -> case al_truthy(TcP) of
                            true -> {values, C1, case (W < 8) of
    true -> xcb_narrow(xct_top(), W, SignedP);
    false -> xct_top()
end};
                            false -> Ab = xcb_access_base(Base, Ixv),
                            Ids0 = xct_base_ids(Ab),
                            RawOrel = xct_objrel(Ab, Disp, (Ix >= 0), xcb_scaled_idx_nn_p(St, Ix, Sc)),
                            Orel = xct_orel_w(RawOrel, W),
                            {values, Oerr, Alw} = xcb_alloca_access_check(C1, Ids0, Ab, Ix, Ixv, Sc, Disp, RawOrel, W),
                            C1b = case (Oerr =:= nil orelse Oerr =:= []) of
                                true -> C1;
                                false -> xct_viol(C1, (xcb_where(C, Idx) ++ ": " ++ Oerr))
                            end,
                            Rids = case al_truthy(Alw) of
                                true -> xcb_alloca_all_ids(C1, Ids0);
                                false -> Ids0
                            end,
                            Rorel = case al_truthy(Alw) of
                                true -> nil;
                                false -> Orel
                            end,
                            {values, S0, Fx} = xct_rg_read_word(
                                C1b,
                                Rids,
                                Rorel,
                                case ((Ix < 0) andalso (not al_truthy(Alw))) of
                                    true -> W;
                                    false -> 0
                                end
                            ),
                            S = case S0 of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case al_truthy(Alw) of true -> xcb_any_stack_sec_p(St); false -> nil end
                            end,
                            V = xcb_loaded_av(S, Fx, W, SignedP, xcb_raw_regions_p(C1b, Ab)),
                            Fv = case ((Ix < 0) andalso (not al_truthy(Alw))) of
                                true -> xct_fld_load(C1b, Ids0, Orel, W);
                                false -> nil
                            end,
                            {values, C1b, case (not (Fv =:= nil orelse Fv =:= [])) of
    true -> Fv;
    false -> case ((Ix < 0) andalso
        (not al_truthy(Alw)) andalso
        (not al_truthy(SignedP)) andalso
        al_truthy(xct_meta_load_p(C1b, Ab, Orel, W))) of
        true -> xct_meta_av(V, Orel);
        false -> V
    end
end}
                        end
                    end
                end
            end
    end.

%% Region-lookup base of an access [b + ix*scale + disp]: the base value itself, or, when the index register may hold a
%% pointer (a pointer difference in ix moves the address into its regions; a rewritten frame address adds "unk"), a
%% copy whose region set also holds the index's and whose object position is unknown.
xcb_access_base(Base, Ixv) ->
    case ((Ixv =:= nil orelse Ixv =:= []) orelse al_null(xct_mem_rs(Ixv))) of
        true -> Base;
        false ->
            xct_with_po(
                xct_with_rs(
                    Base,
                    xct_rs_union(
                        case al_null(xct_rs(Base)) of
                            true -> xct_unk_rs();
                            false -> xct_rs(Base)
                        end,
                        xct_mem_rs(Ixv)
                    ),
                    nil
                ),
                nil
            )
    end.

%% The 8-byte aligned stack slot offsets overlapping [off, off + w), in increasing order, or nil on invalid/overflow.
% -spec xcb_span(any(), any()) -> list().
xcb_span(Off, W) ->
    End = xcb_fx_add(Off, W),
    case ((End =:= nil orelse End =:= []) orelse (not al_truthy(fixnump(W))) orelse (W =< 0)) of
        true -> nil;
        false -> xcb_span_loop(al_wrap((Off - (Off band 7))), End, nil)
    end.

%% Aligned slot offsets from a below end (accumulated in reverse, returned in order), stopping before 61-bit wrap.
% -spec xcb_span_loop(integer(), integer(), list()) -> list().
xcb_span_loop(A, End, Acc) ->
    case (A >= End) of
        true -> lists:reverse(Acc);
        false ->
            Na = xcb_fx_add(A, 8),
            case (Na =:= nil orelse Na =:= []) of
                true -> lists:reverse(al_cons(A, Acc));
                false -> xcb_span_loop(Na, End, al_cons(A, Acc))
            end
    end.

%% Value of a w-byte stack load at frame offset off: an aligned load within one active slot narrows that slot; any
%% other access joins the taint of every overlapped slot (inactive or caller-frame slots read as top). An unaligned
%% 8-byte load is unattributed; any other keeps the overlapped slots' region sets (xct-span-rs), so a 16- or 32-byte
%% reload of a spilled pointer to secret data still reaches it once a lane moves back to a general register.
% -spec xcb_stack_load(any(), any(), any(), integer(), boolean()) -> any().
xcb_stack_load(St, Sp, Off, W, SignedP) ->
    Span = xcb_span(Off, W),
    case (Span =:= nil orelse Span =:= []) of
        true -> xcb_narrow(xct_top(), W, SignedP);
        false -> case (((Off band 7) =:= 0) andalso (W =< 8)) of
            true -> xcb_narrow(xcb_slot(St, Sp, Off), W, SignedP);
            false -> S = xav_list_any_p(fun(A) -> (not al_null(xct_s(xcb_slot(St, Sp, A)))) end, Span),
            Rs = xav_list_fold(fun(Acc, A_1) -> xct_rs_union(Acc, xct_mem_rs(xcb_slot(St, Sp, A_1))) end, nil, Span),
            case (W =:= 8) of
                true -> xct_mk(S, 0, 0, nil, nil, xct_unk_rs(), nil);
                false -> xcb_narrow(xct_mk(S, 0, 0, nil, nil, xct_span_rs(Rs, Off), nil), W, SignedP)
            end
        end
    end.

%% True when every region base may point into holds raw bytes/integers (strings, i64 vectors, string buffers).
% -spec xcb_raw_regions_p(xai_cfg_map(), any()) -> boolean().
xcb_raw_regions_p(C, Base) ->
    case (not al_null(xct_rs(Base))) of
        true ->
            xav_list_all_p(fun(Id) -> xct_meta_kind_p(al_at(xct_rg_get(C, Id), 3)) end, maps:keys(xct_rs(Base)));
        false -> nil
    end.

%% True when index register ix holds a value proven non-negative (by value or a dominating unsigned bounds check).
% -spec xcb_idx_nn_p(any(), integer()) -> boolean().
xcb_idx_nn_p(St, Ix) ->
    case (Ix >= 0) of
        true ->
            case xct_nn(xcb_reg(St, Ix)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    begin
                        Vn = xcb_vn(St, Ix),
                        ((not (Vn =:= nil orelse Vn =:= [])) andalso maps:is_key(("nn" ++ Vn), al_at(St, 3)))
                    end
            end;
        false -> nil
    end.

%% True when index register ix multiplied by byte scale sc provably stays non-negative without 64-bit signed wrap.
% -spec xcb_scaled_idx_nn_p(any(), integer(), integer()) -> boolean().
xcb_scaled_idx_nn_p(St, Ix, Sc) ->
    case (Ix >= 0) of
        true ->
            xct_scaled_idx_nn_p(xcb_reg(St, Ix), xcb_idx_nn_p(St, Ix), Sc);
        false -> nil
    end.

%% Store value v with width w bytes to [b + ix + disp] with unscaled index (scale 1): (values c st).
% -spec xcb_store(xai_cfg_map(), any(), any(), any(), any(), integer(), any(), integer()) -> any().
xcb_store(C, St, B, Ix, Disp, W, V, Idx) ->
    xcb_store_vn_sc(C, St, B, Ix, 1, Disp, W, V, nil, Idx).

%% Store value v with width w bytes to [b + ix*sc + disp] without a block-local VN: (values c st).
% -spec xcb_store_sc(xai_cfg_map(), any(), any(), any(), integer(), any(), integer(), any(), integer()) -> any().
xcb_store_sc(C, St, B, Ix, Sc, Disp, W, V, Idx) ->
    xcb_store_vn_sc(C, St, B, Ix, Sc, Disp, W, V, nil, Idx).

%% Store value v with width w bytes to [b + ix + disp] with unscaled index (scale 1) and optional VN: (values c st).
% -spec xcb_store_vn(xai_cfg_map(), any(), any(), any(), any(), integer(), any(), any(), integer()) -> any().
xcb_store_vn(C, St, B, Ix, Disp, W, V, Vn, Idx) ->
    xcb_store_vn_sc(C, St, B, Ix, 1, Disp, W, V, Vn, Idx).

%% Store value v with width w bytes to [b + ix*sc + disp], optionally recording block-local value number vn on an
%% aligned 8-byte private stack store of a pure public scalar: (values c st). Stack slots are tracked exactly; heap
%% stores join into every possibly aliased region, and unknown-offset TCB or unattributed stores widen every slot.
% -spec xcb_store_vn_sc(xai_cfg_map(), any(), any(), any(), integer(), any(), integer(), any(), any(), integer()) -> any().
xcb_store_vn_sc(C, St, B, Ix, Sc, Disp, W, V, Vn, Idx) ->
    Merr = xcb_mem_op_err(C, B, Ix, Disp),
    case (not (Merr =:= nil orelse Merr =:= [])) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": " ++ Merr)), xcb_drop_sv(St)};
        false ->
            C1 = xcb_addr_check(C, St, B, Ix, Idx),
            Base = xcb_reg(St, B),
            Ixv = case (Ix >= 0) of
                true -> xcb_reg(St, Ix);
                false -> nil
            end,
            So = xct_so(Base),
            case ((not (So =:= nil orelse So =:= [])) andalso (Ix < 0)) of
                true -> Off = xcb_fx_add(So, Disp),
                End = case (Off =:= nil orelse Off =:= []) of
                    true -> nil;
                    false -> xcb_fx_add(Off, W)
                end,
                Serr = case ((Off =:= nil orelse Off =:= []) orelse (End =:= nil orelse End =:= [])) of
                    true -> nil;
                    false -> xcb_alloca_spill_err(C1, Off, W)
                end,
                case ((Off =:= nil orelse Off =:= []) orelse (End =:= nil orelse End =:= [])) of
                    true -> {values, xct_viol(C1, (xcb_where(C, Idx) ++ ": stack store offset overflow (fail closed)")), xcb_drop_sv(St)};
                    false -> case (End > 0) of
                        true -> {values, xct_viol(C1, (xcb_where(C, Idx) ++ ": store into the caller frame (unmodeled, fail closed)")), xcb_drop_sv(St)};
                        false -> case (not (Serr =:= nil orelse Serr =:= [])) of
                            true -> {values, xct_viol(C1, (xcb_where(C, Idx) ++ ": " ++ Serr)), xcb_drop_sv(St)};
                            false -> {values, C1, xcb_stack_store_vn(St, xcb_cur_sp(C, St), Off, W, V, Vn)}
                        end
                    end
                end;
                false -> case ((not (So =:= nil orelse So =:= [])) orelse ((Ix >= 0) andalso (not al_null(xct_so(Ixv))))) of
                    true -> {values, xct_viol(C1, (xcb_where(C, Idx) ++ ": indexed stack store (unmodeled, fail closed)")), xcb_drop_sv(St)};
                    false -> TcP = case xca_tc_p(Base) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (Ix >= 0) of true -> xca_tc_p(Ixv); false -> nil end
                    end,
                    Tco = case (al_truthy(TcP) andalso (Ix < 0)) of
                        true -> xca_tc_off(Base, Disp);
                        false -> nil
                    end,
                    C1b = case al_truthy(TcP) of
                        true -> xcb_tc_store_check(C1, Tco, W, V, xcb_where(C, Idx));
                        false -> C1
                    end,
                    Ab = xcb_access_base(Base, Ixv),
                    Ids0 = xct_base_ids(Ab),
                    RawOrel = xct_objrel(Ab, Disp, (Ix >= 0), xcb_scaled_idx_nn_p(St, Ix, Sc)),
                    Orel = xct_orel_w(RawOrel, W),
                    {values, Oerr, Alw} = xcb_alloca_access_check(C1b, Ids0, Ab, Ix, Ixv, Sc, Disp, RawOrel, W),
                    C1c = case (Oerr =:= nil orelse Oerr =:= []) of
                        true -> C1b;
                        false -> xct_viol(C1b, (xcb_where(C, Idx) ++ ": " ++ Oerr))
                    end,
                    Unk0 = case Alw of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xav_list_any_p(fun(Id) -> (Id =:= "unk") end, Ids0)
                    end,
                    Tcu = case al_truthy(TcP) of
                        true ->
                            ((Tco =:= nil orelse Tco =:= []) andalso (not al_truthy(Unk0)));
                        false -> nil
                    end,
                    Ids1 = case al_truthy(Alw) of
                        true -> xcb_alloca_all_ids(C1c, Ids0);
                        false -> Ids0
                    end,
                    Ids = case (al_truthy(Tcu) orelse al_truthy(Alw)) of
                        true -> al_cons("unk", Ids1);
                        false -> Ids1
                    end,
                    Sorel = case al_truthy(Alw) of
                        true -> nil;
                        false -> Orel
                    end,
                    C2 = xct_heap_store(
                        C1c,
                        Ids,
                        Sorel,
                        case ((Ix < 0) andalso (not al_truthy(Alw))) of
                            true -> W;
                            false -> 0
                        end,
                        V,
                        xct_store_taint(C1c, V),
                        case (W =:= 8) of true -> xct_fx(V); false -> nil end
                    ),
                    C3 = case (not (Tco =:= nil orelse Tco =:= [])) of
                        true -> xcb_tc_gs_store(C2, Tco, W, V);
                        false -> C2
                    end,
                    St1 = case al_truthy(TcP) of
                        true -> xcb_tc_store_path(St, Tco, W, V);
                        false -> St
                    end,
                    case (al_truthy(Unk0) orelse al_truthy(Tcu)) of
                        true -> xcb_unk_store(C3, St1, V);
                        false -> {values, C3, St1}
                    end
                end
            end
    end.

%% A store through an unattributed pointer (which may be a stack pointer whose exact offset was lost) may alias
%% any stack slot or thread-context word: join its taint into every tracked slot of this frame, forget the
%% path-tracked thread-context words (xcb-drop-tc, "tcself" included), drop all block-local slot VNs, and record
%% sticky flags that every caller mirrors after each module call (xcb-after-call): "unkwr", "unkptr", and "unkst".
% -spec xcb_unk_store(xai_cfg_map(), any(), any()) -> any().
xcb_unk_store(C, St, V) ->
    S = xct_store_taint(C, V),
    Ptr = ((not al_null(xct_rs(V))) orelse (not al_null(xct_so(V)))),
    D = xct_mk(
        S,
        0,
        0,
        nil,
        nil,
        case al_truthy(Ptr) of
            true -> xct_unk_rs();
            false -> nil
        end,
        nil
    ),
    St2 = xcb_drop_sv(xcb_drop_tc(xcb_taint_slots(St, xcb_cur_sp(C, St), D))),
    {values, xcb_sticky(xcb_sticky(xcb_sticky(C, "unkwr", true), "unkptr", Ptr), "unkst", S), St2}.

%% Set sticky context flag k when p holds, bumping "sver" the first time so the rounds rerun with it set.
% -spec xcb_sticky(xai_cfg_map(), string(), any()) -> xai_cfg_map().
xcb_sticky(C, K, P) ->
    case (al_truthy(P) andalso (not al_truthy(maps:get(K, C, nil)))) of
        true -> al_put(al_put(C, K, true), "sver", al_wrap((al_map_get_or(C, "sver", 0) + 1)));
        false -> C
    end.

%% Join d into every tracked active stack slot of st.
xcb_taint_slots(St, Sp, D) ->
    xav_list_fold(
        fun(Acc, A) -> xcb_set_slot(Acc, Sp, A, xct_join(xcb_slot(Acc, Sp, A), D)) end,
        St,
        maps:keys(al_at(St, 2))
    ).

%% Store w bytes of v at frame offset off into every overlapped active slot without a block-local value number.
% -spec xcb_stack_store(any(), any(), any(), integer(), any()) -> any().
xcb_stack_store(St, Sp, Off, W, V) ->
    xcb_stack_store_vn(St, Sp, Off, W, V, nil).

%% Store w bytes of v at frame offset off into every overlapped active slot: an aligned 8-byte store replaces its slot
%% and records vn when pure/public, a wider full-slot store replaces with taint/regions, and a partial overwrite joins.
% -spec xcb_stack_store_vn(any(), any(), any(), integer(), any(), any()) -> any().
xcb_stack_store_vn(St, Sp, Off, W, V, Vn) ->
    End = xcb_fx_add(Off, W),
    Span = case (End =:= nil orelse End =:= []) of
        true -> nil;
        false -> xcb_span(Off, W)
    end,
    case ((End =:= nil orelse End =:= []) orelse (Span =:= nil orelse Span =:= [])) of
        true -> xcb_drop_sv(xcb_kill_below_sp(St, nil));
        false -> case ((W =:= 8) andalso ((Off band 7) =:= 0)) of
            true -> xcb_set_slot_vn(St, Sp, Off, V, Vn);
            false -> D = xct_mk(xct_s(V), 0, 0, nil, nil, xct_span_rs(xct_mem_rs(V), Off), nil),
            xav_list_fold(
                fun(Acc, A) -> A8 = xcb_fx_add(A, 8),
                    case ((not (A8 =:= nil orelse A8 =:= [])) andalso (A >= Off) andalso (A8 =< End)) of
                        true -> xcb_set_slot(Acc, Sp, A, D);
                        false -> xcb_set_slot(Acc, Sp, A, xct_join(xcb_slot(Acc, Sp, A), D))
                    end end,
                St,
                Span
            )
        end
    end.

%% Displacement operand of an indexed MIR form (optional trailing element).
% -spec xcb_idx_disp(list()) -> any().
xcb_idx_disp(Ins) ->
    case (xav_list_len(Ins) > 4) of
        true -> al_nth(4, Ins);
        false -> 0
    end.

%% Fresh dynamic value number for the value defined at instruction idx.
% -spec xcb_fresh(integer()) -> string().
xcb_fresh(Idx) ->
    ("v" ++ al_str(Idx)).

%% Exact stack offset of a stack pointer a plus immediate k (any sign or magnitude), which the 16-bit known-bits
%% domain alone cannot track; drops to unattributed on non-fixnum or 61-bit overflow, leaving non-stack values unchanged.
xcb_so_imm(R, A, K) ->
    So = xct_so(A),
    case (So =:= nil orelse So =:= []) of
        true -> R;
        false ->
            Nso = xcb_fx_add(So, K),
            case (Nso =:= nil orelse Nso =:= []) of
                true -> xct_with_rs(R, xct_rs_add_unk(xct_rs(A)), nil);
                false -> xct_with_rs(R, xct_rs(A), Nso)
            end
    end.

%% Register-register / register-immediate ALU op result and flags source: (values av src).
% -spec xcb_alu(integer(), any(), any()) -> any().
xcb_alu(Op, A, B) ->
    case (Op =:= 266) of
        true -> {values, xct_and(xct_addsub(A, B, nil), xct_const(4294967295)), nil};
        false -> case ((Op =:= 23) orelse (Op =:= 11)) of
            true -> R = xct_addsub(A, B, nil),
            {values, R, xcb_arith_src(R)};
            false -> case ((Op =:= 24) orelse (Op =:= 12)) of
                true -> R_1 = xct_addsub(A, B, true),
                {values, R_1, xcb_arith_src(R_1)};
                false -> case ((Op =:= 26) orelse (Op =:= 31)) of
                    true -> R_2 = xct_and(A, B),
                    {values, R_2, xcb_logic_src(R_2)};
                    false -> case ((Op =:= 25) orelse (Op =:= 32)) of
                        true -> R_3 = xct_or(A, B),
                        {values, R_3, xcb_logic_src(R_3)};
                        false -> case ((Op =:= 27) orelse (Op =:= 33)) of
                            true -> R_4 = xct_xor(A, B),
                            {values, R_4, xcb_logic_src(R_4)};
                            false -> {values, xct_mul(A, B), nil}
                        end
                    end
                end
            end
        end
    end.

%% ALU rr/ri forms (add/sub/and/or/xor/imul): dst op= src; zeroing idioms are public constants.
%% Enforces exact arity and x86-64 register/imm32 encodability and fails closed if add/sub rsp, reg overflows 61-bit stack coordinates.
% -spec xcb_step_alu(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_alu(C, St, Ins, Idx) ->
    Op = al_nth(0, Ins),
    Al = xav_list_len(Ins),
    D = al_nth(1, Ins),
    Ri = ((Op =:= 11) orelse
        (Op =:= 12) orelse
        (Op =:= 31) orelse
        (Op =:= 32) orelse
        (Op =:= 33) orelse
        (Op =:= 266)),
    S2 = al_nth(2, Ins),
    case (not (Al =:= 3)) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed ALU operand arity (fail closed)")), St, 3, nil};
        false -> case (not al_truthy(xav_reg_ok_p(D))) of
            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid destination register in ALU (fail closed)")), St, 3, nil};
            false -> case (al_truthy(Ri) andalso (not al_truthy(xav_i32_ok_p(S2)))) of
                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": ALU immediate out of x86-64 i32 range (fail closed)")), St, 3, nil};
                false -> case ((not al_truthy(Ri)) andalso (not al_truthy(xav_reg_ok_p(S2)))) of
                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid source register in ALU (fail closed)")), St, 3, nil};
                    false -> Same = ((not al_truthy(Ri)) andalso (D =:= S2)),
                    A = xcb_reg(St, D),
                    B = case al_truthy(Ri) of
                        true -> xct_const(S2);
                        false -> xcb_reg(St, S2)
                    end,
                    case (al_truthy(Same) andalso ((Op =:= 27) orelse (Op =:= 24))) of
                        true -> {values, C, xcb_set_flags(xcb_set_vn(St, D, xct_const(0), xcb_fresh(Idx)), nil, ["eq"]), 0, nil};
                        false ->
                            {values, R0, Src} = xcb_alu(Op, A, B),
                            K = case (Op =:= 11) of
                                true -> S2;
                                false -> case (Op =:= 12) of
                                    true -> xcb_fx_sub(0, S2);
                                    false -> nil
                                end
                            end,
                            R = case (K =:= nil orelse K =:= []) of
                                true -> R0;
                                false -> xcb_so_imm(xcb_imm_add(A, K), A, K)
                            end,
                            RspOvf = case (D =:= 4) of
                                true ->
                                    case al_null(xct_so(R)) of
                                        true ->
                                            case case ((Op =:= 23) orelse (Op =:= 24)) of
                                                true ->
                                                    case (not al_null(xct_so(A))) of true -> xct_known_p(B); false -> nil end;
                                                false -> nil
                                            end of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    case (Op =:= 23) of
                                                        true ->
                                                            case (not al_null(xct_so(B))) of true -> xct_known_p(A); false -> nil end;
                                                        false -> nil
                                                    end
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end,
                            Fs = case (Op =:= 37) of
                                true ->
                                    case al_at(xcb_flags(St), 0) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            case xct_s(A) of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> xct_s(B) end
                                    end;
                                false -> case xct_s(A) of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> xct_s(B) end
                            end,
                            St2 = xcb_set_flags(xcb_off_vn(xcb_set_vn(St, D, R, xcb_fresh(Idx)), xcb_vn(St, D), K, Idx), Fs, Src),
                            case al_truthy(RspOvf) of
                                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": rsp arithmetic offset overflow (fail closed)")), St, 3, nil};
                                false -> {values, C, St2, 0, nil}
                            end
                    end
                end
            end
        end
    end.

%% a + k for a constant k (subtracting -k when k is negative, so `xct-lb-sub` applies); guards non-fixnum and FX_MIN.
xcb_imm_add(A, K) ->
    case (not al_truthy(fixnump(K))) of
        true -> xct_addsub(A, xct_const(K), nil);
        false -> case (K < 0) of
            true -> Nk = xcb_fx_sub(0, K),
            case (Nk =:= nil orelse Nk =:= []) of
                true -> xct_addsub(A, xct_const(K), nil);
                false -> xct_addsub(A, xct_const(Nk), true)
            end;
            false -> xct_addsub(A, xct_const(K), nil)
        end
    end.

%% Record that the value number defined at instruction idx is src + k (block-local, for `xcb-sgn-refine`).
% -spec xcb_off_vn(any(), any(), any(), integer()) -> any().
xcb_off_vn(St, Src, K, Idx) ->
    case ((Src =:= nil orelse Src =:= []) orelse (K =:= nil orelse K =:= [])) of
        true -> St;
        false ->
            al_vec([
                al_at(St, 0),
                al_at(St, 1),
                al_at(St, 2),
                al_put(al_at(St, 3), ("o" ++ xcb_fresh(Idx)), al_cons(Src, K))
            ])
    end.

%% Refinement of an edge on which the value with number vn is non-negative (sign bit clear): every scalar register
%% or active pure-public slot holding it becomes non-negative, and when vn = x - k (k > 0) every non-negative fixnum
%% holding x gets lower bound k (x < 2^60, so x - k cannot wrap and x - k >= 0 means x >= k).
xcb_sgn_refine(St, Sp, Vn) ->
    O = maps:get(("o" ++ al_str(Vn)), al_at(St, 3), nil),
    St1 = xcb_vn_map(St, Sp, Vn, fun(V) -> xct_with_nn(V) end),
    case ((is_list(O) andalso O =/= []) andalso (al_cdr(O) < 0)) of
        true ->
            xcb_vn_map(
                St1,
                Sp,
                al_car(O),
                fun(V_1) -> case (al_truthy(xct_nn(V_1)) andalso
                        al_truthy(xct_fx(V_1)) andalso
                        (al_null(xct_lb(V_1)) orelse (xct_lb(V_1) < al_wrap((0 - al_cdr(O)))))) of
                        true -> al_put(V_1, 11, al_wrap((0 - al_cdr(O))));
                        false -> V_1
                    end end
            );
        false -> St1
    end.

%% Apply f to every scalar register and active block-local aligned pure-public-scalar stack slot holding value number vn.
xcb_vn_map(St, Sp, Vn, F) ->
    case (Vn =:= nil orelse Vn =:= []) of
        true -> St;
        false ->
            xav_list_fold(
                fun(Acc, K) -> case (is_number(K) andalso (maps:get(K, al_at(Acc, 3), nil) =:= Vn)) of
                        true -> V = xcb_reg(Acc, K),
                        case ((not al_null(xct_rs(V))) orelse (not al_null(xct_so(V)))) of
                            true -> Acc;
                            false -> xcb_set_vn(Acc, K, F(V), Vn)
                        end;
                        false -> case (is_list(K) andalso al_truthy(xav_str_starts_with_p(K, "sv"))) of
                            true -> E = maps:get(K, al_at(Acc, 3), nil),
                            case ((is_list(E) andalso E =/= []) andalso
                                (al_cdr(E) =:= Vn) andalso
                                is_number(al_car(E)) andalso
                                al_truthy(xcb_active_slot_p(Sp, al_car(E)))) of
                                true ->
                                    V_1 = xcb_slot(Acc, Sp, al_car(E)),
                                    case (al_truthy(xct_s(V_1)) orelse (not al_null(xct_rs(V_1))) orelse (not al_null(xct_so(V_1)))) of
                                        true -> Acc;
                                        false -> xcb_set_slot_vn(Acc, Sp, al_car(E), F(V_1), Vn)
                                    end;
                                false -> Acc
                            end;
                            false -> Acc
                        end
                    end end,
                St,
                maps:keys(al_at(St, 3))
            )
    end.

%% Constant shifts (shl/shr/sar ri) with the block-local (sar (shl x 3) 3) == x identity.
% -spec xcb_step_shift_k(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_shift_k(C, St, Ins, Idx) ->
    Op = al_nth(0, Ins),
    D = al_nth(1, Ins),
    K0 = al_nth(2, Ins),
    case ((not (xav_list_len(Ins) =:= 3)) orelse
        (not al_truthy(xav_reg_ok_p(D))) orelse
        (not al_truthy(fixnump(K0))) orelse
        (K0 < 0) orelse
        (K0 > 63)) of
        true ->
            {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid register or shift immediate out of 0..63 (fail closed)")
), St, 3, nil};
        false ->
            K = (K0 band 63),
            A = xcb_reg(St, D),
            Vn = xcb_vn(St, D),
            R = case (Op =:= 34) of
                true -> xct_shl_k(A, K);
                false -> case (Op =:= 35) of
                    true -> xct_shr_k(A, K, nil);
                    false -> xct_shr_k(A, K, true)
                end
            end,
            Orig = case ((Op =:= 36) andalso (K =:= 3) andalso (not (Vn =:= nil orelse Vn =:= []))) of
                true -> maps:get(("h" ++ al_str(Vn)), al_at(St, 3), nil);
                false -> nil
            end,
            Nvn = case (Orig =:= nil orelse Orig =:= []) of
                true -> xcb_fresh(Idx);
                false -> Orig
            end,
            St1 = xcb_set_vn(St, D, R, Nvn),
            St2 = case ((Op =:= 34) andalso
                (K =:= 3) andalso
                al_truthy(xct_fx(A)) andalso
                (not (Vn =:= nil orelse Vn =:= []))) of
                true -> xcb_set_sh3(St1, Nvn, Vn);
                false -> St1
            end,
            {values, C, case (K =:= 0) of
    true -> St2;
    false -> case (K > 1) of
        true -> xcb_set_flags(
            St2,
            case al_at(xcb_flags(St), 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xct_s(A)
            end,
            nil
        );
        false -> xcb_set_flags(St2, xct_s(A), xcb_arith_src(R))
    end
end, 0, nil}
    end.

%% Variable shifts by cl: a secret count is a sink; enforces exact arity and GPR 0..15.
% -spec xcb_step_shift_cl(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_shift_cl(C, St, Ins, Idx) ->
    case (not ((xav_list_len(Ins) =:= 2) andalso al_truthy(xav_reg_ok_p(al_nth(1, Ins))))) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid register in variable shift (fail closed)")), St, 3, nil};
        false ->
            D = al_nth(1, Ins),
            A = xcb_reg(St, D),
            Cnt = xcb_reg(St, 1),
            C1 = case al_truthy(xct_s(Cnt)) of
                true -> xct_viol(C, (xcb_where(C, Idx) ++ ": secret variable shift count in cl"));
                false -> C
            end,
            R0 = xct_data([A, Cnt]),
            R = case ((al_nth(0, Ins) =:= 67) andalso al_truthy(xct_fx(A))) of
                true -> al_put(R0, 4, true);
                false -> R0
            end,
            {values, C1, xcb_set_flags(
    xcb_set(St, D, R),
    case al_at(xcb_flags(St), 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xct_s(R)
    end,
    nil
), 0, nil}
    end.

%% cmp/test (rr and ri): flags only; enforces exact arity and x86-64 register/imm32 encodability.
% -spec xcb_step_cmp(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_cmp(C, St, Ins, Idx) ->
    Op = al_nth(0, Ins),
    Ri = ((Op =:= 10) orelse (Op =:= 13)),
    CmpP = ((Op =:= 10) orelse (Op =:= 22)),
    R1 = al_nth(1, Ins),
    S2 = al_nth(2, Ins),
    case (not (xav_list_len(Ins) =:= 3)) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed cmp/test operand arity (fail closed)")), St, 3, nil};
        false -> case (not al_truthy(xav_reg_ok_p(R1))) of
            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid register in cmp/test (fail closed)")), St, 3, nil};
            false -> case (al_truthy(Ri) andalso (not al_truthy(xav_i32_ok_p(S2)))) of
                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": cmp/test immediate out of x86-64 i32 range (fail closed)")), St, 3, nil};
                false -> case ((not al_truthy(Ri)) andalso (not al_truthy(xav_reg_ok_p(S2)))) of
                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid second register in cmp/test (fail closed)")), St, 3, nil};
                    false -> A = xcb_reg(St, R1),
                    B = case al_truthy(Ri) of
                        true -> xct_const(S2);
                        false -> xcb_reg(St, S2)
                    end,
                    Va0 = xcb_vn(St, R1),
                    Vb = case al_truthy(Ri) of
                        true -> nil;
                        false -> xcb_vn(St, S2)
                    end,
                    Same = (((not al_truthy(Ri)) andalso (R1 =:= S2)) orelse
                        ((not (Va0 =:= nil orelse Va0 =:= [])) andalso (Va0 =:= Vb))),
                    S = case xct_s(A) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xct_s(B) end,
                    Va = case (al_truthy(CmpP) andalso (Va0 =:= nil orelse Va0 =:= [])) of
                        true -> xcb_fresh(Idx);
                        false -> Va0
                    end,
                    St1 = case (al_truthy(CmpP) andalso (Va0 =:= nil orelse Va0 =:= [])) of
                        true -> xcb_set_vn(St, R1, A, Va);
                        false -> St
                    end,
                    case al_truthy(CmpP) of
                        true -> {values, C, xcb_set_flags_xk(St1, S, xcb_cmp_src(A, B, Same), al_cons(Va, xcb_bnd(B)), xcb_small_k(B)), 0, nil};
                        false -> case ((Op =:= 28) andalso (R1 =:= S2) andalso (not (Va0 =:= nil orelse Va0 =:= []))) of
                            true -> {values, C, xcb_set_flags_x(St, S, xcb_logic_src(A), al_cons(Va0, "sgn")), 0, nil};
                            false -> {values, C, xcb_set_flags(
    St,
    S,
    xcb_logic_src(
        case al_truthy(Same) of
            true -> A;
            false -> xct_and(A, B)
        end
    )
), 0, nil}
                        end
                    end
                end
            end
        end
    end.

%% Flag consumers that are constant time: adc/sbb (carry into dst), cmovcc (select), setcc (byte from flags). adc/sbb
%% and setcc keep their operands' region sets (xct-mem-rs); enforces exact arity, GPR 0..15 and canonical cc strings.
% -spec xcb_step_flag_use(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_flag_use(C, St, Ins, Idx) ->
    Op = al_nth(0, Ins),
    Al = xav_list_len(Ins),
    Fl = xcb_flags(St),
    Fs = al_at(Fl, 0),
    case ((Op =:= 29) orelse (Op =:= 30)) of
        true -> case (not ((Al =:= 3) andalso
            al_truthy(xav_reg_ok_p(al_nth(1, Ins))) andalso
            al_truthy(xav_reg_ok_p(al_nth(2, Ins))))) of
            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid register in adc/sbb (fail closed)")), St, 3, nil};
            false ->
                D = al_nth(1, Ins),
                Same = (D =:= al_nth(2, Ins)),
                S = case Fs of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case (not (al_truthy(Same) andalso (Op =:= 30))) of
                            true ->
                                case xct_s(xcb_reg(St, D)) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        xct_s(xcb_reg(St, al_nth(2, Ins)))
                                end;
                            false -> nil
                        end
                end,
                Rs = case (al_truthy(Same) andalso (Op =:= 30)) of
                    true -> nil;
                    false -> xct_rs_union(xct_mem_rs(xcb_reg(St, D)), xct_mem_rs(xcb_reg(St, al_nth(2, Ins))))
                end,
                {values, C, xcb_set_flags(xcb_set(St, D, xct_mk(S, 0, 0, nil, nil, Rs, nil)), S, nil), 0, nil}
        end;
        false -> case (Op =:= 76) of
            true -> case (not ((Al =:= 4) andalso
                al_truthy(xcb_cc_ok_p(al_nth(1, Ins))) andalso
                al_truthy(xav_reg_ok_p(al_nth(2, Ins))) andalso
                al_truthy(xav_reg_ok_p(al_nth(3, Ins))))) of
                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid condition code or register in cmovcc (fail closed)")), St, 3, nil};
                false ->
                    D_1 = al_nth(2, Ins),
                    Dec = xcb_decide(al_nth(1, Ins), al_at(Fl, 1)),
                    A = xcb_reg(St, D_1),
                    B = xcb_reg(St, al_nth(3, Ins)),
                    {values, C, case (Dec =:= 1) of
    true -> xcb_set(St, D_1, B);
    false -> case (Dec =:= 0) of
        true -> St;
        false -> J = xct_join(A, B),
        xcb_set(
            St,
            D_1,
            xct_with_s(J, case xct_s(J) of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> Fs end)
        )
    end
end, 0, nil}
            end;
            false -> case (not ((Al =:= 3) andalso
                al_truthy(xcb_cc_ok_p(al_nth(1, Ins))) andalso
                al_truthy(xav_reg_ok_p(al_nth(2, Ins))))) of
                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid condition code or register in setcc (fail closed)")), St, 3, nil};
                false -> D_2 = al_nth(2, Ins),
                Dec_1 = xcb_decide(al_nth(1, Ins), al_at(Fl, 1)),
                Old = xcb_reg(St, D_2),
                Bit = case (Dec_1 < 0) of
                    true -> xct_mk(Fs, 0, 0, nil, nil, nil, nil);
                    false -> xct_const(Dec_1)
                end,
                Vn = xcb_fresh(Idx),
                St1 = xcb_set_vn(
                    St,
                    D_2,
                    xct_mk(
                        case xct_s(Old) of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> xct_s(Bit) end,
                        (xct_kz(Old) band 65280),
                        (xct_ko(Old) band 65280),
                        nil,
                        nil,
                        xct_mem_rs(Old),
                        nil
                    ),
                    Vn
                ),
                {values, C, al_vec([
    al_at(St1, 0),
    al_at(St1, 1),
    al_at(St1, 2),
    al_put(al_at(St1, 3), ("lb" ++ al_str(D_2)), al_cons(Vn, Bit))
]), 0, nil}
            end
        end
    end.

%% mov/lea/movzx/movsx register forms. Enforces exact arity, GPR 0..15, immediate bounds and op 145 width 8/16/32.
%% A sign extension keeps its source's region set (xct-mem-rs), so a pointer reassembled from halves reaches its regions.
% -spec xcb_step_mov(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_mov(C, St, Ins, Idx) ->
    Op = al_nth(0, Ins),
    Al = xav_list_len(Ins),
    case (Op =:= 1) of
        true -> case (not ((Al =:= 3) andalso
            al_truthy(xav_reg_ok_p(al_nth(1, Ins))) andalso
            al_truthy(xav_reg_ok_p(al_nth(2, Ins))))) of
            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid register in mov (fail closed)")), St, 3, nil};
            false -> case ((al_nth(2, Ins) =:= 12) andalso al_truthy(xct_hp_reg_p(xcb_reg(St, 12)))) of
                true -> {values, C2, St2} = xcb_hp_copy(C, St, al_nth(1, Ins), 12, Idx),
                {values, C2, St2, 0, nil};
                false -> D = al_nth(1, Ins),
                S = al_nth(2, Ins),
                V = xcb_reg(St, S),
                Vn0 = xcb_vn(St, S),
                Mint = case (Vn0 =:= nil orelse Vn0 =:= []) of
                    true ->
                        case (not (D =:= S)) of
                            true ->
                                case (not (D =:= 4)) of
                                    true ->
                                        case (not (S =:= 4)) of
                                            true ->
                                                case (not al_truthy(xct_hp_reg_p(V))) of
                                                    true ->
                                                        case (not al_truthy(xct_s(V))) of true -> xct_scalar_p(V); false -> nil end;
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
                Vn = case al_truthy(Mint) of
                    true -> xcb_fresh(Idx);
                    false -> Vn0
                end,
                St0 = case al_truthy(Mint) of
                    true -> xcb_set_vn(St, S, V, Vn);
                    false -> St
                end,
                {values, C, xcb_set_vn(St0, D, V, Vn), 0, nil}
            end
        end;
        false -> case (Op =:= 4) of
            true -> case (not ((Al =:= 3) andalso
                al_truthy(xav_reg_ok_p(al_nth(1, Ins))) andalso
                is_number(al_nth(2, Ins)) andalso
                (not is_float(al_nth(2, Ins))))) of
                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid register or immediate in mov-imm (fail closed)")), St, 3, nil};
                false -> {values, C, xcb_set_vn(St, al_nth(1, Ins), xct_const(al_nth(2, Ins)), xcb_fresh(Idx)), 0, nil}
            end;
            false -> case (Op =:= 56) of
                true -> case (not ((Al =:= 3) andalso
                    al_truthy(xav_reg_ok_p(al_nth(1, Ins))) andalso
                    al_truthy(xav_reg_ok_p(al_nth(2, Ins))))) of
                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid register in mov32 (fail closed)")), St, 3, nil};
                    false -> {values, C, xcb_set(St, al_nth(1, Ins), xct_zext(xcb_reg(St, al_nth(2, Ins)), 32)), 0, nil}
                end;
                false -> case (Op =:= 163) of
                    true -> case (not ((Al =:= 3) andalso
                        al_truthy(xav_reg_ok_p(al_nth(1, Ins))) andalso
                        al_truthy(xav_reg_ok_p(al_nth(2, Ins))))) of
                        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid register in xor32 (fail closed)")), St, 3, nil};
                        false ->
                            {values, C, xcb_set_flags(
    xcb_set(
        St,
        al_nth(1, Ins),
        case (al_nth(1, Ins) =:= al_nth(2, Ins)) of
            true -> xct_const(0);
            false -> xct_zext(xct_xor(xcb_reg(St, al_nth(1, Ins)), xcb_reg(St, al_nth(2, Ins))), 32)
        end
    ),
    case (not (al_nth(1, Ins) =:= al_nth(2, Ins))) of
        true ->
            case xct_s(xcb_reg(St, al_nth(1, Ins))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xct_s(xcb_reg(St, al_nth(2, Ins)))
            end;
        false -> nil
    end,
    nil
), 0, nil}
                    end;
                    false -> case (Op =:= 14) of
                        true -> D_1 = al_nth(1, Ins),
                        B = al_nth(2, Ins),
                        Disp = al_nth(3, Ins),
                        case ((not (Al =:= 4)) orelse
                            (not al_truthy(xav_reg_ok_p(D_1))) orelse
                            (not al_truthy(xav_reg_ok_p(B)))) of
                            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid register in lea (fail closed)")), St, 3, nil};
                            false -> case (not al_truthy(xav_i32_ok_p(Disp))) of
                                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": lea displacement out of x86-64 i32 range (fail closed)")), St, 3, nil};
                                false -> A = xcb_reg(St, B),
                                {values, C2_1, Alv} = case (D_1 =:= 4) of
                                    true -> {values, C, nil};
                                    false -> xcb_try_alloca_mat(C, A, Disp)
                                end,
                                case (not (Alv =:= nil orelse Alv =:= [])) of
                                    true -> {values, C2_1, xcb_set_vn(St, D_1, Alv, xcb_fresh(Idx)), 0, nil};
                                    false ->
                                        R = xcb_so_imm(xcb_imm_add(A, Disp), A, Disp),
                                        case ((D_1 =:= 4) andalso (not al_null(xct_so(A))) andalso al_null(xct_so(R))) of
                                            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": rsp lea offset overflow (fail closed)")), St, 3, nil};
                                            false -> {values, C, xcb_off_vn(xcb_set_vn(St, D_1, R, xcb_fresh(Idx)), xcb_vn(St, B), Disp, Idx), 0, nil}
                                        end
                                end
                            end
                        end;
                        false -> case (Op =:= 148) of
                            true -> D_2 = al_nth(1, Ins),
                            B_1 = al_nth(2, Ins),
                            Ix = al_nth(3, Ins),
                            Sc = al_nth(4, Ins),
                            Disp_1 = al_nth(5, Ins),
                            case ((not (Al =:= 6)) orelse
                                (not al_truthy(xav_reg_ok_p(D_2))) orelse
                                (not al_truthy(xav_reg_ok_p(B_1))) orelse
                                (not al_truthy(xav_reg_ok_p(Ix)))) of
                                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid register in indexed lea (fail closed)")), St, 3, nil};
                                false -> case (Ix =:= 4) of
                                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": rsp cannot be an x86-64 SIB index in lea (fail closed)")), St, 3, nil};
                                    false -> case (not (al_truthy(fixnump(Sc)) andalso (Sc >= 0) andalso (Sc =< 3))) of
                                        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid SIB scale in indexed lea (fail closed)")), St, 3, nil};
                                        false -> case (not al_truthy(xav_i32_ok_p(Disp_1))) of
                                            true -> {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": indexed lea displacement out of x86-64 i32 range (fail closed)")
), St, 3, nil};
                                            false -> Bv = xcb_reg(St, B_1),
                                            Ixr0 = xcb_reg(St, Ix),
                                            Ixr = case (al_truthy(xcb_idx_nn_p(St, Ix)) andalso al_truthy(xct_scalar_p(Ixr0))) of
                                                true -> xct_with_nn(Ixr0);
                                                false -> Ixr0
                                            end,
                                            Ixv = xct_shl_k(Ixr, Sc),
                                            Dv = xct_const(Disp_1),
                                            S1 = xct_addsub(Bv, Ixv, nil),
                                            Sum = xct_addsub(S1, Dv, nil),
                                            RspOvf = case (D_2 =:= 4) of
                                                true ->
                                                    case al_null(xct_so(Sum)) of
                                                        true ->
                                                            case al_truthy(xct_known_p(Dv)) of
                                                                true ->
                                                                    case case (not al_null(xct_so(Bv))) of true -> xct_known_p(Ixv); false -> nil end of
                                                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                        _ ->
                                                                            case (not al_null(xct_so(Ixv))) of true -> xct_known_p(Bv); false -> nil end
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end,
                                            case al_truthy(RspOvf) of
                                                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": rsp lea offset overflow (fail closed)")), St, 3, nil};
                                                false -> {values, C, xcb_set(St, D_2, xct_with_rs(Sum, xct_rs_union(xct_rs(Bv), xct_rs(Sum)), xct_so(Sum))), 0, nil}
                                            end
                                        end
                                    end
                                end
                            end;
                            false -> case (Op =:= 141) of
                                true -> case (not ((Al =:= 2) andalso al_truthy(xav_reg_ok_p(al_nth(1, Ins))))) of
                                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid register in movzx8 (fail closed)")), St, 3, nil};
                                    false -> {values, C, xcb_set(St, al_nth(1, Ins), xcb_movzx8(St, al_nth(1, Ins))), 0, nil}
                                end;
                                false -> case (Op =:= 145) of
                                    true -> W = al_nth(1, Ins),
                                    case (not ((Al =:= 4) andalso
                                        al_truthy(fixnump(W)) andalso
                                        ((W =:= 8) orelse (W =:= 16) orelse (W =:= 32)) andalso
                                        al_truthy(xav_reg_ok_p(al_nth(2, Ins))) andalso
                                        al_truthy(xav_reg_ok_p(al_nth(3, Ins))))) of
                                        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid width or register in movsx (fail closed)")), St, 3, nil};
                                        false ->
                                            A_1 = xcb_reg(St, al_nth(3, Ins)),
                                            {values, C, xcb_set(St, al_nth(2, Ins), xct_mk(xct_s(A_1), 0, 0, nil, (W =< 32), xct_mem_rs(A_1), nil)), 0, nil}
                                    end;
                                    false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": unmodeled mov MIR opcode " ++ al_str(Op) ++ " (fail closed)")), St, 3, nil}
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Copy of the pinned heap pointer hp into register d (x86-64 r12, AArch64 x27): (values c st). A copy of a fresh hp
%% starts a field-tracked bump object (xct-hp-copy) and leaves hp stale, recording hp's value number under "hpc" for
%% the bump that moves hp past the object (xcb-hp-fresh-norm); a copy of a stale hp is a plain untracked pointer into
%% "hp", since a second copy of one value would otherwise become a second object over the same words. The copy's own
%% value number is never recorded: anything derived from it lies in its own region, so it is never an hp value.
% -spec xcb_hp_copy(xai_cfg_map(), any(), integer(), integer(), integer()) -> any().
xcb_hp_copy(C, St, D, Hp, Idx) ->
    V = xcb_reg(St, Hp),
    Vn = xcb_vn(St, Hp),
    case (not al_truthy(xct_hp_fresh_p(V))) of
        true -> {values, C, xcb_set_vn(St, D, xct_with_po(V, nil), Vn)};
        false ->
            {values, C2, Av} = xct_hp_copy(C, Idx),
            St1 = xcb_set_vn(xcb_set_vn(St, D, Av, xcb_fresh(Idx)), Hp, xct_with_po(V, nil), Vn),
            {values, C2, al_vec([al_at(St1, 0), al_at(St1, 1), al_at(St1, 2), al_put(al_at(St1, 3), "hpc", Vn)])}
    end.

%% Freshness of the pinned heap pointer after step `ins` at idx from st0 to st (nil when control left): a new hp value
%% h + k (k > 0, an "o" value-number record) of the copied value "hpc" or of the previous fresh value is fresh again
%% and retires "hpc", as every earlier object lies below it; any other new hp value is stale, so no later copy of it is
%% field-tracked. A direct call keeps the callee's exit value, whose own steps were judged the same way; an hp value
%% left without a value number (a call clears the block-local map) gets "c<idx>", so a later bump is still recognized.
% -spec xcb_hp_fresh_norm(xai_cfg_map(), any(), any(), any(), integer()) -> any().
xcb_hp_fresh_norm(C, St0, St, Ins, Idx) ->
    A64P = (maps:get("arch", C, nil) =:= "a64"),
    Hp = case al_truthy(A64P) of
        true -> 27;
        false -> 12
    end,
    V0 = maps:get(Hp, al_at(St0, 0), nil),
    V = case (St =:= nil orelse St =:= []) of
        true -> nil;
        false -> maps:get(Hp, al_at(St, 0), nil)
    end,
    case ((V =:= nil orelse V =:= []) orelse (not al_truthy(xct_hp_reg_p(V)))) of
        true -> St;
        false -> case al_truthy(case al_truthy(A64P) of
            true -> (al_car(Ins) =:= bl);
            false -> (al_car(Ins) =:= 9)
        end) of
            true -> St2 = xcb_set_vn(St, Hp, V, ("c" ++ al_str(Idx))),
            al_vec([al_at(St2, 0), al_at(St2, 1), al_at(St2, 2), maps:remove("hpc", al_at(St2, 3))]);
            false -> case (V =:= V0) of
                true -> case al_null(xcb_vn(St, Hp)) of
                    true -> xcb_set_vn(St, Hp, V, ("c" ++ al_str(Idx)));
                    false -> St
                end;
                false -> Vn = xcb_vn(St, Hp),
                O = case (Vn =:= nil orelse Vn =:= []) of
                    true -> nil;
                    false -> maps:get(("o" ++ al_str(Vn)), al_at(St, 3), nil)
                end,
                Src = case ((is_list(O) andalso O =/= []) andalso (al_cdr(O) > 0)) of
                    true -> al_car(O);
                    false -> nil
                end,
                Fresh = case (not (Src =:= nil orelse Src =:= [])) of
                    true ->
                        case (Src =:= maps:get("hpc", al_at(St, 3), nil)) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case (not (V0 =:= nil orelse V0 =:= [])) of
                                    true ->
                                        case al_truthy(xct_hp_fresh_p(V0)) of true -> (Src =:= xcb_vn(St0, Hp)); false -> nil end;
                                    false -> nil
                                end
                        end;
                    false -> nil
                end,
                St2_1 = xcb_set_vn(
                    St,
                    Hp,
                    xct_with_po(
                        V,
                        case al_truthy(Fresh) of
                            true -> 0;
                            false -> nil
                        end
                    ),
                    case (Vn =:= nil orelse Vn =:= []) of
                        true -> ("c" ++ al_str(Idx));
                        false -> Vn
                    end
                ),
                case al_truthy(Fresh) of
                    true -> al_vec([al_at(St2_1, 0), al_at(St2_1, 1), al_at(St2_1, 2), maps:remove("hpc", al_at(St2_1, 3))]);
                    false -> St2_1
                end
            end
        end
    end.

%% movzx r32, r8 of register d: when the low byte is still the setcc result recorded for d's current value number,
%% the result is exactly that 0/1 bit (the stale upper bits and their taint are discarded), else a zero extension.
% -spec xcb_movzx8(any(), integer()) -> any().
xcb_movzx8(St, D) ->
    E = maps:get(("lb" ++ al_str(D)), al_at(St, 3), nil),
    case ((is_list(E) andalso E =/= []) andalso
        (not al_null(xcb_vn(St, D))) andalso
        (al_car(E) =:= xcb_vn(St, D))) of
        true -> xct_zext(al_cdr(E), 1);
        false -> xct_zext(xcb_reg(St, D), 8)
    end.

%% Unary and multiply/divide forms: neg, not, mul, imul, div, idiv, div-r32, cqo, popcnt/bsf/bsr, ror32, bswap32, imul-rri.
%% neg and not keep their operand's region set; enforces exact arity and GPR 0..15 fail closed.
% -spec xcb_step_unary(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_unary(C, St, Ins, Idx) ->
    Op = al_nth(0, Ins),
    Al = xav_list_len(Ins),
    case (Op =:= 52) of
        true -> case (not (Al =:= 1)) of
            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed cqo arity (fail closed)")), St, 3, nil};
            false -> {values, C, xcb_set(St, 2, xct_mk(xct_s(xcb_reg(St, 0)), 0, 0, nil, true, nil, nil)), 0, nil}
        end;
        false -> case ((Op =:= 61) orelse
            (Op =:= 62) orelse
            (Op =:= 63) orelse
            (Op =:= 64) orelse
            (Op =:= 65) orelse
            (Op =:= 66) orelse
            (Op =:= 238)) of
            true -> case (not ((Al =:= 2) andalso al_truthy(xav_reg_ok_p(al_nth(1, Ins))))) of
                true -> {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid register in unary/mul/div op " ++ al_str(Op) ++ " (fail closed)")
), St, 3, nil};
                false -> case (Op =:= 62) of
                    true -> {values, C, xcb_set(St, al_nth(1, Ins), xct_not(xcb_reg(St, al_nth(1, Ins)))), 0, nil};
                    false -> case (Op =:= 61) of
                        true -> A = xcb_reg(St, al_nth(1, Ins)),
                        {values, C, xcb_set_flags(
    xcb_set(
        St,
        al_nth(1, Ins),
        xct_mk(xct_s(A), xct_lomask(xct_tz(A, 0)), 0, nil, nil, xct_mem_rs(A), nil)
    ),
    xct_s(A),
    nil
), 0, nil};
                        false -> case ((Op =:= 63) orelse (Op =:= 64)) of
                            true -> A_1 = xcb_reg(St, 0),
                            B = xcb_reg(St, al_nth(1, Ins)),
                            Lo = xct_mul(A_1, B),
                            Hi = xct_data([A_1, B]),
                            {values, C, xcb_set_flags(
    xcb_set(xcb_set(St, 0, Lo), 2, Hi),
    case al_at(xcb_flags(St), 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xct_s(Hi)
    end,
    nil
), 0, nil};
                            false -> Avs = [xcb_reg(St, 0), xcb_reg(St, 2), xcb_reg(St, al_nth(1, Ins))],
                            R0 = xct_data(Avs),
                            R = case (Op =:= 238) of
                                true -> xct_zext(R0, 32);
                                false -> R0
                            end,
                            Nm = case (Op =:= 65) of
                                true -> "div";
                                false -> case (Op =:= 66) of
                                    true -> "idiv";
                                    false -> "div-r32"
                                end
                            end,
                            C1 = case al_truthy(xct_s(R)) of
                                true -> xct_viol(C, (xcb_where(C, Idx) ++ ": secret operand to variable-latency " ++ Nm));
                                false -> C
                            end,
                            {values, C1, xcb_set_flags(
    xcb_set(xcb_set(St, 0, R), 2, R),
    case al_at(xcb_flags(St), 0) of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            xct_s(R)
    end,
    nil
), 0, nil}
                        end
                    end
                end
            end;
            false -> case (Op =:= 77) of
                true -> D = al_nth(1, Ins),
                S = al_nth(2, Ins),
                Imm = al_nth(3, Ins),
                case ((not (Al =:= 4)) orelse
                    (not al_truthy(xav_reg_ok_p(D))) orelse
                    (not al_truthy(xav_reg_ok_p(S))) orelse
                    (not al_truthy(xav_i32_ok_p(Imm)))) of
                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": imul-rri operand out of x86-64 i32 range (fail closed)")), St, 3, nil};
                    false ->
                        A_2 = xcb_reg(St, S),
                        NoOvf = case al_truthy(xct_fx(A_2)) of true -> ((Imm >= 0) andalso (Imm =< 8)); false -> nil end,
                        Res = case (Imm =:= 8) of
                            true -> xct_shl_k(A_2, 3);
                            false -> xct_mul(A_2, xct_const(Imm))
                        end,
                        {values, C, xcb_set_flags(
    xcb_set(St, D, Res),
    case al_at(xcb_flags(St), 0) of
        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
        _ ->
            xct_s(A_2)
    end,
    case al_truthy(NoOvf) of
        true -> ["no-ovf"];
        false -> case (not al_truthy(xct_s(A_2))) of
            true -> ["pub-o"];
            false -> nil
        end
    end
), 0, nil}
                end;
                false -> case ((Op =:= 69) orelse (Op =:= 78) orelse (Op =:= 189) orelse (Op =:= 139)) of
                    true -> case (not ((Al =:= 3) andalso
                        al_truthy(xav_reg_ok_p(al_nth(1, Ins))) andalso
                        al_truthy(xav_reg_ok_p(al_nth(2, Ins))))) of
                        true ->
                            {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid register in bit-scan/popcnt op " ++ al_str(Op) ++ " (fail closed)")
), St, 3, nil};
                        false ->
                            A_3 = xcb_reg(St, al_nth(2, Ins)),
                            case (Op =:= 69) of
                                true ->
                                    {values, C, xcb_set_flags(
    xcb_set(St, al_nth(1, Ins), xct_mk(xct_s(A_3), 65408, 0, true, true, nil, nil)),
    xct_s(A_3),
    nil
), 0, nil};
                                false ->
                                    Old = xcb_reg(St, al_nth(1, Ins)),
                                    R_1 = case (xct_ko(A_3) =:= 0) of
                                        true -> xct_join(Old, xct_mk(xct_s(A_3), 65408, 0, true, true, nil, nil));
                                        false -> xct_mk(xct_s(A_3), 65408, 0, true, true, nil, nil)
                                    end,
                                    {values, C, xcb_set_flags(
    xcb_set(
        St,
        al_nth(1, Ins),
        xct_with_s(
            R_1,
            case xct_s(R_1) of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> xct_s(A_3) end
        )
    ),
    case al_at(xcb_flags(St), 0) of
        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
        _ ->
            xct_s(A_3)
    end,
    nil
), 0, nil}
                            end
                    end;
                    false -> xcb_step_rot(C, St, Ins, Idx)
                end
            end
        end
    end.

%% ror r32, imm (137) changes only CF/OF (nothing when the count is 0), bswap32 (138) and bswap64 (207) change no flags;
%% only 32-bit zero-extending forms (137/138) are guaranteed to stay in signed 61-bit fixnum range (fx = t). The result
%% keeps the operand's region set (xct-mem-rs): two bswap64 are the pointer again.
% -spec xcb_step_rot(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_rot(C, St, Ins, Idx) ->
    Op = al_nth(0, Ins),
    Al = xav_list_len(Ins),
    D = al_nth(1, Ins),
    Bsw = ((Op =:= 138) orelse (Op =:= 207)),
    Cnt = case al_truthy(Bsw) of
        true -> 0;
        false -> al_nth(2, Ins)
    end,
    case ((not (Al =:= case al_truthy(Bsw) of
            true -> 2;
            false -> 3
        end)) orelse
        (not al_truthy(xav_reg_ok_p(D))) orelse
        (not al_truthy(fixnump(Cnt))) orelse
        (Cnt < 0) orelse
        (Cnt > 31)) of
        true ->
            {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid register or rotate immediate out of 0..31 (fail closed)")
), St, 3, nil};
        false ->
            A = xcb_reg(St, D),
            St1 = xcb_set(St, D, xct_mk(xct_s(A), 0, 0, nil, (not (Op =:= 207)), xct_mem_rs(A), nil)),
            case (al_truthy(Bsw) orelse ((Cnt band 31) =:= 0)) of
                true -> {values, C, St1, 0, nil};
                false -> {values, C, xcb_set_flags(
    St1,
    case al_at(xcb_flags(St), 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xct_s(A)
    end,
    nil
), 0, nil}
            end
    end.

%% Memory load/store forms (64/32/16/8-bit, indexed, XMM/YMM) and push/pop; enforces exact arity and GPR/XMM separation.
% -spec xcb_step_mem(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_mem(C, St, Ins, Idx) ->
    Op = al_nth(0, Ins),
    Al = xav_list_len(Ins),
    case ((Op =:= 2) orelse
        (Op =:= 38) orelse
        (Op =:= 135) orelse
        (Op =:= 143) orelse
        (Op =:= 245) orelse
        (Op =:= 261)) of
        true -> case (not (Al =:= 4)) of
            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed GPR load arity (fail closed)")), St, 3, nil};
            false ->
                W = case (Op =:= 2) of
                    true -> 8;
                    false -> case (Op =:= 38) of
                        true -> 1;
                        false -> case ((Op =:= 135) orelse (Op =:= 261)) of
                            true -> 4;
                            false -> 2
                        end
                    end
                end,
                xcb_ld_gpr(
                    C,
                    St,
                    Idx,
                    al_nth(1, Ins),
                    al_nth(2, Ins),
                    -1,
                    al_nth(3, Ins),
                    W,
                    ((Op =:= 143) orelse (Op =:= 261))
                )
        end;
        false -> case ((Op =:= 40) orelse
            (Op =:= 246) orelse
            (Op =:= 42) orelse
            (Op =:= 247) orelse
            (Op =:= 44) orelse
            (Op =:= 187) orelse
            (Op =:= 120)) of
            true -> case (not ((Al =:= 4) orelse (Al =:= 5))) of
                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed indexed GPR load arity (fail closed)")), St, 3, nil};
                false ->
                    Sc = case ((Op =:= 42) orelse (Op =:= 120)) of
                        true -> 4;
                        false -> case (Op =:= 44) of
                            true -> 8;
                            false -> 1
                        end
                    end,
                    W_1 = case (Op =:= 40) of
                        true -> 1;
                        false -> case (Op =:= 246) of
                            true -> 2;
                            false -> case ((Op =:= 44) orelse (Op =:= 187)) of
                                true -> 8;
                                false -> 4
                            end
                        end
                    end,
                    xcb_ld_gpr_sc(
                        C,
                        St,
                        Idx,
                        al_nth(1, Ins),
                        al_nth(2, Ins),
                        al_nth(3, Ins),
                        Sc,
                        xcb_idx_disp(Ins),
                        W_1,
                        (Op =:= 120)
                    )
            end;
            false -> case ((Op =:= 196) orelse (Op =:= 197)) of
                true -> Sc_1 = al_nth(5, Ins),
                case (not (Al =:= 6)) of
                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed SSE SIB load arity (fail closed)")), St, 3, nil};
                    false -> case (not (al_truthy(fixnump(Sc_1)) andalso (Sc_1 >= 0) andalso (Sc_1 =< 3))) of
                        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid SIB scale in SSE load (fail closed)")), St, 3, nil};
                        false -> xcb_ld_xmm_sc(
                            C,
                            St,
                            Idx,
                            al_nth(1, Ins),
                            al_nth(2, Ins),
                            al_nth(3, Ins),
                            al_wrap((1 bsl (Sc_1 band 63))),
                            al_nth(4, Ins),
                            case (Op =:= 196) of
                                true -> 8;
                                false -> 4
                            end,
                            nil,
                            nil
                        )
                    end
                end;
                false -> case (Op =:= 210) of
                    true -> Sc_2 = al_nth(5, Ins),
                    Kd = al_nth(6, Ins),
                    case (not (Al =:= 7)) of
                        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed vector SIB load arity (fail closed)")), St, 3, nil};
                        false -> case (not (al_truthy(fixnump(Sc_2)) andalso
                            (Sc_2 >= 0) andalso
                            (Sc_2 =< 3) andalso
                            al_truthy(fixnump(Kd)) andalso
                            (Kd >= 0) andalso
                            (Kd =< 3))) of
                            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid SIB scale or kind in vector load (fail closed)")), St, 3, nil};
                            false -> xcb_ld_xmm_sc(
                                C,
                                St,
                                Idx,
                                al_nth(1, Ins),
                                al_nth(2, Ins),
                                al_nth(3, Ins),
                                al_wrap((1 bsl (Sc_2 band 63))),
                                al_nth(4, Ins),
                                xav_vsib_width(Ins),
                                nil,
                                (Kd >= 2)
                            )
                        end
                    end;
                    false -> case (Op =:= 211) of
                        true -> Sc_3 = al_nth(5, Ins),
                        Kd_1 = al_nth(6, Ins),
                        case (not ((Al =:= 7) andalso
                            al_truthy(fixnump(Sc_3)) andalso
                            (Sc_3 >= 0) andalso
                            (Sc_3 =< 3) andalso
                            al_truthy(fixnump(Kd_1)) andalso
                            (Kd_1 >= 0) andalso
                            (Kd_1 =< 3))) of
                            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid SIB scale or kind in vector store (fail closed)")), xcb_drop_sv(St), 3, nil};
                            false ->
                                xcb_st_xmm_sc(
                                    C,
                                    St,
                                    Idx,
                                    al_nth(1, Ins),
                                    al_nth(2, Ins),
                                    al_wrap((1 bsl (Sc_3 band 63))),
                                    al_nth(4, Ins),
                                    xav_vsib_width(Ins),
                                    al_nth(3, Ins)
                                )
                        end;
                        false -> case al_truthy(xcb_xmm_load_w(Op)) of
                            true -> xcb_ld_x(C, St, Ins, Idx);
                            false -> case (Op =:= 3) of
                                true -> case (not (Al =:= 4)) of
                                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed GPR store arity (fail closed)")), xcb_drop_sv(St), 3, nil};
                                    false -> xcb_st_reg(C, St, Idx, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins))
                                end;
                                false -> case ((Op =:= 39) orelse (Op =:= 136) orelse (Op =:= 144)) of
                                    true -> case (not (Al =:= 4)) of
                                        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed GPR store arity (fail closed)")), xcb_drop_sv(St), 3, nil};
                                        false ->
                                            xcb_st_gpr(
                                                C,
                                                St,
                                                Idx,
                                                al_nth(1, Ins),
                                                -1,
                                                al_nth(2, Ins),
                                                case (Op =:= 39) of
                                                    true -> 1;
                                                    false -> case (Op =:= 136) of
                                                        true -> 4;
                                                        false -> 2
                                                    end
                                                end,
                                                al_nth(3, Ins)
                                            )
                                    end;
                                    false -> case (Op =:= 142) of
                                        true -> case ((not (Al =:= 4)) orelse (not al_truthy(xav_i32_ok_p(al_nth(3, Ins))))) of
                                            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": mov-mi64 immediate out of x86-64 i32 range (fail closed)")), St, 3, nil};
                                            false -> xcb_st(C, St, Idx, al_nth(1, Ins), -1, al_nth(2, Ins), 8, xct_const(al_nth(3, Ins)))
                                        end;
                                        false -> case ((Op =:= 41) orelse (Op =:= 43) orelse (Op =:= 248) orelse (Op =:= 45) orelse (Op =:= 188)) of
                                            true -> case (not ((Al =:= 4) orelse (Al =:= 5))) of
                                                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed indexed GPR store arity (fail closed)")), xcb_drop_sv(St), 3, nil};
                                                false ->
                                                    Sc_4 = case (Op =:= 43) of
                                                        true -> 4;
                                                        false -> case (Op =:= 45) of
                                                            true -> 8;
                                                            false -> 1
                                                        end
                                                    end,
                                                    W_2 = case (Op =:= 41) of
                                                        true -> 1;
                                                        false -> case ((Op =:= 43) orelse (Op =:= 248)) of
                                                            true -> 4;
                                                            false -> 8
                                                        end
                                                    end,
                                                    xcb_st_gpr_sc(
                                                        C,
                                                        St,
                                                        Idx,
                                                        al_nth(1, Ins),
                                                        al_nth(2, Ins),
                                                        Sc_4,
                                                        xcb_idx_disp(Ins),
                                                        W_2,
                                                        al_nth(3, Ins)
                                                    )
                                            end;
                                            false -> case al_truthy(xcb_xmm_store_w(Op)) of
                                                true -> case (not (Al =:= 4)) of
                                                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed XMM/YMM store arity (fail closed)")), xcb_drop_sv(St), 3, nil};
                                                    false -> xcb_st_xmm(C, St, Idx, al_nth(1, Ins), -1, al_nth(2, Ins), xcb_xmm_store_w(Op), al_nth(3, Ins))
                                                end;
                                                false -> case (Op =:= 190) of
                                                    true -> xcb_step_rmw(C, St, Ins, Idx);
                                                    false -> xcb_step_stack(C, St, Ins, Idx)
                                                end
                                            end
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

%% `alu qword [base+idx+disp], src` (190): the loaded word combined with src by the ALU op (nth 5, only the
%% add/sub/or/and/xor arms 23..27 of xcb-alu, else fail closed) is stored back; the flags take both operands' taint.
% -spec xcb_step_rmw(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_rmw(C, St, Ins, Idx) ->
    case (not (xav_list_len(Ins) =:= 6)) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed read-modify-write arity (fail closed)")), St, 3, nil};
        false -> case (not (al_truthy(fixnump(al_nth(5, Ins))) andalso
            (al_nth(5, Ins) >= 23) andalso
            (al_nth(5, Ins) =< 27))) of
            true -> {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": read-modify-write ALU field outside add/sub/or/and/xor (fail closed)")
), St, 3, nil};
            false -> case (not al_truthy(xav_reg_ok_p(al_nth(3, Ins)))) of
                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid source register in read-modify-write (fail closed)")), St, 3, nil};
                false -> {values, C2, Av} = xcb_load(C, St, al_nth(1, Ins), al_nth(2, Ins), al_nth(4, Ins), 8, nil, Idx),
                B = xcb_reg(St, al_nth(3, Ins)),
                {values, R, Src} = xcb_alu(al_nth(5, Ins), Av, B),
                {values, C3, St3} = xcb_store(C2, St, al_nth(1, Ins), al_nth(2, Ins), al_nth(4, Ins), 8, R, Idx),
                {values, C3, xcb_set_flags(
    St3,
    case xct_s(Av) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xct_s(B) end,
    Src
), 0, nil}
            end
        end
    end.

%% Byte width of an XMM/YMM load opcode, or nil when op is not one.
% -spec xcb_xmm_load_w(integer()) -> any().
xcb_xmm_load_w(Op) ->
    case ((Op =:= 81) orelse (Op =:= 97) orelse (Op =:= 134) orelse (Op =:= 171)) of
        true -> 16;
        false -> case ((Op =:= 106) orelse (Op =:= 121) orelse (Op =:= 127)) of
            true -> 32;
            false -> case ((Op =:= 114) orelse (Op =:= 126)) of
                true -> 4;
                false -> case ((Op =:= 95) orelse (Op =:= 111)) of
                    true -> 8;
                    false -> nil
                end
            end
        end
    end.

%% True when XMM/YMM load opcode op is a VEX 256-bit load (writes full ymm; legacy non-VEX SSE loads preserve ymm[255:128]).
% -spec xcb_xmm_load_vex256_p(integer()) -> boolean().
xcb_xmm_load_vex256_p(Op) ->
    ((Op =:= 106) orelse
        (Op =:= 111) orelse
        (Op =:= 121) orelse
        (Op =:= 126) orelse
        (Op =:= 127) orelse
        (Op =:= 134) orelse
        (Op =:= 171)).

%% Byte width of an XMM/YMM store opcode, or nil when op is not one.
% -spec xcb_xmm_store_w(integer()) -> any().
xcb_xmm_store_w(Op) ->
    case (Op =:= 96) of
        true -> 8;
        false -> case (Op =:= 115) of
            true -> 4;
            false -> case ((Op =:= 98) orelse (Op =:= 151)) of
                true -> 16;
                false -> case ((Op =:= 107) orelse (Op =:= 122) orelse (Op =:= 128)) of
                    true -> 32;
                    false -> nil
                end
            end
        end
    end.

%% XMM/YMM load (dst xmm, base, disp) with its true width; vcvtps2pd from memory is a floating-point sink.
%% Legacy non-VEX SSE loads (81, 95, 97, 114) preserve ymm[255:128]; VEX 256-bit loads overwrite both lanes.
% -spec xcb_ld_x(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_ld_x(C, St, Ins, Idx) ->
    Op = al_nth(0, Ins),
    case (not (xav_list_len(Ins) =:= 4)) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed XMM/YMM load arity (fail closed)")), St, 3, nil};
        false ->
            {values, C2, St2, Ctl, Tgt} = xcb_ld_xmm_sc(
                C,
                St,
                Idx,
                al_nth(1, Ins),
                al_nth(2, Ins),
                -1,
                1,
                al_nth(3, Ins),
                xcb_xmm_load_w(Op),
                nil,
                xcb_xmm_load_vex256_p(Op)
            ),
            case ((Op =:= 134) andalso
                (not (Ctl =:= 3)) andalso
                al_truthy(xct_s(xcb_reg(St2, al_wrap((16 + al_nth(1, Ins))))))) of
                true -> {values, xct_viol(C2, (xcb_where(C, Idx) ++ ": secret operand to floating-point MIR opcode 134")), St2, Ctl, Tgt};
                false -> {values, C2, St2, Ctl, Tgt}
            end
    end.

%% GPR load helper (scale 1): writes the loaded value into GPR dst (0..15).
% -spec xcb_ld_gpr(xai_cfg_map(), any(), integer(), any(), any(), any(), any(), integer(), boolean()) -> any().
xcb_ld_gpr(C, St, Idx, Dst, B, Ix, Disp, W, SignedP) ->
    xcb_ld_gpr_sc(C, St, Idx, Dst, B, Ix, 1, Disp, W, SignedP).

%% Bind `vn` (or an existing block-local VN) for an aligned 8-byte active stack-slot load into GPR `dst`, so
%% subsequent `cmp dst, bound; jcc` refines BOTH `dst` and the spilled slot while keeping pair-load VNs distinct.
% -spec xcb_bind_stack_ld_vn(xai_cfg_map(), any(), any(), any(), any(), any(), integer(), any(), string()) -> any().
xcb_bind_stack_ld_vn(C, St, Dst, B, Ix, Disp, W, Av, Vn) ->
    So = case ((W =:= 8) andalso (Ix < 0)) of
        true -> xct_so(xcb_reg(St, B));
        false -> nil
    end,
    Off = case (So =:= nil orelse So =:= []) of
        true -> nil;
        false -> xcb_fx_add(So, Disp)
    end,
    Sp = case (Off =:= nil orelse Off =:= []) of
        true -> nil;
        false -> xcb_cur_sp(C, St)
    end,
    case ((not (Off =:= nil orelse Off =:= [])) andalso
        ((Off band 7) =:= 0) andalso
        al_truthy(xcb_active_slot_p(Sp, Off)) andalso
        (not al_truthy(xct_s(Av))) andalso
        al_null(xct_rs(Av)) andalso
        al_null(xct_so(Av))) of
        true ->
            Ex = maps:get(("sv" ++ al_str(Off)), al_at(St, 3), nil),
            case ((is_list(Ex) andalso Ex =/= []) andalso (not al_null(al_cdr(Ex)))) of
                true -> xcb_set_vn(St, Dst, Av, al_cdr(Ex));
                false -> xcb_set_vn(xcb_set_slot_vn(St, Sp, Off, Av, Vn), Dst, Av, Vn)
            end;
        false -> xcb_set_vn(St, Dst, Av, Vn)
    end.

%% Scaled GPR load helper: writes the loaded value from [b + ix*sc + disp] into GPR dst (0..15).
%% Marks jump-table target provenance when loading an 8-byte in-range entry with disp 0 from an audited xjtbl base.
% -spec xcb_ld_gpr_sc(xai_cfg_map(), any(), integer(), any(), any(), any(), integer(), any(), integer(), boolean()) -> any().
xcb_ld_gpr_sc(C, St, Idx, Dst, B, Ix, Sc, Disp, W, SignedP) ->
    case (not al_truthy(xav_reg_ok_p(Dst))) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid destination GPR register in load (fail closed)")), St, 3, nil};
        false ->
            Jtlbl = case ((Sc =:= 8) andalso
                (W =:= 8) andalso
                (not al_truthy(SignedP)) andalso
                (Ix >= 0) andalso
                (Disp =:= 0) andalso
                al_truthy(xav_reg_ok_p(B)) andalso
                al_truthy(xav_reg_ok_p(Ix))) of
                true -> xcb_jtbl_load_lbl(C, St, B, Ix);
                false -> nil
            end,
            {values, C2, Av} = xcb_load_sc(C, St, B, Ix, Sc, Disp, W, SignedP, Idx),
            St1 = xcb_bind_stack_ld_vn(C2, St, Dst, B, Ix, Disp, W, Av, xcb_fresh(Idx)),
            {values, C2, case (Jtlbl =:= nil orelse Jtlbl =:= []) of
    true -> St1;
    false -> xcb_mark_jtt(St1, Dst, Jtlbl)
end, 0, nil}
    end.

%% Scaled XMM/YMM load helper: writes into regs[16+xdst] (xdst in 0..15); updates yh[xdst] on VEX.256 or preserves it on legacy SSE.
% -spec xcb_ld_xmm_sc(xai_cfg_map(), any(), integer(), any(), any(), any(), integer(), any(), integer(), boolean(), boolean()) -> any().
xcb_ld_xmm_sc(C, St, Idx, Xdst, B, Ix, Sc, Disp, W, SignedP, Vex256P) ->
    case (not al_truthy(xav_reg_ok_p(Xdst))) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid destination XMM register in load (fail closed)")), St, 3, nil};
        false ->
            {values, C2, Av} = xcb_load_sc(C, St, B, Ix, Sc, Disp, W, SignedP, Idx),
            St1 = xcb_set_vn(St, al_wrap((16 + Xdst)), Av, xcb_fresh(Idx)),
            {values, C2, case al_truthy(Vex256P) of
    true -> xcb_set_yh(St1, Xdst, Av);
    false -> St1
end, 0, nil}
    end.

%% Store helper (scale 1).
% -spec xcb_st(xai_cfg_map(), any(), integer(), any(), any(), any(), integer(), any()) -> any().
xcb_st(C, St, Idx, B, Ix, Disp, W, V) ->
    xcb_st_sc(C, St, Idx, B, Ix, 1, Disp, W, V).

%% Scaled store helper writing v to [b + ix*sc + disp].
% -spec xcb_st_sc(xai_cfg_map(), any(), integer(), any(), any(), integer(), any(), integer(), any()) -> any().
xcb_st_sc(C, St, Idx, B, Ix, Sc, Disp, W, V) ->
    {values, C2, St2} = xcb_store_sc(C, St, B, Ix, Sc, Disp, W, V, Idx),
    {values, C2, St2, 0, nil}.

%% GPR store helper (scale 1) validating the source register index before reading it.
% -spec xcb_st_gpr(xai_cfg_map(), any(), integer(), any(), any(), any(), integer(), any()) -> any().
xcb_st_gpr(C, St, Idx, B, Ix, Disp, W, Src) ->
    xcb_st_gpr_sc(C, St, Idx, B, Ix, 1, Disp, W, Src).

%% Scaled GPR store helper validating the source register index before reading it.
% -spec xcb_st_gpr_sc(xai_cfg_map(), any(), integer(), any(), any(), integer(), any(), integer(), any()) -> any().
xcb_st_gpr_sc(C, St, Idx, B, Ix, Sc, Disp, W, Src) ->
    case (not al_truthy(xav_reg_ok_p(Src))) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid source register in store (fail closed)")), xcb_drop_sv(St), 3, nil};
        false -> xcb_st_sc(C, St, Idx, B, Ix, Sc, Disp, W, xcb_reg(St, Src))
    end.

%% XMM/YMM store helper (scale 1) validating the source vector register index before reading it.
% -spec xcb_st_xmm(xai_cfg_map(), any(), integer(), any(), any(), any(), integer(), any()) -> any().
xcb_st_xmm(C, St, Idx, B, Ix, Disp, W, Xsrc) ->
    xcb_st_xmm_sc(C, St, Idx, B, Ix, 1, Disp, W, Xsrc).

%% Scaled XMM/YMM store helper validating the source vector register index; 32-byte stores read full ymm (low + upper 128).
% -spec xcb_st_xmm_sc(xai_cfg_map(), any(), integer(), any(), any(), integer(), any(), integer(), any()) -> any().
xcb_st_xmm_sc(C, St, Idx, B, Ix, Sc, Disp, W, Xsrc) ->
    case (not al_truthy(xav_reg_ok_p(Xsrc))) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid source XMM register in store (fail closed)")), xcb_drop_sv(St), 3, nil};
        false ->
            xcb_st_sc(
                C,
                St,
                Idx,
                B,
                Ix,
                Sc,
                Disp,
                W,
                case (W > 16) of
                    true -> xcb_ymm(St, Xsrc);
                    false -> xcb_reg(St, al_wrap((16 + Xsrc)))
                end
            )
    end.

%% Aligned 64-bit GPR store helper (`op 3`): forwards src's block-local value number (minting one if absent) only
%% when storing a pure public scalar to an active aligned private stack slot via a public base register.
% -spec xcb_st_reg(xai_cfg_map(), any(), integer(), any(), any(), any()) -> any().
xcb_st_reg(C, St, Idx, B, Disp, Src) ->
    case ((not al_truthy(xav_reg_ok_p(Src))) orelse
        (not al_truthy(xav_reg_ok_p(B))) orelse
        (not al_truthy(xav_i32_ok_p(Disp)))) of
        true ->
            {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid register or memory displacement out of x86-64 i32 range (fail closed)")
), xcb_drop_sv(St), 3, nil};
        false ->
            V = xcb_reg(St, Src),
            Bv = xcb_reg(St, B),
            So = xct_so(Bv),
            Sp = xcb_sp(St),
            Off = case (So =:= nil orelse So =:= []) of
                true -> nil;
                false -> xcb_fx_add(So, Disp)
            end,
            CanVn = case (not (Off =:= nil orelse Off =:= [])) of
                true ->
                    case (not al_truthy(xct_s(Bv))) of
                        true ->
                            case al_truthy(xcb_active_slot_p(Sp, Off)) of
                                true ->
                                    ((not al_truthy(xct_s(V))) andalso
                                        al_null(xct_rs(V)) andalso
                                        al_null(xct_so(V)) andalso
                                        (Src >= 0) andalso
                                        (Src < 16));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Vn0 = case al_truthy(CanVn) of
                true -> xcb_vn(St, Src);
                false -> nil
            end,
            Vn = case (al_truthy(CanVn) andalso (Vn0 =:= nil orelse Vn0 =:= [])) of
                true -> xcb_fresh(Idx);
                false -> Vn0
            end,
            St0 = case (al_truthy(CanVn) andalso (Vn0 =:= nil orelse Vn0 =:= [])) of
                true -> xcb_set_vn(St, Src, V, Vn);
                false -> St
            end,
            {values, C2, St2} = xcb_store_vn(C, St0, B, -1, Disp, 8, V, Vn, Idx),
            {values, C2, St2, 0, nil}
    end.

%% push/pop/push-imm (pushes validate caller-frame and 61-bit offset bounds; pops validate offset bounds and drop released slots).
% -spec xcb_step_stack(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_stack(C, St, Ins, Idx) ->
    Op = al_nth(0, Ins),
    Al = xav_list_len(Ins),
    Sp = xcb_sp(St),
    case (Sp =:= nil orelse Sp =:= []) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": untracked stack pointer (fail closed)")), St, 3, nil};
        false -> case ((Op =:= 18) orelse (Op =:= 20)) of
            true -> case (not (Al =:= 2)) of
                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed push arity (fail closed)")), St, 3, nil};
                false -> case ((Op =:= 18) andalso (not al_truthy(xav_reg_ok_p(al_nth(1, Ins))))) of
                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid register in push (fail closed)")), St, 3, nil};
                    false -> case ((Op =:= 20) andalso (not al_truthy(xav_i32_ok_p(al_nth(1, Ins))))) of
                        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": push immediate out of x86-64 i32 range (fail closed)")), St, 3, nil};
                        false -> Nsp = xcb_fx_sub(Sp, 8),
                        case (Nsp =:= nil orelse Nsp =:= []) of
                            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": push stack offset underflow (fail closed)")), St, 3, nil};
                            false ->
                                V = case (Op =:= 18) of
                                    true -> xcb_reg(St, al_nth(1, Ins));
                                    false -> xct_const(al_nth(1, Ins))
                                end,
                                St1 = xcb_set_sp(St, Nsp),
                                Serr = xcb_alloca_spill_err(C, Nsp, 8),
                                case (Sp > 0) of
                                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": store into the caller frame (unmodeled, fail closed)")), xcb_drop_sv(St1), 0, nil};
                                    false -> case (not (Serr =:= nil orelse Serr =:= [])) of
                                        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": " ++ Serr)), xcb_drop_sv(St1), 0, nil};
                                        false -> {values, C, xcb_stack_store(St1, Nsp, Nsp, 8, V), 0, nil}
                                    end
                                end
                        end
                    end
                end
            end;
            false -> case (Op =:= 19) of
                true -> R = al_nth(1, Ins),
                case ((not (Al =:= 2)) orelse (not al_truthy(xav_reg_ok_p(R)))) of
                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid register in pop (fail closed)")), St, 3, nil};
                    false -> case (R =:= 4) of
                        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": pop rsp (unmodeled, fail closed)")), St, 3, nil};
                        false -> Nsp_1 = xcb_fx_add(Sp, 8),
                        case (Nsp_1 =:= nil orelse Nsp_1 =:= []) of
                            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": pop stack offset overflow (fail closed)")), St, 3, nil};
                            false ->
                                V_1 = xcb_slot(St, Sp, Sp),
                                Serr_1 = xcb_alloca_spill_err(C, Sp, 8),
                                case (not (Serr_1 =:= nil orelse Serr_1 =:= [])) of
                                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": " ++ Serr_1)), xcb_kill_below_sp(xcb_set(xcb_set_sp(St, Nsp_1), R, xct_top()), Nsp_1), 0, nil};
                                    false -> {values, C, xcb_kill_below_sp(xcb_set(xcb_set_sp(St, Nsp_1), R, V_1), Nsp_1), 0, nil}
                                end
                        end
                    end
                end;
                false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": unmodeled MIR opcode " ++ al_str(Op) ++ " (fail closed)")), St, 3, nil}
            end
        end
    end.

%% Pseudo-register key under which a path tracks the last value it stored into thread-context word off: the
%% multi-value count and marker (216, 224) and the GC-scanned value slots (multi-value roots, extra arguments), or nil.
%% The key travels with the register map into callees (which read their extra arguments through it) and back with
%% their exit state (multi-value results), is rebased like any frame address, joins to top when paths disagree on
%% whether they wrote it, and is dropped at every runtime helper call.
% -spec xcb_tc_key(integer()) -> any().
xcb_tc_key(Off) ->
    case ((Off =:= 216) orelse (Off =:= 224) orelse al_truthy(xct_tc_val_slot_p(Off))) of
        true -> ("tc" ++ al_str(Off));
        false -> nil
    end.

%% Record a w=8 store of v to thread-context word off in the path-tracked pseudo registers.
% -spec xcb_tc_path_store(any(), integer(), any()) -> any().
xcb_tc_path_store(St, Off, V) ->
    K = xcb_tc_key(Off),
    case (K =:= nil orelse K =:= []) of
        true -> St;
        false -> al_vec([al_put(al_at(St, 0), K, V), al_at(St, 1), al_at(St, 2), al_at(St, 3)])
    end.

%% Join a w-byte store of v at exact thread-context byte offset off into the flow-insensitive "gs" map. An aligned
%% 8-byte store joins v into its slot; any other store rewrites a slot only in part or with another lane's bytes, so
%% it joins just v's taint and region set (xct-span-rs) into every overlapped slot, never bits a reload would misread.
% -spec xcb_tc_gs_store(xai_cfg_map(), integer(), integer(), any()) -> xai_cfg_map().
xcb_tc_gs_store(C, Off, W, V) ->
    D = case (((Off band 7) =:= 0) andalso (W =:= 8)) of
        true -> V;
        false -> xct_mk(xct_s(V), 0, 0, nil, nil, xct_span_rs(xct_mem_rs(V), Off), nil)
    end,
    xav_list_fold(
        fun(Acc, S) -> al_put(Acc, "gs", al_put(maps:get("gs", Acc, nil), S, xct_join(maps:get(S, maps:get("gs", Acc, nil), nil), D))) end,
        C,
        xcb_span(Off, W)
    ).

%% True when a w-byte thread-context store at byte offset off overlaps the self-pointer word [0, 8), from which x86-64
%% code (`mov r, gs:[0]`) and the runtime read the TCB address back; no compiled code writes it.
% -spec xct_tc_self_overlap_p(integer(), integer()) -> boolean().
xct_tc_self_overlap_p(Off, W) ->
    ((Off < 8) andalso (al_wrap((Off + W)) > 0)).

%% TCB sink check of a w-byte store of v at exact thread-context offset tco (nil when unknown, which xcb-store also
%% treats as an unattributed store): no store may leave the 128 KiB block or overlap the self-pointer word; a stack
%% address may only be the 8-byte multi-value marker at word 224 (the one frame address compiled code stores in the
%% TCB: anywhere else a reload, or the runtime, would dereference it unseen); and a value that is secret or reaches
%% secret data (xct-reach-taint) is a sink unless it is an exact 8-byte value-slot write of a tagged fixnum or of a
%% public value, whose taint the slot keeps for every reader.
% -spec xcb_tc_store_check(xai_cfg_map(), any(), integer(), any(), string()) -> xai_cfg_map().
xcb_tc_store_check(C, Tco, W, V, Where) ->
    C0 = case ((not (Tco =:= nil orelse Tco =:= [])) andalso (not al_truthy(xct_tc_in_block_p(Tco, W)))) of
        true -> xct_viol(C, (Where ++ ": store outside the 128 KiB thread-context block (fail closed)"));
        false -> C
    end,
    C1 = case ((not (Tco =:= nil orelse Tco =:= [])) andalso al_truthy(xct_tc_self_overlap_p(Tco, W))) of
        true -> xct_viol(C0, (Where ++ ": store overlapping the TCB self-pointer word [0, 8) (fail closed)"));
        false -> C0
    end,
    C2 = case ((not al_null(xct_so(V))) andalso (not ((Tco =:= 224) andalso (W =:= 8)))) of
        true ->
            xct_viol(
                C1,
                (Where ++ ": stack address stored into the thread control block outside the multi-value marker word 224")
            );
        false -> C1
    end,
    FixOk = case (not (Tco =:= nil orelse Tco =:= [])) of
        true ->
            case (W =:= 8) of
                true ->
                    case xct_tc_fix_slot_p(Tco, V) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(xct_tc_val_slot_p(Tco)) of true -> (not al_truthy(xct_s(V))); false -> nil end
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case (al_truthy(xct_reach_taint(C2, V)) andalso (not al_truthy(FixOk))) of
        true -> xct_viol(C2, (Where ++ ": secret store into the thread control block"));
        false -> C2
    end.

%% Path-tracked thread-context words after a w-byte store of v through a TCB pointer at exact offset tco (nil when
%% unknown): an aligned 8-byte store records v, any other store forgets every tracked word (a partial store joins only
%% into the flow-insensitive map), and a store that may overlap the self-pointer word (an unknown offset may) also
%% forgets "tcself", so a later `mov r, gs:[0]` fails closed.
% -spec xcb_tc_store_path(any(), any(), integer(), any()) -> any().
xcb_tc_store_path(St, Tco, W, V) ->
    case ((Tco =:= nil orelse Tco =:= []) orelse al_truthy(xct_tc_self_overlap_p(Tco, W))) of
        true -> xcb_drop_tc(St);
        false -> case (((Tco band 7) =:= 0) andalso (W =:= 8)) of
            true -> xcb_tc_path_store(St, Tco, V);
            false -> xcb_drop_tc_words(St)
        end
    end.

%% Load thread-context word off: the path-tracked value when this path (or a caller or callee on it) stored it and
%% the paths agree that it did, else the flow-insensitive "gs" map (xct-tc-load), which joins every store anywhere
%% (including stores later in execution order, on sibling paths, before a runtime helper call or in another frame),
%% so every word read from it, tracked or not, is widened (xct-tc-widen).
% -spec xcb_tc_path_load(xai_cfg_map(), any(), integer(), string()) -> any().
xcb_tc_path_load(C, St, Off, Where) ->
    K = xcb_tc_key(Off),
    V = case (K =:= nil orelse K =:= []) of
        true -> nil;
        false -> maps:get(K, al_at(St, 0), nil)
    end,
    case ((not (V =:= nil orelse V =:= [])) andalso (not al_truthy(xct_top_like_p(V)))) of
        true -> {values, C, V};
        false ->
            {values, C1, Gv} = xct_tc_load(C, Off, Where),
            {values, C1, xct_tc_widen(Gv)}
    end.

%% Flow-insensitive fallback value of a thread-context word: only v's taint and its region set as its bytes carry it
%% (xct-mem-rs: a frame address stored in another frame is never rebased, so it becomes unattributed). The word may
%% still hold whatever it held before any store the map joins, so every known bit (a value slot's fixnum tag too), the
%% range flag, non-negativity and object position is dropped, and no reload of it can prune a reachable branch.
xct_tc_widen(V) ->
    xct_mk(xct_s(V), 0, 0, nil, nil, xct_mem_rs(V), nil).

%% Seed the entry function's extra-argument words into the entry state's path-tracked pseudo registers as well, so
%% its prologue reloads them exactly (the "gs" fallback is widened).
% -spec xcb_seed_tc_args(any(), list(), integer(), integer()) -> any().
xcb_seed_tc_args(St, Avs, I, Nreg) ->
    case (Avs =:= nil orelse Avs =:= []) of
        true -> St;
        false -> case (I < Nreg) of
            true -> xcb_seed_tc_args(St, al_cdr(Avs), al_wrap((I + 1)), Nreg);
            false -> xcb_seed_tc_args(
                xcb_tc_path_store(St, al_wrap((512 + al_wrap((8 * al_wrap((I - Nreg)))))), al_car(Avs)),
                al_cdr(Avs),
                al_wrap((I + 1)),
                Nreg
            )
        end
    end.

%% True when v carries no more information than fail-closed top (what a join with a path lacking the key yields).
% -spec xct_top_like_p(any()) -> boolean().
xct_top_like_p(V) ->
    case al_truthy(xct_s(V)) of
        true ->
            ((xct_kz(V) =:= 0) andalso
                (xct_ko(V) =:= 0) andalso
                (not al_null(xct_rs(V))) andalso
                maps:is_key("unk", xct_rs(V)));
        false -> nil
    end.

%% Forget every path-tracked thread-context word, and the self-pointer flag "tcself" with them: the store that calls it
%% (through an unattributed pointer or a TCB pointer of unknown offset) may rewrite any of them, gs:[0] included.
xcb_drop_tc(St) ->
    al_vec([
        xav_list_fold(
            fun(Acc, K) -> case (is_list(K) andalso al_truthy(xav_str_starts_with_p(K, "tc"))) of
                    true -> maps:remove(K, Acc);
                    false -> Acc
                end end,
            al_at(St, 0),
            maps:keys(al_at(St, 0))
        ),
        al_at(St, 1),
        al_at(St, 2),
        al_at(St, 3)
    ]).

%% Forget every path-tracked thread-context word but "tcself": a runtime helper (or a TCB store at a known offset
%% outside [0, 8)) may rewrite any word except the self-pointer word gs:[0].
xcb_drop_tc_words(St) ->
    Sv = maps:get("tcself", al_at(St, 0), nil),
    St2 = xcb_drop_tc(St),
    case (Sv =:= nil orelse Sv =:= []) of
        true -> St2;
        false -> al_vec([al_put(al_at(St2, 0), "tcself", Sv), al_at(St2, 1), al_at(St2, 2), al_at(St2, 3)])
    end.

%% GS (thread control block) and RIP-relative global accesses. Every `mov r, gs:[off]` (the self-pointer word
%% gs:[0] included) is a TCB load at exact offset off (xcb-tc-load-w); enforces x86-64 reg/i32/label encodability.
% -spec xcb_step_global(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_global(C, St, Ins, Idx) ->
    Op = al_nth(0, Ins),
    Al = xav_list_len(Ins),
    case (Op =:= 70) of
        true -> case ((not (Al =:= 3)) orelse
            (not al_truthy(xav_reg_ok_p(al_nth(1, Ins)))) orelse
            (not al_truthy(xav_i32_ok_p(al_nth(2, Ins))))) of
            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": gs load operand out of x86-64 i32 range (fail closed)")), St, 3, nil};
            false ->
                {values, C1, V} = xcb_tc_load_w(C, St, al_nth(2, Ins), 8, nil, xcb_where(C, Idx)),
                {values, C1, xcb_set_vn(St, al_nth(1, Ins), V, xcb_fresh(Idx)), 0, nil}
        end;
        false -> case ((Op =:= 71) orelse (Op =:= 150)) of
            true -> Off = al_nth(1, Ins),
            S2 = al_nth(2, Ins),
            case ((not (Al =:= 3)) orelse
                (not al_truthy(xav_i32_ok_p(Off))) orelse
                al_truthy(case (Op =:= 71) of
                    true -> (not al_truthy(xav_reg_ok_p(S2)));
                    false -> (not al_truthy(xav_i32_ok_p(S2)))
                end)) of
                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": gs store operand out of x86-64 i32 range (fail closed)")), St, 3, nil};
                false ->
                    V_1 = case (Op =:= 71) of
                        true -> xcb_reg(St, S2);
                        false -> xct_const(S2)
                    end,
                    {values, xcb_tc_gs_store(xcb_tc_store_check(C, Off, 8, V_1, xcb_where(C, Idx)), Off, 8, V_1), xcb_tc_store_path(St, Off, 8, V_1), 0, nil}
            end;
            false -> case ((Op =:= 15) orelse (Op =:= 16) orelse (Op =:= 180)) of
                true -> case (not ((Al =:= 3) andalso
                    al_truthy(xav_reg_ok_p(al_nth(1, Ins))) andalso
                    al_truthy(xav_lbl_operand_ok_p(al_nth(2, Ins))))) of
                    true -> {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid x86-64 global operand in op " ++ al_str(Op) ++ " (fail closed)")
), St, 3, nil};
                    false -> case (Op =:= 15) of
                        true -> R = al_nth(1, Ins),
                        Lbl = al_nth(2, Ins),
                        St1 = xcb_set_vn(St, R, xct_ptr_av(("g:" ++ al_str(Lbl)), "obj"), xcb_fresh(Idx)),
                        {values, C, case al_truthy(xcb_fn_has_jtbl_p(C, Lbl)) of
    true -> xcb_mark_jtb(St1, R, Lbl);
    false -> St1
end, 0, nil};
                        false -> case (Op =:= 16) of
                            true -> {values, C, xcb_set_vn(St, al_nth(1, Ins), xct_cell_load_av(C, al_nth(2, Ins)), xcb_fresh(Idx)), 0, nil};
                            false -> {values, S, Fx} = xct_rg_read_loop(C, [("g:" ++ al_str(al_nth(2, Ins)))], nil, nil, true),
                            {values, C, xcb_set_vn(
    St,
    al_wrap((al_nth(1, Ins) + 16)),
    xct_mk(S, 0, 0, nil, Fx, xct_unk_rs(), nil),
    xcb_fresh(Idx)
), 0, nil}
                        end
                    end
                end;
                false -> case (not ((Al =:= 3) andalso
                    al_truthy(xav_lbl_operand_ok_p(al_nth(1, Ins))) andalso
                    al_truthy(xav_reg_ok_p(al_nth(2, Ins))))) of
                    true -> {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": invalid x86-64 global operand in op " ++ al_str(Op) ++ " (fail closed)")
), St, 3, nil};
                    false -> {values, xct_rg_write_loop(
    C,
    [("g:" ++ al_str(al_nth(1, Ins)))],
    nil,
    xct_store_taint(C, xcb_reg(St, al_nth(2, Ins))),
    nil
), St, 0, nil}
                end
            end
        end
    end.

%% Validate exact arity, 0..15 register bounds, and immediate ranges for every x86-64 SIMD register opcode.
% -spec xcb_simd_op_err(integer(), list()) -> string() | nil.
xcb_simd_op_err(Op, Ins) ->
    Al = xav_list_len(Ins),
    R1 = al_nth(1, Ins),
    R2 = al_nth(2, Ins),
    R3 = al_nth(3, Ins),
    Ok = case al_truthy(xav_reg_ok_p(R1)) of
        true ->
            case (Op =:= 220) of
                true -> case (Al =:= 3) of
                    true ->
                        case al_truthy(fixnump(R2)) of true -> ((R2 >= 0) andalso (R2 =< 255)); false -> nil end;
                    false -> nil
                end;
                false -> case (Op =:= 226) of
                    true -> case (Al =:= 4) of
                        true ->
                            case al_truthy(xav_reg_ok_p(R2)) of
                                true ->
                                    case al_truthy(fixnump(R3)) of true -> (R3 =:= 0); false -> nil end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (Op =:= 258) of
                        true -> case (Al =:= 4) of
                            true ->
                                case al_truthy(xav_reg_ok_p(R2)) of
                                    true ->
                                        case al_truthy(fixnump(R3)) of true -> ((R3 =:= 0) orelse (R3 =:= 1)); false -> nil end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case (Op =:= 257) of
                            true -> case (Al =:= 5) of
                                true ->
                                    case al_truthy(xav_reg_ok_p(R2)) of
                                        true ->
                                            case al_truthy(xav_reg_ok_p(R3)) of
                                                true ->
                                                    case al_truthy(fixnump(al_nth(4, Ins))) of
                                                        true ->
                                                            ((al_nth(4, Ins) =:= 0) orelse (al_nth(4, Ins) =:= 1));
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> case ((Op =:= 112) orelse
                                (Op =:= 155) orelse
                                (Op =:= 157) orelse
                                (Op =:= 221) orelse
                                (Op =:= 223) orelse
                                (Op =:= 239) orelse
                                (Op =:= 253) orelse
                                (Op =:= 254) orelse
                                (Op =:= 255) orelse
                                (Op =:= 262) orelse
                                (Op =:= 265)) of
                                true -> case (Al =:= 4) of
                                    true ->
                                        case al_truthy(xav_reg_ok_p(R2)) of
                                            true ->
                                                case al_truthy(fixnump(R3)) of true -> ((R3 >= 0) andalso (R3 =< 255)); false -> nil end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                                false -> case ((Op =:= 110) orelse (Op =:= 125)) of
                                    true -> case ((Al =:= 4) orelse ((Al =:= 5) andalso (al_nth(4, Ins) =:= 0))) of
                                        true ->
                                            case al_truthy(xav_reg_ok_p(R2)) of true -> xav_reg_ok_p(R3); false -> nil end;
                                        false -> nil
                                    end;
                                    false -> case (al_truthy(xcb_fma_p(Op)) orelse al_truthy(xcb_simd_three_p(Op))) of
                                        true -> case (Al =:= 4) of
                                            true ->
                                                case al_truthy(xav_reg_ok_p(R2)) of true -> xav_reg_ok_p(R3); false -> nil end;
                                            false -> nil
                                        end;
                                        false -> case (Al =:= 3) of true -> xav_reg_ok_p(R2); false -> nil end
                                    end
                                end
                            end
                        end
                    end
                end
            end;
        false -> nil
    end,
    case al_truthy(Ok) of
        true -> nil;
        false -> ("invalid x86-64 SIMD operand in op " ++ al_str(Op) ++ " (fail closed)")
    end.

%% True when SIMD register opcode ins is a 128-bit VEX write (clears ymm[255:128] to zero).
% -spec xcb_simd_vex128_p(integer(), list()) -> boolean().
xcb_simd_vex128_p(Op, Ins) ->
    ((Op =:= 112) orelse
        (Op =:= 161) orelse
        (Op =:= 162) orelse
        (Op =:= 215) orelse
        (Op =:= 216) orelse
        (Op =:= 225) orelse
        (Op =:= 226) orelse
        (Op =:= 258) orelse
        (Op =:= 259) orelse
        (((Op =:= 110) orelse (Op =:= 125)) andalso
            (xav_list_len(Ins) =:= 5) andalso
            (al_nth(4, Ins) =:= 0))).

%% True when SIMD register opcode ins is a 256-bit VEX write (reads/writes full ymm).
% -spec xcb_simd_vex256_p(integer(), list()) -> boolean().
xcb_simd_vex256_p(Op, Ins) ->
    case (not al_truthy(xcb_simd_vex128_p(Op, Ins))) of
        true ->
            case xcb_simd_three_p(Op) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xav_list_any_p(
                        fun(X) -> (X =:= Op) end,
                        [133, 164, 165, 166, 167, 173, 214, 253, 254, 255, 256, 265]
                    )
            end;
        false -> nil
    end.

%% Read source abstract values of one validated x86-64 SIMD register op (reading full ymm for 256-bit VEX sources).
% -spec xcb_simd_read(any(), integer(), list()) -> list().
xcb_simd_read(St, Op, Ins) ->
    X1 = al_nth(1, Ins),
    D = al_wrap((16 + al_nth(1, Ins))),
    X2 = al_nth(2, Ins),
    V256 = xcb_simd_vex256_p(Op, Ins),
    case ((Op =:= 79) orelse (Op =:= 259)) of
        true -> [xcb_reg(St, X2)];
        false -> case (Op =:= 132) of
            true -> [xcb_ymm(St, X2)];
            false -> case ((Op =:= 80) orelse (Op =:= 84) orelse (Op =:= 93) orelse (Op =:= 260)) of
                true -> [xcb_reg(St, al_wrap((16 + X2)))];
                false -> case ((Op =:= 112) orelse (Op =:= 258)) of
                    true -> [
                        case ((al_nth(3, Ins) band 1) =:= 0) of
                            true -> xcb_reg(St, al_wrap((16 + X2)));
                            false -> xcb_yh(St, X2)
                        end
                    ];
                    false -> case (Op =:= 92) of
                        true -> [xcb_reg(St, D), xcb_reg(St, X2)];
                        false -> case (Op =:= 94) of
                            true -> [xcb_reg(St, al_wrap((16 + X2))), xcb_reg(St, D)];
                            false -> case ((Op =:= 152) orelse
                                (Op =:= 133) orelse
                                (Op =:= 165) orelse
                                (Op =:= 166) orelse
                                (Op =:= 167) orelse
                                (Op =:= 173) orelse
                                (Op =:= 225) orelse
                                (Op =:= 226) orelse
                                (Op =:= 256)) of
                                true -> [xcb_reg(St, al_wrap((16 + X2)))];
                                false -> case ((Op =:= 164) orelse
                                    (Op =:= 214) orelse
                                    (Op =:= 253) orelse
                                    (Op =:= 254) orelse
                                    (Op =:= 255) orelse
                                    (Op =:= 265)) of
                                    true -> [xcb_ymm(St, X2)];
                                    false -> case (Op =:= 220) of
                                        true -> [xcb_reg(St, D)];
                                        false -> case (Op =:= 257) of
                                            true -> [xcb_ymm(St, X2), xcb_reg(St, al_wrap((16 + al_nth(3, Ins))))];
                                            false -> case al_truthy(xcb_fma_p(Op)) of
                                                true -> case al_truthy(V256) of
                                                    true -> [xcb_ymm(St, X1), xcb_ymm(St, X2), xcb_ymm(St, al_nth(3, Ins))];
                                                    false -> [xcb_reg(St, D), xcb_reg(St, al_wrap((16 + X2))), xcb_reg(St, al_wrap((16 + al_nth(3, Ins))))]
                                                end;
                                                false -> case al_truthy(xcb_simd_three_p(Op)) of
                                                    true -> case al_truthy(V256) of
                                                        true -> [xcb_ymm(St, X2), xcb_ymm(St, al_nth(3, Ins))];
                                                        false -> [xcb_reg(St, al_wrap((16 + X2))), xcb_reg(St, al_wrap((16 + al_nth(3, Ins))))]
                                                    end;
                                                    false -> case (Op =:= 158) of
                                                        true -> [xcb_reg(St, D), xcb_reg(St, al_wrap((16 + X2))), xcb_reg(St, 16)];
                                                        false -> [xcb_reg(St, D), xcb_reg(St, al_wrap((16 + X2)))]
                                                    end
                                                end
                                            end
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

%% Write destination state for one validated x86-64 SIMD register op, tracking ymm[255:128] upper-lane preservation:
%% legacy non-VEX SSE writes preserve yh[d], VEX.128 writes clear yh[d] to 0, and VEX.256 writes update both lanes.
% -spec xcb_simd_write(any(), integer(), list(), list(), any()) -> any().
xcb_simd_write(St, Op, Ins, Avs, R) ->
    X1 = al_nth(1, Ins),
    D = al_wrap((16 + al_nth(1, Ins))),
    case (Op =:= 91) of
        true -> xcb_set_flags(St, xct_s(R), nil);
        false -> case ((Op =:= 80) orelse (Op =:= 260)) of
            true -> xcb_set(St, X1, al_car(Avs));
            false -> case ((Op =:= 84) orelse (Op =:= 93) orelse (Op =:= 132)) of
                true -> xcb_set(St, X1, R);
                false -> case (Op =:= 94) of
                    true -> xcb_set(St, D, xct_join(al_car(Avs), al_nth(1, Avs)));
                    false -> case ((Op =:= 79) orelse (Op =:= 152)) of
                        true -> xcb_set(St, D, al_car(Avs));
                        false -> case (Op =:= 259) of
                            true -> xcb_set_ymm(St, X1, al_car(Avs), xct_const(0));
                            false -> case (Op =:= 164) of
                                true -> xcb_set_ymm(St, X1, xcb_reg(St, al_wrap((16 + al_nth(2, Ins)))), xcb_yh(St, al_nth(2, Ins)));
                                false -> case (Op =:= 257) of
                                    true -> case (al_nth(4, Ins) =:= 0) of
                                        true -> xcb_set_ymm(St, X1, xcb_reg(St, al_wrap((16 + al_nth(3, Ins)))), xcb_yh(St, al_nth(2, Ins)));
                                        false ->
                                            xcb_set_ymm(
                                                St,
                                                X1,
                                                xcb_reg(St, al_wrap((16 + al_nth(2, Ins)))),
                                                xcb_reg(St, al_wrap((16 + al_nth(3, Ins))))
                                            )
                                    end;
                                    false -> case ((Op =:= 113) andalso (al_nth(2, Ins) =:= al_nth(3, Ins))) of
                                        true -> xcb_set_ymm(St, X1, xct_const(0), xct_const(0));
                                        false -> case al_truthy(xcb_simd_vex128_p(Op, Ins)) of
                                            true -> xcb_set_ymm(St, X1, R, xct_const(0));
                                            false -> case al_truthy(xcb_simd_vex256_p(Op, Ins)) of
                                                true -> xcb_set_ymm(St, X1, R, R);
                                                false -> xcb_set(St, D, R)
                                            end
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

%% SSE/AVX register forms: integer SIMD is data flow; floating-point arithmetic on secrets is a sink.
% -spec xcb_step_simd(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_simd(C, St, Ins, Idx) ->
    Op = al_nth(0, Ins),
    Serr = xcb_simd_op_err(Op, Ins),
    case (not (Serr =:= nil orelse Serr =:= [])) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": " ++ Serr)), St, 3, nil};
        false ->
            Fl = xcb_simd_float_p(Op),
            Avs = xcb_simd_read(St, Op, Ins),
            R = xct_data(Avs),
            C1 = case (al_truthy(Fl) andalso al_truthy(xct_s(R))) of
                true -> xct_viol(C, (xcb_where(C, Idx) ++ ": secret operand to floating-point MIR opcode " ++ al_str(Op)));
                false -> C
            end,
            {values, C1, xcb_simd_write(St, Op, Ins, Avs, R), 0, nil}
    end.

%% Floating-point SIMD opcodes (variable latency on subnormals/division).
% -spec xcb_simd_float_p(integer()) -> boolean().
xcb_simd_float_p(Op) ->
    xav_list_any_p(
        fun(X) -> (X =:= Op) end,
        [
            86,
            87,
            88,
            89,
            90,
            91,
            92,
            93,
            99,
            100,
            108,
            109,
            110,
            116,
            117,
            118,
            119,
            123,
            124,
            125,
            161,
            162,
            167,
            169,
            170,
            175,
            176,
            194,
            198,
            200,
            201,
            202,
            203,
            208,
            209,
            212,
            213,
            214,
            215,
            216,
            223,
            225,
            226,
            184,
            185,
            262
        ]
    ).

%% Fused multiply-add forms, which also read their destination.
% -spec xcb_fma_p(integer()) -> boolean().
xcb_fma_p(Op) ->
    xav_list_any_p(fun(X) -> (X =:= Op) end, [110, 125, 161, 162, 175, 176, 215, 216]).

%% Three-operand AVX forms (dst, src1, src2).
% -spec xcb_simd_three_p(integer()) -> boolean().
xcb_simd_three_p(Op) ->
    xav_list_any_p(
        fun(X) -> (X =:= Op) end,
        [
            108,
            109,
            110,
            113,
            123,
            124,
            125,
            129,
            130,
            131,
            161,
            162,
            172,
            174,
            175,
            176,
            212,
            213,
            249,
            250,
            251,
            252,
            257,
            264
        ]
    ).

%% Modeled SIMD register opcodes.
% -spec xcb_simd_op_p(integer()) -> boolean().
xcb_simd_op_p(Op) ->
    case xcb_simd_float_p(Op) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xcb_simd_three_p(Op) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xav_list_any_p(
                        fun(X) -> (X =:= Op) end,
                        [
                            79,
                            80,
                            82,
                            83,
                            84,
                            85,
                            94,
                            101,
                            102,
                            112,
                            132,
                            133,
                            152,
                            153,
                            154,
                            155,
                            156,
                            157,
                            158,
                            159,
                            160,
                            164,
                            165,
                            166,
                            168,
                            173,
                            179,
                            181,
                            192,
                            193,
                            195,
                            199,
                            204,
                            205,
                            206,
                            217,
                            218,
                            219,
                            220,
                            221,
                            222,
                            224,
                            239,
                            240,
                            241,
                            242,
                            253,
                            254,
                            255,
                            256,
                            258,
                            259,
                            260,
                            265
                        ]
                    )
            end
    end.

%% Argument registers of the runtime helper ABI (rdi, rsi, rdx, rcx, r8, r9).
% -spec xcb_arg_avs(any()) -> list().
xcb_arg_avs(St) ->
    [xcb_reg(St, 7), xcb_reg(St, 6), xcb_reg(St, 2), xcb_reg(St, 1), xcb_reg(St, 8), xcb_reg(St, 9)].

%% Set every register whose bit is in mask (offset by base: 0 GPR, 16 XMM/YMM) to fail-closed top.
% -spec xcb_clobber(any(), integer(), integer(), integer()) -> any().
xcb_clobber(St, Mask, Base, R) ->
    case (R >= 16) of
        true -> St;
        false -> case (((Mask bsr (R band 63)) band 1) =:= 1) of
            true -> St1 = xcb_set(St, al_wrap((Base + R)), xct_top()),
            xcb_clobber(
                case (Base =:= 16) of
                    true -> xcb_set_yh(St1, R, xct_top());
                    false -> St1
                end,
                Mask,
                Base,
                al_wrap((R + 1))
            );
            false -> xcb_clobber(St, Mask, Base, al_wrap((R + 1)))
        end
    end.

%% Check that every `gs:` TLS word read by `rt_x64_wr_slow` (gs:[65488/65496/320/40/56]) is public.
% local
% -spec xcb_wr_slow_tc_check(xai_cfg_map(), any(), list(), string(), boolean()) -> any().
xcb_wr_slow_tc_check(C, St, Offs, Where, Sec) ->
    case (Offs =:= nil orelse Offs =:= []) of
        true -> {values, C, Sec};
        false ->
            {values, C1, V} = xcb_tc_load_w(C, St, al_car(Offs), 8, nil, Where),
            S = (not al_null(xct_s(V))),
            C2 = case al_truthy(S) of
                true ->
                    xct_viol(
                        C1,
                        (Where ++ ": secret thread-context word gs:[" ++ al_str(al_car(Offs)) ++ "] read by rt_x64_wr_slow")
                    );
                false -> C1
            end,
            xcb_wr_slow_tc_check(
                C2,
                St,
                al_cdr(Offs),
                Where,
                case Sec of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> S end
            )
    end.

%% True when dereferencing `[r10+0]` (and when bit 2 of the header is set, `[r10-8]` refcount and `[r10+([r10]>>8)]`
%% freeze-memo word) on region `id` at object offset 0 may observe secret data or a forged header. Only three cases
%% pass: (1) a field-tracked region whose `fld[0]` is public with bit 2 provably 0 (so `-8` and `+(hdr>>8)` are
%% never reached), (2) an unmodified runtime metadata container (`str`/`i64vec`/`sbuf` with clean `dhdr` and public
%% metadata: nursery objects keep header bit 2 clear and exit before `[r10-8]`, while LOS/xf-leaf slabs store public
%% runtime-owned metadata at `-8` and `+(hdr>>8)`), or (3) immutable `.rodata` `"const"`. All other regions (including
%% `"unk"`, `"tcb"`, dirty-header containers, and unverified `"obj"`/`"hp@..."`) fail closed.
% local
% -spec xcb_wr_slow_id_sec(xai_cfg_map(), string()) -> boolean().
xcb_wr_slow_id_sec(C, Id) ->
    Fv = xct_fld_load(C, [Id], 0, 8),
    case (not (Fv =:= nil orelse Fv =:= [])) of
        true -> (not ((not al_truthy(xct_s(Fv))) andalso (not ((xct_kz(Fv) band 4) =:= 0))));
        false -> case (Id =:= "const") of
            true -> nil;
            false -> R = xct_rg_get(C, Id),
            Dm = maps:get("dhdr", C, nil),
            case (al_truthy(xct_meta_kind_p(al_at(R, 3))) andalso
                (not al_truthy(maps:get("unkwr", C, nil))) andalso
                (not al_truthy(maps:get("unkdhdr", C, nil))) andalso
                (not ((not (Dm =:= nil orelse Dm =:= [])) andalso maps:is_key(Id, Dm)))) of
                true -> (not al_null(al_at(R, 0)));
                false -> true
            end
        end
    end.

%% Model the shared x86-64 out-of-line slow half `rt_x64_wr_slow(r10=obj) -> r10=0|1` of `rt_w1d_vec_writable`:
%% requires public attributed `r10` at object offset 0, public TLS words gs:[65488/65496/320/40/56], and a verified
%% public header (failing closed on unattributed `r10`, payload offsets, dirty headers, or unproven bit-2 slab reads at
%% `[r10-8]` and `[r10+([r10]>>8)]`), writing `r10` to public `{0, 1}` and clobbering only `r11` and `RFLAGS`.
%% Relies on the runtime header bit-2 gate (unmodified nursery headers keep bit 2 clear and never reach `[r10-8]`) and
%% on the Level B heap-metadata-integrity boundary: object headers, slab refcounts, and freeze-memo words are written
%% only by the runtime, and bounds-checked stores cannot reach them (the same assumption as Level A / AArch64 `meta0`).
% local
% -spec xcb_rt_wr_slow(xai_cfg_map(), any(), integer()) -> any().
xcb_rt_wr_slow(C, St, Idx) ->
    Where = xcb_where(C, Idx),
    Obj = xcb_reg(St, 10),
    C1 = xct_need_pub(C, Obj, "object pointer in r10 passed to rt_x64_wr_slow", Where),
    C2 = case al_null(xct_so(Obj)) of
        true -> C1;
        false -> xct_viol(C1, (Where ++ ": stack address in r10 passed to rt_x64_wr_slow (fail closed)"))
    end,
    {values, C3, TcSec} = xcb_wr_slow_tc_check(C2, St, [65488, 65496, 320, 40, 56], Where, nil),
    HdrSec = case (not (xct_po(Obj) =:= 0)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xav_list_any_p(fun(Id) -> xcb_wr_slow_id_sec(C3, Id) end, xct_base_ids(Obj))
    end,
    C4 = case al_truthy(HdrSec) of
        true ->
            xct_viol(
                C3,
                (Where ++ ": secret or unverified object header/slab read in r10 passed to rt_x64_wr_slow")
            );
        false -> C3
    end,
    Sec = case (not al_null(xct_s(Obj))) of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            case TcSec of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> HdrSec end
    end,
    R10Out = xct_mk(Sec, 65534, 0, true, true, nil, nil),
    R11Out = xct_mk(Sec, 0, 0, nil, nil, xct_mem_rs(Obj), nil),
    St1 = xcb_set(xcb_set(St, 10, R10Out), 11, R11Out),
    {values, C4, xcb_set_flags(St1, Sec, nil)}.

%% Apply an audited runtime helper call: (values c st-after-or-nil). Unaudited helpers always fail closed at
%% Level B (no blind whitelist), whatever the apparent register taint.
% -spec xcb_rt_call(xai_cfg_map(), any(), string(), integer()) -> any().
xcb_rt_call(C, St, Name, Idx) ->
    case (Name =:= "rt_x64_wr_slow") of
        true -> xcb_rt_wr_slow(C, St, Idx);
        false ->
            Where = xcb_where(C, Idx),
            C0 = xcb_rt_self_check(C, St, Name, Idx),
            BaseArgs = xcb_arg_avs(St),
            Site = (maps:get("fn", C, nil) ++ "@" ++ al_str(Idx)),
            {values, C1, Args} = begin
                Nex = xcb_rt_extra_arg_n(Name, "x64"),
                case (Nex > 0) of
                    true -> xcb_rt_load_extra(C0, St, 0, Nex, Where, BaseArgs);
                    false -> {values, C0, BaseArgs}
                end
            end,
            {values, C2, R, Handled} = xct_rt_apply(C1, Name, Args, Site, Where),
            case (not al_truthy(Handled)) of
                true -> {values, xct_viol(C2, (Where ++ ": call to unaudited runtime helper " ++ Name ++ " (fail closed)")), nil};
                false -> case (R =:= nil orelse R =:= []) of
                    true -> {values, C2, nil};
                    false -> {values, Gset0, Gclr, Xset, Xclr} = xav_call_clobber_masks(Name, maps:get("rt", C, nil), #{}),
                    Kind = xct_rt_kind(Name),
                    Gset = case ((Kind =:= "unbox") orelse (Kind =:= "box")) of
                        true -> (Gset0 bor 4038);
                        false -> Gset0
                    end,
                    St2 = xcb_clobber(xcb_clobber(xcb_drop_tc_words(St), Gset, 0, 0), Xset, 16, 0),
                    {values, C3, St3} = xcb_rt_unk_write(C2, St2, Name, Args, Where),
                    {values, C4, St4, R4} = xcb_rt_consume(C3, St3, Name, Args, R, Site, Where),
                    {values, C4, xcb_drop_sv(xcb_kill_below_sp(xcb_set_flags(xcb_set(St4, 0, R4), true, nil), xcb_sp(St4)))}
                end
            end
    end.

%% x86-64 runtime helpers read the TCB address back from the self-pointer word gs:[0] for every indexed thread-context
%% access (GC root scans included), so a helper called after a store that may have overwritten that word ("tcself"
%% gone, xcb-tc-self-av) fails closed: it would read and write thread state at an address the model never sees.
% -spec xcb_rt_self_check(xai_cfg_map(), any(), string(), integer()) -> xai_cfg_map().
xcb_rt_self_check(C, St, Name, Idx) ->
    Sv = maps:get("tcself", al_at(St, 0), nil),
    case ((not (Sv =:= nil orelse Sv =:= [])) andalso (not al_truthy(xct_top_like_p(Sv)))) of
        true -> C;
        false ->
            xct_viol(
                C,
                (xcb_where(C, Idx) ++ ": runtime helper " ++ Name ++ " called after a store that may have overwritten the TCB self-pointer gs:[0] (fail closed)")
            )
    end.

%% Value a runtime helper writes through its first argument (an element set, a strbuf push, an in-place vector
%% transform or the in-place `strbuf-to-str` retag), or nil when it writes nothing through it.
% -spec xcb_rt_write_av(string(), list()) -> any().
xcb_rt_write_av(Name, Args) ->
    Kind = xct_rt_kind(Name),
    case (Kind =:= "vset") of
        true -> xct_arg(Args, 2);
        false -> case (Kind =:= "sbpush") of
            true -> xct_arg(Args, 1);
            false -> case (al_truthy(xav_str_starts_with_p(Name, "rt_fbip_")) andalso
                ((Kind =:= "vntt") orelse
                    (Kind =:= "vpqmul") orelse
                    (Kind =:= "vecc") orelse
                    (Kind =:= "sbstr") orelse
                    (Kind =:= "sbpush-str") orelse
                    (Kind =:= "sbpush-slice") orelse
                    (Kind =:= "argon2-fill") orelse
                    (Kind =:= "sslot-seal-into") orelse
                    (Kind =:= "sslot-open-into") orelse
                    (Kind =:= "sslot-quic-seal") orelse
                    (Kind =:= "sslot-quic-open"))) of
                true -> xct_sec();
                false -> nil
            end
        end
    end.

%% A runtime helper that writes through its first argument (xcb-rt-write-av) writes through a TCB pointer or an
%% unattributed pointer when that argument may be one: (values c st). A TCB pointer makes it a TCB store at an unknown
%% offset (the sink check), and since the helper picks that offset (an index past the block reaches a stack slot or
%% any object) also an unattributed store: every region's field slots are dropped and its bits joined (the "unk"
%% region write) and every stack slot and TCB word ("tcself" included) widened (xcb-unk-store). An unattributed
%% pointer may alias any stack slot or TCB word as a store through it would (xcb-unk-store).
% -spec xcb_rt_unk_write(xai_cfg_map(), any(), string(), list(), string()) -> any().
xcb_rt_unk_write(C, St, Name, Args, Where) ->
    V = xcb_rt_write_av(Name, Args),
    A0 = xct_arg(Args, 0),
    case (V =:= nil orelse V =:= []) of
        true -> {values, C, St};
        false -> case al_truthy(xca_tc_p(A0)) of
            true -> C1 = xcb_tc_store_check(C, nil, 8, V, Where),
            xcb_unk_store(xct_rg_write_loop(C1, ["unk"], nil, xct_store_taint(C1, V), nil), St, V);
            false -> case al_truthy(xav_list_any_p(fun(Id) -> (Id =:= "unk") end, xct_base_ids(A0))) of
                true -> xcb_unk_store(C, St, V);
                false -> {values, C, St}
            end
        end
    end.

%% After `rt_fbip_strbuf_to_str` consumed its builder's block in place (xct-rt-sbstr): (values c st r). The block is
%% now the result string plus a tail the allocator may hand out again (and a collection may move or reuse it), so every
%% pointer into the builder's regions this frame still holds is retired (xcb-dangle), and so is every one a field slot
%% holds (xcb-dangle-fld: an object any frame reaches), the regions join "sbfree" so each caller retires its own frame's
%% pointers too (xcb-user-call), and the result is the fresh string region alone. A builder that may be unattributed
%% fails closed. Every other helper returns st and r unchanged.
% -spec xcb_rt_consume(xai_cfg_map(), any(), string(), list(), any(), string(), string()) -> any().
xcb_rt_consume(C, St, Name, Args, R, Site, Where) ->
    case (not (Name =:= "rt_fbip_strbuf_to_str")) of
        true -> {values, C, St, R};
        false ->
            All = xct_base_ids(xct_arg(Args, 0)),
            Ids = xav_list_fold(
                fun(Acc, Id) -> case ((Id =:= "unk") orelse (Id =:= "tcb")) of
                        true -> Acc;
                        false -> al_cons(Id, Acc)
                    end end,
                nil,
                All
            ),
            Rs = xav_list_fold(
                fun(Acc_1, Id_1) -> case al_truthy(xav_list_any_p(fun(D) -> (D =:= Id_1) end, Ids)) of
                        true -> Acc_1;
                        false -> al_put(Acc_1, Id_1, true)
                    end end,
                al_put(#{}, Site, true),
                maps:keys(xct_rs(R))
            ),
            {values, xcb_dangle_fld(
    case al_truthy(xav_list_any_p(fun(Id_2) -> (Id_2 =:= "unk") end, All)) of
        true -> xct_viol(C, (Where ++ ": " ++ Name ++ " consumes a builder of unattributed region (fail closed)"));
        false -> C
    end,
    Ids
), xcb_sbfree_add(xcb_dangle(St, Ids), Ids), xct_with_rs(R, Rs, nil)}
    end.

%% Retire every pointer into regions ids that st holds (registers, path-tracked TCB words and frame slots): it gains
%% the unattributed region, so a load through it reads secret and a store through it may reach anything.
% -spec xcb_dangle(any(), xai_str_list()) -> any().
xcb_dangle(St, Ids) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> St;
        false ->
            al_vec([
                xcb_dangle_map(al_at(St, 0), Ids),
                al_at(St, 1),
                xcb_dangle_map(al_at(St, 2), Ids),
                al_at(St, 3)
            ])
    end.

%% Retire every pointer into regions ids that a live field slot holds (xcb-dangle-map over each tracked object of
%% c["fld"]: rt_alloc, inline bump and entry struct objects), bumping "sver" when a slot changes so the rounds rerun
%% every load that read it. The slots are flow-insensitive, so loads before the consumption see the retired value too.
% -spec xcb_dangle_fld(xai_cfg_map(), xai_str_list()) -> xai_cfg_map().
xcb_dangle_fld(C, Ids) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> C;
        false ->
            xav_list_fold(
                fun(Acc, Id) -> case (not al_truthy(xct_fld_live_p(Acc, Id))) of
                        true -> Acc;
                        false ->
                            M = maps:get(Id, maps:get("fld", Acc, nil), nil),
                            M2 = xcb_dangle_map(M, Ids),
                            case (xcb_ser_map(M) =:= xcb_ser_map(M2)) of
                                true -> Acc;
                                false -> al_put(al_put(Acc, "fld", al_put(maps:get("fld", Acc, nil), Id, M2)), "sver", al_wrap((al_map_get_or(Acc, "sver", 0) + 1)))
                            end
                    end end,
                C,
                maps:keys(maps:get("fld", C, nil))
            )
    end.

%% xcb-dangle over one register or slot map ("sbfree" itself is kept); "unk" among ids matches every pointer.
% -spec xcb_dangle_map(xct_amap(), xai_str_list()) -> xct_amap().
xcb_dangle_map(M, Ids) ->
    xav_list_fold(
        fun(Acc, K) -> V = maps:get(K, M, nil),
            case ((not (K =:= "sbfree")) andalso
                (not al_null(xct_rs(V))) andalso
                al_truthy(xav_list_any_p(fun(Id) -> ((Id =:= "unk") orelse maps:is_key(Id, xct_rs(V))) end, Ids))) of
                true -> al_put(Acc, K, xct_with_rs(V, xct_rs_add_unk(xct_rs(V)), xct_so(V)));
                false -> Acc
            end end,
        M,
        maps:keys(M)
    ).

%% Empty "sbfree" set (regions whose blocks this activation consumed): the dummy region "-" keeps it a pointer-like
%% region set, so a join is the union.
xcb_sbfree0() ->
    xct_mk(nil, 0, 0, nil, nil, al_put(#{}, "-", true), nil).

%% The regions of st's "sbfree" set, "-" excluded.
% -spec xcb_sbfree_ids(any()) -> xai_str_list().
xcb_sbfree_ids(St) ->
    V = maps:get("sbfree", al_at(St, 0), nil),
    case (V =:= nil orelse V =:= []) of
        true -> nil;
        false ->
            xav_list_fold(
                fun(Acc, Id) -> case (Id =:= "-") of
                        true -> Acc;
                        false -> al_cons(Id, Acc)
                    end end,
                nil,
                maps:keys(xct_rs(V))
            )
    end.

%% Add regions ids to st's "sbfree" set.
% -spec xcb_sbfree_add(any(), xai_str_list()) -> any().
xcb_sbfree_add(St, Ids) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> St;
        false ->
            V = al_map_get_or(al_at(St, 0), "sbfree", xcb_sbfree0()),
            al_vec([
                al_put(al_at(St, 0), "sbfree", xct_with_rs(V, xav_list_fold(fun(Acc, Id) -> al_put(Acc, Id, true) end, xct_rs(V), Ids), nil)),
                al_at(St, 1),
                al_at(St, 2),
                al_at(St, 3)
            ])
    end.

%% Safe 61-bit fixnum sum a + b, returning nil if either operand is not a fixnum or the sum overflows/underflows.
% -spec xcb_fx_add(any(), any()) -> integer() | nil.
xcb_fx_add(A, B) ->
    case ((not al_truthy(fixnump(A))) orelse (not al_truthy(fixnump(B)))) of
        true -> nil;
        false -> case (B >= 0) of
            true -> case (A =< al_wrap((1152921504606846975 - B))) of
                true -> al_wrap((A + B));
                false -> nil
            end;
            false -> case (A >= al_wrap((-1152921504606846976 - B))) of
                true -> al_wrap((A + B));
                false -> nil
            end
        end
    end.

%% Safe 61-bit fixnum difference a - b, returning nil if either operand is not a fixnum or the result overflows/underflows.
% -spec xcb_fx_sub(any(), any()) -> integer() | nil.
xcb_fx_sub(A, B) ->
    case ((not al_truthy(fixnump(A))) orelse (not al_truthy(fixnump(B)))) of
        true -> nil;
        false -> case (B >= 0) of
            true -> case (A >= al_wrap((-1152921504606846976 + B))) of
                true -> al_wrap((A - B));
                false -> nil
            end;
            false -> case (A =< al_wrap((1152921504606846975 + B))) of
                true -> al_wrap((A - B));
                false -> nil
            end
        end
    end.

%% Rebase stack-offset pointers in a register map by delta (-entry-off into a callee frame, or +entry-off back to the
%% caller); pointers whose rebased offset overflows 61-bit fixnums or falls below floor become unattributed.
% -spec xcb_rebase(xct_amap(), any(), any()) -> xct_amap().
xcb_rebase(M, Delta, Floor) ->
    xav_list_fold(
        fun(Acc, K) -> V = maps:get(K, M, nil),
            So = xct_so(V),
            case (So =:= nil orelse So =:= []) of
                true -> al_put(Acc, K, V);
                false ->
                    Nso = xcb_fx_add(So, Delta),
                    case ((Nso =:= nil orelse Nso =:= []) orelse
                        ((not (Floor =:= nil orelse Floor =:= [])) andalso (Nso < Floor))) of
                        true -> al_put(Acc, K, xct_with_rs(V, xct_rs_add_unk(xct_rs(V)), nil));
                        false -> al_put(Acc, K, xct_with_rs(V, xct_rs(V), Nso))
                    end
            end end,
        #{},
        maps:keys(M)
    ).

%% Call a module MIR function (direct call or tail jump) from state st with the callee entry stack pointer at caller
%% offset entry-off: (values c caller-state-after-or-nil). The stack pointer register key is the context's "spreg"
%% (rsp = 4 on x86-64, sp = 31 on AArch64); x86-64 also propagates relative entry rsp mod 16 into the callee key.
%% The callee starts with an empty "sbfree" set; the builders it consumed (xcb-rt-consume) retire the pointers to
%% them in this frame's slots (its registers come back retired) and join this activation's set.
% -spec xcb_user_call(xai_cfg_map(), any(), string(), integer(), boolean(), integer()) -> any().
xcb_user_call(C, St, Lbl, EntryOff, TailP, Idx) ->
    NegOff = xcb_fx_sub(0, EntryOff),
    case (NegOff =:= nil orelse NegOff =:= []) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": call stack offset overflow (fail closed)")), nil};
        false ->
            Spk = al_map_get_or(C, "spreg", 4),
            Sp = xct_so(xcb_reg(St, Spk)),
            StLive = xcb_kill_below_sp(St, Sp),
            Cregs = xcb_rebase(al_at(St, 0), NegOff, nil),
            Cst = al_vec([
                al_put(al_put(Cregs, Spk, xct_mk(nil, 0, 0, nil, nil, nil, 0)), "sbfree", xcb_sbfree0()),
                al_vec([true, nil, nil]),
                #{},
                #{}
            ]),
            Cmod = case (maps:get("arch", C, nil) =:= "a64") of
                true -> nil;
                false ->
                    M = maps:get("spmod", C, nil),
                    case (M =:= nil orelse M =:= []) of
                        true -> nil;
                        false -> (al_wrap((M + (EntryOff band 15))) band 15)
                    end
            end,
            {values, C2, Ex} = xcb_call_fn(C, Lbl, Cst, Cmod),
            case (Ex =:= nil orelse Ex =:= []) of
                true -> {values, C2, nil};
                false ->
                    Back = xcb_rebase(
                        al_at(Ex, 0),
                        EntryOff,
                        case al_truthy(TailP) of
                            true -> nil;
                            false -> Sp
                        end
                    ),
                    Regs = al_put(case al_truthy(TailP) of
    true -> Back;
    false -> al_put(Back, Spk, xcb_reg(St, Spk))
end, "sbfree", al_map_get_or(al_at(St, 0), "sbfree", xcb_sbfree0())),
                    Fr = xcb_sbfree_ids(Ex),
                    {values, C2, xcb_after_call(
    C2,
    xcb_sbfree_add(
        al_vec([Regs, al_vec([true, nil, nil]), xcb_dangle_map(al_at(StLive, 2), Fr), #{}]),
        Fr
    )
)}
            end
    end.

%% Caller slots after a module call: once any store went through an unattributed pointer ("unkwr"), a callee may have
%% overwritten any caller slot, so each is joined with what xcb-unk-store joins into the storing frame: no known bits,
%% secret taint once such a store was secret ("unkst"), the unattributed region once one stored a pointer ("unkptr").
% -spec xcb_after_call(xai_cfg_map(), any()) -> any().
xcb_after_call(C, St) ->
    case (al_truthy(maps:get("unkwr", C, nil)) orelse al_truthy(maps:get("unkst", C, nil))) of
        true ->
            xcb_taint_slots(
                St,
                xcb_cur_sp(C, St),
                xct_mk(
                    maps:get("unkst", C, nil),
                    0,
                    0,
                    nil,
                    nil,
                    case al_truthy(maps:get("unkptr", C, nil)) of
                        true -> xct_unk_rs();
                        false -> nil
                    end,
                    nil
                )
            );
        false -> St
    end.

%% Record a function exit state (ret or tail transfer).
% -spec xcb_add_exit(xai_cfg_map(), any()) -> xai_cfg_map().
xcb_add_exit(C, St) ->
    case (St =:= nil orelse St =:= []) of
        true -> C;
        false ->
            Old = maps:get("exit", C, nil),
            Nv = xcb_join(Old, St, al_map_get_or(C, "spreg", 4)),
            case ((not (Old =:= nil orelse Old =:= [])) andalso (xcb_ser(Old) =:= xcb_ser(Nv))) of
                true -> C;
                false -> al_put(al_put(C, "exit", Nv), "chg", true)
            end
    end.

%% True when a branch stays inside the current function, not when it targets a module function entry.
% -spec xcb_local_tgt_p(xai_cfg_map(), any()) -> boolean().
xcb_local_tgt_p(C, Tgt) ->
    (maps:is_key(Tgt, maps:get("lmap", C, nil)) andalso
        (not (is_list(Tgt) andalso maps:is_key(Tgt, maps:get("mfns", C, nil))))).

%% A runtime target must be external, not shadowed by a function entry or textual label in the dump.
% -spec xcb_rt_target_p(xai_cfg_map(), string()) -> boolean().
xcb_rt_target_p(C, Tgt) ->
    case al_truthy(xav_str_starts_with_p(Tgt, "rt_")) of
        true ->
            ((not maps:is_key(Tgt, maps:get("mfns", C, nil))) andalso
                (not maps:is_key(Tgt, maps:get("lmap", C, nil))) andalso
                (not maps:is_key(Tgt, maps:get("mlbls", C, nil))));
        false -> nil
    end.

%% The relaxed frame rule is exclusive to external traps audited as non-returning.
% -spec xcb_rt_abort_tgt_p(xai_cfg_map(), string()) -> boolean().
xcb_rt_abort_tgt_p(C, Tgt) ->
    case al_truthy(xcb_rt_target_p(C, Tgt)) of
        true ->
            (xct_rt_kind(Tgt) =:= "abort");
        false -> nil
    end.

%% Direct call (9): module function, audited runtime helper, or fail closed.
% -spec xcb_step_call(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_call(C, St, Ins, Idx) ->
    Al = xav_list_len(Ins),
    Tgt = al_nth(1, Ins),
    Sp = xcb_sp(St),
    Eoff = case (Sp =:= nil orelse Sp =:= []) of
        true -> nil;
        false -> xcb_fx_sub(Sp, 8)
    end,
    case (not ((Al =:= 2) andalso is_list(Tgt))) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid call target operand (fail closed)")), St, 3, nil};
        false -> case (Sp =:= nil orelse Sp =:= []) of
            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": call with untracked stack pointer")), St, 3, nil};
            false -> case (Sp > 0) of
                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": call with stack pointer above entry frame (fail closed)")), St, 3, nil};
                false -> case (Eoff =:= nil orelse Eoff =:= []) of
                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": call stack offset underflow (fail closed)")), St, 3, nil};
                    false -> case (is_list(Tgt) andalso maps:is_key(Tgt, maps:get("mfns", C, nil))) of
                        true -> {values, C2, St2} = xcb_user_call(C, St, Tgt, Eoff, nil, Idx),
                        case (St2 =:= nil orelse St2 =:= []) of
                            true -> {values, C2, St, 3, nil};
                            false -> {values, C2, St2, 0, nil}
                        end;
                        false -> case (is_list(Tgt) andalso al_truthy(xcb_rt_target_p(C, Tgt))) of
                            true -> {values, C2_1, St2_1} = xcb_rt_call(C, St, Tgt, Idx),
                            case (St2_1 =:= nil orelse St2_1 =:= []) of
                                true -> {values, C2_1, St, 3, nil};
                                false -> {values, C2_1, St2_1, 0, nil}
                            end;
                            false -> case (is_list(Tgt) andalso
                                al_truthy(maps:get("rt-mode", C, nil)) andalso
                                ((Tgt =:= "getenv") orelse (Tgt =:= "getauxval"))) of
                                true -> {values, C2_2, St2_2} = xcb_rt_ext_call(C, St, Tgt, Idx, nil),
                                case (St2_2 =:= nil orelse St2_2 =:= []) of
                                    true -> {values, C2_2, St, 3, nil};
                                    false -> {values, C2_2, St2_2, 0, nil}
                                end;
                                false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": call to unknown target " ++ al_str(Tgt) ++ " (fail closed)")), St, 3, nil}
                            end
                        end
                    end
                end
            end
        end
    end.

%% Tail transfer to an external label (jmp/jcc to "xfn_N" or "rt_x"): the callee's exit is this function's exit.
%% Returning transfers require a public balanced stack pointer (sp == 0, matching ret); noreturn abort traps permit
%% an active private frame (sp <= 0) while still rejecting an untracked, secret, or above-entry stack pointer.
% -spec xcb_tail(xai_cfg_map(), any(), string(), integer()) -> any().
xcb_tail(C, St, Tgt, Idx) ->
    Spv = xcb_reg(St, 4),
    Sp = xct_so(Spv),
    MfnP = maps:is_key(Tgt, maps:get("mfns", C, nil)),
    AbortP = xcb_rt_abort_tgt_p(C, Tgt),
    case (Tgt =:= "rt_x64_wr_slow") of
        true -> xct_viol(
            C,
            (xcb_where(C, Idx) ++ ": forbidden tail jump to call-only runtime leaf rt_x64_wr_slow (fail closed)")
        );
        false -> case ((Sp =:= nil orelse Sp =:= []) orelse al_truthy(xct_s(Spv))) of
            true -> xct_viol(
                C,
                (xcb_where(C, Idx) ++ ": tail transfer with untracked or secret stack pointer (fail closed)")
            );
            false -> case (Sp > 0) of
                true -> xct_viol(
                    C,
                    (xcb_where(C, Idx) ++ ": tail transfer with stack pointer above entry frame (fail closed)")
                );
                false -> case ((not al_truthy(AbortP)) andalso (not (Sp =:= 0))) of
                    true -> xct_viol(C, (xcb_where(C, Idx) ++ ": tail transfer with unbalanced stack pointer (fail closed)"));
                    false -> case al_truthy(MfnP) of
                        true -> {values, C2, Ex} = xcb_user_call(C, St, Tgt, Sp, true, Idx),
                        xcb_add_exit(C2, Ex);
                        false -> case al_truthy(xcb_rt_target_p(C, Tgt)) of
                            true -> {values, C2_1, St2} = xcb_rt_call(C, St, Tgt, Idx),
                            xcb_add_exit(C2_1, St2);
                            false -> xct_viol(C, (xcb_where(C, Idx) ++ ": jump to unknown target " ++ al_str(Tgt) ++ " (fail closed)"))
                        end
                    end
                end
            end
        end
    end.

%% True when the instructions from i form a declassified result-selection tail: constant/stack moves, frame
%% teardown and a ret (following local jumps), with no data-dependent memory access or call (depth-bounded).
% -spec xcb_pure_tail_p(xai_cfg_map(), integer(), integer()) -> boolean().
xcb_pure_tail_p(C, I, N) ->
    Iv = maps:get("iv", C, nil),
    Ins = case (I < al_len(Iv)) of
        true -> al_at(Iv, I);
        false -> nil
    end,
    Op = case (Ins =:= nil orelse Ins =:= []) of
        true -> -1;
        false -> al_nth(0, Ins)
    end,
    case ((Ins =:= nil orelse Ins =:= []) orelse (N > 32) orelse (xav_list_len(Ins) < 1)) of
        true -> nil;
        false -> case (Op =:= 21) of
            true -> true;
            false -> case ((Op =:= 0) orelse
                (Op =:= 4) orelse
                (Op =:= 1) orelse
                (Op =:= 16) orelse
                (Op =:= 150) orelse
                (Op =:= 19)) of
                true -> xcb_pure_tail_p(C, al_wrap((I + 1)), al_wrap((N + 1)));
                false -> case ((Op =:= 2) andalso
                    (xav_list_len(Ins) =:= 4) andalso
                    ((al_nth(2, Ins) =:= 5) orelse (al_nth(2, Ins) =:= 4))) of
                    true -> xcb_pure_tail_p(C, al_wrap((I + 1)), al_wrap((N + 1)));
                    false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso
                        (xav_list_len(Ins) =:= 2) andalso
                        al_truthy(xcb_local_tgt_p(C, al_nth(1, Ins)))) of
                        true -> xcb_pure_tail_p(C, maps:get(al_nth(1, Ins), maps:get("lmap", C, nil), nil), al_wrap((N + 1)));
                        false -> nil
                    end
                end
            end
        end
    end.

%% Conditional jump: decided conditions prune an edge; an undecided secret condition is a sink unless the function
%% result is declassified and both successors are pure result-selection tails. Enforces canonical condition codes.
% -spec xcb_step_jcc(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_jcc(C, St, Ins, Idx) ->
    case (not ((xav_list_len(Ins) =:= 3) andalso
        al_truthy(xcb_cc_ok_p(al_nth(1, Ins))) andalso
        al_truthy(xav_lbl_operand_ok_p(al_nth(2, Ins))))) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid x86-64 jcc condition code or operand (fail closed)")), St, 3, nil};
        false ->
            Fl = xcb_flags(St),
            Dec = xcb_decide(al_nth(1, Ins), al_at(Fl, 1)),
            Tgt = al_nth(2, Ins),
            Local = xcb_local_tgt_p(C, Tgt),
            Sel = case al_truthy(Local) of
                true ->
                    case al_truthy(xct_declass_p(C, maps:get("fnname", C, nil))) of
                        true ->
                            case al_truthy(xcb_pure_tail_p(C, maps:get(Tgt, maps:get("lmap", C, nil), nil), 0)) of
                                true ->
                                    xcb_pure_tail_p(C, al_wrap((Idx + 1)), 0);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Cc = xcb_cc(al_nth(1, Ins)),
            PubO = (al_pairp(al_at(Fl, 1)) andalso
                (al_car(al_at(Fl, 1)) =:= "pub-o") andalso
                ((Cc =:= "o") orelse (Cc =:= "no"))),
            C1 = case ((Dec < 0) andalso
                al_truthy(al_at(Fl, 0)) andalso
                (not al_truthy(PubO)) andalso
                (not al_truthy(Sel))) of
                true ->
                    xct_viol(
                        C,
                        (xcb_where(C, Idx) ++ ": jcc " ++ al_str(al_nth(1, Ins)) ++ " on secret RFLAGS (secret branch)")
                    );
                false -> C
            end,
            xcb_jcc_out(C, C1, xcb_edge_states(St, xcb_sp(St), Cc, Fl), Ins, Idx, Dec, Tgt, Local)
    end.

%% Tighten exclusive unsigned upper bound (slot 12) on registers/slots holding the compared VN when an unsigned
%% compare edge proves `0 <=u x < u`, or a signed compare edge proves `x <s u` on an already non-negative `x`.
% -spec xcb_uub_refine(any(), any(), any(), string(), boolean()) -> any().
xcb_uub_refine(St, Sp, Fl, Cc, TakenP) ->
    X = al_at(Fl, 2),
    K = xcb_flags_k(Fl),
    UnsU = case (al_truthy(al_at(Fl, 0)) orelse
        (not (is_list(X) andalso X =/= [])) orelse
        (K =:= nil orelse K =:= [])) of
        true -> nil;
        false -> case ((not al_truthy(TakenP)) andalso (Cc =:= "ae")) of
            true -> K;
            false -> case ((not al_truthy(TakenP)) andalso (Cc =:= "a")) of
                true -> al_wrap((K + 1));
                false -> case (al_truthy(TakenP) andalso (Cc =:= "b")) of
                    true -> K;
                    false -> case (al_truthy(TakenP) andalso (Cc =:= "be")) of
                        true -> al_wrap((K + 1));
                        false -> nil
                    end
                end
            end
        end
    end,
    SgnU = case ((not (UnsU =:= nil orelse UnsU =:= [])) orelse
        al_truthy(al_at(Fl, 0)) orelse
        (not (is_list(X) andalso X =/= [])) orelse
        (K =:= nil orelse K =:= [])) of
        true -> nil;
        false -> case ((not al_truthy(TakenP)) andalso (Cc =:= "ge")) of
            true -> K;
            false -> case ((not al_truthy(TakenP)) andalso (Cc =:= "g")) of
                true -> al_wrap((K + 1));
                false -> case (al_truthy(TakenP) andalso (Cc =:= "l")) of
                    true -> K;
                    false -> case (al_truthy(TakenP) andalso (Cc =:= "le")) of
                        true -> al_wrap((K + 1));
                        false -> nil
                    end
                end
            end
        end
    end,
    U = case (not (UnsU =:= nil orelse UnsU =:= [])) of
        true -> UnsU;
        false -> SgnU
    end,
    NeedNn = (UnsU =:= nil orelse UnsU =:= []),
    case ((U =:= nil orelse U =:= []) orelse (U =< 0)) of
        true -> St;
        false ->
            xcb_vn_map(
                St,
                Sp,
                al_car(X),
                fun(V) -> case ((not al_truthy(xct_s(V))) andalso
                        al_truthy(xct_scalar_p(V)) andalso
                        ((not al_truthy(NeedNn)) orelse al_truthy(xct_nn(V)))) of
                        true ->
                            Old = xct_uub(V),
                            al_put(xct_with_nn(V), 12, case (is_number(Old) andalso (Old < U)) of
                    true -> Old;
                    false -> U
                end);
                        false -> V
                    end end
            )
    end.

%% (fallthrough-state . taken-state) of a conditional branch on canonical cc: unsigned non-negativity and upper-bound
%% facts on the edge where x <u n or x <=u n holds plus signed upper bounds (`xcb-ub-refine`) where x < K or x <= K holds.
% -spec xcb_edge_states(any(), any(), string(), any()) -> any().
xcb_edge_states(St, Sp, Cc, Fl) ->
    Sg = ((not al_truthy(al_at(Fl, 0))) andalso
        al_pairp(al_at(Fl, 2)) andalso
        (al_cdr(al_at(Fl, 2)) =:= "sgn")),
    al_cons(xcb_uub_refine(
    xcb_ub_refine(
        xcb_fall_facts(
            case (al_truthy(Sg) andalso (Cc =:= "s")) of
                true -> xcb_sgn_refine(St, Sp, al_car(al_at(Fl, 2)));
                false -> St
            end,
            Sp,
            ((Cc =:= "ae") orelse (Cc =:= "a")),
            Fl
        ),
        Sp,
        Fl,
        ((Cc =:= "ge") orelse (Cc =:= "g"))
    ),
    Sp,
    Fl,
    Cc,
    nil
), xcb_uub_refine(
    xcb_ub_refine(
        xcb_fall_facts(
            case (al_truthy(Sg) andalso (Cc =:= "ns")) of
                true -> xcb_sgn_refine(St, Sp, al_car(al_at(Fl, 2)));
                false -> St
            end,
            Sp,
            ((Cc =:= "b") orelse (Cc =:= "be")),
            Fl
        ),
        Sp,
        Fl,
        ((Cc =:= "l") orelse (Cc =:= "le"))
    ),
    Sp,
    Fl,
    Cc,
    true
)).

%% Compare right-operand bound recorded in the flags: 2 for a public non-negative fixnum scalar, t for a public
%% non-negative scalar, else nil.
xcb_bnd(B) ->
    case (al_truthy(xct_s(B)) orelse (not al_null(xct_rs(B))) orelse (not al_null(xct_so(B)))) of
        true -> nil;
        false -> case (al_truthy(xct_nn(B)) andalso al_truthy(xct_fx(B))) of
            true -> 2;
            false -> case al_truthy(xct_nn(B)) of
                true -> true;
                false -> nil
            end
        end
    end.

%% Refinement of an edge on which the last public compare x <u n or x <=u n holds (holds-p): x is non-negative when
%% n is, and when n is a non-negative fixnum every scalar register or active pure-public slot holding x's VN is too.
% -spec xcb_fall_facts(any(), any(), boolean(), any()) -> any().
xcb_fall_facts(St, Sp, HoldsP, Fl) ->
    X = al_at(Fl, 2),
    case ((not al_truthy(al_at(Fl, 0))) andalso
        (is_list(X) andalso X =/= []) andalso
        ((al_cdr(X) =:= true) orelse (al_cdr(X) =:= 2)) andalso
        al_truthy(HoldsP)) of
        true ->
            St1 = al_vec([al_at(St, 0), al_at(St, 1), al_at(St, 2), al_put(al_at(St, 3), ("nn" ++ al_car(X)), true)]),
            case (al_cdr(X) =:= 2) of
                true -> xcb_vn_map(St1, Sp, al_car(X), fun(V) -> xct_with_nn(al_put(V, 4, true)) end);
                false -> St1
            end;
        false -> St
    end.

%% Control result of a conditional jump given its decision and its (fallthrough . taken) edge states.
% -spec xcb_jcc_out(xai_cfg_map(), xai_cfg_map(), any(), any(), integer(), integer(), any(), any()) -> any().
xcb_jcc_out(C0, C1, Sts, Ins, Idx, Dec, Tgt, Local) ->
    C = C0,
    St = al_car(Sts),
    case (Dec =:= 0) of
        true -> {values, C1, St, 0, nil};
        false -> case (al_truthy(Local) andalso (Dec =:= 1)) of
            true -> {values, C1, al_cdr(Sts), 2, maps:get(Tgt, maps:get("lmap", C, nil), nil)};
            false -> case al_truthy(Local) of
                true -> {values, xcb_propagate(C1, maps:get(Tgt, maps:get("lmap", C, nil), nil), al_cdr(Sts)), St, 0, nil};
                false -> case is_list(Tgt) of
                    true -> C2 = xcb_tail(C1, al_cdr(Sts), Tgt, Idx),
                    {values, C2, St, case (Dec =:= 1) of
    true -> 3;
    false -> 0
end, nil};
                    false -> {values, xct_viol(C1, (xcb_where(C, Idx) ++ ": jcc to unknown label " ++ al_str(Tgt))), St, 3, nil}
                end
            end
        end
    end.

%% Resolve a list of jump-table target labels to local instruction indices ('bad when any target is unresolved).
% -spec xcb_jtbl_resolve(xai_cfg_map(), list()) -> any().
xcb_jtbl_resolve(C, Tgts) ->
    xav_list_fold(
        fun(Acc, Tg) -> K = case is_number(Tg) of
                true -> Tg;
                false -> case (is_list(Tg) andalso maps:is_key(Tg, maps:get("lmap", C, nil))) of
                    true -> Tg;
                    false -> case (is_list(Tg) andalso (al_len(Tg) > 0) andalso al_truthy(xav_all_digits_p(Tg, 0, al_len(Tg)))) of
                        true -> xcb_digits(Tg, 0, 0);
                        false -> nil
                    end
                end
            end,
            case ((Acc =:= bad) orelse
                (K =:= nil orelse K =:= []) orelse
                (not maps:is_key(K, maps:get("lmap", C, nil)))) of
                true -> bad;
                false -> al_cons(maps:get(K, maps:get("lmap", C, nil), nil), Acc)
            end end,
        nil,
        Tgts
    ).

%% Jump-table targets (local label names, numeric labels or digit strings) of the current function as instruction
%% indices ('bad when any is unresolved).
% -spec xcb_jtbl_idxs(xai_cfg_map()) -> any().
xcb_jtbl_idxs(C) ->
    Tgts = xav_list_fold(
        fun(Acc, Jt) -> xav_append_fast(
                case (is_list(Jt) andalso Jt =/= []) of
                    true -> al_cdr(Jt);
                    false -> nil
                end,
                Acc
            ) end,
        nil,
        maps:get("jtbls", C, nil)
    ),
    xcb_jtbl_resolve(C, Tgts).

%% Instruction indices of the specific jump table tlbl of the current function, or nil/'bad when absent or unresolved.
% -spec xcb_jtbl_idxs_for(xai_cfg_map(), string()) -> any().
xcb_jtbl_idxs_for(C, Tlbl) ->
    Tgts = xav_list_fold(
        fun(Acc, Jt) -> case ((is_list(Jt) andalso Jt =/= []) andalso (al_car(Jt) =:= Tlbl)) of
                true -> xav_append_fast(al_cdr(Jt), Acc);
                false -> Acc
            end end,
        nil,
        maps:get("jtbls", C, nil)
    ),
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> nil;
        false -> xcb_jtbl_resolve(C, Tgts)
    end.

%% Unconditional and indirect control transfers (jmp, jmp-r, call-r, ret). Indirect jmp (op 60) requires the target
%% GPR (0..15) to hold a value loaded from an audited jump table of this function.
% -spec xcb_step_jmp(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_jmp(C, St, Ins, Idx) ->
    Op = al_nth(0, Ins),
    Al = xav_list_len(Ins),
    case (Op =:= 21) of
        true -> case (not (Al =:= 1)) of
            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed ret arity (fail closed)")), St, 3, nil};
            false -> case ((not al_null(xcb_sp(St))) andalso (xcb_sp(St) =:= 0)) of
                true -> {values, xcb_add_exit(C, St), St, 3, nil};
                false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": ret with unbalanced or untracked stack (fail closed)")), St, 3, nil}
            end
        end;
        false -> case ((Op =:= 7) orelse (Op =:= 8)) of
            true -> case (not ((Al =:= 2) andalso al_truthy(xav_lbl_operand_ok_p(al_nth(1, Ins))))) of
                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid jump target operand (fail closed)")), St, 3, nil};
                false -> case al_truthy(xcb_local_tgt_p(C, al_nth(1, Ins))) of
                    true -> {values, C, St, 2, maps:get(al_nth(1, Ins), maps:get("lmap", C, nil), nil)};
                    false -> case ((Op =:= 7) andalso is_list(al_nth(1, Ins))) of
                        true -> {values, xcb_tail(C, St, al_nth(1, Ins), Idx), St, 3, nil};
                        false -> {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": jump to unknown target " ++ al_str(al_nth(1, Ins)) ++ " (fail closed)")
), St, 3, nil}
                    end
                end
            end;
            false -> case (Op =:= 59) of
                true -> case (not ((Al =:= 2) andalso al_truthy(xav_reg_ok_p(al_nth(1, Ins))))) of
                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid target register in indirect call (fail closed)")), St, 3, nil};
                    false ->
                        {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ case al_truthy(xct_s(xcb_reg(St, al_nth(1, Ins)))) of
        true -> ": indirect call on secret target register";
        false -> ": indirect call (unaudited control transfer, fail closed)"
    end)
), St, 3, nil}
                end;
                false -> case (Op =:= 60) of
                    true -> case (not ((Al =:= 2) andalso al_truthy(xav_reg_ok_p(al_nth(1, Ins))))) of
                        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid target register in indirect jmp (fail closed)")), St, 3, nil};
                        false -> case al_truthy(xct_s(xcb_reg(St, al_nth(1, Ins)))) of
                            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": indirect jmp on secret target register")), St, 3, nil};
                            false -> Tlbl = xcb_jtt_of(St, al_nth(1, Ins)),
                            Js = case ((Tlbl =:= nil orelse Tlbl =:= []) orelse
                                al_truthy(maps:get("unkwr", C, nil)) orelse
                                maps:is_key(("g:" ++ Tlbl), maps:get("store", C, nil))) of
                                true -> nil;
                                false -> xcb_jtbl_idxs_for(C, Tlbl)
                            end,
                            case ((Js =:= bad) orelse (Js =:= nil orelse Js =:= [])) of
                                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": indirect jmp without audited jump table (fail closed)")), St, 3, nil};
                                false -> {values, xav_list_fold(fun(Acc, J) -> xcb_propagate(Acc, J, St) end, C, Js), St, 3, nil}
                            end
                        end
                    end;
                    false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed jump")), St, 3, nil}
                end
            end
        end
    end.

%% rsp-relative ALU forms (sub/add rsp, imm32; and rsp, -8/-16 using tracked entry rsp mod 16, fail closed on unknown/overflow).
% -spec xcb_step_rsp(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_rsp(C, St, Ins, Idx) ->
    Op = al_nth(0, Ins),
    Sp = xcb_sp(St),
    K = al_nth(2, Ins),
    case (not (xav_list_len(Ins) =:= 3)) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed rsp arithmetic arity (fail closed)")), St, 3, nil};
        false -> case (Sp =:= nil orelse Sp =:= []) of
            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": untracked stack pointer (fail closed)")), St, 3, nil};
            false -> case (not al_truthy(xav_i32_ok_p(K))) of
                true -> {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": unmodeled rsp arithmetic: immediate out of x86-64 i32 range (fail closed)")
), St, 3, nil};
                false -> case ((Op =:= 12) orelse (Op =:= 11)) of
                    true -> Nsp = case (Op =:= 12) of
                        true -> xcb_fx_sub(Sp, K);
                        false -> xcb_fx_add(Sp, K)
                    end,
                    case (Nsp =:= nil orelse Nsp =:= []) of
                        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": rsp arithmetic offset overflow (fail closed)")), St, 3, nil};
                        false -> {values, C, xcb_set_flags(xcb_set_sp(St, Nsp), nil, nil), 0, nil}
                    end;
                    false -> case ((Op =:= 31) andalso ((K =:= -16) orelse (K =:= -8))) of
                        true -> M = maps:get("spmod", C, nil),
                        case (M =:= nil orelse M =:= []) of
                            true ->
                                {values, xct_viol(
    C,
    (xcb_where(C, Idx) ++ ": rsp alignment mask with unknown entry rsp mod 16 (fail closed)")
), St, 3, nil};
                            false ->
                                Adj = (al_wrap((M + (Sp band 15))) band al_wrap((0 - al_wrap((K + 1))))),
                                Nsp_1 = xcb_fx_sub(Sp, Adj),
                                case (Nsp_1 =:= nil orelse Nsp_1 =:= []) of
                                    true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": rsp alignment offset underflow (fail closed)")), St, 3, nil};
                                    false -> {values, C, xcb_set_flags(xcb_set_sp(St, Nsp_1), nil, nil), 0, nil}
                                end
                        end;
                        false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": unmodeled rsp arithmetic (fail closed)")), St, 3, nil}
                    end
                end
            end
        end
    end.

%% Dispatch one MIR instruction: (values c st ctl tgt) with ctl 0 fallthrough, 1 conditional edge to tgt plus
%% fallthrough, 2 jump to tgt, 3 stop. Unmodeled opcodes fail closed.
% -spec xcb_step(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step(C, St, Ins, Idx) ->
    Op = case (xav_list_len(Ins) >= 1) of
        true -> al_car(Ins);
        false -> nil
    end,
    case (not al_truthy(fixnump(Op))) of
        true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed or non-numeric MIR opcode")), St, 3, nil};
        false -> case (Op =:= 0) of
            true -> {values, C, St, 0, nil};
            false -> case (((Op =:= 11) orelse (Op =:= 12) orelse (Op =:= 31)) andalso (al_nth(1, Ins) =:= 4)) of
                true -> xcb_step_rsp(C, St, Ins, Idx);
                false -> case al_truthy(xav_list_any_p(fun(X) -> (X =:= Op) end, [11, 12, 23, 24, 25, 26, 27, 31, 32, 33, 37, 266])) of
                    true -> xcb_step_alu(C, St, Ins, Idx);
                    false -> case ((Op =:= 34) orelse (Op =:= 35) orelse (Op =:= 36)) of
                        true -> xcb_step_shift_k(C, St, Ins, Idx);
                        false -> case ((Op =:= 57) orelse (Op =:= 58) orelse (Op =:= 67)) of
                            true -> xcb_step_shift_cl(C, St, Ins, Idx);
                            false -> case ((Op =:= 10) orelse (Op =:= 22) orelse (Op =:= 13) orelse (Op =:= 28) orelse (Op =:= 263)) of
                                true -> xcb_step_cmp(C, St, Ins, Idx);
                                false -> case ((Op =:= 29) orelse (Op =:= 30) orelse (Op =:= 76) orelse (Op =:= 140)) of
                                    true -> xcb_step_flag_use(C, St, Ins, Idx);
                                    false -> case al_truthy(xav_list_any_p(fun(X_1) -> (X_1 =:= Op) end, [1, 4, 14, 56, 141, 145, 148, 163])) of
                                        true -> xcb_step_mov(C, St, Ins, Idx);
                                        false -> case al_truthy(xav_list_any_p(
                                            fun(X_2) -> (X_2 =:= Op) end,
                                            [52, 61, 62, 63, 64, 65, 66, 238, 69, 77, 78, 189, 137, 138, 207, 139]
                                        )) of
                                            true -> xcb_step_unary(C, St, Ins, Idx);
                                            false -> case al_truthy(xav_list_any_p(
                                                fun(X_3) -> (X_3 =:= Op) end,
                                                [
                                                    2,
                                                    3,
                                                    18,
                                                    19,
                                                    20,
                                                    38,
                                                    39,
                                                    40,
                                                    41,
                                                    42,
                                                    43,
                                                    44,
                                                    187,
                                                    45,
                                                    188,
                                                    190,
                                                    196,
                                                    197,
                                                    210,
                                                    211,
                                                    245,
                                                    246,
                                                    247,
                                                    248,
                                                    81,
                                                    95,
                                                    96,
                                                    97,
                                                    98,
                                                    106,
                                                    107,
                                                    111,
                                                    114,
                                                    115,
                                                    120,
                                                    121,
                                                    122,
                                                    126,
                                                    127,
                                                    128,
                                                    134,
                                                    135,
                                                    136,
                                                    142,
                                                    143,
                                                    144,
                                                    151,
                                                    171,
                                                    261
                                                ]
                                            )) of
                                                true -> xcb_step_mem(C, St, Ins, Idx);
                                                false -> case al_truthy(xav_list_any_p(fun(X_4) -> (X_4 =:= Op) end, [15, 16, 17, 70, 71, 150, 180])) of
                                                    true -> xcb_step_global(C, St, Ins, Idx);
                                                    false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                                                        true -> xcb_step_jcc(C, St, Ins, Idx);
                                                        false -> case (Op =:= 9) of
                                                            true -> xcb_step_call(C, St, Ins, Idx);
                                                            false -> case al_truthy(xav_list_any_p(fun(X_5) -> (X_5 =:= Op) end, [7, 8, 21, 59, 60])) of
                                                                true -> xcb_step_jmp(C, St, Ins, Idx);
                                                                false -> case (Op =:= 105) of
                                                                    true -> case (xav_list_len(Ins) =:= 1) of
                                                                        true -> {values, C, xcb_vzeroupper(St, 0), 0, nil};
                                                                        false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed vzeroupper arity (fail closed)")), St, 3, nil}
                                                                    end;
                                                                    false -> case ((Op =:= 75) orelse (Op =:= 51)) of
                                                                        true -> case (xav_list_len(Ins) =:= 1) of
                                                                            true -> {values, C, St, 0, nil};
                                                                            false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed nop/align arity (fail closed)")), St, 3, nil}
                                                                        end;
                                                                        false -> case ((Op =:= 191) orelse (Op =:= 267)) of
                                                                            true -> Al = xav_list_len(Ins),
                                                                            case ((Al =:= 1) orelse ((Al =:= 2) andalso al_truthy(fixnump(al_nth(1, Ins))))) of
                                                                                true -> {values, C, St, 0, nil};
                                                                                false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed align operand (fail closed)")), St, 3, nil}
                                                                            end;
                                                                            false -> case ((Op =:= 54) orelse (Op =:= 55) orelse (Op =:= 73)) of
                                                                                true -> xcb_step_zc_ops(C, St, Ins, Idx);
                                                                                false -> case al_truthy(xcb_simd_op_p(Op)) of
                                                                                    true -> xcb_step_simd(C, St, Ins, Idx);
                                                                                    false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": unmodeled MIR opcode " ++ al_str(Op) ++ " (fail closed)")), St, 3, nil}
                                                                                end
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Extract canonical cross-label GPR equality map from loc (mapping r -> smallest equal GPR rep < r), skipping sp and hp.
% -spec xcb_loc_eq(xct_amap(), integer(), integer(), integer()) -> xct_amap().
xcb_loc_eq(Loc, N, Sp, Hp) ->
    xcb_loc_eq_loop(Loc, 0, N, Sp, Hp, #{}, #{}).

%% Tail loop for xcb-loc-eq: seen maps vn -> smallest GPR holding vn; out maps r -> rep for rep < r.
% -spec xcb_loc_eq_loop(xct_amap(), integer(), integer(), integer(), integer(), xct_amap(), xct_amap()) -> xct_amap().
xcb_loc_eq_loop(Loc, R, N, Sp, Hp, Seen, Out) ->
    case (R >= N) of
        true -> Out;
        false -> case ((R =:= Sp) orelse (R =:= Hp)) of
            true -> xcb_loc_eq_loop(Loc, al_wrap((R + 1)), N, Sp, Hp, Seen, Out);
            false -> Vn = maps:get(R, Loc, nil),
            case (Vn =:= nil orelse Vn =:= []) of
                true -> xcb_loc_eq_loop(Loc, al_wrap((R + 1)), N, Sp, Hp, Seen, Out);
                false -> case maps:is_key(Vn, Seen) of
                    true -> xcb_loc_eq_loop(Loc, al_wrap((R + 1)), N, Sp, Hp, Seen, al_put(Out, R, maps:get(Vn, Seen, nil)));
                    false -> xcb_loc_eq_loop(Loc, al_wrap((R + 1)), N, Sp, Hp, al_put(Seen, Vn, R), Out)
                end
            end
        end
    end.

%% Canonical representative of GPR r in equality map eq (r itself when absent).
% -spec xcb_eq_rep(xct_amap(), integer()) -> integer().
xcb_eq_rep(Eq, R) ->
    al_map_get_or(Eq, R, R).

%% Intersection of two canonical GPR equality maps: r1 == r2 holds iff it holds in both a and b.
% -spec xcb_eq_inter(xct_amap(), xct_amap(), integer()) -> xct_amap().
xcb_eq_inter(A, B, N) ->
    xcb_eq_inter_loop(A, B, 0, N, #{}, #{}).

%% Tail loop for xcb-eq-inter: groups registers by (rep-in-a, rep-in-b) pair.
% -spec xcb_eq_inter_loop(xct_amap(), xct_amap(), integer(), integer(), xct_amap(), xct_amap()) -> xct_amap().
xcb_eq_inter_loop(A, B, R, N, Seen, Out) ->
    case (R >= N) of
        true -> Out;
        false ->
            K = (al_str(xcb_eq_rep(A, R)) ++ ":" ++ al_str(xcb_eq_rep(B, R))),
            case maps:is_key(K, Seen) of
                true -> xcb_eq_inter_loop(A, B, al_wrap((R + 1)), N, Seen, al_put(Out, R, maps:get(K, Seen, nil)));
                false -> xcb_eq_inter_loop(A, B, al_wrap((R + 1)), N, al_put(Seen, K, R), Out)
            end
    end.

%% Canonical string of a GPR equality map (for fixpoint change detection).
% -spec xcb_ser_eq(xct_amap()) -> string().
xcb_ser_eq(Eq) ->
    xav_list_fold(
        fun(Acc, K) -> (Acc ++ " " ++ al_str(K) ++ "=" ++ al_str(maps:get(K, Eq, nil))) end,
        "",
        maps:keys(Eq)
    ).

%% Join state st into the entry state of the label at instruction index j, queueing it when it changed.
% -spec xcb_propagate(xai_cfg_map(), integer(), any()) -> xai_cfg_map().
xcb_propagate(C, J, St) ->
    Old = maps:get(J, maps:get("states", C, nil), nil),
    A64P = (maps:get("arch", C, nil) =:= "a64"),
    Ngpr = case al_truthy(A64P) of
        true -> 31;
        false -> 16
    end,
    EqIn = xcb_loc_eq(
        al_at(St, 3),
        Ngpr,
        case al_truthy(A64P) of
            true -> 31;
            false -> 4
        end,
        case al_truthy(A64P) of
            true -> 27;
            false -> 12
        end
    ),
    OldEq = al_map_get_or(maps:get("leq", C, nil), J, #{}),
    Neq = case (Old =:= nil orelse Old =:= []) of
        true -> EqIn;
        false -> xcb_eq_inter(OldEq, EqIn, Ngpr)
    end,
    Nst = xcb_join(Old, al_vec([al_at(St, 0), al_at(St, 1), al_at(St, 2), #{}]), al_map_get_or(C, "spreg", 4)),
    case ((not (Old =:= nil orelse Old =:= [])) andalso
        (xcb_ser(Old) =:= xcb_ser(Nst)) andalso
        (xcb_ser_eq(OldEq) =:= xcb_ser_eq(Neq))) of
        true -> C;
        false -> al_put(al_put(al_put(al_put(C, "states", al_put(maps:get("states", C, nil), J, Nst)), "leq", al_put(maps:get("leq", C, nil), J, Neq)), "work", al_cons(J, maps:get("work", C, nil))), "chg", true)
    end.

%% Walk straight-line code from index i with state st until a stop, a jump, or fallthrough into a label.
% -spec xcb_walk(xai_cfg_map(), any(), integer(), integer()) -> xai_cfg_map().
xcb_walk(C, St, I, Start) ->
    Iv = maps:get("iv", C, nil),
    case (I >= al_len(Iv)) of
        true -> xct_viol(C, ("[B] " ++ maps:get("fnname", C, nil) ++ ": control falls off the end of the function"));
        false -> case ((I > Start) andalso al_truthy(xcb_lbl_p(al_at(Iv, I)))) of
            true -> xcb_propagate(C, I, St);
            false -> case ((I =:= Start) andalso (xav_list_len(maps:keys(al_at(St, 3))) =:= 0)) of
                true -> xcb_walk(
                    C,
                    al_vec([
                        al_at(St, 0),
                        al_at(St, 1),
                        al_at(St, 2),
                        xcb_entry_vns(
                            Start,
                            0,
                            al_map_get_or(C, "nregs", 32),
                            al_map_get_or(maps:get("leq", C, nil), Start, #{}),
                            #{}
                        )
                    ]),
                    I,
                    Start
                );
                false -> {values, C2, St1, Ctl, Tgt} = case (maps:get("arch", C, nil) =:= "a64") of
                    true -> xca_step(C, St, al_at(Iv, I), I);
                    false -> xcb_step(C, St, al_at(Iv, I), I)
                end,
                St2 = xcb_hp_fresh_norm(C, St, xcb_sp_norm(C, St, St1), al_at(Iv, I), I),
                case (Ctl =:= 0) of
                    true -> xcb_walk(C2, St2, al_wrap((I + 1)), Start);
                    false -> case (Ctl =:= 1) of
                        true -> xcb_walk(xcb_propagate(C2, Tgt, St2), St2, al_wrap((I + 1)), Start);
                        false -> case (Ctl =:= 2) of
                            true -> xcb_propagate(C2, Tgt, St2);
                            false -> C2
                        end
                    end
                end
            end
        end
    end.

%% Block-entry value numbers: every register key below n gets a value number unique to this block execution,
%% sharing the canonical representative's number for registers proven equal on all paths into start.
% -spec xcb_entry_vns(integer(), integer(), integer(), xct_amap(), xct_amap()) -> xct_amap().
xcb_entry_vns(Start, R, N, Eq, M) ->
    case (R >= N) of
        true -> M;
        false ->
            xcb_entry_vns(
                Start,
                al_wrap((R + 1)),
                N,
                Eq,
                al_put(M, R, ("e" ++ al_str(Start) ++ "r" ++ al_str(xcb_eq_rep(Eq, R))))
            )
    end.

%% True for a local label instruction: (0 lbl) in x86-64 MIR, (lbl x) in AArch64 MIR.
% -spec xcb_lbl_p(any()) -> boolean().
xcb_lbl_p(Ins) ->
    ((is_list(Ins) andalso Ins =/= []) andalso
        ((is_number(al_car(Ins)) andalso (al_car(Ins) =:= 0)) orelse (al_car(Ins) =:= lbl))).

%% Drain the worklist (bounded; failing to converge is a violation).
% -spec xcb_work_loop(xai_cfg_map(), integer()) -> xai_cfg_map().
xcb_work_loop(C, N) ->
    W = maps:get("work", C, nil),
    case (W =:= nil orelse W =:= []) of
        true -> C;
        false -> case (N > 20000) of
            true -> xct_viol(
                al_put(C, "check", true),
                ("[B] " ++ maps:get("fnname", C, nil) ++ ": taint fixpoint did not converge (fail closed)")
            );
            false -> J = al_car(W),
            C1 = al_put(C, "work", al_cdr(W)),
            xcb_work_loop(xcb_walk(C1, maps:get(J, maps:get("states", C1, nil), nil), J, J), al_wrap((N + 1)))
        end
    end.

%% Final checking pass: walk every reached label once with violations enabled.
% -spec xcb_check_pass(xai_cfg_map()) -> xai_cfg_map().
xcb_check_pass(C) ->
    C1 = al_put(C, "check", true),
    xav_list_fold(
        fun(Acc, J) -> xcb_walk(Acc, maps:get(J, maps:get("states", Acc, nil), nil), J, J) end,
        C1,
        maps:keys(maps:get("states", C1, nil))
    ).

%% Index local labels of an instruction vector: label -> instruction index.
% -spec xcb_index_labels(any(), integer(), xct_amap()) -> xct_amap().
xcb_index_labels(Iv, I, M) ->
    case (I >= al_len(Iv)) of
        true -> M;
        false -> case al_truthy(xcb_lbl_p(al_at(Iv, I))) of
            true -> xcb_index_labels(Iv, al_wrap((I + 1)), al_put(M, al_nth(1, al_at(Iv, I)), I));
            false -> xcb_index_labels(Iv, al_wrap((I + 1)), M)
        end
    end.

%% Keys of the per-function Level B frame saved around nested calls.
% -spec xcb_frame_keys() -> xai_str_list().
xcb_frame_keys() ->
    [
        "fn",
        "fnname",
        "iv",
        "lmap",
        "jtbls",
        "states",
        "leq",
        "work",
        "exit",
        "chg",
        "check",
        "spmod",
        "almap",
        "altop"
    ].

%% Analyze MIR function lbl from entry state st and entry rsp mod 16 spmod (nil on AArch64 or unknown): (values c exit-state).
% -spec xcb_run_fn(xai_cfg_map(), string(), any(), any()) -> any().
xcb_run_fn(C, Lbl, St, Spmod) ->
    Ent = maps:get(Lbl, maps:get("mfns", C, nil), nil),
    Iv = al_apply(vec, al_nth(4, Ent)),
    C0 = xct_copy_keys(#{}, C, xcb_frame_keys()),
    {values, Almap, Altop} = xcb_build_alloca_map(
        C,
        Lbl,
        case is_number(al_nth(2, Ent)) of
            true -> al_nth(2, Ent);
            false -> 0
        end,
        Iv
    ),
    C1 = al_put(al_put(al_put(al_put(al_put(al_put(al_put(C, "fn", Lbl), "fnname", al_map_get_or(maps:get("mnames", C, nil), Lbl, Lbl)), "iv", Iv), "lmap", xcb_index_labels(Iv, 0, #{})), "spmod", Spmod), "almap", Almap), "altop", Altop),
    C2 = al_put(al_put(al_put(al_put(al_put(al_put(C1, "jtbls", case (xav_list_len(Ent) > 5) of
    true -> al_nth(5, Ent);
    false -> nil
end), "states", al_put(#{}, 0, St)), "leq", #{}), "work", [0]), "exit", nil), "check", nil),
    C3 = xcb_work_loop(C2, 0),
    C4 = xcb_check_pass(C3),
    Ex = maps:get("exit", C4, nil),
    {values, xct_copy_keys(C4, C0, xcb_frame_keys()), Ex}.

%% Widen a register map for call contexts once a function has many contexts.
% -spec xcb_widen_map(xct_amap()) -> xct_amap().
xcb_widen_map(M) ->
    xav_list_fold(fun(Acc, K) -> al_put(Acc, K, xct_widen(maps:get(K, M, nil))) end, #{}, maps:keys(M)).

%% Per-round memo/replay key for MIR function lbl, entry alignment spmod, and entry register map regs.
% -spec xcb_call_key(string(), any(), xct_amap()) -> string().
xcb_call_key(Lbl, Spmod, Regs) ->
    (Lbl ++ "|" ++ case (Spmod =:= nil orelse Spmod =:= []) of
    true -> "u";
    false -> al_str(Spmod)
end ++ "|" ++ xcb_ser_map(Regs)).

%% Interprocedural call of MIR function lbl, memoized per round by entry rsp mod 16 and register context (see xct-call-fn).
%% Checks exact replay keys in rdone/inprog before widening; once a function reaches 16 contexts, unseen non-ABI
%% entry alignments widen to nil while ABI alignment 8 is preserved.
% -spec xcb_call_fn(xai_cfg_map(), string(), any(), any()) -> any().
xcb_call_fn(C, Lbl, St0, Spmod0) ->
    Key0 = xcb_call_key(Lbl, Spmod0, al_at(St0, 0)),
    case (maps:is_key(Key0, maps:get("rdone", C, nil)) orelse
        maps:is_key(Key0, maps:get("inprog", C, nil))) of
        true -> {values, C, maps:get(Key0, maps:get("memo", C, nil), nil)};
        false ->
            N = al_map_get_or(maps:get("nctx", C, nil), Lbl, 0),
            WidenP = (N >= case al_truthy(maps:get("rt-mode", C, nil)) of
    true -> 128;
    false -> 16
end),
            St = case al_truthy(WidenP) of
                true -> al_vec([xcb_widen_map(al_at(St0, 0)), al_at(St0, 1), al_at(St0, 2), #{}]);
                false -> St0
            end,
            Spmod = case (al_truthy(WidenP) andalso (not (Spmod0 =:= 8))) of
                true -> nil;
                false -> Spmod0
            end,
            Key = case al_truthy(WidenP) of
                true -> xcb_call_key(Lbl, Spmod, al_at(St, 0));
                false -> Key0
            end,
            case (al_truthy(WidenP) andalso
                (maps:is_key(Key, maps:get("rdone", C, nil)) orelse
                    maps:is_key(Key, maps:get("inprog", C, nil)))) of
                true -> {values, C, maps:get(Key, maps:get("memo", C, nil), nil)};
                false ->
                    {values, C2, Ex} = xcb_run_fn(
                        al_put(al_put(C, "nctx", al_put(maps:get("nctx", C, nil), Lbl, al_wrap((N + 1)))), "inprog", al_put(maps:get("inprog", C, nil), Key, true)),
                        Lbl,
                        St,
                        Spmod
                    ),
                    Old = maps:get(Key, maps:get("memo", C2, nil), nil),
                    C3 = case (maps:is_key(Key, maps:get("memo", C2, nil)) andalso (xcb_ser(Old) =:= xcb_ser(Ex))) of
                        true -> C2;
                        false -> al_put(C2, "mchg", true)
                    end,
                    {values, al_put(al_put(al_put(C3, "memo", al_put(maps:get("memo", C3, nil), Key, Ex)), "rdone", al_put(maps:get("rdone", C3, nil), Key, true)), "inprog", maps:remove(Key, maps:get("inprog", C3, nil))), Ex}
            end
    end.

%% Direct 61-bit stack-coordinate boundary self-test (overflow/underflow/span/rebase/BigInt) wired into --self-test.
% -spec xcb_coord_selftest_ok_p() -> boolean().
xcb_coord_selftest_ok_p() ->
    Fmin = -1152921504606846976,
    Fmax = 1152921504606846975,
    Fmax7 = 1152921504606846968,
    Big = 18446744073709551600,
    C0 = al_put(al_put(al_put(al_put(xcb_arch_ctx(xct_new_ctx(nil), "x64"), "check", true), "fn", "xfn_u"), "fnname", "xfn_u"), "iv", al_vec([])),
    StMin = xcb_set_sp(xcb_entry_state(nil, nil), Fmin),
    StMax7 = xcb_set_sp(xcb_entry_state(nil, nil), Fmax7),
    SpMin = xct_mk(nil, 0, 0, nil, nil, nil, Fmin),
    SpMax = xct_mk(nil, 0, 0, nil, nil, nil, Fmax),
    Sp0 = xct_mk(nil, 0, 0, nil, nil, nil, 0),
    VImmMin = xcb_so_imm(xcb_imm_add(SpMin, -16), SpMin, -16),
    VImmBig = xcb_so_imm(xcb_imm_add(Sp0, Big), Sp0, Big),
    VAsMin = xct_addsub(SpMin, xct_const(16), true),
    VAsMax = xct_addsub(SpMax, xct_const(1), nil),
    VAsRev = xct_addsub(xct_const(1), SpMax, nil),
    RbOvf = maps:get(3, xcb_rebase(al_put(#{}, 3, xct_mk(nil, 0, 0, nil, nil, nil, Fmax7)), 16, nil), nil),
    RbUnf = maps:get(3, xcb_rebase(al_put(#{}, 3, SpMin), -16, nil), nil),
    RbFlr = maps:get(3, xcb_rebase(al_put(#{}, 3, xct_mk(nil, 0, 0, nil, nil, nil, -8)), -32, -32), nil),
    RbOk = maps:get(3, xcb_rebase(al_put(#{}, 3, Sp0), -32, -32), nil),
    LdTop = xcb_stack_load(StMax7, Fmax7, Fmax7, 8, nil),
    case (xcb_fx_add(Fmin, 1) =:= -1152921504606846975) of
        true ->
            case al_null(xcb_fx_add(Fmax, 1)) of
                true ->
                    case al_null(xcb_fx_sub(Fmin, 1)) of
                        true ->
                            case al_null(xcb_fx_add(Big, 1)) of
                                true ->
                                    case al_null(xcb_span(Fmax7, 8)) of
                                        true ->
                                            case (xcb_span(Fmax7, 4) =:= [Fmax7]) of
                                                true ->
                                                    case (xcb_span(Fmin, 8) =:= [Fmin]) of
                                                        true ->
                                                            case al_null(xcb_span(Big, 8)) of
                                                                true ->
                                                                    case al_truthy(xct_s(LdTop)) of
                                                                        true ->
                                                                            case maps:is_key("unk", xct_rs(LdTop)) of
                                                                                true ->
                                                                                    case al_null(xct_so(VImmMin)) of
                                                                                        true ->
                                                                                            case maps:is_key("unk", xct_rs(VImmMin)) of
                                                                                                true ->
                                                                                                    case al_null(xct_so(VImmBig)) of
                                                                                                        true ->
                                                                                                            case maps:is_key("unk", xct_rs(VImmBig)) of
                                                                                                                true ->
                                                                                                                    case al_null(xct_so(VAsMin)) of
                                                                                                                        true ->
                                                                                                                            case maps:is_key("unk", xct_rs(VAsMin)) of
                                                                                                                                true ->
                                                                                                                                    case al_null(xct_so(VAsMax)) of
                                                                                                                                        true ->
                                                                                                                                            case maps:is_key("unk", xct_rs(VAsMax)) of
                                                                                                                                                true ->
                                                                                                                                                    case al_null(xct_so(VAsRev)) of
                                                                                                                                                        true ->
                                                                                                                                                            case maps:is_key("unk", xct_rs(VAsRev)) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_null(xct_so(RbOvf)) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case maps:is_key("unk", xct_rs(RbOvf)) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_null(xct_so(RbUnf)) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case maps:is_key("unk", xct_rs(RbUnf)) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case al_null(xct_so(RbFlr)) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            case maps:is_key("unk", xct_rs(RbFlr)) of
                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                    case (xct_so(RbOk) =:= -32) of
                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                            case al_truthy(xcb_coord_step_selftest_ok_p(C0, StMin, StMax7, Fmin)) of
                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                    xcb_unop_selftest_ok_p();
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

%% Direct unit checks for l.tag (unaligned secret pointer + invalid immediate 0/7/arity) and l.fix.word without tag0.
% local
% -spec xcb_unop_selftest_ok_p() -> boolean().
xcb_unop_selftest_ok_p() ->
    Rs = al_put(#{}, "r0", true),
    C0 = al_put(al_put(al_put(al_put(al_put(al_put(al_put(al_put(xct_new_ctx(nil), "check", true), "fn", "u"), "blk", "e"), "vals", al_put(al_put(al_put(#{}, "pu", xct_mk(true, 0, 0, nil, nil, Rs, nil)), "pa", xct_with_po(xct_mk(nil, 7, 0, nil, nil, Rs, nil), 0)), "ks", xct_sec())), "loc", #{}), "cdefs", #{}), "facts", #{}), "tys", #{}),
    C1 = xct_eval_unop(C0, "l.tag", "vu", [pu, [i, 1]], nil),
    Vu = maps:get("vu", maps:get("vals", C1, nil), nil),
    C2 = xct_eval_unop(C0, "l.tag", "va", [pa, [i, 5]], nil),
    Va = maps:get("va", maps:get("vals", C2, nil), nil),
    C3 = xct_eval_unop(C0, "l.tag", "vb0", [pa, [i, 0]], nil),
    C4 = xct_eval_unop(C0, "l.tag", "vb7", [pa, [i, 7]], nil),
    C5 = xct_eval_unop(C0, "l.tag", "vba", [pa], nil),
    C6 = xct_eval_unop(C0, "l.fix.word", "fw0", [ks], nil),
    Fw0 = maps:get("fw0", maps:get("vals", C6, nil), nil),
    C7 = xct_eval_unop(C0, "l.fix.word", "fw1", [ks], [[attr, tag0, true]]),
    case (not (Vu =:= nil orelse Vu =:= [])) of
        true ->
            case al_truthy(xct_s(Vu)) of
                true ->
                    case (xct_low3(Vu) =:= -1) of
                        true ->
                            case maps:is_key("r0", xct_rs(Vu)) of
                                true ->
                                    case (not (Va =:= nil orelse Va =:= [])) of
                                        true ->
                                            case (not al_truthy(xct_s(Va))) of
                                                true ->
                                                    case (xct_low3(Va) =:= 5) of
                                                        true ->
                                                            case (xct_po(Va) =:= 5) of
                                                                true ->
                                                                    case al_pairp(maps:get("viol", C3, nil)) of
                                                                        true ->
                                                                            case al_pairp(maps:get("viol", C4, nil)) of
                                                                                true ->
                                                                                    case al_pairp(maps:get("viol", C5, nil)) of
                                                                                        true ->
                                                                                            case (not (Fw0 =:= nil orelse Fw0 =:= [])) of
                                                                                                true ->
                                                                                                    case al_truthy(xct_s(Fw0)) of
                                                                                                        true ->
                                                                                                            ((xct_low3(Fw0) =:= 0) andalso
                                                                                                                al_null(maps:get("fw0", maps:get("loc", C6, nil), nil)) andalso
                                                                                                                (maps:get("fw1", maps:get("loc", C7, nil), nil) =:= "ks"));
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

%% Step-level 61-bit coordinate fail-closed unit checks for store, load, push/pop, rsp ALU/lea/align, and call/user-call.
% local
% -spec xcb_coord_step_selftest_ok_p(xai_cfg_map(), any(), any(), integer()) -> boolean().
xcb_coord_step_selftest_ok_p(C0, StMin, StMax7, Fmin) ->
    StMinR6 = xcb_set(StMin, 6, xct_const(16)),
    StMax7R6 = xcb_set(StMax7, 6, xct_const(0)),
    {values, Cs, _S} = xcb_store_vn(C0, StMax7, 4, -1, 0, 8, xct_sec(), nil, 0),
    {values, Cl, Vl} = xcb_load(C0, StMax7, 4, -1, 8, 8, nil, 0),
    {values, Cp, _S1, _C1, _T1} = xcb_step_stack(C0, StMin, [18, 0], 0),
    {values, Co, _S2, _C2, _T2} = xcb_step_stack(C0, StMax7, [19, 0], 0),
    {values, Cr, _S3, _C3, _T3} = xcb_step_rsp(C0, StMin, [12, 4, 16], 0),
    {values, Ca, _S4, _C4, _T4} = xcb_step_rsp(C0, StMin, [31, 4, -16], 0),
    {values, Cm, _S5, _C5, _T5} = xcb_step_mov(C0, StMin, [14, 4, 4, -16], 0),
    {values, Cx, _S6, _C6, _T6} = xcb_step_mov(C0, StMax7R6, [148, 4, 4, 6, 0, 16], 0),
    {values, Cd, _S7, _C7, _T7} = xcb_step_alu(C0, StMinR6, [24, 4, 6], 0),
    {values, Cc, _S8, _C8, _T8} = xcb_step_call(C0, StMin, [9, "xfn_u"], 0),
    {values, Cu, _S9} = xcb_user_call(C0, StMin, "xfn_u", Fmin, nil, 0),
    case al_pairp(maps:get("viol", Cs, nil)) of
        true ->
            case al_pairp(maps:get("viol", Cl, nil)) of
                true ->
                    case al_truthy(xct_s(Vl)) of
                        true ->
                            (al_pairp(maps:get("viol", Cp, nil)) andalso
                                al_pairp(maps:get("viol", Co, nil)) andalso
                                al_pairp(maps:get("viol", Cr, nil)) andalso
                                al_pairp(maps:get("viol", Ca, nil)) andalso
                                al_pairp(maps:get("viol", Cm, nil)) andalso
                                al_pairp(maps:get("viol", Cx, nil)) andalso
                                al_pairp(maps:get("viol", Cd, nil)) andalso
                                al_pairp(maps:get("viol", Cc, nil)) andalso
                                al_pairp(maps:get("viol", Cu, nil)));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Run Level B rounds until the region store, TCB map and call summaries are stable (bounded).
% -spec xcb_rounds(xai_cfg_map(), string(), any(), integer()) -> xai_cfg_map().
xcb_rounds(C, Lbl, St, N) ->
    Sv = al_map_get_or(C, "sver", 0),
    Gs0 = xcb_ser_map(maps:get("gs", C, nil)),
    C1 = al_put(al_put(al_put(al_put(al_put(al_put(C, "viol", nil), "vseen", #{}), "rdone", #{}), "mchg", nil), "inprog", #{}), "nctx", #{}),
    {values, C2, Ex} = xcb_call_fn(C1, Lbl, St, maps:get("spmod", C1, nil)),
    case ((not al_truthy(maps:get("mchg", C2, nil))) andalso
        (Sv =:= al_map_get_or(C2, "sver", 0)) andalso
        (Gs0 =:= xcb_ser_map(maps:get("gs", C2, nil)))) of
        true -> xct_noret_check(C2, ("[B] " ++ Lbl), Ex);
        false -> case (N > 40) of
            true -> al_put(C2, "viol", al_cons(("[B] " ++ Lbl ++ ": interprocedural taint rounds did not converge (fail closed)"), maps:get("viol", C2, nil)));
            false -> xcb_rounds(C2, Lbl, St, al_wrap((N + 1)))
        end
    end.

%% True when AIR-L parameter descriptor p has floating-point type f64 or f32 (passed in xmm/v registers).
% -spec xcb_fp_param_p(any()) -> boolean().
xcb_fp_param_p(P) ->
    Ty = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
        true -> xav_air_type_str(al_nth(1, P));
        false -> "unknown"
    end,
    ((Ty =:= "f64") orelse (Ty =:= "f32")).

%% Bind argument values into GPRs (grs) and FP registers (frs) according to AIR-L parameter types ps
%% (or positionally into grs when ps is nil, for raw MIR tests without AIR-L).
% -spec xcb_bind_typed_args(xct_amap(), list(), list(), any(), list()) -> xct_amap().
xcb_bind_typed_args(Regs, Grs, Frs, Ps, Avs) ->
    case (Avs =:= nil orelse Avs =:= []) of
        true -> Regs;
        false -> case ((is_list(Ps) andalso Ps =/= []) andalso al_truthy(xcb_fp_param_p(al_car(Ps)))) of
            true -> case (Frs =:= nil orelse Frs =:= []) of
                true -> Regs;
                false ->
                    xcb_bind_typed_args(
                        al_put(Regs, al_car(Frs), al_car(Avs)),
                        Grs,
                        al_cdr(Frs),
                        al_cdr(Ps),
                        al_cdr(Avs)
                    )
            end;
            false -> case (Grs =:= nil orelse Grs =:= []) of
                true -> Regs;
                false -> xcb_bind_typed_args(
                    al_put(Regs, al_car(Grs), al_car(Avs)),
                    al_cdr(Grs),
                    Frs,
                    case (is_list(Ps) andalso Ps =/= []) of
                        true -> al_cdr(Ps);
                        false -> nil
                    end,
                    al_cdr(Avs)
                )
            end
        end
    end.

%% True when any parameter in ps has type f64/f32 and exceeds the register-passed FP or GPR argument count.
% -spec xcb_mixed_overflow_p(any(), integer(), integer(), integer()) -> boolean().
xcb_mixed_overflow_p(Ps, Nreg, Ng, Nf) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> ((Nf > 8) orelse ((Nf > 0) andalso (Ng > Nreg)));
        false -> case al_truthy(xcb_fp_param_p(al_car(Ps))) of
            true -> xcb_mixed_overflow_p(al_cdr(Ps), Nreg, Ng, al_wrap((Nf + 1)));
            false -> xcb_mixed_overflow_p(al_cdr(Ps), Nreg, al_wrap((Ng + 1)), Nf)
        end
    end.

%% Entry register file: integer arguments in rdi..r9 and FP arguments in xmm0..xmm7 (keys 16..23) according to AIR-L
%% parameter types (positional GPRs when ps is nil), r12 pinned heap, every other register and ymm upper lane public,
%% rsp at offset 0, caller-owned RFLAGS start secret/undefined, "tcself" (gs:[0] holds the TCB address) and empty "sbfree".
% -spec xcb_entry_state(list(), any()) -> any().
xcb_entry_state(Avs, Ps) ->
    Regs0 = xav_list_fold(
        fun(Acc, R) -> al_put(Acc, R, xct_pub()) end,
        #{},
        [
            0,
            1,
            2,
            3,
            5,
            6,
            7,
            8,
            9,
            10,
            11,
            12,
            13,
            14,
            15,
            16,
            17,
            18,
            19,
            20,
            21,
            22,
            23,
            24,
            25,
            26,
            27,
            28,
            29,
            30,
            31
        ]
    ),
    Regs = xcb_entry_yh_loop(0, Regs0),
    Argr = [7, 6, 2, 1, 8, 9],
    Fpr = [16, 17, 18, 19, 20, 21, 22, 23],
    Regs2 = xcb_bind_typed_args(Regs, Argr, Fpr, Ps, Avs),
    al_vec([
        al_put(al_put(al_put(al_put(Regs2, 12, xct_hp_entry_av()), 4, xct_mk(nil, 0, 0, nil, nil, nil, 0)), "tcself", xca_tc_av()), "sbfree", xcb_sbfree0()),
        al_vec([true, nil, nil]),
        #{},
        #{}
    ]).

%% Seed public upper 128-bit lanes "yh0".."yh15" for ymm0..ymm15 in the x86-64 entry register map.
% -spec xcb_entry_yh_loop(integer(), xct_amap()) -> xct_amap().
xcb_entry_yh_loop(K, M) ->
    case (K >= 16) of
        true -> M;
        false -> xcb_entry_yh_loop(al_wrap((K + 1)), al_put(M, xcb_yh_key(K), xct_pub()))
    end.

%% Place argument values into argument registers.
% -spec xcb_bind_arg_regs(xct_amap(), list(), list()) -> xct_amap().
xcb_bind_arg_regs(Regs, Rs, Avs) ->
    case ((Rs =:= nil orelse Rs =:= []) orelse (Avs =:= nil orelse Avs =:= [])) of
        true -> Regs;
        false -> xcb_bind_arg_regs(al_put(Regs, al_car(Rs), al_car(Avs)), al_cdr(Rs), al_cdr(Avs))
    end.

%% Index MIR entries by label and map labels to AIR-L function names by position: (values mfns mnames labels).
% -spec xcb_index_mir(list(), list(), xai_cfg_map(), xai_cfg_map(), list()) -> any().
xcb_index_mir(Mir, Lnames, M, Nm, Labels) ->
    case (Mir =:= nil orelse Mir =:= []) of
        true -> {values, M, Nm, lists:reverse(Labels)};
        false ->
            E = al_car(Mir),
            Lbl = case (is_list(E) andalso E =/= []) of
                true -> al_nth(0, E);
                false -> nil
            end,
            case (not is_list(Lbl)) of
                true ->
                    xcb_index_mir(
                        al_cdr(Mir),
                        case (is_list(Lnames) andalso Lnames =/= []) of
                            true -> al_cdr(Lnames);
                            false -> nil
                        end,
                        M,
                        Nm,
                        Labels
                    );
                false ->
                    xcb_index_mir(
                        al_cdr(Mir),
                        case (is_list(Lnames) andalso Lnames =/= []) of
                            true -> al_cdr(Lnames);
                            false -> nil
                        end,
                        al_put(M, Lbl, E),
                        case (is_list(Lnames) andalso Lnames =/= []) of
                            true -> al_put(Nm, Lbl, al_car(Lnames));
                            false -> Nm
                        end,
                        al_cons(Lbl, Labels)
                    )
            end
    end.

%% Validate one secondary (non-entry) instruction label against the structural verifier's local-label admission rules.
% local
% -spec xcb_admit_sec_lbl_err(string(), integer(), any(), string()) -> string() | nil.
xcb_admit_sec_lbl_err(Fn, Idx, L, Arch) ->
    case al_truthy(fixnump(L)) of
        true -> nil;
        false -> case (not (is_list(L) andalso (al_len(L) > 0))) of
            true -> (Fn ++ "@" ++ al_str(Idx) ++ ": malformed MIR label definition");
            false -> case al_truthy(xav_str_starts_with_p(L, "rt_")) of
                true -> (Fn ++ "@" ++ al_str(Idx) ++ ": forbidden rt_* label definition in MIR: " ++ L);
                false -> case al_truthy(xav_amir_rt_reserved_lbl_p(L)) of
                    true -> (Fn ++ "@" ++ al_str(Idx) ++ ": forbidden label definition in a runtime-reserved namespace: " ++ L);
                    false -> case al_truthy(xav_str_contains_p(L, "#")) of
                        true -> (Fn ++ "@" ++ al_str(Idx) ++ ": forbidden label definition outside local code namespaces: " ++ L);
                        false -> case (Arch =:= "a64") of
                            true -> case al_truthy(xav_a64_local_lbl_p(L)) of
                                true -> nil;
                                false -> (Fn ++ "@" ++ al_str(Idx) ++ ": forbidden label definition outside local code namespaces: " ++ L)
                            end;
                            false -> case al_truthy(xav_amir_text_lbl_ok_p(L, nil)) of
                                true -> nil;
                                false -> (Fn ++ "@" ++ al_str(Idx) ++ ": forbidden label definition outside local code namespaces: " ++ L)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Validate all label definitions in one MIR function's instruction stream and record string labels into mlbls.
%% Returns (values ok-p err owners mlbls).
% local
% -spec xcb_admit_inst_lbls(any(), integer(), integer(), string(), string(), xai_str_set(), xai_str_str_map(), xai_str_set()) -> any().
xcb_admit_inst_lbls(Insts, Idx, EntryIdx, Fn, Arch, FnSeen, Owners, Mlbls) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> {values, true, nil, Owners, Mlbls};
        false ->
            Ins = al_car(Insts),
            X64Lbl = ((is_list(Ins) andalso Ins =/= []) andalso is_number(al_car(Ins)) andalso (al_car(Ins) =:= 0)),
            A64Lbl = ((is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= lbl)),
            case (not (al_truthy(X64Lbl) orelse al_truthy(A64Lbl))) of
                true -> xcb_admit_inst_lbls(al_cdr(Insts), al_wrap((Idx + 1)), EntryIdx, Fn, Arch, FnSeen, Owners, Mlbls);
                false -> case al_truthy(case (Arch =:= "a64") of
                    true -> X64Lbl;
                    false -> A64Lbl
                end) of
                    true -> {values, nil, (Fn ++ "@" ++ al_str(Idx) ++ ": mismatched MIR label opcode for " ++ Arch), Owners, Mlbls};
                    false -> case (not ((xav_list_len(Ins) =:= 2) andalso al_truthy(xav_lbl_operand_ok_p(al_nth(1, Ins))))) of
                        true -> {values, nil, (Fn ++ "@" ++ al_str(Idx) ++ ": malformed MIR label definition"), Owners, Mlbls};
                        false -> L = al_nth(1, Ins),
                        K = xav_lbl_key(L),
                        case (Idx =:= EntryIdx) of
                            true ->
                                xcb_admit_inst_lbls(
                                    al_cdr(Insts),
                                    al_wrap((Idx + 1)),
                                    EntryIdx,
                                    Fn,
                                    Arch,
                                    al_put(FnSeen, K, true),
                                    Owners,
                                    Mlbls
                                );
                            false ->
                                Se = xcb_admit_sec_lbl_err(Fn, Idx, L, Arch),
                                case (not (Se =:= nil orelse Se =:= [])) of
                                    true -> {values, nil, Se, Owners, Mlbls};
                                    false -> case maps:is_key(K, FnSeen) of
                                        true -> {values, nil, (Fn ++ "@" ++ al_str(Idx) ++ ": duplicate label definition " ++ al_str(L)), Owners, Mlbls};
                                        false -> case maps:is_key(K, Owners) of
                                            true -> {values, nil, (Fn ++ "@" ++ al_str(Idx) ++ ": duplicate MIR label definition " ++ al_str(L) ++ " (already defined by " ++ maps:get(K, Owners, nil) ++ ")"), Owners, Mlbls};
                                            false -> xcb_admit_inst_lbls(
                                                al_cdr(Insts),
                                                al_wrap((Idx + 1)),
                                                EntryIdx,
                                                Fn,
                                                Arch,
                                                al_put(FnSeen, K, true),
                                                al_put(Owners, K, Fn),
                                                case is_list(L) of
                                                    true -> al_put(Mlbls, L, true);
                                                    false -> Mlbls
                                                end
                                            )
                                        end
                                    end
                                end
                        end
                    end
                end
            end
    end.

%% Validate optional jump-table metadata labels in a MIR function entry (must be unique xjtbl_* names, never rt_*).
% local
% -spec xcb_admit_jtbls(any(), string(), xai_str_str_map(), xai_str_set()) -> any().
xcb_admit_jtbls(Jtbls, Fn, Owners, Mlbls) ->
    case (Jtbls =:= nil orelse Jtbls =:= []) of
        true -> {values, true, nil, Owners, Mlbls};
        false -> case (not (is_list(Jtbls) andalso Jtbls =/= [])) of
            true -> {values, nil, (Fn ++ ": malformed MIR jump-table metadata"), Owners, Mlbls};
            false -> Jt = al_car(Jtbls),
            case (not ((is_list(Jt) andalso Jt =/= []) andalso
                (xav_list_len(Jt) >= 2) andalso
                is_list(al_car(Jt)) andalso
                (al_len(al_car(Jt)) > 0))) of
                true -> {values, nil, (Fn ++ ": malformed MIR jump-table entry"), Owners, Mlbls};
                false -> case al_truthy(xav_str_starts_with_p(al_car(Jt), "rt_")) of
                    true -> {values, nil, (Fn ++ ": forbidden rt_* jump-table label in MIR: " ++ al_car(Jt)), Owners, Mlbls};
                    false -> case (not al_truthy(xav_str_starts_with_p(al_car(Jt), "xjtbl_"))) of
                        true -> {values, nil, (Fn ++ ": forbidden MIR jump-table label outside xjtbl_ namespace: " ++ al_car(Jt)), Owners, Mlbls};
                        false -> case maps:is_key(al_car(Jt), Owners) of
                            true -> {values, nil, (Fn ++ ": duplicate MIR label definition " ++ al_car(Jt) ++ " (already defined by " ++ maps:get(al_car(Jt), Owners, nil) ++ ")"), Owners, Mlbls};
                            false -> xcb_admit_jtbls(al_cdr(Jtbls), Fn, al_put(Owners, al_car(Jt), Fn), al_put(Mlbls, al_car(Jt), true))
                        end
                    end
                end
            end
        end
    end.

%% Validate entry and secondary label definitions across every MIR function in mir: (values ok-p err mlbls).
% local
% -spec xcb_admit_mir_loop(any(), string(), boolean(), xai_str_str_map(), xai_str_set()) -> any().
xcb_admit_mir_loop(Mir, Arch, RtMode, Owners, Mlbls) ->
    case (Mir =:= nil orelse Mir =:= []) of
        true -> {values, true, nil, Mlbls};
        false ->
            E = al_car(Mir),
            case (not ((is_list(E) andalso E =/= []) andalso
                (xav_list_len(E) >= 5) andalso
                is_list(al_nth(0, E)) andalso
                (al_len(al_nth(0, E)) > 0) andalso
                al_pairp(al_nth(4, E)) andalso
                (xav_list_len(al_nth(4, E)) > 0))) of
                true -> {values, nil, "malformed MIR function entry", Mlbls};
                false ->
                    Fn = al_nth(0, E),
                    Insts = al_nth(4, E),
                    Jtbls = case (xav_list_len(E) > 5) of
                        true -> al_nth(5, E);
                        false -> nil
                    end,
                    I0 = al_car(Insts),
                    HasAlign = case (is_list(I0) andalso I0 =/= []) of
                        true ->
                            case al_pairp(al_cdr(Insts)) of
                                true ->
                                    case (Arch =:= "a64") of
                                        true -> (al_car(I0) =:= align32);
                                        false -> (is_number(al_car(I0)) andalso ((al_car(I0) =:= 191) orelse (al_car(I0) =:= 267)))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    EntryIdx = case al_truthy(HasAlign) of
                        true -> 1;
                        false -> 0
                    end,
                    EntryIns = case al_truthy(HasAlign) of
                        true -> al_car(al_cdr(Insts));
                        false -> I0
                    end,
                    EntryOk = case (is_list(EntryIns) andalso EntryIns =/= []) of
                        true ->
                            case (xav_list_len(EntryIns) =:= 2) of
                                true ->
                                    case al_truthy(case (Arch =:= "a64") of
                                        true -> (al_car(EntryIns) =:= lbl);
                                        false -> (is_number(al_car(EntryIns)) andalso (al_car(EntryIns) =:= 0))
                                    end) of
                                        true ->
                                            (al_nth(1, EntryIns) =:= Fn);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    case ((not al_truthy(RtMode)) andalso al_truthy(xav_str_starts_with_p(Fn, "rt_"))) of
                        true -> {values, nil, ("forbidden rt_* function label in MIR: " ++ Fn), Mlbls};
                        false -> case (al_truthy(xav_amir_rt_reserved_lbl_p(Fn)) orelse al_truthy(xav_amir_rt_tramp_code_lbl_p(Fn))) of
                            true -> {values, nil, ("forbidden reserved function label in MIR: " ++ Fn), Mlbls};
                            false -> case ((not al_truthy(RtMode)) andalso (not al_truthy(xav_a64_fn_lbl_ok_p(Fn, nil)))) of
                                true -> {values, nil, ("forbidden MIR function label outside user code namespaces: " ++ Fn), Mlbls};
                                false -> case (al_truthy(RtMode) andalso
                                    (not al_truthy(xav_str_starts_with_p(Fn, "rt_"))) andalso
                                    (not al_truthy(xav_a64_fn_lbl_ok_p(Fn, nil)))) of
                                    true -> {values, nil, ("forbidden MIR function label outside user/rt_ namespaces: " ++ Fn), Mlbls};
                                    false -> case maps:is_key(Fn, Owners) of
                                        true -> {values, nil, ("duplicate MIR function label: " ++ Fn), Mlbls};
                                        false -> case (not al_truthy(EntryOk)) of
                                            true -> {values, nil, (Fn ++ ": MIR function must start with its entry label"), Mlbls};
                                            false -> {values, Ok1, Err1, Owners1, Mlbls1} = xcb_admit_inst_lbls(
                                                Insts,
                                                0,
                                                EntryIdx,
                                                Fn,
                                                Arch,
                                                #{},
                                                al_put(Owners, Fn, Fn),
                                                al_put(Mlbls, Fn, true)
                                            ),
                                            case (Ok1 =:= nil orelse Ok1 =:= []) of
                                                true -> {values, nil, Err1, Mlbls1};
                                                false ->
                                                    {values, Ok2, Err2, Owners2, Mlbls2} = xcb_admit_jtbls(Jtbls, Fn, Owners1, Mlbls1),
                                                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                                                        true -> {values, nil, Err2, Mlbls2};
                                                        false -> xcb_admit_mir_loop(al_cdr(Mir), Arch, RtMode, Owners2, Mlbls2)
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

%% Structural-verifier-aligned MIR label admission pre-pass over all functions in mir (`rt-mode` allows `rt_*` entries).
% -spec xcb_admit_mir_labels_opts(any(), string(), boolean()) -> any().
xcb_admit_mir_labels_opts(Mir, Arch, RtMode) ->
    case ((not (Mir =:= nil orelse Mir =:= [])) andalso (xav_list_len(Mir) < 0)) of
        true -> {values, nil, "malformed MIR function list", #{}};
        false -> xcb_admit_mir_loop(Mir, Arch, RtMode, #{}, #{})
    end.

%% Structural-verifier-aligned MIR label admission pre-pass over all functions in mir: rejects rt_*, reserved,
%% non-local secondary, and duplicate label definitions anywhere in the module, returning (values ok-p err mlbls).
% -spec xcb_admit_mir_labels(any(), string()) -> any().
xcb_admit_mir_labels(Mir, Arch) ->
    xcb_admit_mir_labels_opts(Mir, Arch, nil).

%% Level B entry point over a dump's MIR list with explicit `rt-mode`: (values ok-p message violations).
% -spec xcb_check_mir_opts(any(), list(), string(), list(), xct_amap(), list(), list(), string(), boolean()) -> any().
xcb_check_mir_opts(Lmod, Mir, Want, Idxs, Ovr, Declass, RtTbls, Arch, RtMode) ->
    {values, Okl, Lerr, Mlbls} = xcb_admit_mir_labels_opts(Mir, Arch, RtMode),
    case (Okl =:= nil orelse Okl =:= []) of
        true -> {values, nil, Lerr, nil};
        false ->
            {values, Okf, Fns, Lnames, Errf} = xct_index_funcs(
                case (is_list(Lmod) andalso Lmod =/= []) of
                    true -> al_cdr(Lmod);
                    false -> nil
                end,
                #{},
                nil
            ),
            {values, Mfns, Mnames, Labels} = xcb_index_mir(
                Mir,
                case al_truthy(Okf) of
                    true -> Lnames;
                    false -> nil
                end,
                #{},
                #{},
                nil
            ),
            {values, ByAir, Rerr} = case (al_truthy(Okf) andalso (not (Lnames =:= nil orelse Lnames =:= []))) of
                true -> xct_resolve_name(Lnames, Want);
                false -> {values, nil, nil}
            end,
            Lbl = case maps:is_key(Want, Mfns) of
                true -> Want;
                false -> case (ByAir =:= nil orelse ByAir =:= []) of
                    true -> nil;
                    false -> xav_list_fold(
                        fun(Acc, L) -> case (maps:get(L, Mnames, nil) =:= ByAir) of
                                true -> L;
                                false -> Acc
                            end end,
                        nil,
                        Labels
                    )
                end
            end,
            F = case (ByAir =:= nil orelse ByAir =:= []) of
                true -> nil;
                false -> maps:get(ByAir, Fns, nil)
            end,
            Kinds = case (F =:= nil orelse F =:= []) of
                true -> xcb_raw_kinds(Idxs);
                false -> lists:reverse(xav_list_fold(fun(Acc_1, P) -> al_cons(xct_param_kind(P), Acc_1) end, nil, al_nth(2, F)))
            end,
            case (Lbl =:= nil orelse Lbl =:= []) of
                true -> {values, nil, case (Rerr =:= nil orelse Rerr =:= []) of
    true -> ("MIR function not found: " ++ Want);
    false -> Rerr
end, nil};
                false -> case ((not (ByAir =:= nil orelse ByAir =:= [])) andalso
                    (not (xav_list_len(Labels) =:= xav_list_len(Lnames)))) of
                    true -> {values, nil, ("AIR-L/MIR function count mismatch (" ++ al_str(xav_list_len(Lnames)) ++ " vs " ++ al_str(xav_list_len(Labels)) ++ "): cannot map " ++ Want ++ " to its MIR label"), nil};
                    false -> case ((not (F =:= nil orelse F =:= [])) andalso
                        al_truthy(xcb_mixed_overflow_p(al_nth(2, F), xcb_nreg(Arch), 0, 0))) of
                        true -> {values, nil, (Want ++ ": mixed FP/GPR signature overflows register arguments (not modeled at Level B)"), nil};
                        false -> case (al_truthy(xav_list_any_p(fun(I) -> (I >= xcb_nreg(Arch)) end, Idxs)) andalso
                            ((F =:= nil orelse F =:= []) orelse (not al_truthy(xcb_gpr_params_p(al_nth(2, F)))))) of
                            true -> {values, nil, (Want ++ ": secret parameter index >= " ++ al_str(xcb_nreg(Arch)) ++ " without integer-only AIR-L parameters (stack-passed arguments are not modeled at Level B)"), nil};
                            false -> case al_truthy(xav_list_any_p(fun(I_1) -> (I_1 >= xav_list_len(Kinds)) end, Idxs)) of
                                true -> {values, nil, (Want ++ ": secret parameter index out of range"), nil};
                                false -> C0 = xct_hp_init(
                                    xcb_arch_ctx(
                                        al_put(al_put(al_put(al_put(al_put(al_put(al_put(xct_new_ctx(Declass), "rt-mode", RtMode), "afns", case al_truthy(Okf) of
                                            true -> Fns;
                                            false -> #{}
                                        end), "mfns", Mfns), "mnames", Mnames), "mlbls", Mlbls), "rt", RtTbls), "gs", #{}),
                                        Arch
                                    )
                                ),
                                Ps = case (F =:= nil orelse F =:= []) of
                                    true -> nil;
                                    false -> al_nth(2, F)
                                end,
                                {values, C1a, Avs} = xct_entry_args_loop(C0, Kinds, 0, Idxs, Ovr, nil),
                                C1 = xcb_seed_extra_args(C1a, Avs, 0, xcb_nreg(Arch)),
                                Est = case (Arch =:= "a64") of
                                    true -> xca_entry_state(Avs, Ps);
                                    false -> xcb_entry_state(Avs, Ps)
                                end,
                                Viols = lists:reverse(maps:get("viol", xcb_rounds(C1, Lbl, xcb_seed_tc_args(Est, Avs, 0, xcb_nreg(Arch)), 0), nil)),
                                {values, (Viols =:= nil orelse Viols =:= []), case (Viols =:= nil orelse Viols =:= []) of
    true -> "OK";
    false -> al_car(Viols)
end, Viols}
                            end
                        end
                    end
                end
            end
    end.

%% Level B entry point over a dump's MIR list: (values ok-p message violations).
% -spec xcb_check_mir(any(), list(), string(), list(), xct_amap(), list(), list(), string()) -> any().
xcb_check_mir(Lmod, Mir, Want, Idxs, Ovr, Declass, RtTbls, Arch) ->
    xcb_check_mir_opts(Lmod, Mir, Want, Idxs, Ovr, Declass, RtTbls, Arch, nil).

%% Number of register-passed integer arguments: six on x86-64 (rdi..r9), eight on AArch64 (x0..x7).
% -spec xcb_nreg(string()) -> integer().
xcb_nreg(Arch) ->
    case (Arch =:= "a64") of
        true -> 8;
        false -> 6
    end.

%% True when every AIR-L parameter travels in a general-purpose register or extra-argument word (val, i64 or ptr),
%% so argument i >= nreg sits at extra-argument index i - nreg (FP/SIMD parameters use their own registers).
% -spec xcb_gpr_params_p(any()) -> boolean().
xcb_gpr_params_p(Ps) ->
    xav_list_all_p(
        fun(P) -> Ty = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true -> xav_air_type_str(al_nth(1, P));
                false -> "unknown"
            end,
            ((Ty =:= "val") orelse (Ty =:= "i64") orelse (Ty =:= "ptr")) end,
        Ps
    ).

%% Seed the entry function's arguments past the register limit into the thread-context extra-argument words
%% gs:[512 + 8 (i - nreg)], where the caller stores them (boxed) and the callee prologue reloads them.
% -spec xcb_seed_extra_args(xai_cfg_map(), list(), integer(), integer()) -> xai_cfg_map().
xcb_seed_extra_args(C, Avs, I, Nreg) ->
    case (Avs =:= nil orelse Avs =:= []) of
        true -> C;
        false -> case (I < Nreg) of
            true -> xcb_seed_extra_args(C, al_cdr(Avs), al_wrap((I + 1)), Nreg);
            false -> xcb_seed_extra_args(
                al_put(C, "gs", al_put(maps:get("gs", C, nil), al_wrap((512 + al_wrap((8 * al_wrap((I - Nreg)))))), al_car(Avs))),
                al_cdr(Avs),
                al_wrap((I + 1)),
                Nreg
            )
        end
    end.

%% Record the target architecture in a Level B context: AArch64 keys sp as register 31 and V0..V31 as 32..63;
%% x86-64 seeds top-level SysV entry alignment rsp == 8 mod 16 in "spmod".
% -spec xcb_arch_ctx(xai_cfg_map(), string()) -> xai_cfg_map().
xcb_arch_ctx(C, Arch) ->
    case (Arch =:= "a64") of
        true -> al_put(al_put(al_put(C, "arch", "a64"), "spreg", 31), "nregs", 64);
        false -> al_put(al_put(C, "arch", "x64"), "spmod", 8)
    end.

%% Decimal value of the digit string s from i, returning nil on 61-bit fixnum overflow so callers fail closed.
% -spec xcb_digits(string(), integer(), integer()) -> integer() | nil.
xcb_digits(S, I, Acc) ->
    case (I >= al_len(S)) of
        true -> Acc;
        false ->
            D = al_wrap((al_at(S, I) - 48)),
            case ((Acc > 115292150460684697) orelse ((Acc =:= 115292150460684697) andalso (D > 5))) of
                true -> nil;
                false -> xcb_digits(S, al_wrap((I + 1)), al_wrap((al_wrap((Acc * 10)) + D)))
            end
    end.

%% Parameter kinds for a MIR-only check: raw scalars up to the largest secret index.
% -spec xcb_raw_kinds(list()) -> xai_str_list().
xcb_raw_kinds(Idxs) ->
    Mx = xav_list_fold(
        fun(Acc, I) -> case (I > Acc) of
                true -> I;
                false -> Acc
            end end,
        -1,
        Idxs
    ),
    xcb_raw_kinds_loop(al_wrap((Mx + 1)), nil).

%% n copies of "raw".
% -spec xcb_raw_kinds_loop(integer(), xai_str_list()) -> xai_str_list().
xcb_raw_kinds_loop(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xcb_raw_kinds_loop(al_wrap((N - 1)), al_cons("raw", Acc))
    end.

%% Read and parse a dump file into its single top-level form: (values ok form err).
% !caps: (!fs-ro !try)
% -spec xcb_read_dump(string()) -> any().
xcb_read_dump(Path) ->
    case (not al_truthy(xav_file_exists_p(Path))) of
        true -> {values, nil, nil, ("dump file not found: " ++ Path)};
        false ->
            Rf = al_try(fun() -> read_file(Path) end),
            case (not ((is_tuple(Rf) andalso element(1, Rf) =:= al_vec) andalso (al_at(Rf, 0) =:= ok))) of
                true -> {values, nil, nil, ("cannot read " ++ Path)};
                false ->
                    Pr = al_try(fun() -> parse_lisp(al_at(Rf, 1)) end),
                    case (not ((is_tuple(Pr) andalso element(1, Pr) =:= al_vec) andalso (al_at(Pr, 0) =:= ok))) of
                        true -> {values, nil, nil, ("parse error in " ++ Path ++ ": " ++ al_str(al_at(Pr, 1)))};
                        false -> case (al_null(al_at(Pr, 1)) orelse (not al_null(al_cdr(al_at(Pr, 1))))) of
                            true -> {values, nil, nil, ("expected exactly one form in " ++ Path)};
                            false -> {values, true, al_car(al_at(Pr, 1)), nil}
                        end
                    end
            end
    end.

%% Split a dump form into (values ok lmod mir err arch): an x86-64 (xa-air-mir-dump ...), an AArch64
%% (xa-air-a64-mir-dump ...) or a bare (air-module ...); arch is "x64" or "a64" and selects the Level B MIR model. A
%% `-v2` root (xav-mir-dump-root-info) must carry the evidence element on every entry, which is then stripped.
xcb_split_dump(Form) ->
    Ri = case (is_list(Form) andalso Form =/= []) of
        true -> xav_mir_dump_root_info(al_car(Form));
        false -> nil
    end,
    case (not (is_list(Form) andalso Form =/= [])) of
        true -> {values, nil, nil, nil, "dump root must be a list", "x64"};
        false -> case (xav_air_id(al_car(Form)) =:= "air-module") of
            true -> {values, true, Form, nil, nil, "x64"};
            false -> case ((is_list(Ri) andalso Ri =/= []) andalso
                (al_car(Ri) =:= "x64") andalso
                (xav_list_len(Form) =:= 6)) of
                true -> {values, nil, nil, nil, "rt-air-v1 requires linked-image verification with --image", "x64"};
                false -> case ((is_list(Ri) andalso Ri =/= []) andalso al_truthy(xav_mir_dump_len_ok_p(Ri, Form))) of
                    true -> Ee = xav_mir_dump_ev_err(al_nth(1, Ri), al_nth(4, Form)),
                    case (Ee =:= nil orelse Ee =:= []) of
                        true -> {values, true, al_nth(3, Form), xav_mir_dump_strip_ev_fns(al_nth(4, Form)), nil, al_nth(0, Ri)};
                        false -> {values, nil, nil, nil, Ee, al_nth(0, Ri)}
                    end;
                    false -> {values, nil, nil, nil, "unknown dump head (expected xa-air-mir-dump, xa-air-a64-mir-dump or air-module)", "x64"}
                end
            end
        end
    end.

%% Check one spec against one parsed dump at the requested levels: (values ok-p report-lines). Runs structural AIR
%% type/dominance verification first whenever an AIR-L module is present (unless already verified by xcb-run-dump).
% -spec xcb_check_form(any(), string(), string(), string(), list(), list()) -> any().
xcb_check_form(Form, Spec, Tag, Level, Declass, RtTbls) ->
    xcb_check_form_pre(Form, Spec, Tag, Level, Declass, RtTbls, nil, nil, nil).

%% Core implementation of xcb-check-form; air-verified-p/air-err reuse one xav-air-verify-mod-ex run across specs of one dump.
% -spec xcb_check_form_pre(any(), string(), string(), string(), list(), list(), boolean(), any(), boolean()) -> any().
xcb_check_form_pre(Form, Spec, Tag, Level, Declass, RtTbls, AirVerifiedP, AirErr, RtMode) ->
    {values, Oks, Fname, Idxs, Ovr, Serr} = xct_parse_spec(Spec),
    {values, Okd, Lmod, Mir, Derr, Arch} = xcb_split_dump(Form),
    {values, Okv, Verr, _Nfv} = case al_truthy(AirVerifiedP) of
        true -> {values, (AirErr =:= nil orelse AirErr =:= []), case (AirErr =:= nil orelse AirErr =:= []) of
    true -> "OK";
    false -> AirErr
end, 0};
        false -> case (al_truthy(Okd) andalso (not (Lmod =:= nil orelse Lmod =:= []))) of
            true -> xav_air_verify_mod_ex(Lmod, nil, RtMode);
            false -> {values, true, "OK", 0}
        end
    end,
    case (Oks =:= nil orelse Oks =:= []) of
        true -> {values, nil, [("CT-CHECK FAIL [" ++ Tag ++ "] " ++ Spec ++ " error: " ++ Serr)]};
        false -> case (Okd =:= nil orelse Okd =:= []) of
            true -> {values, nil, [("CT-CHECK FAIL [" ++ Tag ++ "] " ++ Spec ++ " error: " ++ Derr)]};
            false -> case (Okv =:= nil orelse Okv =:= []) of
                true -> {values, nil, [("CT-CHECK FAIL [" ++ Tag ++ "] " ++ Spec ++ " error: IR-VERIFY failed: " ++ Verr)]};
                false -> case al_truthy(xcb_level_missing(Level, Lmod, Mir)) of
                    true -> {values, nil, [("CT-CHECK FAIL [" ++ Tag ++ "] " ++ Spec ++ " " ++ xcb_level_missing(Level, Lmod, Mir))]};
                    false -> {values, Oka, Msga, Va, Namea} = case ((not (Level =:= "b")) andalso (not (Lmod =:= nil orelse Lmod =:= []))) of
                        true -> xct_check_air_opts(Lmod, Fname, Idxs, Ovr, Declass, RtMode);
                        false -> {values, true, "skipped", nil, Fname}
                    end,
                    {values, Okb, Msgb, Vb} = case ((not (Level =:= "a")) andalso (not (Mir =:= nil orelse Mir =:= []))) of
                        true -> xcb_check_mir_opts(Lmod, Mir, Fname, Idxs, Ovr, Declass, RtTbls, Arch, RtMode);
                        false -> {values, true, "skipped", nil}
                    end,
                    Ok = case al_truthy(Oka) of true -> Okb; false -> nil end,
                    Head = ("CT-CHECK " ++ case al_truthy(Ok) of
    true -> "PASS";
    false -> "FAIL"
end ++ " [" ++ Tag ++ "] " ++ Spec ++ " levelA=" ++ case (not (Msga =:= "skipped")) of
    true -> case al_truthy(Oka) of
        true -> "pass";
        false -> "fail"
    end;
    false -> "skipped"
end ++ " levelB=" ++ case (not (Msgb =:= "skipped")) of
    true -> case al_truthy(Okb) of
        true -> "pass";
        false -> "fail"
    end;
    false -> "skipped"
end ++ " isa=" ++ case (Mir =:= nil orelse Mir =:= []) of
    true -> "none";
    false -> case (Arch =:= "a64") of
        true -> "aarch64";
        false -> "x86-64"
    end
end ++ " opt=" ++ xcb_opt_of(Tag) ++ " fn=" ++ case is_list(Namea) of
    true -> Namea;
    false -> Fname
end ++ " secret=" ++ xcb_secret_desc(Idxs, Ovr)),
                    {values, Ok, al_cons(Head, xav_append_fast(
    xav_append_fast(
        case ((Oka =:= nil orelse Oka =:= []) andalso (Va =:= nil orelse Va =:= [])) of
            true -> [("  error: " ++ Msga)];
            false -> xcb_viol_lines(Va)
        end,
        case ((Okb =:= nil orelse Okb =:= []) andalso (Vb =:= nil orelse Vb =:= [])) of
            true -> [("  error: " ++ Msgb)];
            false -> xcb_viol_lines(Vb)
        end
    ),
    case al_truthy(Ok) of
        true -> nil;
        false -> xcb_kind_note(Idxs, Ovr)
    end
))}
                end
            end
        end
    end.

%% Optimization level named by a report tag: "O1" / "a64-O2" -> "-O1" / "-O2", anything else verbatim.
% -spec xcb_opt_of(string()) -> string().
xcb_opt_of(Tag) ->
    case al_truthy(xav_str_contains_p(Tag, "O1")) of
        true -> "-O1";
        false -> case al_truthy(xav_str_contains_p(Tag, "O2")) of
            true -> "-O2";
            false -> Tag
        end
    end.

%% Secret parameter positions with their declared kinds, e.g. "#0:str,#2:fix" ("auto" = inferred, "struct" = field list).
% -spec xcb_secret_desc(list(), xct_amap()) -> string().
xcb_secret_desc(Idxs, Ovr) ->
    case (Idxs =:= nil orelse Idxs =:= []) of
        true -> "none";
        false ->
            string_join(
                lists:reverse(xav_list_fold(
                    fun(Acc, I) -> K = maps:get(I, Ovr, nil),
                        al_cons(("#" ++ al_str(I) ++ ":" ++ case (K =:= nil orelse K =:= []) of
                        true -> "auto";
                        false -> case is_list(K) of
                            true -> K;
                            false -> "struct"
                        end
                    end), Acc) end,
                    nil,
                    Idxs
                )),
                ","
            )
    end.

%% Note for a failing report whose secret parameters carry no kind suffix: a dynamic type guard on such a parameter is
%% itself checked as a secret branch.
% -spec xcb_kind_note(list(), xct_amap()) -> xai_str_list().
xcb_kind_note(Idxs, Ovr) ->
    case al_truthy(xav_list_any_p(fun(I) -> al_null(maps:get(I, Ovr, nil)) end, Idxs)) of
        true -> ["  note: a secret index without a kind suffix keeps its dynamic type guard; declare x (fixnum), s (string), v/n (i64-vec) or [..] (struct) when the type is fixed"];
        false -> nil
    end.

%% Fail-closed level guard: the error text when a requested level has no input in the dump (zero levels would run), else nil.
% -spec xcb_level_missing(string(), any(), any()) -> any().
xcb_level_missing(Level, Lmod, Mir) ->
    case ((Level =:= "a") andalso (Lmod =:= nil orelse Lmod =:= [])) of
        true -> "error: --ct-level a requested but the dump has no AIR-L module";
        false -> case ((Level =:= "b") andalso (Mir =:= nil orelse Mir =:= [])) of
            true -> "error: --ct-level b requested but the dump has no MIR";
            false -> case ((Lmod =:= nil orelse Lmod =:= []) andalso (Mir =:= nil orelse Mir =:= [])) of
                true -> "error: the dump has neither AIR-L nor MIR, so no CT level can run";
                false -> nil
            end
        end
    end.

%% Report lines of violations: each "  violation: <msg>" line is followed by its class and remediation hint.
% -spec xcb_viol_lines(list()) -> xai_str_list().
xcb_viol_lines(Vs) ->
    lists:reverse(xav_list_fold(
    fun(Acc, V) -> {values, Cls, Hint} = xcb_viol_class(V),
        [("    class: " ++ Cls ++ "; hint: " ++ Hint) | al_cons(("  violation: " ++ V), Acc)] end,
    nil,
    Vs
)).

%% True when msg contains any of the needles.
% -spec xcb_has_any(string(), xai_str_list()) -> boolean().
xcb_has_any(Msg, Needles) ->
    xav_list_any_p(fun(N) -> xav_str_contains_p(Msg, N) end, Needles).

%% Violation class and one-line remediation hint of a violation message: (values class hint). Order matters: the
%% more specific sinks are tested before the generic branch and memory patterns.
% -spec xcb_viol_class(string()) -> any().
xcb_viol_class(M) ->
    case al_truthy(xcb_has_any(M, ["floating-point"])) of
        true -> {values, "secret floating-point operand", "keep secrets in integer limbs; floating-point latency can depend on the data"};
        false -> case al_truthy(xcb_has_any(M, ["variable shift"])) of
            true -> {values, "secret variable shift", "shift by public amounts only, or compute every candidate shift and mask-select the result"};
            false -> case al_truthy(xcb_has_any(M, ["variable-latency"])) of
                true -> {values, "secret division", "avoid div/rem on secrets: use Barrett/Montgomery reduction or multiply by a public precomputed inverse"};
                false -> case al_truthy(xcb_has_any(M, ["allocation size", "capacity", "length passed to", "allocation length"])) of
                    true -> {values, "secret alloc length", "allocate a public (maximum) length and mask the payload; lengths must not depend on secrets"};
                    false -> case al_truthy(xcb_has_any(M, ["secret branch", "secret switch", "secret target register"])) of
                        true -> {values, "secret branch", ("replace the secret branch with a masked select (fxand/fxxor with a 0/-1 mask) or compare with bytes-ct-eq / ct-eq;" ++ " if it only builds the returned verdict, pass --ct-declassify <fn>")};
                        false -> case al_truthy(xcb_has_any(
                            M,
                            [
                                "secret index",
                                "secret base address",
                                "secret address offset",
                                "table lookup",
                                "secret pointer",
                                "pointer passed to"
                            ]
                        )) of
                            true -> {values, "secret memory index", "scan the whole table and mask-select the entry instead of indexing memory with a secret"};
                            false -> case al_truthy(xcb_has_any(M, ["passed to trap"])) of
                                true -> {values, "secret type-guard trap", "declare the secret parameter's kind in the spec (x, s, v, n or [..]) so its type guard is proven"};
                                false -> case al_truthy(xcb_has_any(M, ["unaudited runtime helper", "non-CT-summarized"])) of
                                    true -> {values, "unaudited call", "pass only public values to this builtin or helper, or use a constant-time alternative"};
                                    false -> case al_truthy(xcb_has_any(M, ["thread control block"])) of
                                        true -> {values, "secret runtime-state store", "keep secrets out of runtime thread state; return them as ordinary values"};
                                        false -> case al_truthy(xcb_has_any(
                                            M,
                                            ["fail closed", "unmodeled", "malformed", "unknown", "mismatch", "not found", "converge"]
                                        )) of
                                            true -> {values, "unmodeled (fail closed)", "the verifier cannot model this code; simplify it or check a smaller function"};
                                            false -> {values, "constant-time violation", "remove the dependency of timing on secret data"}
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

%% Run every spec against one dump file (`rt-mode` permits privileged runtime AIR/MIR); returns `(pair passed failed)`.
% !caps: (!io !fs-ro !try)
% -spec xcb_run_dump_opts(string(), list(), string(), string(), list(), list(), boolean()) -> any().
xcb_run_dump_opts(Path, Specs, Tag, Level, Declass, RtTbls, RtMode) ->
    {values, Ok, Form, Err} = xcb_read_dump(Path),
    case (Ok =:= nil orelse Ok =:= []) of
        true ->
            print(("CT-CHECK FAIL [" ++ Tag ++ "] " ++ Err)),
            al_cons(0, 1);
        false ->
            {values, Okd, Lmod, _Mir, _Derr, _Arch} = xcb_split_dump(Form),
            {values, Okv, Verr, _Nfv} = case (al_truthy(Okd) andalso (not (Lmod =:= nil orelse Lmod =:= []))) of
                true -> xav_air_verify_mod_ex(Lmod, nil, RtMode);
                false -> {values, true, "OK", 0}
            end,
            Aerr = case al_truthy(Okv) of
                true -> nil;
                false -> Verr
            end,
            xav_list_fold(
                fun(Acc, Spec) -> {values, Okc, Lines} = xcb_check_form_pre(Form, Spec, Tag, Level, Declass, RtTbls, true, Aerr, RtMode),
                    xav_list_fold(
                        fun(A, L) -> print(L),
                            A end,
                        nil,
                        Lines
                    ),
                    case al_truthy(Okc) of
                        true -> al_cons(al_wrap((al_car(Acc) + 1)), al_cdr(Acc));
                        false -> al_cons(al_car(Acc), al_wrap((al_cdr(Acc) + 1)))
                    end end,
                al_cons(0, 0),
                Specs
            )
    end.

%% Run every spec against one unprivileged dump file; returns (pair passed failed) report counts.
% !caps: (!io !fs-ro !try)
% -spec xcb_run_dump(string(), list(), string(), string(), list(), list()) -> any().
xcb_run_dump(Path, Specs, Tag, Level, Declass, RtTbls) ->
    xcb_run_dump_opts(Path, Specs, Tag, Level, Declass, RtTbls, nil).

%% CT mode over a source file: dump -O1 and -O2 AIR-L/MIR with the compiler, then check both: (pair passed failed).
%% With a64-p the dumps carry post-RA AArch64 MIR and the report tags are a64-O1 / a64-O2.
% !caps: (!io !fs-ro !exec !try)
% -spec xcb_run_file(string(), string(), string(), list(), string(), list(), boolean()) -> any().
xcb_run_file(Comp, Src, Td, Specs, Level, Declass, A64P) ->
    RtTbls = xav_make_rt_tables(),
    Pre = case al_truthy(A64P) of
        true -> "a64-";
        false -> ""
    end,
    T1 = (Pre ++ "O1"),
    T2 = (Pre ++ "O2"),
    P1 = xav_path_join(Td, (Pre ++ "ct_o1.airdump")),
    P2 = xav_path_join(Td, (Pre ++ "ct_o2.airdump")),
    {values, Ok1, M1} = xav_run_cmd(
        [
            Comp,
            "--call",
            case al_truthy(A64P) of
                true -> "xa-dump-air-a64-mir-to";
                false -> "xa-dump-air-mir-to"
            end,
            "--aln-file-arg",
            Src,
            "--arg",
            P1
        ],
        ("dump-air " ++ T1)
    ),
    case (Ok1 =:= nil orelse Ok1 =:= []) of
        true ->
            print(("CT-CHECK FAIL [" ++ T1 ++ "] " ++ M1)),
            al_cons(0, 1);
        false ->
            {values, Ok2, M2} = xav_run_cmd(
                [
                    Comp,
                    "--call",
                    case al_truthy(A64P) of
                        true -> "xa-dump-air-a64-mir-o2-to";
                        false -> "xa-dump-air-mir-o2-to"
                    end,
                    "--aln-file-arg",
                    Src,
                    "--arg",
                    P2
                ],
                ("dump-air " ++ T2)
            ),
            case (Ok2 =:= nil orelse Ok2 =:= []) of
                true ->
                    print(("CT-CHECK FAIL [" ++ T2 ++ "] " ++ M2)),
                    al_cons(0, 1);
                false ->
                    R1 = xcb_run_dump(P1, Specs, T1, Level, Declass, RtTbls),
                    R2 = xcb_run_dump(P2, Specs, T2, Level, Declass, RtTbls),
                    al_cons(al_wrap((al_car(R1) + al_car(R2))), al_wrap((al_cdr(R1) + al_cdr(R2))))
            end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

