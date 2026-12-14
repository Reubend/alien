% [Alien pure view (erlang) | 116 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_variadic_rt_p/1, xa_air_rt_reg_entry_aliases/3, xa_air_rt_reg_entry_names/3, xa_air_rt_build_fn_lbl_loop/2, xa_air_rt_core_fn_lbl_map/0, xa_air_rt_full_data_forms/0, xa_air_rt_full_data_forms_pal/1, xa_air_rt_full_merged_forms/0, xa_air_rt_add_tramp_lbls/1, xa_air_rt_target_x64_sysv_p/1, xa_air_rt_target_a64_hw_aead_p/1, xa_air_rt_target_x64_sysv_bmi2_p/1, xa_air_rt_full_merged_forms_for/1, xa_air_rt_full_mod/1, xa_air_rt_full_mod_and_lbl_map/1, xa_air_rt_hdr_lbl_loop/2, xa_air_rt_full_fn_lbl_map/0, xa_air_rt_bclo_add_specs/2, xa_air_rt_bclo_table/0, xa_air_rt_simd_fact/1, xa_air_rt_new_bclo_p/3, xa_air_rt_add_bclo/4, xa_air_rt_resolve_clo_lbl/1, xa_air_rt_push_vec_elems/4, xa_air_rt_air_tag_sym_p/1, xa_air_rt_scan_list_bclos/5, xa_air_rt_scan_sexp_bclos/4, xa_air_rt_collect_insts_bclos/6, xa_air_rt_collect_blks_bclos/6, xa_air_rt_collect_fns_bclos/4, xa_air_rt_collect_bclo_refs/2, xa_air_rt_trap_label/1, xa_air_rt_shake_add_clo_ref/2, xa_air_fpx_soft_helper/3, xa_air_rt_shake_fn_refs_inst/2, xa_air_rt_shake_fn_refs_term/2, xa_air_rt_shake_scan_insts/4, xa_air_rt_shake_scan_blks/4, xa_air_rt_shake_scan_mod_fns/2, xa_air_rt_qflags_to_roots/3, xa_air_rt_scan_quos_roots/3, xa_air_rt_scan_mod_data_roots/3, xa_air_rt_scan_fns_immf_p/1, xa_air_rt_shake_collect_entry_names/3, xa_air_rt_shake_reg_attr_aliases/3, xa_air_rt_shake_build_rt_maps/4, xa_air_rt_shake_worklist/4, xa_air_rt_shake_filter_fns/3, xa_air_rt_shake_mod/3, xa_air_rt_raw_push_list/2, xa_air_rt_raw_push_let_inits/2, xa_air_rt_raw_scan_body/4, xa_air_rt_raw_build_maps_and_lbls/6, xa_air_rt_raw_build_maps/5, xa_air_rt_raw_worklist/6, xa_air_rt_raw_filter_forms/3, xa_air_rt_static_target_p/1, xa_air_rt_pal_data_label_set/2, xa_air_rt_pal_ffi_str_p/1, xa_air_rt_pal_nonffi_label_set/2, xa_air_rt_drop_pal_data/4, xa_air_rt_shake_core_roots/0, xa_air_rt_compact_core_roots/0, xa_air_rt_compact_lib_core_roots/0, xa_air_rt_tramp_deps/2, xa_air_rt_standalone_jit_alts/0, xa_air_rt_nonjit_sb_alts/0, xa_air_rt_compact_nopar_alts/0, xa_air_rt_zero_stub_alts/0, xa_air_rt_refs_use_apply_p/1, xa_air_rt_r5_split_fns/1]).

%% Identifies runtime builtins using the variadic ABI (arity = -1) in the function-label table.
xa_air_rt_variadic_rt_p(Nm) ->
    ((Nm =:= "rt_b_vec") orelse
        (Nm =:= "rt_b_list") orelse
        (Nm =:= "rt_b_append") orelse
        (Nm =:= "rt_b_string_append") orelse
        (Nm =:= "rt_b_print") orelse
        (Nm =:= "rt_b_print_err") orelse
        (Nm =:= "rt_b_error") orelse
        (Nm =:= "rt_b_add") orelse
        (Nm =:= "rt_b_sub") orelse
        (Nm =:= "rt_b_mul") orelse
        (Nm =:= "rt_b_funcall") orelse
        (Nm =:= "rt_b_apply") orelse
        (Nm =:= "rt_b_fx_sub_v") orelse
        (Nm =:= "rt_b_map_new") orelse
        (Nm =:= "rt_b_xa_jit_sandbox") orelse
        (Nm =:= "rt_b_xa_jit_sandbox_stats") orelse
        (Nm =:= "rt_b_xa_jit_sandbox_isolated")).

%% Registers any extra (entry alias ...) labels from a routine's attributes into the label map.
xa_air_rt_reg_entry_aliases(Aliases, Arity, Acc) ->
    case (Aliases =:= nil orelse Aliases =:= []) of
        true -> Acc;
        false ->
            It = al_car(Aliases),
            case ((is_list(It) andalso It =/= []) andalso (al_str(al_car(It)) =:= "entry")) of
                true ->
                    xa_air_rt_reg_entry_aliases(
                        al_cdr(Aliases),
                        Arity,
                        xa_air_rt_reg_entry_names(al_cdr(It), Arity, Acc)
                    );
                false -> xa_air_rt_reg_entry_aliases(al_cdr(Aliases), Arity, Acc)
            end
    end.

