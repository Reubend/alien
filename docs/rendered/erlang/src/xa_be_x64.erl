% [Alien pure view (erlang) | 196 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_x64_fixnum_fits/1, xa_be_x64_i32_fits/1, xa_be_x64_align_up/2, xa_be_x64_max2/2, xa_be_x64_in_list_p/2, xa_be_x64_join_errs_loop/2, xa_be_x64_join_errs/1, xa_be_x64_hex_digit/1, xa_be_x64_parse_hex_loop/4, xa_be_x64_u64_to_i64/1, xa_be_x64_parse_hex_i64/1, xa_be_x64_float_special_bits/1, xa_be_x64_norm_qval_push_vec/4, xa_be_x64_norm_qval_map_alist/3, xa_be_x64_norm_qval_loop/2, xa_be_x64_norm_qval_take/4, xa_be_x64_norm_qval/1, xa_be_x64_fn_lbl/2, xa_be_x64_clo_lbl/2, xa_be_x64_fn_arity/2, xa_be_x64_c_clobbers/0, xa_be_x64_rt_variadic_p/1, xa_be_x64_rt_nogc_p/1, xa_be_x64_rt_fixed_arity_b_lo/2, xa_be_x64_rt_fixed_arity_b_hi/2, xa_be_x64_rt_fixed_arity_b/1, xa_be_x64_rt_fixed_arity_1/1, xa_be_x64_rt_fixed_arity_2/1, xa_be_x64_rt_abi/1, xa_be_x64_gpr_id/1, xa_be_x64_xmm_id/1, xa_be_x64_ymm_id/1, xa_be_x64_ymm_loc/1, xa_be_x64_fr_counted_p/1, xa_be_x64_fr_frameless_p/1, xa_be_x64_fr_n_gc_ra/1, xa_be_x64_fr_max_stage/1, xa_be_x64_fr_n_tot/1, xa_be_x64_fr_stage_start/1, xa_be_x64_fr_saved_roots/1, xa_be_x64_fr_saved_raw_offs/1, xa_be_x64_fr_raw_map/1, xa_be_x64_fr_tmp0/1, xa_be_x64_fr_tmp1/1, xa_be_x64_fr_tmp2/1, xa_be_x64_fr_tmp3/1, xa_be_x64_fr_raw_sub/1, xa_be_x64_fr_tot_bytes/1, xa_be_x64_fr_vrep_m/1, xa_be_x64_fr_has_simd/1, xa_be_x64_fr_live_m/1, xa_be_x64_fr_prof_fid/1, xa_be_x64_fr_prof_off/1, xa_be_x64_fr_alloca_base/1, xa_be_x64_fr_alloca_map/1, xa_be_x64_fr_pos_after_prof/1, xa_be_x64_fr_top_used/1, xa_be_x64_fr_xloc_map/1, xa_be_x64_fr_tier2_out_bytes/1, xa_be_x64_attr_flag_p/2, xa_be_x64_op_shl3_p/2, xa_be_x64_switch_jtbl_scan/5, xa_be_x64_switch_jtbl_info_fn/3, xa_be_x64_switch_jtbl_info/2, xa_be_x64_split_raw_slots/5, xa_be_x64_map_16b_slots/3, xa_be_x64_map_8b_slots/3, xa_be_x64_extract_root_regs/2, xa_be_x64_map_saved_regs/3, xa_be_x64_nhr_hdr_tag/1, xa_be_x64_count_params_kinds/3, xa_be_x64_count_args_kinds/4, xa_be_x64_extra_args_need_p/2, xa_be_x64_movs_need_tmp_p/1, xa_be_x64_parcopies_need_tmp_p/1, xa_be_x64_fn_has_any_call_p/3, xa_be_x64_insts_have_call_p/3, xa_be_x64_inst_stage_need/1, xa_be_x64_term_stage_need/1, xa_be_x64_blk_max_stage/4, xa_be_x64_cpu_has_flag_p/1, xa_be_x64_inst_may_use_tmp_p/1, xa_be_x64_term_may_use_tmp_p/3, xa_be_x64_blk_uses_tmp_p/3, xa_be_x64_fn_uses_tmp_p/5, xa_be_x64_fn_max_stage/4, xa_be_x64_scan_blk_frame/5, xa_be_x64_scan_fn_frame/5, xa_be_x64_xloc_of_loc/5, xa_be_x64_build_xloc_map/8, xa_be_x64_build_frame_opts/5, xa_be_x64_build_frame/4, xa_be_x64_resolve_loc_typed/3, xa_be_x64_resolve_loc/2, xa_be_x64_gc_slot_off/1, xa_be_x64_stage_slot_off/2, xa_be_x64_stage_argv_off/2, xa_be_x64_emit/2, xa_be_x64_emit_if/3, xa_be_x64_emit_cold/2, xa_be_x64_new_lbl/2, xa_be_x64_op_gpr_id/1, xa_be_x64_op_xmm_id/1, xa_be_x64_pick_temp_loop/2, xa_be_x64_pick_gpr_temp/1, xa_be_x64_pick_xmm_temp/2, xa_be_x64_fr_xmm_cands/1, xa_be_x64_fr_with_xmm_cands/2, xa_be_x64_load_gpr/3, xa_be_x64_store_gpr/3, xa_be_x64_load_xmm/4, xa_be_x64_xmm_save_ins/4, xa_be_x64_xmm_rest_ins/4, xa_be_x64_xmm_free_p/2, xa_be_x64_emit_xmm_tmp_save/5, xa_be_x64_emit_xmm_tmp_rest/5, xa_be_x64_emit_xmm_tmp_save_op/5, xa_be_x64_emit_xmm_tmp_rest_op/5, xa_be_x64_fr_with_scratch/2, xa_be_x64_store_xmm/4, xa_be_x64_narrow_xloc/1, xa_be_x64_mov_xloc/4, xa_be_x64_emit_parcopy_movs/3, xa_be_x64_new_data_lbl/2, xa_be_x64_emit_static_f64_box/3, xa_be_x64_emit_raw_str_data/3, xa_be_x64_raw_str_align_ok_p/1, xa_be_x64_bclo_align_ok_p/0, xa_be_x64_emit_byte_list_data/2, xa_be_x64_emit_i64_list_data/2, xa_be_x64_emit_i32_list_data/2, xa_be_x64_vec_to_list_loop/4, xa_be_x64_vec_to_list/1, xa_be_x64_load_const_reg/5, xa_be_x64_vreg_loc/4, xa_be_x64_vreg_loc_slow/4, xa_be_x64_load_op_gpr/8, xa_be_x64_load_op_xmm/7, xa_be_x64_const_i32_if_ok/3, xa_be_x64_store_const_xloc/5, xa_be_x64_move_op_to_xloc/8, xa_be_x64_mir_add_uses_nofixed_int/3, xa_be_x64_mir_add_uses_nofixed/4, xa_be_x64_vregs_has_fp_p/3, xa_be_x64_mir_add_uses_raw/9, xa_be_x64_mir_v_tie_idx/3, xa_be_x64_mir_build_defs_int/9, xa_be_x64_mir_build_defs_loop/13, xa_be_x64_mir_inst/5, xa_be_x64_mir_l_clobbers_con/5, xa_be_x64_mir_l_clobbers/4, xa_be_x64_mir_insts_loop/8, xa_be_x64_cold_csp_ok_p/3, xa_be_x64_insts_open_region_p/3, xa_be_x64_mir_cold_call/3, xa_be_x64_noreturn_rt_p/1, xa_be_x64_build_mir_nogc/3, xa_be_x64_build_mir/2, xa_be_x64_fpx_var/1, xa_be_x64_fpx_fold/1, xa_be_x64_blks_has_lh_p/3, xa_be_x64_fpx_width/1, xa_be_x64_fpx_marker/2, xa_be_x64_fpx_fresh/3, xa_be_x64_fpx_scratch/6, xa_be_x64_peep_145_skip/6, xa_be_x64_try_addc_adc/5, xa_be_x64_peep_try_comm_swap/4, xa_be_x64_pp_add_jcc_pass/1]).
-export_type([xa_be_x64_str_list/0, xa_be_x64_i64_list/0, xa_be_x64_i64_pair/0, xa_be_x64_slot_map/0, xa_be_x64_reg_off_list/0, xa_be_x64_alist/2]).

%% List of x86-64 register names, labels, or symbol strings.
-type xa_be_x64_str_list() :: list(string()).

%% List of 64-bit integer register IDs, offsets, or immediates for x86-64 codegen.
-type xa_be_x64_i64_list() :: list(integer()).

%% Pair of 64-bit integers representing x86-64 offsets, bounds, or register pairs.
-type xa_be_x64_i64_pair() :: {integer(), integer()}.

%% Map from integer vreg or slot indices to 64-bit stack frame offsets.
-type xa_be_x64_slot_map() :: #{integer() => integer()}.

%% Association list pairing physical register names with saved stack offsets.
-type xa_be_x64_reg_off_list() :: list({string(), integer()}).

%% Generic association list mapping keys of type `k` to values of type `v`.
-type xa_be_x64_alist(K, V) :: list({K, V}).

%% Check whether a signed integer fits in Alien's 61-bit tagged fixnum range
%% ([-2^60, 2^60 - 1]) so immediate constants can avoid heap bigint boxing.
xa_be_x64_fixnum_fits(N) ->
    ((N >= -1152921504606846976) andalso (N =< 1152921504606846975)).

%% Check whether a signed integer fits in x86-64's sign-extended imm32/disp32
%% encoding window ([-2^31, 2^31 - 1]) for compact ALU and memory forms.
xa_be_x64_i32_fits(N) ->
    ((N >= -2147483648) andalso (N =< 2147483647)).

%% Round a non-negative byte size up to the next multiple of the alignment
%% boundary for stack frames, SIMD spill slots, and static data objects.
% -spec xa_be_x64_align_up(integer(), integer()) -> integer().
xa_be_x64_align_up(N, Align) ->
    case ((Align =< 1) orelse (N =< 0)) of
        true ->
            case (N < 0) of
                true -> 0;
                false -> N
            end;
        false ->
            Rem = al_mod(N, Align),
            case (Rem =:= 0) of
                true -> N;
                false -> al_wrap((N + al_wrap((Align - Rem))))
            end
    end.

%% Return the larger of two fixnums; used when sizing per-function staging slots.
% -spec xa_be_x64_max2(integer(), integer()) -> integer().
xa_be_x64_max2(A, B) ->
    case (A >= B) of
        true -> A;
        false -> B
    end.