%% Inserts each entry-alias symbol into the (label nil arity) dispatch map.
xa_air_rt_reg_entry_names(Names, Arity, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            S = al_str(al_car(Names)),
            xa_air_rt_reg_entry_names(al_cdr(Names), Arity, xa_sb_put(S, [S, nil, Arity], Acc))
    end.

%% Builds the runtime function-label map (name -> (label nil arity)) from lowered AIR-L functions.
xa_air_rt_build_fn_lbl_loop(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            Arity = case al_truthy(xa_air_rt_variadic_rt_p(Nm)) of
                true -> -1;
                false -> xa_list_len(xa_air_fn_params(Fn))
            end,
            _Th1 = Acc,
            _Th2 = xa_sb_put(Nm, [Nm, nil, Arity], _Th1),
            _Th3 = xa_air_rt_reg_entry_aliases(xa_air_fn_attrs(Fn), Arity, _Th2),
            xa_air_rt_build_fn_lbl_loop(al_cdr(Fns), _Th3)
    end.

%% Returns the function-label map for the M4a core runtime plus the hand-assembled rt_gc_entry trampoline.
xa_air_rt_core_fn_lbl_map() ->
    M0 = xa_air_rt_build_fn_lbl_loop(xa_air_mod_funcs(xa_air_rt_core_mod("x86-64")), #{}),
    xa_sb_put("rt_gc_entry", ["rt_gc_entry", nil, 0], M0).

%% Flattens the static (data ...) forms of core, W1 (num/data/sys), W2 (sb/par), and PAL in merge order: the data
%% prefix of `xa-air-rt-full-merged-forms`, built without touching any routine form.
xa_air_rt_full_data_forms() ->
    xa_air_rt_full_data_forms_pal(xa_air_rt_pal_data()).

%% `xa-air-rt-full-data-forms` over an already computed PAL data list (callers that also index the PAL labels).
xa_air_rt_full_data_forms_pal(Pal) ->
    xa_air_rt_flatten_data(
        [
            xa_air_rt_core_data(),
            xa_air_rt_w1n_data(),
            xa_air_rt_w1d_data(),
            xa_air_rt_w1s_data(),
            xa_air_rt_w1f_data(),
            xa_air_rt_w1u_data(),
            xa_air_rt_w2s_data(),
            xa_air_rt_w2p_data(),
            Pal
        ],
        nil
    ).

%% Assembles and merges all static data and layered routines across core, W1 (num/data/sys), W2 (sb/par), and PAL.
xa_air_rt_full_merged_forms() ->
    Dlist = xa_air_rt_full_data_forms(),
    RoutineLists = [
        xa_air_rt_core_routines(),
        xa_air_rt_w1n_routines(),
        xa_air_rt_w1d_routines(),
        xa_air_rt_w1s_routines(),
        xa_air_rt_w1f_routines(),
        xa_air_rt_w1u_routines(),
        xa_air_rt_w2s_routines(),
        xa_air_rt_w2p_routines(),
        xa_air_rt_pal_routines()
    ],
    Routines = xa_air_rt_merge_routine_groups(RoutineLists, nil),
    xa_append_fast(Dlist, Routines).

%% Adds the arch-specific hand-assembled trampolines (GC, closure call, try/unwind, clone, JIT, longjmp) to a label map.
xa_air_rt_add_tramp_lbls(M) ->
    _Th1 = M,
    _Th2 = xa_sb_put("rt_gc_entry", ["rt_gc_entry", nil, 0], _Th1),
    _Th3 = xa_sb_put("rt_call_clo", ["rt_call_clo", nil, 3], _Th2),
    _Th4 = xa_sb_put("rt_call_clo_vec", ["rt_call_clo_vec", nil, 2], _Th3),
    _Th5 = xa_sb_put("rt_b_xa_try", ["rt_b_xa_try", nil, 1], _Th4),
    _Th6 = xa_sb_put("rt_unwind_return", ["rt_unwind_return", nil, 1], _Th5),
    _Th7 = xa_sb_put("rt_clone_thread", ["rt_clone_thread", nil, 4], _Th6),
    _Th8 = xa_sb_put("rt_jit_invoke_tramp", ["rt_jit_invoke_tramp", nil, 7], _Th7),
    _Th9 = xa_sb_put("rt_sb_longjmp", ["rt_sb_longjmp", nil, 1], _Th8),
    _Th10 = xa_sb_put("rt_lib_run_init_on_tc", ["rt_lib_run_init_on_tc", nil, 1], _Th9),
    _Th11 = xa_sb_put("xa_init_program", ["xa_init_program", nil, 0], _Th10),
    _Th12 = xa_sb_put("rt_sha256_blocks_shani", ["rt_sha256_blocks_shani", nil, 3], _Th11),
    _Th13 = xa_sb_put("rt_crc32c_hw", ["rt_crc32c_hw", nil, 3], _Th12),
    _Th14 = xa_sb_put("rt_x64_detect_avx2_fma", ["rt_x64_detect_avx2_fma", nil, 0], _Th13),
    _Th15 = xa_sb_put("rt_x64_detect_avx512vl_dq", ["rt_x64_detect_avx512vl_dq", nil, 0], _Th14),
    _Th16 = xa_sb_put("rt_x64_detect_sse41", ["rt_x64_detect_sse41", nil, 0], _Th15),
    _Th17 = xa_sb_put("rt_x64_detect_sha_ni", ["rt_x64_detect_sha_ni", nil, 0], _Th16),
    _Th18 = xa_sb_put("rt_aead_hw_probe", ["rt_aead_hw_probe", nil, 1], _Th17),
    _Th19 = xa_sb_put("rt_aead_aes128_ecb_hw", ["rt_aead_aes128_ecb_hw", nil, 1], _Th18),
    _Th20 = xa_sb_put("rt_aead_aes_ecb_hw", ["rt_aead_aes_ecb_hw", nil, 1], _Th19),
    _Th21 = xa_sb_put("rt_aead_aes128_cbcmac_hw", ["rt_aead_aes128_cbcmac_hw", nil, 1], _Th20),
    _Th22 = xa_sb_put("rt_aead_aes128_ctr_hw", ["rt_aead_aes128_ctr_hw", nil, 1], _Th21),
    _Th23 = xa_sb_put("rt_aead_aes128_gcm_hw", ["rt_aead_aes128_gcm_hw", nil, 1], _Th22),
    _Th24 = xa_sb_put("rt_aead_aes256_gcm_hw", ["rt_aead_aes256_gcm_hw", nil, 1], _Th23),
    _Th25 = xa_sb_put("rt_aead_chacha20_avx2", ["rt_aead_chacha20_avx2", nil, 1], _Th24),
    _Th26 = xa_sb_put("rt_aead_chacha20_avx512", ["rt_aead_chacha20_avx512", nil, 1], _Th25),
    _Th27 = xa_sb_put("rt_aead_aes256_gcm_siv_hw", ["rt_aead_aes256_gcm_siv_hw", nil, 1], _Th26),
    _Th28 = xa_sb_put("rt_argon2_fill_block_avx512", ["rt_argon2_fill_block_avx512", nil, 4], _Th27),
    _Th29 = xa_sb_put("rt_argon2_fill_block_avx2", ["rt_argon2_fill_block_avx2", nil, 4], _Th28),
    _Th30 = xa_sb_put("rt_sha512_hw_probe", ["rt_sha512_hw_probe", nil, 1], _Th29),
    _Th31 = xa_sb_put("rt_sha512_blocks_hw", ["rt_sha512_blocks_hw", nil, 4], _Th30),
    _Th32 = xa_sb_put("rt_sha512_blocks_avx512", ["rt_sha512_blocks_avx512", nil, 4], _Th31),
    _Th33 = xa_sb_put("rt_pqc_hw_probe", ["rt_pqc_hw_probe", nil, 1], _Th32),
    _Th34 = xa_sb_put("rt_keccak4x_hw", ["rt_keccak4x_hw", nil, 2], _Th33),
    _Th35 = xa_sb_put("rt_keccak1x_hw", ["rt_keccak1x_hw", nil, 2], _Th34),
    _Th36 = xa_sb_put("rt_keccak1x_avx512", ["rt_keccak1x_avx512", nil, 2], _Th35),
    _Th37 = xa_sb_put("rt_keccak1x_absorb_avx512", ["rt_keccak1x_absorb_avx512", nil, 5], _Th36),
    _Th38 = xa_sb_put("rt_pqmul_avx2", ["rt_pqmul_avx2", nil, 6], _Th37),
    _Th39 = xa_sb_put("rt_ntt_avx2", ["rt_ntt_avx2", nil, 4], _Th38),
    _Th40 = xa_sb_put("rt_ecc_hw_probe", ["rt_ecc_hw_probe", nil, 1], _Th39),
    _Th41 = xa_sb_put("rt_fe25519_mul_hw", ["rt_fe25519_mul_hw", nil, 3], _Th40),
    _Th42 = xa_sb_put("rt_fe25519_sq_hw", ["rt_fe25519_sq_hw", nil, 3], _Th41),
    _Th43 = xa_sb_put("rt_p256_mont_mul_hw", ["rt_p256_mont_mul_hw", nil, 3], _Th42),
    _Th44 = xa_sb_put("rt_p256_mont_sq_hw", ["rt_p256_mont_sq_hw", nil, 3], _Th43),
    _Th45 = xa_sb_put("rt_fe25519_add_hw", ["rt_fe25519_add_hw", nil, 3], _Th44),
    _Th46 = xa_sb_put("rt_fe25519_sub_hw", ["rt_fe25519_sub_hw", nil, 3], _Th45),
    _Th47 = xa_sb_put("rt_p256_add_hw", ["rt_p256_add_hw", nil, 3], _Th46),
    _Th48 = xa_sb_put("rt_p256_sub_hw", ["rt_p256_sub_hw", nil, 3], _Th47),
    _Th49 = xa_sb_put("rt_p256_dbl_hw", ["rt_p256_dbl_hw", nil, 2], _Th48),
    _Th50 = xa_sb_put("rt_p256_madd_hw", ["rt_p256_madd_hw", nil, 4], _Th49),
    _Th51 = xa_sb_put("rt_fe25519_ed_dbl_hw", ["rt_fe25519_ed_dbl_hw", nil, 3], _Th50),
    _Th52 = xa_sb_put("rt_fe25519_ed_add_hw", ["rt_fe25519_ed_add_hw", nil, 4], _Th51),
    _Th53 = xa_sb_put("rt_ecc_lookup_hw", ["rt_ecc_lookup_hw", nil, 5], _Th52),
    _Th54 = xa_sb_put("rt_p384_mont_mul_hw", ["rt_p384_mont_mul_hw", nil, 3], _Th53),
    _Th55 = xa_sb_put("rt_p384_mont_sq_hw", ["rt_p384_mont_sq_hw", nil, 3], _Th54),
    _Th56 = xa_sb_put("rt_p384_add_hw", ["rt_p384_add_hw", nil, 3], _Th55),
    _Th57 = xa_sb_put("rt_p384_sub_hw", ["rt_p384_sub_hw", nil, 3], _Th56),
    _Th58 = xa_sb_put("rt_p384_lookup_hw", ["rt_p384_lookup_hw", nil, 4], _Th57),
    _Th59 = xa_sb_put("rt_modexp_hw_probe", ["rt_modexp_hw_probe", nil, 1], _Th58),
    _Th60 = xa_sb_put("rt_mont_mul_hw", ["rt_mont_mul_hw", nil, 6], _Th59),
    _Th61 = xa_sb_put("rt_mont_sqr_hw", ["rt_mont_sqr_hw", nil, 6], _Th60),
    _Th62 = xa_sb_put("rt_mont_gather_hw", ["rt_mont_gather_hw", nil, 4], _Th61),
    _Th63 = xa_sb_put("rt_mont_rmodn_hw", ["rt_mont_rmodn_hw", nil, 4], _Th62),
    _Th64 = xa_sb_put("rt_ffi_bmi2_probe", ["rt_ffi_bmi2_probe", nil, 1], _Th63),
    _Th65 = xa_sb_put("rt_ffi_leb128_dec_bmi2", ["rt_ffi_leb128_dec_bmi2", nil, 5], _Th64),
    xa_sb_put("rt_ffi_leb128_enc_bmi2", ["rt_ffi_leb128_enc_bmi2", nil, 5], _Th65).

%% True when `target` (string or target descriptor) uses x86-64 SysV ABI (where hand-assembled AEAD/ECC/ModExp HW leaves are linked).
xa_air_rt_target_x64_sysv_p(Target) ->
    Ch = xa_air_rt_target_chain(Target),
    ((not al_null(xa_air_rt_in_list_p("x86-64", Ch))) andalso
        al_null(xa_air_rt_in_list_p("windows", Ch))).

%% True when `target` is a non-Apple, non-Windows AArch64 target whose backend substitutes the hand-written
%% AESE/PMULL AEAD leaves (`xa_comp_aead_a64.aln`) for the `a64-aead-hw` stubs.
xa_air_rt_target_a64_hw_aead_p(Target) ->
    Ch = xa_air_rt_target_chain(Target),
    ((not al_null(xa_air_rt_in_list_p("aarch64", Ch))) andalso
        al_null(xa_air_rt_in_list_p("windows", Ch)) andalso
        (not al_truthy(xa_air_rt_target_apple_p(Target)))).

%% True when `target` (string or target descriptor) uses x86-64 SysV ABI for BMI2 LEB128 HW leaves.
xa_air_rt_target_x64_sysv_bmi2_p(Target) ->
    Ch = xa_air_rt_target_chain(Target),
    ((not al_null(xa_air_rt_in_list_p("x86-64", Ch))) andalso
        al_null(xa_air_rt_in_list_p("windows", Ch))).

%% Assembles merged runtime forms for a specific target, layering Win32 PAL overrides and non-x64 HW stubs.
xa_air_rt_full_merged_forms_for(Target) ->
    case al_truthy(xa_air_rt_target_windows_p(Target)) of
        true -> DataList = [
            xa_air_rt_core_data(),
            xa_air_rt_w1n_data(),
            xa_air_rt_w1d_data(),
            xa_air_rt_w1s_data(),
            xa_air_rt_w1f_data(),
            xa_air_rt_w1u_data(),
            xa_air_rt_w2s_data(),
            xa_air_rt_w2p_data(),
            xa_air_rt_pal_data(),
            xa_air_rt_pal_win_data()
        ],
        RoutineLists = [
            xa_air_rt_core_routines(),
            xa_air_rt_w1n_routines(),
            xa_air_rt_w1d_routines(),
            xa_air_rt_w1d_aead_nonx64_stubs(),
            xa_air_rt_w1d_modexp_nonx64_stubs(),
            xa_air_rt_w1s_routines(),
            xa_air_rt_w1f_routines(),
            xa_air_rt_w1u_routines(),
            xa_air_rt_w2s_routines(),
            xa_air_rt_w2p_routines(),
            xa_air_rt_pal_routines(),
            xa_air_rt_pal_ffi_bmi2_nonx64_stubs(),
            xa_air_rt_pal_win_routines()
        ],
        Dlist = xa_air_rt_flatten_data(DataList, nil),
        Routines = xa_air_rt_merge_routine_groups(RoutineLists, nil),
        xa_append_fast(Dlist, Routines);
        false -> F0 = xa_air_rt_full_merged_forms(),
        F1 = case al_truthy(xa_air_rt_target_x64_sysv_p(Target)) of
            true -> F0;
            false -> case al_truthy(xa_air_rt_target_a64_hw_aead_p(Target)) of
                true -> xa_append_fast(
                    xa_append_fast(F0, xa_air_rt_w1d_aead_a64_stubs()),
                    xa_air_rt_w1d_modexp_nonx64_stubs()
                );
                false -> xa_append_fast(
                    xa_append_fast(F0, xa_air_rt_w1d_aead_nonx64_stubs()),
                    xa_air_rt_w1d_modexp_nonx64_stubs()
                )
            end
        end,
        case al_truthy(xa_air_rt_target_x64_sysv_bmi2_p(Target)) of
            true -> F1;
            false -> xa_append_fast(F1, xa_air_rt_pal_ffi_bmi2_nonx64_stubs())
        end
    end.

%% Lowers the complete merged portable runtime (xa_rt_full) with effect inference for the requested target.
xa_air_rt_full_mod(Target) ->
    xa_air_rt_lower_mod("xa_rt_full", xa_air_rt_full_merged_forms_for(Target), Target).

%% Lowers the full runtime without effect fixup and pairs it with its complete function-label map.
xa_air_rt_full_mod_and_lbl_map(Target) ->
    RtMod = xa_air_rt_lower_mod_opts("xa_rt_full", xa_air_rt_full_merged_forms_for(Target), Target, nil),
    LblMap = xa_air_rt_add_tramp_lbls(xa_air_rt_build_fn_lbl_loop(xa_air_mod_funcs(RtMod), #{})),
    al_cons(RtMod, LblMap).

%% Builds the function-label map directly from raw routine headers without paying full lowering cost.
xa_air_rt_hdr_lbl_loop(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (xa_air_rt_kw_str(al_car(F)) =:= "routine")) of
                true ->
                    Hdr = xa_air_rt_parse_routine_hdr(F),
                    Nm = al_nth(0, Hdr),
                    Params = al_nth(1, Hdr),
                    Attrs = al_nth(3, Hdr),
                    Arity = case al_truthy(xa_air_rt_variadic_rt_p(Nm)) of
                        true -> -1;
                        false -> xa_list_len(Params)
                    end,
                    _Th1 = Acc,
                    _Th2 = xa_sb_put(Nm, [Nm, nil, Arity], _Th1),
                    _Th3 = xa_air_rt_reg_entry_aliases(Attrs, Arity, _Th2),
                    xa_air_rt_hdr_lbl_loop(al_cdr(Forms), _Th3);
                false -> xa_air_rt_hdr_lbl_loop(al_cdr(Forms), Acc)
            end
    end.

%% Returns the complete runtime + trampoline function-label map parsed directly from merged routine headers.
xa_air_rt_full_fn_lbl_map() ->
    xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(xa_air_rt_full_merged_forms(), #{})).

%% Populates the builtin-closure table mapping rt_clo_* labels to (target-fn-label arity) descriptors.
xa_air_rt_bclo_add_specs(Specs, M) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> M;
        false ->
            Sp = al_car(Specs),
            Sfx = al_nth(0, Sp),
            Arity = al_nth(1, Sp),
            Flbl = case al_null(al_cdr(al_cdr(Sp))) of
                true -> ("rt_b_" ++ Sfx);
                false -> al_nth(2, Sp)
            end,
            Clbl = ("rt_clo_" ++ Sfx),
            xa_air_rt_bclo_add_specs(al_cdr(Specs), xa_sb_put(Clbl, [Flbl, Arity], M))
    end.

%% First half of the builtin-closure descriptor map (core, collections, strings, packed vectors, concurrency).
% local
xa_air_rt_bclo_table_a() ->
    M0 = xa_air_rt_bclo_add_specs(
        [
            ["cons", 2],
            ["car", 1],
            ["cdr", 1],
            ["cadr", 1],
            ["cddr", 1],
            ["caar", 1],
            ["cdar", 1],
            ["list", -1],
            ["null", 1],
            ["not", 1],
            ["pairp", 1],
            ["symbolp", 1],
            ["stringp", 1],
            ["numberp", 1],
            ["functionp", 1],
            ["eq", 2],
            ["equal", 2],
            ["append", -1],
            ["reverse", 1],
            ["length", 1],
            ["nth", 2],
            ["elt", 2],
            ["assoc", 2],
            ["member", 2],
            ["add", -1],
            ["sub", -1],
            ["mul", -1],
            ["div", 2, "rt_div2"],
            ["mod", 2, "rt_mod2"],
            ["lt", 2],
            ["gt", 2],
            ["le", 2],
            ["ge", 2],
            ["num_eq", 2],
            ["string_length", 1],
            ["string_ref", 2],
            ["substring", 3],
            ["string_append", -1],
            ["string_downcase", 1],
            ["char_code", 1],
            ["string_to_symbol", 1],
            ["symbol_to_string", 1],
            ["string_to_number", 1],
            ["number_to_string", 1],
            ["funcall", -1],
            ["apply", -1],
            ["read_file", 1],
            ["write_file", 2],
            ["write_stdout", 1],
            ["read_line", 0],
            ["cli_args", 0],
            ["format_sexp", 1],
            ["format_program", 1],
            ["parse_lisp", 1],
            ["print", -1],
            ["print_err", -1],
            ["xa_try", 1],
            ["error", -1],
            ["vec", -1],
            ["vec_ref", 2],
            ["vec_set", 3],
            ["vec_len", 1],
            ["vecp", 1],
            ["make_map", 0],
            ["map", -1, "rt_b_map_new"],
            ["map_get", 2],
            ["map_put", 3],
            ["map_has", 2],
            ["map_del", 2],
            ["map_len", 1],
            ["map_keys", 1],
            ["mapp", 1],
            ["bytes_byte", 1],
            ["bytes_u32", 1],
            ["bytes_u64", 1],
            ["bytes_concat", 1],
            ["bytes_patch_u32", 3],
            ["bytes_write_file", 3],
            ["spawn", 2],
            ["self", 0],
            ["pidp", 1],
            ["send", 2],
            ["recv", 0],
            ["recv_timeout", 1],
            ["recv_mbox_raw", 1],
            ["recv_deadline", 1],
            ["recv_stash_put", 1],
            ["recv_stash_take", 0],
            ["monitor", 1],
            ["node_listen", 2],
            ["node_connect", 3],
            ["make_pid", 2],
            ["char_code_at", 2],
            ["string_eq_at", 3],
            ["string_find", 3],
            ["string_join", 2],
            ["xa_jit_call", 3],
            ["xa_jit_sandbox", -1],
            ["fx_add", 2],
            ["fx_sub", -1, "rt_b_fx_sub_v"],
            ["fx_mul", 2],
            ["fx_div", 2],
            ["fx_mod", 2],
            ["fx_lt", 2],
            ["fx_gt", 2],
            ["fx_le", 2],
            ["fx_ge", 2],
            ["fx_eq", 2],
            ["fxand", 2],
            ["fxor", 2],
            ["fxxor", 2],
            ["fxshl", 2],
            ["fxshr", 2],
            ["sys_argv", 0],
            ["sys_stat", 1],
            ["sys_lstat", 1],
            ["sys_readlink", 1],
            ["sys_getcwd", 0],
            ["append_file", 2],
            ["sys_mkdir", 1],
            ["sys_rename", 2],
            ["sys_unlink", 1],
            ["sys_time_ns", 0],
            ["sys_wall_seconds", 0],
            ["sys_readdir", 1],
            ["sys_exec", 2],
            ["proc_spawn", 1],
            ["proc_write", 2],
            ["proc_read_line", 1],
            ["proc_wait", 1],
            ["bytes_u32_at", 2],
            ["bytes_u64_at", 2],
            ["mmap_file", 1],
            ["f64_vec_axpy", 3],
            ["xa_jit_sandbox_stats", -1],
            ["unix_listen", 1],
            ["unix_accept", 1],
            ["unix_connect", 1],
            ["unix_read_line_bounded", 3],
            ["unix_read_line", 1],
            ["unix_write_bounded", 3],
            ["unix_write", 2],
            ["unix_close", 1],
            ["write_elf_raw", 2],
            ["shm_ring_attach", 1],
            ["shm_ring_call", 3],
            ["shm_ring_close", 1]
        ],
        #{}
    ),
    xa_air_rt_bclo_add_specs(
        [
            ["bytes_skip_ws", 2],
            ["bytes_scan_atom", 2],
            ["bytes_find_byte", 3],
            ["bytes_find_non_ascii", 2],
            ["bytes_find_html_special", 2],
            ["bytes_find_byte_in", 4],
            ["bytes_find_json_special", 3],
            ["bytes_skip_json_ws", 3],
            ["strbuf_new", 1],
            ["strbufp", 1],
            ["strbuf_len", 1],
            ["strbuf_to_str", 1],
            ["strbuf_clear", 1],
            ["strbuf_push_byte", 2],
            ["strbuf_push_str", 2],
            ["strbuf_push_i64", 2],
            ["strbuf_push_slice", 4],
            ["strbuf_push_backref", 3],
            ["bytes_i64_at", 2],
            ["slice", 3],
            ["slicep", 1],
            ["slice_len", 1],
            ["slice_ref", 2],
            ["slice_to_string", 1],
            ["slice_to_symbol", 1],
            ["slice_eq", 2],
            ["map_from_pairs", 1],
            ["map_merge", 2],
            ["map_fold", 3],
            ["f64_vec_from_list", 1],
            ["f64_vec_len", 1],
            ["f64_vec_ref", 2],
            ["f64_vec_dot", 2],
            ["f64", 1],
            ["f64_to_int", 1],
            ["f64_to_str", 1],
            ["f64p", 1],
            ["f64_add", 2],
            ["f64_sub", 2],
            ["f64_mul", 2],
            ["f64_div", 2],
            ["f64_sqrt", 1],
            ["f64_floor", 1],
            ["f64_ceil", 1],
            ["f64_trunc", 1],
            ["f64_lt", 2],
            ["f64_gt", 2],
            ["f64_eq", 2],
            ["pmap", 2],
            ["len", 1],
            ["at", 2],
            ["put", 3],
            ["str", 1],
            ["sym", 1],
            ["int", 1],
            ["i64_vecp", 1],
            ["i64_vec_len", 1],
            ["i64_vec_make", 2],
            ["i64_vec_from_list", 1],
            ["i64_vec_ref", 2],
            ["i64_vec_set", 3],
            ["i64_vec_sum", 1],
            ["f64_vec_add", 2],
            ["f64_vec_mul", 2],
            ["f64_vec_scale", 2],
            ["f64_vec_sum", 1],
            ["f64_vec_set", 3],
            ["f32_vec_make", 2],
            ["f32_vec_from_list", 1],
            ["f32_vecp", 1],
            ["f64_vecp", 1],
            ["f32_vec_len", 1],
            ["f32_vec_ref", 2],
            ["f32_vec_set", 3],
            ["f32_vec_dot", 2],
            ["f32_vec_add", 2],
            ["f32_vec_scale", 2],
            ["f32_vec_sum", 1],
            ["i32_vec_make", 2],
            ["i32_vec_from_list", 1],
            ["i32_vecp", 1],
            ["i32_vec_len", 1],
            ["i32_vec_ref", 2],
            ["i32_vec_set", 3],
            ["i32_vec_add", 2],
            ["i32_vec_dot", 2],
            ["i32_vec_sum", 1],
            ["i32_vec_argon2_fill_block", 7],
            ["i32_vec_vp8l_xform", 6],
            ["i32_vec_jpeg_idct8x8", 5],
            ["i64_vec_jpeg_fdct8x8", 7],
            ["u8_vec_make", 2],
            ["u8_vec_from_list", 1],
            ["u8_vecp", 1],
            ["u8_vec_len", 1],
            ["u8_vec_ref", 2],
            ["u8_vec_set", 3],
            ["u8_vec_find", 3],
            ["u8_vec_copy_str", 3],
            ["u8_vec_copy_str_2d", 5],
            ["u8_vec_blit_2d", 8],
            ["u8_vec_u16_at", 2],
            ["u8_vec_u32_at", 2],
            ["u8_vec_u56_at", 2],
            ["u8_vec_set_u16", 3],
            ["u8_vec_set_u32", 3],
            ["u8_vec_set_u56", 3],
            ["u8_vec_copy", 5],
            ["u8_vec_fill", 4],
            ["u8_vec_eq_range", 5],
            ["u8_vec_byte_op", 8],
            ["u8_vec_lut256", 6],
            ["u8_vec_swizzle4", 6],
            ["u8_vec_deinterleave", 7],
            ["u8_vec_interleave", 7],
            ["u8_vec_macc_u8", 8],
            ["u8_vec_resample_h", 8],
            ["u8_vec_resample_v16", 8],
            ["u8_vec_png_unfilter_row", 9],
            ["u8_vec_vp8_lpf", 6],
            ["u8_vec_sum", 1],
            ["pmap_vec", 2],
            ["pfold", 4],
            ["par_run", 1],
            ["future", 1],
            ["force", 1],
            ["futurep", 1],
            ["sha256", 1],
            ["hmac_sha256", 2],
            ["xa_jit_sandbox_isolated", -1]
        ],
        M0
    ).

%% Second half of the builtin-closure descriptor map (FFI, fd/uring, SIMD kernels, crypto, word and vecx builtins).
% local
xa_air_rt_bclo_table_b(M1) ->
    _Th1 = M1,
    _Th2 = xa_air_rt_bclo_add_specs(
        [
            ["ffi_ptr_add", 2, "rt_ffi_ptr_add"],
            ["ffi_read_bytes", 2, "rt_ffi_read_bytes"],
            ["ffi_write_bytes", 3, "rt_ffi_write_bytes"],
            ["ffi_read_str", 2, "rt_ffi_read_str"],
            ["ffi_read_cstr", 2, "rt_ffi_read_cstr"],
            ["ffi_read_i64", 2, "rt_ffi_read_i64"],
            ["ffi_read_i64_fx", 2, "rt_ffi_read_i64_fx"],
            ["ffi_write_i64", 3, "rt_ffi_write_i64"],
            ["ffi_read_i32", 2, "rt_ffi_read_i32"],
            ["ffi_read_u32", 2, "rt_ffi_read_u32"],
            ["ffi_write_i32", 3, "rt_ffi_write_i32"],
            ["ffi_read_f64", 2, "rt_ffi_read_f64"],
            ["ffi_read_f32", 2, "rt_ffi_read_f32"],
            ["ffi_write_f64", 3, "rt_ffi_write_f64"],
            ["ffi_write_f32", 3, "rt_ffi_write_f32"],
            ["ffi_read_u32_be", 2, "rt_ffi_read_u32_be"],
            ["ffi_write_u32_be", 3, "rt_ffi_write_u32_be"],
            ["ffi_read_u64_be", 2, "rt_ffi_read_u64_be"],
            ["ffi_write_u64_be", 3, "rt_ffi_write_u64_be"],
            ["ffi_read_u8", 2, "rt_ffi_read_u8"],
            ["ffi_write_u8", 3, "rt_ffi_write_u8"],
            ["ffi_memcpy", 3, "rt_ffi_memcpy"],
            ["ffi_memset", 3, "rt_ffi_memset"],
            ["ffi_find_json_special", 3, "rt_ffi_find_json_special"],
            ["ffi_skip_json_ws", 3, "rt_ffi_skip_json_ws"],
            ["ffi_span_eq", 3, "rt_ffi_span_eq"],
            ["ffi_copy_at", 5, "rt_ffi_copy_at"],
            ["ffi_scan_copy_json_str", 6, "rt_ffi_scan_copy_json_str"],
            ["ffi_parse_i64_to", 5, "rt_ffi_parse_i64_to"],
            ["ffi_parse_f64_to", 5, "rt_ffi_parse_f64_to"],
            ["ffi_memeq", 5, "rt_ffi_memeq"],
            ["ffi_read_leb128_to", 5, "rt_ffi_read_leb128_to"],
            ["ffi_read_zigzag_to", 5, "rt_ffi_read_zigzag_to"],
            ["ffi_read_zigzag_array", 5, "rt_ffi_read_zigzag_array"],
            ["ffi_write_leb128", 4, "rt_ffi_write_leb128"],
            ["ffi_write_zigzag", 4, "rt_ffi_write_zigzag"],
            ["ffi_write_zigzag_from", 5, "rt_ffi_write_zigzag_from"],
            ["ffi_write_zigzag_array", 5, "rt_ffi_write_zigzag_array"],
            ["ffi_write_i64_dec", 4, "rt_ffi_write_i64_dec"],
            ["ffi_read_f64_vec", 2, "rt_ffi_read_f64_vec"],
            ["ffi_read_f64_vec_into", 3, "rt_ffi_read_f64_vec_into"],
            ["ffi_write_f64_vec", 3, "rt_ffi_write_f64_vec"],
            ["ffi_read_i64_vec", 2, "rt_ffi_read_i64_vec"],
            ["ffi_write_i64_vec", 3, "rt_ffi_write_i64_vec"],
            ["ffi_f64_dot_ptr", 3, "rt_ffi_f64_dot_ptr"],
            ["ffi_f64_dot_norm_ptr", 3, "rt_ffi_f64_dot_norm_ptr"],
            ["ffi_alloc_buf", 1, "rt_ffi_alloc_buf"],
            ["ffi_free_buf", 2, "rt_ffi_free_buf"],
            ["ffi_state_get", 0, "rt_ffi_state_get"],
            ["ffi_state_set", 1, "rt_ffi_state_set"],
            ["ffi_handle_new", 1, "rt_ffi_handle_new"],
            ["ffi_handle_get", 1, "rt_ffi_handle_get"],
            ["ffi_handle_set", 2, "rt_ffi_handle_set"],
            ["ffi_handle_take", 1, "rt_ffi_handle_take"],
            ["ffi_handle_put", 2, "rt_ffi_handle_put"],
            ["ffi_handle_poison", 1, "rt_ffi_handle_poison"],
            ["ffi_handle_free", 1, "rt_ffi_handle_free"],
            ["ffi_handle_valid_p", 1, "rt_ffi_handle_valid_p"],
            ["ffi_ext_bytes_wrap", 1, "rt_ffi_ext_bytes_wrap"],
            ["ext_bytes_p", 1, "rt_ext_bytes_p"],
            ["ext_bytes_from_str", 1, "rt_ext_bytes_from_str"],
            ["ext_bytes_len", 1, "rt_ext_bytes_len"],
            ["mut_bytes_p", 1, "rt_mut_bytes_p"],
            ["mut_bytes_len", 1, "rt_mut_bytes_len"],
            ["mut_bytes_u8_at", 2, "rt_mut_bytes_u8_at"],
            ["mut_bytes_u16_at", 2, "rt_mut_bytes_u16_at"],
            ["mut_bytes_u32_at", 2, "rt_mut_bytes_u32_at"],
            ["mut_bytes_i64_at", 2, "rt_mut_bytes_i64_at"],
            ["mut_bytes_set_u8", 3, "rt_mut_bytes_set_u8"],
            ["mut_bytes_set_u16", 3, "rt_mut_bytes_set_u16"],
            ["mut_bytes_set_u32", 3, "rt_mut_bytes_set_u32"],
            ["mut_bytes_set_i64", 3, "rt_mut_bytes_set_i64"],
            ["mut_bytes_fill", 4, "rt_mut_bytes_fill"],
            ["mut_bytes_copy_from", 5, "rt_mut_bytes_copy_from"],
            ["mut_bytes_swizzle4", 6, "rt_mut_bytes_swizzle4"],
            ["mut_bytes_color_conv", 9, "rt_mut_bytes_color_conv"],
            ["mut_bytes_png_unfilter", 9, "rt_mut_bytes_png_unfilter"],
            ["mut_bytes_yuv420_to_rgba", 9, "rt_mut_bytes_yuv420_to_rgba"],
            ["ext_bytes_u8_at", 2, "rt_ext_bytes_u8_at"],
            ["ext_bytes_u16_at", 2, "rt_ext_bytes_u16_at"],
            ["ext_bytes_u32_at", 2, "rt_ext_bytes_u32_at"],
            ["ext_bytes_i64_at", 2, "rt_ext_bytes_i64_at"],
            ["ext_bytes_u64_at", 2, "rt_ext_bytes_u64_at"],
            ["ext_bytes_slice", 3, "rt_ext_bytes_slice"],
            ["ext_bytes_to_str", 3, "rt_ext_bytes_to_str"],
            ["ext_bytes_crc32c", 4, "rt_ext_bytes_crc32c"],
            ["ext_bytes_eq", 2, "rt_ext_bytes_eq"],
            ["ext_bytes_eq_str_at", 3, "rt_ext_bytes_eq_str_at"],
            ["ext_bytes_cmp_str_range", 4, "rt_ext_bytes_cmp_str_range"],
            ["ext_bytes_f32_dot_at", 4, "rt_ext_bytes_f32_dot_at"],
            ["ext_bytes_f32_l2_at", 4, "rt_ext_bytes_f32_l2_at"],
            ["ext_bytes_f32_certify_slab", 5, "rt_b_ext_bytes_f32_certify_slab"],
            ["ffi_secret_alloc", 1, "rt_ffi_secret_alloc"],
            ["ffi_zeroize", 2, "rt_ffi_zeroize"],
            ["sys_fd_read_ptr", 3],
            ["sys_fd_read_exact_ptr", 3],
            ["sys_fd_write_ptr", 3],
            ["sys_fd_read_bytes", 2],
            ["sys_fd_write_bytes", 4]
        ],
        _Th1
    ),
    _Th3 = xa_air_rt_bclo_add_specs(
        [
            ["fd_open", 3],
            ["fd_close", 1],
            ["fd_size", 1],
            ["fd_pread", 3],
            ["fd_pwrite", 3],
            ["fd_write_append", 2],
            ["fd_pread_u8", 3],
            ["fd_pwrite_u8", 5],
            ["fd_fdatasync", 1],
            ["fd_ftruncate", 2],
            ["fd_fallocate", 3],
            ["fd_fallocate_keep_size", 3],
            ["fd_pwrite_u8_slice", 5, "rt_b_fd_pwrite_u8"],
            ["crc32c_u8_vec", 4],
            ["crc32c_str", 4],
            ["crc32_ieee_u8_vec", 4],
            ["crc32_ieee_str", 4],
            ["adler32_update", 4],
            ["adler32_combine", 3],
            ["fd_fsync_dir", 1],
            ["fd_flock", 2],
            ["fd_mmap_ro", 3],
            ["fd_munmap", 1],
            ["fd_mmap_len", 1],
            ["fd_mmap_read_u8", 3],
            ["fd_mmap_read_i64", 2],
            ["fd_mmap_read_i64_vec", 3],
            ["fd_mmap_read_f64_vec", 3],
            ["fd_mmap_read_i32_vec", 3],
            ["fd_mmap_read_f32_vec", 3],
            ["bytes_crc32c", 3],
            ["bytes_to_i64_vec", 3],
            ["bytes_to_f64_vec", 3],
            ["bytes_to_i32_vec", 3],
            ["bytes_to_f32_vec", 3],
            ["bytes_from_tvec", 3],
            ["i32_vec_filter_range", 5],
            ["f64_vec_filter_sel", 5],
            ["i32_vec_hist", 4],
            ["f64_vec_scatter_add", 5],
            ["i64_vec_radix_part8", 4],
            ["i32_vec_pack_cond", 7],
            ["i64_vec_count_distinct_sel", 2],
            ["i64_vec_hash_sum", 4],
            ["f64_vec_mul_add1", 3],
            ["f64_vec_scatter_add2", 6],
            ["i32_vec_filter_sel", 4],
            ["f64_vec_dot_sel", 3],
            ["i32_vec_mask_range", 5],
            ["f64_vec_mask_filter", 6],
            ["f64_vec_mask_dot", 4],
            ["f32_vec_dot_batch", 8],
            ["f32_vec_dot_rows", 7],
            ["f32_vec_dot_at", 5],
            ["ext_bytes_f32_dot_batch", 9],
            ["ext_bytes_f32_beam_search", 4],
            ["f64_beam_reset", 4],
            ["f64_beam_merge", 7],
            ["f64_beam_pop", 2],
            ["f64_beam_sort", 3],
            ["f32_vec_rng_select", 10],
            ["f32_beam_step", 10],
            ["f32_beam_search", 10],
            ["u8_vec_hamming_rows", 6],
            ["u8_vec_adc_rows", 6],
            ["uring_probe", 0],
            ["uring_batch_pwrite_sync", 4],
            ["uring_batch_pread_u8", 3],
            ["uring_open", 1],
            ["uring_close", 1],
            ["uring_ring_pwrite_sync", 5],
            ["uring_ring_pread_u8", 4]
        ],
        _Th2
    ),
    _Th4 = xa_air_rt_bclo_add_specs(
        [
            ["bytes_u16_at", 2],
            ["bytes_u56_at", 2],
            ["bytes_u16be_at", 2],
            ["bytes_u32be_at", 2],
            ["fxmulhi", 2],
            ["strbuf_push_u16", 2],
            ["strbuf_push_u32", 2],
            ["strbuf_push_u56", 2],
            ["strbuf_push_u64", 2],
            ["bytes_f64_at", 2],
            ["bytes_f32_at", 2],
            ["bytes_f64be_at", 2],
            ["f64_vec_make", 2],
            ["vec_make", 2],
            ["bytes_ascii_upcase", 1],
            ["bytes_ascii_downcase", 1],
            ["bytes_xxh32", 4],
            ["bytes_xxh64", 4],
            ["bytes_xxh64_low", 4],
            ["bytes_aes128_ecb_block", 2],
            ["bytes_aes256_ecb_block", 2],
            ["bytes_aes128_ecb_decrypt_block", 2],
            ["bytes_aes256_ecb_decrypt_block", 2],
            ["bytes_aes128_cbc_mac", 3],
            ["bytes_aes128_ctr32be", 3],
            ["bytes_aes128_gcm_seal", 4],
            ["bytes_aes128_gcm_open", 4],
            ["bytes_aes256_gcm_seal", 4],
            ["bytes_aes256_gcm_open", 4],
            ["bytes_aes128_gcm_seal_iv", 4],
            ["bytes_aes128_gcm_open_iv", 4],
            ["bytes_aes256_gcm_seal_iv", 4],
            ["bytes_aes256_gcm_open_iv", 4],
            ["bytes_chacha20_poly1305_seal", 4],
            ["bytes_chacha20_poly1305_open", 4],
            ["secret_slot_from_ffi", 2],
            ["secret_slot_aead_seal_into", 7],
            ["secret_slot_aead_open_into", 7],
            ["bytes_sha256_midstate", 1],
            ["bytes_sha256_from_midstate", 5],
            ["bytes_sha256_slice", 4],
            ["bytes_sha512", 1],
            ["bytes_sha384", 1],
            ["bytes_sha1", 1],
            ["bytes_hmac_sha1", 2],
            ["bytes_hmac_sha256_init", 1],
            ["bytes_hmac_sha256_mac", 2],
            ["bytes_blake2b", 3],
            ["bytes_blake2b_param", 5],
            ["bytes_modexp_ct", 3],
            ["bytes_keccak_f1600", 1],
            ["bytes_keccak_absorb", 3],
            ["bytes_keccak_sponge", 4],
            ["i64_vec_ntt", 4],
            ["bytes_keccak_f1600_4x", 1],
            ["bytes_keccak_xof4x", 4],
            ["i64_vec_pqmul", 4],
            ["i64_vec_ecc", 4],
            ["strbuf_push_f64", 2],
            ["strbuf_push_f32", 2],
            ["f64_to_bits", 1],
            ["bits_to_f64", 1],
            ["i64_popcnt", 1],
            ["i64_ctz", 1],
            ["i64_clz", 1],
            ["f64_fma", 3],
            ["f32_fma", 3],
            ["f16_bits_to_f32", 1],
            ["f32_to_f16_bits", 1],
            ["vecx_append", 2],
            ["vecx_push", 2],
            ["vecx_sub", 3],
            ["vecx_take", 2],
            ["vecx_drop", 2],
            ["vecx_tail", 1]
        ],
        _Th3
    ),
    xa_air_rt_bclo_add_specs(xa_word_u64_bclo_specs(), _Th4).

%% Returns the complete map of first-class builtin closure descriptors (rt_clo_*) emitted on demand.
xa_air_rt_bclo_table() ->
    xa_air_rt_bclo_table_b(xa_air_rt_bclo_table_a()).

%% Proven result kind of the f32 gather-dot, f64 beam, beam-step and diversity-selection runtime builtins (copying
%% and in-place forms), else nil.
xa_air_rt_simd_fact(Rtn) ->
    case ((Rtn =:= "rt_b_f32_vec_dot_at") orelse
        (Rtn =:= "rt_ext_bytes_f32_dot_at") orelse
        (Rtn =:= "rt_ext_bytes_f32_l2_at")) of
        true -> ["kind", "f64"];
        false -> case ((Rtn =:= "rt_b_f32_vec_rng_select") orelse (Rtn =:= "rt_fbip_f32_vec_rng_select")) of
            true -> ["kind", "i32-vec"];
            false -> case ((Rtn =:= "rt_b_f32_vec_dot_batch") orelse
                (Rtn =:= "rt_fbip_f32_vec_dot_batch") orelse
                (Rtn =:= "rt_b_ext_bytes_f32_dot_batch") orelse
                (Rtn =:= "rt_fbip_ext_bytes_f32_dot_batch") orelse
                (Rtn =:= "rt_b_ext_bytes_f32_beam_search") orelse
                (Rtn =:= "rt_fbip_ext_bytes_f32_beam_search") orelse
                (Rtn =:= "rt_b_f32_vec_dot_rows") orelse
                (Rtn =:= "rt_fbip_f32_vec_dot_rows") orelse
                al_truthy(string_eq_at(Rtn, 0, "rt_b_f64_beam_")) orelse
                al_truthy(string_eq_at(Rtn, 0, "rt_fbip_f64_beam_")) orelse
                (Rtn =:= "rt_b_f32_beam_step") orelse
                (Rtn =:= "rt_fbip_f32_beam_step") orelse
                (Rtn =:= "rt_b_f32_beam_search") orelse
                (Rtn =:= "rt_fbip_f32_beam_search") orelse
                (Rtn =:= "rt_b_u8_vec_hamming_rows") orelse
                (Rtn =:= "rt_fbip_u8_vec_hamming_rows") orelse
                (Rtn =:= "rt_b_u8_vec_adc_rows") orelse
                (Rtn =:= "rt_fbip_u8_vec_adc_rows")) of
                true -> ["kind", "f64-vec"];
                false -> nil
            end
        end
    end.

%% Checks whether a string label is a fresh rt_clo_* entry in tbl (rejecting non-'r' prefixes before hashing).
xa_air_rt_new_bclo_p(Lbl, Tbl, Seen) ->
    case (al_len(Lbl) >= 7) of
        true ->
            case (al_at(Lbl, 0) =:= 114) of
                true ->
                    case al_truthy(string_eq_at(Lbl, 0, "rt_clo_")) of
                        true ->
                            case al_truthy(xa_sb_has_p(Lbl, Tbl)) of
                                true ->
                                    (not al_truthy(xa_sb_has_p(Lbl, Seen)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Records a referenced builtin closure label once if present in the builtin-closure table. Every table key
%% starts with "rt_clo_", so a non-allocating prefix test rejects all other strings before any hashing.
xa_air_rt_add_bclo(Lbl, Tbl, Seen, Acc) ->
    case (is_list(Lbl) andalso al_truthy(xa_air_rt_new_bclo_p(Lbl, Tbl, Seen))) of
        true -> [xa_sb_put(Lbl, true, Seen) | al_cons(Lbl, Acc)];
        false -> al_cons(Seen, Acc)
    end.

%% Resolves a __xa_b_* or builtin name from h.clo.new to its canonical rt_clo_* label.
xa_air_rt_resolve_clo_lbl(Cname) ->
    Subnm = case ((al_len(Cname) >= 7) andalso (al_sub(Cname, 0, 7) =:= "__xa_b_")) of
        true -> al_sub(Cname, 7, al_len(Cname));
        false -> Cname
    end,
    Bi = xa_builtin_info(Subnm),
    case (not (Bi =:= nil orelse Bi =:= [])) of
        true -> al_nth(2, Bi);
        false -> Cname
    end.

%% Pushes vector elements onto an iterative scan stack for S-expression builtin-closure discovery.
xa_air_rt_push_vec_elems(V, I, N, Stk) ->
    case (I >= N) of
        true -> Stk;
        false -> xa_air_rt_push_vec_elems(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Stk))
    end.

%% Fast-rejects the common AIR operand tag symbols so symbol-to-string is never called on them during scanning.
xa_air_rt_air_tag_sym_p(X) ->
    ((X =:= var) orelse
        (X =:= 'imm-i') orelse
        (X =:= 'imm-sym') orelse
        (X =:= 'imm-f') orelse
        (X =:= 'imm-b') orelse
        (X =:= type) orelse
        (X =:= blk)).

%% Walks a list spine and deferred work stack without allocating cons cells for list traversal or 2-element AIR
%% operands, preserving exact left-to-right pair order and right-to-left vector element order with compact code.
xa_air_rt_scan_list_bclos(Xs, Stk, Tbl, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> case (Stk =:= nil orelse Stk =:= []) of
            true -> al_cons(Seen, Acc);
            false -> xa_air_rt_scan_list_bclos(al_car(Stk), al_cdr(Stk), Tbl, Seen, Acc)
        end;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> Hd = al_car(Xs),
            Tl = al_cdr(Xs),
            case (is_list(Hd) andalso Hd =/= []) of
                true -> H1 = al_car(Hd),
                H2 = al_cdr(Hd),
                case ((is_list(H2) andalso H2 =/= []) andalso
                    al_null(al_cdr(H2)) andalso
                    is_atom(H1) andalso
                    al_truthy(xa_air_rt_air_tag_sym_p(H1))) of
                    true ->
                        V = al_car(H2),
                        case is_list(V) of
                            true -> case al_truthy(xa_air_rt_new_bclo_p(V, Tbl, Seen)) of
                                true -> xa_air_rt_scan_list_bclos(Tl, Stk, Tbl, xa_sb_put(V, true, Seen), al_cons(V, Acc));
                                false -> xa_air_rt_scan_list_bclos(Tl, Stk, Tbl, Seen, Acc)
                            end;
                            false -> case (is_number(V) orelse (V =:= nil orelse V =:= []) orelse is_float(V)) of
                                true -> xa_air_rt_scan_list_bclos(Tl, Stk, Tbl, Seen, Acc);
                                false -> xa_air_rt_scan_list_bclos(
                                    H2,
                                    case (Tl =:= nil orelse Tl =:= []) of
                                        true -> Stk;
                                        false -> al_cons(Tl, Stk)
                                    end,
                                    Tbl,
                                    Seen,
                                    Acc
                                )
                            end
                        end;
                    false ->
                        xa_air_rt_scan_list_bclos(
                            Hd,
                            case (Tl =:= nil orelse Tl =:= []) of
                                true -> Stk;
                                false -> al_cons(Tl, Stk)
                            end,
                            Tbl,
                            Seen,
                            Acc
                        )
                end;
                false -> case is_list(Hd) of
                    true -> case al_truthy(xa_air_rt_new_bclo_p(Hd, Tbl, Seen)) of
                        true -> xa_air_rt_scan_list_bclos(Tl, Stk, Tbl, xa_sb_put(Hd, true, Seen), al_cons(Hd, Acc));
                        false -> xa_air_rt_scan_list_bclos(Tl, Stk, Tbl, Seen, Acc)
                    end;
                    false -> case is_atom(Hd) of
                        true -> case al_truthy(xa_air_rt_air_tag_sym_p(Hd)) of
                            true -> xa_air_rt_scan_list_bclos(Tl, Stk, Tbl, Seen, Acc);
                            false ->
                                S = al_str(Hd),
                                case al_truthy(xa_air_rt_new_bclo_p(S, Tbl, Seen)) of
                                    true -> xa_air_rt_scan_list_bclos(Tl, Stk, Tbl, xa_sb_put(S, true, Seen), al_cons(S, Acc));
                                    false -> xa_air_rt_scan_list_bclos(Tl, Stk, Tbl, Seen, Acc)
                                end
                        end;
                        false -> case (is_tuple(Hd) andalso element(1, Hd) =:= al_vec) of
                            true -> xa_air_rt_scan_list_bclos(
                                xa_air_rt_push_vec_elems(Hd, 0, al_len(Hd), nil),
                                case (Tl =:= nil orelse Tl =:= []) of
                                    true -> Stk;
                                    false -> al_cons(Tl, Stk)
                                end,
                                Tbl,
                                Seen,
                                Acc
                            );
                            false -> xa_air_rt_scan_list_bclos(Tl, Stk, Tbl, Seen, Acc)
                        end
                    end
                end
            end;
            false -> case (is_list(Xs) orelse is_atom(Xs) orelse (is_tuple(Xs) andalso element(1, Xs) =:= al_vec)) of
                true -> xa_air_rt_scan_list_bclos([Xs], Stk, Tbl, Seen, Acc);
                false -> xa_air_rt_scan_list_bclos(nil, Stk, Tbl, Seen, Acc)
            end
        end
    end.

%% Iteratively walks AIR/compiler data structures to find all referenced rt_clo_* builtin closure labels.
xa_air_rt_scan_sexp_bclos(Stk, Tbl, Seen, Acc) ->
    xa_air_rt_scan_list_bclos(Stk, nil, Tbl, Seen, Acc).

%% Scans one block's instructions (including h.clo.new callees) for referenced builtin closure labels.
xa_air_rt_collect_insts_bclos(Insts, I, N, Tbl, Seen, Acc) ->
    case (I >= N) of
        true -> al_cons(Seen, Acc);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Args = xa_air_inst_args(Ins),
            case ((al_len(Op) =:= 9) andalso (Op =:= "h.clo.new")) of
                true ->
                    Lbl = xa_air_rt_resolve_clo_lbl(xa_air_v_callee_name(Args)),
                    Res1 = case (is_list(Lbl) andalso al_truthy(xa_air_rt_new_bclo_p(Lbl, Tbl, Seen))) of
                        true -> xa_air_rt_scan_list_bclos(Args, nil, Tbl, xa_sb_put(Lbl, true, Seen), al_cons(Lbl, Acc));
                        false -> xa_air_rt_scan_list_bclos(Args, nil, Tbl, Seen, Acc)
                    end,
                    xa_air_rt_collect_insts_bclos(Insts, al_wrap((I + 1)), N, Tbl, al_car(Res1), al_cdr(Res1));
                false ->
                    Res1_1 = xa_air_rt_scan_list_bclos(Args, nil, Tbl, Seen, Acc),
                    xa_air_rt_collect_insts_bclos(Insts, al_wrap((I + 1)), N, Tbl, al_car(Res1_1), al_cdr(Res1_1))
            end
    end.

%% Scans all basic blocks and terminators of a function for referenced builtin closure labels.
xa_air_rt_collect_blks_bclos(Blks, B, Nb, Tbl, Seen, Acc) ->
    case (B >= Nb) of
        true -> al_cons(Seen, Acc);
        false ->
            Blk = xa_air_v_blk_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            R0 = xa_air_rt_collect_insts_bclos(Insts, 0, xa_air_v_ninsts(Insts), Tbl, Seen, Acc),
            Tm = xa_air_blk_term(Blk),
            R1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> R0;
                false -> xa_air_rt_scan_sexp_bclos(xa_air_term_args(Tm), Tbl, al_car(R0), al_cdr(R0))
            end,
            xa_air_rt_collect_blks_bclos(Blks, al_wrap((B + 1)), Nb, Tbl, al_car(R1), al_cdr(R1))
    end.

%% Scans all functions in a lowered module for referenced builtin closure labels.
xa_air_rt_collect_fns_bclos(Fns, Tbl, Seen, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> al_cons(Seen, Acc);
        false ->
            Blks = xa_air_fn_blocks(al_car(Fns)),
            R = xa_air_rt_collect_blks_bclos(Blks, 0, xa_air_v_nblks(Blks), Tbl, Seen, Acc),
            xa_air_rt_collect_fns_bclos(al_cdr(Fns), Tbl, al_car(R), al_cdr(R))
    end.

%% Collects the deduplicated list of rt_clo_* builtin closures needed across lowered AIR and compiler data/quotes.
xa_air_rt_collect_bclo_refs(Lmod, Cmod) ->
    Tbl = xa_air_rt_bclo_table(),
    R0 = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> [#{}];
        false -> xa_air_rt_collect_fns_bclos(xa_air_mod_funcs(Lmod), Tbl, #{}, nil)
    end,
    R1 = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> R0;
        false -> xa_air_rt_scan_sexp_bclos(xa_air_mod_data(Lmod), Tbl, al_car(R0), al_cdr(R0))
    end,
    R2 = case (Cmod =:= nil orelse Cmod =:= []) of
        true -> R1;
        false -> xa_air_rt_scan_sexp_bclos(xa_cmod_xcmdata(Cmod), Tbl, al_car(R1), al_cdr(R1))
    end,
    R3 = case (Cmod =:= nil orelse Cmod =:= []) of
        true -> R2;
        false -> xa_air_rt_scan_sexp_bclos(xa_cmod_xcmquos(Cmod), Tbl, al_car(R2), al_cdr(R2))
    end,
    lists:reverse(al_cdr(R3)).

%% Maps an AIR trap kind string (type, bounds, div0, fuel, stack, etc.) to its runtime trap routine label.
xa_air_rt_trap_label(Kind) ->
    case (Kind =:= "type") of
        true -> "rt_err_type";
        false -> case (Kind =:= "pair") of
            true -> "rt_err_pair";
            false -> case (Kind =:= "int") of
                true -> "rt_err_not_num";
                false -> case (Kind =:= "i64") of
                    true -> "rt_err_i64_val";
                    false -> case (Kind =:= "bounds") of
                        true -> "rt_prim_oob";
                        false -> case (Kind =:= "div0") of
                            true -> "rt_div_zero";
                            false -> case (Kind =:= "arity") of
                                true -> "rt_err_arity";
                                false -> case (Kind =:= "overflow") of
                                    true -> "rt_err_i64raw_ovf";
                                    false -> case (Kind =:= "cap") of
                                        true -> "rt_sb_cap_err";
                                        false -> case (Kind =:= "stack") of
                                            true -> "rt_sb_stack_err";
                                            false -> case (Kind =:= "fuel") of
                                                true -> "rt_sandbox_fuel_err";
                                                false -> case (Kind =:= "oom") of
                                                    true -> "rt_gc_oom";
                                                    false -> "rt_err_type"
                                                end
                                            end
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

%% Adds both the underlying builtin function and rt_clo_* label referenced by an h.clo.new callee.
xa_air_rt_shake_add_clo_ref(Cname, Acc) ->
    Subnm = case ((al_len(Cname) >= 7) andalso (al_sub(Cname, 0, 7) =:= "__xa_b_")) of
        true -> al_sub(Cname, 7, al_len(Cname));
        false -> Cname
    end,
    Bi = xa_builtin_info(Subnm),
    case (Bi =:= nil orelse Bi =:= []) of
        true -> al_cons(Cname, Acc);
        false -> [al_nth(1, Bi) | al_cons(al_nth(2, Bi), Acc)]
    end.

%% Select the exact software fallback by opcode, floating-point lane type and lane count.
%% Scalar operations use one lane; integer vectors and preconditioned 32-byte FMA need no helper.
xa_air_fpx_soft_helper(Op, Lane, Lanes) ->
    case (Op =:= "l.f16.widen") of
        true -> "rt_f16_to_f32";
        false -> case (Op =:= "l.f16.narrow") of
            true -> "rt_f32_to_f16";
            false -> case (Op =:= "l.ffloor") of
                true -> "rt_soft_f64_floor";
                false -> case (Op =:= "l.fceil") of
                    true -> "rt_soft_f64_ceil";
                    false -> case (Op =:= "l.ftrunc") of
                        true -> "rt_soft_f64_trunc";
                        false -> case (Op =:= "v.f16.widen") of
                            true -> "rt_f16_widen_v";
                            false -> case (Op =:= "v.f16.narrow") of
                                true -> "rt_f16_narrow_v";
                                false -> case (Op =:= "l.fma") of
                                    true -> case (Lane =:= "f32") of
                                        true -> "rt_fma_soft_f32";
                                        false -> "rt_fma_soft_f64"
                                    end;
                                    false -> case (Op =:= "l.fmsub") of
                                        true -> case (Lane =:= "f32") of
                                            true -> "rt_fmsub_soft_f32";
                                            false -> "rt_fmsub_soft_f64"
                                        end;
                                        false -> case (Op =:= "v.fma") of
                                            true -> case (Lane =:= "f32") of
                                                true -> case (Lanes =:= 4) of
                                                    true -> "rt_fma_soft_v4f32";
                                                    false -> case (Lanes =:= 8) of
                                                        true -> nil;
                                                        false -> "rt_fma_soft_f32"
                                                    end
                                                end;
                                                false -> case (Lane =:= "f64") of
                                                    true -> case (Lanes =:= 2) of
                                                        true -> "rt_fma_soft_v2f64";
                                                        false -> case (Lanes =:= 4) of
                                                            true -> nil;
                                                            false -> "rt_fma_soft_f64"
                                                        end
                                                    end;
                                                    false -> nil
                                                end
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
    end.

%% Extracts extra subtype roots from inline `l.alloc`/`l.alloc.fill` header subtags so closed-world shaking
%% never misses heap-allocated floats, raw structs, slices, maps, or typed vectors created without a runtime call.
% local
xa_air_rt_shake_alloc_refs(Args, Acc) ->
    H = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
        true -> al_nth(1, Args);
        false -> nil
    end,
    case ((is_list(H) andalso H =/= []) andalso
        (xa_air_v_op_tag(H) =:= 'imm-i') andalso
        is_number(xa_air_v_op_arg1(H))) of
        true ->
            Sub = (xa_air_v_op_arg1(H) band 248),
            case Sub of
                216 -> al_cons("rt_f64_box", Acc);
                120 -> ["rt_f64_box" | al_cons("rt_w1d_raws_at", Acc)];
                152 -> al_cons("rt_w1d_raws_at", Acc);
                56 -> al_cons("rt_b_f64_vec_len", Acc);
                88 -> al_cons("rt_b_f32_vec_len", Acc);
                136 -> al_cons("rt_b_i64_vec_len", Acc);
                184 -> al_cons("rt_b_i32_vec_len", Acc);
                248 -> al_cons("rt_b_u8_vec_len", Acc);
                200 -> al_cons("rt_b_slice_ref", Acc);
                168 -> al_cons("rt_w1d_hnode_eq", Acc);
                _ -> Acc
            end;
        false -> ["rt_f64_box" | ["rt_w1d_raws_at" | ["rt_b_f64_vec_len" | ["rt_b_f32_vec_len" | ["rt_b_i64_vec_len" | ["rt_b_i32_vec_len" | ["rt_b_u8_vec_len" | ["rt_b_slice_ref" | al_cons("rt_w1d_hnode_eq", Acc)]]]]]]]]
    end.

%% Extracts all direct and implicit runtime routine dependencies from one lowered AIR instruction for tree shaking.
xa_air_rt_shake_fn_refs_inst(Ins, Acc) ->
    Op0 = xa_air_inst_op(Ins),
    Op = case is_list(Op0) of
        true -> Op0;
        false -> al_str(Op0)
    end,
    Args = xa_air_inst_args(Ins),
    case ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")) of
        true -> al_cons(xa_air_v_callee_name(Args), Acc);
        false -> case (Op =:= "l.sym.addr") of
            true -> al_cons(begin
    A0 = xa_air_v_op_arg1(al_nth(0, Args)),
    case is_list(A0) of
        true -> A0;
        false -> al_str(A0)
    end
end, Acc);
            false -> case (Op =:= "h.clo.new") of
                true -> Acc1 = case (xa_list_len(Args) > 1) of
                    true -> ["rt_alloc_clo" | al_cons("rt_rem_slot", Acc)];
                    false -> Acc
                end,
                xa_air_rt_shake_add_clo_ref(xa_air_v_callee_name(Args), Acc1);
                false -> case ((Op =:= "h.const") orelse (Op =:= "l.const")) of
                    true -> case (is_list(Args) andalso Args =/= []) of
                        true ->
                            Tg = xa_air_v_op_tag(al_car(Args)),
                            V = xa_air_v_op_arg1(al_car(Args)),
                            case (Tg =:= 'imm-sym') of
                                true -> S = case is_list(V) of
                                    true -> V;
                                    false -> al_str(V)
                                end,
                                case ((S =:= "t") orelse (S =:= "nil") orelse al_truthy(string_eq_at(S, 0, "rt_"))) of
                                    true -> al_cons(S, Acc);
                                    false -> ["rt_intern_buf" | al_cons(S, Acc)]
                                end;
                                false -> case (Tg =:= 'imm-f') of
                                    true -> al_cons("rt_f64_box", Acc);
                                    false -> case ((Tg =:= 'imm-i') andalso
                                        is_number(V) andalso
                                        (not is_float(V)) andalso
                                        (not al_truthy(xa_air_rt_fixnum_fits_p(V))) andalso
                                        ((Op =:= "h.const") orelse
                                            al_truthy(begin
                                                Ds = xa_air_inst_dsts(Ins),
                                                ((is_list(Ds) andalso Ds =/= []) andalso (al_nth(1, al_car(Ds)) =:= "val"))
                                            end))) of
                                        true -> al_cons("rt_cstr_to_num", Acc);
                                        false -> case (Tg =:= 'imm-data') of
                                            true -> Ds_1 = case is_list(V) of
                                                true -> V;
                                                false -> al_str(V)
                                            end,
                                            case ((al_len(Ds_1) >= 3) andalso (al_sub(Ds_1, 0, 3) =:= "bi_")) of
                                                true -> al_cons("rt_cstr_to_num", Acc);
                                                false -> case ((al_len(Ds_1) >= 4) andalso (al_sub(Ds_1, 0, 4) =:= "sym_")) of
                                                    true -> al_cons("rt_intern_buf", Acc);
                                                    false -> case (((al_len(Ds_1) >= 4) andalso (al_sub(Ds_1, 0, 4) =:= "f64_")) orelse
                                                        ((al_len(Ds_1) >= 5) andalso (al_sub(Ds_1, 0, 5) =:= "xf64_"))) of
                                                        true -> al_cons("rt_f64_box", Acc);
                                                        false -> Acc
                                                    end
                                                end
                                            end;
                                            false -> Acc
                                        end
                                    end
                                end
                            end;
                        false -> Acc
                    end;
                    false -> case (Op =:= "h.arena.enter") of
                        true -> al_cons("rt_arena_enter", Acc);
                        false -> case (Op =:= "h.arena.exit") of
                            true -> ["rt_arena_exit" | al_cons("rt_arena_exit_mv", Acc)];
                            false -> case (Op =:= "h.catch.enter") of
                                true -> ["rt_catch_barrier" | al_cons("rt_err_catch_depth", Acc)];
                                false -> case ((Op =:= "call.clo") orelse (Op =:= "h.mv.call")) of
                                    true -> al_cons("rt_call_clo", Acc);
                                    false -> case ((Op =:= "l.alloc") orelse (Op =:= "l.alloc.fill")) of
                                        true -> xa_air_rt_shake_alloc_refs(Args, ["rt_alloc" | ["rt_alloc_slow" | al_cons("rt_rem_slot", Acc)]]);
                                        false -> case (Op =:= "l.store.wb") of
                                            true -> al_cons("rt_rem_slot", Acc);
                                            false -> case ((Op =:= "l.sdiv") orelse (Op =:= "l.udiv") orelse (Op =:= "l.srem") orelse (Op =:= "l.urem")) of
                                                true -> al_cons("rt_div_zero", Acc);
                                                false -> case ((Op =:= "l.fma") orelse
                                                    (Op =:= "l.fmsub") orelse
                                                    (Op =:= "v.fma") orelse
                                                    (Op =:= "l.f16.widen") orelse
                                                    (Op =:= "l.f16.narrow") orelse
                                                    (Op =:= "v.f16.widen") orelse
                                                    (Op =:= "v.f16.narrow") orelse
                                                    (Op =:= "l.ffloor") orelse
                                                    (Op =:= "l.fceil") orelse
                                                    (Op =:= "l.ftrunc")) of
                                                    true -> Ty = al_nth(1, al_car(xa_air_inst_dsts(Ins))),
                                                    Lane = case (is_list(Ty) andalso Ty =/= []) of
                                                        true -> al_str(al_nth(1, Ty));
                                                        false -> Ty
                                                    end,
                                                    Lanes = case (is_list(Ty) andalso Ty =/= []) of
                                                        true -> al_nth(2, Ty);
                                                        false -> 1
                                                    end,
                                                    Rt = xa_air_fpx_soft_helper(Op, Lane, Lanes),
                                                    case (Op =:= "v.f16.widen") of
                                                        true -> [Rt | al_cons("rt_f16_to_f32", Acc)];
                                                        false -> case (Op =:= "v.f16.narrow") of
                                                            true -> [Rt | al_cons("rt_f32_to_f16", Acc)];
                                                            false -> case al_truthy(Rt) of
                                                                true -> al_cons(Rt, Acc);
                                                                false -> Acc
                                                            end
                                                        end
                                                    end;
                                                    false -> Acc
                                                end
                                            end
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

%% Extracts direct and implicit runtime routine dependencies from a block terminator (tailcalls, catch-ret, traps).
xa_air_rt_shake_fn_refs_term(Tm, Acc) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> Acc;
        false ->
            Op0 = xa_air_term_op(Tm),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Args = xa_air_term_args(Tm),
            case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u") orelse (Op =:= "tailcall.rt")) of
                true -> A1 = al_cons(xa_air_v_callee_name(Args), Acc),
                case al_null(xa_air_v_get_attr(xa_air_term_attrs(Tm), "ret-guard")) of
                    true -> A1;
                    false -> ["rt_tail_guard" | al_cons("rt_err_i64_val", A1)]
                end;
                false -> case (Op =:= "tailcall.clo") of
                    true -> A1_1 = al_cons("rt_call_clo", Acc),
                    case al_null(xa_air_v_get_attr(xa_air_term_attrs(Tm), "ret-guard")) of
                        true -> A1_1;
                        false -> ["rt_tail_guard" | al_cons("rt_err_i64_val", A1_1)]
                    end;
                    false -> case (Op =:= "h.catch-ret") of
                        true -> ["rt_arena_unwind_to" | al_cons("rt_unwind_return", Acc)];
                        false -> case (Op =:= "trap") of
                            true -> case (is_list(Args) andalso Args =/= []) of
                                true ->
                                    K0 = xa_air_v_op_arg1(al_car(Args)),
                                    Kind = case is_list(K0) of
                                        true -> K0;
                                        false -> al_str(K0)
                                    end,
                                    al_cons(case (Kind =:= "user") of
    true -> "rt_b_error";
    false -> xa_air_rt_trap_label(Kind)
end, Acc);
                                false -> Acc
                            end;
                            false -> case (Op =:= "unreachable") of
                                true -> al_cons("rt_err_type", Acc);
                                false -> Acc
                            end
                        end
                    end
                end
            end
    end.

%% Collects runtime routine references across all instructions in a basic block.
xa_air_rt_shake_scan_insts(Insts, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_rt_shake_scan_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                xa_air_rt_shake_fn_refs_inst(xa_air_v_inst_at(Insts, I), Acc)
            )
    end.

%% Collects runtime routine references across all blocks and terminators of an AIR function.
xa_air_rt_shake_scan_blks(Blks, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            _Th1 = Acc,
            _Th2 = xa_air_rt_shake_scan_insts(Insts, 0, xa_air_v_ninsts(Insts), _Th1),
            _Th3 = xa_air_rt_shake_fn_refs_term(xa_air_blk_term(Blk), _Th2),
            xa_air_rt_shake_scan_blks(Blks, al_wrap((I + 1)), N, _Th3)
    end.

%% Scans every function in a user AIR module to seed the runtime tree-shaker root set.
xa_air_rt_shake_scan_mod_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Blks = xa_air_fn_blocks(al_car(Fns)),
            xa_air_rt_shake_scan_mod_fns(
                al_cdr(Fns),
                xa_air_rt_shake_scan_blks(Blks, 0, xa_air_v_nblks(Blks), Acc)
            )
    end.

%% True when integer `n` fits in a 61-bit tagged fixnum without needing a `xbig_*` / `rt_cstr_to_num` slot.
% local
xa_air_rt_fixnum_fits_p(N) ->
    (is_number(N) andalso
        (not is_float(N)) andalso
        (N >= -1152921504606846976) andalso
        (N =< 1152921504606846975)).

%% True when float literal string `s` lowers to static IEEE-754 bits (hex or special inf/nan) rather than `rt_b_f64`.
% local
xa_air_rt_f64_static_str_p(S) ->
    case xa_air_hex_imm_p(S) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Low = string:lowercase(S),
                ((Low =:= "inf") orelse (Low =:= "+inf") orelse (Low =:= "-inf") orelse (Low =:= "nan"))
            end
    end.

%% Push elements of vector `v` onto quote-root worklist `stk` at init-frame slot `slot`.
% local
xa_air_rt_qval_push_vec(V, I, Slot, Stk) ->
    case (I < 0) of
        true -> Stk;
        false -> xa_air_rt_qval_push_vec(V, al_wrap((I - 1)), Slot, al_cons(al_cons(Slot, al_at(V, I)), Stk))
    end.

%% Push every element of proper list `xs` onto quote-root worklist `stk` at `slot`.
% local
xa_air_rt_qval_push_elems(Xs, Slot, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xa_air_rt_qval_push_elems(al_cdr(Xs), Slot, al_cons(al_cons(Slot, al_car(Xs)), Stk))
    end.

%% Push every car and non-nil tail of proper or improper list `xs` onto quote-root worklist `stk` at `slot`,
%% preserving dotted `__xa_vec_lit` / `__xa_map_lit` tails as single values (matching `xa-be-a64-q-list-split`).
% local
xa_air_rt_qval_push_list(Xs, Slot, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            is_atom(al_car(Xs)) andalso
            al_truthy(begin
                Hd = al_str(al_car(Xs)),
                ((Hd =:= "__xa_vec_lit") orelse (Hd =:= "__xa_map_lit"))
            end)) of
            true -> al_cons(al_cons(Slot, Xs), Stk);
            false -> case (is_list(Xs) andalso Xs =/= []) of
                true -> xa_air_rt_qval_push_list(al_cdr(Xs), Slot, al_cons(al_cons(Slot, al_car(Xs)), Stk));
                false -> al_cons(al_cons(Slot, Xs), Stk)
            end
        end
    end.

%% Push every key and value of compile-time map `m` onto quote-root worklist `stk` at `slot`.
% local
xa_air_rt_qval_push_map(Ks, M, Slot, Stk) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Stk;
        false ->
            K = al_car(Ks),
            xa_air_rt_qval_push_map(
                al_cdr(Ks),
                M,
                Slot,
                [al_cons(Slot, K) | al_cons(al_cons(Slot, maps:get(K, M, nil)), Stk)]
            )
    end.

%% Walk quote-root worklist `stk` of `(slot . datum)` pairs, accumulating a 5-bit requirement bitmask:
%% 1=f64 (`rt_b_f64`), 2=bigint (`rt_cstr_to_num`), 4=map (`rt_b_map_from_pairs`),
%% 8=wide-vec (`rt_w2p_alloc_vec_nil`), 16=cons (`rt_b_cons`).
% local
xa_air_rt_scan_qval_loop(Stk, Flags) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Flags;
        false ->
            It = al_car(Stk),
            Rem = al_cdr(Stk),
            Slot = al_car(It),
            X = al_cdr(It),
            case (X =:= nil orelse X =:= []) of
                true -> xa_air_rt_scan_qval_loop(Rem, Flags);
                false -> case is_float(X) of
                    true -> xa_air_rt_scan_qval_loop(Rem, (Flags bor 1));
                    false -> case is_number(X) of
                        true -> xa_air_rt_scan_qval_loop(
                            Rem,
                            case al_truthy(xa_air_rt_fixnum_fits_p(X)) of
                                true -> Flags;
                                false -> (Flags bor 2)
                            end
                        );
                        false -> case is_list(X) of
                            true -> xa_air_rt_scan_qval_loop(Rem, Flags);
                            false -> case is_atom(X) of
                                true -> xa_air_rt_scan_qval_loop(
                                    Rem,
                                    case (string:lowercase(al_str(X)) =:= "t") of
                                        true -> Flags;
                                        false -> (Flags bor 128)
                                    end
                                );
                                false -> case is_map(X) of
                                    true -> xa_air_rt_scan_qval_loop(xa_air_rt_qval_push_map(maps:keys(X), X, Slot, Rem), (Flags bor 4));
                                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                                        true -> N = al_len(X),
                                        Staged = case (N =:= 0) of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                xa_init_qvec_staged_p(Slot, N)
                                        end,
                                        Slot1 = case (N =:= 0) of
                                            true -> Slot;
                                            false -> case al_truthy(Staged) of
                                                true -> al_wrap((Slot + N));
                                                false -> al_wrap((Slot + 1))
                                            end
                                        end,
                                        F1 = (Flags bor case al_truthy(Staged) of
    true -> 64;
    false -> 72
end),
                                        xa_air_rt_scan_qval_loop(xa_air_rt_qval_push_vec(X, al_wrap((N - 1)), Slot1, Rem), F1);
                                        false -> case (is_list(X) andalso X =/= []) of
                                            true -> Hd = al_car(X),
                                            case (is_atom(Hd) andalso (al_str(Hd) =:= "__xa_map_lit")) of
                                                true -> xa_air_rt_scan_qval_loop(al_cons(al_cons(Slot, al_cdr(X)), Rem), (Flags bor 4));
                                                false -> case (is_atom(Hd) andalso (al_str(Hd) =:= "__xa_vec_lit")) of
                                                    true -> Elems = al_cdr(X),
                                                    case (not al_truthy(xa_air_proper_list_p(Elems))) of
                                                        true -> error("Malformed vector literal: improper argument list");
                                                        false ->
                                                            N_1 = xa_list_len(Elems),
                                                            Staged_1 = case (N_1 =:= 0) of
                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                _ ->
                                                                    xa_init_qvec_staged_p(Slot, N_1)
                                                            end,
                                                            Slot1_1 = case (N_1 =:= 0) of
                                                                true -> Slot;
                                                                false -> case al_truthy(Staged_1) of
                                                                    true -> al_wrap((Slot + N_1));
                                                                    false -> al_wrap((Slot + 1))
                                                                end
                                                            end,
                                                            F1_1 = (Flags bor case al_truthy(Staged_1) of
    true -> 64;
    false -> 72
end),
                                                            xa_air_rt_scan_qval_loop(xa_air_rt_qval_push_elems(Elems, Slot1_1, Rem), F1_1)
                                                    end;
                                                    false -> S1 = al_wrap((Slot + 1)),
                                                    xa_air_rt_scan_qval_loop(
                                                        xa_air_rt_qval_push_list(al_cdr(X), S1, al_cons(al_cons(S1, al_car(X)), Rem)),
                                                        (Flags bor 16)
                                                    )
                                                end
                                            end;
                                            false -> xa_air_rt_scan_qval_loop(Rem, Flags)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Convert a quote-requirement bitmask `flags` into exact runtime initializer roots onto `acc`.
%% Bit 1 records any float in quotes/data (`rt_f64_box` on both x86-64 and AArch64, or `rt_b_f64` when `f64-p` is
%% explicitly requested); bit 32 records a static IEEE-754 float datum (`inf`/`nan`/hex); bit 64 records any vector literal.
xa_air_rt_qflags_to_roots(Flags, F64P, Acc) ->
    A00 = case (not ((Flags band 32) =:= 0)) of
        true -> al_cons("rt_f64_box", Acc);
        false -> Acc
    end,
    A0 = case (not ((Flags band 1) =:= 0)) of
        true ->
            al_cons(case al_truthy(F64P) of
    true -> "rt_b_f64";
    false -> "rt_f64_box"
end, A00);
        false -> A00
    end,
    A1 = case (not ((Flags band 2) =:= 0)) of
        true -> al_cons("rt_cstr_to_num", A0);
        false -> A0
    end,
    A2 = case (not ((Flags band 4) =:= 0)) of
        true -> al_cons("rt_b_map_from_pairs", A1);
        false -> A1
    end,
    A3 = case (not ((Flags band 8) =:= 0)) of
        true -> al_cons("rt_w2p_alloc_vec_nil", A2);
        false -> A2
    end,
    A4 = case (not ((Flags band 64) =:= 0)) of
        true -> al_cons("rt_b_vec", A3);
        false -> A3
    end,
    A5 = case (not ((Flags band 128) =:= 0)) of
        true -> al_cons("rt_intern_buf", A4);
        false -> A4
    end,
    case (not ((Flags band 16) =:= 0)) of
        true -> al_cons("rt_b_cons", A5);
        false -> A5
    end.

%% Accumulate quote-requirement bitmask across `(qid . datum)` entries `quos`.
% local
xa_air_rt_scan_quos_flags(Quos, Flags) ->
    case (Quos =:= nil orelse Quos =:= []) of
        true -> Flags;
        false ->
            xa_air_rt_scan_quos_flags(
                al_cdr(Quos),
                xa_air_rt_scan_qval_loop([al_cons(0, al_cdr(al_car(Quos)))], Flags)
            )
    end.

%% Scan `(qid . datum)` quote entries `quos` and prepend only the runtime initializer helpers they actually need.
xa_air_rt_scan_quos_roots(Quos, F64P, Acc) ->
    case (Quos =:= nil orelse Quos =:= []) of
        true -> Acc;
        false -> xa_air_rt_qflags_to_roots(xa_air_rt_scan_quos_flags(Quos, 0), F64P, Acc)
    end.

%% Accumulate quote-requirement bitmask across AIR module `(data name kind payload)` entries `ds`.
% local
xa_air_rt_scan_mod_data_flags(Ds, Flags) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Flags;
        false ->
            D = al_car(Ds),
            Kd = al_nth(1, D),
            Pl = al_nth(2, D),
            case (Kd =:= "bigint") of
                true -> xa_air_rt_scan_mod_data_flags(al_cdr(Ds), (Flags bor 2));
                false -> case (Kd =:= "symbol") of
                    true -> xa_air_rt_scan_mod_data_flags(
                        al_cdr(Ds),
                        case (string:lowercase(al_str(Pl)) =:= "t") of
                            true -> Flags;
                            false -> (Flags bor 128)
                        end
                    );
                    false -> case (Kd =:= "f64") of
                        true -> S = case is_float(Pl) of
                            true -> al_str(Pl);
                            false -> al_str(Pl)
                        end,
                        xa_air_rt_scan_mod_data_flags(
                            al_cdr(Ds),
                            case al_truthy(xa_air_rt_f64_static_str_p(S)) of
                                true -> (Flags bor 32);
                                false -> (Flags bor 1)
                            end
                        );
                        false -> case (Kd =:= "map") of
                            true -> xa_air_rt_scan_mod_data_flags(al_cdr(Ds), xa_air_rt_scan_qval_loop([al_cons(0, Pl)], (Flags bor 4)));
                            false -> case (Kd =:= "pair") of
                                true -> xa_air_rt_scan_mod_data_flags(
                                    al_cdr(Ds),
                                    xa_air_rt_scan_qval_loop([al_cons(0, Pl)], (Flags bor 16))
                                );
                                false -> case (Kd =:= "vec") of
                                    true -> xa_air_rt_scan_mod_data_flags(
                                        al_cdr(Ds),
                                        xa_air_rt_scan_qval_loop([al_cons(0, Pl)], (Flags bor 64))
                                    );
                                    false -> xa_air_rt_scan_mod_data_flags(al_cdr(Ds), Flags)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Scan AIR module data `ds` and prepend only the runtime initializer helpers required by bigint/f64/quote entries.
xa_air_rt_scan_mod_data_roots(Ds, F64P, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Acc;
        false -> xa_air_rt_qflags_to_roots(xa_air_rt_scan_mod_data_flags(Ds, 0), F64P, Acc)
    end.

%% True when any operand in `ops` is a non-static `imm-f` literal that x86-64 codegen lowers via `rt_b_f64`.
% local
xa_air_rt_ops_has_immf_p(Ops) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Op = al_car(Ops),
            ((xa_air_v_op_tag(Op) =:= 'imm-f') andalso
                (not al_truthy(xa_air_rt_f64_static_str_p(al_str(xa_air_v_op_arg1(Op))))))
        end) of
            true -> true;
            false -> xa_air_rt_ops_has_immf_p(al_cdr(Ops))
        end
    end.

%% True when any instruction in block `insts[i..n)` holds a non-static `imm-f` operand.
% local
xa_air_rt_insts_has_immf_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_rt_ops_has_immf_p(xa_air_inst_args(xa_air_v_inst_at(Insts, I)))) of
            true -> true;
            false -> xa_air_rt_insts_has_immf_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% True when any block in `blks[i..n)` holds a non-static `imm-f` operand.
% local
xa_air_rt_blks_has_immf_p(Blks, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Blk = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            Tm = xa_air_blk_term(Blk),
            case xa_air_rt_insts_has_immf_p(Insts, 0, xa_air_v_ninsts(Insts)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not (Tm =:= nil orelse Tm =:= [])) of
                        true ->
                            xa_air_rt_ops_has_immf_p(xa_air_term_args(Tm));
                        false -> nil
                    end
            end
        end) of
            true -> true;
            false -> xa_air_rt_blks_has_immf_p(Blks, al_wrap((I + 1)), N)
        end
    end.

%% True when any AIR function in `fns` references a non-static inline `imm-f` operand (needing `rt_b_f64` on x86-64).
xa_air_rt_scan_fns_immf_p(Fns) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Blks = xa_air_fn_blocks(al_car(Fns)),
            xa_air_rt_blks_has_immf_p(Blks, 0, xa_air_v_nblks(Blks))
        end) of
            true -> true;
            false -> xa_air_rt_scan_fns_immf_p(al_cdr(Fns))
        end
    end.

%% Maps each (entry ...) alias label back to its canonical defining routine name.
xa_air_rt_shake_collect_entry_names(Names, Canon, AliasM) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> AliasM;
        false ->
            xa_air_rt_shake_collect_entry_names(
                al_cdr(Names),
                Canon,
                xa_sb_put(al_str(al_car(Names)), Canon, AliasM)
            )
    end.

%% Extracts (entry ...) aliases from a routine's attribute list into the canonical-name alias map.
xa_air_rt_shake_reg_attr_aliases(Attrs, Canon, AliasM) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> AliasM;
        false ->
            It = al_car(Attrs),
            case ((is_list(It) andalso It =/= []) andalso (al_str(al_car(It)) =:= "entry")) of
                true ->
                    xa_air_rt_shake_reg_attr_aliases(
                        al_cdr(Attrs),
                        Canon,
                        xa_air_rt_shake_collect_entry_names(al_cdr(It), Canon, AliasM)
                    );
                false -> xa_air_rt_shake_reg_attr_aliases(al_cdr(Attrs), Canon, AliasM)
            end
    end.

%% Builds function-lookup, alias-to-canonical, and always-kept rt_err_* maps for lowered runtime tree shaking.
xa_air_rt_shake_build_rt_maps(Fns, FnM, AliasM, AlwaysAcc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> [FnM, AliasM, AlwaysAcc];
        false ->
            Fn = al_car(Fns),
            Nm = xa_air_fn_name(Fn),
            FnM1 = xa_sb_put(Nm, Fn, FnM),
            AliasM1 = xa_air_rt_shake_reg_attr_aliases(xa_air_fn_attrs(Fn), Nm, xa_sb_put(Nm, Nm, AliasM)),
            Alw1 = case ((al_len(Nm) >= 7) andalso (al_sub(Nm, 0, 7) =:= "rt_err_")) of
                true -> al_cons(Nm, AlwaysAcc);
                false -> AlwaysAcc
            end,
            xa_air_rt_shake_build_rt_maps(al_cdr(Fns), FnM1, AliasM1, Alw1)
    end.

%% Computes transitive reachability over lowered AIR runtime functions from the root worklist.
xa_air_rt_shake_worklist(Wl, Visited, AliasM, FnM) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Visited;
        false ->
            Sym = al_car(Wl),
            Rest = al_cdr(Wl),
            Ch = case is_list(Sym) of
                true -> xa_sb_get(Sym, AliasM);
                false -> nil
            end,
            case (Ch =:= nil orelse Ch =:= []) of
                true -> xa_air_rt_shake_worklist(Rest, Visited, AliasM, FnM);
                false ->
                    Cname = al_cdr(Ch),
                    case (not al_null(xa_sb_get(Cname, Visited))) of
                        true -> xa_air_rt_shake_worklist(Rest, Visited, AliasM, FnM);
                        false ->
                            Visited1 = xa_sb_put(Cname, true, Visited),
                            Fh = xa_sb_get(Cname, FnM),
                            Blks = case (Fh =:= nil orelse Fh =:= []) of
                                true -> nil;
                                false -> xa_air_fn_blocks(al_cdr(Fh))
                            end,
                            Refs = case (Blks =:= nil orelse Blks =:= []) of
                                true -> nil;
                                false -> xa_air_rt_shake_scan_blks(Blks, 0, xa_air_v_nblks(Blks), nil)
                            end,
                            xa_air_rt_shake_worklist(xa_rev_prepend(Refs, Rest), Visited1, AliasM, FnM)
                    end
            end
    end.

%% Filters a runtime function list down to routines reached by the tree-shaker.
xa_air_rt_shake_filter_fns(Fns, Visited, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            xa_air_rt_shake_filter_fns(
                al_cdr(Fns),
                Visited,
                case al_null(xa_sb_get(xa_air_fn_name(Fn), Visited)) of
                    true -> Acc;
                    false -> al_cons(Fn, Acc)
                end
            )
    end.

%% Tree-shakes an already-lowered AIR runtime module against user-module references, core GC/error roots, and extra roots.
xa_air_rt_shake_mod(UserMod, RtMod, ExtraRoots) ->
    RtFns = xa_air_mod_funcs(RtMod),
    Maps = xa_air_rt_shake_build_rt_maps(RtFns, #{}, #{}, nil),
    FnM = al_nth(0, Maps),
    AliasM = al_nth(1, Maps),
    ErrRoots = al_nth(2, Maps),
    CoreRoots = xa_air_rt_shake_core_roots(),
    URefs = case (UserMod =:= nil orelse UserMod =:= []) of
        true -> nil;
        false -> xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(UserMod), nil)
    end,
    Wl0 = xa_rev_prepend(ErrRoots, xa_rev_prepend(CoreRoots, xa_rev_prepend(ExtraRoots, URefs))),
    Visited = xa_air_rt_shake_worklist(Wl0, #{}, AliasM, FnM),
    KeptFns = xa_air_rt_shake_filter_fns(RtFns, Visited, nil),
    xa_air_mk_mod(xa_air_mod_name(RtMod), xa_air_mod_data(RtMod), KeptFns, xa_air_mod_attrs(RtMod)).

%% Pushes a list of raw Alien-S v2 AST subforms onto the pre-lowering reachability scan stack.
xa_air_rt_raw_push_list(Xs, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xa_air_rt_raw_push_list(al_cdr(Xs), al_cons(al_car(Xs), Stk))
    end.

%% Enqueues only initializer expressions from let/let* bindings during raw AST dependency scanning.
xa_air_rt_raw_push_let_inits(Bs, Stk) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Stk;
        false ->
            B = al_car(Bs),
            case ((is_list(B) andalso B =/= []) andalso (xa_list_len(B) >= 3)) of
                true -> xa_air_rt_raw_push_let_inits(al_cdr(Bs), al_cons(al_nth(2, B), Stk));
                false -> xa_air_rt_raw_push_let_inits(al_cdr(Bs), Stk)
            end
    end.

%% Include calls introduced after Alien-S lowering in the raw runtime and template reachability graphs.
% local
xa_air_rt_raw_fpx_refs(Hd, Target, Acc) ->
    Refs = case (Hd =:= "fma") of
        true -> ["rt_fma_soft_f64"];
        false -> case (Hd =:= "f32-fma") of
            true -> ["rt_fma_soft_f32"];
            false -> case (Hd =:= "fmsub") of
                true -> ["rt_fmsub_soft_f64"];
                false -> case (Hd =:= "f32-fmsub") of
                    true -> ["rt_fmsub_soft_f32"];
                    false -> case (Hd =:= "f16-widen") of
                        true -> ["rt_f16_to_f32"];
                        false -> case (Hd =:= "f16-narrow") of
                            true -> ["rt_f32_to_f16"];
                            false -> case (Hd =:= "ffloor") of
                                true -> ["rt_soft_f64_floor"];
                                false -> case (Hd =:= "fceil") of
                                    true -> ["rt_soft_f64_ceil"];
                                    false -> case (Hd =:= "ftrunc") of
                                        true -> ["rt_soft_f64_trunc"];
                                        false -> case (Hd =:= "vfma") of
                                            true -> ["rt_fma_soft_v2f64", "rt_fma_soft_v4f32"];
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
    end,
    Chain = case al_truthy(Refs) of
        true -> xa_air_rt_target_chain(Target);
        false -> nil
    end,
    case (al_truthy(xa_air_rt_in_list_p("x86-64", Chain)) orelse
        al_truthy(xa_air_rt_in_list_p("wasm32", Chain))) of
        true -> xa_rev_prepend(Refs, Acc);
        false -> Acc
    end.

%% Scans an unlowered Alien-S v2 routine body for callee, data, closure, div-zero, and trap dependencies.
xa_air_rt_raw_scan_body(Stk, Target, BcloTbl, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            Form = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_list(Form) of
                true -> case ((al_len(Form) >= 7) andalso (al_sub(Form, 0, 7) =:= "rt_clo_")) of
                    true ->
                        H = xa_sb_get(Form, BcloTbl),
                        xa_air_rt_raw_scan_body(
                            Rem,
                            Target,
                            BcloTbl,
                            case (H =:= nil orelse H =:= []) of
                                true -> al_cons(Form, Acc);
                                false -> [al_car(al_cdr(H)) | al_cons(Form, Acc)]
                            end
                        );
                    false -> xa_air_rt_raw_scan_body(Rem, Target, BcloTbl, Acc)
                end;
                false -> case is_float(Form) of
                    true -> xa_air_rt_raw_scan_body(Rem, Target, BcloTbl, Acc);
                    false -> case (not (is_list(Form) andalso Form =/= [])) of
                        true -> xa_air_rt_raw_scan_body(Rem, Target, BcloTbl, Acc);
                        false -> case (not al_truthy(xa_air_proper_list_p(Form))) of
                            true -> xa_air_rt_raw_scan_body([al_car(Form) | al_cons(al_cdr(Form), Rem)], Target, BcloTbl, Acc);
                            false -> Hd = xa_air_rt_kw_str(al_car(Form)),
                            Acc_1 = xa_air_rt_raw_fpx_refs(Hd, Target, Acc),
                            case (Hd =:= "impl") of
                                true -> Branch = xa_air_rt_pick_impl(al_cdr(Form), Target),
                                xa_air_rt_raw_scan_body(
                                    case (Branch =:= nil orelse Branch =:= []) of
                                        true -> Rem;
                                        false -> xa_air_rt_raw_push_list(Branch, Rem)
                                    end,
                                    Target,
                                    BcloTbl,
                                    Acc_1
                                );
                                false -> case ((Hd =:= "let") orelse (Hd =:= "let*")) of
                                    true -> Stk1 = xa_air_rt_raw_push_list(al_cdr(al_cdr(Form)), Rem),
                                    Stk2 = xa_air_rt_raw_push_let_inits(al_nth(1, Form), Stk1),
                                    xa_air_rt_raw_scan_body(Stk2, Target, BcloTbl, Acc_1);
                                    false -> case (Hd =:= "let-mv") of
                                        true -> Stk1_1 = xa_air_rt_raw_push_list(al_cdr(al_cdr(al_cdr(Form))), Rem),
                                        Stk2_1 = al_cons(al_nth(2, Form), Stk1_1),
                                        xa_air_rt_raw_scan_body(Stk2_1, Target, BcloTbl, Acc_1);
                                        false -> case ((Hd =:= "call") orelse
                                            (Hd =:= "call-void") orelse
                                            (Hd =:= "call-rt") orelse
                                            (Hd =:= "tailcall")) of
                                            true -> Nm = xa_air_rt_lbl_str(al_nth(1, Form)),
                                            Stk1_2 = xa_air_rt_raw_push_list(al_cdr(al_cdr(Form)), Rem),
                                            xa_air_rt_raw_scan_body(
                                                Stk1_2,
                                                Target,
                                                BcloTbl,
                                                case is_list(Nm) of
                                                    true -> al_cons(Nm, Acc_1);
                                                    false -> Acc_1
                                                end
                                            );
                                            false -> case ((Hd =:= "call-ext") orelse
                                                (Hd =:= "call-ext-raw") orelse
                                                (Hd =:= "call-ext-void") orelse
                                                (Hd =:= "call-ext-raw-void")) of
                                                true -> xa_air_rt_raw_scan_body(
                                                    xa_air_rt_raw_push_list(al_cdr(al_cdr(al_cdr(Form))), Rem),
                                                    Target,
                                                    BcloTbl,
                                                    Acc_1
                                                );
                                                false -> case ((Hd =:= "call-ext-ty") orelse (Hd =:= "call-ext-raw-ty")) of
                                                    true -> xa_air_rt_raw_scan_body(
                                                        xa_air_rt_raw_push_list(al_cdr(al_cdr(al_cdr(al_cdr(Form)))), Rem),
                                                        Target,
                                                        BcloTbl,
                                                        Acc_1
                                                    );
                                                    false -> case ((Hd =:= "sys") orelse (Hd =:= "sys-void")) of
                                                        true -> Stk1_3 = xa_air_rt_raw_push_list(al_cdr(al_cdr(Form)), Rem),
                                                        case al_truthy(xa_air_rt_target_pal_sys_p(Target)) of
                                                            true ->
                                                                xa_air_rt_raw_scan_body(
                                                                    Stk1_3,
                                                                    Target,
                                                                    BcloTbl,
                                                                    al_cons(xa_air_rt_sys_pal_name(xa_air_rt_lbl_str(al_nth(1, Form))), Acc_1)
                                                                );
                                                            false -> xa_air_rt_raw_scan_body(Stk1_3, Target, BcloTbl, Acc_1)
                                                        end;
                                                        false -> case ((Hd =:= "sym-addr") orelse (Hd =:= "data") orelse (Hd =:= "sym")) of
                                                            true -> Nm_1 = xa_air_rt_lbl_str(al_nth(1, Form)),
                                                            xa_air_rt_raw_scan_body(
                                                                Rem,
                                                                Target,
                                                                BcloTbl,
                                                                case is_list(Nm_1) of
                                                                    true -> al_cons(Nm_1, Acc_1);
                                                                    false -> Acc_1
                                                                end
                                                            );
                                                            false -> case ((Hd =:= "call-clo") orelse (Hd =:= "tailcall-clo")) of
                                                                true -> xa_air_rt_raw_scan_body(
                                                                    xa_air_rt_raw_push_list(al_cdr(Form), Rem),
                                                                    Target,
                                                                    BcloTbl,
                                                                    al_cons("rt_call_clo", Acc_1)
                                                                );
                                                                false -> case ((Hd =:= "sdiv") orelse (Hd =:= "udiv") orelse (Hd =:= "srem") orelse (Hd =:= "urem")) of
                                                                    true -> xa_air_rt_raw_scan_body(
                                                                        xa_air_rt_raw_push_list(al_cdr(Form), Rem),
                                                                        Target,
                                                                        BcloTbl,
                                                                        al_cons("rt_div_zero", Acc_1)
                                                                    );
                                                                    false -> case ((Hd =:= "xa-s-byte-at") orelse
                                                                        (Hd =:= "xa-s-load-u64") orelse
                                                                        (Hd =:= "xa-s-byte-put") orelse
                                                                        (Hd =:= "xa-s-mmio-load") orelse
                                                                        (Hd =:= "xa-s-mmio-put") orelse
                                                                        (Hd =:= "xa-s-atomic-load") orelse
                                                                        (Hd =:= "xa-s-atomic-store") orelse
                                                                        (Hd =:= "xa-s-atomic-cas") orelse
                                                                        (Hd =:= "xa-s-atomic-xadd")) of
                                                                        true -> xa_air_rt_raw_scan_body(
                                                                            xa_air_rt_raw_push_list(al_cdr(al_cdr(Form)), Rem),
                                                                            Target,
                                                                            BcloTbl,
                                                                            al_cons("rt_prim_oob", Acc_1)
                                                                        );
                                                                        false -> case ((Hd =:= "xa-s-load-w") orelse (Hd =:= "xa-s-put-w")) of
                                                                            true -> Mode = xa_air_rt_kw_str(al_nth(3, Form)),
                                                                            W = al_nth(1, Form),
                                                                            ArgsRem = al_cdr(al_cdr(al_cdr(al_cdr(Form)))),
                                                                            xa_air_rt_raw_scan_body(
                                                                                xa_air_rt_raw_push_list(ArgsRem, Rem),
                                                                                Target,
                                                                                BcloTbl,
                                                                                case ((Mode =:= "none") andalso ((Hd =:= "xa-s-load-w") orelse (W == 8))) of
                                                                                    true -> Acc_1;
                                                                                    false -> al_cons("rt_prim_oob", Acc_1)
                                                                                end
                                                                            );
                                                                            false -> case ((Hd =:= "xa-s-call-leaf") orelse (Hd =:= "xa-s-call-leaf-sync")) of
                                                                                true -> Nm_2 = xa_air_rt_lbl_str(al_nth(1, Form)),
                                                                                xa_air_rt_raw_scan_body(
                                                                                    xa_air_rt_raw_push_list(al_cdr(al_cdr(Form)), Rem),
                                                                                    Target,
                                                                                    BcloTbl,
                                                                                    case is_list(Nm_2) of
                                                                                        true -> al_cons(Nm_2, Acc_1);
                                                                                        false -> Acc_1
                                                                                    end
                                                                                );
                                                                                false -> case (Hd =:= "f") of
                                                                                    true -> xa_air_rt_raw_scan_body(Rem, Target, BcloTbl, Acc_1);
                                                                                    false -> case (Hd =:= "trap") of
                                                                                        true -> Kind = xa_air_rt_kw_str(al_nth(1, Form)),
                                                                                        xa_air_rt_raw_scan_body(
                                                                                            Rem,
                                                                                            Target,
                                                                                            BcloTbl,
                                                                                            al_cons(case (Kind =:= "user") of
                                                                                                true -> "rt_b_error";
                                                                                                false -> xa_air_rt_trap_label(Kind)
                                                                                            end, Acc_1)
                                                                                        );
                                                                                        false -> xa_air_rt_raw_scan_body(xa_air_rt_raw_push_list(al_cdr(Form), Rem), Target, BcloTbl, Acc_1)
                                                                                    end
                                                                                end
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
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

%% Indexes raw merged runtime routines into body, alias, signature, error-root, and label maps in one pass.
xa_air_rt_raw_build_maps_and_lbls(Forms, BodyM, AliasM, Sigs, ErrAcc, LblM) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [BodyM, AliasM, Sigs, ErrAcc, LblM];
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (xa_air_rt_kw_str(al_car(F)) =:= "routine")) of
                true ->
                    Hdr = xa_air_rt_parse_routine_hdr(F),
                    Nm = al_nth(0, Hdr),
                    Params = al_nth(1, Hdr),
                    Rets = al_nth(2, Hdr),
                    Attrs = al_nth(3, Hdr),
                    Body = al_nth(4, Hdr),
                    Arity = case al_truthy(xa_air_rt_variadic_rt_p(Nm)) of
                        true -> -1;
                        false -> xa_list_len(Params)
                    end,
                    BodyM1 = xa_sb_put(Nm, Body, BodyM),
                    AliasM1 = xa_air_rt_shake_reg_attr_aliases(Attrs, Nm, xa_sb_put(Nm, Nm, AliasM)),
                    Sigs1 = xa_sb_put(Nm, Rets, Sigs),
                    Err1 = case ((al_len(Nm) >= 7) andalso (al_sub(Nm, 0, 7) =:= "rt_err_")) of
                        true -> al_cons(Nm, ErrAcc);
                        false -> ErrAcc
                    end,
                    LblM1 = xa_air_rt_reg_entry_aliases(Attrs, Arity, xa_sb_put(Nm, [Nm, nil, Arity], LblM)),
                    xa_air_rt_raw_build_maps_and_lbls(al_cdr(Forms), BodyM1, AliasM1, Sigs1, Err1, LblM1);
                false -> xa_air_rt_raw_build_maps_and_lbls(al_cdr(Forms), BodyM, AliasM, Sigs, ErrAcc, LblM)
            end
    end.

%% Convenience wrapper returning the body, alias, signature, and error-root maps for raw pre-lowering shaking.
xa_air_rt_raw_build_maps(Forms, BodyM, AliasM, Sigs, ErrAcc) ->
    R = xa_air_rt_raw_build_maps_and_lbls(Forms, BodyM, AliasM, Sigs, ErrAcc, #{}),
    [al_nth(0, R), al_nth(1, R), al_nth(2, R), al_nth(3, R)].

%% Computes transitive reachability directly on raw Alien-S v2 routine bodies before lowering.
xa_air_rt_raw_worklist(Wl, Visited, AliasM, BodyM, Target, BcloTbl) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Visited;
        false ->
            Sym = al_car(Wl),
            Rest = al_cdr(Wl),
            Ch = case is_list(Sym) of
                true -> xa_sb_get(Sym, AliasM);
                false -> nil
            end,
            case (Ch =:= nil orelse Ch =:= []) of
                true -> xa_air_rt_raw_worklist(Rest, Visited, AliasM, BodyM, Target, BcloTbl);
                false ->
                    Cname = al_cdr(Ch),
                    case (not al_null(xa_sb_get(Cname, Visited))) of
                        true -> xa_air_rt_raw_worklist(Rest, Visited, AliasM, BodyM, Target, BcloTbl);
                        false ->
                            Visited1 = xa_sb_put(Cname, true, Visited),
                            Bh = xa_sb_get(Cname, BodyM),
                            Refs = case (Bh =:= nil orelse Bh =:= []) of
                                true -> nil;
                                false -> xa_air_rt_raw_scan_body(al_cdr(Bh), Target, BcloTbl, nil)
                            end,
                            xa_air_rt_raw_worklist(xa_rev_prepend(Refs, Rest), Visited1, AliasM, BodyM, Target, BcloTbl)
                    end
            end
    end.

%% Keeps all static data forms and only the reachable raw routine forms selected by pre-lowering tree shaking.
xa_air_rt_raw_filter_forms(Forms, Visited, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (xa_air_rt_kw_str(al_car(F)) =:= "routine")) of
                true ->
                    Nm = xa_air_rt_routine_name(F),
                    xa_air_rt_raw_filter_forms(
                        al_cdr(Forms),
                        Visited,
                        case al_null(xa_sb_get(Nm, Visited)) of
                            true -> Acc;
                            false -> al_cons(F, Acc)
                        end
                    );
                false -> xa_air_rt_raw_filter_forms(al_cdr(Forms), Visited, al_cons(F, Acc))
            end
    end.

%% Reports whether target lowers runtime impl arms through the static zero-libc chain (legacy static ELF builds).
xa_air_rt_static_target_p(Target) ->
    (not al_null(xa_air_rt_in_list_p("static", xa_air_rt_target_chain(Target)))).

%% Maps every label declared by a PAL data form list to t.
xa_air_rt_pal_data_label_set(Ds, M) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> M;
        false -> xa_air_rt_pal_data_label_set(al_cdr(Ds), xa_sb_put(al_nth(1, al_car(Ds)), true, M))
    end.

%% Returns true when a PAL data label is an FFI diagnostic string (`rt_d_ffi_*`) or FFI table (`rt_d_pow10_16`).
xa_air_rt_pal_ffi_str_p(Nm) ->
    (((al_len(Nm) >= 9) andalso (al_sub(Nm, 0, 9) =:= "rt_d_ffi_")) orelse (Nm =:= "rt_d_pow10_16")).

%% Maps PAL data labels that static x86-64 ELFs drop unconditionally (excluding `rt_d_ffi_*`, gated by `rt_ffi_trap_msg`).
xa_air_rt_pal_nonffi_label_set(Ds, M) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> M;
        false ->
            Nm = al_nth(1, al_car(Ds)),
            xa_air_rt_pal_nonffi_label_set(
                al_cdr(Ds),
                case al_truthy(xa_air_rt_pal_ffi_str_p(Nm)) of
                    true -> M;
                    false -> xa_sb_put(Nm, true, M)
                end
            )
    end.

%% Drops PAL-only data forms (--lib lifecycle, thread state, Darwin futex table, and unused FFI strings) on static
%% targets; retains `rt_d_ffi_*` error strings when `keep-ffi` is non-nil (static binary uses `ffi-*`/`sys-fd-*-ptr`).
xa_air_rt_drop_pal_data(Forms, PalM, KeepFfi, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Forms),
            xa_air_rt_drop_pal_data(
                al_cdr(Forms),
                PalM,
                KeepFfi,
                case ((is_list(F) andalso F =/= []) andalso
                    (xa_air_rt_kw_str(al_car(F)) =:= "data") andalso
                    al_pairp(al_cdr(F)) andalso
                    is_list(al_nth(1, F)) andalso
                    al_truthy(xa_sb_has_p(al_nth(1, F), PalM)) andalso
                    (not (al_truthy(KeepFfi) andalso al_truthy(xa_air_rt_pal_ffi_str_p(al_nth(1, F)))))) of
                    true -> Acc;
                    false -> al_cons(F, Acc)
                end
            )
    end.

%% Returns the minimal GC, allocation, symbol and core trap routines every shaken raw runtime keeps.
%% Non-core helpers (`rt_b_error`, `rt_arena_*`, `rt_b_string_to_symbol`, `rt_alloc_clo`, `rt_div_zero`,
%% `rt_err_arity_clo`, and dead 1-gen GC helpers) stay reachable only when actually referenced.
xa_air_rt_shake_core_roots() ->
    [
        "rt_alloc",
        "rt_alloc_slow",
        "rt_rem_slot",
        "rt_gc_run",
        "rt_gc_grow_for",
        "rt_intern_buf",
        "rt_str_alloc",
        "rt_sb_stack_err",
        "rt_prim_oob",
        "rt_fatal_str",
        "rt_restore_heap_regs",
        "rt_err_notfn",
        "rt_err_arity",
        "rt_err_type",
        "rt_err_i64_val",
        "rt_err_catch_depth"
    ].

%% Minimal core roots for compact shaken builds: GC, allocation, and symbol interning stay live only when reached.
xa_air_rt_compact_core_roots() ->
    [
        "rt_restore_heap_regs",
        "rt_err_notfn",
        "rt_err_arity",
        "rt_err_type",
        "rt_sb_stack_err",
        "rt_prim_oob"
    ].

%% Compact core roots for non-JIT `--lib` objects: minimal core trap set.
xa_air_rt_compact_lib_core_roots() ->
    xa_air_rt_compact_core_roots().

%% Transitive runtime dependencies of hand-assembled native trampolines for exact reachability worklists.
xa_air_rt_tramp_deps(Key, Rest) ->
    case (Key =:= "rt_gc_entry") of
        true -> al_cons("rt_gc_run", Rest);
        false -> case (Key =:= "rt_b_xa_try") of
            true -> ["rt_intern_buf" | ["rt_b_vec" | ["rt_arena_unwind_to" | ["rt_err_catch_depth" | ["rt_fatal_str" | al_cons("rt_call_clo", Rest)]]]]];
            false -> case ((Key =:= "rt_unwind_return") orelse (Key =:= "rt_bad_ret")) of
                true -> ["rt_err_catch_depth" | ["rt_arena_unwind_to" | al_cons("rt_fatal_str", Rest)]];
                false -> case (Key =:= "rt_catch_barrier") of
                    true -> ["rt_err_catch_depth" | ["rt_arena_unwind_to" | al_cons("rt_fatal_str", Rest)]];
                    false -> case ((Key =:= "rt_tail_guard") orelse (Key =:= "rt_tail_guard_chk")) of
                        true -> ["rt_err_i64_val" | al_cons("rt_err_type", Rest)];
                        false -> case (Key =:= "rt_call_clo") of
                            true -> ["rt_err_notfn" | ["rt_err_arity_clo" | al_cons("rt_err_arity", Rest)]];
                            false -> case (Key =:= "rt_call_clo_vec") of
                                true -> ["rt_err_notfn" | ["rt_err_type" | ["rt_err_not_vec" | ["rt_err_arity_clo" | ["rt_prim_oob" | al_cons("rt_sb_stack_err", Rest)]]]]];
                                false -> case (Key =:= "rt_jit_invoke_tramp") of
                                    true -> al_cons("rt_err_arity", Rest);
                                    false -> Rest
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% A stock static ELF without a JIT host cannot populate the JIT chain. Bind the same ABI names
%% to the small diagnostic and no-op alternatives without retaining their unreachable JIT bodies.
xa_air_rt_standalone_jit_alts() ->
    [
        ["rt_b_xa_jit_call" | "rt_aot_jit_call"],
        ["rt_w2s_jit_cli_exec" | "rt_aot_jit_cli_exec"],
        ["rt_w2s_unwind_try_jit" | "rt_aot_jit_unwind"]
    ].

%% Unconditional non-JIT sandbox-mode-2 aliases: in any non-JIT binary TC[320] can never enter sandbox mode 1 or 2,
%% so sandbox-only fuel charges, cap checks, JIT-eval memo cleanup and `*_sb` slow paths are provably unreachable.
xa_air_rt_nonjit_sb_alts() ->
    [
        ["rt_w2s_jev_memo_end" | "rt_aot_jit_unwind"],
        ["rt_w1d_sb_charge" | "rt_aot_jit_unwind"],
        ["rt_w1n_sb_charge" | "rt_aot_jit_unwind"],
        ["rt_sb_charge" | "rt_aot_jit_unwind"],
        ["rt_w1d_sb_fuel_chk" | "rt_aot_jit_unwind"],
        ["rt_w1s_chk_cap" | "rt_aot_jit_unwind"],
        ["rt_w1d_key_cmp_charge" | "rt_aot_jit_unwind"],
        ["rt_w1d_hnode_eq_sb" | "rt_err_type"],
        ["rt_w1d_hnode_no_nan_sb" | "rt_err_type"],
        ["rt_w1d_string_join_sb" | "rt_err_type"],
        ["rt_w1d_substring_sb" | "rt_err_type"],
        ["rt_w1d_str_append2_sb" | "rt_err_type"],
        ["rt_w1d_nth_sb" | "rt_err_type"],
        ["rt_w1d_length_sb" | "rt_err_type"],
        ["rt_w1d_hash_bytes_sb" | "rt_err_type"],
        ["rt_w2p_sb_sym_cap" | "rt_err_type"],
        ["rt_w1s_fatal_sb_mem" | "rt_err_type"],
        ["rt_w1n_fatal_sb_mem" | "rt_err_type"],
        ["rt_sandbox_mem_err" | "rt_err_type"],
        ["rt_sandbox_fuel_err" | "rt_err_type"]
    ].

%% Compact no-par alternatives for `--lib` objects that never spawn actors, nodes, futures or work-steal pool jobs.
xa_air_rt_compact_nopar_alts() ->
    [
        ["rt_sb_unlock_locks" | "rt_sb_unlock_locks_nopar"],
        ["rt_lib_stop_threads" | "rt_lib_stop_threads_nopar"],
        ["rt_lib_actor_detach" | "rt_lib_actor_detach_nopar"]
    ].

%% Closed-world static-ELF aliases for programs with no reachable floats (`!flt-p`), bound to exclusive static-only
%% 3-6 B targets (`rt_lib_stop_threads_nopar` returning 0, `rt_lib_abi_version` returning 1) for AArch64 stub safety.
% local
xa_air_rt_no_flt_elf_alts() ->
    [
        ["rt_w1d_has_nan" | "rt_lib_stop_threads_nopar"],
        ["rt_w1d_eq_self_kind" | "rt_lib_stop_threads_nopar"],
        ["rt_b_f64_to_str" | "rt_lib_stop_threads_nopar"],
        ["rt_f64_to_str_raw" | "rt_lib_stop_threads_nopar"],
        ["rt_ryu_format" | "rt_lib_stop_threads_nopar"],
        ["rt_b_f64_add" | "rt_lib_stop_threads_nopar"],
        ["rt_b_f64_sub" | "rt_lib_stop_threads_nopar"],
        ["rt_b_f64_mul" | "rt_lib_stop_threads_nopar"],
        ["rt_b_f64_div" | "rt_lib_stop_threads_nopar"],
        ["rt_b_f64_to_int" | "rt_lib_stop_threads_nopar"],
        ["rt_b_f64" | "rt_lib_stop_threads_nopar"],
        ["rt_b_f64_i64" | "rt_lib_stop_threads_nopar"],
        ["rt_f64_from_i64_u" | "rt_lib_stop_threads_nopar"],
        ["rt_f64_parse_str" | "rt_lib_stop_threads_nopar"],
        ["rt_f64_box" | "rt_lib_stop_threads_nopar"],
        ["rt_w1d_cmp_f64" | "rt_lib_stop_threads_nopar"],
        ["rt_w1d_has_nan_eq" | "rt_lib_abi_version"],
        ["rt_w1d_eq_self_fast" | "rt_lib_abi_version"],
        ["rt_w1d_hnode_no_nan" | "rt_lib_abi_version"]
    ].

%% Closed-world static-ELF aliases for programs with no reachable `future`/`force` (`!fut-p`).
% local
xa_air_rt_no_fut_elf_alts() ->
    [
        ["rt_w1s_fut_weak_sweep" | "rt_lib_actor_detach_nopar"],
        ["rt_w1s_fut_weak_release_all" | "rt_lib_actor_detach_nopar"],
        ["rt_w2p_fut_drain_dead" | "rt_lib_actor_detach_nopar"],
        ["rt_w2p_fut_gc_pressure" | "rt_lib_actor_detach_nopar"],
        ["rt_w2p_fut_release_blk" | "rt_lib_actor_detach_nopar"],
        ["rt_w1s_fut_weak_unmap_tab" | "rt_lib_actor_detach_nopar"],
        ["rt_pool_exec_future" | "rt_lib_actor_detach_nopar"],
        ["rt_w1s_fut_weak_reg" | "rt_lib_actor_detach_nopar"]
    ].

%% Closed-world static-ELF aliases for minimal programs with no arenas, vectors, or file writes.
% local
xa_air_rt_cli_min_elf_alts() ->
    [
        ["rt_arena_unwind_to" | "rt_pal_futex_table_destroy"],
        ["rt_arena_unwind_to_depth" | "rt_pal_futex_table_destroy"],
        ["rt_w1s_sync_arenas" | "rt_pal_futex_table_destroy"],
        ["rt_w1s_arena_grow" | "rt_pal_futex_table_init"],
        ["rt_b_vec" | "rt_pal_futex_table_init"],
        ["rt_w1s_file_str_storage" | "rt_pal_futex_table_init"]
    ].

%% Closed-world static-ELF subtype and pool-kind aliases, each family bound to its own exclusive 3-6 B target.
% local
xa_air_rt_sub_elf_alts() ->
    [
        ["rt_b_f64_vec_set" | "rt_lib_free_perm_slabs"],
        ["rt_b_f64_vec_ref" | "rt_lib_free_perm_slabs"],
        ["rt_b_f64_vec_len" | "rt_lib_free_perm_slabs"],
        ["rt_b_f32_vec_set" | "rt_lib_release_msgs"],
        ["rt_b_f32_vec_ref" | "rt_lib_release_msgs"],
        ["rt_b_f32_vec_len" | "rt_lib_release_msgs"],
        ["rt_b_i64_vec_set" | "rt_lib_free_orphans_raw"],
        ["rt_b_i64_vec_ref" | "rt_lib_free_orphans_raw"],
        ["rt_b_i64_vec_len" | "rt_lib_free_orphans_raw"],
        ["rt_b_i32_vec_set" | "rt_lib_wake_actors"],
        ["rt_b_i32_vec_ref" | "rt_lib_wake_actors"],
        ["rt_b_i32_vec_len" | "rt_lib_wake_actors"],
        ["rt_b_u8_vec_set" | "rt_lib_evict_handshakes"],
        ["rt_b_u8_vec_ref" | "rt_lib_evict_handshakes"],
        ["rt_b_u8_vec_len" | "rt_lib_evict_handshakes"],
        ["rt_b_slice_ref" | "rt_lib_reap_all"],
        ["rt_b_slice_to_string" | "rt_lib_reap_all"],
        ["rt_b_slice_to_symbol" | "rt_lib_reap_all"],
        ["rt_w1d_raws_at" | "rt_lib_stop_pool"],
        ["rt_w1d_eq_cross_struct" | "rt_lib_stop_pool"],
        ["rt_b_pvec_get" | "rt_lib_thr_key_set"],
        ["rt_b_pvec_set" | "rt_lib_thr_key_set"],
        ["rt_b_pvec_len" | "rt_lib_thr_key_set"],
        ["rt_w1d_map_put_unchecked" | "rt_lib_thr_key_clear"],
        ["rt_w1d_hnode_eq" | "rt_lib_thr_key_clear"],
        ["rt_w1d_hash_hnode" | "rt_lib_thr_key_clear"],
        ["rt_w2p_pfold_chunk_entry" | "rt_lib_attach_tc"],
        ["rt_w2p_pmap_chunk_entry" | "rt_lib_thread_detach"]
    ].

%% Zero-stub standalone ELF aliases resolved directly to their alternative routine addresses on x86-64 (or via
%% branch stubs on AArch64) when parallelism, compile-daemon hooks, `apply`, sandbox paths, or unused subtypes are absent.
xa_air_rt_zero_stub_alts() ->
    xa_append_fast(
        [
            ["rt_sb_unlock_locks" | "rt_sb_unlock_locks_nopar"],
            ["rt_cli_run_comp_daemon" | "rt_cli_no_comp_daemon"],
            ["rt_apply_list" | "rt_apply_list_zero"],
            ["rt_apply_list" | "rt_apply_list_plain"],
            ["rt_fatal_str" | "rt_fatal_str_plain"],
            ["rt_intern_buf" | "rt_intern_t_only"],
            ["rt_w1s_gc_sweep_syms_2gen" | "rt_freeze_noop"],
            ["rt_freeze_const_globals" | "rt_freeze_soft_init"],
            ["rt_freeze_const_globals" | "rt_freeze_noop"],
            ["rt_print_profile" | "rt_print_profile_empty"],
            ["rt_cli_emit_result" | "rt_cli_emit_result_scalar"],
            ["rt_b_parse_lisp" | "rt_cli_parse_zero_args"],
            ["rt_b_parse_lisp" | "rt_cli_parse_zero_args_cstr"],
            ["rt_cli_args_list" | "rt_cli_noop_id"],
            ["rt_b_reverse" | "rt_cli_noop_id"],
            ["rt_w1s_str_from_cstr" | "rt_cli_noop_id"],
            ["rt_cli_run_repl" | "rt_err_arity"],
            ["rt_cli_file_arg" | "rt_err_arity"],
            ["rt_cli_aln_file_arg" | "rt_err_arity"],
            ["rt_cli_aln_manifest" | "rt_err_arity"],
            ["rt_cstr_to_num" | "rt_err_arity"],
            ["rt_b_string_to_number" | "rt_err_arity"],
            ["rt_b_cons" | "rt_err_arity"],
            ["rt_b_car" | "rt_err_arity"],
            ["rt_b_cdr" | "rt_err_arity"],
            ["rt_err_arity_clo" | "rt_err_arity"]
        ],
        xa_append_fast(
            xa_air_rt_nonjit_sb_alts(),
            xa_append_fast(
                xa_air_rt_no_flt_elf_alts(),
                xa_append_fast(
                    xa_air_rt_no_fut_elf_alts(),
                    xa_append_fast(xa_air_rt_sub_elf_alts(), xa_air_rt_cli_min_elf_alts())
                )
            )
        )
    ).

%% True when any runtime symbol reference can invoke variadic `apply` (`rt_b_apply` / `rt_apply_tp`).
xa_air_rt_refs_use_apply_p(Refs) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Nm = al_car(Refs),
            (is_list(Nm) andalso
                ((Nm =:= "rt_b_apply") orelse
                    (Nm =:= "rt_apply_tp") orelse
                    (Nm =:= "rt_clo_apply") orelse
                    (Nm =:= "rt_w1s_apply")))
        end) of
            true -> true;
            false -> xa_air_rt_refs_use_apply_p(al_cdr(Refs))
        end
    end.

%% True when substring `pat` occurs anywhere in string `s`.
% local
xa_air_rt_diet_has_sub_p(S, Pat) ->
    (string_find(S, Pat, 0) >= 0).

%% Accumulate lower 8 capability bits (flt, fut, f64v, f32v, i64v, i32v, u8v, slice) for symbol `nm`.
% local
xa_air_rt_diet_ref_bits_lo(Nm, Bits) ->
    B0 = case (al_truthy(xa_air_rt_diet_has_sub_p(Nm, "f64")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "f32")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "f16")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "ryu")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "parse_lisp")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "ffi_")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "json")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "raws")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "adc_")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "beam_")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "rng_")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "code_rows")) orelse
        (Nm =:= "rt_b_i64_vec_hash_sum") orelse
        (Nm =:= "rt_b_i64_vec_radix_part8")) of
        true -> (Bits bor 1);
        false -> Bits
    end,
    B1 = case (al_truthy(string_eq_at(Nm, 0, "rt_b_future")) orelse
        al_truthy(string_eq_at(Nm, 0, "rt_b_force")) orelse
        al_truthy(string_eq_at(Nm, 0, "rt_clo_future")) orelse
        al_truthy(string_eq_at(Nm, 0, "rt_clo_force")) orelse
        (Nm =:= "rt_acr_future") orelse
        (Nm =:= "rt_acr_force") orelse
        (Nm =:= "rt_pool_exec_future")) of
        true -> (B0 bor 2);
        false -> B0
    end,
    B2 = case (al_truthy(xa_air_rt_diet_has_sub_p(Nm, "f64_vec")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "f64v")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "adc_")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "beam_")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "code_rows")) orelse
        (Nm =:= "rt_b_i64_vec_hash_sum") orelse
        (Nm =:= "rt_b_i64_vec_radix_part8")) of
        true -> (B1 bor 4);
        false -> B1
    end,
    B3 = case (al_truthy(xa_air_rt_diet_has_sub_p(Nm, "f32_vec")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "f32v")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "beam_")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "rng_"))) of
        true -> (B2 bor 8);
        false -> B2
    end,
    B4 = case (al_truthy(xa_air_rt_diet_has_sub_p(Nm, "i64_vec")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "i64v")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "ecc_")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "pq_")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "pqmul")) orelse
        (Nm =:= "rt_b_i32_vec_hist")) of
        true -> (B3 bor 16);
        false -> B3
    end,
    B5 = case (al_truthy(xa_air_rt_diet_has_sub_p(Nm, "i32_vec")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "i32v")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "beam_")) orelse
        (Nm =:= "rt_b_f64_vec_filter_sel")) of
        true -> (B4 bor 32);
        false -> B4
    end,
    B6 = case (al_truthy(xa_air_rt_diet_has_sub_p(Nm, "u8_vec")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "u8v")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "u8_copy")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "u8_fill")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "u8_set")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "beam_")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "code_rows")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "pread_u8")) orelse
        al_truthy(xa_air_rt_diet_has_sub_p(Nm, "mmap_read_u8")) orelse
        (Nm =:= "rt_b_f64_vec_mask_filter") orelse
        (Nm =:= "rt_b_i32_vec_mask_range") orelse
        (Nm =:= "rt_b_i64_vec_count_distinct_sel") orelse
        (Nm =:= "rt_b_i64_vec_hash_sum") orelse
        (Nm =:= "rt_b_sys_fd_read_bytes") orelse
        (Nm =:= "rt_ffi_read_bytes") orelse
        al_truthy(string_eq_at(Nm, 0, "rt_b_r5_")) orelse
        al_truthy(string_eq_at(Nm, 0, "rt_fbip_r5_"))) of
        true -> (B5 bor 64);
        false -> B5
    end,
    case al_truthy(xa_air_rt_diet_has_sub_p(Nm, "slice")) of
        true -> (B6 bor 128);
        false -> B6
    end.

%% True when `rtn` is the multiplexed R5 builtin entrypoint eligible for per-codec specialization.
% local
xa_air_r5sp_target_p(Rtn) ->
    ((Rtn =:= "rt_b_u8_vec_png_unfilter_row") orelse (Rtn =:= "rt_fbip_u8_vec_png_unfilter_row")).

%% Quick check whether any instruction or terminator in block `blk` calls the multiplexed R5 entrypoint.
% local
xa_air_r5sp_blk_has_p(Insts, I, N, Tm) ->
    case (I >= N) of
        true ->
            Top = xa_air_term_op(Tm),
            Targs = xa_air_term_args(Tm),
            case (case is_list(Top) of
                true -> Top;
                false -> al_str(Top)
            end =:= "tailcall.rt") of
                true ->
                    case (is_list(Targs) andalso Targs =/= []) of
                        true ->
                            xa_air_r5sp_target_p(xa_air_v_callee_name(Targs));
                        false -> nil
                    end;
                false -> nil
            end;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            Args = xa_air_inst_args(Ins),
            case ((case is_list(Op) of
                    true -> Op;
                    false -> al_str(Op)
                end =:= "call.rt") andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_truthy(xa_air_r5sp_target_p(xa_air_v_callee_name(Args)))) of
                true -> true;
                false -> xa_air_r5sp_blk_has_p(Insts, al_wrap((I + 1)), N, Tm)
            end
    end.