%% Structural membership predicate over a list; used to avoid forbidden scratch
%% registers when picking temporary GPRs or XMM registers.
% -spec xa_be_x64_in_list_p(A, list(A)) -> boolean().
xa_be_x64_in_list_p(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (X =:= al_car(Xs)) of
            true -> true;
            false -> xa_be_x64_in_list_p(X, al_cdr(Xs))
        end
    end.

%% Tail-recursive accumulator that joins diagnostic items with "; " separators.
xa_be_x64_join_errs_loop(Errs, Acc) ->
    case (Errs =:= nil orelse Errs =:= []) of
        true -> Acc;
        false -> case (is_list(Errs) andalso Errs =/= []) of
            true -> S = case is_list(al_car(Errs)) of
                true -> al_car(Errs);
                false -> format_sexp(al_car(Errs))
            end,
            xa_be_x64_join_errs_loop(
                al_cdr(Errs),
                case (Acc =:= "") of
                    true -> S;
                    false -> xa_cat3(Acc, "; ", S)
                end
            );
            false -> case is_list(Errs) of
                true -> Errs;
                false -> format_sexp(Errs)
            end
        end
    end.

%% Format a list of verification or checker error objects into one diagnostic string.
xa_be_x64_join_errs(Errs) ->
    xa_be_x64_join_errs_loop(Errs, "").

%% Convert an ASCII code point for '0'-'9', 'a'-'f', or 'A'-'F' to 0..15, or -1.
% -spec xa_be_x64_hex_digit(integer()) -> integer().
xa_be_x64_hex_digit(Cc) ->
    case ((Cc >= 48) andalso (Cc =< 57)) of
        true -> al_wrap((Cc - 48));
        false -> case ((Cc >= 97) andalso (Cc =< 102)) of
            true -> al_wrap((10 + al_wrap((Cc - 97))));
            false -> case ((Cc >= 65) andalso (Cc =< 70)) of
                true -> al_wrap((10 + al_wrap((Cc - 65))));
                false -> -1
            end
        end
    end.

%% Tail-recursively parse hexadecimal digits into an unsigned integer accumulator.
xa_be_x64_parse_hex_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            D = xa_be_x64_hex_digit(al_at(S, I)),
            case (D < 0) of
                true -> Acc;
                false -> xa_be_x64_parse_hex_loop(S, al_wrap((I + 1)), N, ((Acc * 16) + D))
            end
    end.

%% Reinterpret an unsigned 64-bit integer above INT64_MAX as a signed two's-complement i64.
xa_be_x64_u64_to_i64(U) ->
    case (U > 9223372036854775807) of
        true -> (U - 18446744073709551616);
        false -> U
    end.

%% Parse a "0x..." hex float bit-pattern literal into a signed 64-bit bit pattern.
xa_be_x64_parse_hex_i64(S) ->
    xa_be_x64_u64_to_i64(xa_be_x64_parse_hex_loop(S, 2, al_len(S), 0)).

%% Map symbolic IEEE-754 special float literals (+inf, -inf, nan) to their
%% signed 64-bit bit patterns for static f64 boxing and immediate loads.
xa_be_x64_float_special_bits(S) ->
    Low = string:lowercase(S),
    case ((Low =:= "inf") orelse (Low =:= "+inf")) of
        true -> 9218868437227405312;
        false -> case (Low =:= "-inf") of
            true -> -4503599627370496;
            false -> case (Low =:= "nan") of
                true -> 9221120237041090560;
                false -> nil
            end
        end
    end.

%% Push vector elements in reverse index order onto the quote-normalizer work stack.
xa_be_x64_norm_qval_push_vec(V, I, N, Stk) ->
    case (I < 0) of
        true -> Stk;
        false -> xa_be_x64_norm_qval_push_vec(V, al_wrap((I - 1)), N, al_cons([eval, al_at(V, I)], Stk))
    end.

%% Convert a compile-time map literal into an association list for quote serialization.
% -spec xa_be_x64_norm_qval_map_alist(list(Tk), #{Tk => Tv}, xa_be_x64_alist(Tk, Tv)) -> xa_be_x64_alist(Tk, Tv).
xa_be_x64_norm_qval_map_alist(Ks, M, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Ks),
            xa_be_x64_norm_qval_map_alist(al_cdr(Ks), M, al_cons(al_cons(K, maps:get(K, M, nil)), Acc))
    end.

%% Iterative stack machine that rewrites maps and vectors inside quoted AIR data
%% into tagged __xa_map_lit / __xa_vec_lit lists consumable by xa-cmod-add-quote.
xa_be_x64_norm_qval_loop(Stk, Valstk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true ->
            case (is_list(Valstk) andalso Valstk =/= []) of
                true -> al_car(Valstk);
                false -> nil
            end;
        false ->
            Cmd = al_car(Stk),
            Rem = al_cdr(Stk),
            Tag = al_car(Cmd),
            case (Tag =:= eval) of
                true -> X = al_nth(1, Cmd),
                case is_map(X) of
                    true -> Alist = xa_be_x64_norm_qval_map_alist(maps:keys(X), X, nil),
                    xa_be_x64_norm_qval_loop([[eval, Alist] | al_cons([mkmap], Rem)], Valstk);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> N = al_len(X),
                        xa_be_x64_norm_qval_loop(
                            xa_be_x64_norm_qval_push_vec(X, al_wrap((N - 1)), N, al_cons([mkvec, N], Rem)),
                            Valstk
                        );
                        false -> case (is_list(X) andalso X =/= []) of
                            true -> xa_be_x64_norm_qval_loop([[eval, al_car(X)] | [[eval, al_cdr(X)] | al_cons([mkcons], Rem)]], Valstk);
                            false -> xa_be_x64_norm_qval_loop(Rem, al_cons(X, Valstk))
                        end
                    end
                end;
                false -> case (Tag =:= mkcons) of
                    true -> D = al_car(Valstk),
                    A = al_car(al_cdr(Valstk)),
                    xa_be_x64_norm_qval_loop(Rem, al_cons(al_cons(A, D), al_cdr(al_cdr(Valstk))));
                    false -> case (Tag =:= mkmap) of
                        true -> xa_be_x64_norm_qval_loop(Rem, al_cons(al_cons('__xa_map_lit', al_car(Valstk)), al_cdr(Valstk)));
                        false -> case (Tag =:= mkvec) of
                            true -> xa_be_x64_norm_qval_take(al_nth(1, Cmd), Rem, Valstk, nil);
                            false -> xa_be_x64_norm_qval_loop(Rem, Valstk)
                        end
                    end
                end
            end
    end.

%% Pop k normalized elements off the value stack and wrap them in a __xa_vec_lit form.
xa_be_x64_norm_qval_take(K, Rem, Valstk, Acc) ->
    case (K =< 0) of
        true -> xa_be_x64_norm_qval_loop(Rem, al_cons(al_cons('__xa_vec_lit', Acc), Valstk));
        false -> xa_be_x64_norm_qval_take(al_wrap((K - 1)), Rem, al_cdr(Valstk), al_cons(al_car(Valstk), Acc))
    end.

%% Normalize a quoted constant datum (pairs, vectors, maps) for module quote interning.
xa_be_x64_norm_qval(X) ->
    xa_be_x64_norm_qval_loop([[eval, X]], nil).

%% Resolve an AIR function name to its x86-64 code label, defaulting to "xfn_<name>".
xa_be_x64_fn_lbl(Fname, FnLblMap) ->
    H = case (FnLblMap =:= nil orelse FnLblMap =:= []) of
        true -> nil;
        false -> maps:get(Fname, FnLblMap, nil)
    end,
    case (H =:= nil orelse H =:= []) of
        true -> ("xfn_" ++ Fname);
        false -> al_nth(0, H)
    end.

%% Resolve a function or __xa_b_ builtin name to its static closure label, keeping
%% builtin closure lookup immune to user-function label map hijacking.
xa_be_x64_clo_lbl(Fname, FnLblMap) ->
    case ((al_len(Fname) >= 7) andalso (al_sub(Fname, 0, 7) =:= "__xa_b_")) of
        true ->
            Bi = xa_builtin_info(al_sub(Fname, 7, al_len(Fname))),
            case (not (Bi =:= nil orelse Bi =:= [])) of
                true -> al_nth(2, Bi);
                false -> nil
            end;
        false ->
            H = case (FnLblMap =:= nil orelse FnLblMap =:= []) of
                true -> nil;
                false -> maps:get(Fname, FnLblMap, nil)
            end,
            case (not (H =:= nil orelse H =:= [])) of
                true -> al_nth(1, H);
                false ->
                    Bi_1 = xa_builtin_info(Fname),
                    case (not (Bi_1 =:= nil orelse Bi_1 =:= [])) of
                        true -> al_nth(2, Bi_1);
                        false -> ("xclo_" ++ Fname)
                    end
            end
    end.

%% Look up a compiled function's declared fixed arity in the function label table, or -1.
xa_be_x64_fn_arity(Fname, FnLblMap) ->
    H = case (FnLblMap =:= nil orelse FnLblMap =:= []) of
        true -> nil;
        false -> maps:get(Fname, FnLblMap, nil)
    end,
    case (H =:= nil orelse H =:= []) of
        true -> -1;
        false -> al_nth(2, H)
    end.

%% Return all 25 caller-saved x86-64 registers (9 GPRs + 16 XMMs) clobbered
%% across C/runtime ABI calls.
% -spec xa_be_x64_c_clobbers() -> xa_be_x64_str_list().
xa_be_x64_c_clobbers() ->
    [
        "rax",
        "rcx",
        "rdx",
        "rsi",
        "rdi",
        "r8",
        "r9",
        "r10",
        "r11",
        "xmm0",
        "xmm1",
        "xmm2",
        "xmm3",
        "xmm4",
        "xmm5",
        "xmm6",
        "xmm7",
        "xmm8",
        "xmm9",
        "xmm10",
        "xmm11",
        "xmm12",
        "xmm13",
        "xmm14",
        "xmm15"
    ].

%% Identify runtime entry points that use the variadic (argc, argv_ptr) ABI
%% instead of fixed SysV argument registers (O(1) char-bucketed dispatch).
% -spec xa_be_x64_rt_variadic_p(string()) -> boolean().
xa_be_x64_rt_variadic_p(RtName) ->
    case ((al_len(RtName) < 8) orelse
        (not (al_at(RtName, 3) =:= 98)) orelse
        (not (al_at(RtName, 4) =:= 95))) of
        true -> nil;
        false ->
            case al_at(RtName, 5) of
                97 -> ((RtName =:= "rt_b_append") orelse (RtName =:= "rt_b_apply") orelse (RtName =:= "rt_b_add"));
                101 -> (RtName =:= "rt_b_error");
                102 -> ((RtName =:= "rt_b_funcall") orelse (RtName =:= "rt_b_fx_sub_v"));
                108 -> (RtName =:= "rt_b_list");
                109 -> ((RtName =:= "rt_b_mul") orelse (RtName =:= "rt_b_map_new"));
                112 -> ((RtName =:= "rt_b_print") orelse (RtName =:= "rt_b_print_err"));
                115 -> ((RtName =:= "rt_b_string_append") orelse (RtName =:= "rt_b_sub"));
                118 -> (RtName =:= "rt_b_vec");
                120 -> ((RtName =:= "rt_b_xa_jit_sandbox") orelse
                    (RtName =:= "rt_b_xa_jit_sandbox_stats") orelse
                    (RtName =:= "rt_b_xa_jit_sandbox_isolated"));
                _ -> nil
            end
    end.

%% Classify x86-64 non-allocating FFI runtime helpers: shared portable FFI nogc leaves plus the 3 x86-64 BMI2 leaves.
% local
xa_be_x64_ffi_nogc_p(Nm) ->
    case xa_air_ffi_nogc_p(Nm) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Nm =:= "rt_ffi_bmi2_probe") orelse
                (Nm =:= "rt_ffi_leb128_dec_bmi2") orelse
                (Nm =:= "rt_ffi_leb128_enc_bmi2"))
    end.

%% Whitelist runtime routines proven not to trigger GC so call.rt sites can omit
%% safepoint flags and avoid forcing a counted GC frame (O(1) char-bucketed dispatch).
% -spec xa_be_x64_rt_nogc_p(string()) -> boolean().
xa_be_x64_rt_nogc_p(RtName) ->
    case (al_len(RtName) < 6) of
        true -> nil;
        false -> case ((RtName =:= "rt_w1d_in_nursery") orelse
            (RtName =:= "rt_w1d_vec_writable") orelse
            (RtName =:= "rt_w1d_hash_seed") orelse
            (RtName =:= "rt_err_i32_rng") orelse
            (RtName =:= "rt_err_u8_rng")) of
            true -> true;
            false -> case al_truthy(xa_be_x64_fpx_soft_nogc_p(RtName)) of
                true -> true;
                false -> case al_truthy(xa_word_rt_nogc_p(RtName)) of
                    true -> true;
                    false -> case ((al_at(RtName, 3) =:= 98) andalso (al_at(RtName, 4) =:= 95)) of
                        true -> case al_at(RtName, 5) of
                            98 -> ((RtName =:= "rt_b_bytes_byte") orelse
                                (RtName =:= "rt_b_bytes_u32_at") orelse
                                (RtName =:= "rt_b_bytes_find_byte") orelse
                                (RtName =:= "rt_b_bytes_find_non_ascii") orelse
                                (RtName =:= "rt_b_bytes_skip_ws") orelse
                                (RtName =:= "rt_b_bytes_find_html_special") orelse
                                (RtName =:= "rt_b_bytes_find_byte_in") orelse
                                (RtName =:= "rt_b_bytes_scan_atom") orelse
                                (RtName =:= "rt_b_bytes_find_json_special") orelse
                                (RtName =:= "rt_b_bytes_skip_json_ws"));
                            99 -> ((RtName =:= "rt_b_char_code") orelse (RtName =:= "rt_b_char_code_at"));
                            101 -> ((RtName =:= "rt_b_eq") orelse (RtName =:= "rt_b_equal"));
                            102 -> ((RtName =:= "rt_b_fx_add") orelse
                                (RtName =:= "rt_b_fx_sub") orelse
                                (RtName =:= "rt_b_fx_mul") orelse
                                (RtName =:= "rt_b_fx_div") orelse
                                (RtName =:= "rt_b_fx_mod") orelse
                                (RtName =:= "rt_b_fx_lt") orelse
                                (RtName =:= "rt_b_fx_gt") orelse
                                (RtName =:= "rt_b_fx_le") orelse
                                (RtName =:= "rt_b_fx_ge") orelse
                                (RtName =:= "rt_b_fx_eq") orelse
                                (RtName =:= "rt_b_fxand") orelse
                                (RtName =:= "rt_b_fxor") orelse
                                (RtName =:= "rt_b_fxxor") orelse
                                (RtName =:= "rt_b_fxshl") orelse
                                (RtName =:= "rt_b_fxshr") orelse
                                (RtName =:= "rt_b_fx_sub_v") orelse
                                (RtName =:= "rt_b_functionp") orelse
                                (RtName =:= "rt_b_futurep") orelse
                                (RtName =:= "rt_b_f64p") orelse
                                (RtName =:= "rt_b_f64_vecp") orelse
                                (RtName =:= "rt_b_f32_vecp") orelse
                                (RtName =:= "rt_b_f64_vec_len") orelse
                                (RtName =:= "rt_b_f32_vec_len") orelse
                                (RtName =:= "rt_b_f64_lt") orelse
                                (RtName =:= "rt_b_f64_gt") orelse
                                (RtName =:= "rt_b_f64_eq") orelse
                                (RtName =:= "rt_b_f64_vec_sum_u") orelse
                                (RtName =:= "rt_b_f64_vec_dot_u"));
                            103 -> ((RtName =:= "rt_b_gt") orelse (RtName =:= "rt_b_ge"));
                            105 -> ((RtName =:= "rt_b_i64_vecp") orelse
                                (RtName =:= "rt_b_i32_vecp") orelse
                                (RtName =:= "rt_b_i64_vec_len") orelse
                                (RtName =:= "rt_b_i32_vec_len") orelse
                                (RtName =:= "rt_b_i32_vec_ref"));
                            108 -> ((RtName =:= "rt_b_len") orelse
                                (RtName =:= "rt_b_length") orelse
                                (RtName =:= "rt_b_lt") orelse
                                (RtName =:= "rt_b_le"));
                            109 -> ((RtName =:= "rt_b_map_get") orelse
                                (RtName =:= "rt_b_map_has") orelse
                                (RtName =:= "rt_b_map_len") orelse
                                (RtName =:= "rt_b_mapp") orelse
                                (RtName =:= "rt_b_map_get_raw") orelse
                                (RtName =:= "rt_b_map_has_raw") orelse
                                (RtName =:= "rt_b_map_get_sym_raw") orelse
                                (RtName =:= "rt_b_map_has_sym_raw") orelse
                                (RtName =:= "rt_b_map_get_id_sub") orelse
                                (RtName =:= "rt_b_map_get_str_sub"));
                            110 -> ((RtName =:= "rt_b_null") orelse
                                (RtName =:= "rt_b_not") orelse
                                (RtName =:= "rt_b_numberp") orelse
                                (RtName =:= "rt_b_num_eq") orelse
                                (RtName =:= "rt_b_nth"));
                            112 -> ((RtName =:= "rt_b_pairp") orelse (RtName =:= "rt_b_pidp"));
                            114 -> ((RtName =:= "rt_b_recv_stash_take") orelse
                                (RtName =:= "rt_b_recv_stash_put") orelse
                                (RtName =:= "rt_b_recv_deadline"));
                            115 -> ((RtName =:= "rt_b_symbolp") orelse
                                (RtName =:= "rt_b_stringp") orelse
                                (RtName =:= "rt_b_slicep") orelse
                                (RtName =:= "rt_b_string_length") orelse
                                (RtName =:= "rt_b_slice_len") orelse
                                (RtName =:= "rt_b_string_eq_at") orelse
                                (RtName =:= "rt_b_string_find") orelse
                                (RtName =:= "rt_b_slice_ref") orelse
                                (RtName =:= "rt_b_slice_eq") orelse
                                (RtName =:= "rt_b_shm_ring_attach") orelse
                                (RtName =:= "rt_b_shm_ring_close"));
                            117 -> ((RtName =:= "rt_b_u8_vecp") orelse
                                (RtName =:= "rt_b_u8_vec_len") orelse
                                (RtName =:= "rt_b_u8_vec_ref") orelse
                                (RtName =:= "rt_b_u8_vec_find") orelse
                                (RtName =:= "rt_b_u8_vec_sum") orelse
                                (RtName =:= "rt_b_unix_close"));
                            118 -> ((RtName =:= "rt_b_vecp") orelse (RtName =:= "rt_b_vec_len"));
                            _ -> nil
                        end;
                        false -> case al_at(RtName, 3) of
                            97 -> ((RtName =:= "rt_arena_enter") orelse
                                (RtName =:= "rt_arena_exit_mv") orelse
                                (RtName =:= "rt_arena_unwind_to") orelse
                                (RtName =:= "rt_arena_unwind_to_depth"));
                            98 -> (RtName =:= "rt_big_cmp_abs");
                            99 -> ((RtName =:= "rt_cmp") orelse (RtName =:= "rt_cmp_i") orelse (RtName =:= "rt_crc32c_hw"));
                            101 -> ((RtName =:= "rt_equal_bool") orelse (RtName =:= "rt_el_core"));
                            102 -> case (RtName =:= "rt_f64_unbox") of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (RtName =:= "rt_f64_from_i64_u") of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            case (RtName =:= "rt_f64_both") of
                                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                _ ->
                                                    case (RtName =:= "rt_fatal_str") of
                                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                        _ ->
                                                            xa_be_x64_ffi_nogc_p(RtName)
                                                    end
                                            end
                                    end
                            end;
                            109 -> (RtName =:= "rt_map_get_str_range");
                            114 -> ((RtName =:= "rt_rem_slot") orelse (RtName =:= "rt_ryu_ent_mv"));
                            115 -> ((RtName =:= "rt_slice_chk") orelse
                                (RtName =:= "rt_str_range_eq") orelse
                                (RtName =:= "rt_sha256_blocks_shani") orelse
                                (RtName =:= "rt_sha1_blocks_shani"));
                            118 -> ((RtName =:= "rt_val_to_i64") orelse (RtName =:= "rt_val_to_raw_i64"));
                            120 -> ((RtName =:= "rt_x64_detect_avx2_fma") orelse
                                (RtName =:= "rt_x64_detect_avx512vl_dq") orelse
                                (RtName =:= "rt_x64_detect_sse41") orelse
                                (RtName =:= "rt_x64_detect_sha_ni"));
                            _ -> nil
                        end
                    end
                end
            end
        end
    end.

%% `rt_b_*` arity-lookup helper for the low char buckets 'a'..'i' (handles 'a','b','c','e','f','g','h','i').
xa_be_x64_rt_fixed_arity_b_lo(RtName, C5) ->
    case C5 of
        97 -> case ((RtName =:= "rt_b_at") orelse (RtName =:= "rt_b_assoc") orelse (RtName =:= "rt_b_append_file")) of
            true -> 2;
            false -> -1
        end;
        98 -> case ((RtName =:= "rt_b_bytes_byte") orelse
            (RtName =:= "rt_b_bytes_u32") orelse
            (RtName =:= "rt_b_bytes_u64") orelse
            (RtName =:= "rt_b_bytes_concat")) of
            true -> 1;
            false -> case ((RtName =:= "rt_b_bytes_u32_at") orelse
                (RtName =:= "rt_b_bytes_u64_at") orelse
                (RtName =:= "rt_b_bytes_i64_at") orelse
                (RtName =:= "rt_b_bytes_skip_ws") orelse
                (RtName =:= "rt_b_bytes_find_non_ascii") orelse
                (RtName =:= "rt_b_bytes_find_html_special") orelse
                (RtName =:= "rt_b_bytes_scan_atom")) of
                true -> 2;
                false -> case ((RtName =:= "rt_b_bytes_patch_u32") orelse
                    (RtName =:= "rt_b_bytes_write_file") orelse
                    (RtName =:= "rt_b_bytes_find_byte")) of
                    true -> 3;
                    false -> -1
                end
            end
        end;
        99 -> case (RtName =:= "rt_b_cons") of
            true -> 2;
            false -> case ((RtName =:= "rt_b_car") orelse
                (RtName =:= "rt_b_cdr") orelse
                (RtName =:= "rt_b_cadr") orelse
                (RtName =:= "rt_b_cddr") orelse
                (RtName =:= "rt_b_caar") orelse
                (RtName =:= "rt_b_cdar") orelse
                (RtName =:= "rt_b_char_code")) of
                true -> 1;
                false -> case (RtName =:= "rt_b_char_code_at") of
                    true -> 2;
                    false -> case (RtName =:= "rt_b_cli_args") of
                        true -> 0;
                        false -> -1
                    end
                end
            end
        end;
        101 -> case ((RtName =:= "rt_b_eq") orelse (RtName =:= "rt_b_equal") orelse (RtName =:= "rt_b_elt")) of
            true -> 2;
            false -> -1
        end;
        102 -> case ((RtName =:= "rt_b_fx_add") orelse
            (RtName =:= "rt_b_fx_sub") orelse
            (RtName =:= "rt_b_fx_mul") orelse
            (RtName =:= "rt_b_fx_div") orelse
            (RtName =:= "rt_b_fx_mod") orelse
            (RtName =:= "rt_b_fx_lt") orelse
            (RtName =:= "rt_b_fx_gt") orelse
            (RtName =:= "rt_b_fx_le") orelse
            (RtName =:= "rt_b_fx_ge") orelse
            (RtName =:= "rt_b_fx_eq") orelse
            (RtName =:= "rt_b_fxand") orelse
            (RtName =:= "rt_b_fxor") orelse
            (RtName =:= "rt_b_fxxor") orelse
            (RtName =:= "rt_b_fxshl") orelse
            (RtName =:= "rt_b_fxshr") orelse
            (RtName =:= "rt_b_f64_add") orelse
            (RtName =:= "rt_b_f64_sub") orelse
            (RtName =:= "rt_b_f64_mul") orelse
            (RtName =:= "rt_b_f64_div") orelse
            (RtName =:= "rt_b_f64_lt") orelse
            (RtName =:= "rt_b_f64_gt") orelse
            (RtName =:= "rt_b_f64_eq") orelse
            (RtName =:= "rt_b_f64_vec_ref") orelse
            (RtName =:= "rt_b_f64_vec_dot") orelse
            (RtName =:= "rt_b_f64_vec_dot_u") orelse
            (RtName =:= "rt_b_f64_vec_add") orelse
            (RtName =:= "rt_b_f64_vec_mul") orelse
            (RtName =:= "rt_b_f64_vec_scale") orelse
            (RtName =:= "rt_b_f32_vec_make") orelse
            (RtName =:= "rt_b_f32_vec_ref") orelse
            (RtName =:= "rt_b_f32_vec_dot") orelse
            (RtName =:= "rt_b_f32_vec_add") orelse
            (RtName =:= "rt_b_f32_vec_scale")) of
            true -> 2;
            false -> case ((RtName =:= "rt_b_functionp") orelse
                (RtName =:= "rt_b_futurep") orelse
                (RtName =:= "rt_b_f64p") orelse
                (RtName =:= "rt_b_f64_vecp") orelse
                (RtName =:= "rt_b_f32_vecp") orelse
                (RtName =:= "rt_b_f64") orelse
                (RtName =:= "rt_b_f64_i64") orelse
                (RtName =:= "rt_b_f64_to_int") orelse
                (RtName =:= "rt_b_f64_to_str") orelse
                (RtName =:= "rt_b_f64_sqrt") orelse
                (RtName =:= "rt_b_f64_floor") orelse
                (RtName =:= "rt_b_f64_ceil") orelse
                (RtName =:= "rt_b_f64_trunc") orelse
                (RtName =:= "rt_b_format_sexp") orelse
                (RtName =:= "rt_b_format_program") orelse
                (RtName =:= "rt_b_force") orelse
                (RtName =:= "rt_b_future") orelse
                (RtName =:= "rt_b_f64_vec_from_list") orelse
                (RtName =:= "rt_b_f64_vec_len") orelse
                (RtName =:= "rt_b_f64_vec_sum") orelse
                (RtName =:= "rt_b_f64_vec_sum_u") orelse
                (RtName =:= "rt_b_f64_vec_scale_u") orelse
                (RtName =:= "rt_b_f32_vec_from_list") orelse
                (RtName =:= "rt_b_f32_vec_len") orelse
                (RtName =:= "rt_b_f32_vec_sum")) of
                true -> 1;
                false -> case (RtName =:= "rt_b_f64_vec_axpy_u") of
                    true -> 2;
                    false -> case ((RtName =:= "rt_b_f64_vec_axpy") orelse
                        (RtName =:= "rt_b_f64_vec_set") orelse
                        (RtName =:= "rt_b_f32_vec_set")) of
                        true -> 3;
                        false -> -1
                    end
                end
            end
        end;
        103 -> case ((RtName =:= "rt_b_gt") orelse (RtName =:= "rt_b_ge")) of
            true -> 2;
            false -> -1
        end;
        104 -> case (RtName =:= "rt_b_hmac_sha256") of
            true -> 2;
            false -> -1
        end;
        105 -> case ((RtName =:= "rt_b_int") orelse
            (RtName =:= "rt_b_i64_vecp") orelse
            (RtName =:= "rt_b_i32_vecp") orelse
            (RtName =:= "rt_b_i64_vec_from_list") orelse
            (RtName =:= "rt_b_i64_vec_len") orelse
            (RtName =:= "rt_b_i64_vec_sum") orelse
            (RtName =:= "rt_b_i32_vec_from_list") orelse
            (RtName =:= "rt_b_i32_vec_len") orelse
            (RtName =:= "rt_b_i32_vec_sum")) of
            true -> 1;
            false -> case ((RtName =:= "rt_b_i64_vec_make") orelse
                (RtName =:= "rt_b_i64_vec_ref") orelse
                (RtName =:= "rt_b_i32_vec_make") orelse
                (RtName =:= "rt_b_i32_vec_ref") orelse
                (RtName =:= "rt_b_i32_vec_add") orelse
                (RtName =:= "rt_b_i32_vec_dot")) of
                true -> 2;
                false -> case ((RtName =:= "rt_b_i64_vec_set") orelse (RtName =:= "rt_b_i32_vec_set")) of
                    true -> 3;
                    false -> -1
                end
            end
        end;
        _ -> -1
    end.

%% `rt_b_*` arity-lookup helper for the high char buckets 'l'..'x' (handles 'l','m','n','p','r','s','u','v','w','x').
xa_be_x64_rt_fixed_arity_b_hi(RtName, C5) ->
    case C5 of
        108 -> case ((RtName =:= "rt_b_len") orelse (RtName =:= "rt_b_length")) of
            true -> 1;
            false -> case ((RtName =:= "rt_b_lt") orelse (RtName =:= "rt_b_le")) of
                true -> 2;
                false -> -1
            end
        end;
        109 -> case ((RtName =:= "rt_b_map_get") orelse
            (RtName =:= "rt_b_map_has") orelse
            (RtName =:= "rt_b_map_del") orelse
            (RtName =:= "rt_b_map_get_raw") orelse
            (RtName =:= "rt_b_map_has_raw") orelse
            (RtName =:= "rt_b_map_get_sym_raw") orelse
            (RtName =:= "rt_b_map_has_sym_raw") orelse
            (RtName =:= "rt_b_map_merge") orelse
            (RtName =:= "rt_b_member") orelse
            (RtName =:= "rt_b_make_pid")) of
            true -> 2;
            false -> case ((RtName =:= "rt_b_map_put") orelse
                (RtName =:= "rt_b_map_fold") orelse
                (RtName =:= "rt_b_map_get_id_sub") orelse
                (RtName =:= "rt_b_map_get_str_sub")) of
                true -> 3;
                false -> case ((RtName =:= "rt_b_mapp") orelse
                    (RtName =:= "rt_b_map_len") orelse
                    (RtName =:= "rt_b_map_keys") orelse
                    (RtName =:= "rt_b_map_from_pairs") orelse
                    (RtName =:= "rt_b_mmap_file") orelse
                    (RtName =:= "rt_b_monitor")) of
                    true -> 1;
                    false -> case (RtName =:= "rt_b_make_map") of
                        true -> 0;
                        false -> -1
                    end
                end
            end
        end;
        110 -> case (RtName =:= "rt_b_nth") of
            true -> 2;
            false -> case ((RtName =:= "rt_b_null") orelse
                (RtName =:= "rt_b_not") orelse
                (RtName =:= "rt_b_numberp") orelse
                (RtName =:= "rt_b_number_to_string")) of
                true -> 1;
                false -> case ((RtName =:= "rt_b_num_eq") orelse (RtName =:= "rt_b_node_listen")) of
                    true -> 2;
                    false -> case (RtName =:= "rt_b_node_connect") of
                        true -> 3;
                        false -> -1
                    end
                end
            end
        end;
        112 -> case ((RtName =:= "rt_b_pairp") orelse
            (RtName =:= "rt_b_pidp") orelse
            (RtName =:= "rt_b_parse_lisp") orelse
            (RtName =:= "rt_b_par_run") orelse
            (RtName =:= "rt_b_print_str") orelse
            (RtName =:= "rt_b_print_err_str") orelse
            (RtName =:= "rt_b_proc_spawn") orelse
            (RtName =:= "rt_b_proc_read_line") orelse
            (RtName =:= "rt_b_proc_wait")) of
            true -> 1;
            false -> case ((RtName =:= "rt_b_pmap") orelse
                (RtName =:= "rt_b_pmap_vec") orelse
                (RtName =:= "rt_b_proc_write")) of
                true -> 2;
                false -> case (RtName =:= "rt_b_put") of
                    true -> 3;
                    false -> case (RtName =:= "rt_b_pfold") of
                        true -> 4;
                        false -> -1
                    end
                end
            end
        end;
        114 -> case ((RtName =:= "rt_b_reverse") orelse
            (RtName =:= "rt_b_read_file") orelse
            (RtName =:= "rt_b_recv_timeout") orelse
            (RtName =:= "rt_b_recv_deadline") orelse
            (RtName =:= "rt_b_recv_mbox_raw") orelse
            (RtName =:= "rt_b_recv_stash_put")) of
            true -> 1;
            false -> case ((RtName =:= "rt_b_read_line") orelse
                (RtName =:= "rt_b_recv") orelse
                (RtName =:= "rt_b_recv_stash_take")) of
                true -> 0;
                false -> -1
            end
        end;
        115 -> case ((RtName =:= "rt_b_symbolp") orelse
            (RtName =:= "rt_b_stringp") orelse
            (RtName =:= "rt_b_slicep") orelse
            (RtName =:= "rt_b_string_length") orelse
            (RtName =:= "rt_b_slice_len") orelse
            (RtName =:= "rt_b_str") orelse
            (RtName =:= "rt_b_sym") orelse
            (RtName =:= "rt_b_string_downcase") orelse
            (RtName =:= "rt_b_string_to_symbol") orelse
            (RtName =:= "rt_b_symbol_to_string") orelse
            (RtName =:= "rt_b_string_to_number") orelse
            (RtName =:= "rt_b_sha256") orelse
            (RtName =:= "rt_b_sys_stat") orelse
            (RtName =:= "rt_b_sys_lstat") orelse
            (RtName =:= "rt_b_sys_readlink") orelse
            (RtName =:= "rt_b_sys_mkdir") orelse
            (RtName =:= "rt_b_sys_unlink") orelse
            (RtName =:= "rt_b_sys_readdir") orelse
            (RtName =:= "rt_b_sys_random_bytes") orelse
            (RtName =:= "rt_b_slice_to_string") orelse
            (RtName =:= "rt_b_slice_to_symbol") orelse
            (RtName =:= "rt_b_shm_ring_attach") orelse
            (RtName =:= "rt_b_shm_ring_close")) of
            true -> 1;
            false -> case ((RtName =:= "rt_b_string_ref") orelse
                (RtName =:= "rt_b_string_join") orelse
                (RtName =:= "rt_b_spawn") orelse
                (RtName =:= "rt_b_send") orelse
                (RtName =:= "rt_b_sys_rename") orelse
                (RtName =:= "rt_b_sys_exec") orelse
                (RtName =:= "rt_b_sys_fd_read_bytes") orelse
                (RtName =:= "rt_b_slice_ref") orelse
                (RtName =:= "rt_b_slice_eq")) of
                true -> 2;
                false -> case ((RtName =:= "rt_b_substring") orelse
                    (RtName =:= "rt_b_string_eq_at") orelse
                    (RtName =:= "rt_b_string_find") orelse
                    (RtName =:= "rt_b_slice") orelse
                    (RtName =:= "rt_b_shm_ring_call") orelse
                    (RtName =:= "rt_b_sys_fd_read_ptr") orelse
                    (RtName =:= "rt_b_sys_fd_read_exact_ptr") orelse
                    (RtName =:= "rt_b_sys_fd_write_ptr")) of
                    true -> 3;
                    false -> case (RtName =:= "rt_b_sys_fd_write_bytes") of
                        true -> 4;
                        false -> case ((RtName =:= "rt_b_sys_argv") orelse
                            (RtName =:= "rt_b_sys_time_ns") orelse
                            (RtName =:= "rt_b_sys_wall_seconds") orelse
                            (RtName =:= "rt_b_sys_getcwd") orelse
                            (RtName =:= "rt_b_self")) of
                            true -> 0;
                            false -> -1
                        end
                    end
                end
            end
        end;
        117 -> case ((RtName =:= "rt_b_unix_listen") orelse
            (RtName =:= "rt_b_unix_accept") orelse
            (RtName =:= "rt_b_unix_connect") orelse
            (RtName =:= "rt_b_unix_read_line") orelse
            (RtName =:= "rt_b_unix_close") orelse
            (RtName =:= "rt_b_u8_vecp") orelse
            (RtName =:= "rt_b_u8_vec_from_list") orelse
            (RtName =:= "rt_b_u8_vec_len") orelse
            (RtName =:= "rt_b_u8_vec_sum")) of
            true -> 1;
            false -> case ((RtName =:= "rt_b_unix_write") orelse
                (RtName =:= "rt_b_u8_vec_make") orelse
                (RtName =:= "rt_b_u8_vec_ref")) of
                true -> 2;
                false -> case ((RtName =:= "rt_b_unix_read_line_bounded") orelse
                    (RtName =:= "rt_b_unix_write_bounded") orelse
                    (RtName =:= "rt_b_u8_vec_set") orelse
                    (RtName =:= "rt_b_u8_vec_find")) of
                    true -> 3;
                    false -> -1
                end
            end
        end;
        118 -> case (RtName =:= "rt_b_vec_ref") of
            true -> 2;
            false -> case ((RtName =:= "rt_b_vecp") orelse (RtName =:= "rt_b_vec_len")) of
                true -> 1;
                false -> case (RtName =:= "rt_b_vec_set") of
                    true -> 3;
                    false -> -1
                end
            end
        end;
        119 -> case (RtName =:= "rt_b_write_stdout") of
            true -> 1;
            false -> case ((RtName =:= "rt_b_write_file") orelse (RtName =:= "rt_b_write_elf_raw")) of
                true -> 2;
                false -> -1
            end
        end;
        120 -> case (RtName =:= "rt_b_xa_try") of
            true -> 1;
            false -> case (RtName =:= "rt_b_xa_jit_call") of
                true -> 3;
                false -> -1
            end
        end;
        _ -> -1
    end.

%% Fast O(1) char-bucketed arity lookup for `rt_b_*` fixed-arity runtime helpers (returns -1 if unknown).
%% Dispatches to -lo (buckets 'a'..'i') or -hi (buckets 'l'..'x') to stay under the 150-LOC fn cap.
xa_be_x64_rt_fixed_arity_b(RtName) ->
    C5 = al_at(RtName, 5),
    case (C5 < 108) of
        true -> xa_be_x64_rt_fixed_arity_b_lo(RtName, C5);
        false -> xa_be_x64_rt_fixed_arity_b_hi(RtName, C5)
    end.

%% Lookup table for fixed-arity runtime helpers (O(1) char-bucketed dispatch; returns -1 if unknown).
xa_be_x64_rt_fixed_arity_1(RtName) ->
    case (al_len(RtName) < 6) of
        true -> -1;
        false -> case al_truthy(xa_word_rt_arity2_p(RtName)) of
            true -> 2;
            false -> case al_truthy(xa_word_rt_arity1_p(RtName)) of
                true -> 1;
                false -> case al_truthy(xa_word_rt_arity4_p(RtName)) of
                    true -> 4;
                    false -> case al_truthy(xa_word_rt_arity3_p(RtName)) of
                        true -> 3;
                        false -> case al_truthy(xa_word_rt_arity5_p(RtName)) of
                            true -> 5;
                            false -> case al_truthy(xa_word_rt_arity6_p(RtName)) of
                                true -> 6;
                                false -> case al_truthy(xa_word_rt_arity7_p(RtName)) of
                                    true -> 7;
                                    false -> case al_truthy(xa_word_rt_arity8_p(RtName)) of
                                        true -> 8;
                                        false -> case al_truthy(xa_word_rt_arity9_p(RtName)) of
                                            true -> 9;
                                            false -> case ((al_at(RtName, 3) =:= 98) andalso (al_at(RtName, 4) =:= 95)) of
                                                true -> xa_be_x64_rt_fixed_arity_b(RtName);
                                                false -> xa_be_x64_rt_fixed_arity_2(RtName)
                                            end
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

%% Lookup table for non-`rt_b_*` fixed-arity runtime helpers, or -1 if unknown.
xa_be_x64_rt_fixed_arity_2(RtName) ->
    case al_at(RtName, 3) of
        97 -> case (RtName =:= "rt_alloc") of
            true -> 1;
            false -> case ((RtName =:= "rt_add2") orelse (RtName =:= "rt_add2_fold")) of
                true -> 2;
                false -> case (RtName =:= "rt_alloc_clo") of
                    true -> 4;
                    false -> case ((RtName =:= "rt_arena_enter") orelse (RtName =:= "rt_arena_exit_mv")) of
                        true -> 0;
                        false -> case (RtName =:= "rt_arena_exit") of
                            true -> 1;
                            false -> case ((RtName =:= "rt_arena_unwind_to") orelse (RtName =:= "rt_arena_unwind_to_depth")) of
                                true -> 2;
                                false -> -1
                            end
                        end
                    end
                end
            end
        end;
        99 -> case ((RtName =:= "rt_cmp") orelse
            (RtName =:= "rt_cmp_i") orelse
            (RtName =:= "rt_cstr_to_num") orelse
            (RtName =:= "rt_call_clo_vec")) of
            true -> 2;
            false -> case ((RtName =:= "rt_call_clo") orelse (RtName =:= "rt_crc32c_hw")) of
                true -> 3;
                false -> case (RtName =:= "rt_clone_thread") of
                    true -> 4;
                    false -> -1
                end
            end
        end;
        100 -> case (RtName =:= "rt_div2") of
            true -> 2;
            false -> -1
        end;
        101 -> case (RtName =:= "rt_equal_bool") of
            true -> 2;
            false -> case ((RtName =:= "rt_err_i32_rng") orelse (RtName =:= "rt_err_u8_rng")) of
                true -> 0;
                false -> -1
            end
        end;
        102 -> case (RtName =:= "rt_ffi_state_get") of
            true -> 0;
            false -> case ((RtName =:= "rt_f64_unbox") orelse
                (RtName =:= "rt_f64_from_i64_u") orelse
                (RtName =:= "rt_f64_box") orelse
                (RtName =:= "rt_f64_box_slow") orelse
                (RtName =:= "rt_f64_to_str_raw") orelse
                (RtName =:= "rt_fbip_reverse") orelse
                (RtName =:= "rt_ffi_alloc_buf") orelse
                (RtName =:= "rt_ffi_state_set") orelse
                (RtName =:= "rt_ffi_secret_alloc") orelse
                (RtName =:= "rt_ffi_handle_new") orelse
                (RtName =:= "rt_ffi_handle_get") orelse
                (RtName =:= "rt_ffi_handle_take") orelse
                (RtName =:= "rt_ffi_handle_poison") orelse
                (RtName =:= "rt_ffi_handle_free") orelse
                (RtName =:= "rt_ffi_handle_valid_p") orelse
                (RtName =:= "rt_ffi_bmi2_probe")) of
                true -> 1;
                false -> case ((RtName =:= "rt_ffi_free_buf") orelse
                    (RtName =:= "rt_ffi_zeroize") orelse
                    (RtName =:= "rt_ffi_cbytes_to_val") orelse
                    (RtName =:= "rt_ffi_cmutbytes_to_val") orelse
                    (RtName =:= "rt_ffi_handle_set") orelse
                    (RtName =:= "rt_ffi_handle_put")) of
                    true -> 2;
                    false -> case ((RtName =:= "rt_fbip_vec_set") orelse
                        (RtName =:= "rt_fbip_map_put") orelse
                        (RtName =:= "rt_fbip_ffi_read_f64_vec_into") orelse
                        (RtName =:= "rt_ffi_f64_dot_ptr_u")) of
                        true -> 3;
                        false -> case (RtName =:= "rt_fbip_f64_vec_axpy_u") of
                            true -> 2;
                            false -> case ((RtName =:= "rt_ffi_leb128_dec_bmi2") orelse (RtName =:= "rt_ffi_leb128_enc_bmi2")) of
                                true -> 5;
                                false -> -1
                            end
                        end
                    end
                end
            end
        end;
        105 -> case (RtName =:= "rt_i64_to_val") of
            true -> 1;
            false -> -1
        end;
        106 -> case (RtName =:= "rt_jit_invoke_tramp") of
            true -> 7;
            false -> -1
        end;
        109 -> case ((RtName =:= "rt_mul2") orelse (RtName =:= "rt_mod2") orelse (RtName =:= "rt_mul2_fold")) of
            true -> 2;
            false -> case (RtName =:= "rt_map_get_str_range") of
                true -> 4;
                false -> -1
            end
        end;
        110 -> case (RtName =:= "rt_neg") of
            true -> 1;
            false -> -1
        end;
        112 -> case ((RtName =:= "rt_prim_oob") orelse (RtName =:= "rt_prim_oob_val")) of
            true -> 0;
            false -> -1
        end;
        114 -> case (RtName =:= "rt_rem_slot") of
            true -> 2;
            false -> -1
        end;
        115 -> case ((RtName =:= "rt_sub2") orelse (RtName =:= "rt_str_append2") orelse (RtName =:= "rt_sub2_fold")) of
            true -> 2;
            false -> case (RtName =:= "rt_sb_longjmp") of
                true -> 1;
                false -> case ((RtName =:= "rt_slice_chk") orelse
                    (RtName =:= "rt_str_range_to_str") orelse
                    (RtName =:= "rt_str_range_to_sym") orelse
                    (RtName =:= "rt_sha256_blocks_shani") orelse
                    (RtName =:= "rt_sha1_blocks_shani")) of
                    true -> 3;
                    false -> case (RtName =:= "rt_str_range_eq") of
                        true -> 4;
                        false -> -1
                    end
                end
            end
        end;
        117 -> case ((RtName =:= "rt_unwind_return") orelse (RtName =:= "rt_u64_to_val")) of
            true -> 1;
            false -> -1
        end;
        118 -> case ((RtName =:= "rt_val_to_i64") orelse (RtName =:= "rt_val_to_raw_i64")) of
            true -> 1;
            false -> case ((RtName =:= "rt_vref_f64s") orelse (RtName =:= "rt_vref_i64s")) of
                true -> 2;
                false -> -1
            end
        end;
        120 -> case ((RtName =:= "rt_x64_detect_avx2_fma") orelse
            (RtName =:= "rt_x64_detect_avx512vl_dq") orelse
            (RtName =:= "rt_x64_detect_sse41") orelse
            (RtName =:= "rt_x64_detect_sha_ni")) of
            true -> 0;
            false -> -1
        end;
        _ -> -1
    end.

%% Build the runtime ABI descriptor (name, arity, variadic-p, gc-p, clobbers, kind)
%% driving MIR safepoint flags and call.rt / tailcall.rt lowering.
xa_be_x64_rt_abi(RtName) ->
    VarP = xa_be_x64_rt_variadic_p(RtName),
    Arity = case al_truthy(VarP) of
        true -> -1;
        false -> xa_be_x64_rt_fixed_arity_1(RtName)
    end,
    GcP = (not al_truthy(xa_be_x64_rt_nogc_p(RtName))),
    Clobs = xa_be_x64_c_clobbers(),
    Kind = case al_truthy(VarP) of
        true -> variadic;
        false -> fixed
    end,
    [RtName, Arity, VarP, GcP, Clobs, Kind].

%% Map an x86-64 GPR name ("rax".."r15") to its hardware encoding index 0..15, or -1.
xa_be_x64_gpr_id(Rname) ->
    case (not is_list(Rname)) of
        true -> -1;
        false ->
            N = al_len(Rname),
            case (N =:= 3) of
                true -> case (not (al_at(Rname, 0) =:= 114)) of
                    true -> -1;
                    false ->
                        case al_at(Rname, 1) of
                            97 -> case (al_at(Rname, 2) =:= 120) of
                                true -> 0;
                                false -> -1
                            end;
                            99 -> case (al_at(Rname, 2) =:= 120) of
                                true -> 1;
                                false -> -1
                            end;
                            100 -> case al_at(Rname, 2) of
                                120 -> 2;
                                105 -> 7;
                                _ -> -1
                            end;
                            98 -> case al_at(Rname, 2) of
                                120 -> 3;
                                112 -> 5;
                                _ -> -1
                            end;
                            115 -> case al_at(Rname, 2) of
                                112 -> 4;
                                105 -> 6;
                                _ -> -1
                            end;
                            49 -> C2 = al_at(Rname, 2),
                            case ((C2 >= 48) andalso (C2 =< 53)) of
                                true -> al_wrap((10 + al_wrap((C2 - 48))));
                                false -> -1
                            end;
                            _ -> -1
                        end
                end;
                false -> case (N =:= 2) of
                    true -> case (not (al_at(Rname, 0) =:= 114)) of
                        true -> -1;
                        false ->
                            case al_at(Rname, 1) of
                                56 -> 8;
                                57 -> 9;
                                _ -> -1
                            end
                    end;
                    false -> -1
                end
            end
    end.

%% Map an x86-64 XMM register name ("xmm0".."xmm15") to its index 0..15, or -1.
xa_be_x64_xmm_id(Rname) ->
    case (not is_list(Rname)) of
        true -> -1;
        false ->
            N = al_len(Rname),
            case ((N =:= 4) andalso
                (al_at(Rname, 0) =:= 120) andalso
                (al_at(Rname, 1) =:= 109) andalso
                (al_at(Rname, 2) =:= 109)) of
                true -> C3 = al_at(Rname, 3),
                case ((C3 >= 48) andalso (C3 =< 57)) of
                    true -> al_wrap((C3 - 48));
                    false -> -1
                end;
                false -> case ((N =:= 5) andalso
                    (al_at(Rname, 0) =:= 120) andalso
                    (al_at(Rname, 1) =:= 109) andalso
                    (al_at(Rname, 2) =:= 109) andalso
                    (al_at(Rname, 3) =:= 49)) of
                    true -> C4 = al_at(Rname, 4),
                    case ((C4 >= 48) andalso (C4 =< 53)) of
                        true -> al_wrap((10 + al_wrap((C4 - 48))));
                        false -> -1
                    end;
                    false -> -1
                end
            end
    end.

%% Parse a 256-bit "ymmN" edge-copy location name (tagged by `xa-be-x64-ymm-loc` for 32-byte vector vregs) to its
%% register id, or -1.
xa_be_x64_ymm_id(Rname) ->
    case (not is_list(Rname)) of
        true -> -1;
        false ->
            N = al_len(Rname),
            case ((N =:= 4) andalso
                (al_at(Rname, 0) =:= 121) andalso
                (al_at(Rname, 1) =:= 109) andalso
                (al_at(Rname, 2) =:= 109)) of
                true -> C3 = al_at(Rname, 3),
                case ((C3 >= 48) andalso (C3 =< 57)) of
                    true -> al_wrap((C3 - 48));
                    false -> -1
                end;
                false -> case ((N =:= 5) andalso
                    (al_at(Rname, 0) =:= 121) andalso
                    (al_at(Rname, 1) =:= 109) andalso
                    (al_at(Rname, 2) =:= 109) andalso
                    (al_at(Rname, 3) =:= 49)) of
                    true -> C4 = al_at(Rname, 4),
                    case ((C4 >= 48) andalso (C4 =< 53)) of
                        true -> al_wrap((10 + al_wrap((C4 - 48))));
                        false -> -1
                    end;
                    false -> -1
                end
            end
    end.

%% Retag an XMM register location of a 32-byte vector vreg as "ymmN" so parallel copies move all 256 bits; a
%% 256-bit vector is never spilled (its 16-byte slots cannot hold it), so any other location fails closed.
xa_be_x64_ymm_loc(Loc) ->
    Xid = xa_be_x64_xmm_id(Loc),
    case (Xid >= 0) of
        true -> ("ymm" ++ al_str(Xid));
        false -> error(("x64 SIMD: 256-bit vector not register-resident at a block edge: " ++ format_sexp(Loc)))
    end.

%% Frame descriptor:
%% (vec 'x64-frame counted-p frameless-p n-gc-ra max-stage-slots n-tot
%%      stage-start saved-roots-regs saved-raw-offs raw-off-map
%%      tmp0-off tmp1-off tmp2-off tmp3-off raw-sub total-frame-bytes vrep-m has-simd live-m
%%      prof-fid prof-off alloca-base alloca-map
%%      pos-after-prof top-used xloc-map fscan-fl tier2-out-bytes [xmm15-scratch-p])
%% Frame accessor: whether the prologue emits a GC-scanned counted slot header.
xa_be_x64_fr_counted_p(Fr) ->
    al_at(Fr, 1).

%% Frame accessor: whether the function omits push rbp / mov rbp, rsp completely.
xa_be_x64_fr_frameless_p(Fr) ->
    al_at(Fr, 2).

%% Frame accessor: count of RA-assigned GC spill slots plus saved callee-root slots.
xa_be_x64_fr_n_gc_ra(Fr) ->
    al_at(Fr, 3).

%% Frame accessor: peak GC-rooted call/closure/arena staging slots needed in this function.
xa_be_x64_fr_max_stage(Fr) ->
    al_at(Fr, 4).

%% Frame accessor: total GC-scanned qwords pushed below rbp (RA GC slots + staging slots).
xa_be_x64_fr_n_tot(Fr) ->
    al_at(Fr, 5).

%% Frame accessor: starting GC-slot index of the reusable call/closure staging area.
xa_be_x64_fr_stage_start(Fr) ->
    al_at(Fr, 6).

%% Frame accessor: ordered list of callee-saved root GPR names preserved across the call.
xa_be_x64_fr_saved_roots(Fr) ->
    al_at(Fr, 7).

%% Frame accessor: (reg . rbp-disp) pairs for saving callee-saved roots in uncounted frames.
xa_be_x64_fr_saved_raw_offs(Fr) ->
    al_at(Fr, 8).

%% Frame accessor: map from RA raw/SIMD spill slot index to negative rbp byte displacement.
xa_be_x64_fr_raw_map(Fr) ->
    al_at(Fr, 9).

%% Frame accessor: rbp offset of 16B-aligned backend scratch region tmp0.
xa_be_x64_fr_tmp0(Fr) ->
    al_at(Fr, 10).

%% Frame accessor: rbp offset of 16B-aligned backend scratch region tmp1.
xa_be_x64_fr_tmp1(Fr) ->
    al_at(Fr, 11).

%% Frame accessor: rbp offset of 16B-aligned backend scratch region tmp2.
xa_be_x64_fr_tmp2(Fr) ->
    al_at(Fr, 12).

%% Frame accessor: rbp offset of 16B-aligned backend scratch region tmp3.
xa_be_x64_fr_tmp3(Fr) ->
    al_at(Fr, 13).

%% Frame accessor: bytes to subtract from rsp below the pushed GC header+slots.
xa_be_x64_fr_raw_sub(Fr) ->
    al_at(Fr, 14).

%% Frame accessor: total 16B-aligned frame bytes allocated below saved rbp.
xa_be_x64_fr_tot_bytes(Fr) ->
    al_at(Fr, 15).

%% Frame accessor: vreg id -> normalized representation (e.g. "simd", "f64", "val"), the MIR bridge's vector indexed by
%% vreg id or a map; read it through xa-air-ra-vrep-get.
xa_be_x64_fr_vrep_m(Fr) ->
    al_at(Fr, 16).

%% Frame accessor: whether any vreg uses 128-bit SIMD, forcing 16-byte XMM save/restore.
xa_be_x64_fr_has_simd(Fr) ->
    al_at(Fr, 17).

%% Frame accessor: set of vreg ids with non-negative live intervals (filters dead defs/params).
xa_be_x64_fr_live_m(Fr) ->
    al_at(Fr, 18).

%% Frame accessor: numeric profiler function id from (prof-fid N), or nil when unprofiled.
xa_be_x64_fr_prof_fid(Fr) ->
    al_at(Fr, 19).

%% Frame accessor: rbp offset of the 8-byte RDTSC entry timestamp slot when profiling is enabled.
xa_be_x64_fr_prof_off(Fr) ->
    al_at(Fr, 20).

%% Frame accessor: lowest negative rbp displacement anchoring l.alloca raw stack buffers.
xa_be_x64_fr_alloca_base(Fr) ->
    al_at(Fr, 21).

%% Frame accessor: map from l.alloca destination vreg name to byte offset from alloca-base.
xa_be_x64_fr_alloca_map(Fr) ->
    al_at(Fr, 22).

%% Frame accessor: frame byte offset immediately after the optional profiler timestamp slot.
xa_be_x64_fr_pos_after_prof(Fr) ->
    al_at(Fr, 23).

%% Frame accessor: total bytes occupied by GC header and slots above the raw frame area.
xa_be_x64_fr_top_used(Fr) ->
    al_at(Fr, 24).

%% Frame accessor: pre-resolved concrete x86-64 operands, a vector indexed by vreg id (xa-be-x64-build-xloc-vec) or an
%% AIR vreg name -> operand map; read them through xa-be-x64-vreg-loc.
xa_be_x64_fr_xloc_map(Fr) ->
    al_at(Fr, 25).

%% Frame accessor: bytes of the Tier-2 outgoing argument area reserved below the frame (0 for hand-built frames), so
%% frame trimming and compaction never shrink it.
xa_be_x64_fr_tier2_out_bytes(Fr) ->
    case (al_len(Fr) > 27) of
        true -> al_at(Fr, 27);
        false -> 0
    end.

%% Test whether an AIR attribute list carries a truthy boolean flag (bare or (key val)).
xa_be_x64_attr_flag_p(Attrs, Key) ->
    H = xa_air_v_get_attr(Attrs, Key),
    case (H =:= nil orelse H =:= []) of
        true -> xa_air_v_has_attr_p(Attrs, Key);
        false -> (not al_null(al_cdr(H)))
    end.

%% True when operand `op` is a vreg defined by `l.shl x k` with a constant 3 <= k < 64: its low three bits are
%% already zero, so an `l.fix.word` tag mask on it is a no-op.
xa_be_x64_op_shl3_p(Op, AirFn) ->
    case (not (xa_air_v_op_tag(Op) =:= var)) of
        true -> nil;
        false ->
            Ve = xa_air_v_val_entry(xa_air_v_op_arg1(Op), xa_air_fn_valtbl(AirFn)),
            case ((Ve =:= nil orelse Ve =:= []) orelse
                (not (al_str(al_nth(5, Ve)) =:= "l.shl")) orelse
                (not is_number(al_nth(3, Ve))) orelse
                (not is_number(al_nth(4, Ve))) orelse
                (al_nth(3, Ve) < 0) orelse
                (al_nth(4, Ve) < 0) orelse
                (al_nth(3, Ve) >= xa_air_v_nblks(xa_air_fn_blocks(AirFn)))) of
                true -> nil;
                false ->
                    Blk = xa_air_v_blk_at(xa_air_fn_blocks(AirFn), al_nth(3, Ve)),
                    Insts = xa_air_blk_insts(Blk),
                    Dins = case (al_nth(4, Ve) < xa_air_v_ninsts(Insts)) of
                        true -> xa_air_v_inst_at(Insts, al_nth(4, Ve));
                        false -> nil
                    end,
                    Dds = case (Dins =:= nil orelse Dins =:= []) of
                        true -> nil;
                        false -> xa_air_inst_dsts(Dins)
                    end,
                    A = case (Dins =:= nil orelse Dins =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Dins)
                    end,
                    ((not (Dins =:= nil orelse Dins =:= [])) andalso
                        (al_str(xa_air_inst_op(Dins)) =:= "l.shl") andalso
                        (is_list(Dds) andalso Dds =/= []) andalso
                        al_null(al_cdr(Dds)) andalso
                        (xa_air_v_dst_name(al_car(Dds)) =:= xa_air_v_op_arg1(Op)) andalso
                        (al_str(xa_air_v_dst_type(al_car(Dds))) =:= "i64") andalso
                        (is_list(A) andalso A =/= []) andalso
                        al_pairp(al_cdr(A)) andalso
                        (xa_air_v_op_tag(al_nth(1, A)) =:= 'imm-i') andalso
                        is_number(xa_air_v_op_arg1(al_nth(1, A))) andalso
                        (xa_air_v_op_arg1(al_nth(1, A)) >= 3) andalso
                        (xa_air_v_op_arg1(al_nth(1, A)) < 64))
            end
    end.

%% Verify all switch arm keys are fixnum-sized integers and find their [min, max] bounds.
xa_be_x64_switch_jtbl_scan(Arms, ScrutValP, Mn, Mx, N) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> [N, Mn, Mx];
        false ->
            Key = xa_air_v_op_arg1(al_car(Arms)),
            case ((not is_number(Key)) orelse is_float(Key) orelse (not al_truthy(xa_be_x64_fixnum_fits(Key)))) of
                true -> nil;
                false ->
                    Nmn = case ((Mn =:= nil orelse Mn =:= []) orelse (Key < Mn)) of
                        true -> Key;
                        false -> Mn
                    end,
                    Nmx = case ((Mx =:= nil orelse Mx =:= []) orelse (Key > Mx)) of
                        true -> Key;
                        false -> Mx
                    end,
                    xa_be_x64_switch_jtbl_scan(al_cdr(Arms), ScrutValP, Nmn, Nmx, al_wrap((N + 1)))
            end
    end.

%% Jump-table metadata of a switch in air-fn, or nil for a small switch of a `leaf-nojt` clone (compare chain instead).
xa_be_x64_switch_jtbl_info_fn(AirFn, Args, Valtbl) ->
    xa_be_leaf_nojt_jinfo(xa_be_leaf_nojt_p(AirFn), xa_be_x64_switch_jtbl_info(Args, Valtbl)).

%% Decide whether a switch terminator qualifies for dense jump-table lowering
%% (>=4 integer arms, span <= 256, density <= 2*n + 8) and extract its dispatch descriptor.
xa_be_x64_switch_jtbl_info(Args, Valtbl) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false ->
            OpScrut = al_car(Args),
            Sty = xa_air_v_op_type(OpScrut, Valtbl),
            ScrutValP = xa_air_v_type_is_p(Sty, "val"),
            RevRest = lists:reverse(al_cdr(Args)),
            DefBref = al_car(RevRest),
            Arms = lists:reverse(al_cdr(RevRest)),
            Sc = xa_be_x64_switch_jtbl_scan(Arms, ScrutValP, nil, nil, 0),
            case (Sc =:= nil orelse Sc =:= []) of
                true -> nil;
                false ->
                    N = al_nth(0, Sc),
                    Mn = al_nth(1, Sc),
                    Mx = al_nth(2, Sc),
                    Span = ((Mx - Mn) + 1),
                    case ((N >= 4) andalso (Span > 0) andalso (Span =< 256) andalso (Span =< (al_wrap((2 * N)) + 8))) of
                        true -> [OpScrut, ScrutValP, Mn, Span, Arms, DefBref];
                        false -> nil
                    end
            end
    end.

%% Survey raw spill slots and SIMD reps together. Cache each assigned location in reverse vreg order,
%% using RA's dense allocation when available and its id-keyed map for the unchecked/legacy path.
% local
xa_be_x64_scan_raw_slots(Vregs, I, N, LocMap, LocVec, SimdM, MaxIdx, HasSimd, Locs) ->
    case (I >= N) of
        true -> al_vec([SimdM, MaxIdx, Locs, HasSimd]);
        false ->
            Vr = al_at(Vregs, I),
            SimdP = (xa_air_ra_vreg_rep(Vr) =:= "simd"),
            Loc = case al_truthy(LocVec) of
                true -> al_at(LocVec, I);
                false -> maps:get(xa_air_ra_vreg_id(Vr), LocMap, nil)
            end,
            case al_truthy(xa_air_ra_raw_slot_p(Loc)) of
                true ->
                    Sidx = al_nth(1, Loc),
                    Nmax = case (Sidx > MaxIdx) of
                        true -> Sidx;
                        false -> MaxIdx
                    end,
                    Nsm = case al_truthy(SimdP) of
                        true -> al_put(SimdM, Sidx, true);
                        false -> SimdM
                    end,
                    xa_be_x64_scan_raw_slots(
                        Vregs,
                        al_wrap((I + 1)),
                        N,
                        LocMap,
                        LocVec,
                        Nsm,
                        Nmax,
                        case HasSimd of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> SimdP end,
                        al_cons(Loc, Locs)
                    );
                false ->
                    xa_be_x64_scan_raw_slots(
                        Vregs,
                        al_wrap((I + 1)),
                        N,
                        LocMap,
                        LocVec,
                        SimdM,
                        MaxIdx,
                        case HasSimd of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> SimdP end,
                        al_cons(Loc, Locs)
                    )
            end
    end.

%% Partition raw spill slot indices 0..max into 16-byte SIMD slots and 8-byte scalar slots.
% -spec xa_be_x64_split_raw_slots(integer(), integer(), any(), xa_be_x64_i64_list(), xa_be_x64_i64_list()) -> {xa_be_x64_i64_list(), xa_be_x64_i64_list()}.
xa_be_x64_split_raw_slots(I, MaxIdx, SimdM, S16Acc, S8Acc) ->
    case (I > MaxIdx) of
        true -> al_cons(lists:reverse(S16Acc), lists:reverse(S8Acc));
        false -> case maps:is_key(I, SimdM) of
            true -> xa_be_x64_split_raw_slots(al_wrap((I + 1)), MaxIdx, SimdM, al_cons(I, S16Acc), S8Acc);
            false -> xa_be_x64_split_raw_slots(al_wrap((I + 1)), MaxIdx, SimdM, S16Acc, al_cons(I, S8Acc))
        end
    end.

%% Assign 16-byte-aligned negative rbp offsets to each SIMD raw spill slot.
% -spec xa_be_x64_map_16b_slots(xa_be_x64_i64_list(), integer(), xa_be_x64_slot_map()) -> xa_be_x64_slot_map().
xa_be_x64_map_16b_slots(Slots, BasePos, M) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> M;
        false ->
            Npos = al_wrap((BasePos + 16)),
            xa_be_x64_map_16b_slots(al_cdr(Slots), Npos, al_put(M, al_car(Slots), al_wrap((0 - Npos))))
    end.

%% Assign 8-byte negative rbp offsets to each scalar raw spill slot.
% -spec xa_be_x64_map_8b_slots(xa_be_x64_i64_list(), integer(), xa_be_x64_slot_map()) -> xa_be_x64_slot_map().
xa_be_x64_map_8b_slots(Slots, BasePos, M) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> M;
        false ->
            Npos = al_wrap((BasePos + 8)),
            xa_be_x64_map_8b_slots(al_cdr(Slots), Npos, al_put(M, al_car(Slots), al_wrap((0 - Npos))))
    end.

%% Unwrap RA saved-root entries into a plain list of callee-saved GPR names.
% -spec xa_be_x64_extract_root_regs(any(), xa_be_x64_str_list()) -> xa_be_x64_str_list().
xa_be_x64_extract_root_regs(SavedRoots, Acc) ->
    case (SavedRoots =:= nil orelse SavedRoots =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(SavedRoots),
            R = case (is_list(It) andalso It =/= []) of
                true -> al_cdr(It);
                false -> It
            end,
            xa_be_x64_extract_root_regs(al_cdr(SavedRoots), al_cons(R, Acc))
    end.

%% Assign 8-byte negative rbp save offsets for callee-saved roots in uncounted frames.
% -spec xa_be_x64_map_saved_regs(xa_be_x64_str_list(), integer(), xa_be_x64_reg_off_list()) -> xa_be_x64_reg_off_list().
xa_be_x64_map_saved_regs(Regs, BasePos, Acc) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Npos = al_wrap((BasePos + 8)),
            xa_be_x64_map_saved_regs(
                al_cdr(Regs),
                Npos,
                al_cons(al_cons(al_car(Regs), al_wrap((0 - Npos))), Acc)
            )
    end.

%% Scan uncounted `(reg-name . rbp-off)` pairs to collect qword slot indices `q12`/`q13` (`(-off)/8` in 2..6).
% local
xa_be_x64_nhr_hdr_scan(Pairs, Q12, Q13) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true ->
            case ((Q12 =:= 0) andalso (Q13 =:= 0)) of
                true -> 0;
                false -> (1515870720 bor (al_wrap((Q12 bsl 4)) bor Q13))
            end;
        false ->
            P = al_car(Pairs),
            Rn = al_car(P),
            Q = (al_wrap((0 - al_cdr(P))) bsr 3),
            case (Rn =:= "r12") of
                true -> case ((Q >= 2) andalso (Q =< 6)) of
                    true -> xa_be_x64_nhr_hdr_scan(al_cdr(Pairs), Q, Q13);
                    false -> error("x64: r12 save slot out of compact no-heap-regs range")
                end;
                false -> case (Rn =:= "r13") of
                    true -> case ((Q >= 2) andalso (Q =< 6)) of
                        true -> xa_be_x64_nhr_hdr_scan(al_cdr(Pairs), Q12, Q);
                        false -> error("x64: r13 save slot out of compact no-heap-regs range")
                    end;
                    false -> xa_be_x64_nhr_hdr_scan(al_cdr(Pairs), Q12, Q13)
                end
            end
    end.

%% Compute the uncounted `[rbp - 8]` header immediate: `0` normally, or `0x5A5A5A00 | (q12 << 4) | q13` when `r12`/`r13`
%% are saved (skipped by GC since `>= 65536`; walked and cleared by `rt_restore_heap_regs` on error traps).
xa_be_x64_nhr_hdr_tag(SavedRawOffs) ->
    xa_be_x64_nhr_hdr_scan(SavedRawOffs, 0, 0).

%% True when a register name list contains either nursery heap register (`r12` or `r13`).
% local
xa_be_x64_has_heap_reg_p(Regs) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> nil;
        false -> case ((al_car(Regs) =:= "r12") orelse (al_car(Regs) =:= "r13")) of
            true -> true;
            false -> xa_be_x64_has_heap_reg_p(al_cdr(Regs))
        end
    end.

%% Count GPR versus FP/SIMD function parameters to detect SysV register overflow (>6 GPR or >8 XMM).
% -spec xa_be_x64_count_params_kinds(any(), integer(), integer()) -> xa_be_x64_i64_pair().
xa_be_x64_count_params_kinds(Params, Gcnt, Fcnt) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> al_cons(Gcnt, Fcnt);
        false ->
            Pty = xa_air_v_param_type(al_car(Params)),
            Rk = xa_air_ra_rep_kind(
                xa_air_ra_norm_rep(
                    case (Pty =:= nil orelse Pty =:= []) of
                        true -> "val";
                        false -> Pty
                    end
                )
            ),
            case ((Rk =:= fp) orelse (Rk =:= simd)) of
                true -> xa_be_x64_count_params_kinds(al_cdr(Params), Gcnt, al_wrap((Fcnt + 1)));
                false -> xa_be_x64_count_params_kinds(al_cdr(Params), al_wrap((Gcnt + 1)), Fcnt)
            end
    end.

%% Count GPR versus FP/SIMD call arguments to detect extra-arg staging needs.
% -spec xa_be_x64_count_args_kinds(any(), integer(), integer(), any()) -> xa_be_x64_i64_pair().
xa_be_x64_count_args_kinds(Args, Gcnt, Fcnt, Valtbl) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(Gcnt, Fcnt);
        false ->
            Oty = xa_air_v_op_type(al_car(Args), Valtbl),
            Rk = xa_air_ra_rep_kind(
                xa_air_ra_norm_rep(
                    case (Oty =:= nil orelse Oty =:= []) of
                        true -> "val";
                        false -> Oty
                    end
                )
            ),
            case ((Rk =:= fp) orelse (Rk =:= simd)) of
                true -> xa_be_x64_count_args_kinds(al_cdr(Args), Gcnt, al_wrap((Fcnt + 1)), Valtbl);
                false -> xa_be_x64_count_args_kinds(al_cdr(Args), al_wrap((Gcnt + 1)), Fcnt, Valtbl)
            end
    end.

%% Return true if a call's arguments exceed x86-64's 6 GPR or 8 XMM argument registers.
xa_be_x64_extra_args_need_p(Args, Valtbl) ->
    Kc = xa_be_x64_count_args_kinds(Args, 0, 0, Valtbl),
    ((al_car(Kc) > 6) orelse (al_cdr(Kc) > 8)).

%% Check whether a resolved parallel-copy sequence touches frame-relative scratch slots.
xa_be_x64_movs_need_tmp_p(Movs) ->
    case (Movs =:= nil orelse Movs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            D = al_nth(1, al_car(Movs)),
            S = al_nth(2, al_car(Movs)),
            (((is_list(D) andalso D =/= []) andalso
                    ((al_car(D) =:= 'scratch-slot') orelse
                        (al_car(D) =:= 'fp-tmp') orelse
                        (al_car(D) =:= 'fp-tmp2') orelse
                        (al_car(D) =:= 'simd-tmp') orelse
                        (al_car(D) =:= 'simd-tmp2') orelse
                        (al_car(D) =:= 'ymm-tmp'))) orelse
                ((is_list(S) andalso S =/= []) andalso
                    ((al_car(S) =:= 'scratch-slot') orelse
                        (al_car(S) =:= 'fp-tmp') orelse
                        (al_car(S) =:= 'fp-tmp2') orelse
                        (al_car(S) =:= 'simd-tmp') orelse
                        (al_car(S) =:= 'simd-tmp2') orelse
                        (al_car(S) =:= 'ymm-tmp'))))
        end) of
            true -> true;
            false -> xa_be_x64_movs_need_tmp_p(al_cdr(Movs))
        end
    end.

%% Check whether any RA-generated parallel copy in the function requires frame scratch slots.
xa_be_x64_parcopies_need_tmp_p(Pcs) ->
    case (Pcs =:= nil orelse Pcs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_movs_need_tmp_p(al_nth(2, al_car(Pcs)))) of
            true -> true;
            false -> xa_be_x64_parcopies_need_tmp_p(al_cdr(Pcs))
        end
    end.

%% Scan all blocks to determine if any instruction or terminator can invoke a runtime/callee
%% (disqualifying frameless leaf emission).
xa_be_x64_fn_has_any_call_p(Blks, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            Ni = xa_air_v_ninsts(Insts),
            Term = xa_air_blk_term(Blk),
            TmOp = case (Term =:= nil orelse Term =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Term))
            end,
            case (al_truthy(xa_be_x64_insts_have_call_p(Insts, 0, Ni)) orelse
                (TmOp =:= "tailcall.clo") orelse
                (TmOp =:= "tailcall.rt") orelse
                (TmOp =:= "h.catch-ret") orelse
                ((TmOp =:= "trap") andalso
                    al_pairp(xa_air_term_args(Term)) andalso
                    (al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(Term)))) =:= "user"))) of
                true -> true;
                false -> xa_be_x64_fn_has_any_call_p(Blks, al_wrap((I + 1)), N)
            end
    end.