%% Quick check whether any block in `blocks` calls the multiplexed R5 entrypoint.
% local
xa_air_r5sp_blks_has_p(Blocks, I, Nb) ->
    case (I >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, I),
            case al_truthy(xa_air_r5sp_blk_has_p(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), xa_air_blk_term(Blk))) of
                true -> true;
                false -> xa_air_r5sp_blks_has_p(Blocks, al_wrap((I + 1)), Nb)
            end
    end.

%% Quick module-level check whether any function in `fns` calls the multiplexed R5 entrypoint.
% local
xa_air_r5sp_mod_has_p(Fns) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_r5sp_blks_has_p(xa_air_fn_blocks(al_car(Fns)), 0, al_len(xa_air_fn_blocks(al_car(Fns))))) of
            true -> true;
            false -> xa_air_r5sp_mod_has_p(al_cdr(Fns))
        end
    end.

%% Resolve an AIR-L i64 operand to a constant integer from `imm-i` or `ci64-m`, else nil.
% local
xa_air_r5sp_i64(Opnd, Ci64M) ->
    case (not (is_list(Opnd) andalso Opnd =/= [])) of
        true -> nil;
        false -> case (al_car(Opnd) =:= 'imm-i') of
            true -> al_cons(true, al_nth(1, Opnd));
            false -> case (al_car(Opnd) =:= var) of
                true -> maps:get(al_nth(1, Opnd), Ci64M, nil);
                false -> nil
            end
        end
    end.

%% Resolve an AIR-L val operand to a known constant fixnum `(t . K)` from `cfix-m`, else nil.
% local
xa_air_r5sp_cfix(Opnd, CfixM) ->
    case ((is_list(Opnd) andalso Opnd =/= []) andalso (al_car(Opnd) =:= var)) of
        true -> maps:get(al_nth(1, Opnd), CfixM, nil);
        false -> nil
    end.

%% True when an AIR-L val operand is proven to be a fixnum in `0..6`.
% local
xa_air_r5sp_in06_p(Opnd, In06M) ->
    ((is_list(Opnd) andalso Opnd =/= []) andalso
        (al_car(Opnd) =:= var) andalso
        (not al_null(maps:get(al_nth(1, Opnd), In06M, nil)))).

%% Propagate `ci64-m`, `cfix-m`, and `in06-m` across one block's instructions.
% local
xa_air_r5sp_scan_insts(Insts, I, N, Ret06M, Ci64, Cfix, In06, Chg) ->
    case (I >= N) of
        true -> [Ci64, Cfix, In06, Chg];
        false ->
            Ins = al_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            case ((Dsts =:= nil orelse Dsts =:= []) orelse (not al_null(al_cdr(Dsts)))) of
                true -> xa_air_r5sp_scan_insts(Insts, al_wrap((I + 1)), N, Ret06M, Ci64, Cfix, In06, Chg);
                false ->
                    Dn = al_car(al_car(Dsts)),
                    Op0 = xa_air_inst_op(Ins),
                    Op = case is_list(Op0) of
                        true -> Op0;
                        false -> al_str(Op0)
                    end,
                    Args = xa_air_inst_args(Ins),
                    R = case ((Op =:= "h.const") andalso (is_list(Args) andalso Args =/= [])) of
                        true -> A0 = al_nth(0, Args),
                        case ((is_list(A0) andalso A0 =/= []) andalso
                            (al_car(A0) =:= 'imm-i') andalso
                            al_truthy(xa_air_l_fixnum_fits(al_nth(1, A0)))) of
                            true ->
                                K = al_nth(1, A0),
                                C2 = al_null(maps:get(Dn, Cfix, nil)),
                                C3 = ((K >= 0) andalso (K =< 6) andalso al_null(maps:get(Dn, In06, nil))),
                                [
                                    Ci64,
                                    case al_truthy(C2) of
                                        true -> al_put(Cfix, Dn, al_cons(true, K));
                                        false -> Cfix
                                    end,
                                    case al_truthy(C3) of
                                        true -> al_put(In06, Dn, true);
                                        false -> In06
                                    end,
                                    case Chg of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case C2 of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> C3 end
                                    end
                                ];
                            false -> [Ci64, Cfix, In06, Chg]
                        end;
                        false -> case ((Op =:= "l.const") orelse (Op =:= "l.mov")) of
                            true -> A0_1 = case (is_list(Args) andalso Args =/= []) of
                                true -> al_nth(0, Args);
                                false -> nil
                            end,
                            Iv = xa_air_r5sp_i64(A0_1, Ci64),
                            Fv = xa_air_r5sp_cfix(A0_1, Cfix),
                            I06 = xa_air_r5sp_in06_p(A0_1, In06),
                            C1 = ((not (Iv =:= nil orelse Iv =:= [])) andalso al_null(maps:get(Dn, Ci64, nil))),
                            C2_1 = ((not (Fv =:= nil orelse Fv =:= [])) andalso al_null(maps:get(Dn, Cfix, nil))),
                            C3_1 = case al_truthy(I06) of true -> al_null(maps:get(Dn, In06, nil)); false -> nil end,
                            [
                                case al_truthy(C1) of
                                    true -> al_put(Ci64, Dn, Iv);
                                    false -> Ci64
                                end,
                                case al_truthy(C2_1) of
                                    true -> al_put(Cfix, Dn, Fv);
                                    false -> Cfix
                                end,
                                case al_truthy(C3_1) of
                                    true -> al_put(In06, Dn, true);
                                    false -> In06
                                end,
                                case Chg of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case C1 of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                case C2_1 of AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5; _ -> C3_1 end
                                        end
                                end
                            ];
                            false -> case ((Op =:= "l.shl") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                true -> Av = xa_air_r5sp_i64(al_nth(0, Args), Ci64),
                                Bv = xa_air_r5sp_i64(al_nth(1, Args), Ci64),
                                Ok = ((not (Av =:= nil orelse Av =:= [])) andalso
                                    (not (Bv =:= nil orelse Bv =:= [])) andalso
                                    (al_cdr(Bv) == 3) andalso
                                    (al_cdr(Av) >= -1000000) andalso
                                    (al_cdr(Av) =< 1000000) andalso
                                    al_null(maps:get(Dn, Ci64, nil))),
                                [
                                    case al_truthy(Ok) of
                                        true -> al_put(Ci64, Dn, al_cons(true, (al_cdr(Av) * 8)));
                                        false -> Ci64
                                    end,
                                    Cfix,
                                    In06,
                                    case Chg of AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6; _ -> Ok end
                                ];
                                false -> case ((Op =:= "l.fix.word") andalso (is_list(Args) andalso Args =/= [])) of
                                    true -> Wv = xa_air_r5sp_i64(al_nth(0, Args), Ci64),
                                    case ((not (Wv =:= nil orelse Wv =:= [])) andalso
                                        al_truthy(xa_air_l_fixnum_fits(al_cdr(Wv))) andalso
                                        ((al_cdr(Wv) band 7) == 0)) of
                                        true ->
                                            K_1 = (al_cdr(Wv) bsr 3),
                                            C2_2 = al_null(maps:get(Dn, Cfix, nil)),
                                            C3_2 = ((K_1 >= 0) andalso (K_1 =< 6) andalso al_null(maps:get(Dn, In06, nil))),
                                            [
                                                Ci64,
                                                case al_truthy(C2_2) of
                                                    true -> al_put(Cfix, Dn, al_cons(true, K_1));
                                                    false -> Cfix
                                                end,
                                                case al_truthy(C3_2) of
                                                    true -> al_put(In06, Dn, true);
                                                    false -> In06
                                                end,
                                                case Chg of
                                                    AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                    _ ->
                                                        case C2_2 of AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8; _ -> C3_2 end
                                                end
                                            ];
                                        false -> [Ci64, Cfix, In06, Chg]
                                    end;
                                    false -> case ((Op =:= "select") andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args)) andalso
                                        al_pairp(al_cdr(al_cdr(Args)))) of
                                        true -> A1 = al_nth(1, Args),
                                        A2 = al_nth(2, Args),
                                        F1 = xa_air_r5sp_cfix(A1, Cfix),
                                        F2 = xa_air_r5sp_cfix(A2, Cfix),
                                        C2_3 = ((not (F1 =:= nil orelse F1 =:= [])) andalso
                                            (not (F2 =:= nil orelse F2 =:= [])) andalso
                                            (al_cdr(F1) == al_cdr(F2)) andalso
                                            al_null(maps:get(Dn, Cfix, nil))),
                                        C3_3 = case al_truthy(xa_air_r5sp_in06_p(A1, In06)) of
                                            true ->
                                                case al_truthy(xa_air_r5sp_in06_p(A2, In06)) of
                                                    true ->
                                                        al_null(maps:get(Dn, In06, nil));
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end,
                                        [
                                            Ci64,
                                            case al_truthy(C2_3) of
                                                true -> al_put(Cfix, Dn, F1);
                                                false -> Cfix
                                            end,
                                            case al_truthy(C3_3) of
                                                true -> al_put(In06, Dn, true);
                                                false -> In06
                                            end,
                                            case Chg of
                                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                _ ->
                                                    case C2_3 of AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10; _ -> C3_3 end
                                            end
                                        ];
                                        false -> case ((Op =:= "call") andalso (is_list(Args) andalso Args =/= [])) of
                                            true -> Cn = xa_air_v_callee_name(Args),
                                            C3_4 = ((not al_null(maps:get(Cn, Ret06M, nil))) andalso al_null(maps:get(Dn, In06, nil))),
                                            [
                                                Ci64,
                                                Cfix,
                                                case al_truthy(C3_4) of
                                                    true -> al_put(In06, Dn, true);
                                                    false -> In06
                                                end,
                                                case Chg of AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11; _ -> C3_4 end
                                            ];
                                            false -> [Ci64, Cfix, In06, Chg]
                                        end
                                    end
                                end
                            end
                        end
                    end,
                    xa_air_r5sp_scan_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Ret06M,
                        al_nth(0, R),
                        al_nth(1, R),
                        al_nth(2, R),
                        al_nth(3, R)
                    )
            end
    end.