%% Check whether a block's instruction vector contains any call, allocation, WB, arena, catch, or memset op.
xa_be_x64_insts_have_call_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            case ((Op =:= "call") orelse
                (Op =:= "call.u") orelse
                (Op =:= "call.clo") orelse
                (Op =:= "call.rt") orelse
                (Op =:= "call.ext") orelse
                (Op =:= "call.ext.raw") orelse
                (Op =:= "h.mv.call") orelse
                (Op =:= "l.alloc") orelse
                (Op =:= "l.alloc.fill") orelse
                (Op =:= "l.store.wb") orelse
                (Op =:= "h.arena.enter") orelse
                (Op =:= "h.arena.exit") orelse
                (Op =:= "h.catch.enter") orelse
                (Op =:= "l.memset") orelse
                ((Op =:= "h.clo.new") andalso (xa_list_len(Args) > 1))) of
                true -> true;
                false -> xa_be_x64_insts_have_call_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% Compute how many GC-rooted staging qwords one instruction needs across a safepoint
%% (closure/variadic argv, multi-value arena exit, closure env capture, or alloc.fill).
xa_be_x64_inst_stage_need(Ins) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    case ((Op =:= "call.clo") orelse (Op =:= "h.mv.call")) of
        true -> xa_be_x64_max2(0, al_wrap((xa_list_len(Args) - 1)));
        false -> case (Op =:= "call.rt") of
            true -> RtName = xa_air_v_callee_name(Args),
            case (is_list(RtName) andalso al_truthy(xa_be_x64_rt_variadic_p(RtName))) of
                true -> xa_be_x64_max2(0, al_wrap((xa_list_len(Args) - 1)));
                false -> 0
            end;
            false -> case (Op =:= "h.arena.exit") of
                true -> case (xa_list_len(Dsts) > 1) of
                    true -> xa_list_len(Args);
                    false -> 0
                end;
                false -> case ((Op =:= "h.clo.new") andalso (xa_list_len(Args) > 1)) of
                    true -> xa_list_len(Args);
                    false -> case (Op =:= "l.alloc.fill") of
                        true -> 1;
                        false -> 0
                    end
                end
            end
        end
    end.

%% Compute GC-rooted staging qwords required by tailcall.clo, variadic tailcall.rt, or user trap.
xa_be_x64_term_stage_need(Term) ->
    case (Term =:= nil orelse Term =:= []) of
        true -> 0;
        false ->
            Op = al_str(xa_air_term_op(Term)),
            Args = xa_air_term_args(Term),
            case (Op =:= "tailcall.clo") of
                true -> xa_be_x64_max2(0, al_wrap((xa_list_len(Args) - 1)));
                false -> case (Op =:= "tailcall.rt") of
                    true -> RtName = xa_air_v_callee_name(Args),
                    case (is_list(RtName) andalso al_truthy(xa_be_x64_rt_variadic_p(RtName))) of
                        true -> xa_be_x64_max2(0, al_wrap((xa_list_len(Args) - 1)));
                        false -> 0
                    end;
                    false -> case (Op =:= "trap") of
                        true -> case ((is_list(Args) andalso Args =/= []) andalso
                            (al_str(xa_air_v_op_arg1(al_car(Args))) =:= "user")) of
                            true -> xa_be_x64_max2(0, al_wrap((xa_list_len(Args) - 1)));
                            false -> 0
                        end;
                        false -> 0
                    end
                end
            end
    end.

%% Compute the maximum staging slot requirement across a single block's instructions.
xa_be_x64_blk_max_stage(Insts, I, N, Mx) ->
    case (I >= N) of
        true -> Mx;
        false ->
            Need = xa_be_x64_inst_stage_need(xa_air_v_inst_at(Insts, I)),
            xa_be_x64_blk_max_stage(Insts, al_wrap((I + 1)), N, xa_be_x64_max2(Mx, Need))
    end.

%% True when `l.cpu.has` arguments `args` name `avx2-fma`, which lowers to one load of a cached runtime flag (no CPUID,
%% so no fixed-register clobbers and no rbx save slot).
xa_be_x64_cpu_has_flag_p(Args) ->
    case (is_list(Args) andalso Args =/= []) of
        true ->
            case al_pairp(al_car(Args)) of
                true ->
                    case is_list(xa_air_v_op_arg1(al_car(Args))) of
                        true ->
                            begin
                                F = string:lowercase(xa_air_v_op_arg1(al_car(Args))),
                                ((F =:= "avx2-fma") orelse (F =:= "f16c") orelse (F =:= "sse41"))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Conservatively detect instructions whose lowering may spill a register to [rbp+tmp0..tmp3].
xa_be_x64_inst_may_use_tmp_p(Ins) ->
    Op = al_str(xa_air_inst_op(Ins)),
    ((Op =:= "l.bswap") orelse
        (Op =:= "l.rotr32") orelse
        ((Op =:= "l.cpu.has") andalso (not al_truthy(xa_be_x64_cpu_has_flag_p(xa_air_inst_args(Ins))))) orelse
        (Op =:= "l.fence") orelse
        (Op =:= "l.sys") orelse
        (Op =:= "l.xchg") orelse
        (Op =:= "l.xadd") orelse
        (Op =:= "l.cas") orelse
        (Op =:= "l.fma") orelse
        (Op =:= "l.fmsub") orelse
        (Op =:= "l.fsqrt") orelse
        (Op =:= "l.ffloor") orelse
        (Op =:= "l.fceil") orelse
        (Op =:= "l.ftrunc") orelse
        (Op =:= "l.fadd") orelse
        (Op =:= "l.fsub") orelse
        (Op =:= "l.fmul") orelse
        (Op =:= "l.fdiv") orelse
        (Op =:= "l.fmin") orelse
        (Op =:= "l.fmax") orelse
        (Op =:= "l.fcmp") orelse
        (Op =:= "l.cvt.i64.f64") orelse
        (Op =:= "l.cvt.f64.i64") orelse
        (Op =:= "l.cvt.f32.f64") orelse
        (Op =:= "l.cvt.f64.f32") orelse
        (Op =:= "l.add.ovf") orelse
        (Op =:= "l.sub.ovf") orelse
        (Op =:= "l.mul.ovf") orelse
        (Op =:= "l.add.c") orelse
        (Op =:= "l.sub.c") orelse
        (Op =:= "l.load") orelse
        (Op =:= "l.load.imm") orelse
        (Op =:= "l.load.vol") orelse
        (Op =:= "l.load.acq") orelse
        (Op =:= "l.load.sc") orelse
        (Op =:= "l.loadx") orelse
        (Op =:= "l.store") orelse
        (Op =:= "l.store.vol") orelse
        (Op =:= "l.store.rel") orelse
        (Op =:= "l.store.sc") orelse
        (Op =:= "l.storex") orelse
        (Op =:= "l.tc.load") orelse
        (Op =:= "l.tc.store") orelse
        (Op =:= "v.load") orelse
        (Op =:= "v.store") orelse
        (Op =:= "v.add") orelse
        (Op =:= "v.mul") orelse
        (Op =:= "v.min") orelse
        (Op =:= "v.max") orelse
        (Op =:= "v.div") orelse
        (Op =:= "v.sqrt") orelse
        (Op =:= "v.fma") orelse
        (Op =:= "v.cmpeq") orelse
        (Op =:= "v.cmpgt") orelse
        (Op =:= "v.movemask") orelse
        (Op =:= "v.broadcast") orelse
        (Op =:= "v.pack") orelse
        (Op =:= "v.packh") orelse
        (Op =:= "v.reduce") orelse
        (Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.ge") orelse
        (Op =:= "l.ult") orelse
        (Op =:= "l.ule") orelse
        (Op =:= "l.ugt") orelse
        (Op =:= "l.uge")).

%% Conservatively detect terminators (multi-arg tailcalls, jump-table switches, MV ret)
%% that may require rbp-relative scratch slots.
xa_be_x64_term_may_use_tmp_p(Tm, Valtbl, Nojt) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> nil;
        false ->
            Op = al_str(xa_air_term_op(Tm)),
            Args = xa_air_term_args(Tm),
            case case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u") orelse (Op =:= "tailcall.rt")) of
                true ->
                    case (is_list(Args) andalso Args =/= []) of
                        true ->
                            begin
                                Kc = xa_be_x64_count_args_kinds(al_cdr(Args), 0, 0, Valtbl),
                                ((al_car(Kc) > 6) orelse (al_cdr(Kc) >= 2))
                            end;
                        false -> nil
                    end;
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (((Op =:= "switch") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            ((not (xa_air_v_op_tag(al_car(Args)) =:= var)) orelse
                                (not al_null(xa_be_leaf_nojt_jinfo(Nojt, xa_be_x64_switch_jtbl_info(Args, Valtbl)))))) orelse
                        ((Op =:= "ret") andalso (xa_list_len(Args) > 1)))
            end
    end.

%% Check whether any instruction in a block may use frame scratch slots.
xa_be_x64_blk_uses_tmp_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_inst_may_use_tmp_p(xa_air_v_inst_at(Insts, I))) of
            true -> true;
            false -> xa_be_x64_blk_uses_tmp_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% Check whether any block or terminator in a function may require rbp-relative scratch slots (nojt: a `leaf-nojt` fn,
%% whose small switches lower without jump tables; see xa-be-x64-switch-jtbl-info-fn).
xa_be_x64_fn_uses_tmp_p(Blks, I, N, Valtbl, Nojt) ->
    case (I >= N) of
        true -> nil;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            case (al_truthy(xa_be_x64_blk_uses_tmp_p(Insts, 0, xa_air_v_ninsts(Insts))) orelse
                al_truthy(xa_be_x64_term_may_use_tmp_p(xa_air_blk_term(Blk), Valtbl, Nojt))) of
                true -> true;
                false -> xa_be_x64_fn_uses_tmp_p(Blks, al_wrap((I + 1)), N, Valtbl, Nojt)
            end
    end.

%% Compute the peak GC-rooted staging slot count across all blocks and terminators of a function.
xa_be_x64_fn_max_stage(Blks, I, N, Mx) ->
    case (I >= N) of
        true -> Mx;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            M1 = xa_be_x64_blk_max_stage(Insts, 0, xa_air_v_ninsts(Insts), Mx),
            M2 = xa_be_x64_term_stage_need(xa_air_blk_term(Blk)),
            xa_be_x64_fn_max_stage(Blks, al_wrap((I + 1)), N, xa_be_x64_max2(M1, M2))
    end.

%% Single-pass scan for (cons max-stage flags) over a block's instructions;
%% flags bits: 1=has-call, 2=has-alloca, 4=has-fp-get, 8=has-switch.
xa_be_x64_scan_blk_frame(Insts, I, N, Mx, Fl) ->
    case (I >= N) of
        true -> al_cons(Mx, Fl);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> case is_atom(Op0) of
                    true -> al_str(Op0);
                    false -> al_str(Op0)
                end
            end,
            C0 = case (al_len(Op) > 0) of
                true -> al_at(Op, 0);
                false -> 0
            end,
            case (C0 =:= 108) of
                true -> C2 = case (al_len(Op) > 2) of
                    true -> al_at(Op, 2);
                    false -> 0
                end,
                case (C2 =:= 97) of
                    true -> case (Op =:= "l.alloc.fill") of
                        true -> xa_be_x64_scan_blk_frame(Insts, al_wrap((I + 1)), N, xa_be_x64_max2(Mx, 1), (Fl bor 1));
                        false -> case (Op =:= "l.alloc") of
                            true -> xa_be_x64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, (Fl bor 1));
                            false -> case (Op =:= "l.alloca") of
                                true -> xa_be_x64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, (Fl bor 2));
                                false -> xa_be_x64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, Fl)
                            end
                        end
                    end;
                    false -> case ((C2 =:= 115) andalso (Op =:= "l.store.wb")) of
                        true -> xa_be_x64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, (Fl bor 1));
                        false -> case ((C2 =:= 109) andalso (Op =:= "l.memset")) of
                            true -> xa_be_x64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, (Fl bor 1));
                            false -> case ((C2 =:= 102) andalso (Op =:= "l.fp.get")) of
                                true -> xa_be_x64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, (Fl bor 4));
                                false -> xa_be_x64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, Fl)
                            end
                        end
                    end
                end;
                false -> case (C0 =:= 99) of
                    true -> Need = case (Op =:= "call.clo") of
                        true -> xa_be_x64_max2(0, al_wrap((xa_list_len(xa_air_inst_args(Ins)) - 1)));
                        false -> case (Op =:= "call.rt") of
                            true -> Args = xa_air_inst_args(Ins),
                            RtName = xa_air_v_callee_name(Args),
                            case (is_list(RtName) andalso al_truthy(xa_be_x64_rt_variadic_p(RtName))) of
                                true -> xa_be_x64_max2(0, al_wrap((xa_list_len(Args) - 1)));
                                false -> 0
                            end;
                            false -> 0
                        end
                    end,
                    xa_be_x64_scan_blk_frame(Insts, al_wrap((I + 1)), N, xa_be_x64_max2(Mx, Need), (Fl bor 1));
                    false -> case (C0 =:= 104) of
                        true -> case (Op =:= "h.mv.call") of
                            true -> Need_1 = xa_be_x64_max2(0, al_wrap((xa_list_len(xa_air_inst_args(Ins)) - 1))),
                            xa_be_x64_scan_blk_frame(Insts, al_wrap((I + 1)), N, xa_be_x64_max2(Mx, Need_1), (Fl bor 1));
                            false -> case (Op =:= "h.arena.exit") of
                                true -> Need_2 = case (xa_list_len(xa_air_inst_dsts(Ins)) > 1) of
                                    true -> xa_list_len(xa_air_inst_args(Ins));
                                    false -> 0
                                end,
                                xa_be_x64_scan_blk_frame(Insts, al_wrap((I + 1)), N, xa_be_x64_max2(Mx, Need_2), (Fl bor 1));
                                false -> case (Op =:= "h.clo.new") of
                                    true -> Na = xa_list_len(xa_air_inst_args(Ins)),
                                    case (Na > 1) of
                                        true -> xa_be_x64_scan_blk_frame(Insts, al_wrap((I + 1)), N, xa_be_x64_max2(Mx, Na), (Fl bor 1));
                                        false -> xa_be_x64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, Fl)
                                    end;
                                    false -> case ((Op =:= "h.arena.enter") orelse (Op =:= "h.catch.enter")) of
                                        true -> xa_be_x64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, (Fl bor 1));
                                        false -> xa_be_x64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, Fl)
                                    end
                                end
                            end
                        end;
                        false -> xa_be_x64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, Fl)
                    end
                end
            end
    end.