%% Propagate `ci64-m`, `cfix-m`, and `in06-m` across all blocks in `blocks`.
% local
xa_air_r5sp_scan_blks(Blocks, I, Nb, Ret06M, Ci64, Cfix, In06, Chg) ->
    case (I >= Nb) of
        true -> [Ci64, Cfix, In06, Chg];
        false ->
            Blk = al_at(Blocks, I),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_r5sp_scan_insts(Insts, 0, al_len(Insts), Ret06M, Ci64, Cfix, In06, Chg),
            xa_air_r5sp_scan_blks(
                Blocks,
                al_wrap((I + 1)),
                Nb,
                Ret06M,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R)
            )
    end.

%% Record one `blk-ref`'s edge arguments into `edges-m` keyed by target block name.
% local
xa_air_r5sp_add_bref(Bref, EdgesM) ->
    case ((is_list(Bref) andalso Bref =/= []) andalso (al_car(Bref) =:= 'blk-ref')) of
        true ->
            Tgt = al_nth(1, Bref),
            Eargs = al_nth(2, Bref),
            al_put(EdgesM, Tgt, al_cons(Eargs, maps:get(Tgt, EdgesM, nil)));
        false -> EdgesM
    end.

%% Collect all `blk-ref` and `sw-arm` edge argument lists from terminator operand list `args`.
% local
xa_air_r5sp_term_edges(Args, EdgesM) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> EdgesM;
        false ->
            Op = al_car(Args),
            case ((is_list(Op) andalso Op =/= []) andalso (al_car(Op) =:= 'blk-ref')) of
                true -> xa_air_r5sp_term_edges(al_cdr(Args), xa_air_r5sp_add_bref(Op, EdgesM));
                false -> case ((is_list(Op) andalso Op =/= []) andalso (al_car(Op) =:= 'sw-arm')) of
                    true -> xa_air_r5sp_term_edges(al_cdr(Args), xa_air_r5sp_add_bref(al_nth(2, Op), EdgesM));
                    false -> xa_air_r5sp_term_edges(al_cdr(Args), EdgesM)
                end
            end
    end.