%% Single-pass function scan returning (cons max-stage flags) with bits 1=call, 2=alloca, 4=fp.get, 8=switch.
xa_be_x64_scan_fn_frame(Blks, I, N, Mx, Fl) ->
    case (I >= N) of
        true -> al_cons(Mx, Fl);
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            R1 = xa_be_x64_scan_blk_frame(Insts, 0, xa_air_v_ninsts(Insts), Mx, Fl),
            Mx1 = al_car(R1),
            Fl1 = al_cdr(R1),
            Term = xa_air_blk_term(Blk),
            case (Term =:= nil orelse Term =:= []) of
                true -> xa_be_x64_scan_fn_frame(Blks, al_wrap((I + 1)), N, Mx1, Fl1);
                false ->
                    TmOp0 = xa_air_term_op(Term),
                    TmOp = case is_list(TmOp0) of
                        true -> TmOp0;
                        false -> case is_atom(TmOp0) of
                            true -> al_str(TmOp0);
                            false -> al_str(TmOp0)
                        end
                    end,
                    C0 = case (al_len(TmOp) > 0) of
                        true -> al_at(TmOp, 0);
                        false -> 0
                    end,
                    case (C0 =:= 116) of
                        true -> Targs = xa_air_term_args(Term),
                        Tneed = xa_be_x64_term_stage_need(Term),
                        Thc = ((TmOp =:= "tailcall.clo") orelse
                            (TmOp =:= "tailcall.rt") orelse
                            ((TmOp =:= "trap") andalso
                                (is_list(Targs) andalso Targs =/= []) andalso
                                (al_str(xa_air_v_op_arg1(al_car(Targs))) =:= "user"))),
                        Tdtc = ((TmOp =:= "tailcall") orelse (TmOp =:= "tailcall.u")),
                        Fl2 = case al_truthy(Thc) of
                            true -> (Fl1 bor 1);
                            false -> Fl1
                        end,
                        Fl3 = case al_truthy(Tdtc) of
                            true -> (Fl2 bor 16);
                            false -> Fl2
                        end,
                        xa_be_x64_scan_fn_frame(Blks, al_wrap((I + 1)), N, xa_be_x64_max2(Mx1, Tneed), Fl3);
                        false -> case ((C0 =:= 115) andalso (TmOp =:= "switch")) of
                            true -> xa_be_x64_scan_fn_frame(Blks, al_wrap((I + 1)), N, Mx1, (Fl1 bor 8));
                            false -> case ((C0 =:= 104) andalso (TmOp =:= "h.catch-ret")) of
                                true -> xa_be_x64_scan_fn_frame(Blks, al_wrap((I + 1)), N, Mx1, (Fl1 bor 1));
                                false -> xa_be_x64_scan_fn_frame(Blks, al_wrap((I + 1)), N, Mx1, Fl1)
                            end
                        end
                    end
            end
    end.

%% Concrete x86-64 operand of RA location `loc` for vreg record `vr` (nil when it has none here, so
%% `xa-be-x64-vreg-loc` falls back to its checked slow path).
xa_be_x64_xloc_of_loc(Loc, Vr, Rmap1, Tmp0, Tmp1) ->
    case is_list(Loc) of
        true -> Gid = xa_be_x64_gpr_id(Loc),
        case (Gid >= 0) of
            true -> al_cons(gpr, Gid);
            false ->
                Xid = xa_be_x64_xmm_id(Loc),
                case (Xid >= 0) of
                    true -> al_cons(xmm, Xid);
                    false -> nil
                end
        end;
        false -> case (is_list(Loc) andalso Loc =/= []) of
            true -> Tag = al_car(Loc),
            case (Tag =:= 'gc-slot') of
                true -> al_cons(mem, al_wrap((-16 - al_wrap((8 * al_nth(1, Loc))))));
                false -> case (Tag =:= 'raw-slot') of
                    true -> Off = maps:get(al_nth(1, Loc), Rmap1, nil),
                    case (Off =:= nil orelse Off =:= []) of
                        true -> nil;
                        false ->
                            al_cons(case (xa_air_ra_vreg_rep(Vr) =:= "simd") of
    true -> 'mem-simd';
    false -> mem
end, Off)
                    end;
                    false -> case (Tag =:= 'simd-slot') of
                        true -> Off_1 = maps:get(al_nth(1, Loc), Rmap1, nil),
                        case (Off_1 =:= nil orelse Off_1 =:= []) of
                            true -> nil;
                            false -> al_cons('mem-simd', Off_1)
                        end;
                        false -> case (Tag =:= 'scratch-slot') of
                            true -> al_cons(mem, Tmp0);
                            false -> case (Tag =:= 'fp-tmp') of
                                true -> al_cons('mem-16tmp', Tmp0);
                                false -> case (Tag =:= 'fp-tmp2') of
                                    true -> al_cons('mem-16tmp', Tmp1);
                                    false -> case (Tag =:= 'simd-tmp') of
                                        true -> al_cons('mem-simd', Tmp0);
                                        false -> case (Tag =:= 'simd-tmp2') of
                                            true -> al_cons('mem-simd', Tmp1);
                                            false -> nil
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end;
            false -> nil
        end
    end.

%% Pre-resolve every allocated vreg's concrete x86-64 operand into a single `vname -> xloc` map once per function
%% (the fallback form of `xa-be-x64-build-xloc-vec` for vreg tables whose ids are not their indices).
xa_be_x64_build_xloc_map(Vregs, I, N, LocMap, Rmap1, Tmp0, Tmp1, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Vr = al_at(Vregs, I),
            Vid = xa_air_ra_vreg_id(Vr),
            Loc = maps:get(Vid, LocMap, nil),
            case (Loc =:= nil orelse Loc =:= []) of
                true -> xa_be_x64_build_xloc_map(Vregs, al_wrap((I + 1)), N, LocMap, Rmap1, Tmp0, Tmp1, Acc);
                false ->
                    Xloc = xa_be_x64_xloc_of_loc(Loc, Vr, Rmap1, Tmp0, Tmp1),
                    Nacc = case (Xloc =:= nil orelse Xloc =:= []) of
                        true -> Acc;
                        false -> al_put(Acc, xa_air_ra_vreg_name(Vr), Xloc)
                    end,
                    xa_be_x64_build_xloc_map(Vregs, al_wrap((I + 1)), N, LocMap, Rmap1, Tmp0, Tmp1, Nacc)
            end
    end.

%% Resolve the reverse-order allocation list into forward vreg order without a list reversal.
%% Sparse vreg ids keep the existing name-keyed fallback.
% local
xa_be_x64_build_xloc_vec(Vregs, I, Locs, Rmap1, Tmp0, Tmp1, Acc) ->
    case (I < 0) of
        true -> xa_air_list_to_vec(Acc);
        false ->
            Vr = al_at(Vregs, I),
            Vid = xa_air_ra_vreg_id(Vr),
            case (not (is_number(Vid) andalso (Vid =:= I))) of
                true -> nil;
                false ->
                    Loc = al_car(Locs),
                    xa_be_x64_build_xloc_vec(
                        Vregs,
                        al_wrap((I - 1)),
                        al_cdr(Locs),
                        Rmap1,
                        Tmp0,
                        Tmp1,
                        al_cons(case (Loc =:= nil orelse Loc =:= []) of
                            true -> nil;
                            false -> xa_be_x64_xloc_of_loc(Loc, Vr, Rmap1, Tmp0, Tmp1)
                        end, Acc)
                    )
            end
    end.

%% Compute the complete x86-64 stack frame layout (counted vs uncounted vs frameless,
%% GC header/slots, 16B SIMD + 8B raw spill offsets, tmp0..tmp3, prof slot, and l.alloca area).
xa_be_x64_build_frame_opts(AirFn, Mfn, RaRes, VrepM, FramelessMode) ->
    Blks = xa_air_fn_blocks(AirFn),
    Nb = xa_air_v_nblks(Blks),
    Valtbl = xa_air_fn_valtbl(AirFn),
    Vregs = xa_air_ra_mfn_vregs(Mfn),
    Nv = al_len(Vregs),
    LocMap = xa_air_ra_res_loc_map(RaRes),
    RaCounted = xa_air_ra_res_counted_p(RaRes),
    RaNgc = xa_air_ra_res_n_gc_slots(RaRes),
    Fscan = xa_be_x64_scan_fn_frame(Blks, 0, Nb, 0, 0),
    MaxStage = al_car(Fscan),
    FscanFl = al_cdr(Fscan),
    HasCall = (not ((FscanFl band 1) =:= 0)),
    LiveM = xa_be_x64_live_vids(xa_air_ra_ivinfo_ivs(xa_air_ra_res_ivinfo(RaRes)), Nv),
    PcTmp = xa_be_x64_parcopies_need_tmp_p(xa_air_ra_res_parcopies(RaRes)),
    SavedRoots = xa_be_x64_extract_root_regs(xa_air_ra_res_saved_roots(RaRes), nil),
    KRoots = xa_list_len(SavedRoots),
    EffCounted = case RaCounted of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (MaxStage > 0)
    end,
    _NhrChk = case (al_truthy(EffCounted) andalso al_truthy(xa_be_x64_has_heap_reg_p(SavedRoots))) of
        true -> error("x64: r12/r13 cannot be allocated in a counted GC frame");
        false -> nil
    end,
    EffNgcRa = case al_truthy(EffCounted) of
        true ->
            case al_truthy(RaCounted) of
                true -> RaNgc;
                false -> KRoots
            end;
        false -> 0
    end,
    NTot = case al_truthy(EffCounted) of
        true -> al_wrap((EffNgcRa + MaxStage));
        false -> 0
    end,
    StageStart = EffNgcRa,
    Rscan = xa_be_x64_scan_raw_slots(Vregs, 0, Nv, LocMap, xa_air_ra_res_loc_vec(RaRes), #{}, -1, nil, nil),
    HasSimd = al_at(Rscan, 3),
    SimdM = al_at(Rscan, 0),
    MaxRawIdx = xa_be_x64_plan_max_raw(xa_air_ra_res_save_plan(RaRes), al_at(Rscan, 1)),
    HasRaw = (MaxRawIdx >= 0),
    ProfH = xa_air_v_get_attr(xa_air_fn_attrs(AirFn), "prof-fid"),
    ProfFid = case ((not (ProfH =:= nil orelse ProfH =:= [])) andalso is_number(al_cdr(ProfH))) of
        true -> al_cdr(ProfH);
        false -> nil
    end,
    AllocaScan = case ((FscanFl band 2) =:= 0) of
        true -> al_cons(0, #{});
        false -> xa_air_ra_scan_allocas(AirFn)
    end,
    TotalAllocaBytes = al_car(AllocaScan),
    AllocaOffsMap = al_cdr(AllocaScan),
    HasAlloca = (TotalAllocaBytes > 0),
    HasMvExtras = (xa_list_len(xa_air_fn_rets(AirFn)) > 4),
    IsrP = xa_air_v_has_attr_p(xa_air_fn_attrs(AirFn), "isr"),
    T2Out = xa_be_x64_tier2_out_bytes(AirFn),
    CanFramelessBase = ((not al_truthy(EffCounted)) andalso
        (T2Out =:= 0) andalso
        (not al_truthy(xa_be_x64_tier2_in_p(AirFn))) andalso
        (not al_truthy(IsrP)) andalso
        (not al_truthy(HasCall)) andalso
        (SavedRoots =:= nil orelse SavedRoots =:= []) andalso
        (not al_truthy(HasRaw)) andalso
        (ProfFid =:= nil orelse ProfFid =:= []) andalso
        (not al_truthy(HasAlloca)) andalso
        (not al_truthy(HasMvExtras))),
    FramelessP = case (FramelessMode =:= 'force-frame') of
        true -> nil;
        false -> case (FramelessMode =:= 'try-frameless') of
            true -> case al_truthy(CanFramelessBase) of true -> (not al_truthy(PcTmp)); false -> nil end;
            false -> case al_truthy(CanFramelessBase) of
                true ->
                    case (not al_truthy(PcTmp)) of
                        true ->
                            case (not al_truthy(HasSimd)) of
                                true ->
                                    case al_truthy(begin
                                        Pk = xa_be_x64_count_params_kinds(xa_air_fn_params(AirFn), 0, 0),
                                        ((al_car(Pk) =< 6) andalso (al_cdr(Pk) < 2))
                                    end) of
                                        true ->
                                            (not al_truthy(xa_be_x64_fn_uses_tmp_p(Blks, 0, Nb, Valtbl, xa_be_leaf_nojt_p(AirFn))));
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
    Rsplit = case al_truthy(HasRaw) of
        true -> xa_be_x64_split_raw_slots(0, MaxRawIdx, SimdM, nil, nil);
        false -> [nil]
    end,
    S16 = al_car(Rsplit),
    S8 = al_cdr(Rsplit),
    N16 = xa_list_len(S16),
    N8 = xa_list_len(S8),
    TopUsed = al_wrap((8 * al_wrap((1 + NTot)))),
    SavedRawRegs = case al_truthy(EffCounted) of
        true -> nil;
        false -> case al_truthy(IsrP) of
            true -> xa_append_fast(SavedRoots, ["rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10", "r11"]);
            false -> SavedRoots
        end
    end,
    NSavedRaw = xa_list_len(SavedRawRegs),
    SavedRawOffs = xa_be_x64_map_saved_regs(SavedRawRegs, TopUsed, nil),
    PosAfterSaved = al_wrap((TopUsed + al_wrap((8 * NSavedRaw)))),
    PosAfter16 = case (N16 > 0) of
        true ->
            First16 = xa_be_x64_align_up(PosAfterSaved, 16),
            al_wrap((First16 + al_wrap((16 * N16))));
        false -> PosAfterSaved
    end,
    Rmap0 = case (N16 > 0) of
        true -> xa_be_x64_map_16b_slots(S16, xa_be_x64_align_up(PosAfterSaved, 16), #{});
        false -> #{}
    end,
    Rmap1 = xa_be_x64_map_8b_slots(S8, PosAfter16, Rmap0),
    PosAfter8 = al_wrap((PosAfter16 + al_wrap((8 * N8)))),
    ProfOff = case (ProfFid =:= nil orelse ProfFid =:= []) of
        true -> 0;
        false -> al_wrap((0 - al_wrap((PosAfter8 + 8))))
    end,
    PosAfterProf = case (ProfFid =:= nil orelse ProfFid =:= []) of
        true -> PosAfter8;
        false -> al_wrap((PosAfter8 + 8))
    end,
    TmpBase = xa_be_x64_align_up(PosAfterProf, 16),
    Tmp0Off = al_wrap((0 - al_wrap((TmpBase + 16)))),
    Tmp1Off = al_wrap((0 - al_wrap((TmpBase + 32)))),
    Tmp2Off = al_wrap((0 - al_wrap((TmpBase + 48)))),
    Tmp3Off = al_wrap((0 - al_wrap((TmpBase + 64)))),
    AllocaStartPos = xa_be_x64_align_up(al_wrap((TmpBase + 64)), 16),
    AllocaEndPos = xa_be_x64_align_up(al_wrap((AllocaStartPos + TotalAllocaBytes)), 16),
    AllocaBaseRbpOff = case al_truthy(HasAlloca) of
        true -> al_wrap((0 - AllocaEndPos));
        false -> 0
    end,
    TotalBelow = case al_truthy(FramelessP) of
        true -> 0;
        false -> case al_truthy(HasAlloca) of
            true -> al_wrap((AllocaEndPos + T2Out));
            false -> al_wrap((xa_be_x64_align_up(al_wrap((TmpBase + 64)), 16) + T2Out))
        end
    end,
    RawSub = case al_truthy(FramelessP) of
        true -> 0;
        false -> al_wrap((TotalBelow - TopUsed))
    end,
    XlocV = xa_be_x64_build_xloc_vec(Vregs, al_wrap((Nv - 1)), al_at(Rscan, 2), Rmap1, Tmp0Off, Tmp1Off, nil),
    XlocMap = case (XlocV =:= nil orelse XlocV =:= []) of
        true -> xa_be_x64_build_xloc_map(Vregs, 0, Nv, LocMap, Rmap1, Tmp0Off, Tmp1Off, #{});
        false -> XlocV
    end,
    al_vec([
        'x64-frame',
        EffCounted,
        FramelessP,
        EffNgcRa,
        MaxStage,
        NTot,
        StageStart,
        SavedRoots,
        SavedRawOffs,
        Rmap1,
        Tmp0Off,
        Tmp1Off,
        Tmp2Off,
        Tmp3Off,
        RawSub,
        TotalBelow,
        VrepM,
        HasSimd,
        LiveM,
        ProfFid,
        ProfOff,
        AllocaBaseRbpOff,
        AllocaOffsMap,
        PosAfterProf,
        TopUsed,
        XlocMap,
        FscanFl,
        T2Out
    ]).

%% Build the default x86-64 frame descriptor using conservative frameless eligibility.
xa_be_x64_build_frame(AirFn, Mfn, RaRes, VrepM) ->
    xa_be_x64_build_frame_opts(AirFn, Mfn, RaRes, VrepM, nil).

%% Convert RA loc -> concrete x64 operand:
%% (cons 'gpr id) | (cons 'xmm id) | (cons 'mem off) | (cons 'mem-simd off) | (cons 'mem-16tmp off)
xa_be_x64_resolve_loc_typed(Loc, SimdP, Fr) ->
    case is_list(Loc) of
        true -> Gid = xa_be_x64_gpr_id(Loc),
        case (Gid >= 0) of
            true -> al_cons(gpr, Gid);
            false ->
                Xid = xa_be_x64_xmm_id(Loc),
                case (Xid >= 0) of
                    true -> al_cons(xmm, Xid);
                    false ->
                        Yid = xa_be_x64_ymm_id(Loc),
                        case (Yid >= 0) of
                            true -> al_cons(ymm, Yid);
                            false -> error(("Unknown x64 register: " ++ Loc))
                        end
                end
        end;
        false -> case (is_list(Loc) andalso Loc =/= []) of
            true -> Tag = al_car(Loc),
            case (Tag =:= 'gc-slot') of
                true -> al_cons(mem, al_wrap((-16 - al_wrap((8 * al_nth(1, Loc))))));
                false -> case (Tag =:= 'raw-slot') of
                    true -> Off = maps:get(al_nth(1, Loc), xa_be_x64_fr_raw_map(Fr), nil),
                    case (Off =:= nil orelse Off =:= []) of
                        true -> error(("Missing raw-slot offset: " ++ al_str(al_nth(1, Loc))));
                        false ->
                            al_cons(case al_truthy(SimdP) of
    true -> 'mem-simd';
    false -> mem
end, Off)
                    end;
                    false -> case (Tag =:= 'simd-slot') of
                        true -> Off_1 = maps:get(al_nth(1, Loc), xa_be_x64_fr_raw_map(Fr), nil),
                        case (Off_1 =:= nil orelse Off_1 =:= []) of
                            true -> error(("Missing simd-slot offset: " ++ al_str(al_nth(1, Loc))));
                            false -> al_cons('mem-simd', Off_1)
                        end;
                        false -> case (Tag =:= 'scratch-slot') of
                            true -> al_cons(mem, xa_be_x64_fr_tmp0(Fr));
                            false -> case (Tag =:= 'fp-tmp') of
                                true -> al_cons('mem-16tmp', xa_be_x64_fr_tmp0(Fr));
                                false -> case (Tag =:= 'fp-tmp2') of
                                    true -> al_cons('mem-16tmp', xa_be_x64_fr_tmp1(Fr));
                                    false -> case (Tag =:= 'simd-tmp') of
                                        true -> al_cons('mem-simd', xa_be_x64_fr_tmp0(Fr));
                                        false -> case (Tag =:= 'simd-tmp2') of
                                            true -> al_cons('mem-simd', xa_be_x64_fr_tmp1(Fr));
                                            false -> case (Tag =:= 'ymm-tmp') of
                                                true -> al_cons('mem-ymm', xa_be_x64_fr_tmp3(Fr));
                                                false -> error(("Unsupported loc: " ++ format_sexp(Loc)))
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end;
            false -> error(("Invalid loc: " ++ format_sexp(Loc)))
        end
    end.

%% Resolve an RA location to a non-SIMD concrete x86-64 operand (gpr, xmm, or rbp-relative mem).
xa_be_x64_resolve_loc(Loc, Fr) ->
    xa_be_x64_resolve_loc_typed(Loc, nil, Fr).

%% Compute the rbp displacement for counted GC slot s: -16 - 8*s (below saved rbp and slot-count header).
xa_be_x64_gc_slot_off(S) ->
    al_wrap((-16 - al_wrap((8 * S)))).

%% Compute the rbp displacement for reusable GC staging slot idx.
xa_be_x64_stage_slot_off(Fr, Idx) ->
    xa_be_x64_gc_slot_off(al_wrap((xa_be_x64_fr_stage_start(Fr) + Idx))).

%% Return the lowest rbp displacement of a reversed-order staged argv array so [argv + 8*j] ascends.
xa_be_x64_stage_argv_off(Fr, Argc) ->
    xa_be_x64_gc_slot_off(al_wrap((xa_be_x64_fr_stage_start(Fr) + al_wrap((Argc - 1))))).

%% State threaded through codegen:
%% (list acc cold-acc cmod)
%% Prepend one x86-64 IR instruction onto the hot code accumulator in codegen state.
xa_be_x64_emit(Ins, St) ->
    al_cons(al_cons(Ins, al_car(St)), al_cdr(St)).

%% Prepend `ins` onto the hot code accumulator only when `p` holds (an optional step of an `->>` emission chain).
xa_be_x64_emit_if(P, Ins, St) ->
    case al_truthy(P) of
        true -> xa_be_x64_emit(Ins, St);
        false -> St
    end.

%% Prepend one x86-64 IR instruction onto the out-of-line cold code accumulator.
xa_be_x64_emit_cold(Ins, St) ->
    [al_nth(0, St), al_cons(Ins, al_nth(1, St)), al_nth(2, St)].

%% Allocate a fresh local code label from the module state while preserving accumulators.
xa_be_x64_new_lbl(Pfx, St) ->
    Lp = xa_cmod_label(Pfx, al_nth(2, St)),
    [al_car(Lp) | [al_nth(0, St), al_nth(1, St), al_cdr(Lp)]].

%% Extract the hardware GPR id (0..15) from a resolved operand, or -1 if memory/XMM.
xa_be_x64_op_gpr_id(Xloc) ->
    case ((is_list(Xloc) andalso Xloc =/= []) andalso (al_car(Xloc) =:= gpr)) of
        true -> al_cdr(Xloc);
        false -> -1
    end.

%% Extract the hardware XMM id (0..15) from a resolved operand, or -1 if memory/GPR.
xa_be_x64_op_xmm_id(Xloc) ->
    case ((is_list(Xloc) andalso Xloc =/= []) andalso (al_car(Xloc) =:= xmm)) of
        true -> al_cdr(Xloc);
        false -> -1
    end.

%% Return the first candidate register id not present in the forbidden set.
% -spec xa_be_x64_pick_temp_loop(xa_be_x64_i64_list(), xa_be_x64_i64_list()) -> integer().
xa_be_x64_pick_temp_loop(Cands, Forbid) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> 0;
        false -> case al_truthy(xa_be_x64_in_list_p(al_car(Cands), Forbid)) of
            true -> xa_be_x64_pick_temp_loop(al_cdr(Cands), Forbid);
            false -> al_car(Cands)
        end
    end.

%% Pick a temporary GPR outside the forbidden list (preferring caller-saved regs) for save/restore use.
% -spec xa_be_x64_pick_gpr_temp(xa_be_x64_i64_list()) -> integer().
xa_be_x64_pick_gpr_temp(Forbid) ->
    xa_be_x64_pick_temp_loop([0, 1, 2, 6, 7, 8, 9, 10], Forbid).

%% Pick a temporary XMM register outside the forbidden list from frame fr's candidate list: `(15 14 0 1 2 3)` for every
%% frame except a Win64 leaf frame, whose list `(5 4 3 2 1 0)` (frame slot 29) keeps every pick volatile, so no Win64 leaf
%% lowering ever names xmm6..xmm15 (docs/ALIEN-LEAF-CABI-DESIGN.md Section 3.6).
% -spec xa_be_x64_pick_xmm_temp(any(), xa_be_x64_i64_list()) -> integer().
xa_be_x64_pick_xmm_temp(Fr, Forbid) ->
    xa_be_x64_pick_temp_loop(xa_be_x64_fr_xmm_cands(Fr), Forbid).

%% XMM temporary candidate list of frame fr (slot 29 when present, else the shared `(15 14 0 1 2 3)`).
% -spec xa_be_x64_fr_xmm_cands(any()) -> xa_be_x64_i64_list().
xa_be_x64_fr_xmm_cands(Fr) ->
    case ((is_tuple(Fr) andalso element(1, Fr) =:= al_vec) andalso
        (al_len(Fr) > 29) andalso
        al_pairp(al_at(Fr, 29))) of
        true -> al_at(Fr, 29);
        false -> [15, 14, 0, 1, 2, 3]
    end.

%% Frame fr with slot 29 set to the XMM temporary candidate list cands (fr unchanged when cands is nil).
xa_be_x64_fr_with_xmm_cands(Fr, Cands) ->
    case ((Cands =:= nil orelse Cands =:= []) orelse (not (al_len(Fr) =:= 29))) of
        true -> Fr;
        false -> xa_air_list_to_vec((xa_be_x64_vec_to_list(Fr) ++ [Cands]))
    end.

%% Emit a move loading a resolved GPR, any rbp-relative slot (8 bytes), or XMM operand into a target GPR; a dead
%% (nil) location is a no-op and any other location fails closed.
xa_be_x64_load_gpr(Xloc, Reg, St) ->
    Tag = case (is_list(Xloc) andalso Xloc =/= []) of
        true -> al_car(Xloc);
        false -> nil
    end,
    Val = case (is_list(Xloc) andalso Xloc =/= []) of
        true -> al_cdr(Xloc);
        false -> nil
    end,
    case (Tag =:= gpr) of
        true -> case (Val =:= Reg) of
            true -> St;
            false -> xa_be_x64_emit([1, Reg, Val], St)
        end;
        false -> case ((Tag =:= mem) orelse
            (Tag =:= 'mem-simd') orelse
            (Tag =:= 'mem-16tmp') orelse
            (Tag =:= 'mem-ymm')) of
            true -> xa_be_x64_emit([2, Reg, 5, Val], St);
            false -> case (Tag =:= xmm) of
                true -> xa_be_x64_emit([80, Reg, Val], St);
                false -> case (Tag =:= nil orelse Tag =:= []) of
                    true -> St;
                    false -> error(("x64: GPR load from unsupported location " ++ format_sexp(Xloc)))
                end
            end
        end
    end.

%% Emit a move storing a GPR value into a resolved GPR, any rbp-relative slot (8 bytes), or XMM operand; a dead
%% (nil) location is a no-op and any other location fails closed.
xa_be_x64_store_gpr(Xloc, Reg, St) ->
    Tag = case (is_list(Xloc) andalso Xloc =/= []) of
        true -> al_car(Xloc);
        false -> nil
    end,
    Val = case (is_list(Xloc) andalso Xloc =/= []) of
        true -> al_cdr(Xloc);
        false -> nil
    end,
    case (Tag =:= gpr) of
        true -> case (Val =:= Reg) of
            true -> St;
            false -> xa_be_x64_emit([1, Val, Reg], St)
        end;
        false -> case ((Tag =:= mem) orelse
            (Tag =:= 'mem-simd') orelse
            (Tag =:= 'mem-16tmp') orelse
            (Tag =:= 'mem-ymm')) of
            true -> xa_be_x64_emit([3, 5, Val, Reg], St);
            false -> case (Tag =:= xmm) of
                true -> xa_be_x64_emit([79, Val, Reg], St);
                false -> case (Tag =:= nil orelse Tag =:= []) of
                    true -> St;
                    false -> error(("x64: GPR store to unsupported location " ++ format_sexp(Xloc)))
                end
            end
        end
    end.

%% Load a resolved operand into an XMM register, copying all 128 bits with a register `movdqa` when the function
%% uses SIMD (movsd only copies the low 64 bits; a stack round trip would sit on every loop-carried vector).
xa_be_x64_load_xmm(Xloc, Xreg, Fr, St) ->
    Tag = al_car(Xloc),
    Val = al_cdr(Xloc),
    case (Tag =:= xmm) of
        true -> case (Val =:= Xreg) of
            true -> St;
            false -> case al_truthy(xa_be_x64_fr_has_simd(Fr)) of
                true -> xa_be_x64_emit([152, Xreg, Val], St);
                false -> xa_be_x64_emit([94, Xreg, Val], St)
            end
        end;
        false -> case (Tag =:= mem) of
            true -> xa_be_x64_emit([95, Xreg, 5, Val], St);
            false -> case ((Tag =:= 'mem-simd') orelse (Tag =:= 'mem-16tmp')) of
                true -> xa_be_x64_emit([97, Xreg, 5, Val], St);
                false -> case (Tag =:= gpr) of
                    true -> xa_be_x64_emit([79, Xreg, Val], St);
                    false -> case ((Tag =:= ymm) orelse (Tag =:= 'mem-ymm')) of
                        true -> error(("x64 SIMD: 128-bit load from a 256-bit location " ++ format_sexp(Xloc)));
                        false -> St
                    end
                end
            end
        end
    end.

%% Construct a width-appropriate XMM save instruction (movups if SIMD is active, else movsd).
xa_be_x64_xmm_save_ins(Fr, Base, Disp, Xreg) ->
    [
        case al_truthy(xa_be_x64_fr_has_simd(Fr)) of
            true -> 98;
            false -> 96
        end,
        Base,
        Disp,
        Xreg
    ].

%% Construct a width-appropriate XMM restore instruction (movups if SIMD is active, else movsd).
xa_be_x64_xmm_rest_ins(Fr, Xreg, Base, Disp) ->
    [
        case al_truthy(xa_be_x64_fr_has_simd(Fr)) of
            true -> 97;
            false -> 95
        end,
        Xreg,
        Base,
        Disp
    ].

%% True when XMM `x` is the target's reserved FP scratch (`xmm15` on SysV and Android x86-64: the allocator never
%% assigns it and no caller expects it preserved), so a lowering temporary there needs no save or restore.
xa_be_x64_xmm_free_p(Fr, X) ->
    ((X =:= 15) andalso (al_len(Fr) > 28) andalso (not al_null(al_at(Fr, 28)))).

%% Save XMM temporary `x` to `[base + disp]` before a lowering clobbers it, unless it is the free FP scratch.
xa_be_x64_emit_xmm_tmp_save(Fr, Base, Disp, X, St) ->
    case al_truthy(xa_be_x64_xmm_free_p(Fr, X)) of
        true -> St;
        false -> xa_be_x64_emit(xa_be_x64_xmm_save_ins(Fr, Base, Disp, X), St)
    end.

%% Restore XMM temporary `x` from `[base + disp]` after a lowering clobbered it, unless it is the free FP scratch.
xa_be_x64_emit_xmm_tmp_rest(Fr, X, Base, Disp, St) ->
    case al_truthy(xa_be_x64_xmm_free_p(Fr, X)) of
        true -> St;
        false -> xa_be_x64_emit(xa_be_x64_xmm_rest_ins(Fr, X, Base, Disp), St)
    end.

%% Save XMM temporary `x` with explicit store opcode `op` (96 movsd, 98 movupd) unless it is the free FP scratch.
xa_be_x64_emit_xmm_tmp_save_op(Fr, Op, Disp, X, St) ->
    case al_truthy(xa_be_x64_xmm_free_p(Fr, X)) of
        true -> St;
        false -> xa_be_x64_emit([Op, 5, Disp, X], St)
    end.

%% Restore XMM temporary `x` with explicit load opcode `op` (95 movsd, 97 movupd) unless it is the free FP scratch.
xa_be_x64_emit_xmm_tmp_rest_op(Fr, Op, X, Disp, St) ->
    case al_truthy(xa_be_x64_xmm_free_p(Fr, X)) of
        true -> St;
        false -> xa_be_x64_emit([Op, X, 5, Disp], St)
    end.

%% Frame `fr` extended with slot 28: whether the RA target reserves `xmm15` as the free FP scratch (shorter
%% hand-built frames are first padded with a nil `fscan-fl` and a 0 Tier-2 outgoing area).
xa_be_x64_fr_with_scratch(Fr, Target) ->
    case (al_len(Fr) > 28) of
        true -> Fr;
        false ->
            Pad = case (al_len(Fr) =:= 26) of
                true -> [nil, 0];
                false -> case (al_len(Fr) =:= 27) of
                    true -> [0];
                    false -> nil
                end
            end,
            xa_air_list_to_vec((xa_be_x64_vec_to_list(Fr) ++ (Pad ++ [xa_air_ra_tgt_is_reserved_p(Target, "xmm15")])))
    end.

%% Store an XMM register into a resolved destination, preserving 128-bit SIMD lanes when active.
xa_be_x64_store_xmm(Xloc, Xreg, Fr, St) ->
    Tag = al_car(Xloc),
    Val = al_cdr(Xloc),
    case (Tag =:= xmm) of
        true -> case (Val =:= Xreg) of
            true -> St;
            false -> case al_truthy(xa_be_x64_fr_has_simd(Fr)) of
                true -> Tmp3 = xa_be_x64_fr_tmp3(Fr),
                _Th1 = St,
                _Th2 = xa_be_x64_emit([98, 5, Tmp3, Xreg], _Th1),
                xa_be_x64_emit([97, Val, 5, Tmp3], _Th2);
                false -> xa_be_x64_emit([94, Val, Xreg], St)
            end
        end;
        false -> case (Tag =:= mem) of
            true -> xa_be_x64_emit([96, 5, Val, Xreg], St);
            false -> case ((Tag =:= 'mem-simd') orelse (Tag =:= 'mem-16tmp')) of
                true -> xa_be_x64_emit([98, 5, Val, Xreg], St);
                false -> case (Tag =:= gpr) of
                    true -> xa_be_x64_emit([80, Val, Xreg], St);
                    false -> case ((Tag =:= ymm) orelse (Tag =:= 'mem-ymm')) of
                        true -> error(("x64 SIMD: 128-bit store to a 256-bit location " ++ format_sexp(Xloc)));
                        false -> St
                    end
                end
            end
        end
    end.

%% Narrow a widened 256-bit location to its 128-bit view: `ymm` -> `xmm` register, `mem-ymm` temp -> `mem-simd`.
xa_be_x64_narrow_xloc(Xloc) ->
    case (al_car(Xloc) =:= ymm) of
        true -> al_cons(xmm, al_cdr(Xloc));
        false -> case (al_car(Xloc) =:= 'mem-ymm') of
            true -> al_cons('mem-simd', al_cdr(Xloc));
            false -> Xloc
        end
    end.

%% Emit a move between any two resolved x86-64 locations, routing mem-to-mem copies through
%% unallocated scratch r11 (two 8-byte moves for 16-byte SIMD slots). 256-bit `ymm` registers move to each other
%% (`vmovapd`) and to the 32-byte `mem-ymm` cycle temp (`vmovupd`); any other `ymm`/`mem-ymm` move is narrowed.
xa_be_x64_mov_xloc(DstXloc, SrcXloc, Fr, St) ->
    case (DstXloc =:= SrcXloc) of
        true -> St;
        false ->
            Dt = al_car(DstXloc),
            Dv = al_cdr(DstXloc),
            ST = al_car(SrcXloc),
            Sv = al_cdr(SrcXloc),
            case ((Dt =:= ymm) orelse (ST =:= ymm) orelse (Dt =:= 'mem-ymm') orelse (ST =:= 'mem-ymm')) of
                true -> case ((Dt =:= ymm) andalso (ST =:= ymm)) of
                    true -> xa_be_x64_emit([164, Dv, Sv], St);
                    false -> case ((Dt =:= ymm) andalso (ST =:= 'mem-ymm')) of
                        true -> xa_be_x64_emit([106, Dv, 5, Sv], St);
                        false -> case ((Dt =:= 'mem-ymm') andalso (ST =:= ymm)) of
                            true -> xa_be_x64_emit([107, 5, Dv, Sv], St);
                            false -> case ((Dt =:= 'mem-ymm') andalso (ST =:= 'mem-ymm')) of
                                true -> error("x64 SIMD: 256-bit cycle temp copied onto itself");
                                false -> xa_be_x64_mov_xloc(xa_be_x64_narrow_xloc(DstXloc), xa_be_x64_narrow_xloc(SrcXloc), Fr, St)
                            end
                        end
                    end
                end;
                false -> case (Dt =:= gpr) of
                    true -> xa_be_x64_load_gpr(SrcXloc, Dv, St);
                    false -> case (ST =:= gpr) of
                        true -> xa_be_x64_store_gpr(DstXloc, Sv, St);
                        false -> case (Dt =:= xmm) of
                            true -> xa_be_x64_load_xmm(SrcXloc, Dv, Fr, St);
                            false -> case (ST =:= xmm) of
                                true -> xa_be_x64_store_xmm(DstXloc, Sv, Fr, St);
                                false -> case (((Dt =:= 'mem-simd') orelse (Dt =:= 'mem-16tmp')) andalso
                                    ((ST =:= 'mem-simd') orelse (ST =:= 'mem-16tmp'))) of
                                    true -> _Th1 = St,
                                    _Th2 = xa_be_x64_emit([2, 11, 5, Sv], _Th1),
                                    _Th3 = xa_be_x64_emit([3, 5, Dv, 11], _Th2),
                                    _Th4 = xa_be_x64_emit([2, 11, 5, al_wrap((Sv + 8))], _Th3),
                                    xa_be_x64_emit([3, 5, al_wrap((Dv + 8)), 11], _Th4);
                                    false -> _Th1_1 = St,
                                    _Th2_1 = xa_be_x64_emit([2, 11, 5, Sv], _Th1_1),
                                    xa_be_x64_emit([3, 5, Dv, 11], _Th2_1)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Lower a cycle-free sequence of RA parallel-copy moves into concrete x86-64 instructions.
xa_be_x64_emit_parcopy_movs(Movs, Fr, St) ->
    case (Movs =:= nil orelse Movs =:= []) of
        true -> St;
        false ->
            M = al_car(Movs),
            Dloc = xa_be_x64_resolve_loc(al_nth(1, M), Fr),
            Sloc = xa_be_x64_resolve_loc(al_nth(2, M), Fr),
            xa_be_x64_emit_parcopy_movs(al_cdr(Movs), Fr, xa_be_x64_mov_xloc(Dloc, Sloc, Fr, St))
    end.

%% Allocate a parallel-safe, unique static data label prefixed with the module's object prefix.
xa_be_x64_new_data_lbl(Pfx, St) ->
    Lp = xa_cmod_next_id(al_nth(2, St)),
    Cm1 = al_cdr(Lp),
    [xa_obj_sym(Pfx, al_car(Lp), Cm1) | [al_nth(0, St), al_nth(1, St), Cm1]].

%% Emit an 8B-aligned immutable static f64 heap box (header 4312 + raw bits) in .data
%% and load its tag-5 pointer into reg.
xa_be_x64_emit_static_f64_box(Bits, Reg, St) ->
    Lp = xa_be_x64_new_data_lbl("xbx_df64_", St),
    Lbl = al_car(Lp),
    St1 = al_cdr(Lp),
    _Th1_1 = begin
        _Th1 = al_nth(2, St1),
        _Th2 = xa_cmod_emit_data([50], _Th1),
        _Th3 = xa_cmod_emit_data([0, Lbl], _Th2),
        _Th4 = xa_cmod_emit_data([46, 4312], _Th3),
        xa_cmod_emit_data([46, Bits], _Th4)
    end,
    _Th2_1 = [al_nth(0, St1), al_nth(1, St1), _Th1_1],
    _Th3_1 = xa_be_x64_emit([15, Reg, Lbl], _Th2_1),
    xa_be_x64_emit([11, Reg, 5], _Th3_1).

%% Append a raw string .data record: 8-aligned label, the bytes, then 1..8 NULs so it stays NUL-terminated AND ends
%% 8-aligned. Records after it assume an aligned start (a static closure at an odd address tags as 5, "Not callable").
xa_be_x64_emit_raw_str_data(Lbl, Payload, Cm) ->
    N = al_len(Payload),
    _Th1 = Cm,
    _Th2 = xa_cmod_emit_data([50], _Th1),
    _Th3 = xa_cmod_emit_data([0, Lbl], _Th2),
    _Th4 = xa_cmod_emit_data([48, Payload], _Th3),
    xa_cmod_emit_data([49, al_wrap((xa_be_x64_align_up(al_wrap((N + 1)), 8) - N))], _Th4).

%% Self-test helper: a (data "rs" "raw" s) operand of every length n..0, materialized by xa-be-x64-load-const-reg and laid
%% out from an odd offset, must get an 8-aligned label and >= 1 NUL, and end 8-aligned.
xa_be_x64_raw_str_align_ok_p(N) ->
    case (N < 0) of
        true -> true;
        false ->
            Dm = al_put(#{}, "rs", ["raw", al_sub("0123456789abcdefghijklmnopqrstuvwxyz", 0, N)]),
            St = xa_be_x64_load_const_reg(['imm-data', "rs"], 0, nil, Dm, [nil, nil, xa_cmod_new()]),
            Items = lists:reverse(xa_cmod_xcmdata(al_nth(2, St))),
            P1 = xa_pass1_loop(Items, 3, 0, nil),
            Li = al_nth(1, Items),
            case ((al_car(Li) =:= 0) andalso
                (xa_lookup_label(al_nth(1, Li), al_cdr(P1)) =:= 8) andalso
                (al_car(P1) =:= al_wrap((8 + xa_be_x64_align_up(al_wrap((N + 1)), 8))))) of
                true -> xa_be_x64_raw_str_align_ok_p(al_wrap((N - 1)));
                false -> nil
            end
    end.

%% Self-test helper: an xa-rt-data-bclo static closure record laid out from an odd offset must self-align to 8 (its
%% tagged value is address + 4) and span exactly 40 bytes.
xa_be_x64_bclo_align_ok_p() ->
    P1 = xa_pass1_loop(lists:reverse(xa_rt_data_bclo("c", "f", 1, nil)), 3, 0, nil),
    ((xa_lookup_label("c", al_cdr(P1)) =:= 8) andalso (al_car(P1) =:= 48)).

%% Pack a list of byte values little-endian into 64-bit data words in the module data section.
xa_be_x64_emit_byte_list_data(Xs, Cm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Cm;
        false ->
            B0 = (al_car(Xs) band 255),
            R1 = al_cdr(Xs),
            B1 = case (is_list(R1) andalso R1 =/= []) of
                true -> (al_car(R1) band 255);
                false -> 0
            end,
            R2 = case (is_list(R1) andalso R1 =/= []) of
                true -> al_cdr(R1);
                false -> nil
            end,
            B2 = case (is_list(R2) andalso R2 =/= []) of
                true -> (al_car(R2) band 255);
                false -> 0
            end,
            R3 = case (is_list(R2) andalso R2 =/= []) of
                true -> al_cdr(R2);
                false -> nil
            end,
            B3 = case (is_list(R3) andalso R3 =/= []) of
                true -> (al_car(R3) band 255);
                false -> 0
            end,
            R4 = case (is_list(R3) andalso R3 =/= []) of
                true -> al_cdr(R3);
                false -> nil
            end,
            B4 = case (is_list(R4) andalso R4 =/= []) of
                true -> (al_car(R4) band 255);
                false -> 0
            end,
            R5 = case (is_list(R4) andalso R4 =/= []) of
                true -> al_cdr(R4);
                false -> nil
            end,
            B5 = case (is_list(R5) andalso R5 =/= []) of
                true -> (al_car(R5) band 255);
                false -> 0
            end,
            R6 = case (is_list(R5) andalso R5 =/= []) of
                true -> al_cdr(R5);
                false -> nil
            end,
            B6 = case (is_list(R6) andalso R6 =/= []) of
                true -> (al_car(R6) band 255);
                false -> 0
            end,
            R7 = case (is_list(R6) andalso R6 =/= []) of
                true -> al_cdr(R6);
                false -> nil
            end,
            B7 = case (is_list(R7) andalso R7 =/= []) of
                true -> (al_car(R7) band 255);
                false -> 0
            end,
            Rest = case (is_list(R7) andalso R7 =/= []) of
                true -> al_cdr(R7);
                false -> nil
            end,
            Lo32 = (B0 + ((B1 * 256) + ((B2 * 65536) + (B3 * 16777216)))),
            Hi32 = (B4 + ((B5 * 256) + ((B6 * 65536) + (B7 * 16777216)))),
            Qw = xa_be_x64_u64_to_i64((Lo32 + (Hi32 * 4294967296))),
            xa_be_x64_emit_byte_list_data(Rest, xa_cmod_emit_data([46, Qw], Cm))
    end.

%% Emit a sequence of 64-bit integer words into the module data section.
xa_be_x64_emit_i64_list_data(Xs, Cm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Cm;
        false -> xa_be_x64_emit_i64_list_data(al_cdr(Xs), xa_cmod_emit_data([46, al_car(Xs)], Cm))
    end.

%% Pack pairs of 32-bit integers little-endian into 64-bit words in the module data section.
xa_be_x64_emit_i32_list_data(Xs, Cm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Cm;
        false ->
            W0 = al_mod((al_car(Xs) + 4294967296), 4294967296),
            W1 = case al_pairp(al_cdr(Xs)) of
                true -> al_mod((al_car(al_cdr(Xs)) + 4294967296), 4294967296);
                false -> 0
            end,
            Rest = case al_pairp(al_cdr(Xs)) of
                true -> al_cdr(al_cdr(Xs));
                false -> nil
            end,
            Qw = xa_be_x64_u64_to_i64((W0 + (W1 * 4294967296))),
            xa_be_x64_emit_i32_list_data(Rest, xa_cmod_emit_data([46, Qw], Cm))
    end.

%% Tail-recursively convert a vector slice to a list.
% -spec xa_be_x64_vec_to_list_loop(list(A), integer(), integer(), list(A)) -> list(A).
xa_be_x64_vec_to_list_loop(V, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xa_be_x64_vec_to_list_loop(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Acc))
    end.

%% Normalize a compile-time vector or list datum into a plain list for static data emission.
xa_be_x64_vec_to_list(V) ->
    case (is_tuple(V) andalso element(1, V) =:= al_vec) of
        true -> xa_be_x64_vec_to_list_loop(V, 0, al_len(V), nil);
        false -> V
    end.

%% Load constant operand into GPR `reg`, updating `cmod` in `st`
xa_be_x64_load_const_reg(Op, Reg, BoxIntP, DataMap, St) ->
    Tag = xa_air_v_op_tag(Op),
    A1 = xa_air_v_op_arg1(Op),
    case (Tag =:= 'imm-nil') of
        true -> xa_be_x64_emit([4, Reg, 7], St);
        false -> case (Tag =:= 'imm-t') of
            true -> xa_be_x64_emit([16, Reg, "rt_val_t"], St);
            false -> case (Tag =:= 'imm-i') of
                true -> case al_truthy(BoxIntP) of
                    true ->
                        case al_truthy(xa_be_x64_fixnum_fits(A1)) of
                            true -> xa_be_x64_emit([4, Reg, (A1 * 8)], St);
                            false ->
                                Pair = xa_cmod_intern_big(al_str(A1), al_nth(2, St)),
                                Lbl = xa_obj_sym("xbig_", al_car(Pair), al_cdr(Pair)),
                                St1 = [al_nth(0, St), al_nth(1, St), al_cdr(Pair)],
                                xa_be_x64_emit([16, Reg, Lbl], St1)
                        end;
                    false -> xa_be_x64_emit([4, Reg, A1], St)
                end;
                false -> case (Tag =:= 'imm-sym') of
                    true -> Low = string:lowercase(A1),
                    case (Low =:= "t") of
                        true -> xa_be_x64_emit([16, Reg, "rt_val_t"], St);
                        false ->
                            Pair_1 = xa_cmod_intern_sym(Low, al_nth(2, St)),
                            Lbl_1 = xa_obj_sym("xsym_", al_car(Pair_1), al_cdr(Pair_1)),
                            St1_1 = [al_nth(0, St), al_nth(1, St), al_cdr(Pair_1)],
                            xa_be_x64_emit([16, Reg, Lbl_1], St1_1)
                    end;
                    false -> case (Tag =:= 'imm-str') of
                        true -> case (al_len(A1) =:= 0) of
                            true -> xa_be_x64_emit([16, Reg, "rt_val_empty_str"], St);
                            false ->
                                Pair_2 = xa_cmod_intern_str(A1, al_nth(2, St)),
                                Lbl_2 = xa_obj_sym("xstr_", al_car(Pair_2), al_cdr(Pair_2)),
                                St1_2 = [al_nth(0, St), al_nth(1, St), al_cdr(Pair_2)],
                                _Th1 = St1_2,
                                _Th2 = xa_be_x64_emit([15, Reg, Lbl_2], _Th1),
                                xa_be_x64_emit([11, Reg, 2], _Th2)
                        end;
                        false -> case (Tag =:= 'imm-f') of
                            true -> Spbits = xa_be_x64_float_special_bits(A1),
                            case (not (Spbits =:= nil orelse Spbits =:= [])) of
                                true -> case al_truthy(BoxIntP) of
                                    true -> xa_be_x64_emit_static_f64_box(Spbits, Reg, St);
                                    false -> xa_be_x64_emit([4, Reg, Spbits], St)
                                end;
                                false -> case al_truthy(xa_air_hex_imm_p(A1)) of
                                    true -> Hbits = xa_be_x64_parse_hex_i64(A1),
                                    case al_truthy(BoxIntP) of
                                        true -> xa_be_x64_emit_static_f64_box(Hbits, Reg, St);
                                        false -> xa_be_x64_emit([4, Reg, Hbits], St)
                                    end;
                                    false -> Fv = al_f64(A1),
                                    Pair_3 = xa_cmod_add_quote(Fv, al_nth(2, St)),
                                    Lbl_3 = xa_obj_sym("xq_", al_car(Pair_3), al_cdr(Pair_3)),
                                    St1_3 = [al_nth(0, St), al_nth(1, St), al_cdr(Pair_3)],
                                    case al_truthy(BoxIntP) of
                                        true -> xa_be_x64_emit([16, Reg, Lbl_3], St1_3);
                                        false ->
                                            _Th1_1 = St1_3,
                                            _Th2_1 = xa_be_x64_emit([16, Reg, Lbl_3], _Th1_1),
                                            xa_be_x64_emit([2, Reg, Reg, 3], _Th2_1)
                                    end
                                end
                            end;
                            false -> case (Tag =:= 'imm-data') of
                                true -> Entry = case (DataMap =:= nil orelse DataMap =:= []) of
                                    true -> nil;
                                    false -> maps:get(A1, DataMap, nil)
                                end,
                                case (Entry =:= nil orelse Entry =:= []) of
                                    true -> xa_be_x64_emit([4, Reg, 7], St);
                                    false ->
                                        Kind = al_nth(0, Entry),
                                        Payload = al_nth(1, Entry),
                                        case (Kind =:= "string") of
                                            true -> xa_be_x64_load_const_reg(['imm-str', Payload], Reg, BoxIntP, DataMap, St);
                                            false -> case (Kind =:= "bytes") of
                                                true -> case is_list(Payload) of
                                                    true -> xa_be_x64_load_const_reg(['imm-str', Payload], Reg, BoxIntP, DataMap, St);
                                                    false ->
                                                        Lp = xa_be_x64_new_data_lbl("xbx_db_", St),
                                                        Lbl_4 = al_car(Lp),
                                                        St1_4 = al_cdr(Lp),
                                                        Bs = xa_be_x64_vec_to_list(Payload),
                                                        N = xa_list_len(Bs),
                                                        Aligned = xa_be_x64_align_up((17 + N), 8),
                                                        Hdr = (16 + (Aligned * 256)),
                                                        Cm0 = begin
                                                            _Th1_2 = al_nth(2, St1_4),
                                                            _Th2_2 = xa_cmod_emit_data([50], _Th1_2),
                                                            _Th3 = xa_cmod_emit_data([0, Lbl_4], _Th2_2),
                                                            _Th4 = xa_cmod_emit_data([46, Hdr], _Th3),
                                                            _Th5 = xa_cmod_emit_data([46, N], _Th4),
                                                            xa_be_x64_emit_byte_list_data(Bs, _Th5)
                                                        end,
                                                        Cm1 = case (al_mod(N, 8) =:= 0) of
                                                            true -> xa_cmod_emit_data([46, 0], Cm0);
                                                            false -> Cm0
                                                        end,
                                                        _Th1_3 = [al_nth(0, St1_4), al_nth(1, St1_4), Cm1],
                                                        _Th2_3 = xa_be_x64_emit([15, Reg, Lbl_4], _Th1_3),
                                                        xa_be_x64_emit([11, Reg, 2], _Th2_3)
                                                end;
                                                false -> case (Kind =:= "raw") of
                                                    true -> case is_number(Payload) of
                                                        true -> xa_be_x64_emit([4, Reg, Payload], St);
                                                        false -> case is_list(Payload) of
                                                            true -> Lp_1 = xa_be_x64_new_data_lbl("xbx_dr_", St),
                                                            Lbl_5 = al_car(Lp_1),
                                                            St1_5 = al_cdr(Lp_1),
                                                            Cm1_1 = xa_be_x64_emit_raw_str_data(Lbl_5, Payload, al_nth(2, St1_5)),
                                                            xa_be_x64_emit([15, Reg, Lbl_5], [al_nth(0, St1_5), al_nth(1, St1_5), Cm1_1]);
                                                            false -> case ((is_list(Payload) andalso Payload =/= []) orelse
                                                                (is_tuple(Payload) andalso element(1, Payload) =:= al_vec)) of
                                                                true -> Lp_2 = xa_be_x64_new_data_lbl("xbx_dr_", St),
                                                                Lbl_6 = al_car(Lp_2),
                                                                St1_6 = al_cdr(Lp_2),
                                                                Bs_1 = xa_be_x64_vec_to_list(Payload),
                                                                Cm1_2 = xa_be_x64_emit_byte_list_data(
                                                                    Bs_1,
                                                                    xa_cmod_emit_data([0, Lbl_6], xa_cmod_emit_data([50], al_nth(2, St1_6)))
                                                                ),
                                                                xa_be_x64_emit([15, Reg, Lbl_6], [al_nth(0, St1_6), al_nth(1, St1_6), Cm1_2]);
                                                                false -> xa_be_x64_emit([4, Reg, 0], St)
                                                            end
                                                        end
                                                    end;
                                                    false -> case (Kind =:= "symbol") of
                                                        true -> xa_be_x64_load_const_reg(['imm-sym', al_str(Payload)], Reg, BoxIntP, DataMap, St);
                                                        false -> case (Kind =:= "bigint") of
                                                            true -> Dec = case is_list(Payload) of
                                                                true -> Payload;
                                                                false -> al_str(Payload)
                                                            end,
                                                            Pair_4 = xa_cmod_intern_big(Dec, al_nth(2, St)),
                                                            Lbl_7 = xa_obj_sym("xbig_", al_car(Pair_4), al_cdr(Pair_4)),
                                                            St1_7 = [al_nth(0, St), al_nth(1, St), al_cdr(Pair_4)],
                                                            xa_be_x64_emit([16, Reg, Lbl_7], St1_7);
                                                            false -> case (Kind =:= "f64") of
                                                                true -> S = case is_float(Payload) of
                                                                    true -> al_str(Payload);
                                                                    false -> al_str(Payload)
                                                                end,
                                                                case (is_float(Payload) andalso al_null(xa_be_x64_float_special_bits(S))) of
                                                                    true ->
                                                                        Pair_5 = xa_be_x64_data_quote(Kind, A1, Payload, al_nth(2, St)),
                                                                        Lbl_8 = xa_obj_sym("xq_", al_car(Pair_5), al_cdr(Pair_5)),
                                                                        St1_8 = [al_nth(0, St), al_nth(1, St), al_cdr(Pair_5)],
                                                                        case al_truthy(BoxIntP) of
                                                                            true -> xa_be_x64_emit([16, Reg, Lbl_8], St1_8);
                                                                            false ->
                                                                                _Th1_4 = St1_8,
                                                                                _Th2_4 = xa_be_x64_emit([16, Reg, Lbl_8], _Th1_4),
                                                                                xa_be_x64_emit([2, Reg, Reg, 3], _Th2_4)
                                                                        end;
                                                                    false -> xa_be_x64_load_const_reg(['imm-f', S], Reg, BoxIntP, DataMap, St)
                                                                end;
                                                                false -> case ((Kind =:= "u8-vec") orelse (Kind =:= "i32-vec") orelse (Kind =:= "i64-vec")) of
                                                                    true -> Lp_3 = xa_be_x64_new_data_lbl("xbx_dtv_", St),
                                                                    Lbl_9 = al_car(Lp_3),
                                                                    St1_9 = al_cdr(Lp_3),
                                                                    Xs = case (Payload =:= nil orelse Payload =:= []) of
                                                                        true -> nil;
                                                                        false -> xa_be_x64_vec_to_list(Payload)
                                                                    end,
                                                                    N_1 = xa_list_len(Xs),
                                                                    Knum = case (Kind =:= "u8-vec") of
                                                                        true -> 248;
                                                                        false -> case (Kind =:= "i32-vec") of
                                                                            true -> 184;
                                                                            false -> 136
                                                                        end
                                                                    end,
                                                                    Eb = case (Kind =:= "u8-vec") of
                                                                        true -> 1;
                                                                        false -> case (Kind =:= "i32-vec") of
                                                                            true -> 4;
                                                                            false -> 8
                                                                        end
                                                                    end,
                                                                    Aligned_1 = xa_be_x64_align_up((16 + (N_1 * Eb)), 8),
                                                                    Hdr_1 = (Knum + (Aligned_1 * 256)),
                                                                    Cm1_3 = begin
                                                                        _Th1_5 = al_nth(2, St1_9),
                                                                        _Th2_5 = xa_cmod_emit_data([50], _Th1_5),
                                                                        _Th3_1 = xa_cmod_emit_data([0, Lbl_9], _Th2_5),
                                                                        _Th4_1 = xa_cmod_emit_data([46, Hdr_1], _Th3_1),
                                                                        xa_cmod_emit_data([46, N_1], _Th4_1)
                                                                    end,
                                                                    _Th1_6 = case (Kind =:= "u8-vec") of
                                                                        true -> xa_be_x64_emit_byte_list_data(Xs, Cm1_3);
                                                                        false -> case (Kind =:= "i32-vec") of
                                                                            true -> xa_be_x64_emit_i32_list_data(Xs, Cm1_3);
                                                                            false -> xa_be_x64_emit_i64_list_data(Xs, Cm1_3)
                                                                        end
                                                                    end,
                                                                    _Th2_6 = [al_nth(0, St1_9), al_nth(1, St1_9), _Th1_6],
                                                                    _Th3_2 = xa_be_x64_emit([15, Reg, Lbl_9], _Th2_6),
                                                                    xa_be_x64_emit([11, Reg, 5], _Th3_2);
                                                                    false -> case ((Kind =:= "pair") orelse (Kind =:= "vec") orelse (Kind =:= "map")) of
                                                                        true -> Cm = al_nth(2, St),
                                                                        Pair_6 = xa_be_x64_data_quote(Kind, A1, Payload, Cm),
                                                                        Lbl_10 = xa_obj_sym("xq_", al_car(Pair_6), al_cdr(Pair_6)),
                                                                        St1_10 = [al_nth(0, St), al_nth(1, St), al_cdr(Pair_6)],
                                                                        xa_be_x64_emit([16, Reg, Lbl_10], St1_10);
                                                                        false -> xa_be_x64_emit([4, Reg, 7], St)
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                end;
                                false -> xa_be_x64_emit([4, Reg, 7], St)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Look up an AIR vreg's pre-resolved concrete x86-64 operand in O(1) (frame slot 25: the vreg-id-indexed vector of
%% `xa-be-x64-build-xloc-vec`, or a `vname -> xloc` map), falling back to exact error diagnostics on a miss.
xa_be_x64_vreg_loc(Vname, LocMap, Vmap, Fr) ->
    Xm = al_at(Fr, 25),
    case (is_tuple(Xm) andalso element(1, Xm) =:= al_vec) of
        true ->
            Vid = xa_air_ra_vmap_get(Vmap, Vname),
            Xloc = case (is_number(Vid) andalso (Vid >= 0) andalso (Vid < al_len(Xm))) of
                true -> al_at(Xm, Vid);
                false -> nil
            end,
            case (Xloc =:= nil orelse Xloc =:= []) of
                true -> xa_be_x64_vreg_loc_slow(Vname, Vid, LocMap, Fr);
                false -> Xloc
            end;
        false ->
            Xloc_1 = maps:get(Vname, Xm, nil),
            case (Xloc_1 =:= nil orelse Xloc_1 =:= []) of
                true -> xa_be_x64_vreg_loc_slow(Vname, xa_air_ra_vmap_get(Vmap, Vname), LocMap, Fr);
                false -> Xloc_1
            end
    end.

%% Checked resolution of a vreg (`vid`: its id, nil when unknown) with no pre-resolved operand.
xa_be_x64_vreg_loc_slow(Vname, Vid, LocMap, Fr) ->
    case (Vid =:= nil orelse Vid =:= []) of
        true -> error(("Unknown AIR vreg: " ++ Vname));
        false ->
            Loc = maps:get(Vid, LocMap, nil),
            case (Loc =:= nil orelse Loc =:= []) of
                true -> error(("Unallocated AIR vreg: " ++ Vname));
                false -> case is_list(Loc) of
                    true -> Gid = xa_be_x64_gpr_id(Loc),
                    case (Gid >= 0) of
                        true -> al_cons(gpr, Gid);
                        false ->
                            Xid = xa_be_x64_xmm_id(Loc),
                            case (Xid >= 0) of
                                true -> al_cons(xmm, Xid);
                                false -> error(("Unknown x64 register: " ++ Loc))
                            end
                    end;
                    false -> Rep = xa_air_ra_vrep_get(xa_be_x64_fr_vrep_m(Fr), Vid),
                    SimdP = ((not (Rep =:= nil orelse Rep =:= [])) andalso (Rep =:= "simd")),
                    xa_be_x64_resolve_loc_typed(Loc, SimdP, Fr)
                end
            end
    end.

%% Load either a vreg or a constant AIR operand into a target GPR.
xa_be_x64_load_op_gpr(Op, Reg, LocMap, Vmap, Fr, BoxIntP, DataMap, St) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true -> xa_be_x64_load_gpr(xa_be_x64_vreg_loc(xa_air_v_op_arg1(Op), LocMap, Vmap, Fr), Reg, St);
        false -> xa_be_x64_load_const_reg(Op, Reg, BoxIntP, DataMap, St)
    end.

%% Load a vreg or constant AIR operand into an XMM register (routing immediates via r11 + movq).
xa_be_x64_load_op_xmm(Op, Xreg, LocMap, Vmap, Fr, DataMap, St) ->
    Tag = xa_air_v_op_tag(Op),
    case (Tag =:= var) of
        true -> xa_be_x64_load_xmm(xa_be_x64_vreg_loc(xa_air_v_op_arg1(Op), LocMap, Vmap, Fr), Xreg, Fr, St);
        false ->
            _Th1 = St,
            _Th2 = xa_be_x64_load_const_reg(Op, 11, nil, DataMap, _Th1),
            xa_be_x64_emit([79, Xreg, 11], _Th2)
    end.

%% Extract a sign-extended imm32 value for direct mov qword [mem], imm32 stores, or nil if unencodable.
xa_be_x64_const_i32_if_ok(Op, BoxIntP, DataMap) ->
    Tag = xa_air_v_op_tag(Op),
    A1 = xa_air_v_op_arg1(Op),
    case (Tag =:= 'imm-nil') of
        true -> 7;
        false -> case (Tag =:= 'imm-i') of
            true -> case al_truthy(BoxIntP) of
                true -> case al_truthy(xa_be_x64_fixnum_fits(A1)) of
                    true ->
                        V = (A1 * 8),
                        case al_truthy(xa_be_x64_i32_fits(V)) of
                            true -> V;
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case al_truthy(xa_be_x64_i32_fits(A1)) of
                    true -> A1;
                    false -> nil
                end
            end;
            false -> case (Tag =:= 'imm-data') of
                true -> Entry = case (DataMap =:= nil orelse DataMap =:= []) of
                    true -> nil;
                    false -> maps:get(A1, DataMap, nil)
                end,
                case ((not (Entry =:= nil orelse Entry =:= [])) andalso
                    (al_nth(0, Entry) =:= "raw") andalso
                    is_number(al_nth(1, Entry)) andalso
                    al_truthy(xa_be_x64_i32_fits(al_nth(1, Entry)))) of
                    true -> al_nth(1, Entry);
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Materialize a constant AIR operand directly into a GPR or memory slot (using mov-mi64 when imm32 fits).
xa_be_x64_store_const_xloc(DstXloc, Op, BoxIntP, DataMap, St) ->
    case (al_car(DstXloc) =:= gpr) of
        true -> xa_be_x64_load_const_reg(Op, al_cdr(DstXloc), BoxIntP, DataMap, St);
        false ->
            Imm32 = case (al_car(DstXloc) =:= mem) of
                true -> xa_be_x64_const_i32_if_ok(Op, BoxIntP, DataMap);
                false -> nil
            end,
            case (not (Imm32 =:= nil orelse Imm32 =:= [])) of
                true -> xa_be_x64_emit([142, 5, al_cdr(DstXloc), Imm32], St);
                false ->
                    _Th1 = St,
                    _Th2 = xa_be_x64_load_const_reg(Op, 11, BoxIntP, DataMap, _Th1),
                    xa_be_x64_store_gpr(DstXloc, 11, _Th2)
            end
    end.

%% Move any AIR operand (vreg or constant) into any resolved destination (GPR, XMM, or memory).
xa_be_x64_move_op_to_xloc(DstXloc, Op, LocMap, Vmap, Fr, BoxIntP, DataMap, St) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true -> Sloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(Op), LocMap, Vmap, Fr),
        xa_be_x64_mov_xloc(DstXloc, Sloc, Fr, St);
        false -> case (al_car(DstXloc) =:= xmm) of
            true -> xa_be_x64_load_op_xmm(Op, al_cdr(DstXloc), LocMap, Vmap, Fr, DataMap, St);
            false -> xa_be_x64_store_const_xloc(DstXloc, Op, BoxIntP, DataMap, St)
        end
    end.

%% Decode low-level MIR constraints once: low 3 bits are the fixed-use family,
%% 8 prefers tying the result to input zero, and 16/32 fix result zero to rax/rdx.
% local
xa_be_x64_mir_l_constraints(Op, C2) ->
    case C2 of
        97 -> case ((Op =:= "l.add") orelse (Op =:= "l.and") orelse (Op =:= "l.add.ovf") orelse (Op =:= "l.add.c")) of
            true -> 8;
            false -> 0
        end;
        115 -> case (Op =:= "l.sdiv") of
            true -> 17;
            false -> case (Op =:= "l.srem") of
                true -> 33;
                false -> case (Op =:= "l.sys") of
                    true -> 21;
                    false -> case ((Op =:= "l.shl") orelse (Op =:= "l.shr") orelse (Op =:= "l.sar")) of
                        true -> 10;
                        false -> case ((Op =:= "l.sub") orelse (Op =:= "l.sub.ovf") orelse (Op =:= "l.sub.c")) of
                            true -> 8;
                            false -> 0
                        end
                    end
                end
            end
        end;
        117 -> case (Op =:= "l.udiv") of
            true -> 17;
            false -> case ((Op =:= "l.urem") orelse (Op =:= "l.umulh")) of
                true -> 33;
                false -> 0
            end
        end;
        109 -> case (Op =:= "l.mulh") of
            true -> 33;
            false -> case (Op =:= "l.memcpy") of
                true -> 4;
                false -> 0
            end
        end;
        99 -> case (Op =:= "l.cas") of
            true -> 19;
            false -> case (Op =:= "l.cycles") of
                true -> 16;
                false -> 0
            end
        end;
        111 -> case (Op =:= "l.or") of
            true -> 8;
            false -> 0
        end;
        120 -> case (Op =:= "l.xor") of
            true -> 8;
            false -> 0
        end;
        102 -> case ((Op =:= "l.fadd") orelse
            (Op =:= "l.fsub") orelse
            (Op =:= "l.fmul") orelse
            (Op =:= "l.fdiv") orelse
            (Op =:= "l.fmin") orelse
            (Op =:= "l.fmax")) of
            true -> 8;
            false -> 0
        end;
        112 -> case (Op =:= "l.ptr.add") of
            true -> 8;
            false -> 0
        end;
        _ -> 0
    end.

%% Cache the ABI register lists and GPR count for a fixed call or return's operand walk, plus the layout `lay` (call
%% or function layout, nil for today's convention) at element 6 and `ret-p` (read FP results, not arguments) at 7.
% local
xa_be_x64_mir_call_use_cfg(Target, RetP, Lay) ->
    Regs = case al_truthy(RetP) of
        true -> xa_air_ra_tgt_rets(Target);
        false -> xa_air_ra_tgt_args(Target)
    end,
    [0, Regs, xa_air_ra_tgt_fp(Target), true, 2, xa_list_len(Regs), Lay, RetP].

%% Fast path when an instruction has NO fixed-register operand constraints (90%+ of MIR instructions).
%% When `has-fp-p` is nil, skips `vrep-m` lookup and 3 string comparisons per operand.
xa_be_x64_mir_add_uses_nofixed_int(RawArgs, Vmap, Acc) ->
    case (RawArgs =:= nil orelse RawArgs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(RawArgs),
            case (not (xa_air_v_op_tag(A) =:= var)) of
                true -> xa_be_x64_mir_add_uses_nofixed_int(al_cdr(RawArgs), Vmap, Acc);
                false ->
                    Vid = xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(A)),
                    case (Vid =:= nil orelse Vid =:= []) of
                        true -> xa_be_x64_mir_add_uses_nofixed_int(al_cdr(RawArgs), Vmap, Acc);
                        false -> xa_be_x64_mir_add_uses_nofixed_int(al_cdr(RawArgs), Vmap, al_cons(xa_air_ra_mk_use(Vid, any), Acc))
                    end
            end
    end.

%% Fast path when an instruction has NO fixed-register operand constraints in a function with FP/SIMD vregs.
xa_be_x64_mir_add_uses_nofixed(RawArgs, Vmap, VrepM, Acc) ->
    case (RawArgs =:= nil orelse RawArgs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(RawArgs),
            case (not (xa_air_v_op_tag(A) =:= var)) of
                true -> xa_be_x64_mir_add_uses_nofixed(al_cdr(RawArgs), Vmap, VrepM, Acc);
                false ->
                    Vid = xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(A)),
                    case (Vid =:= nil orelse Vid =:= []) of
                        true -> xa_be_x64_mir_add_uses_nofixed(al_cdr(RawArgs), Vmap, VrepM, Acc);
                        false ->
                            Rep0 = xa_air_ra_vrep_get(VrepM, Vid),
                            Con = case ((not (Rep0 =:= nil orelse Rep0 =:= [])) andalso
                                ((Rep0 =:= "f64") orelse (Rep0 =:= "f32") orelse (Rep0 =:= "simd"))) of
                                true -> fp;
                                false -> any
                            end,
                            xa_be_x64_mir_add_uses_nofixed(
                                al_cdr(RawArgs),
                                Vmap,
                                VrepM,
                                al_cons(xa_air_ra_mk_use(Vid, Con), Acc)
                            )
                    end
            end
    end.

%% Detect whether any vreg in the function has FP or SIMD representation so integer-only functions skip vrep-m lookups.
xa_be_x64_vregs_has_fp_p(Vregs, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Rep = xa_air_ra_vreg_rep(al_at(Vregs, I)),
            case ((Rep =:= "f64") orelse (Rep =:= "f32") orelse (Rep =:= "simd")) of
                true -> true;
                false -> xa_be_x64_vregs_has_fp_p(Vregs, al_wrap((I + 1)), N)
            end
    end.

%% Translate AIR operand uses into MIR RA use constraints (SysV call/ret regs, rax for div/mulh/cas,
%% rcx for shifts, rdi/rsi/rdx for memcpy, Linux syscall regs), relaxing duplicate fixed uses of one vreg.
xa_be_x64_mir_add_uses_raw(RawArgs, RawIdx, Vmap, VrepM, Ucfg, Gidx, Fidx, FixedSeen, Acc) ->
    case (RawArgs =:= nil orelse RawArgs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(RawArgs),
            case (not (xa_air_v_op_tag(A) =:= var)) of
                true ->
                    xa_be_x64_mir_add_uses_raw(
                        al_cdr(RawArgs),
                        al_wrap((RawIdx + 1)),
                        Vmap,
                        VrepM,
                        Ucfg,
                        Gidx,
                        Fidx,
                        FixedSeen,
                        Acc
                    );
                false ->
                    Vid = xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(A)),
                    case (Vid =:= nil orelse Vid =:= []) of
                        true ->
                            xa_be_x64_mir_add_uses_raw(
                                al_cdr(RawArgs),
                                al_wrap((RawIdx + 1)),
                                Vmap,
                                VrepM,
                                Ucfg,
                                Gidx,
                                Fidx,
                                FixedSeen,
                                Acc
                            );
                        false ->
                            Rep0 = case (VrepM =:= nil orelse VrepM =:= []) of
                                true -> nil;
                                false -> xa_air_ra_vrep_get(VrepM, Vid)
                            end,
                            FpOrSimd = ((not (Rep0 =:= nil orelse Rep0 =:= [])) andalso
                                ((Rep0 =:= "f64") orelse (Rep0 =:= "f32") orelse (Rep0 =:= "simd"))),
                            Ukind = al_nth(0, Ucfg),
                            Targs = al_nth(1, Ucfg),
                            Tfp = al_nth(2, Ucfg),
                            FixedCallP = al_nth(3, Ucfg),
                            CasOldIdx = al_nth(4, Ucfg),
                            NTargs = al_nth(5, Ucfg),
                            ConRaw = case al_truthy(FixedCallP) of
                                true -> case al_truthy(FpOrSimd) of
                                    true -> case al_truthy(case al_truthy(al_nth(7, Ucfg)) of
                                        true -> xa_air_int_fp_ret_reg_p(al_nth(6, Ucfg), Fidx);
                                        false -> xa_air_int_fp_arg_reg_p(al_nth(6, Ucfg), Fidx)
                                    end) of
                                        true -> [fixed, al_nth(Fidx, Tfp)];
                                        false -> fp
                                    end;
                                    false -> case (Gidx < NTargs) of
                                        true -> [fixed, al_nth(Gidx, Targs)];
                                        false -> any
                                    end
                                end;
                                false -> case ((Ukind =:= 1) andalso (RawIdx =:= 0)) of
                                    true -> [fixed, "rax"];
                                    false -> case ((Ukind =:= 2) andalso (RawIdx =:= 1)) of
                                        true -> [fixed, "rcx"];
                                        false -> case ((Ukind =:= 3) andalso (RawIdx =:= CasOldIdx)) of
                                            true -> [fixed, "rax"];
                                            false -> case ((Ukind =:= 4) andalso (RawIdx =:= 0)) of
                                                true -> [fixed, "rdi"];
                                                false -> case ((Ukind =:= 4) andalso (RawIdx =:= 1)) of
                                                    true -> [fixed, "rsi"];
                                                    false -> case ((Ukind =:= 4) andalso (RawIdx =:= 2)) of
                                                        true -> [fixed, "rdx"];
                                                        false -> case ((Ukind =:= 5) andalso (RawIdx < 7)) of
                                                            true -> [fixed, al_nth(RawIdx, ["rax", "rdi", "rsi", "rdx", "r10", "r8", "r9"])];
                                                            false -> case al_truthy(FpOrSimd) of
                                                                true -> fp;
                                                                false -> any
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end,
                            IsFixed = ((is_list(ConRaw) andalso ConRaw =/= []) andalso (al_car(ConRaw) =:= fixed)),
                            DupFixed = case al_truthy(IsFixed) of
                                true ->
                                    ((not (FixedSeen =:= nil orelse FixedSeen =:= [])) andalso maps:is_key(Vid, FixedSeen));
                                false -> nil
                            end,
                            Con = case al_truthy(DupFixed) of
                                true ->
                                    case al_truthy(FpOrSimd) of
                                        true -> fp;
                                        false -> any
                                    end;
                                false -> ConRaw
                            end,
                            Fseen1 = case (al_truthy(IsFixed) andalso (not al_truthy(DupFixed))) of
                                true ->
                                    al_put(case (FixedSeen =:= nil orelse FixedSeen =:= []) of
    true -> #{};
    false -> FixedSeen
end, Vid, true);
                                false -> FixedSeen
                            end,
                            Gidx1 = case (al_truthy(FixedCallP) andalso (not al_truthy(FpOrSimd))) of
                                true -> al_wrap((Gidx + 1));
                                false -> Gidx
                            end,
                            Fidx1 = case (al_truthy(FixedCallP) andalso al_truthy(FpOrSimd)) of
                                true -> al_wrap((Fidx + 1));
                                false -> Fidx
                            end,
                            xa_be_x64_mir_add_uses_raw(
                                al_cdr(RawArgs),
                                al_wrap((RawIdx + 1)),
                                Vmap,
                                VrepM,
                                Ucfg,
                                Gidx1,
                                Fidx1,
                                Fseen1,
                                al_cons(xa_air_ra_mk_use(Vid, Con), Acc)
                            )
                    end
            end
    end.

%% Use index the destination of a SIMD op prefers to share (RA `tied` hint), or nil: `v.fma` accumulates into its
%% addend (vfmadd231 dst = a*b + dst), 128-bit `v.add`/`v.mul`/`v.div`/`v.cmpeq` are 2-address SSE (dst op= src),
%% and a `v.extract`/`v.widen`/`v.sqrt` reusing its dying source register needs no copy.
xa_be_x64_mir_v_tie_idx(Opstr, RawArgs, Dsts) ->
    case (Opstr =:= "v.fma") of
        true -> case ((xa_list_len(RawArgs) =:= 3) andalso
            (xa_air_v_op_tag(al_nth(0, RawArgs)) =:= var) andalso
            (xa_air_v_op_tag(al_nth(1, RawArgs)) =:= var) andalso
            (xa_air_v_op_tag(al_nth(2, RawArgs)) =:= var)) of
            true -> 2;
            false -> nil
        end;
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
            true -> case ((is_list(RawArgs) andalso RawArgs =/= []) andalso
                (xa_air_v_op_tag(al_car(RawArgs)) =:= var) andalso
                (is_list(Dsts) andalso Dsts =/= []) andalso
                (xa_air_type_bytes(xa_air_v_dst_type(al_car(Dsts))) =< 16)) of
                true -> 0;
                false -> nil
            end;
            false -> case ((Opstr =:= "v.extract") orelse
                (Opstr =:= "v.widen") orelse
                (Opstr =:= "v.sqrt") orelse
                (Opstr =:= "v.pack") orelse
                (Opstr =:= "v.packh")) of
                true -> Src = case ((is_list(RawArgs) andalso RawArgs =/= []) andalso
                    (xa_air_v_op_tag(al_car(RawArgs)) =:= 'imm-type')) of
                    true -> al_cdr(RawArgs);
                    false -> RawArgs
                end,
                case ((is_list(Src) andalso Src =/= []) andalso (xa_air_v_op_tag(al_car(Src)) =:= var)) of
                    true -> 0;
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Fast-path def list builder for integer/val-only functions (no FP/SIMD vregs, skips vrep-m lookups).
xa_be_x64_mir_build_defs_int(Dvids, Idx, Fixed0, Trets, NTrets, CallOrRet, Tied0Ok, Gidx, Acc) ->
    case (Dvids =:= nil orelse Dvids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Vid = al_car(Dvids),
            Con = case ((Idx =:= 0) andalso (not (Fixed0 =:= nil orelse Fixed0 =:= []))) of
                true -> [fixed, Fixed0];
                false -> case ((Idx =:= 0) andalso al_truthy(Tied0Ok)) of
                    true -> [
                        tied,
                        case is_number(Tied0Ok) of
                            true -> Tied0Ok;
                            false -> 0
                        end
                    ];
                    false -> case al_truthy(CallOrRet) of
                        true -> case (Gidx < NTrets) of
                            true -> [fixed, al_nth(Gidx, Trets)];
                            false -> any
                        end;
                        false -> any
                    end
                end
            end,
            Gidx1 = case al_truthy(CallOrRet) of
                true -> al_wrap((Gidx + 1));
                false -> Gidx
            end,
            xa_be_x64_mir_build_defs_int(
                al_cdr(Dvids),
                al_wrap((Idx + 1)),
                Fixed0,
                Trets,
                NTrets,
                CallOrRet,
                Tied0Ok,
                Gidx1,
                al_cons(xa_air_ra_mk_def(Vid, Con), Acc)
            )
    end.

%% Attach x86-64 RA definition constraints across both GPR and FP/SIMD vregs.
xa_be_x64_mir_build_defs_loop(Dvids, Idx, VrepM, Fixed0, Trets, NTrets, Tfp, CallOrRet, Tied0Ok, Gidx, Fidx, Acc, Lay) ->
    case (VrepM =:= nil orelse VrepM =:= []) of
        true -> xa_be_x64_mir_build_defs_int(Dvids, Idx, Fixed0, Trets, NTrets, CallOrRet, Tied0Ok, Gidx, Acc);
        false -> case (Dvids =:= nil orelse Dvids =:= []) of
            true -> lists:reverse(Acc);
            false -> Vid = al_car(Dvids),
            Rep0 = xa_air_ra_vrep_get(VrepM, Vid),
            FpOrSimd = ((not (Rep0 =:= nil orelse Rep0 =:= [])) andalso
                ((Rep0 =:= "f64") orelse (Rep0 =:= "f32") orelse (Rep0 =:= "simd"))),
            Con = case ((Idx =:= 0) andalso (not (Fixed0 =:= nil orelse Fixed0 =:= []))) of
                true -> [fixed, Fixed0];
                false -> case ((Idx =:= 0) andalso al_truthy(Tied0Ok)) of
                    true -> [
                        tied,
                        case is_number(Tied0Ok) of
                            true -> Tied0Ok;
                            false -> 0
                        end
                    ];
                    false -> case al_truthy(CallOrRet) of
                        true -> case al_truthy(FpOrSimd) of
                            true -> case al_truthy(xa_air_int_fp_ret_reg_p(Lay, Fidx)) of
                                true -> [fixed, al_nth(Fidx, Tfp)];
                                false -> fp
                            end;
                            false -> case (Gidx < NTrets) of
                                true -> [fixed, al_nth(Gidx, Trets)];
                                false -> any
                            end
                        end;
                        false -> case al_truthy(FpOrSimd) of
                            true -> fp;
                            false -> any
                        end
                    end
                end
            end,
            Gidx1 = case (al_truthy(CallOrRet) andalso (not al_truthy(FpOrSimd))) of
                true -> al_wrap((Gidx + 1));
                false -> Gidx
            end,
            Fidx1 = case (al_truthy(CallOrRet) andalso al_truthy(FpOrSimd)) of
                true -> al_wrap((Fidx + 1));
                false -> Fidx
            end,
            xa_be_x64_mir_build_defs_loop(
                al_cdr(Dvids),
                al_wrap((Idx + 1)),
                VrepM,
                Fixed0,
                Trets,
                NTrets,
                Tfp,
                CallOrRet,
                Tied0Ok,
                Gidx1,
                Fidx1,
                al_cons(xa_air_ra_mk_def(Vid, Con), Acc),
                Lay
            )
        end
    end.

%% Attach result ABI constraints for calls (from the result half of the call's layout `lay`, nil for today's
%% convention), or default constraints for other non-l instructions.
% local
xa_be_x64_mir_build_call_defs(Dvids, VrepM, Target, CallP, Lay) ->
    Trets = case al_truthy(CallP) of
        true -> xa_air_ra_tgt_rets(Target);
        false -> nil
    end,
    xa_be_x64_mir_build_defs_loop(
        Dvids,
        0,
        VrepM,
        nil,
        Trets,
        xa_list_len(Trets),
        case al_truthy(CallP) of
            true -> xa_air_ra_tgt_fp(Target);
            false -> nil
        end,
        CallP,
        nil,
        0,
        0,
        nil,
        Lay
    ).

%% Lower one AIR instruction to an RA MIR instruction with exact safepoint/call/arena/catch
%% flags, hardware clobber sets, and fixed/tied operand constraints.
xa_be_x64_mir_inst(Ins, Vmap, VrepM, Target, AllCallerClobs) ->
    Op0 = xa_air_inst_op(Ins),
    Opstr = case is_list(Op0) of
        true -> Op0;
        false -> al_str(Op0)
    end,
    C0 = case (al_len(Opstr) > 0) of
        true -> al_at(Opstr, 0);
        false -> 0
    end,
    xa_be_x64_mir_inst_op(Ins, Opstr, C0, Vmap, VrepM, Target, AllCallerClobs, nil).

%% Returns the x86-64 register clobber list for an `l.*` op with decoded constraint mask `con` (shared by MIR lowering and LSR).
% -spec xa_be_x64_mir_l_clobbers_con(any(), integer(), integer(), any(), any()) -> any().
xa_be_x64_mir_l_clobbers_con(Opstr, C2, Con, RawArgs, AllCallerClobs) ->
    Ukind = (Con band 7),
    case ((C2 =:= 97) andalso (Opstr =:= "l.alloc")) of
        true -> ["rax", "rcx"];
        false -> case (((C2 =:= 97) andalso (Opstr =:= "l.alloc.fill")) orelse
            ((C2 =:= 115) andalso (Opstr =:= "l.store.wb")) orelse
            ((C2 =:= 109) andalso (Opstr =:= "l.memset"))) of
            true -> AllCallerClobs;
            false -> case ((C2 =:= 105) andalso (Opstr =:= "l.isa")) of
                true -> ["rax", "rcx", "rdx", "flags"];
                false -> case ((C2 =:= 99) andalso
                    (Opstr =:= "l.cpu.has") andalso
                    (not al_truthy(xa_be_x64_cpu_has_flag_p(RawArgs)))) of
                    true -> ["rax", "rcx", "rdx"];
                    false -> case ((Ukind =:= 1) orelse (Con =:= 16)) of
                        true -> ["rax", "rdx"];
                        false -> case ((Ukind =:= 2) andalso
                            al_pairp(al_cdr(RawArgs)) andalso
                            (not (xa_air_v_op_tag(al_car(al_cdr(RawArgs))) =:= 'imm-i'))) of
                            true -> ["rcx"];
                            false -> case (Ukind =:= 3) of
                                true -> ["rax"];
                                false -> case (Ukind =:= 4) of
                                    true -> ["rdi", "rsi", "rdx", "rcx"];
                                    false -> case (Ukind =:= 5) of
                                        true -> ["rax", "rcx", "r11", "rdi", "rsi", "rdx", "r10", "r8", "r9"];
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

%% Returns the x86-64 register clobber list for an `l.*` AIR-L instruction (delegates to `xa-be-x64-mir-l-clobbers-con`).
% -spec xa_be_x64_mir_l_clobbers(any(), integer(), any(), any()) -> any().
xa_be_x64_mir_l_clobbers(Opstr, C2, RawArgs, AllCallerClobs) ->
    xa_be_x64_mir_l_clobbers_con(
        Opstr,
        C2,
        xa_be_x64_mir_l_constraints(Opstr, C2),
        RawArgs,
        AllCallerClobs
    ).

%% Lower an instruction using the opcode already decoded by the MIR block walk.
% local
xa_be_x64_mir_inst_op(Ins, Opstr, C0, Vmap, VrepM, Target, AllCallerClobs, NogcFns) ->
    RawArgs = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    DefVids = case (Dsts =:= nil orelse Dsts =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Dsts)) of
            true -> Dv = xa_air_ra_vmap_get(Vmap, xa_air_v_dst_name(al_car(Dsts))),
            case (Dv =:= nil orelse Dv =:= []) of
                true -> nil;
                false -> [Dv]
            end;
            false -> xa_air_ra_bridge_dst_vids(Dsts, Vmap, nil)
        end
    end,
    case (C0 =:= 108) of
        true -> C2 = case (al_len(Opstr) > 2) of
            true -> al_at(Opstr, 2);
            false -> 0
        end,
        AllocP = ((C2 =:= 97) andalso ((Opstr =:= "l.alloc") orelse (Opstr =:= "l.alloc.fill"))),
        ColdAllocP = case al_truthy(AllocP) of true -> (Opstr =:= "l.alloc"); false -> nil end,
        Flags = case al_truthy(ColdAllocP) of
            true -> 257;
            false -> case al_truthy(AllocP) of
                true -> 1;
                false -> 0
            end
        end,
        Con = xa_be_x64_mir_l_constraints(Opstr, C2),
        Ukind = (Con band 7),
        Clobbers = xa_be_x64_mir_l_clobbers_con(Opstr, C2, Con, RawArgs, AllCallerClobs),
        Uses = case (Ukind =:= 0) of
            true ->
                case (VrepM =:= nil orelse VrepM =:= []) of
                    true -> xa_be_x64_mir_add_uses_nofixed_int(RawArgs, Vmap, nil);
                    false -> xa_be_x64_mir_add_uses_nofixed(RawArgs, Vmap, VrepM, nil)
                end;
            false ->
                CasOldIdx = case ((Ukind =:= 3) andalso
                    (is_list(RawArgs) andalso RawArgs =/= []) andalso
                    (xa_air_v_op_tag(al_car(RawArgs)) =:= 'imm-type')) of
                    true -> 3;
                    false -> 2
                end,
                xa_be_x64_mir_add_uses_raw(
                    RawArgs,
                    0,
                    Vmap,
                    VrepM,
                    [Ukind, nil, nil, nil, CasOldIdx, 0],
                    0,
                    0,
                    nil,
                    nil
                )
        end,
        Tied0Ok = case ((Con band 8) =:= 8) of
            true ->
                case (is_list(Uses) andalso Uses =/= []) of
                    true ->
                        xa_air_ra_bridge_raw_arg0_var_p(RawArgs);
                    false -> nil
                end;
            false -> nil
        end,
        Fixed0 = case (Con band 48) of
            16 -> "rax";
            32 -> "rdx";
            _ -> nil
        end,
        Defs = case (DefVids =:= nil orelse DefVids =:= []) of
            true -> nil;
            false -> case ((C2 =:= 99) andalso (Opstr =:= "l.clo.self")) of
                true -> nil;
                false -> case ((VrepM =:= nil orelse VrepM =:= []) andalso al_null(al_cdr(DefVids))) of
                    true -> [
                        xa_air_ra_mk_def(
                            al_car(DefVids),
                            case (not (Fixed0 =:= nil orelse Fixed0 =:= [])) of
                                true -> [fixed, Fixed0];
                                false -> case al_truthy(Tied0Ok) of
                                    true -> [tied, 0];
                                    false -> any
                                end
                            end
                        )
                    ];
                    false -> xa_be_x64_mir_build_defs_loop(DefVids, 0, VrepM, Fixed0, nil, 0, nil, nil, Tied0Ok, 0, 0, nil, nil)
                end
            end
        end,
        xa_air_ra_mk_minst(Opstr, Uses, Defs, Clobbers, Flags);
        false -> case (C0 =:= 118) of
            true -> Uses_1 = xa_be_x64_mir_add_uses_nofixed(RawArgs, Vmap, VrepM, nil),
            Tie = case ((is_list(Uses_1) andalso Uses_1 =/= []) andalso (is_list(DefVids) andalso DefVids =/= [])) of
                true -> xa_be_x64_mir_v_tie_idx(Opstr, RawArgs, xa_air_inst_dsts(Ins));
                false -> nil
            end,
            Defs_1 = case (DefVids =:= nil orelse DefVids =:= []) of
                true -> nil;
                false -> xa_be_x64_mir_build_defs_loop(DefVids, 0, VrepM, nil, nil, 0, nil, nil, Tie, 0, 0, nil, nil)
            end,
            xa_air_ra_mk_minst(Opstr, Uses_1, Defs_1, nil, 0);
            false -> Attrs = xa_air_inst_attrs(Ins),
            RtCallP = ((C0 =:= 99) andalso (Opstr =:= "call.rt")),
            ExtCallP = ((C0 =:= 99) andalso (Opstr =:= "call.ext")),
            ExtRawP = ((C0 =:= 99) andalso (Opstr =:= "call.ext.raw")),
            RtCallee = case (al_truthy(RtCallP) andalso (is_list(RawArgs) andalso RawArgs =/= [])) of
                true -> xa_air_v_callee_name(RawArgs);
                false -> nil
            end,
            SeedP = case al_truthy(RtCallP) of
                true ->
                    ((RtCallee =:= "rt_w1d_hash_seed") andalso
                        (xa_list_len(RawArgs) =:= 1) andalso
                        (xa_list_len(DefVids) =:= 1));
                false -> nil
            end,
            InNursP = case al_truthy(RtCallP) of
                true ->
                    (((RtCallee =:= "rt_w1d_in_nursery") orelse (RtCallee =:= "rt_w1d_vec_writable")) andalso
                        (xa_list_len(RawArgs) =:= 2) andalso
                        (xa_list_len(DefVids) =:= 1));
                false -> nil
            end,
            CallP = case (al_truthy(InNursP) orelse al_truthy(SeedP)) of
                true -> nil;
                false -> case (C0 =:= 99) of
                    true -> ((Opstr =:= "call") orelse
                        (Opstr =:= "call.u") orelse
                        (Opstr =:= "call.clo") orelse
                        (Opstr =:= "call.rt") orelse
                        (Opstr =:= "call.ext") orelse
                        (Opstr =:= "call.ext.raw"));
                    false -> (Opstr =:= "h.mv.call")
                end
            end,
            CloCallP = ((Opstr =:= "call.clo") orelse (Opstr =:= "h.mv.call")),
            RtGcP = case (RtCallee =:= nil orelse RtCallee =:= []) of
                true -> true;
                false -> (not al_truthy(xa_be_x64_rt_nogc_p(RtCallee)))
            end,
            NogcCallP = case ExtRawP of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case al_truthy(RtCallP) of
                        true ->
                            case ((not al_truthy(RtGcP)) orelse
                                ((is_list(Attrs) andalso Attrs =/= []) andalso
                                    al_truthy(begin
                                        NgAttr = xa_air_v_get_attr(Attrs, "nogc"),
                                        ((not (NgAttr =:= nil orelse NgAttr =:= [])) andalso
                                            (not al_null(al_cdr(NgAttr))) andalso
                                            ((al_cdr(xa_air_v_attr_eff_mask(Attrs, 0, nil)) band 28) =:= 0))
                                    end))) of
                                true ->
                                    ((Attrs =:= nil orelse Attrs =:= []) orelse al_null(xa_air_v_has_attr_p(Attrs, "safepoint")));
                                false -> nil
                            end;
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case al_truthy(NogcFns) of
                                true ->
                                    case al_truthy(CallP) of
                                        true ->
                                            case al_truthy(xa_air_v_call_op_p(Opstr)) of
                                                true ->
                                                    case (not al_truthy(xa_air_v_has_attr_p(Attrs, "safepoint"))) of
                                                        true ->
                                                            begin
                                                                Callee = xa_air_v_callee_name(RawArgs),
                                                                case al_truthy(Callee) of true -> maps:is_key(Callee, NogcFns); false -> nil end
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
            ArenaEnterP = ((C0 =:= 104) andalso (Opstr =:= "h.arena.enter")),
            ArenaExitP = ((C0 =:= 104) andalso (Opstr =:= "h.arena.exit")),
            CatchEnterP = ((C0 =:= 104) andalso (Opstr =:= "h.catch.enter")),
            CatchExitP = ((C0 =:= 104) andalso (Opstr =:= "h.catch.exit")),
            CloNewSpP = ((C0 =:= 104) andalso (Opstr =:= "h.clo.new") andalso (xa_list_len(RawArgs) > 1)),
            SafepointP = case case al_truthy(CallP) of true -> (not al_truthy(NogcCallP)); false -> nil end of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    case ArenaExitP of
                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                        _ ->
                            case CatchEnterP of
                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                _ ->
                                    case CloNewSpP of
                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                        _ ->
                                            case (C0 =:= 104) of true -> xa_air_ra_bridge_is_h_gc_op_p(Opstr); false -> nil end
                                    end
                            end
                    end
            end,
            F0 = case al_truthy(SafepointP) of
                true -> 1;
                false -> 0
            end,
            F1 = case al_truthy(CallP) of
                true -> (F0 bor 2);
                false -> F0
            end,
            F4 = case al_truthy(ArenaEnterP) of
                true -> (F1 bor 16);
                false -> F1
            end,
            F5 = case al_truthy(ArenaExitP) of
                true -> (F4 bor 32);
                false -> F4
            end,
            F6 = case al_truthy(CatchEnterP) of
                true -> (F5 bor 64);
                false -> F5
            end,
            Flags_1 = case al_truthy(CatchExitP) of
                true -> (F6 bor 128);
                false -> F6
            end,
            Clobbers_1 = case al_truthy(ExtCallP) of
                true -> (AllCallerClobs ++ xa_air_ra_tgt_root(Target));
                false -> case (al_truthy(CallP) orelse
                    al_truthy(ArenaExitP) orelse
                    al_truthy(SafepointP) orelse
                    al_truthy(ArenaEnterP)) of
                    true -> AllCallerClobs;
                    false -> case al_truthy(InNursP) of
                        true -> ["r10", "flags"];
                        false -> nil
                    end
                end
            end,
            VarRtP = case al_truthy(RtCallP) of
                true ->
                    case (not (RtCallee =:= nil orelse RtCallee =:= [])) of
                        true ->
                            xa_be_x64_rt_variadic_p(RtCallee);
                        false -> nil
                    end;
                false -> nil
            end,
            Lay = case al_truthy(CallP) of
                true -> xa_air_int_call_layout(Ins, Target);
                false -> nil
            end,
            FixedCallP = case al_truthy(CallP) of
                true ->
                    ((not al_truthy(CloCallP)) andalso (not al_truthy(VarRtP)));
                false -> nil
            end,
            UseArgs = case (al_truthy(ExtCallP) orelse al_truthy(ExtRawP)) of
                true ->
                    case ((is_list(RawArgs) andalso RawArgs =/= []) andalso al_pairp(al_cdr(RawArgs))) of
                        true -> al_cdr(al_cdr(RawArgs));
                        false -> nil
                    end;
                false -> RawArgs
            end,
            Uses_2 = case al_truthy(FixedCallP) of
                true -> Ucfg = xa_be_x64_mir_call_use_cfg(Target, nil, Lay),
                xa_be_x64_mir_add_uses_raw(UseArgs, 0, Vmap, VrepM, Ucfg, 0, 0, nil, nil);
                false -> case (VrepM =:= nil orelse VrepM =:= []) of
                    true -> xa_be_x64_mir_add_uses_nofixed_int(UseArgs, Vmap, nil);
                    false -> xa_be_x64_mir_add_uses_nofixed(UseArgs, Vmap, VrepM, nil)
                end
            end,
            Defs_2 = case (DefVids =:= nil orelse DefVids =:= []) of
                true -> nil;
                false -> xa_be_x64_mir_build_call_defs(DefVids, VrepM, Target, CallP, Lay)
            end,
            xa_air_ra_mk_minst(Opstr, Uses_2, Defs_2, Clobbers_1, Flags_1)
        end
    end.

%% Convert a block's AIR instructions into a list of RA MIR instructions.
xa_be_x64_mir_insts_loop(Insts, I, N, Vmap, VrepM, Target, AllCallerClobs, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_x64_mir_insts_loop(
                Insts,
                al_wrap((I + 1)),
                N,
                Vmap,
                VrepM,
                Target,
                AllCallerClobs,
                al_cons(xa_be_x64_mir_inst(xa_air_v_inst_at(Insts, I), Vmap, VrepM, Target, AllCallerClobs), Acc)
            )
    end.

%% Match adjacent fusible `(l.mul a b)` + `(l.umulh|l.mulh a b)` (same condition as `xa-be-x64-try-mul-mulh`) and
%% emit a 1-to-1 two-instruction MIR pair: `i` uses `(a, b)` and clobbers `rax`/`rdx` while `i+1` defines both
%% `lo` (any -> `%rax`) and `hi` (`fixed "rdx"`) with zero clobbers, so `lo` never steals a non-clobbered GPR.
% local
xa_be_x64_mir_try_mul_mulh(Ins0, Op0, Ins1, Vmap) ->
    Op1Raw = xa_air_inst_op(Ins1),
    Op1 = case is_list(Op1Raw) of
        true -> Op1Raw;
        false -> al_str(Op1Raw)
    end,
    FwdP = ((Op0 =:= "l.mul") andalso ((Op1 =:= "l.umulh") orelse (Op1 =:= "l.mulh"))),
    RevP = ((not al_truthy(FwdP)) andalso
        (Op1 =:= "l.mul") andalso
        ((Op0 =:= "l.umulh") orelse (Op0 =:= "l.mulh"))),
    case (not (al_truthy(FwdP) orelse al_truthy(RevP))) of
        true -> nil;
        false ->
            D0s = xa_air_inst_dsts(Ins0),
            D1s = xa_air_inst_dsts(Ins1),
            case (not ((is_list(D0s) andalso D0s =/= []) andalso
                al_null(al_cdr(D0s)) andalso
                (is_list(D1s) andalso D1s =/= []) andalso
                al_null(al_cdr(D1s)) andalso
                al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_car(D0s))))) andalso
                al_truthy(xa_be_x64_w64_p(al_str(xa_air_v_dst_type(al_car(D1s))))))) of
                true -> nil;
                false ->
                    A0s = xa_air_inst_args(Ins0),
                    A1s = xa_air_inst_args(Ins1),
                    X0 = al_nth(0, A0s),
                    Y0 = al_nth(1, A0s),
                    X1 = al_nth(0, A1s),
                    Y1 = al_nth(1, A1s),
                    case (not (((X0 =:= X1) andalso (Y0 =:= Y1)) orelse ((X0 =:= Y1) andalso (Y0 =:= X1)))) of
                        true -> nil;
                        false ->
                            LoD = case al_truthy(FwdP) of
                                true -> al_car(D0s);
                                false -> al_car(D1s)
                            end,
                            HiD = case al_truthy(FwdP) of
                                true -> al_car(D1s);
                                false -> al_car(D0s)
                            end,
                            LoV = xa_air_ra_vmap_get(Vmap, xa_air_v_dst_name(LoD)),
                            HiV = xa_air_ra_vmap_get(Vmap, xa_air_v_dst_name(HiD)),
                            case ((LoV =:= nil orelse LoV =:= []) orelse (HiV =:= nil orelse HiV =:= []) orelse (LoV =:= HiV)) of
                                true -> nil;
                                false ->
                                    U0 = case (xa_air_v_op_tag(X0) =:= var) of
                                        true ->
                                            V = xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(X0)),
                                            case (V =:= nil orelse V =:= []) of
                                                true -> nil;
                                                false -> [xa_air_ra_mk_use(V, [fixed, "rax"])]
                                            end;
                                        false -> nil
                                    end,
                                    U1 = case (xa_air_v_op_tag(Y0) =:= var) of
                                        true ->
                                            V_1 = xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(Y0)),
                                            case (V_1 =:= nil orelse V_1 =:= []) of
                                                true -> U0;
                                                false -> xa_append_fast(U0, [xa_air_ra_mk_use(V_1, any)])
                                            end;
                                        false -> U0
                                    end,
                                    Mi0 = xa_air_ra_mk_minst(Op0, U1, nil, ["rax", "rdx"], 0),
                                    Mi1 = xa_air_ra_mk_minst(
                                        Op1,
                                        nil,
                                        [xa_air_ra_mk_def(LoV, any), xa_air_ra_mk_def(HiV, [fixed, "rdx"])],
                                        nil,
                                        0
                                    ),
                                    al_cons(Mi0, Mi1)
                            end
                    end
            end
    end.

%% Collect closure-self vregs and per-block facts in the MIR walk, without rescanning AIR.
%% Bits 512 and 1024 flag h.case and cold blocks; bit 2048 suppresses cold-call inference at entry; bit 4096 keeps a
%% cold block's calls ordinary calls (xa-be-x64-cold-csp-ok-p); bit 8192 (a no-heap-regs target) makes only its nogc
%% calls cold safepoints: their saves use raw slots, so the frame stays uncounted for the `r12`/`r13` unlock.
% local
xa_be_x64_mir_insts_rev(Insts, I, N, Vmap, VrepM, Target, AllCallerClobs, NogcFns, Acc, Fmask, CloRev) ->
    case (I >= N) of
        true -> al_vec([Acc, Fmask, CloRev]);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            C0 = case (al_len(Op) > 0) of
                true -> al_at(Op, 0);
                false -> 0
            end,
            Mm = case ((C0 =:= 108) andalso
                (al_wrap((I + 1)) < N) andalso
                ((Op =:= "l.mul") orelse (Op =:= "l.umulh") orelse (Op =:= "l.mulh"))) of
                true -> xa_be_x64_mir_try_mul_mulh(Ins, Op, xa_air_v_inst_at(Insts, al_wrap((I + 1))), Vmap);
                false -> nil
            end,
            case (not (Mm =:= nil orelse Mm =:= [])) of
                true ->
                    xa_be_x64_mir_insts_rev(
                        Insts,
                        al_wrap((I + 2)),
                        N,
                        Vmap,
                        VrepM,
                        Target,
                        AllCallerClobs,
                        NogcFns,
                        [al_cdr(Mm) | al_cons(al_car(Mm), Acc)],
                        Fmask,
                        CloRev
                    );
                false ->
                    Mi0 = xa_be_x64_mir_inst_op(Ins, Op, C0, Vmap, VrepM, Target, AllCallerClobs, NogcFns),
                    Mi = case ((Fmask band 13312) =:= 1024) of
                        true -> xa_be_x64_mir_cold_call(Op, Mi0, nil);
                        false -> case ((Fmask band 13312) =:= 9216) of
                            true -> xa_be_x64_mir_cold_call(Op, Mi0, true);
                            false -> Mi0
                        end
                    end,
                    Extra = case ((C0 =:= 104) andalso (Op =:= "h.case")) of
                        true -> 512;
                        false -> case ((C0 =:= 99) andalso
                            ((Fmask band 3072) =:= 0) andalso
                            ((Op =:= "call.rt") orelse (Op =:= "call") orelse (Op =:= "call.u")) andalso
                            al_truthy(xa_be_x64_noreturn_rt_p(xa_air_v_callee_name(xa_air_inst_args(Ins))))) of
                            true -> 1024;
                            false -> 0
                        end
                    end,
                    Clo1 = case ((C0 =:= 108) andalso (Op =:= "l.clo.self")) of
                        true -> xa_rev_prepend(xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(Ins), Vmap, nil), CloRev);
                        false -> CloRev
                    end,
                    xa_be_x64_mir_insts_rev(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Vmap,
                        VrepM,
                        Target,
                        AllCallerClobs,
                        NogcFns,
                        al_cons(Mi, Acc),
                        (Fmask bor (xa_air_ra_minst_flags(Mi) bor Extra)),
                        Clo1
                    )
            end
    end.

%% True when no block opens a catch region or an arena (`handler` block, `h.catch.enter`, `h.arena.enter`), so a
%% cold block's call may become a cold safepoint: an unwind into this frame would skip the reload after the call, and
%% the arena scrub plan does not cover the save slots.
xa_be_x64_cold_csp_ok_p(Blocks, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(Blocks, I)), "handler")) of
            true -> nil;
            false -> case al_truthy(xa_be_x64_insts_open_region_p(
                xa_air_blk_insts(xa_air_v_blk_at(Blocks, I)),
                0,
                xa_air_v_ninsts(xa_air_blk_insts(xa_air_v_blk_at(Blocks, I)))
            )) of
                true -> nil;
                false -> xa_be_x64_cold_csp_ok_p(Blocks, al_wrap((I + 1)), N)
            end
        end
    end.