%% Build incoming-edge map `block-name -> list of arg-lists` over all blocks in `blocks`.
% local
xa_air_r5sp_collect_edges(Blocks, I, Nb, EdgesM) ->
    case (I >= Nb) of
        true -> EdgesM;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, I)),
            xa_air_r5sp_collect_edges(
                Blocks,
                al_wrap((I + 1)),
                Nb,
                xa_air_r5sp_term_edges(xa_air_term_args(Tm), EdgesM)
            )
    end.

%% Return `(cons all-in06? common-cfix-or-nil)` across every incoming edge at param index `pidx`.
% local
xa_air_r5sp_edge_join(Edges, Pidx, Cfix, In06, All06, SeenCf, CfOk, CfVal) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true ->
            al_cons(All06, case (al_truthy(SeenCf) andalso al_truthy(CfOk)) of
    true -> CfVal;
    false -> nil
end);
        false ->
            Ea = al_car(Edges),
            Opnd = case (Pidx < xa_list_len(Ea)) of
                true -> al_nth(Pidx, Ea);
                false -> nil
            end,
            Ok06 = case al_truthy(All06) of true -> xa_air_r5sp_in06_p(Opnd, In06); false -> nil end,
            Fv = case al_truthy(CfOk) of
                true -> xa_air_r5sp_cfix(Opnd, Cfix);
                false -> nil
            end,
            case (Fv =:= nil orelse Fv =:= []) of
                true -> xa_air_r5sp_edge_join(al_cdr(Edges), Pidx, Cfix, In06, Ok06, SeenCf, nil, nil);
                false -> case (not al_truthy(SeenCf)) of
                    true -> xa_air_r5sp_edge_join(al_cdr(Edges), Pidx, Cfix, In06, Ok06, true, true, Fv);
                    false -> case (al_cdr(Fv) == al_cdr(CfVal)) of
                        true -> xa_air_r5sp_edge_join(al_cdr(Edges), Pidx, Cfix, In06, Ok06, true, true, CfVal);
                        false -> xa_air_r5sp_edge_join(al_cdr(Edges), Pidx, Cfix, In06, Ok06, true, nil, nil)
                    end
                end
            end
    end.