%% True when insts[i..n) holds an `h.catch.enter` or `h.arena.enter`.
xa_be_x64_insts_open_region_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Op = al_str(xa_air_inst_op(xa_air_v_inst_at(Insts, I))),
            ((Op =:= "h.catch.enter") orelse (Op =:= "h.arena.enter"))
        end) of
            true -> true;
            false -> xa_be_x64_insts_open_region_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% A call inside a cold block (a slow path) becomes a cold safepoint (MIR flag 256) without caller-saved clobbers: values
%% live across it keep their registers through the hot path, and the backend saves and reloads the caller-saved ones
%% around the call itself (RA save plan), instead of the allocator spilling them for their whole lifetime.
xa_be_x64_mir_cold_call(Op, Mi, NogcOnlyP) ->
    Fl = xa_air_ra_minst_flags(Mi),
    case ((not ((Fl band 2) =:= 0)) andalso
        ((Fl band 256) =:= 0) andalso
        ((not al_truthy(NogcOnlyP)) orelse ((Fl band 1) =:= 0)) andalso
        ((Op =:= "call.rt") orelse (Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.clo"))) of
        true -> xa_air_ra_mk_minst(al_at(Mi, 0), al_at(Mi, 1), al_at(Mi, 2), nil, (Fl bor 256));
        false -> Mi
    end.

%% True for verified noreturn runtime error routines (`rt_err_*` except returning `rt_err_i64_msg`, plus fatal/OOB traps);
%% used by both cold-block layout and post-RA deadness/peephole passes, so returning helpers must never match.
xa_be_x64_noreturn_rt_p(Nm) ->
    case is_list(Nm) of
        true ->
            case (not (Nm =:= "rt_err_i64_msg")) of
                true ->
                    case case (al_len(Nm) > 7) of true -> string_eq_at(Nm, 0, "rt_err_"); false -> nil end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((Nm =:= "rt_prim_oob") orelse
                                (Nm =:= "rt_prim_oob_val") orelse
                                (Nm =:= "rt_div_zero") orelse
                                (Nm =:= "rt_fatal_str") orelse
                                (Nm =:= "rt_gc_oom") orelse
                                (Nm =:= "rt_sb_stack_err") orelse
                                (Nm =:= "rt_b_error") orelse
                                (Nm =:= "rt_sandbox_fuel_err"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Lower blocks and wire abnormal catch edges, then append all closure-self vregs to the entry parameters.
%% Frame-retaining tailcalls stay safepoints, even when no outgoing argument slots are required.
% local
xa_be_x64_mir_blocks_loop(Blocks, I, N, Bmap, Bpvids, Vmap, VrepM, AbnEdgesM, Target, AllCallerClobs, NogcFns, CloRev, BlkAcc, SpP, CatchP, CspOff, FnLay) ->
    case (I >= N) of
        true ->
            CloVids = lists:reverse(CloRev),
            Blks = xa_air_list_to_vec(lists:reverse(BlkAcc)),
            Bs = case (CloVids =:= nil orelse CloVids =:= []) of
                true -> Blks;
                false ->
                    Entry = al_at(Blks, 0),
                    vec_set(Blks, 0, vec_set(Entry, 3, xa_append_fast(xa_air_ra_mblk_params(Entry), CloVids)))
            end,
            [Bs, SpP, CatchP, CloVids];
        false ->
            Blk = xa_air_v_blk_at(Blocks, I),
            Bname = xa_air_blk_name(Blk),
            Battrs = xa_air_blk_attrs(Blk),
            Insts = xa_air_blk_insts(Blk),
            Ni = xa_air_v_ninsts(Insts),
            ColdSeed = (CspOff bor case ((is_list(Battrs) andalso Battrs =/= []) andalso
    (al_truthy(xa_air_v_has_attr_p(Battrs, "cold")) orelse
        al_truthy(xa_air_v_has_attr_p(Battrs, "pwf-cold")))) of
    true -> 1024;
    false -> case (I =:= 0) of
        true -> 2048;
        false -> 0
    end
end),
            HandlerP = case (is_list(Battrs) andalso Battrs =/= []) of
                true ->
                    xa_air_v_has_attr_p(Battrs, "handler");
                false -> nil
            end,
            Params = al_at(Bpvids, I),
            MiRes = xa_be_x64_mir_insts_rev(
                Insts,
                0,
                Ni,
                Vmap,
                VrepM,
                Target,
                AllCallerClobs,
                NogcFns,
                nil,
                ColdSeed,
                CloRev
            ),
            MinstsRev = al_at(MiRes, 0),
            BodyFmask = al_at(MiRes, 1),
            ColdP = (not ((BodyFmask band 1024) =:= 0)),
            Tm = xa_air_blk_term(Blk),
            TmOp0 = xa_air_term_op(Tm),
            TmOp = case is_list(TmOp0) of
                true -> TmOp0;
                false -> al_str(TmOp0)
            end,
            TmArgs = xa_air_term_args(Tm),
            TcallP = xa_air_v_tailcall_op_p(TmOp),
            CloTcallP = (TmOp =:= "tailcall.clo"),
            RetP = (TmOp =:= "ret"),
            CretP = (TmOp =:= "h.catch-ret"),
            UserTrapP = ((TmOp =:= "trap") andalso
                (is_list(TmArgs) andalso TmArgs =/= []) andalso
                (al_str(xa_air_v_op_arg1(al_car(TmArgs))) =:= "user")),
            VarTrtP = case (TmOp =:= "tailcall.rt") of
                true ->
                    case (is_list(TmArgs) andalso TmArgs =/= []) of
                        true ->
                            xa_be_x64_rt_variadic_p(xa_air_v_callee_name(TmArgs));
                        false -> nil
                    end;
                false -> nil
            end,
            TmFixedCallP = case (al_truthy(RetP) orelse al_truthy(TcallP)) of
                true ->
                    ((not al_truthy(CloTcallP)) andalso (not al_truthy(VarTrtP)));
                false -> nil
            end,
            TmUses = case al_truthy(TmFixedCallP) of
                true -> TmUcfg = xa_be_x64_mir_call_use_cfg(Target, RetP, xa_air_int_term_layout(Tm, TmOp, FnLay, Target)),
                xa_be_x64_mir_add_uses_raw(TmArgs, 0, Vmap, VrepM, TmUcfg, 0, 0, nil, nil);
                false -> case (VrepM =:= nil orelse VrepM =:= []) of
                    true -> xa_be_x64_mir_add_uses_nofixed_int(TmArgs, Vmap, nil);
                    false -> xa_be_x64_mir_add_uses_nofixed(TmArgs, Vmap, VrepM, nil)
                end
            end,
            RetainingCallP = case CloTcallP of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> VarTrtP end,
            TmFlags = (case al_truthy(RetainingCallP) of
    true -> 2;
    false -> 0
end bor case (al_truthy(RetainingCallP) orelse al_truthy(CretP) orelse al_truthy(UserTrapP)) of
    true -> 1;
    false -> 0
end),
            TmMinst = xa_air_ra_mk_minst(TmOp, TmUses, nil, nil, TmFlags),
            Minsts = lists:reverse(al_cons(TmMinst, MinstsRev)),
            AllFmask = (BodyFmask bor TmFlags),
            HcaseRefs = case ((BodyFmask band 512) =:= 0) of
                true -> [nil];
                false -> xa_air_ra_bridge_hcase_refs_insts(Insts, 0, Ni, Bmap, Bpvids, Vmap, nil, nil)
            end,
            Trefs = xa_air_ra_bridge_blk_refs_loop(TmArgs, Bmap, Bpvids, Vmap, nil, nil),
            AbnSuccs = maps:get(I, AbnEdgesM, nil),
            NormSuccs = xa_air_ra_iset_from_list(xa_append_fast(al_car(HcaseRefs), al_car(Trefs))),
            Succs = case (AbnSuccs =:= nil orelse AbnSuccs =:= []) of
                true -> NormSuccs;
                false -> xa_air_ra_iset_union(AbnSuccs, NormSuccs)
            end,
            Ecs = xa_append_fast(al_cdr(HcaseRefs), al_cdr(Trefs)),
            CeTargets = case (not ((BodyFmask band 64) =:= 0)) of
                true -> xa_air_ra_bridge_catch_enters_insts(Insts, 0, Ni, Bmap, nil);
                false -> nil
            end,
            BlkCatch = case HandlerP of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not ((AllFmask band 192) =:= 0)) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            CretP
                    end
            end,
            BlkSp = case BlkCatch of
                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                _ ->
                    (not ((AllFmask band 1) =:= 0))
            end,
            Mblk = case (AbnSuccs =:= nil orelse AbnSuccs =:= []) of
                true -> xa_air_ra_mk_mblk_hc(I, Bname, ColdP, HandlerP, Params, Minsts, Succs, Ecs, CeTargets);
                false -> xa_air_ra_mk_mblk_hca(I, Bname, ColdP, HandlerP, Params, Minsts, Succs, Ecs, CeTargets, NormSuccs)
            end,
            xa_be_x64_mir_blocks_loop(
                Blocks,
                al_wrap((I + 1)),
                N,
                Bmap,
                Bpvids,
                Vmap,
                VrepM,
                AbnEdgesM,
                Target,
                AllCallerClobs,
                NogcFns,
                al_at(MiRes, 2),
                al_cons(Mblk, BlkAcc),
                case SpP of AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5; _ -> BlkSp end,
                case CatchP of AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6; _ -> BlkCatch end,
                CspOff,
                FnLay
            )
    end.

%% Build the x86-64 MIR function, vreg/block maps, representation map, and closure-self
%% vreg list needed to drive register allocation.
xa_be_x64_build_mir_nogc(AirFn, Target, NogcFns) ->
    Blocks = xa_air_fn_blocks(AirFn),
    Nblks = xa_air_v_nblks(Blocks),
    Valtbl = xa_air_fn_valtbl(AirFn),
    Vars = xa_air_v_ordered_vars(AirFn),
    Vr = xa_air_ra_bridge_vregs_v(Vars, Valtbl),
    Vmap = al_nth(0, Vr),
    VrepM = al_nth(1, Vr),
    Vregs = al_nth(2, Vr),
    Bi0 = xa_air_fn_blkidx(AirFn),
    Bmap = case (is_map(Bi0) andalso (al_len(Bi0) =:= Nblks)) of
        true -> Bi0;
        false -> xa_air_ra_bridge_blk_map_loop(Blocks, 0, Nblks, #{})
    end,
    Bpvids = xa_air_ra_bridge_blk_param_vids_loop(Blocks, 0, Nblks, Vmap, nil),
    AllCallerClobs = xa_air_ra_tgt_all_caller(Target),
    AbnEdgesM = case ((Nblks =:= 0) orelse (not al_truthy(xa_air_ra_blocks_have_handler_p(Blocks, 0, Nblks)))) of
        true -> #{};
        false ->
            xa_air_ra_bridge_catch_wl(
                xa_air_ra_q_push(0, [nil]),
                al_put(#{}, 0, true),
                Blocks,
                Bmap,
                al_put(#{}, 0, nil),
                #{}
            )
    end,
    MirVrepM = case al_truthy(xa_be_x64_vregs_has_fp_p(Vregs, 0, al_len(Vregs))) of
        true -> VrepM;
        false -> nil
    end,
    CspOff = case (not al_truthy(xa_be_x64_cold_csp_ok_p(Blocks, 0, Nblks))) of
        true -> 4096;
        false -> case al_truthy(xa_air_ra_tgt_is_pinned_p(Target, "r12")) of
            true -> 0;
            false -> 8192
        end
    end,
    Bres = xa_be_x64_mir_blocks_loop(
        Blocks,
        0,
        Nblks,
        Bmap,
        Bpvids,
        Vmap,
        MirVrepM,
        AbnEdgesM,
        Target,
        AllCallerClobs,
        NogcFns,
        nil,
        nil,
        nil,
        nil,
        CspOff,
        xa_air_int_fn_layout(AirFn, Target)
    ),
    [
        xa_air_ra_mk_mfn(
            xa_air_fn_name(AirFn),
            Vregs,
            al_nth(0, Bres),
            al_nth(1, Bres),
            al_nth(2, Bres),
            xa_air_fn_attrs(AirFn)
        ),
        Vmap,
        VrepM,
        Bmap,
        al_nth(3, Bres)
    ].

%% Build MIR for a single function without assuming anything about direct callees.
xa_be_x64_build_mir(AirFn, Target) ->
    xa_be_x64_build_mir_nogc(AirFn, Target, nil).

%% Map the only two reserved feature words to their cached-flag selectors.
% local
xa_be_x64_fpx_feature(Label) ->
    case (Label =:= "rt_has_avx2_fma") of
        true -> "avx2-fma";
        false -> case (Label =:= "rt_has_f16c") of
            true -> "f16c";
            false -> case (Label =:= "rt_has_sse41") of
                true -> "sse41";
                false -> case (Label =:= "rt_has_avx512vl_dq") of
                    true -> "avx512vl-dq";
                    false -> nil
                end
            end
        end
    end.

%% Recover the SSA name of an operand, without mistaking a symbolic immediate for a use.
xa_be_x64_fpx_var(Op) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true -> xa_air_v_op_arg1(Op);
        false -> nil
    end.

%% Index the two permitted intermediates in separate passes, allowing shared casts and loads after CSE.
% local
xa_be_x64_fpx_chain(Ins, Phase, Addrs, Acc) ->
    Op = xa_air_inst_op(Ins),
    Args = xa_air_inst_args(Ins),
    Ds = xa_air_inst_dsts(Ins),
    D = al_car(Ds),
    One = ((is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_null(al_cdr(Args))),
    Feature = case (Phase =:= 0) of
        true -> case (al_truthy(One) andalso
            (Op =:= "l.sym.addr") andalso
            (xa_air_v_dst_type(D) =:= "i64") andalso
            (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
            true -> xa_be_x64_fpx_feature(xa_air_v_op_arg1(al_car(Args)));
            false -> nil
        end;
        false -> case (al_truthy(One) andalso (Op =:= "l.i64.to.ptr") andalso (xa_air_v_dst_type(D) =:= "ptr")) of
            true -> xa_sb_get_val(xa_be_x64_fpx_var(al_car(Args)), Addrs);
            false -> nil
        end
    end,
    case al_truthy(Feature) of
        true -> xa_sb_put(xa_air_v_dst_name(D), Feature, Acc);
        false -> Acc
    end.

%% Walk all definitions, including cold and unreachable blocks, so an invalid address use cannot survive selection.
% local
xa_be_x64_fpx_chain_walk(Bs, B, I, Phase, Addrs, Acc) ->
    case (B >= xa_air_v_nblks(Bs)) of
        true -> Acc;
        false ->
            Is = xa_air_blk_insts(xa_air_v_blk_at(Bs, B)),
            case (I >= xa_air_v_ninsts(Is)) of
                true -> xa_be_x64_fpx_chain_walk(Bs, al_wrap((B + 1)), 0, Phase, Addrs, Acc);
                false ->
                    xa_be_x64_fpx_chain_walk(
                        Bs,
                        B,
                        al_wrap((I + 1)),
                        Phase,
                        Addrs,
                        xa_be_x64_fpx_chain(xa_air_v_inst_at(Is, I), Phase, Addrs, Acc)
                    )
            end
    end.

%% Reject any address/cast use outside the matching chain, including nested block arguments.
% local
xa_be_x64_fpx_check_uses(Vars, Except, Addrs, Casts) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> true;
        false -> case ((not (al_car(Vars) =:= Except)) andalso
            (al_truthy(xa_sb_get_val(al_car(Vars), Addrs)) orelse
                al_truthy(xa_sb_get_val(al_car(Vars), Casts)))) of
            true -> error("x64 FP feature flag address escapes its offset-zero i64 load");
            false -> xa_be_x64_fpx_check_uses(al_cdr(Vars), Except, Addrs, Casts)
        end
    end.

%% Reserved words may not be materialized by alternate symbolic address operands either.
% local
xa_be_x64_fpx_check_symbols(Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> true;
        false ->
            A = al_car(Args),
            Tag = xa_air_v_op_tag(A),
            case (((Tag =:= 'imm-data') orelse (Tag =:= 'imm-sym')) andalso
                al_truthy(xa_be_x64_fpx_feature(xa_air_v_op_arg1(A)))) of
                true -> error("x64 FP feature word must be read through l.sym.addr / l.i64.to.ptr / l.load");
                false -> case (Tag =:= 'blk-ref') of
                    true -> xa_be_x64_fpx_check_symbols(xa_append_fast(xa_air_v_op_arg2(A), al_cdr(Args)));
                    false -> case (Tag =:= 'sw-arm') of
                        true -> xa_be_x64_fpx_check_symbols(al_cons(xa_air_v_op_arg2(A), al_cdr(Args)));
                        false -> xa_be_x64_fpx_check_symbols(al_cdr(Args))
                    end
                end
            end
    end.

%% Fold every checked read to the existing cached RIP-load selector and discard its address definitions.
% local
xa_be_x64_fpx_fold_inst(Ins, Addrs, Casts) ->
    Op = xa_air_inst_op(Ins),
    A = xa_air_inst_args(Ins),
    Ds = xa_air_inst_dsts(Ins),
    Dn = case (is_list(Ds) andalso Ds =/= []) of
        true -> xa_air_v_dst_name(al_car(Ds));
        false -> nil
    end,
    Addr = case al_truthy(Dn) of true -> xa_sb_get_val(Dn, Addrs); false -> nil end,
    Cast = case al_truthy(Dn) of true -> xa_sb_get_val(Dn, Casts); false -> nil end,
    Base = xa_be_x64_fpx_var(al_nth(1, A)),
    Load = case (Op =:= "l.load") of
        true ->
            case al_truthy(Base) of
                true ->
                    case (al_nth(0, A) =:= ['imm-type', "i64"]) of
                        true ->
                            case (xa_list_len(A) =:= 3) of
                                true ->
                                    case (al_nth(2, A) =:= ['imm-i', 0]) of
                                        true ->
                                            case al_null(al_cdr(Ds)) of
                                                true ->
                                                    case (xa_air_v_dst_type(al_car(Ds)) =:= "i64") of
                                                        true ->
                                                            xa_sb_get_val(Base, Casts);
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
    _Sym = case al_truthy(Addr) of
        true -> true;
        false -> xa_be_x64_fpx_check_symbols(A)
    end,
    _Use = case al_truthy(Addrs) of
        true ->
            xa_be_x64_fpx_check_uses(
                xa_air_v_inst_vars(Ins),
                case al_truthy(Cast) of
                    true -> xa_be_x64_fpx_var(al_car(A));
                    false -> case al_truthy(Load) of
                        true -> Base;
                        false -> nil
                    end
                end,
                Addrs,
                Casts
            );
        false -> true
    end,
    case (al_truthy(Addr) orelse al_truthy(Cast)) of
        true -> nil;
        false -> case al_truthy(Load) of
            true -> xa_air_mk_inst(Ds, "l.cpu.has", [['imm-sym', Load]], nil, xa_air_inst_src(Ins), nil);
            false -> Ins
        end
    end.

%% Rewrite one instruction vector without retaining dead flag address vregs.
% local
xa_be_x64_fpx_fold_insts(Is, I, Addrs, Casts, Rev, Changed) ->
    case (I >= xa_air_v_ninsts(Is)) of
        true ->
            case al_truthy(Changed) of
                true -> xa_air_list_to_vec(lists:reverse(Rev));
                false -> Is
            end;
        false ->
            Old = xa_air_v_inst_at(Is, I),
            New = xa_be_x64_fpx_fold_inst(Old, Addrs, Casts),
            xa_be_x64_fpx_fold_insts(
                Is,
                al_wrap((I + 1)),
                Addrs,
                Casts,
                case (al_truthy(Addrs) andalso al_truthy(New)) of
                    true -> al_cons(New, Rev);
                    false -> Rev
                end,
                case Changed of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not (Old =:= New))
                end
            )
    end.

%% Preserve block identity when nothing folded, but validate every terminator's value and symbolic operands.
% local
xa_be_x64_fpx_fold_blocks(Bs, B, Addrs, Casts, Rev, Changed) ->
    case (B >= xa_air_v_nblks(Bs)) of
        true ->
            case al_truthy(Changed) of
                true -> xa_air_list_to_vec(lists:reverse(Rev));
                false -> nil
            end;
        false ->
            Blk = xa_air_v_blk_at(Bs, B),
            Tm = xa_air_blk_term(Blk),
            Is = xa_air_blk_insts(Blk),
            _Sym = xa_be_x64_fpx_check_symbols(xa_air_term_args(Tm)),
            _Use = case al_truthy(Addrs) of
                true -> xa_be_x64_fpx_check_uses(xa_air_v_term_vars(Tm), nil, Addrs, Casts);
                false -> true
            end,
            Out = xa_be_x64_fpx_fold_insts(Is, 0, Addrs, Casts, nil, nil),
            Same = (Is =:= Out),
            xa_be_x64_fpx_fold_blocks(
                Bs,
                al_wrap((B + 1)),
                Addrs,
                Casts,
                case al_truthy(Addrs) of
                    true ->
                        al_cons(case al_truthy(Same) of
                    true -> Blk;
                    false -> xa_air_mk_blk(B, xa_air_blk_name(Blk), xa_air_blk_params(Blk), Out, Tm, xa_air_blk_attrs(Blk))
                end, Rev);
                    false -> nil
                end,
                case Changed of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not al_truthy(Same))
                end
            )
    end.

%% Share the same canonical interpretation of cached feature reads between analysis and code generation.
xa_be_x64_fpx_fold(Fn) ->
    Bs = xa_air_fn_blocks(Fn),
    A = xa_be_x64_fpx_chain_walk(Bs, 0, 0, 0, nil, nil),
    C = case al_truthy(A) of
        true -> xa_be_x64_fpx_chain_walk(Bs, 0, 0, 1, A, nil);
        false -> nil
    end,
    Out = xa_be_x64_fpx_fold_blocks(Bs, 0, A, C, nil, nil),
    case al_truthy(Out) of
        true -> xa_air_opt_rebuild_fn(Fn, Out);
        false -> Fn
    end.

%% Zero-alloc scan: true iff any non-entry block in `blks[i..n)` has the `"loop-header"` attribute.
% -spec xa_be_x64_blks_has_lh_p(any(), integer(), integer()) -> boolean().
xa_be_x64_blks_has_lh_p(Blks, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Attrs = xa_air_blk_attrs(xa_air_v_blk_at(Blks, I)),
            case (is_list(Attrs) andalso Attrs =/= []) of
                true ->
                    xa_air_v_has_attr_p(Attrs, "loop-header");
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_be_x64_blks_has_lh_p(Blks, al_wrap((I + 1)), N)
        end
    end.

%% Classify FP v.fma by result width; check opcode first so non-v.fma instructions skip destination unpacking.
xa_be_x64_fpx_width(Ins) ->
    case (not (xa_air_inst_op(Ins) =:= "v.fma")) of
        true -> 0;
        false ->
            Ty = xa_air_v_dst_type(al_car(xa_air_inst_dsts(Ins))),
            case (al_truthy(xa_air_v_vec_type_p(Ty)) andalso al_truthy(xa_air_v_float_type_p(al_nth(1, Ty)))) of
                true ->
                    al_wrap((case (al_str(al_nth(1, Ty)) =:= "f32") of
    true -> 4;
    false -> 8
end * al_nth(2, Ty)));
                false -> 0
            end
    end.

%% Identify native operations that require a backend-generated dispatch diamond.
xa_be_x64_fpx_marker(Op, Width) ->
    case ((Op =:= "l.fma") orelse (Op =:= "l.fmsub") orelse (Width =:= 16)) of
        true -> "fma3";
        false -> case ((Op =:= "l.f16.widen") orelse
            (Op =:= "l.f16.narrow") orelse
            (Op =:= "v.f16.widen") orelse
            (Op =:= "v.f16.narrow")) of
            true -> "f16c";
            false -> case ((Op =:= "l.ffloor") orelse (Op =:= "l.fceil") orelse (Op =:= "l.ftrunc")) of
                true -> "sse41";
                false -> nil
            end
        end
    end.

%% Allocate a name guaranteed not to collide with original SSA or block names.
xa_be_x64_fpx_fresh(Prefix, N, Fn) ->
    S = (Prefix ++ al_str(N)),
    case (al_truthy(xa_sb_get_val(S, xa_air_fn_valtbl(Fn))) orelse
        al_truthy(xa_sb_get_val(S, xa_air_fn_blkidx(Fn)))) of
        true -> xa_be_x64_fpx_fresh(Prefix, al_wrap((N + 1)), Fn);
        false -> al_cons(S, al_wrap((N + 1)))
    end.

%% Emit a cold vector scratch sequence; wrappers overwrite the first 16 bytes, with the half selector kept immediate.
%% The result reloads through the buffer address the wrapper returns (`ret`), so no frame address lives across the call.
xa_be_x64_fpx_scratch(Ins, Ds, Ptr, Raw, Ret, Nm) ->
    Op = xa_air_inst_op(Ins),
    Args = xa_air_inst_args(Ins),
    W = (Op =:= "v.f16.widen"),
    F = (Op =:= "v.fma"),
    Size = case al_truthy(W) of
        true -> 16;
        false -> case al_truthy(F) of
            true -> 48;
            false -> 32
        end
    end,
    Ty = xa_air_v_dst_type(al_car(Ds)),
    Stype = case al_truthy(F) of
        true -> Ty;
        false -> case al_truthy(W) of
            true -> [vec, "i16", 8];
            false -> [vec, "f32", 4]
        end
    end,
    P = [var, Ptr],
    R = [var, Raw],
    Mt = ['imm-type', Stype],
    append(
        [
            xa_air_mk_inst([[Ptr, "ptr"]], "l.alloca", [['imm-i', Size]], nil, nil, nil),
            xa_air_mk_inst(nil, "v.store", [Mt, P, ['imm-i', 0], al_car(Args)], nil, nil, nil)
        ],
        case al_truthy(W) of
            true -> nil;
            false -> [xa_air_mk_inst(nil, "v.store", [Mt, P, ['imm-i', 16], al_nth(1, Args)], nil, nil, nil)]
        end,
        case al_truthy(F) of
            true -> [xa_air_mk_inst(nil, "v.store", [Mt, P, ['imm-i', 32], al_nth(2, Args)], nil, nil, nil)];
            false -> nil
        end,
        [
            xa_air_mk_inst([[Raw, "i64"]], "l.ptr.to.i64", [P], nil, nil, nil),
            xa_air_mk_inst(
                [[al_car(Ret), "i64"]],
                "call.rt",
                al_cons(['imm-sym', Nm], case al_truthy(W) of
                    true -> [R, al_nth(1, Args)];
                    false -> [R]
                end),
                nil,
                xa_air_inst_src(Ins),
                [["nogc", true]]
            ),
            xa_air_mk_inst([[al_cdr(Ret), "ptr"]], "l.i64.to.ptr", [[var, al_car(Ret)]], nil, nil, nil),
            xa_air_mk_inst(Ds, "v.load", [['imm-type', Ty], [var, al_cdr(Ret)], ['imm-i', 0]], nil, nil, nil)
        ]
    ).

%% Exact software helpers neither allocate nor use the moving heap.
% local
xa_be_x64_fpx_soft_nogc_p(Nm) ->
    ((Nm =:= "rt_fma_soft_f64") orelse
        (Nm =:= "rt_fma_soft_f32") orelse
        (Nm =:= "rt_fmsub_soft_f64") orelse
        (Nm =:= "rt_fmsub_soft_f32") orelse
        (Nm =:= "rt_fma_soft_v2f64") orelse
        (Nm =:= "rt_fma_soft_v4f32") orelse
        (Nm =:= "rt_f16_to_f32") orelse
        (Nm =:= "rt_f32_to_f16") orelse
        (Nm =:= "rt_f16_widen_v") orelse
        (Nm =:= "rt_f16_narrow_v") orelse
        (Nm =:= "rt_soft_f64_floor") orelse
        (Nm =:= "rt_soft_f64_ceil") orelse
        (Nm =:= "rt_soft_f64_trunc") orelse
        (Nm =:= "rt_soft_f64_round")).

%% Classify a redundant in-place `movsx-rr` `(145 w d d)` after a zero-extending producer or before a narrow
%% consumer (`bswap32`, `mov-rr32`, `and` mask, or dead-dst 32-bit SIB store): returns 'drop2 (drop `145` and the
%% redundant next zero-extend), 'drop1 (drop `145` alone), or nil.
xa_be_x64_peep_145_skip(W, D, S, R1, Acc, RefM) ->
    case ((not (D =:= S)) orelse (R1 =:= nil orelse R1 =:= [])) of
        true -> nil;
        false ->
            Nx = al_car(R1),
            Nop = al_car(Nx),
            Prev = case (is_list(Acc) andalso Acc =/= []) of
                true -> al_car(Acc);
                false -> nil
            end,
            Pop = case (is_list(Prev) andalso Prev =/= []) of
                true -> al_car(Prev);
                false -> -1
            end,
            case ((W =:= 32) andalso
                (Nop =:= 56) andalso
                (al_nth(1, Nx) =:= D) andalso
                (al_nth(2, Nx) =:= D) andalso
                ((Pop =:= 138) orelse (Pop =:= 135) orelse (Pop =:= 42) orelse (Pop =:= 247)) andalso
                (al_nth(1, Prev) =:= D)) of
                true -> drop2;
                false -> case ((W =:= 16) andalso
                    (Nop =:= 31) andalso
                    (al_nth(1, Nx) =:= D) andalso
                    (al_nth(2, Nx) =:= 65535) andalso
                    (Pop =:= 35) andalso
                    (al_nth(1, Prev) =:= D) andalso
                    (al_nth(2, Prev) =:= 16) andalso
                    al_pairp(al_cdr(Acc)) andalso
                    (al_car(al_cdr(Acc)) =:= [138, D]) andalso
                    al_truthy(xa_be_x64_peep_flags_dead_next_p(al_cdr(R1), al_cdr(RefM), 16))) of
                    true -> drop2;
                    false -> case (((W =:= 8) andalso (Nop =:= 31) andalso (al_nth(1, Nx) =:= D) andalso (al_nth(2, Nx) =:= 255)) orelse
                        ((W =:= 16) andalso
                            (Nop =:= 31) andalso
                            (al_nth(1, Nx) =:= D) andalso
                            (al_nth(2, Nx) =:= 65535)) orelse
                        ((W =:= 32) andalso (Nop =:= 138) andalso (al_nth(1, Nx) =:= D)) orelse
                        ((W =:= 32) andalso (Nop =:= 56) andalso (al_nth(1, Nx) =:= D) andalso (al_nth(2, Nx) =:= D)) orelse
                        ((W =:= 32) andalso
                            ((Nop =:= 43) orelse (Nop =:= 248)) andalso
                            (al_nth(3, Nx) =:= D) andalso
                            (not (al_nth(1, Nx) =:= D)) andalso
                            (not (al_nth(2, Nx) =:= D)) andalso
                            al_truthy(xa_be_x64_peep_dead_after_p(D, al_cdr(R1), 4)))) of
                        true -> drop1;
                        false -> nil
                    end
                end
            end
    end.

%% Emit flag-preserving `h2 = hi + phi + CF` via `adc-rr` (opcode 29) after `add` left CF live; returns updated state
%% or nil when both operands and destination are memory slots (falling back to regular lowering).
% local
xa_be_x64_emit_adc_pair(H2Xloc, HiXloc, PhiXloc, St) ->
    Dg = xa_be_x64_op_gpr_id(H2Xloc),
    Hg = xa_be_x64_op_gpr_id(HiXloc),
    Pg = xa_be_x64_op_gpr_id(PhiXloc),
    case ((Dg >= 0) andalso (Dg =:= Hg) andalso (Pg >= 0)) of
        true -> xa_be_x64_emit([29, Dg, Pg], St);
        false -> case ((Dg >= 0) andalso (Dg =:= Hg)) of
            true -> _Th1 = St,
            _Th2 = xa_be_x64_load_gpr(PhiXloc, 11, _Th1),
            xa_be_x64_emit([29, Dg, 11], _Th2);
            false -> case ((Dg >= 0) andalso (Dg =:= Pg) andalso (Hg >= 0)) of
                true -> xa_be_x64_emit([29, Dg, Hg], St);
                false -> case ((Dg >= 0) andalso (Dg =:= Pg)) of
                    true -> _Th1_1 = St,
                    _Th2_1 = xa_be_x64_load_gpr(HiXloc, 11, _Th1_1),
                    xa_be_x64_emit([29, Dg, 11], _Th2_1);
                    false -> case ((Dg >= 0) andalso (Pg >= 0)) of
                        true -> _Th1_2 = St,
                        _Th2_2 = xa_be_x64_load_gpr(HiXloc, Dg, _Th1_2),
                        xa_be_x64_emit([29, Dg, Pg], _Th2_2);
                        false -> case (Dg >= 0) of
                            true -> _Th1_3 = St,
                            _Th2_3 = xa_be_x64_load_gpr(HiXloc, Dg, _Th1_3),
                            _Th3 = xa_be_x64_load_gpr(PhiXloc, 11, _Th2_3),
                            xa_be_x64_emit([29, Dg, 11], _Th3);
                            false -> case (Pg >= 0) of
                                true -> _Th1_4 = St,
                                _Th2_4 = xa_be_x64_load_gpr(HiXloc, 11, _Th1_4),
                                _Th3_1 = xa_be_x64_emit([29, 11, Pg], _Th2_4),
                                xa_be_x64_store_gpr(H2Xloc, 11, _Th3_1);
                                false -> case (Hg >= 0) of
                                    true -> _Th1_5 = St,
                                    _Th2_5 = xa_be_x64_load_gpr(PhiXloc, 11, _Th1_5),
                                    _Th3_2 = xa_be_x64_emit([29, 11, Hg], _Th2_5),
                                    xa_be_x64_store_gpr(H2Xloc, 11, _Th3_2);
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when `xloc` is a resolved GPR or i32-displacement rbp-relative memory slot (mov-only, preserves RFLAGS).
% local
xa_be_x64_addc_xloc_ok_p(Xloc) ->
    case (is_list(Xloc) andalso Xloc =/= []) of
        true ->
            case (al_car(Xloc) =:= gpr) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (al_car(Xloc) =:= mem) of true -> xa_be_x64_i32_fits(al_cdr(Xloc)); false -> nil end
            end;
        false -> nil
    end.

%% Fuse the 4-instruction 128-bit carry-add idiom (`l.add.c` + `l.zext` + `l.add hi phi` + `l.add h1 cz`) at `i..i+3`
%% into `add` + `adc` directly on CF without `setb`/`movzx`/`and`. Returns updated state or nil.
xa_be_x64_try_addc_adc(Insts, I, N, Ctx, St) ->
    case (al_wrap((I + 3)) >= N) of
        true -> nil;
        false ->
            Ins0 = xa_air_v_inst_at(Insts, I),
            Ins1 = xa_air_v_inst_at(Insts, al_wrap((I + 1))),
            Ins2 = xa_air_v_inst_at(Insts, al_wrap((I + 2))),
            Ins3 = xa_air_v_inst_at(Insts, al_wrap((I + 3))),
            case (not ((al_str(xa_air_inst_op(Ins0)) =:= "l.add.c") andalso
                (al_str(xa_air_inst_op(Ins1)) =:= "l.zext") andalso
                (al_str(xa_air_inst_op(Ins2)) =:= "l.add") andalso
                (al_str(xa_air_inst_op(Ins3)) =:= "l.add"))) of
                true -> nil;
                false ->
                    D0s = xa_air_inst_dsts(Ins0),
                    D1s = xa_air_inst_dsts(Ins1),
                    D2s = xa_air_inst_dsts(Ins2),
                    D3s = xa_air_inst_dsts(Ins3),
                    A0s = xa_air_inst_args(Ins0),
                    A1s = xa_air_inst_args(Ins1),
                    A2s = xa_air_inst_args(Ins2),
                    A3s = xa_air_inst_args(Ins3),
                    case (not ((is_list(D0s) andalso D0s =/= []) andalso
                        al_pairp(al_cdr(D0s)) andalso
                        al_null(al_cdr(al_cdr(D0s))) andalso
                        (is_list(D1s) andalso D1s =/= []) andalso
                        al_null(al_cdr(D1s)) andalso
                        (is_list(D2s) andalso D2s =/= []) andalso
                        al_null(al_cdr(D2s)) andalso
                        (is_list(D3s) andalso D3s =/= []) andalso
                        al_null(al_cdr(D3s)) andalso
                        (al_str(xa_air_v_dst_type(al_nth(0, D0s))) =:= "i64") andalso
                        (al_str(xa_air_v_dst_type(al_nth(0, D1s))) =:= "i64") andalso
                        (al_str(xa_air_v_dst_type(al_nth(0, D2s))) =:= "i64") andalso
                        (al_str(xa_air_v_dst_type(al_nth(0, D3s))) =:= "i64") andalso
                        (xa_list_len(A0s) =:= 2) andalso
                        (xa_list_len(A1s) =:= 2) andalso
                        (xa_list_len(A2s) =:= 2) andalso
                        (xa_list_len(A3s) =:= 2))) of
                        true -> nil;
                        false ->
                            Sn = xa_air_v_dst_name(al_nth(0, D0s)),
                            Cfn = xa_air_v_dst_name(al_nth(1, D0s)),
                            Czn = xa_air_v_dst_name(al_nth(0, D1s)),
                            H1n = xa_air_v_dst_name(al_nth(0, D2s)),
                            H2n = xa_air_v_dst_name(al_nth(0, D3s)),
                            Uc = al_at(Ctx, 8),
                            Hi = al_nth(0, A2s),
                            Phi = al_nth(1, A2s),
                            U30 = al_nth(0, A3s),
                            U31 = al_nth(1, A3s),
                            case (not ((xa_air_v_op_tag(al_nth(1, A1s)) =:= var) andalso
                                (xa_air_v_op_arg1(al_nth(1, A1s)) =:= Cfn) andalso
                                (xa_be_x64_use_cnt(Uc, Cfn) =:= 1) andalso
                                (xa_be_x64_use_cnt(Uc, H1n) =:= 1) andalso
                                (xa_be_x64_use_cnt(Uc, Czn) =:= 1) andalso
                                (xa_air_v_op_tag(Hi) =:= var) andalso
                                (xa_air_v_op_tag(Phi) =:= var) andalso
                                (not (xa_air_v_op_arg1(Hi) =:= Sn)) andalso
                                (not (xa_air_v_op_arg1(Phi) =:= Sn)) andalso
                                (not (xa_air_v_op_arg1(Hi) =:= Czn)) andalso
                                (not (xa_air_v_op_arg1(Phi) =:= Czn)) andalso
                                (((xa_air_v_op_tag(U30) =:= var) andalso
                                        (xa_air_v_op_arg1(U30) =:= H1n) andalso
                                        (xa_air_v_op_tag(U31) =:= var) andalso
                                        (xa_air_v_op_arg1(U31) =:= Czn)) orelse
                                    ((xa_air_v_op_tag(U30) =:= var) andalso
                                        (xa_air_v_op_arg1(U30) =:= Czn) andalso
                                        (xa_air_v_op_tag(U31) =:= var) andalso
                                        (xa_air_v_op_arg1(U31) =:= H1n))))) of
                                true -> nil;
                                false ->
                                    DataMap = al_at(Ctx, 1),
                                    LocMap = al_at(Ctx, 2),
                                    Vmap = al_at(Ctx, 3),
                                    Fr = al_at(Ctx, 4),
                                    SXloc = xa_be_x64_vreg_loc(Sn, LocMap, Vmap, Fr),
                                    HiXloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(Hi), LocMap, Vmap, Fr),
                                    PhiXloc = xa_be_x64_vreg_loc(xa_air_v_op_arg1(Phi), LocMap, Vmap, Fr),
                                    H2Xloc = xa_be_x64_vreg_loc(H2n, LocMap, Vmap, Fr),
                                    Dg = xa_be_x64_op_gpr_id(SXloc),
                                    Hg = xa_be_x64_op_gpr_id(HiXloc),
                                    Pg = xa_be_x64_op_gpr_id(PhiXloc),
                                    Dg2 = xa_be_x64_op_gpr_id(H2Xloc),
                                    case ((not al_truthy(xa_be_x64_addc_xloc_ok_p(SXloc))) orelse
                                        (not al_truthy(xa_be_x64_addc_xloc_ok_p(HiXloc))) orelse
                                        (not al_truthy(xa_be_x64_addc_xloc_ok_p(PhiXloc))) orelse
                                        (not al_truthy(xa_be_x64_addc_xloc_ok_p(H2Xloc))) orelse
                                        (SXloc =:= HiXloc) orelse
                                        (SXloc =:= PhiXloc) orelse
                                        ((Dg2 < 0) andalso (Hg < 0) andalso (Pg < 0))) of
                                        true -> nil;
                                        false ->
                                            OpA0 = al_nth(0, A0s),
                                            OpB0 = al_nth(1, A0s),
                                            Ag = case (xa_air_v_op_tag(OpA0) =:= var) of
                                                true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpA0), LocMap, Vmap, Fr));
                                                false -> -1
                                            end,
                                            Bg = case (xa_air_v_op_tag(OpB0) =:= var) of
                                                true -> xa_be_x64_op_gpr_id(xa_be_x64_vreg_loc(xa_air_v_op_arg1(OpB0), LocMap, Vmap, Fr));
                                                false -> -1
                                            end,
                                            Sw = ((Dg >= 0) andalso (Bg =:= Dg) andalso (not (Ag =:= Dg))),
                                            St1 = xa_be_x64_emit_alu_ovf_core(
                                                23,
                                                "b",
                                                SXloc,
                                                nil,
                                                nil,
                                                case al_truthy(Sw) of
                                                    true -> OpB0;
                                                    false -> OpA0
                                                end,
                                                case al_truthy(Sw) of
                                                    true -> OpA0;
                                                    false -> OpB0
                                                end,
                                                LocMap,
                                                Vmap,
                                                Fr,
                                                DataMap,
                                                St
                                            ),
                                            xa_be_x64_emit_adc_pair(H2Xloc, HiXloc, PhiXloc, St1)
                                    end
                            end
                    end
            end
    end.

%% Straight-line GPR liveness proof supporting `add`/`sub`/`adc`/`sbb`/`and`/`or`/`xor`/`imul` and unreferenced labels.
% local
% -spec xa_be_x64_peep_dead_rr_p(any(), any(), any(), integer()) -> any().
xa_be_x64_peep_dead_rr_p(D, Xs, RefM, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true -> case ((not (RefM =:= nil orelse RefM =:= [])) andalso
                    (not maps:is_key(al_nth(1, Ins), al_car(RefM)))) of
                    true -> xa_be_x64_peep_dead_rr_p(D, al_cdr(Xs), RefM, Fuel);
                    false -> nil
                end;
                false -> case ((Op =:= 51) orelse (Op =:= 191)) of
                    true -> xa_be_x64_peep_dead_rr_p(D, al_cdr(Xs), RefM, Fuel);
                    false -> case (Op =:= 21) of
                        true -> xa_be_x64_peep_dead_at_ret_p(D);
                        false -> case (Op =:= 4) of
                            true -> case (al_car(al_cdr(Ins)) =:= D) of
                                true -> true;
                                false -> xa_be_x64_peep_dead_rr_p(D, al_cdr(Xs), RefM, al_wrap((Fuel - 1)))
                            end;
                            false -> case (((Op =:= 27) orelse (Op =:= 163)) andalso (al_car(al_cdr(Ins)) =:= al_nth(2, Ins))) of
                                true -> case (al_car(al_cdr(Ins)) =:= D) of
                                    true -> true;
                                    false -> xa_be_x64_peep_dead_rr_p(D, al_cdr(Xs), RefM, al_wrap((Fuel - 1)))
                                end;
                                false -> case ((Op =:= 1) orelse
                                    (Op =:= 2) orelse
                                    (Op =:= 14) orelse
                                    (Op =:= 38) orelse
                                    (Op =:= 135) orelse
                                    (Op =:= 143) orelse
                                    (Op =:= 245) orelse
                                    (Op =:= 261)) of
                                    true -> case ((al_car(al_cdr(Ins)) =:= D) andalso (not (al_nth(2, Ins) =:= D))) of
                                        true -> true;
                                        false -> case (al_nth(2, Ins) =:= D) of
                                            true -> nil;
                                            false -> xa_be_x64_peep_dead_rr_p(D, al_cdr(Xs), RefM, al_wrap((Fuel - 1)))
                                        end
                                    end;
                                    false -> case ((Op =:= 40) orelse
                                        (Op =:= 42) orelse
                                        (Op =:= 44) orelse
                                        (Op =:= 148) orelse
                                        (Op =:= 187) orelse
                                        (Op =:= 246) orelse
                                        (Op =:= 247)) of
                                        true -> case ((al_car(al_cdr(Ins)) =:= D) andalso
                                            (not (al_nth(2, Ins) =:= D)) andalso
                                            (not (al_nth(3, Ins) =:= D))) of
                                            true -> true;
                                            false -> case ((al_nth(2, Ins) =:= D) orelse (al_nth(3, Ins) =:= D)) of
                                                true -> nil;
                                                false -> xa_be_x64_peep_dead_rr_p(D, al_cdr(Xs), RefM, al_wrap((Fuel - 1)))
                                            end
                                        end;
                                        false -> case ((Op =:= 22) orelse
                                            (Op =:= 23) orelse
                                            (Op =:= 24) orelse
                                            (Op =:= 25) orelse
                                            (Op =:= 26) orelse
                                            (Op =:= 27) orelse
                                            (Op =:= 28) orelse
                                            (Op =:= 29) orelse
                                            (Op =:= 30) orelse
                                            (Op =:= 37) orelse
                                            (Op =:= 263)) of
                                            true -> case ((al_car(al_cdr(Ins)) =:= D) orelse (al_nth(2, Ins) =:= D)) of
                                                true -> nil;
                                                false -> xa_be_x64_peep_dead_rr_p(D, al_cdr(Xs), RefM, al_wrap((Fuel - 1)))
                                            end;
                                            false -> case ((Op =:= 10) orelse
                                                (Op =:= 11) orelse
                                                (Op =:= 12) orelse
                                                (Op =:= 13) orelse
                                                (Op =:= 31) orelse
                                                (Op =:= 32) orelse
                                                (Op =:= 33) orelse
                                                (Op =:= 34) orelse
                                                (Op =:= 35) orelse
                                                (Op =:= 36)) of
                                                true -> case ((al_car(al_cdr(Ins)) =:= D) orelse (not is_number(al_nth(2, Ins)))) of
                                                    true -> nil;
                                                    false -> xa_be_x64_peep_dead_rr_p(D, al_cdr(Xs), RefM, al_wrap((Fuel - 1)))
                                                end;
                                                false -> case ((Op =:= 39) orelse (Op =:= 136) orelse (Op =:= 144) orelse (Op =:= 3)) of
                                                    true -> case ((al_car(al_cdr(Ins)) =:= D) orelse (al_nth(3, Ins) =:= D)) of
                                                        true -> nil;
                                                        false -> xa_be_x64_peep_dead_rr_p(D, al_cdr(Xs), RefM, al_wrap((Fuel - 1)))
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

%% Fold `(1 tmp dst) (1 dst src) (23/25/26/27/37 dst tmp)` -> `(op dst src)` when `tmp` is dead after the ALU op
%% (exact value and RFLAGS identity by commutativity of add/or/and/xor/imul). Returns rewritten instruction or nil.
xa_be_x64_peep_try_comm_swap(Tmp, Dst, R1, RefM) ->
    case ((Tmp =:= 4) orelse
        (Tmp =:= 5) orelse
        (Dst =:= 4) orelse
        (Dst =:= 5) orelse
        (Tmp =:= Dst) orelse
        (not (is_list(R1) andalso R1 =/= [])) orelse
        (not al_pairp(al_cdr(R1)))) of
        true -> nil;
        false ->
            I1 = al_car(R1),
            I2 = al_car(al_cdr(R1)),
            case ((al_car(I1) =:= 1) andalso
                (al_car(al_cdr(I1)) =:= Dst) andalso
                al_truthy(begin
                    Src = al_nth(2, I1),
                    ((not (Src =:= Dst)) andalso (not (Src =:= Tmp)))
                end) andalso
                al_truthy(begin
                    Op2 = al_car(I2),
                    ((Op2 =:= 23) orelse (Op2 =:= 25) orelse (Op2 =:= 26) orelse (Op2 =:= 27) orelse (Op2 =:= 37))
                end) andalso
                (al_car(al_cdr(I2)) =:= Dst) andalso
                (al_nth(2, I2) =:= Tmp) andalso
                al_truthy(xa_be_x64_peep_dead_rr_p(Tmp, al_cdr(al_cdr(R1)), RefM, 12))) of
                true -> [al_car(I2), Dst, al_nth(2, I1)];
                false -> nil
            end
    end.

%% True when conditional-jump code `cc` reads only SF or ZF (never OF or CF), matching `add`/`sub` identically to `test r, r`.
% local
xa_be_x64_pp_sf_zf_cc_p(Cc) ->
    ((Cc =:= "s") orelse (Cc =:= "ns") orelse (Cc =:= "e") orelse (Cc =:= "ne")).

%% Like `xa-be-x64-pp-flags-dead-p`, also counting `mul`/`imul` (`63`/`64`) as flag-clobbering and following `jmp` (`7`).
% local
% -spec xa_be_x64_pp_flags_dead_jmp_p(any(), any(), integer()) -> any().
xa_be_x64_pp_flags_dead_jmp_p(Xs, LtM, Fuel) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Fuel =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Op =:= 63) orelse (Op =:= 64)) of
                true -> true;
                false -> case (Op =:= 7) of
                    true -> xa_be_x64_pp_flags_dead_jmp_p(maps:get(al_car(al_cdr(Ins)), LtM, nil), LtM, al_wrap((Fuel - 1)));
                    false -> case al_truthy(xa_be_x64_pp_flags_dead_p([Ins], 2)) of
                        true -> true;
                        false -> case ((Op =:= 0) orelse
                            (Op =:= 1) orelse
                            (Op =:= 2) orelse
                            (Op =:= 3) orelse
                            (Op =:= 4) orelse
                            (Op =:= 14) orelse
                            (Op =:= 38) orelse
                            (Op =:= 39) orelse
                            (Op =:= 51) orelse
                            (Op =:= 186) orelse
                            (Op =:= 191) orelse
                            (Op =:= 148)) of
                            true -> xa_be_x64_pp_flags_dead_jmp_p(al_cdr(Xs), LtM, al_wrap((Fuel - 1)));
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Fuse `(lea/add/sub d d k) (test d d) (jcc s|ns|e|ne tgt)` into `(add/sub d k) (jcc tgt)` when flags die after `jcc`.
% local
xa_be_x64_pp_add_jcc_loop(Xs, LtM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (((Op =:= 11) orelse
                    (Op =:= 12) orelse
                    ((Op =:= 14) andalso
                        (al_car(al_cdr(Ins)) =:= al_nth(2, Ins)) andalso
                        (not (al_nth(3, Ins) =:= 0)) andalso
                        al_truthy(xa_be_x64_i32_fits(al_nth(3, Ins))))) andalso
                al_truthy(begin
                    D = al_car(al_cdr(Ins)),
                    case (not (D =:= 4)) of
                        true ->
                            case (not (D =:= 5)) of
                                true ->
                                    case (is_list(R1) andalso R1 =/= []) of
                                        true ->
                                            case al_pairp(al_cdr(R1)) of
                                                true ->
                                                    begin
                                                        I1 = al_car(R1),
                                                        I2 = al_car(al_cdr(R1)),
                                                        case (al_car(I1) =:= 28) of
                                                            true ->
                                                                case (al_car(al_cdr(I1)) =:= D) of
                                                                    true ->
                                                                        case (al_nth(2, I1) =:= D) of
                                                                            true ->
                                                                                case ((al_car(I2) =:= 5) orelse (al_car(I2) =:= 6)) of
                                                                                    true ->
                                                                                        case al_truthy(xa_be_x64_pp_sf_zf_cc_p(al_car(al_cdr(I2)))) of
                                                                                            true ->
                                                                                                case al_truthy(xa_be_x64_pp_flags_dead_jmp_p(al_cdr(al_cdr(R1)), LtM, 16)) of
                                                                                                    true ->
                                                                                                        xa_be_x64_pp_flags_dead_jmp_p(maps:get(al_nth(2, I2), LtM, nil), LtM, 16);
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
                end)) of
                true ->
                    D_1 = al_car(al_cdr(Ins)),
                    Nins = case (Op =:= 14) of
                        true -> [11, D_1, al_nth(3, Ins)];
                        false -> Ins
                    end,
                    xa_be_x64_pp_add_jcc_loop(al_cdr(al_cdr(R1)), LtM, [al_car(al_cdr(R1)) | al_cons(Nins, Acc)]);
                false -> xa_be_x64_pp_add_jcc_loop(R1, LtM, al_cons(Ins, Acc))
            end
    end.

%% Run the `lea/add/sub + test + js/jns/je/jne` flag-fusion pass over x86-64 MIR `ir`.
xa_be_x64_pp_add_jcc_pass(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> Ir;
        false -> xa_be_x64_pp_add_jcc_loop(Ir, xa_be_x64_pp_lbl_tails(Ir, #{}), nil)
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

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_f64(X) when is_float(X) -> X;
al_f64(X) when is_integer(X) ->
    try float(X)
    catch
        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;
        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end
    end;
al_f64(S) when is_list(S) ->
    case string:to_float(S) of
        {F, _} when is_float(F) -> F;
        _ -> al_f64(al_int(S))
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