%% Propagate `cfix` and `in06` into one non-entry, non-handler block's parameters.
% local
xa_air_r5sp_prop_params(Ps, Pidx, Edges, Cfix, In06, Chg) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [Cfix, In06, Chg];
        false ->
            Pn = al_car(al_car(Ps)),
            Jr = xa_air_r5sp_edge_join(Edges, Pidx, Cfix, In06, true, nil, true, nil),
            C3 = case al_truthy(al_car(Jr)) of true -> al_null(maps:get(Pn, In06, nil)); false -> nil end,
            C2 = ((not al_null(al_cdr(Jr))) andalso al_null(maps:get(Pn, Cfix, nil))),
            xa_air_r5sp_prop_params(
                al_cdr(Ps),
                al_wrap((Pidx + 1)),
                Edges,
                case al_truthy(C2) of
                    true -> al_put(Cfix, Pn, al_cdr(Jr));
                    false -> Cfix
                end,
                case al_truthy(C3) of
                    true -> al_put(In06, Pn, true);
                    false -> In06
                end,
                case Chg of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case C2 of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> C3 end
                end
            )
    end.

%% Propagate `cfix` and `in06` into all non-entry block params across `blocks`.
% local
xa_air_r5sp_prop_blks(Blocks, I, Nb, EdgesM, Cfix, In06, Chg) ->
    case (I >= Nb) of
        true -> [Cfix, In06, Chg];
        false ->
            Blk = al_at(Blocks, I),
            Ps = xa_air_blk_params(Blk),
            Bn = xa_air_blk_name(Blk),
            Edges = case ((is_list(Ps) andalso Ps =/= []) andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler")))) of
                true -> maps:get(Bn, EdgesM, nil);
                false -> nil
            end,
            case (Edges =:= nil orelse Edges =:= []) of
                true -> xa_air_r5sp_prop_blks(Blocks, al_wrap((I + 1)), Nb, EdgesM, Cfix, In06, Chg);
                false ->
                    R = xa_air_r5sp_prop_params(Ps, 0, Edges, Cfix, In06, Chg),
                    xa_air_r5sp_prop_blks(
                        Blocks,
                        al_wrap((I + 1)),
                        Nb,
                        EdgesM,
                        al_nth(0, R),
                        al_nth(1, R),
                        al_nth(2, R)
                    )
            end
    end.

%% Run bounded fixpoint (up to 4 rounds) computing `(cons cfix-m in06-m)` for function `fn`.
% local
xa_air_r5sp_fixpt(Blocks, Nb, EdgesM, Ret06M, Ci64, Cfix, In06, Rem) ->
    R1 = xa_air_r5sp_scan_blks(Blocks, 0, Nb, Ret06M, Ci64, Cfix, In06, nil),
    R2 = xa_air_r5sp_prop_blks(Blocks, 1, Nb, EdgesM, al_nth(1, R1), al_nth(2, R1), al_nth(3, R1)),
    case ((Rem =< 1) orelse (not al_truthy(al_nth(2, R2)))) of
        true -> al_cons(al_nth(0, R2), al_nth(1, R2));
        false ->
            xa_air_r5sp_fixpt(
                Blocks,
                Nb,
                EdgesM,
                Ret06M,
                al_nth(0, R1),
                al_nth(0, R2),
                al_nth(1, R2),
                al_wrap((Rem - 1))
            )
    end.

%% Analyze one function returning `(cons cfix-m in06-m)`.
% local
xa_air_r5sp_analyze_fn(Fn, Ret06M) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    EdgesM = xa_air_r5sp_collect_edges(Blocks, 0, Nb, #{}),
    xa_air_r5sp_fixpt(Blocks, Nb, EdgesM, Ret06M, #{}, #{}, #{}, 4).

%% True when every return terminator in `blocks` returns a single value in `in06-m` and no `tailcall` exists.
% local
xa_air_r5sp_rets_in06_p(Blocks, I, Nb, In06, SeenRet) ->
    case (I >= Nb) of
        true -> SeenRet;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, I)),
            Top0 = xa_air_term_op(Tm),
            Top = case is_list(Top0) of
                true -> Top0;
                false -> al_str(Top0)
            end,
            Targs = xa_air_term_args(Tm),
            case (Top =:= "ret") of
                true -> case ((is_list(Targs) andalso Targs =/= []) andalso
                    al_null(al_cdr(Targs)) andalso
                    al_truthy(xa_air_r5sp_in06_p(al_car(Targs), In06))) of
                    true -> xa_air_r5sp_rets_in06_p(Blocks, al_wrap((I + 1)), Nb, In06, true);
                    false -> nil
                end;
                false -> case ((Top =:= "tailcall") orelse (Top =:= "tailcall.rt") orelse (Top =:= "tailcall.clo")) of
                    true -> nil;
                    false -> xa_air_r5sp_rets_in06_p(Blocks, al_wrap((I + 1)), Nb, In06, SeenRet)
                end
            end
    end.

%% Collect module helper functions whose every return value is a proven fixnum in `0..6` (e.g. `png-r5-flt`).
% local
xa_air_r5sp_collect_ret06(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Fns),
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Ar = case (Nb =< 16) of
                true -> xa_air_r5sp_analyze_fn(Fn, Acc);
                false -> nil
            end,
            xa_air_r5sp_collect_ret06(
                al_cdr(Fns),
                case ((not (Ar =:= nil orelse Ar =:= [])) andalso
                    al_truthy(xa_air_r5sp_rets_in06_p(Blocks, 0, Nb, al_cdr(Ar), nil))) of
                    true -> al_put(Acc, xa_air_fn_name(Fn), true);
                    false -> Acc
                end
            )
    end.

%% Pick specialized R5 codec runtime suffix for call args `(sym flt bpp ...)`, or nil to keep general dispatcher.
% local
xa_air_r5sp_pick_sfx(Args, Cfix, In06) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_pairp(al_cdr(al_cdr(Args))))) of
        true -> nil;
        false ->
            FltOp = al_nth(1, Args),
            BppOp = al_nth(2, Args),
            Fv = xa_air_r5sp_cfix(FltOp, Cfix),
            Bv = xa_air_r5sp_cfix(BppOp, Cfix),
            case al_truthy(xa_air_r5sp_in06_p(FltOp, In06)) of
                true -> "png_core";
                false -> case (Fv =:= nil orelse Fv =:= []) of
                    true -> nil;
                    false -> K = al_cdr(Fv),
                    HasB = (not (Bv =:= nil orelse Bv =:= [])),
                    B = case (Bv =:= nil orelse Bv =:= []) of
                        true -> -1;
                        false -> al_cdr(Bv)
                    end,
                    case ((K == 7) andalso al_truthy(HasB) andalso (B == 11)) of
                        true -> "pal8_rows";
                        false -> case ((K == 7) andalso al_truthy(HasB)) of
                            true -> "media_row";
                            false -> case (K == 7) of
                                true -> "media_ext";
                                false -> case ((K == 12) andalso al_truthy(HasB) andalso (B == 4)) of
                                    true -> "alpha_splice";
                                    false -> case ((K == 8) orelse (K == 12)) of
                                        true -> "media_row";
                                        false -> case ((K == 10) andalso al_truthy(HasB) andalso (B == 11)) of
                                            true -> "color_strip420";
                                            false -> case ((K == 10) andalso al_truthy(HasB) andalso (B == 15)) of
                                                true -> "vp8_fancy_strip";
                                                false -> case ((K == 11) andalso al_truthy(HasB) andalso (B == 11)) of
                                                    true -> "color_strip_rgb420";
                                                    false -> case (((K == 9) orelse (K == 10) orelse (K == 11)) andalso al_truthy(HasB)) of
                                                        true -> "color_row";
                                                        false -> case ((K == 9) orelse (K == 10) orelse (K == 11)) of
                                                            true -> "color_ext";
                                                            false -> case (K == 13) of
                                                                true -> "inflate_ext";
                                                                false -> case (K == 14) of
                                                                    true -> "jpeg_emit_ext";
                                                                    false -> case (K == 15) of
                                                                        true -> "jpeg_enc_row_ext";
                                                                        false -> case (K == 16) of
                                                                            true -> "jpeg_dec_ext";
                                                                            false -> case (K == 17) of
                                                                                true -> "vp8l_dec_ext";
                                                                                false -> case (K == 18) of
                                                                                    true -> "vp8l_xform_u8_ext";
                                                                                    false -> case (K == 19) of
                                                                                        true -> "jpeg_prog_ext";
                                                                                        false -> case (K == 20) of
                                                                                            true -> "vp8_ext";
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
    end.

%% Rewrite matching `call.rt` instructions in one block to per-codec R5 entrypoints.
% local
xa_air_r5sp_rw_insts(Insts, I, N, Cfix, In06, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Insts
end, Chg);
        false ->
            Ins = al_at(Insts, I),
            Op0 = xa_air_inst_op(Ins),
            Op = case is_list(Op0) of
                true -> Op0;
                false -> al_str(Op0)
            end,
            Args = xa_air_inst_args(Ins),
            Cn = case ((Op =:= "call.rt") andalso (is_list(Args) andalso Args =/= [])) of
                true -> xa_air_v_callee_name(Args);
                false -> ""
            end,
            Sfx = case al_truthy(xa_air_r5sp_target_p(Cn)) of
                true -> xa_air_r5sp_pick_sfx(Args, Cfix, In06);
                false -> nil
            end,
            case (Sfx =:= nil orelse Sfx =:= []) of
                true -> xa_air_r5sp_rw_insts(Insts, al_wrap((I + 1)), N, Cfix, In06, al_cons(Ins, Acc), Chg);
                false ->
                    Pfx = case (Cn =:= "rt_fbip_u8_vec_png_unfilter_row") of
                        true -> "rt_fbip_r5_";
                        false -> "rt_b_r5_"
                    end,
                    Nargs = al_cons(['imm-sym', (Pfx ++ Sfx)], al_cdr(Args)),
                    Nins = xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        Op0,
                        Nargs,
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    xa_air_r5sp_rw_insts(Insts, al_wrap((I + 1)), N, Cfix, In06, al_cons(Nins, Acc), true)
            end
    end.

%% Rewrite matching `call.rt` and `tailcall.rt` sites across all blocks of one function.
% local
xa_air_r5sp_rw_blks(Blocks, I, Nb, Cfix, In06, Acc, Chg) ->
    case (I >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blocks
end, Chg);
        false ->
            Blk = al_at(Blocks, I),
            Insts = xa_air_blk_insts(Blk),
            Ir = xa_air_r5sp_rw_insts(Insts, 0, al_len(Insts), Cfix, In06, nil, nil),
            Tm = xa_air_blk_term(Blk),
            Top0 = xa_air_term_op(Tm),
            Top = case is_list(Top0) of
                true -> Top0;
                false -> al_str(Top0)
            end,
            Targs = xa_air_term_args(Tm),
            Cn = case ((Top =:= "tailcall.rt") andalso (is_list(Targs) andalso Targs =/= [])) of
                true -> xa_air_v_callee_name(Targs);
                false -> ""
            end,
            Sfx = case al_truthy(xa_air_r5sp_target_p(Cn)) of
                true -> xa_air_r5sp_pick_sfx(Targs, Cfix, In06);
                false -> nil
            end,
            Ntm = case (Sfx =:= nil orelse Sfx =:= []) of
                true -> Tm;
                false ->
                    Pfx = case (Cn =:= "rt_fbip_u8_vec_png_unfilter_row") of
                        true -> "rt_fbip_r5_";
                        false -> "rt_b_r5_"
                    end,
                    xa_air_mk_term(
                        Top0,
                        al_cons(['imm-sym', (Pfx ++ Sfx)], al_cdr(Targs)),
                        xa_air_term_src(Tm),
                        xa_air_term_attrs(Tm)
                    )
            end,
            Bchg = case al_cdr(Ir) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not (Sfx =:= nil orelse Sfx =:= []))
            end,
            Nblk = case al_truthy(Bchg) of
                true ->
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_car(Ir),
                        Ntm,
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_r5sp_rw_blks(
                Blocks,
                al_wrap((I + 1)),
                Nb,
                Cfix,
                In06,
                al_cons(Nblk, Acc),
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Bchg end
            )
    end.

%% Rewrite all functions in `fns` that reference the multiplexed R5 entrypoint.
% local
xa_air_r5sp_rw_fns(Fns, Ret06M, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            case (not al_truthy(xa_air_r5sp_blks_has_p(Blocks, 0, Nb))) of
                true -> xa_air_r5sp_rw_fns(al_cdr(Fns), Ret06M, al_cons(Fn, Acc));
                false ->
                    Ar = xa_air_r5sp_analyze_fn(Fn, Ret06M),
                    Rr = xa_air_r5sp_rw_blks(Blocks, 0, Nb, al_car(Ar), al_cdr(Ar), nil, nil),
                    Nfn = case al_truthy(al_cdr(Rr)) of
                        true ->
                            xa_air_mk_fn(
                                xa_air_fn_name(Fn),
                                xa_air_fn_params(Fn),
                                xa_air_fn_rets(Fn),
                                xa_air_fn_effects(Fn),
                                xa_air_fn_caps(Fn),
                                al_car(Rr),
                                xa_air_fn_valtbl(Fn),
                                xa_air_fn_valord(Fn),
                                xa_air_fn_blkidx(Fn),
                                xa_air_fn_attrs(Fn)
                            );
                        false -> Fn
                    end,
                    xa_air_r5sp_rw_fns(al_cdr(Fns), Ret06M, al_cons(Nfn, Acc))
            end
    end.

%% Specialize calls to `rt_{b,fbip}_u8_vec_png_unfilter_row` into per-codec `rt_{b,fbip}_r5_*` entrypoints
%% so single-codec `--lib -Os` builds tree-shake all unrelated cross-codec R5 runtime code automatically.
xa_air_rt_r5_split_fns(Fns) ->
    case (not al_truthy(xa_air_r5sp_mod_has_p(Fns))) of
        true -> Fns;
        false -> xa_air_r5sp_rw_fns(Fns, xa_air_r5sp_collect_ret06(Fns, #{}), nil)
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

