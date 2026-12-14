% [Alien pure view (erlang) | 214 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_a64_c_clobbers/0, xa_be_a64_rt_variadic_p/1, xa_be_a64_rt_nogc_p/1, xa_be_a64_rt_fixed_arity_1/1, xa_be_a64_rt_fixed_arity_2/1, xa_be_a64_rt_abi/1, xa_be_a64_gpr_id/1, xa_be_a64_fpr_id/1, xa_be_a64_fr_counted_p/1, xa_be_a64_fr_frameless_p/1, xa_be_a64_fr_n_gc_ra/1, xa_be_a64_fr_max_stage/1, xa_be_a64_fr_n_tot/1, xa_be_a64_fr_stage_start/1, xa_be_a64_fr_saved_roots/1, xa_be_a64_fr_saved_raw_offs/1, xa_be_a64_fr_saved_rawsave/1, xa_be_a64_fr_saved_fpsave/1, xa_be_a64_fr_raw_map/1, xa_be_a64_fr_tmp0/1, xa_be_a64_fr_tmp1/1, xa_be_a64_fr_tmp2/1, xa_be_a64_fr_tmp3/1, xa_be_a64_fr_tot_below/1, xa_be_a64_fr_vrep_m/1, xa_be_a64_fr_has_simd/1, xa_be_a64_fr_live_m/1, xa_be_a64_fr_prof_fid/1, xa_be_a64_fr_prof_off/1, xa_be_a64_fr_alloca_base/1, xa_be_a64_fr_alloca_map/1, xa_be_a64_fr_pos_after_prof/1, xa_be_a64_fr_xloc_map/1, xa_be_a64_fr_tier2_out_bytes/1, xa_be_a64_fr_csp_call_sites/1, xa_be_a64_attr_flag_p/2, xa_be_a64_switch_jtbl_scan/4, xa_be_a64_switch_jtbl_info_fn/3, xa_be_a64_switch_jtbl_info/2, xa_be_a64_scan_raw_slots/6, xa_be_a64_vregs_has_simd_p/3, xa_be_a64_split_raw_slots/5, xa_be_a64_map_16b_slots/3, xa_be_a64_map_8b_slots/3, xa_be_a64_extract_root_regs/2, xa_be_a64_map_saved_regs/3, xa_be_a64_count_params_kinds/3, xa_be_a64_count_args_kinds/4, xa_be_a64_fn_has_any_call_p/3, xa_be_a64_blk_has_raw_ext_p/3, xa_be_a64_blks_have_raw_ext_p/3, xa_be_a64_fn_no_tc_p/1, xa_be_a64_insts_have_call_p/3, xa_be_a64_inst_stage_need/1, xa_be_a64_term_stage_need/1, xa_be_a64_blk_max_stage/4, xa_be_a64_fn_max_stage/4, xa_be_a64_movs_need_tmp_p/1, xa_be_a64_parcopies_need_tmp_p/1, xa_be_a64_term_may_use_tmp_p/3, xa_be_a64_fn_uses_tmp_p/5, xa_be_a64_live_vids_map/2, xa_be_a64_scan_blk_frame/6, xa_be_a64_scan_fn_frame/7, xa_be_a64_ra_loc/2, xa_be_a64_build_frame_with_scan/6, xa_be_a64_build_frame_opts/5, xa_be_a64_build_frame/4, xa_be_a64_resolve_loc_typed/3, xa_be_a64_resolve_loc/2, xa_be_a64_gc_slot_off/1, xa_be_a64_stage_slot_off/2, xa_be_a64_stage_argv_off/2, xa_be_a64_emit/2, xa_be_a64_emit_cold/2, xa_be_a64_new_lbl/2, xa_be_a64_new_data_lbl/2, xa_be_a64_emit_imm64/3, xa_be_a64_emit_add_off/5, xa_be_a64_emit_load_off/6, xa_be_a64_emit_store_off/6, xa_be_a64_emit_bitm/7, xa_be_a64_op_gpr_id/1, xa_be_a64_op_fpr_id/1, xa_be_a64_pick_temp_loop/2, xa_be_a64_pick_gpr_temp/1, xa_be_a64_pick_fpr_temp/1, xa_be_a64_load_gpr/3, xa_be_a64_store_gpr/3, xa_be_a64_load_fpr/4, xa_be_a64_fpr_save_st/5, xa_be_a64_fpr_rest_st/5, xa_be_a64_store_fpr/4, xa_be_a64_mov_xloc/4, xa_be_a64_resolve_parcopy_fast/1, xa_be_a64_emit_parcopy_movs/3, xa_be_a64_emit_static_f64_box/3, xa_be_a64_emit_raw_str_data/3, xa_be_a64_raw_str_align_ok_p/1, xa_be_a64_bclo_align_ok_p/0, xa_be_a64_emit_byte_list_data/2, xa_be_a64_emit_i64_list_data/2, xa_be_a64_emit_i32_list_data/2, xa_be_a64_load_const_reg/5, xa_be_a64_vreg_loc/4, xa_be_a64_load_op_gpr/8, xa_be_a64_load_op_fpr_with_tmp/8, xa_be_a64_load_op_fpr/7, xa_be_a64_store_const_xloc/5, xa_be_a64_move_op_to_xloc/8, xa_be_a64_mir_use_kind/1, xa_be_a64_mir_mk_use_cfg/5, xa_be_a64_rep_fp_simd_p/1, xa_be_a64_mir_add_uses_nofixed/4, xa_be_a64_mir_add_uses_raw/9, xa_be_a64_mir_build_defs_loop/12, xa_be_a64_mir_build_defs/11, xa_be_a64_alloc_const_fast_p/1, xa_be_a64_mir_inst/5, xa_be_a64_collect_clo_self_insts/5, xa_be_a64_collect_clo_self_blks/5, xa_be_a64_mir_insts_loop/8, xa_be_a64_mir_insts_rev/9, xa_be_a64_mir_blocks_loop/14, xa_be_a64_any_handler_blk_p/3, xa_be_a64_use_cnt_get/2, xa_be_a64_use_cnt_has/2, xa_be_a64_count_fn_uses_v/4, xa_be_a64_build_mir_with_scan/3, xa_be_a64_build_mir_with_scan_nhr/4, xa_be_a64_build_mir_with_scan_nhr_csp/5, xa_be_a64_build_mir/2, xa_be_a64_lower_inst_op_c/7, xa_be_a64_lower_call_core/7, xa_be_a64_csp_call_op_p/1, xa_be_a64_csp_insts_ok_p/3, xa_be_a64_csp_blks_ok_p/3, xa_be_a64_csp_count_eq/5, xa_be_a64_csp_count_eq_insts/5, xa_be_a64_csp_cold_unshared_p/5, xa_be_a64_csp_blks_unshared_p/3, xa_be_a64_cold_csp_ok_p/1, xa_be_a64_csp_mode_ok_p/3, xa_be_a64_mir_cold_call/2, xa_be_a64_csp_site_saves/2, xa_be_a64_csp_sites_insts/7, xa_be_a64_csp_sites_blks/6, xa_be_a64_csp_call_sites/2, xa_be_a64_t2_collect_ro_lbls/2, xa_be_a64_t2_rodata_scan/4, xa_be_a64_t2_fmt_rodata/2, xa_be_a64_mir_dump_root/0, xa_be_a64_mir_dump_ev_data/3, xa_be_a64_mir_dump_ev/2, xa_be_a64_mir_dump_head/3, xa_be_a64_csp_ev_cut_p/1, xa_be_a64_csp_ev_noreturn_p/1, xa_be_a64_csp_ev_const/5, xa_be_a64_csp_ev_push/3, xa_be_a64_csp_ev_st_span/1, xa_be_a64_csp_ev_assq/2, xa_be_a64_csp_ev_fspan/2, xa_be_a64_csp_ev_xb_drop/2, xa_be_a64_csp_ev_xb_drop_acc/3, xa_be_a64_csp_ev_xb_step/2, xa_be_a64_csp_ev_vnil_p/4, xa_be_a64_csp_ev_pro_src_ok/5, xa_be_a64_csp_ev_fpsave_p/1, xa_be_a64_csp_ev_pro_op_p/1, xa_be_a64_csp_ev_pro_p/4, xa_be_a64_csp_ev_pro_end/5, xa_be_a64_csp_ev_hdr/4, xa_be_a64_csp_ev_pend/6, xa_be_a64_csp_ev_hdr_count/3, xa_be_a64_csp_ev_frame_from/3, xa_be_a64_csp_ev_frame/1, xa_be_a64_csp_ev_ret_ahead_p/3, xa_be_a64_csp_ev_fwd_p/3, xa_be_a64_csp_ev_scrub_end/3, xa_be_a64_csp_ev_origin/3, xa_be_a64_csp_ev_calls/4, xa_be_a64_csp_ev_cs_p/2, xa_be_a64_csp_ev_axb/2, xa_be_a64_csp_ev_spans/6, xa_be_a64_csp_ev_mv_cut_p/1, xa_be_a64_csp_ev_scut_p/1, xa_be_a64_csp_ev_acc_ents/4, xa_be_a64_csp_ev_saves/5, xa_be_a64_csp_ev_run_start/2, xa_be_a64_csp_ev_sp_hits_p/3, xa_be_a64_csp_ev_ld_span/1, xa_be_a64_csp_ev_word_src/4, xa_be_a64_csp_ev_last_store/4, xa_be_a64_csp_ev_no_load_p/4, xa_be_a64_csp_ev_first_touch/6, xa_be_a64_csp_ev_site_p/7, xa_be_a64_csp_ev_nil_src_p/4, xa_be_a64_csp_ev_class/2, xa_be_a64_csp_ev_plan/8, xa_be_a64_csp_ev_plan_text/3, xa_be_a64_csp_ev_sites/7, xa_be_a64_csp_ev_text/1]).

%% Return the 38 caller-saved AArch64 registers (x0..x15, d0..d7, d16..d29) clobbered across calls.
% -spec xa_be_a64_c_clobbers() -> xa_be_a64_str_list().
xa_be_a64_c_clobbers() ->
    [
        "x0",
        "x1",
        "x2",
        "x3",
        "x4",
        "x5",
        "x6",
        "x7",
        "x8",
        "x9",
        "x10",
        "x11",
        "x12",
        "x13",
        "x14",
        "x15",
        "d0",
        "d1",
        "d2",
        "d3",
        "d4",
        "d5",
        "d6",
        "d7",
        "d16",
        "d17",
        "d18",
        "d19",
        "d20",
        "d21",
        "d22",
        "d23",
        "d24",
        "d25",
        "d26",
        "d27",
        "d28",
        "d29"
    ].

%% Identify runtime functions using the variadic `(x0=argc, x1=argv_ptr)` ABI rather than fixed arg regs.
% -spec xa_be_a64_rt_variadic_p(string()) -> boolean().
xa_be_a64_rt_variadic_p(RtName) ->
    case al_len(RtName) of
        8 -> ((RtName =:= "rt_b_vec") orelse
            (RtName =:= "rt_b_add") orelse
            (RtName =:= "rt_b_sub") orelse
            (RtName =:= "rt_b_mul"));
        9 -> (RtName =:= "rt_b_list");
        10 -> ((RtName =:= "rt_b_print") orelse (RtName =:= "rt_b_apply") orelse (RtName =:= "rt_b_error"));
        11 -> (RtName =:= "rt_b_append");
        12 -> ((RtName =:= "rt_b_funcall") orelse (RtName =:= "rt_b_map_new"));
        13 -> (RtName =:= "rt_b_fx_sub_v");
        14 -> (RtName =:= "rt_b_print_err");
        18 -> (RtName =:= "rt_b_string_append");
        19 -> (RtName =:= "rt_b_xa_jit_sandbox");
        25 -> (RtName =:= "rt_b_xa_jit_sandbox_stats");
        28 -> (RtName =:= "rt_b_xa_jit_sandbox_isolated");
        _ -> nil
    end.

%% Whitelist runtime helpers proven not to allocate or trigger GC so call.rt sites need no safepoint.
% -spec xa_be_a64_rt_nogc_p(string()) -> boolean().
xa_be_a64_rt_nogc_p(RtName) ->
    case (al_truthy(xa_word_rt_nogc_p(RtName)) orelse al_truthy(xa_air_ffi_nogc_p(RtName))) of
        true -> true;
        false ->
            case al_len(RtName) of
                6 -> (RtName =:= "rt_cmp");
                7 -> ((RtName =:= "rt_b_eq") orelse
                    (RtName =:= "rt_b_lt") orelse
                    (RtName =:= "rt_b_gt") orelse
                    (RtName =:= "rt_b_le") orelse
                    (RtName =:= "rt_b_ge"));
                8 -> ((RtName =:= "rt_b_not") orelse
                    (RtName =:= "rt_cmp_i") orelse
                    (RtName =:= "rt_b_len") orelse
                    (RtName =:= "rt_b_nth"));
                9 -> ((RtName =:= "rt_b_fxor") orelse
                    (RtName =:= "rt_b_null") orelse
                    (RtName =:= "rt_b_vecp") orelse
                    (RtName =:= "rt_b_mapp") orelse
                    (RtName =:= "rt_b_pidp") orelse
                    (RtName =:= "rt_b_f64p"));
                10 -> ((RtName =:= "rt_b_fx_lt") orelse
                    (RtName =:= "rt_b_fx_gt") orelse
                    (RtName =:= "rt_b_fx_le") orelse
                    (RtName =:= "rt_b_fx_ge") orelse
                    (RtName =:= "rt_b_fx_eq") orelse
                    (RtName =:= "rt_b_fxand") orelse
                    (RtName =:= "rt_b_fxxor") orelse
                    (RtName =:= "rt_b_fxshl") orelse
                    (RtName =:= "rt_b_fxshr") orelse
                    (RtName =:= "rt_b_pairp") orelse
                    (RtName =:= "rt_b_equal") orelse
                    (RtName =:= "rt_el_core"));
                11 -> ((RtName =:= "rt_b_fx_add") orelse
                    (RtName =:= "rt_b_fx_sub") orelse
                    (RtName =:= "rt_b_fx_mul") orelse
                    (RtName =:= "rt_b_fx_div") orelse
                    (RtName =:= "rt_b_fx_mod") orelse
                    (RtName =:= "rt_b_slicep") orelse
                    (RtName =:= "rt_b_length") orelse
                    (RtName =:= "rt_b_f64_lt") orelse
                    (RtName =:= "rt_b_f64_gt") orelse
                    (RtName =:= "rt_b_f64_eq") orelse
                    (RtName =:= "rt_rem_slot") orelse
                    (RtName =:= "rt_b_num_eq") orelse
                    (RtName =:= "rt_f64_both"));
                12 -> ((RtName =:= "rt_b_symbolp") orelse
                    (RtName =:= "rt_b_stringp") orelse
                    (RtName =:= "rt_b_numberp") orelse
                    (RtName =:= "rt_b_futurep") orelse
                    (RtName =:= "rt_b_u8_vecp") orelse
                    (RtName =:= "rt_b_vec_len") orelse
                    (RtName =:= "rt_b_map_len") orelse
                    (RtName =:= "rt_slice_chk") orelse
                    (RtName =:= "rt_b_map_has") orelse
                    (RtName =:= "rt_b_map_get") orelse
                    (RtName =:= "rt_f64_unbox") orelse
                    (RtName =:= "rt_crc32c_hw"));
                13 -> ((RtName =:= "rt_b_fx_sub_v") orelse
                    (RtName =:= "rt_b_f64_vecp") orelse
                    (RtName =:= "rt_b_i64_vecp") orelse
                    (RtName =:= "rt_b_f32_vecp") orelse
                    (RtName =:= "rt_b_i32_vecp") orelse
                    (RtName =:= "rt_equal_bool") orelse
                    (RtName =:= "rt_b_slice_eq") orelse
                    (RtName =:= "rt_val_to_i64") orelse
                    (RtName =:= "rt_ryu_ent_mv") orelse
                    (RtName =:= "rt_ryu_format") orelse
                    (RtName =:= "rt_err_u8_rng"));
                14 -> ((RtName =:= "rt_b_functionp") orelse
                    (RtName =:= "rt_b_slice_len") orelse
                    (RtName =:= "rt_b_char_code") orelse
                    (RtName =:= "rt_b_slice_ref") orelse
                    (RtName =:= "rt_arena_enter") orelse
                    (RtName =:= "rt_big_cmp_abs") orelse
                    (RtName =:= "rt_err_i32_rng"));
                15 -> ((RtName =:= "rt_b_u8_vec_len") orelse
                    (RtName =:= "rt_b_u8_vec_ref") orelse
                    (RtName =:= "rt_b_u8_vec_sum") orelse
                    (RtName =:= "rt_str_range_eq") orelse
                    (RtName =:= "rt_b_bytes_byte") orelse
                    (RtName =:= "rt_b_unix_close"));
                16 -> ((RtName =:= "rt_b_f64_vec_len") orelse
                    (RtName =:= "rt_b_i64_vec_len") orelse
                    (RtName =:= "rt_b_f32_vec_len") orelse
                    (RtName =:= "rt_b_i32_vec_len") orelse
                    (RtName =:= "rt_b_string_find") orelse
                    (RtName =:= "rt_b_i32_vec_ref") orelse
                    (RtName =:= "rt_b_u8_vec_find") orelse
                    (RtName =:= "rt_b_map_get_raw") orelse
                    (RtName =:= "rt_b_map_has_raw") orelse
                    (RtName =:= "rt_arena_exit_mv") orelse
                    (RtName =:= "rt_w1d_hash_seed"));
                17 -> ((RtName =:= "rt_b_char_code_at") orelse
                    (RtName =:= "rt_b_string_eq_at") orelse
                    (RtName =:= "rt_b_bytes_u32_at") orelse
                    (RtName =:= "rt_val_to_raw_i64") orelse
                    (RtName =:= "rt_f64_from_i64_u") orelse
                    (RtName =:= "rt_w1d_in_nursery") orelse
                    (RtName =:= "rt_ffi_memcpy_raw"));
                18 -> ((RtName =:= "rt_b_string_length") orelse
                    (RtName =:= "rt_b_bytes_skip_ws") orelse
                    (RtName =:= "rt_arena_unwind_to") orelse
                    (RtName =:= "rt_b_recv_deadline") orelse
                    (RtName =:= "rt_b_f64_vec_sum_u") orelse
                    (RtName =:= "rt_b_f64_vec_dot_u"));
                19 -> ((RtName =:= "rt_b_recv_stash_put") orelse
                    (RtName =:= "rt_b_shm_ring_close") orelse
                    (RtName =:= "rt_w1d_vec_writable") orelse
                    (RtName =:= "rt_b_map_get_id_sub"));
                20 -> ((RtName =:= "rt_map_get_str_range") orelse
                    (RtName =:= "rt_b_map_get_sym_raw") orelse
                    (RtName =:= "rt_b_map_has_sym_raw") orelse
                    (RtName =:= "rt_b_map_get_str_sub") orelse
                    (RtName =:= "rt_b_bytes_find_byte") orelse
                    (RtName =:= "rt_b_recv_stash_take") orelse
                    (RtName =:= "rt_b_shm_ring_attach") orelse
                    (RtName =:= "rt_sha1_blocks_shani"));
                22 -> (RtName =:= "rt_sha256_blocks_shani");
                24 -> (RtName =:= "rt_arena_unwind_to_depth");
                25 -> (RtName =:= "rt_b_bytes_find_non_ascii");
                28 -> (RtName =:= "rt_b_bytes_find_html_special");
                _ -> nil
            end
    end.

%% Length-bucketed O(1) lookup table for all fixed-arity AArch64 runtime helpers (0, 1, 2, 3, 4, or 7 args; -1 if unknown).
xa_be_a64_rt_fixed_arity_1(RtName) ->
    case al_truthy(xa_word_rt_arity2_p(RtName)) of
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
                                        false -> case al_len(RtName) of
                                            6 -> case (RtName =:= "rt_neg") of
                                                true -> 1;
                                                false -> case (RtName =:= "rt_cmp") of
                                                    true -> 2;
                                                    false -> -1
                                                end
                                            end;
                                            7 -> case ((RtName =:= "rt_add2") orelse
                                                (RtName =:= "rt_b_at") orelse
                                                (RtName =:= "rt_b_eq") orelse
                                                (RtName =:= "rt_b_ge") orelse
                                                (RtName =:= "rt_b_gt") orelse
                                                (RtName =:= "rt_b_le") orelse
                                                (RtName =:= "rt_b_lt") orelse
                                                (RtName =:= "rt_div2") orelse
                                                (RtName =:= "rt_mod2") orelse
                                                (RtName =:= "rt_mul2") orelse
                                                (RtName =:= "rt_sub2")) of
                                                true -> 2;
                                                false -> -1
                                            end;
                                            8 -> case ((RtName =:= "rt_alloc") orelse
                                                (RtName =:= "rt_b_car") orelse
                                                (RtName =:= "rt_b_cdr") orelse
                                                (RtName =:= "rt_b_f64") orelse
                                                (RtName =:= "rt_b_int") orelse
                                                (RtName =:= "rt_b_len") orelse
                                                (RtName =:= "rt_b_not") orelse
                                                (RtName =:= "rt_b_str") orelse
                                                (RtName =:= "rt_b_sym")) of
                                                true -> 1;
                                                false -> case ((RtName =:= "rt_b_elt") orelse (RtName =:= "rt_b_nth") orelse (RtName =:= "rt_cmp_i")) of
                                                    true -> 2;
                                                    false -> case (RtName =:= "rt_b_put") of
                                                        true -> 3;
                                                        false -> -1
                                                    end
                                                end
                                            end;
                                            9 -> case ((RtName =:= "rt_b_recv") orelse (RtName =:= "rt_b_self")) of
                                                true -> 0;
                                                false -> case ((RtName =:= "rt_b_caar") orelse
                                                    (RtName =:= "rt_b_cadr") orelse
                                                    (RtName =:= "rt_b_cdar") orelse
                                                    (RtName =:= "rt_b_cddr") orelse
                                                    (RtName =:= "rt_b_f64p") orelse
                                                    (RtName =:= "rt_b_mapp") orelse
                                                    (RtName =:= "rt_b_null") orelse
                                                    (RtName =:= "rt_b_pidp") orelse
                                                    (RtName =:= "rt_b_vecp")) of
                                                    true -> 1;
                                                    false -> case ((RtName =:= "rt_b_cons") orelse
                                                        (RtName =:= "rt_b_fxor") orelse
                                                        (RtName =:= "rt_b_pmap") orelse
                                                        (RtName =:= "rt_b_send")) of
                                                        true -> 2;
                                                        false -> -1
                                                    end
                                                end
                                            end;
                                            10 -> case ((RtName =:= "rt_b_force") orelse (RtName =:= "rt_b_pairp") orelse (RtName =:= "rt_f64_box")) of
                                                true -> 1;
                                                false -> case ((RtName =:= "rt_b_assoc") orelse
                                                    (RtName =:= "rt_b_equal") orelse
                                                    (RtName =:= "rt_b_fx_eq") orelse
                                                    (RtName =:= "rt_b_fx_ge") orelse
                                                    (RtName =:= "rt_b_fx_gt") orelse
                                                    (RtName =:= "rt_b_fx_le") orelse
                                                    (RtName =:= "rt_b_fx_lt") orelse
                                                    (RtName =:= "rt_b_fxand") orelse
                                                    (RtName =:= "rt_b_fxshl") orelse
                                                    (RtName =:= "rt_b_fxshr") orelse
                                                    (RtName =:= "rt_b_fxxor") orelse
                                                    (RtName =:= "rt_b_spawn")) of
                                                    true -> 2;
                                                    false -> case (RtName =:= "rt_b_slice") of
                                                        true -> 3;
                                                        false -> case (RtName =:= "rt_b_pfold") of
                                                            true -> 4;
                                                            false -> -1
                                                        end
                                                    end
                                                end
                                            end;
                                            11 -> case ((RtName =:= "rt_b_future") orelse
                                                (RtName =:= "rt_b_length") orelse
                                                (RtName =:= "rt_b_sha256") orelse
                                                (RtName =:= "rt_b_slicep") orelse
                                                (RtName =:= "rt_b_xa_try")) of
                                                true -> 1;
                                                false -> case ((RtName =:= "rt_b_f64_eq") orelse
                                                    (RtName =:= "rt_b_f64_gt") orelse
                                                    (RtName =:= "rt_b_f64_lt") orelse
                                                    (RtName =:= "rt_b_fx_add") orelse
                                                    (RtName =:= "rt_b_fx_div") orelse
                                                    (RtName =:= "rt_b_fx_mod") orelse
                                                    (RtName =:= "rt_b_fx_mul") orelse
                                                    (RtName =:= "rt_b_fx_sub") orelse
                                                    (RtName =:= "rt_b_member") orelse
                                                    (RtName =:= "rt_b_num_eq") orelse
                                                    (RtName =:= "rt_rem_slot")) of
                                                    true -> 2;
                                                    false -> case (RtName =:= "rt_call_clo") of
                                                        true -> 3;
                                                        false -> -1
                                                    end
                                                end
                                            end;
                                            12 -> case ((RtName =:= "rt_b_f64_i64") orelse
                                                (RtName =:= "rt_b_futurep") orelse
                                                (RtName =:= "rt_b_map_len") orelse
                                                (RtName =:= "rt_b_monitor") orelse
                                                (RtName =:= "rt_b_numberp") orelse
                                                (RtName =:= "rt_b_par_run") orelse
                                                (RtName =:= "rt_b_reverse") orelse
                                                (RtName =:= "rt_b_stringp") orelse
                                                (RtName =:= "rt_b_symbolp") orelse
                                                (RtName =:= "rt_b_u8_vecp") orelse
                                                (RtName =:= "rt_b_vec_len") orelse
                                                (RtName =:= "rt_f64_unbox")) of
                                                true -> 1;
                                                false -> case ((RtName =:= "rt_b_f64_add") orelse
                                                    (RtName =:= "rt_b_f64_div") orelse
                                                    (RtName =:= "rt_b_f64_mul") orelse
                                                    (RtName =:= "rt_b_f64_sub") orelse
                                                    (RtName =:= "rt_b_map_del") orelse
                                                    (RtName =:= "rt_b_map_get") orelse
                                                    (RtName =:= "rt_b_map_has") orelse
                                                    (RtName =:= "rt_b_vec_ref") orelse
                                                    (RtName =:= "rt_vref_f64s") orelse
                                                    (RtName =:= "rt_vref_i64s") orelse
                                                    (RtName =:= "rt_add2_fold") orelse
                                                    (RtName =:= "rt_sub2_fold") orelse
                                                    (RtName =:= "rt_mul2_fold")) of
                                                    true -> 2;
                                                    false -> case ((RtName =:= "rt_b_map_put") orelse
                                                        (RtName =:= "rt_b_vec_set") orelse
                                                        (RtName =:= "rt_slice_chk") orelse
                                                        (RtName =:= "rt_crc32c_hw")) of
                                                        true -> 3;
                                                        false -> case (RtName =:= "rt_alloc_clo") of
                                                            true -> 4;
                                                            false -> -1
                                                        end
                                                    end
                                                end
                                            end;
                                            13 -> case ((RtName =:= "rt_b_cli_args") orelse
                                                (RtName =:= "rt_b_make_map") orelse
                                                (RtName =:= "rt_b_sys_argv") orelse
                                                (RtName =:= "rt_err_u8_rng")) of
                                                true -> 0;
                                                false -> case ((RtName =:= "rt_arena_exit") orelse
                                                    (RtName =:= "rt_b_f32_vecp") orelse
                                                    (RtName =:= "rt_b_f64_sqrt") orelse
                                                    (RtName =:= "rt_b_f64_floor") orelse
                                                    (RtName =:= "rt_b_f64_ceil") orelse
                                                    (RtName =:= "rt_b_f64_trunc") orelse
                                                    (RtName =:= "rt_b_f64_vecp") orelse
                                                    (RtName =:= "rt_b_i32_vecp") orelse
                                                    (RtName =:= "rt_b_i64_vecp") orelse
                                                    (RtName =:= "rt_b_map_keys") orelse
                                                    (RtName =:= "rt_b_sys_stat") orelse
                                                    (RtName =:= "rt_i64_to_val") orelse
                                                    (RtName =:= "rt_sb_longjmp") orelse
                                                    (RtName =:= "rt_u64_to_val") orelse
                                                    (RtName =:= "rt_val_to_i64")) of
                                                    true -> 1;
                                                    false -> case ((RtName =:= "rt_b_make_pid") orelse
                                                        (RtName =:= "rt_b_pmap_vec") orelse
                                                        (RtName =:= "rt_b_slice_eq") orelse
                                                        (RtName =:= "rt_b_sys_exec") orelse
                                                        (RtName =:= "rt_equal_bool")) of
                                                        true -> 2;
                                                        false -> case ((RtName =:= "rt_b_map_fold") orelse (RtName =:= "rt_ryu_format")) of
                                                            true -> 3;
                                                            false -> -1
                                                        end
                                                    end
                                                end
                                            end;
                                            14 -> case ((RtName =:= "rt_arena_enter") orelse
                                                (RtName =:= "rt_b_read_line") orelse
                                                (RtName =:= "rt_err_i32_rng")) of
                                                true -> 0;
                                                false -> case ((RtName =:= "rt_b_bytes_u32") orelse
                                                    (RtName =:= "rt_b_bytes_u64") orelse
                                                    (RtName =:= "rt_b_char_code") orelse
                                                    (RtName =:= "rt_b_functionp") orelse
                                                    (RtName =:= "rt_b_mmap_file") orelse
                                                    (RtName =:= "rt_b_print_str") orelse
                                                    (RtName =:= "rt_b_proc_wait") orelse
                                                    (RtName =:= "rt_b_read_file") orelse
                                                    (RtName =:= "rt_b_slice_len") orelse
                                                    (RtName =:= "rt_b_sys_lstat") orelse
                                                    (RtName =:= "rt_b_sys_mkdir")) of
                                                    true -> 1;
                                                    false -> case ((RtName =:= "rt_b_map_merge") orelse
                                                        (RtName =:= "rt_b_slice_ref") orelse
                                                        (RtName =:= "rt_cstr_to_num") orelse
                                                        (RtName =:= "rt_str_append2")) of
                                                        true -> 2;
                                                        false -> case (RtName =:= "rt_b_substring") of
                                                            true -> 3;
                                                            false -> -1
                                                        end
                                                    end
                                                end
                                            end;
                                            15 -> case (RtName =:= "rt_b_sys_getcwd") of
                                                true -> 0;
                                                false -> case ((RtName =:= "rt_b_bytes_byte") orelse
                                                    (RtName =:= "rt_b_f64_to_int") orelse
                                                    (RtName =:= "rt_b_f64_to_str") orelse
                                                    (RtName =:= "rt_b_parse_lisp") orelse
                                                    (RtName =:= "rt_b_proc_spawn") orelse
                                                    (RtName =:= "rt_b_sys_unlink") orelse
                                                    (RtName =:= "rt_b_u8_vec_len") orelse
                                                    (RtName =:= "rt_b_u8_vec_sum") orelse
                                                    (RtName =:= "rt_b_unix_close") orelse
                                                    (RtName =:= "rt_f64_box_slow") orelse
                                                    (RtName =:= "rt_fbip_reverse")) of
                                                    true -> 1;
                                                    false -> case ((RtName =:= "rt_b_proc_write") orelse
                                                        (RtName =:= "rt_b_string_ref") orelse
                                                        (RtName =:= "rt_b_sys_rename") orelse
                                                        (RtName =:= "rt_b_u8_vec_ref") orelse
                                                        (RtName =:= "rt_b_unix_write") orelse
                                                        (RtName =:= "rt_b_write_file") orelse
                                                        (RtName =:= "rt_call_clo_vec")) of
                                                        true -> 2;
                                                        false -> case ((RtName =:= "rt_b_u8_vec_set") orelse
                                                            (RtName =:= "rt_fbip_map_put") orelse
                                                            (RtName =:= "rt_fbip_vec_set")) of
                                                            true -> 3;
                                                            false -> case ((RtName =:= "rt_clone_thread") orelse (RtName =:= "rt_str_range_eq")) of
                                                                true -> 4;
                                                                false -> -1
                                                            end
                                                        end
                                                    end
                                                end
                                            end;
                                            16 -> case ((RtName =:= "rt_arena_exit_mv") orelse
                                                (RtName =:= "rt_b_sys_time_ns") orelse
                                                (RtName =:= "rt_ffi_state_get")) of
                                                true -> 0;
                                                false -> case ((RtName =:= "rt_b_f32_vec_len") orelse
                                                    (RtName =:= "rt_b_f32_vec_sum") orelse
                                                    (RtName =:= "rt_b_f64_vec_len") orelse
                                                    (RtName =:= "rt_b_f64_vec_sum") orelse
                                                    (RtName =:= "rt_b_format_sexp") orelse
                                                    (RtName =:= "rt_b_i32_vec_len") orelse
                                                    (RtName =:= "rt_b_i32_vec_sum") orelse
                                                    (RtName =:= "rt_b_i64_vec_len") orelse
                                                    (RtName =:= "rt_b_i64_vec_sum") orelse
                                                    (RtName =:= "rt_b_sys_readdir") orelse
                                                    (RtName =:= "rt_b_unix_accept") orelse
                                                    (RtName =:= "rt_b_unix_listen") orelse
                                                    (RtName =:= "rt_ffi_state_set") orelse
                                                    (RtName =:= "rt_unwind_return")) of
                                                    true -> 1;
                                                    false -> case ((RtName =:= "rt_b_append_file") orelse
                                                        (RtName =:= "rt_b_f32_vec_add") orelse
                                                        (RtName =:= "rt_b_f32_vec_dot") orelse
                                                        (RtName =:= "rt_b_f32_vec_ref") orelse
                                                        (RtName =:= "rt_b_f64_vec_add") orelse
                                                        (RtName =:= "rt_b_f64_vec_dot") orelse
                                                        (RtName =:= "rt_b_f64_vec_mul") orelse
                                                        (RtName =:= "rt_b_f64_vec_ref") orelse
                                                        (RtName =:= "rt_b_hmac_sha256") orelse
                                                        (RtName =:= "rt_b_i32_vec_add") orelse
                                                        (RtName =:= "rt_b_i32_vec_dot") orelse
                                                        (RtName =:= "rt_b_i32_vec_ref") orelse
                                                        (RtName =:= "rt_b_i64_vec_ref") orelse
                                                        (RtName =:= "rt_b_map_get_raw") orelse
                                                        (RtName =:= "rt_b_map_has_raw") orelse
                                                        (RtName =:= "rt_b_node_listen") orelse
                                                        (RtName =:= "rt_b_string_join") orelse
                                                        (RtName =:= "rt_b_u8_vec_make")) of
                                                        true -> 2;
                                                        false -> case ((RtName =:= "rt_b_f32_vec_set") orelse
                                                            (RtName =:= "rt_b_f64_vec_set") orelse
                                                            (RtName =:= "rt_b_i32_vec_set") orelse
                                                            (RtName =:= "rt_b_i64_vec_set") orelse
                                                            (RtName =:= "rt_b_string_find") orelse
                                                            (RtName =:= "rt_b_u8_vec_find") orelse
                                                            (RtName =:= "rt_b_xa_jit_call")) of
                                                            true -> 3;
                                                            false -> -1
                                                        end
                                                    end
                                                end
                                            end;
                                            _ -> xa_be_a64_rt_fixed_arity_1_g2(RtName)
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

%% Dispatch group 2 of `xa-be-a64-rt-fixed-arity-1` covering the `17` through `28` arms, split out to
%% respect the function size cap; it also holds the original fallback.
% local
xa_be_a64_rt_fixed_arity_1_g2(RtName) ->
    case al_len(RtName) of
        17 -> case ((RtName =:= "rt_b_bytes_concat") orelse
            (RtName =:= "rt_b_recv_timeout") orelse
            (RtName =:= "rt_b_sys_readlink") orelse
            (RtName =:= "rt_b_unix_connect") orelse
            (RtName =:= "rt_b_write_stdout") orelse
            (RtName =:= "rt_f64_from_i64_u") orelse
            (RtName =:= "rt_f64_to_str_raw") orelse
            (RtName =:= "rt_ffi_handle_new") orelse
            (RtName =:= "rt_ffi_handle_get") orelse
            (RtName =:= "rt_val_to_raw_i64")) of
            true -> 1;
            false -> case ((RtName =:= "rt_b_bytes_i64_at") orelse
                (RtName =:= "rt_b_bytes_u32_at") orelse
                (RtName =:= "rt_b_bytes_u64_at") orelse
                (RtName =:= "rt_b_char_code_at") orelse
                (RtName =:= "rt_b_f32_vec_make") orelse
                (RtName =:= "rt_b_i32_vec_make") orelse
                (RtName =:= "rt_b_i64_vec_make") orelse
                (RtName =:= "rt_ffi_handle_set") orelse
                (RtName =:= "rt_ffi_handle_put")) of
                true -> 2;
                false -> case ((RtName =:= "rt_b_f64_vec_axpy") orelse
                    (RtName =:= "rt_b_node_connect") orelse
                    (RtName =:= "rt_b_string_eq_at")) of
                    true -> 3;
                    false -> -1
                end
            end
        end;
        18 -> case ((RtName =:= "rt_b_print_err_str") orelse
            (RtName =:= "rt_b_recv_deadline") orelse
            (RtName =:= "rt_b_recv_mbox_raw") orelse
            (RtName =:= "rt_b_string_length") orelse
            (RtName =:= "rt_b_f64_vec_sum_u") orelse
            (RtName =:= "rt_ffi_handle_free") orelse
            (RtName =:= "rt_ffi_handle_take")) of
            true -> 1;
            false -> case ((RtName =:= "rt_arena_unwind_to") orelse
                (RtName =:= "rt_b_bytes_skip_ws") orelse
                (RtName =:= "rt_b_f32_vec_scale") orelse
                (RtName =:= "rt_b_f64_vec_scale") orelse
                (RtName =:= "rt_b_write_elf_raw") orelse
                (RtName =:= "rt_b_f64_vec_dot_u")) of
                true -> 2;
                false -> case (RtName =:= "rt_b_shm_ring_call") of
                    true -> 3;
                    false -> -1
                end
            end
        end;
        19 -> case ((RtName =:= "rt_b_format_program") orelse
            (RtName =:= "rt_b_map_from_pairs") orelse
            (RtName =:= "rt_b_proc_read_line") orelse
            (RtName =:= "rt_b_recv_stash_put") orelse
            (RtName =:= "rt_b_shm_ring_close") orelse
            (RtName =:= "rt_b_unix_read_line")) of
            true -> 1;
            false -> case ((RtName =:= "rt_str_range_to_str") orelse
                (RtName =:= "rt_str_range_to_sym") orelse
                (RtName =:= "rt_b_map_get_id_sub")) of
                true -> 3;
                false -> case (RtName =:= "rt_jit_invoke_tramp") of
                    true -> 7;
                    false -> case (RtName =:= "rt_b_f64_vec_axpy_u") of
                        true -> 2;
                        false -> -1
                    end
                end
            end
        end;
        20 -> case (RtName =:= "rt_b_recv_stash_take") of
            true -> 0;
            false -> case ((RtName =:= "rt_b_shm_ring_attach") orelse
                (RtName =:= "rt_b_slice_to_string") orelse
                (RtName =:= "rt_b_slice_to_symbol") orelse
                (RtName =:= "rt_b_string_downcase") orelse
                (RtName =:= "rt_b_f64_vec_scale_u") orelse
                (RtName =:= "rt_ffi_handle_poison")) of
                true -> 1;
                false -> case ((RtName =:= "rt_b_bytes_scan_atom") orelse
                    (RtName =:= "rt_b_map_get_sym_raw") orelse
                    (RtName =:= "rt_b_map_has_sym_raw") orelse
                    (RtName =:= "rt_ffi_cbytes_to_val")) of
                    true -> 2;
                    false -> case ((RtName =:= "rt_b_bytes_find_byte") orelse
                        (RtName =:= "rt_b_bytes_patch_u32") orelse
                        (RtName =:= "rt_b_map_get_str_sub") orelse
                        (RtName =:= "rt_ffi_f64_dot_ptr_u") orelse
                        (RtName =:= "rt_sha1_blocks_shani")) of
                        true -> 3;
                        false -> case (RtName =:= "rt_map_get_str_range") of
                            true -> 4;
                            false -> -1
                        end
                    end
                end
            end
        end;
        21 -> case (RtName =:= "rt_b_sys_wall_seconds") of
            true -> 0;
            false -> case ((RtName =:= "rt_b_number_to_string") orelse
                (RtName =:= "rt_b_string_to_number") orelse
                (RtName =:= "rt_b_string_to_symbol") orelse
                (RtName =:= "rt_b_symbol_to_string") orelse
                (RtName =:= "rt_b_u8_vec_from_list") orelse
                (RtName =:= "rt_ffi_handle_valid_p")) of
                true -> 1;
                false -> case (RtName =:= "rt_b_bytes_write_file") of
                    true -> 3;
                    false -> -1
                end
            end
        end;
        22 -> case ((RtName =:= "rt_b_f32_vec_from_list") orelse
            (RtName =:= "rt_b_f64_vec_from_list") orelse
            (RtName =:= "rt_b_i32_vec_from_list") orelse
            (RtName =:= "rt_b_i64_vec_from_list")) of
            true -> 1;
            false -> case (RtName =:= "rt_fbip_f64_vec_axpy_u") of
                true -> 2;
                false -> case (RtName =:= "rt_sha256_blocks_shani") of
                    true -> 3;
                    false -> -1
                end
            end
        end;
        23 -> case (RtName =:= "rt_b_unix_write_bounded") of
            true -> 3;
            false -> case (RtName =:= "rt_ffi_cmutbytes_to_val") of
                true -> 2;
                false -> -1
            end
        end;
        24 -> case (RtName =:= "rt_arena_unwind_to_depth") of
            true -> 2;
            false -> -1
        end;
        25 -> case (RtName =:= "rt_b_bytes_find_non_ascii") of
            true -> 2;
            false -> -1
        end;
        27 -> case (RtName =:= "rt_b_unix_read_line_bounded") of
            true -> 3;
            false -> -1
        end;
        28 -> case (RtName =:= "rt_b_bytes_find_html_special") of
            true -> 2;
            false -> -1
        end;
        _ -> -1
    end.

%% Legacy alias forwarding to O(1) length-bucketed `xa-be-a64-rt-fixed-arity-1`.
xa_be_a64_rt_fixed_arity_2(RtName) ->
    xa_be_a64_rt_fixed_arity_1(RtName).

%% Build the AArch64 runtime ABI descriptor `(name arity variadic-p gc-p clobbers kind)`.
xa_be_a64_rt_abi(RtName) ->
    VarP = xa_be_a64_rt_variadic_p(RtName),
    Arity = case al_truthy(VarP) of
        true -> -1;
        false -> xa_be_a64_rt_fixed_arity_1(RtName)
    end,
    GcP = (not al_truthy(xa_be_a64_rt_nogc_p(RtName))),
    Clobs = xa_be_a64_c_clobbers(),
    Kind = case al_truthy(VarP) of
        true -> variadic;
        false -> fixed
    end,
    [RtName, Arity, VarP, GcP, Clobs, Kind].

%% Map an AArch64 GPR name (`"x0"`..`"x30"`, `"sp"`) to register number 0..31, or -1.
xa_be_a64_gpr_id(Rname) ->
    case (not is_list(Rname)) of
        true -> -1;
        false ->
            N = al_len(Rname),
            case (N =:= 2) of
                true -> C0 = al_at(Rname, 0),
                C1 = al_at(Rname, 1),
                case ((C0 =:= 120) andalso (C1 >= 48) andalso (C1 =< 57)) of
                    true -> al_wrap((C1 - 48));
                    false -> case ((C0 =:= 115) andalso (C1 =:= 112)) of
                        true -> 31;
                        false -> -1
                    end
                end;
                false -> case ((N =:= 3) andalso (al_at(Rname, 0) =:= 120)) of
                    true -> C1_1 = al_at(Rname, 1),
                    C2 = al_at(Rname, 2),
                    case ((C1_1 =:= 49) andalso (C2 >= 48) andalso (C2 =< 57)) of
                        true -> al_wrap((10 + al_wrap((C2 - 48))));
                        false -> case ((C1_1 =:= 50) andalso (C2 >= 48) andalso (C2 =< 57)) of
                            true -> al_wrap((20 + al_wrap((C2 - 48))));
                            false -> case ((C1_1 =:= 51) andalso (C2 =:= 48)) of
                                true -> 30;
                                false -> -1
                            end
                        end
                    end;
                    false -> -1
                end
            end
    end.

%% Map an AArch64 FP/SIMD register name (`"d0"`..`"d31"`) to register number 0..31, or -1.
xa_be_a64_fpr_id(Rname) ->
    case (not is_list(Rname)) of
        true -> -1;
        false ->
            N = al_len(Rname),
            case ((N =:= 2) andalso (al_at(Rname, 0) =:= 100)) of
                true -> C1 = al_at(Rname, 1),
                case ((C1 >= 48) andalso (C1 =< 57)) of
                    true -> al_wrap((C1 - 48));
                    false -> -1
                end;
                false -> case ((N =:= 3) andalso (al_at(Rname, 0) =:= 100)) of
                    true -> C1_1 = al_at(Rname, 1),
                    C2 = al_at(Rname, 2),
                    case ((C1_1 =:= 49) andalso (C2 >= 48) andalso (C2 =< 57)) of
                        true -> al_wrap((10 + al_wrap((C2 - 48))));
                        false -> case ((C1_1 =:= 50) andalso (C2 >= 48) andalso (C2 =< 57)) of
                            true -> al_wrap((20 + al_wrap((C2 - 48))));
                            false -> case ((C1_1 =:= 51) andalso ((C2 =:= 48) orelse (C2 =:= 49))) of
                                true -> al_wrap((30 + al_wrap((C2 - 48))));
                                false -> -1
                            end
                        end
                    end;
                    false -> -1
                end
            end
    end.

%% Frame descriptor (28-element vector, indices 0..27):
%% (vec 'a64-frame counted-p frameless-p n-gc-ra max-stage-slots n-tot
%%      stage-start saved-roots saved-raw-offs saved-rawsave-offs saved-fpsave-offs
%%      raw-off-map tmp0-off tmp1-off tmp2-off tmp3-off total-below vrep-m has-simd live-m
%%      prof-fid prof-off alloca-base alloca-map pos-after-prof xloc-map tier2-out-bytes csp-call-sites)
%% Frame accessor: whether the prologue writes a GC-scanned slot count at `[x29 - 8]`.
xa_be_a64_fr_counted_p(Fr) ->
    al_at(Fr, 1).

%% Frame accessor: whether the leaf function omits `stp x29, x30` and stack frame allocation.
xa_be_a64_fr_frameless_p(Fr) ->
    al_at(Fr, 2).

%% Frame accessor: number of RA-allocated GC spill slots plus saved callee-root slots.
xa_be_a64_fr_n_gc_ra(Fr) ->
    al_at(Fr, 3).

%% Frame accessor: peak GC-rooted staging slots needed for variadic/closure calls, closures, or arena exits.
xa_be_a64_fr_max_stage(Fr) ->
    al_at(Fr, 4).

%% Frame accessor: total GC-scanned slots below `[x29 - 8]`, padded so `(1 + n-tot)` is even for 16B alignment.
xa_be_a64_fr_n_tot(Fr) ->
    al_at(Fr, 5).

%% Frame accessor: starting GC-slot index of the reusable call/closure staging area.
xa_be_a64_fr_stage_start(Fr) ->
    al_at(Fr, 6).

%% Frame accessor: callee-saved GC-root GPR names (`x19..x22`) preserved by this function.
xa_be_a64_fr_saved_roots(Fr) ->
    al_at(Fr, 7).

%% Frame accessor: `(reg . fp-off)` save offsets for callee-saved root GPRs in uncounted frames.
xa_be_a64_fr_saved_raw_offs(Fr) ->
    al_at(Fr, 8).

%% Frame accessor: `(reg . fp-off)` save offsets for raw callee-saved GPRs (`x23..x25`).
xa_be_a64_fr_saved_rawsave(Fr) ->
    al_at(Fr, 9).

%% Frame accessor: `(reg . fp-off)` save offsets for callee-saved FP registers (`d8..d15`).
xa_be_a64_fr_saved_fpsave(Fr) ->
    al_at(Fr, 10).

%% Frame accessor: map from RA raw/SIMD spill slot index to negative `x29` byte offset.
xa_be_a64_fr_raw_map(Fr) ->
    al_at(Fr, 11).

%% Frame accessor: negative `x29` offset of 16B-aligned backend scratch slot tmp0.
xa_be_a64_fr_tmp0(Fr) ->
    al_at(Fr, 12).

%% Frame accessor: negative `x29` offset of 16B-aligned backend scratch slot tmp1.
xa_be_a64_fr_tmp1(Fr) ->
    al_at(Fr, 13).

%% Frame accessor: negative `x29` offset of 16B-aligned backend scratch slot tmp2.
xa_be_a64_fr_tmp2(Fr) ->
    al_at(Fr, 14).

%% Frame accessor: negative `x29` offset of 16B-aligned backend scratch slot tmp3.
xa_be_a64_fr_tmp3(Fr) ->
    al_at(Fr, 15).

%% Frame accessor: total 16B-aligned bytes subtracted from `sp` below saved `(x29, x30)`.
xa_be_a64_fr_tot_below(Fr) ->
    al_at(Fr, 16).

%% Frame accessor: map from vreg id to normalized representation (`"val"`, `"f64"`, `"simd"`, etc.).
xa_be_a64_fr_vrep_m(Fr) ->
    al_at(Fr, 17).

%% Frame accessor: whether any vreg uses 128-bit SIMD, forcing 16-byte Q-register saves/moves.
xa_be_a64_fr_has_simd(Fr) ->
    al_at(Fr, 18).

%% Frame accessor: lookup set of live vreg ids used to elide stores to dead parameters/destinations.
xa_be_a64_fr_live_m(Fr) ->
    al_at(Fr, 19).

%% Frame accessor: profiler function id from `(prof-fid N)`, or nil when unprofiled.
xa_be_a64_fr_prof_fid(Fr) ->
    al_at(Fr, 20).

%% Frame accessor: negative `x29` offset of the 8-byte `CNTVCT_EL0` entry timestamp slot.
xa_be_a64_fr_prof_off(Fr) ->
    al_at(Fr, 21).

%% Frame accessor: lowest negative `x29` offset anchoring `l.alloca` raw stack buffers.
xa_be_a64_fr_alloca_base(Fr) ->
    al_at(Fr, 22).

%% Frame accessor: map from `l.alloca` destination vreg name to offset relative to `alloca-base`.
xa_be_a64_fr_alloca_map(Fr) ->
    al_at(Fr, 23).

%% Frame accessor: byte offset below `x29` immediately after spills and optional profiler slot.
xa_be_a64_fr_pos_after_prof(Fr) ->
    al_at(Fr, 24).

%% Frame accessor: pre-resolved `vname -> xloc` operand map built once per function.
xa_be_a64_fr_xloc_map(Fr) ->
    al_at(Fr, 25).

%% Frame accessor: bytes of the Tier-2 outgoing argument area reserved below the frame (0 for hand-built frames), so
%% frame trimming never shrinks it.
xa_be_a64_fr_tier2_out_bytes(Fr) ->
    case (al_len(Fr) > 26) of
        true -> al_at(Fr, 26);
        false -> 0
    end.

%% Frame accessor: the cold-safepoint call sites `((ins . saves) ...)` of xa-be-a64-csp-call-sites (nil for hand-built
%% frames, which hold no cold-safepoint call).
xa_be_a64_fr_csp_call_sites(Fr) ->
    case (al_len(Fr) > 27) of
        true -> al_at(Fr, 27);
        false -> nil
    end.

%% Test whether an AIR attribute list has a truthy flag (bare attribute or `(key val)`).
xa_be_a64_attr_flag_p(Attrs, Key) ->
    H = xa_air_v_get_attr(Attrs, Key),
    case (H =:= nil orelse H =:= []) of
        true -> xa_air_v_has_attr_p(Attrs, Key);
        false -> (not al_null(al_cdr(H)))
    end.

%% Validate that all switch arms have fixnum-sized integer keys and compute their `[min, max]` range.
xa_be_a64_switch_jtbl_scan(Arms, Mn, Mx, N) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> [N, Mn, Mx];
        false ->
            Key = xa_air_v_op_arg1(al_car(Arms)),
            case ((not is_number(Key)) orelse is_float(Key) orelse (not al_truthy(xa_be_a64_fixnum_fits(Key)))) of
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
                    xa_be_a64_switch_jtbl_scan(al_cdr(Arms), Nmn, Nmx, al_wrap((N + 1)))
            end
    end.

%% Jump-table metadata of a switch in air-fn, or nil for a small switch of a `leaf-nojt` clone (compare chain instead).
xa_be_a64_switch_jtbl_info_fn(AirFn, Args, Valtbl) ->
    xa_be_leaf_nojt_jinfo(xa_be_leaf_nojt_p(AirFn), xa_be_a64_switch_jtbl_info(Args, Valtbl)).

%% Check if a switch qualifies for dense jump-table dispatch (>=4 integer arms, span <= 256, dense)
%% and return its jump-table metadata.
xa_be_a64_switch_jtbl_info(Args, Valtbl) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false ->
            OpScrut = al_car(Args),
            Sty = xa_air_v_op_type(OpScrut, Valtbl),
            ScrutValP = xa_air_v_type_is_p(Sty, "val"),
            RevRest = lists:reverse(al_cdr(Args)),
            DefBref = al_car(RevRest),
            Arms = lists:reverse(al_cdr(RevRest)),
            Sc = xa_be_a64_switch_jtbl_scan(Arms, nil, nil, 0),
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

%% Find the maximum raw spill slot index across allocated vregs and mark which indices are 16B SIMD slots.
xa_be_a64_scan_raw_slots(Vregs, I, N, LocMap, SimdM, MaxIdx) ->
    case (I >= N) of
        true -> al_cons(SimdM, MaxIdx);
        false ->
            Vr = al_at(Vregs, I),
            Vid = xa_air_ra_vreg_id(Vr),
            Rep = xa_air_ra_vreg_rep(Vr),
            Loc = xa_be_a64_ra_loc(LocMap, Vid),
            case ((not (Loc =:= nil orelse Loc =:= [])) andalso al_truthy(xa_air_ra_raw_slot_p(Loc))) of
                true ->
                    Sidx = al_nth(1, Loc),
                    Nmax = case (Sidx > MaxIdx) of
                        true -> Sidx;
                        false -> MaxIdx
                    end,
                    Nsm = case (Rep =:= "simd") of
                        true -> al_put(SimdM, Sidx, true);
                        false -> SimdM
                    end,
                    xa_be_a64_scan_raw_slots(Vregs, al_wrap((I + 1)), N, LocMap, Nsm, Nmax);
                false -> xa_be_a64_scan_raw_slots(Vregs, al_wrap((I + 1)), N, LocMap, SimdM, MaxIdx)
            end
    end.

%% Detect whether any MIR vreg has `"simd"` representation so FPR moves preserve all 128 bits.
xa_be_a64_vregs_has_simd_p(Vregs, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case (xa_air_ra_vreg_rep(al_at(Vregs, I)) =:= "simd") of
            true -> true;
            false -> xa_be_a64_vregs_has_simd_p(Vregs, al_wrap((I + 1)), N)
        end
    end.

%% Partition raw spill slot indices 0..max into 16-byte SIMD slots and 8-byte scalar slots.
% -spec xa_be_a64_split_raw_slots(integer(), integer(), any(), xa_be_a64_i64_list(), xa_be_a64_i64_list()) -> {xa_be_a64_i64_list(), xa_be_a64_i64_list()}.
xa_be_a64_split_raw_slots(I, MaxIdx, SimdM, S16Acc, S8Acc) ->
    case (I > MaxIdx) of
        true -> al_cons(lists:reverse(S16Acc), lists:reverse(S8Acc));
        false -> case maps:is_key(I, SimdM) of
            true -> xa_be_a64_split_raw_slots(al_wrap((I + 1)), MaxIdx, SimdM, al_cons(I, S16Acc), S8Acc);
            false -> xa_be_a64_split_raw_slots(al_wrap((I + 1)), MaxIdx, SimdM, S16Acc, al_cons(I, S8Acc))
        end
    end.

%% Assign 16-byte-aligned negative `x29` offsets to SIMD spill slots.
% -spec xa_be_a64_map_16b_slots(xa_be_a64_i64_list(), integer(), xa_be_a64_slot_map()) -> xa_be_a64_slot_map().
xa_be_a64_map_16b_slots(Slots, BasePos, M) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> M;
        false ->
            Npos = al_wrap((BasePos + 16)),
            xa_be_a64_map_16b_slots(al_cdr(Slots), Npos, al_put(M, al_car(Slots), al_wrap((0 - Npos))))
    end.

%% Assign 8-byte negative `x29` offsets to scalar raw spill slots.
% -spec xa_be_a64_map_8b_slots(xa_be_a64_i64_list(), integer(), xa_be_a64_slot_map()) -> xa_be_a64_slot_map().
xa_be_a64_map_8b_slots(Slots, BasePos, M) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> M;
        false ->
            Npos = al_wrap((BasePos + 8)),
            xa_be_a64_map_8b_slots(al_cdr(Slots), Npos, al_put(M, al_car(Slots), al_wrap((0 - Npos))))
    end.

%% Extract callee-saved GC-root register names from RA's `saved-roots` descriptor list.
% -spec xa_be_a64_extract_root_regs(any(), xa_be_a64_str_list()) -> xa_be_a64_str_list().
xa_be_a64_extract_root_regs(SavedRoots, Acc) ->
    case (SavedRoots =:= nil orelse SavedRoots =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(SavedRoots),
            R = case (is_list(It) andalso It =/= []) of
                true -> al_cdr(It);
                false -> It
            end,
            xa_be_a64_extract_root_regs(al_cdr(SavedRoots), al_cons(R, Acc))
    end.

%% Assign 8-byte negative `x29` save offsets to a list of callee-saved register names.
% -spec xa_be_a64_map_saved_regs(xa_be_a64_str_list(), integer(), xa_be_a64_reg_off_list()) -> xa_be_a64_reg_off_list().
xa_be_a64_map_saved_regs(Regs, BasePos, Acc) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Npos = al_wrap((BasePos + 8)),
            xa_be_a64_map_saved_regs(
                al_cdr(Regs),
                Npos,
                al_cons(al_cons(al_car(Regs), al_wrap((0 - Npos))), Acc)
            )
    end.

%% Count GPR versus FP/SIMD function parameters.
% -spec xa_be_a64_count_params_kinds(any(), integer(), integer()) -> xa_be_a64_i64_pair().
xa_be_a64_count_params_kinds(Params, Gcnt, Fcnt) ->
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
                true -> xa_be_a64_count_params_kinds(al_cdr(Params), Gcnt, al_wrap((Fcnt + 1)));
                false -> xa_be_a64_count_params_kinds(al_cdr(Params), al_wrap((Gcnt + 1)), Fcnt)
            end
    end.

%% Count GPR versus FP/SIMD arguments to detect register-ABI overflow (>8 GPR or >8 FPR).
% -spec xa_be_a64_count_args_kinds(any(), integer(), integer(), any()) -> xa_be_a64_i64_pair().
xa_be_a64_count_args_kinds(Args, Gcnt, Fcnt, Valtbl) ->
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
                true -> xa_be_a64_count_args_kinds(al_cdr(Args), Gcnt, al_wrap((Fcnt + 1)), Valtbl);
                false -> xa_be_a64_count_args_kinds(al_cdr(Args), al_wrap((Gcnt + 1)), Fcnt, Valtbl)
            end
    end.

%% Scan all blocks and terminators to determine if the function makes any call (disqualifying frameless leaves).
xa_be_a64_fn_has_any_call_p(Blks, I, N) ->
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
            case (al_truthy(xa_be_a64_insts_have_call_p(Insts, 0, Ni)) orelse
                (TmOp =:= "tailcall.clo") orelse
                (TmOp =:= "tailcall.rt") orelse
                (TmOp =:= "h.catch-ret") orelse
                ((TmOp =:= "trap") andalso
                    al_pairp(xa_air_term_args(Term)) andalso
                    (al_str(xa_air_v_op_arg1(al_car(xa_air_term_args(Term)))) =:= "user"))) of
                true -> true;
                false -> xa_be_a64_fn_has_any_call_p(Blks, al_wrap((I + 1)), N)
            end
    end.

%% Check whether a block contains any `call.ext.raw` instruction.
xa_be_a64_blk_has_raw_ext_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case (al_str(xa_air_inst_op(xa_air_v_inst_at(Insts, I))) =:= "call.ext.raw") of
            true -> true;
            false -> xa_be_a64_blk_has_raw_ext_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% Check whether any block in `blks` contains `call.ext.raw`.
xa_be_a64_blks_have_raw_ext_p(Blks, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, I)),
            case al_truthy(xa_be_a64_blk_has_raw_ext_p(Insts, 0, xa_air_v_ninsts(Insts))) of
                true -> true;
                false -> xa_be_a64_blks_have_raw_ext_p(Blks, al_wrap((I + 1)), N)
            end
    end.

%% Return true when `air-fn` runs without an Alien TC (`no-tc` attr or `noguard` + `call.ext.raw`),
%% so `ret` must never touch `[x28 + 224]`.
xa_be_a64_fn_no_tc_p(AirFn) ->
    Fattrs = xa_air_fn_attrs(AirFn),
    case xa_air_v_has_attr_p(Fattrs, "no-tc") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_air_v_has_attr_p(Fattrs, "noguard")) of
                true ->
                    begin
                        Blks = xa_air_fn_blocks(AirFn),
                        xa_be_a64_blks_have_raw_ext_p(Blks, 0, xa_air_v_nblks(Blks))
                    end;
                false -> nil
            end
    end.

%% Check whether a block contains any call, allocation, write barrier, arena, catch, or memset op.
xa_be_a64_insts_have_call_p(Insts, I, N) ->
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
                false -> xa_be_a64_insts_have_call_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% Compute peak GC-rooted staging slots required by one instruction across a safepoint.
xa_be_a64_inst_stage_need(Ins) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    case ((Op =:= "call.clo") orelse (Op =:= "h.mv.call")) of
        true -> xa_be_a64_max2(0, al_wrap((xa_list_len(Args) - 1)));
        false -> case (Op =:= "call.rt") of
            true -> RtName = xa_air_v_callee_name(Args),
            case (is_list(RtName) andalso al_truthy(xa_be_a64_rt_variadic_p(RtName))) of
                true -> xa_be_a64_max2(0, al_wrap((xa_list_len(Args) - 1)));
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

%% Compute GC-rooted staging slots required by `tailcall.clo`, variadic `tailcall.rt`, or user `trap`.
xa_be_a64_term_stage_need(Term) ->
    case (Term =:= nil orelse Term =:= []) of
        true -> 0;
        false ->
            Op = al_str(xa_air_term_op(Term)),
            Args = xa_air_term_args(Term),
            case (Op =:= "tailcall.clo") of
                true -> xa_be_a64_max2(0, al_wrap((xa_list_len(Args) - 1)));
                false -> case (Op =:= "tailcall.rt") of
                    true -> RtName = xa_air_v_callee_name(Args),
                    case (is_list(RtName) andalso al_truthy(xa_be_a64_rt_variadic_p(RtName))) of
                        true -> xa_be_a64_max2(0, al_wrap((xa_list_len(Args) - 1)));
                        false -> 0
                    end;
                    false -> case (Op =:= "trap") of
                        true -> case ((is_list(Args) andalso Args =/= []) andalso
                            (al_str(xa_air_v_op_arg1(al_car(Args))) =:= "user")) of
                            true -> xa_be_a64_max2(0, al_wrap((xa_list_len(Args) - 1)));
                            false -> 0
                        end;
                        false -> 0
                    end
                end
            end
    end.

%% Compute the maximum staging slot requirement across a block's instructions.
xa_be_a64_blk_max_stage(Insts, I, N, Mx) ->
    case (I >= N) of
        true -> Mx;
        false ->
            Need = xa_be_a64_inst_stage_need(xa_air_v_inst_at(Insts, I)),
            xa_be_a64_blk_max_stage(Insts, al_wrap((I + 1)), N, xa_be_a64_max2(Mx, Need))
    end.

%% Compute the peak GC-rooted staging slot count across all blocks and terminators of a function.
xa_be_a64_fn_max_stage(Blks, I, N, Mx) ->
    case (I >= N) of
        true -> Mx;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            M1 = xa_be_a64_blk_max_stage(Insts, 0, xa_air_v_ninsts(Insts), Mx),
            M2 = xa_be_a64_term_stage_need(xa_air_blk_term(Blk)),
            xa_be_a64_fn_max_stage(Blks, al_wrap((I + 1)), N, xa_be_a64_max2(M1, M2))
    end.

%% Check whether a resolved parallel-copy move list references frame-relative scratch slots.
xa_be_a64_movs_need_tmp_p(Movs) ->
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
                        (al_car(D) =:= 'simd-tmp2'))) orelse
                ((is_list(S) andalso S =/= []) andalso
                    ((al_car(S) =:= 'scratch-slot') orelse
                        (al_car(S) =:= 'fp-tmp') orelse
                        (al_car(S) =:= 'fp-tmp2') orelse
                        (al_car(S) =:= 'simd-tmp') orelse
                        (al_car(S) =:= 'simd-tmp2'))))
        end) of
            true -> true;
            false -> xa_be_a64_movs_need_tmp_p(al_cdr(Movs))
        end
    end.

%% Check whether any RA parallel copy in the function requires frame scratch slots.
xa_be_a64_parcopies_need_tmp_p(Pcs) ->
    case (Pcs =:= nil orelse Pcs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_a64_movs_need_tmp_p(al_nth(2, al_car(Pcs)))) of
            true -> true;
            false -> xa_be_a64_parcopies_need_tmp_p(al_cdr(Pcs))
        end
    end.

%% Detect terminators (>8 GPR / >=2 FP tailcalls, jump-table switches, MV ret) that may need `x29` scratch slots.
xa_be_a64_term_may_use_tmp_p(Tm, Valtbl, Nojt) ->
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
                                Kc = xa_be_a64_count_args_kinds(al_cdr(Args), 0, 0, Valtbl),
                                ((al_car(Kc) > 8) orelse (al_cdr(Kc) >= 2))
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
                                (not al_null(xa_be_leaf_nojt_jinfo(Nojt, xa_be_a64_switch_jtbl_info(Args, Valtbl)))))) orelse
                        ((Op =:= "ret") andalso (xa_list_len(Args) > 1)))
            end
    end.

%% Check whether any block terminator in a function may require frame scratch slots (nojt: a `leaf-nojt` fn).
xa_be_a64_fn_uses_tmp_p(Blks, I, N, Valtbl, Nojt) ->
    case (I >= N) of
        true -> nil;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            case al_truthy(xa_be_a64_term_may_use_tmp_p(xa_air_blk_term(Blk), Valtbl, Nojt)) of
                true -> true;
                false -> xa_be_a64_fn_uses_tmp_p(Blks, al_wrap((I + 1)), N, Valtbl, Nojt)
            end
    end.

%% Build a lookup set of vreg ids with valid live-interval starts (filtering unused params/defs).
xa_be_a64_live_vids_map(Ivs, M) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> M;
        false ->
            Iv = al_car(Ivs),
            S = xa_air_ra_iv_start(Iv),
            xa_be_a64_live_vids_map(
                al_cdr(Ivs),
                case (S >= 0) of
                    true -> al_put(M, xa_air_ra_iv_vid(Iv), true);
                    false -> M
                end
            )
    end.

%% Single-pass scan for `(list max-stage has-call has-sw has-fp)` over all A64 blocks/instructions.
xa_be_a64_scan_blk_frame(Insts, I, N, Mx, Hc, Hfp) ->
    case (I >= N) of
        true -> [Mx, Hc, Hfp];
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_be_a64_op_str(xa_air_inst_op(Ins)),
            C0 = case (al_len(Op) > 0) of
                true -> al_at(Op, 0);
                false -> 0
            end,
            case (C0 =:= 108) of
                true -> C2 = case (al_len(Op) > 2) of
                    true -> al_at(Op, 2);
                    false -> 0
                end,
                case ((C2 =:= 97) andalso (Op =:= "l.alloc")) of
                    true -> xa_be_a64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, true, Hfp);
                    false -> case ((C2 =:= 97) andalso (Op =:= "l.alloc.fill")) of
                        true -> xa_be_a64_scan_blk_frame(Insts, al_wrap((I + 1)), N, xa_be_a64_max2(Mx, 1), true, Hfp);
                        false -> case (((C2 =:= 115) andalso (Op =:= "l.store.wb")) orelse ((C2 =:= 109) andalso (Op =:= "l.memset"))) of
                            true -> xa_be_a64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, true, Hfp);
                            false -> case ((C2 =:= 102) andalso (Op =:= "l.fp.get")) of
                                true -> xa_be_a64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, Hc, true);
                                false -> xa_be_a64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, Hc, Hfp)
                            end
                        end
                    end
                end;
                false -> case (C0 =:= 99) of
                    true -> case ((Op =:= "call") orelse
                        (Op =:= "call.u") orelse
                        (Op =:= "call.ext") orelse
                        (Op =:= "call.ext.raw")) of
                        true -> xa_be_a64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, true, Hfp);
                        false -> case (Op =:= "call.clo") of
                            true -> Need = xa_be_a64_max2(0, al_wrap((xa_list_len(xa_air_inst_args(Ins)) - 1))),
                            xa_be_a64_scan_blk_frame(Insts, al_wrap((I + 1)), N, xa_be_a64_max2(Mx, Need), true, Hfp);
                            false -> case (Op =:= "call.rt") of
                                true -> Args = xa_air_inst_args(Ins),
                                RtName = xa_air_v_callee_name(Args),
                                Need_1 = case (is_list(RtName) andalso al_truthy(xa_be_a64_rt_variadic_p(RtName))) of
                                    true -> xa_be_a64_max2(0, al_wrap((xa_list_len(Args) - 1)));
                                    false -> 0
                                end,
                                xa_be_a64_scan_blk_frame(Insts, al_wrap((I + 1)), N, xa_be_a64_max2(Mx, Need_1), true, Hfp);
                                false -> xa_be_a64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, Hc, Hfp)
                            end
                        end
                    end;
                    false -> case (C0 =:= 104) of
                        true -> case (Op =:= "h.mv.call") of
                            true -> Need_2 = xa_be_a64_max2(0, al_wrap((xa_list_len(xa_air_inst_args(Ins)) - 1))),
                            xa_be_a64_scan_blk_frame(Insts, al_wrap((I + 1)), N, xa_be_a64_max2(Mx, Need_2), true, Hfp);
                            false -> case (Op =:= "h.arena.exit") of
                                true -> Need_3 = case (xa_list_len(xa_air_inst_dsts(Ins)) > 1) of
                                    true -> xa_list_len(xa_air_inst_args(Ins));
                                    false -> 0
                                end,
                                xa_be_a64_scan_blk_frame(Insts, al_wrap((I + 1)), N, xa_be_a64_max2(Mx, Need_3), true, Hfp);
                                false -> case (Op =:= "h.clo.new") of
                                    true -> Na = xa_list_len(xa_air_inst_args(Ins)),
                                    case (Na > 1) of
                                        true -> xa_be_a64_scan_blk_frame(Insts, al_wrap((I + 1)), N, xa_be_a64_max2(Mx, Na), true, Hfp);
                                        false -> xa_be_a64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, Hc, Hfp)
                                    end;
                                    false -> case ((Op =:= "h.arena.enter") orelse (Op =:= "h.catch.enter")) of
                                        true -> xa_be_a64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, true, Hfp);
                                        false -> xa_be_a64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, Hc, Hfp)
                                    end
                                end
                            end
                        end;
                        false -> xa_be_a64_scan_blk_frame(Insts, al_wrap((I + 1)), N, Mx, Hc, Hfp)
                    end
                end
            end
    end.

%% Scan all blocks for peak staging slots, call presence, switch presence, and `l.fp.get` usage in one pass.
xa_be_a64_scan_fn_frame(Blks, I, N, Mx, Hc, Hsw, Hfp) ->
    case (I >= N) of
        true -> [Mx, Hc, Hsw, Hfp];
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            Insts = xa_air_blk_insts(Blk),
            R1 = xa_be_a64_scan_blk_frame(Insts, 0, xa_air_v_ninsts(Insts), Mx, Hc, Hfp),
            Mx1 = al_nth(0, R1),
            Hc1 = al_nth(1, R1),
            Hfp1 = al_nth(2, R1),
            Term = xa_air_blk_term(Blk),
            case (Term =:= nil orelse Term =:= []) of
                true -> xa_be_a64_scan_fn_frame(Blks, al_wrap((I + 1)), N, Mx1, Hc1, Hsw, Hfp1);
                false ->
                    TmOp = xa_be_a64_op_str(xa_air_term_op(Term)),
                    case ((TmOp =:= "tailcall.clo") orelse (TmOp =:= "tailcall.rt")) of
                        true -> Tneed = xa_be_a64_term_stage_need(Term),
                        xa_be_a64_scan_fn_frame(Blks, al_wrap((I + 1)), N, xa_be_a64_max2(Mx1, Tneed), true, Hsw, Hfp1);
                        false -> case (TmOp =:= "trap") of
                            true -> Targs = xa_air_term_args(Term),
                            UserP = ((is_list(Targs) andalso Targs =/= []) andalso
                                (xa_be_a64_op_str(xa_air_v_op_arg1(al_car(Targs))) =:= "user")),
                            Tneed_1 = case al_truthy(UserP) of
                                true -> xa_be_a64_max2(0, al_wrap((xa_list_len(Targs) - 1)));
                                false -> 0
                            end,
                            xa_be_a64_scan_fn_frame(
                                Blks,
                                al_wrap((I + 1)),
                                N,
                                xa_be_a64_max2(Mx1, Tneed_1),
                                case Hc1 of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> UserP end,
                                Hsw,
                                Hfp1
                            );
                            false -> case (TmOp =:= "h.catch-ret") of
                                true -> xa_be_a64_scan_fn_frame(Blks, al_wrap((I + 1)), N, Mx1, true, Hsw, Hfp1);
                                false -> case (TmOp =:= "switch") of
                                    true -> xa_be_a64_scan_fn_frame(Blks, al_wrap((I + 1)), N, Mx1, Hc1, true, Hfp1);
                                    false -> xa_be_a64_scan_fn_frame(Blks, al_wrap((I + 1)), N, Mx1, Hc1, Hsw, Hfp1)
                                end
                            end
                        end
                    end
            end
    end.

%% Read a vreg's allocated location from the dense RA result, or a legacy fixture map.
xa_be_a64_ra_loc(Locs, Vid) ->
    case (is_tuple(Locs) andalso element(1, Locs) =:= al_vec) of
        true -> case (Vid =:= nil orelse Vid =:= []) of
            true -> nil;
            false -> al_at(Locs, Vid)
        end;
        false -> maps:get(Vid, Locs, nil)
    end.

%% Resolve static locations once in vreg order, including nil for unallocated registers.
% local
xa_be_a64_build_xlocs(Vregs, I, N, Locs, Fr, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Vr = al_at(Vregs, I),
            Loc = xa_be_a64_ra_loc(Locs, xa_air_ra_vreg_id(Vr)),
            Xloc = case (Loc =:= nil orelse Loc =:= []) of
                true -> nil;
                false -> xa_be_a64_resolve_loc_typed(Loc, (xa_air_ra_vreg_rep(Vr) =:= "simd"), Fr)
            end,
            xa_be_a64_build_xlocs(Vregs, al_wrap((I + 1)), N, Locs, Fr, al_cons(Xloc, Acc))
    end.

%% Compute the complete 16B-aligned AArch64 stack frame layout using a precomputed `(max-stage has-call has-sw has-fp)` scan.
xa_be_a64_build_frame_with_scan(AirFn, Mfn, RaRes, VrepM, Fscan, ForceFrameP) ->
    Blks = xa_air_fn_blocks(AirFn),
    Nb = xa_air_v_nblks(Blks),
    Vregs = xa_air_ra_mfn_vregs(Mfn),
    Nv = al_len(Vregs),
    LocMap = case xa_air_ra_res_loc_vec(RaRes) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_ra_res_loc_map(RaRes)
    end,
    RaCounted = xa_air_ra_res_counted_p(RaRes),
    RaNgc = xa_air_ra_res_n_gc_slots(RaRes),
    Fscan1 = case (Fscan =:= nil orelse Fscan =:= []) of
        true -> xa_be_a64_scan_fn_frame(Blks, 0, Nb, 0, nil, nil, nil);
        false -> Fscan
    end,
    MaxStage = al_nth(0, Fscan1),
    HasCall = al_nth(1, Fscan1),
    HasSimd = xa_be_a64_vregs_has_simd_p(Vregs, 0, Nv),
    LiveM = xa_be_a64_live_vids_map(xa_air_ra_ivinfo_ivs(xa_air_ra_res_ivinfo(RaRes)), #{}),
    SavedRoots = xa_be_a64_extract_root_regs(xa_air_ra_res_saved_roots(RaRes), nil),
    SavedRawsave = xa_air_ra_res_saved_rawsave(RaRes),
    SavedFpsave = xa_air_ra_res_saved_fpsave(RaRes),
    KRoots = xa_list_len(SavedRoots),
    EffCounted = case RaCounted of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            (MaxStage > 0)
    end,
    EffNgcRa = case al_truthy(EffCounted) of
        true ->
            case al_truthy(RaCounted) of
                true -> RaNgc;
                false -> KRoots
            end;
        false -> 0
    end,
    NTot0 = case al_truthy(EffCounted) of
        true -> al_wrap((EffNgcRa + MaxStage));
        false -> 0
    end,
    NTot = case (al_truthy(EffCounted) andalso (al_mod(al_wrap((1 + NTot0)), 2) =:= 1)) of
        true -> al_wrap((NTot0 + 1));
        false -> NTot0
    end,
    StageStart = EffNgcRa,
    Rscan = xa_be_a64_scan_raw_slots(Vregs, 0, Nv, LocMap, #{}, -1),
    SimdM = al_car(Rscan),
    MaxRawIdx = xa_be_a64_plan_max_raw(xa_air_ra_res_save_plan(RaRes), al_cdr(Rscan)),
    HasRaw = (MaxRawIdx >= 0),
    ProfH = xa_air_v_get_attr(xa_air_fn_attrs(AirFn), "prof-fid"),
    ProfFid = case ((not (ProfH =:= nil orelse ProfH =:= [])) andalso is_number(al_cdr(ProfH))) of
        true -> al_cdr(ProfH);
        false -> nil
    end,
    AllocaScan = xa_air_ra_scan_allocas(AirFn),
    TotalAllocaBytes = al_car(AllocaScan),
    AllocaOffsMap = al_cdr(AllocaScan),
    HasAlloca = (TotalAllocaBytes > 0),
    IsrP = xa_air_v_has_attr_p(xa_air_fn_attrs(AirFn), "isr"),
    T2Out = xa_be_a64_tier2_out_bytes(AirFn),
    CanFramelessBase = ((not al_truthy(ForceFrameP)) andalso
        (T2Out =:= 0) andalso
        (not al_truthy(xa_be_a64_tier2_in_p(AirFn))) andalso
        (not al_truthy(EffCounted)) andalso
        (not al_truthy(IsrP)) andalso
        (not al_truthy(HasCall)) andalso
        (not al_truthy(HasSimd)) andalso
        (SavedRoots =:= nil orelse SavedRoots =:= []) andalso
        (SavedRawsave =:= nil orelse SavedRawsave =:= []) andalso
        (SavedFpsave =:= nil orelse SavedFpsave =:= []) andalso
        (not al_truthy(HasRaw)) andalso
        (ProfFid =:= nil orelse ProfFid =:= []) andalso
        (not al_truthy(HasAlloca))),
    FramelessP = case al_truthy(CanFramelessBase) of
        true ->
            ((not al_truthy(xa_be_a64_parcopies_need_tmp_p(xa_air_ra_res_parcopies(RaRes)))) andalso
                (not al_truthy(xa_be_a64_fn_uses_tmp_p(Blks, 0, Nb, xa_air_fn_valtbl(AirFn), xa_be_leaf_nojt_p(AirFn)))));
        false -> nil
    end,
    Rsplit = case al_truthy(HasRaw) of
        true -> xa_be_a64_split_raw_slots(0, MaxRawIdx, SimdM, nil, nil);
        false -> [nil]
    end,
    S16 = al_car(Rsplit),
    S8 = al_cdr(Rsplit),
    N16 = xa_list_len(S16),
    N8 = xa_list_len(S8),
    TopUsed = al_wrap((8 * al_wrap((1 + NTot)))),
    PosAfter16 = case (N16 > 0) of
        true ->
            First16 = xa_be_a64_align_up(TopUsed, 16),
            al_wrap((First16 + al_wrap((16 * N16))));
        false -> TopUsed
    end,
    Rmap0 = case (N16 > 0) of
        true -> xa_be_a64_map_16b_slots(S16, xa_be_a64_align_up(TopUsed, 16), #{});
        false -> #{}
    end,
    SavedRawRegs = case al_truthy(EffCounted) of
        true -> nil;
        false -> case al_truthy(IsrP) of
            true -> xa_append_fast(
                SavedRoots,
                [
                    "x16",
                    "x17",
                    "x1",
                    "x2",
                    "x3",
                    "x4",
                    "x5",
                    "x6",
                    "x7",
                    "x8",
                    "x9",
                    "x10",
                    "x11",
                    "x12",
                    "x13",
                    "x14",
                    "x15"
                ]
            );
            false -> SavedRoots
        end
    end,
    SavedRawOffs = xa_be_a64_map_saved_regs(SavedRawRegs, PosAfter16, nil),
    PosAfterRr = al_wrap((PosAfter16 + al_wrap((8 * xa_list_len(SavedRawRegs))))),
    SavedRawsaveOffs = xa_be_a64_map_saved_regs(SavedRawsave, PosAfterRr, nil),
    PosAfterRs = al_wrap((PosAfterRr + al_wrap((8 * xa_list_len(SavedRawsave))))),
    SavedFpsaveOffs = xa_be_a64_map_saved_regs(SavedFpsave, PosAfterRs, nil),
    PosAfterFs = al_wrap((PosAfterRs + al_wrap((8 * xa_list_len(SavedFpsave))))),
    Rmap1 = xa_be_a64_map_8b_slots(S8, PosAfterFs, Rmap0),
    PosAfter8 = al_wrap((PosAfterFs + al_wrap((8 * N8)))),
    ProfOff = case (ProfFid =:= nil orelse ProfFid =:= []) of
        true -> 0;
        false -> al_wrap((0 - al_wrap((PosAfter8 + 8))))
    end,
    PosAfterProf = case (ProfFid =:= nil orelse ProfFid =:= []) of
        true -> PosAfter8;
        false -> al_wrap((PosAfter8 + 8))
    end,
    TmpBase = xa_be_a64_align_up(PosAfterProf, 16),
    Tmp0Off = al_wrap((0 - al_wrap((TmpBase + 16)))),
    Tmp1Off = al_wrap((0 - al_wrap((TmpBase + 32)))),
    Tmp2Off = al_wrap((0 - al_wrap((TmpBase + 48)))),
    Tmp3Off = al_wrap((0 - al_wrap((TmpBase + 64)))),
    AllocaStartPos = xa_be_a64_align_up(al_wrap((TmpBase + 64)), 16),
    AllocaEndPos = xa_be_a64_align_up(al_wrap((AllocaStartPos + TotalAllocaBytes)), 16),
    AllocaBaseFpOff = case al_truthy(HasAlloca) of
        true -> al_wrap((0 - AllocaEndPos));
        false -> 0
    end,
    TotalBelow = case al_truthy(FramelessP) of
        true -> 0;
        false -> case al_truthy(HasAlloca) of
            true -> al_wrap((AllocaEndPos + T2Out));
            false -> al_wrap((xa_be_a64_align_up(al_wrap((TmpBase + 64)), 16) + T2Out))
        end
    end,
    Fr = al_vec([
        'a64-frame',
        EffCounted,
        FramelessP,
        EffNgcRa,
        MaxStage,
        NTot,
        StageStart,
        SavedRoots,
        SavedRawOffs,
        SavedRawsaveOffs,
        SavedFpsaveOffs,
        Rmap1,
        Tmp0Off,
        Tmp1Off,
        Tmp2Off,
        Tmp3Off,
        TotalBelow,
        VrepM,
        HasSimd,
        LiveM,
        ProfFid,
        ProfOff,
        AllocaBaseFpOff,
        AllocaOffsMap,
        PosAfterProf,
        nil,
        T2Out,
        xa_be_a64_csp_call_sites(AirFn, RaRes)
    ]),
    al_put(Fr, 25, xa_be_a64_build_xlocs(Vregs, 0, Nv, LocMap, Fr, nil)).

%% Compute the complete 16B-aligned AArch64 stack frame layout: counted GC area, callee-saved
%% roots/raw/FP regs, 16B SIMD + 8B raw spill offsets, tmp0..tmp3, prof slot, and l.alloca area.
xa_be_a64_build_frame_opts(AirFn, Mfn, RaRes, VrepM, ForceFrameP) ->
    xa_be_a64_build_frame_with_scan(AirFn, Mfn, RaRes, VrepM, nil, ForceFrameP).

%% Build an AArch64 frame descriptor allowing optimistic frameless leaf emission.
xa_be_a64_build_frame(AirFn, Mfn, RaRes, VrepM) ->
    xa_be_a64_build_frame_opts(AirFn, Mfn, RaRes, VrepM, nil).

%% Convert an RA location (reg name, gc-slot, raw/simd-slot, scratch/tmp) into a concrete AArch64 operand.
xa_be_a64_resolve_loc_typed(Loc, SimdP, Fr) ->
    case is_list(Loc) of
        true -> Gid = xa_be_a64_gpr_id(Loc),
        case (Gid >= 0) of
            true -> al_cons(gpr, Gid);
            false ->
                Fid = xa_be_a64_fpr_id(Loc),
                case (Fid >= 0) of
                    true -> al_cons(fpr, Fid);
                    false -> error(("Unknown A64 register: " ++ Loc))
                end
        end;
        false -> case (is_list(Loc) andalso Loc =/= []) of
            true -> Tag = al_car(Loc),
            case (Tag =:= 'gc-slot') of
                true -> al_cons(mem, al_wrap((-16 - al_wrap((8 * al_nth(1, Loc))))));
                false -> case (Tag =:= 'raw-slot') of
                    true -> Off = maps:get(al_nth(1, Loc), xa_be_a64_fr_raw_map(Fr), nil),
                    case (Off =:= nil orelse Off =:= []) of
                        true -> error(("Missing raw-slot offset: " ++ al_str(al_nth(1, Loc))));
                        false ->
                            al_cons(case al_truthy(SimdP) of
    true -> 'mem-simd';
    false -> mem
end, Off)
                    end;
                    false -> case (Tag =:= 'simd-slot') of
                        true -> Off_1 = maps:get(al_nth(1, Loc), xa_be_a64_fr_raw_map(Fr), nil),
                        case (Off_1 =:= nil orelse Off_1 =:= []) of
                            true -> error(("Missing simd-slot offset: " ++ al_str(al_nth(1, Loc))));
                            false -> al_cons('mem-simd', Off_1)
                        end;
                        false -> case (Tag =:= 'scratch-slot') of
                            true -> al_cons(mem, xa_be_a64_fr_tmp0(Fr));
                            false -> case (Tag =:= 'fp-tmp') of
                                true -> al_cons('mem-16tmp', xa_be_a64_fr_tmp0(Fr));
                                false -> case (Tag =:= 'fp-tmp2') of
                                    true -> al_cons('mem-16tmp', xa_be_a64_fr_tmp1(Fr));
                                    false -> case (Tag =:= 'simd-tmp') of
                                        true -> al_cons('mem-simd', xa_be_a64_fr_tmp0(Fr));
                                        false -> case (Tag =:= 'simd-tmp2') of
                                            true -> al_cons('mem-simd', xa_be_a64_fr_tmp1(Fr));
                                            false -> error(("Unsupported A64 loc: " ++ format_sexp(Loc)))
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end;
            false -> error(("Invalid A64 loc: " ++ format_sexp(Loc)))
        end
    end.

%% Resolve an RA location to a non-SIMD concrete AArch64 operand.
xa_be_a64_resolve_loc(Loc, Fr) ->
    xa_be_a64_resolve_loc_typed(Loc, nil, Fr).

%% Compute the `x29` byte offset for counted GC slot `s`: `-16 - 8*s` (below `[x29 - 8]` slot count).
xa_be_a64_gc_slot_off(S) ->
    al_wrap((-16 - al_wrap((8 * S)))).

%% Compute the `x29` byte offset for reusable GC staging slot `idx`.
xa_be_a64_stage_slot_off(Fr, Idx) ->
    xa_be_a64_gc_slot_off(al_wrap((xa_be_a64_fr_stage_start(Fr) + Idx))).

%% Return the lowest `x29` offset of a reverse-staged argv array so `[argv + 8*j]` increases with `j`.
xa_be_a64_stage_argv_off(Fr, Argc) ->
    xa_be_a64_gc_slot_off(al_wrap((xa_be_a64_fr_stage_start(Fr) + al_wrap((Argc - 1))))).

%% State threaded through codegen: (list acc cold-acc cmod)
%% Prepend one AArch64 IR instruction onto the hot code accumulator.
xa_be_a64_emit(Ins, St) ->
    al_cons(al_cons(Ins, al_car(St)), al_cdr(St)).

%% Prepend one AArch64 IR instruction onto the out-of-line cold code accumulator.
xa_be_a64_emit_cold(Ins, St) ->
    T1 = al_cdr(St),
    [al_car(St) | al_cons(al_cons(Ins, al_car(T1)), al_cdr(T1))].

%% Allocate a fresh numeric/local code label from `cmod` while preserving codegen accumulators.
xa_be_a64_new_lbl(Pfx, St) ->
    T1 = al_cdr(St),
    Lp = xa_cmod_label(Pfx, al_car(al_cdr(T1))),
    [al_car(Lp) | [al_car(St) | [al_car(T1) | [al_cdr(Lp)]]]].

%% Allocate a unique parallel-safe static data label carrying the module's object prefix.
xa_be_a64_new_data_lbl(Pfx, St) ->
    T1 = al_cdr(St),
    Lp = xa_cmod_next_id(al_car(al_cdr(T1))),
    Cm1 = al_cdr(Lp),
    [xa_obj_sym(Pfx, al_car(Lp), Cm1) | [al_car(St) | [al_car(T1) | [Cm1]]]].

%% Emit a 64-bit immediate load into `reg` directly onto codegen state.
xa_be_a64_emit_imm64(Reg, Val, St) ->
    al_cons(xa_be_a64_emit_imm64_onto(Reg, Val, al_car(St)), al_cdr(St)).

%% Emit `rd = rn + off` directly onto codegen state.
xa_be_a64_emit_add_off(Rd, Rn, Off, Tmp, St) ->
    al_cons(xa_be_a64_emit_add_off_onto(Rd, Rn, Off, Tmp, al_car(St)), al_cdr(St)).

%% Emit a typed load from `[rn + off]` directly onto codegen state.
xa_be_a64_emit_load_off(Wk, Rt, Rn, Off, TmpHint, St) ->
    al_cons(xa_be_a64_emit_load_off_onto(Wk, Rt, Rn, Off, TmpHint, al_car(St)), al_cdr(St)).

%% Emit a typed store to `[rn + off]` directly onto codegen state.
xa_be_a64_emit_store_off(Wk, Rt, Rn, Off, TmpHint, St) ->
    al_cons(xa_be_a64_emit_store_off_onto(Wk, Rt, Rn, Off, TmpHint, al_car(St)), al_cdr(St)).

%% Emit a logical bitmask operation (immediate or materialized via `tmp`) onto codegen state.
xa_be_a64_emit_bitm(BmOp, RrOp, Rd, Rn, Val, Tmp, St) ->
    al_cons(xa_be_a64_emit_bitm_op_onto(BmOp, RrOp, Rd, Rn, Val, Tmp, al_car(St)), al_cdr(St)).

%% Extract the GPR number (0..30) from a resolved operand, or -1 if memory/FPR.
xa_be_a64_op_gpr_id(Xloc) ->
    case ((is_list(Xloc) andalso Xloc =/= []) andalso (al_car(Xloc) =:= gpr)) of
        true -> al_cdr(Xloc);
        false -> -1
    end.

%% Extract the FPR/SIMD register number (0..31) from a resolved operand, or -1 if memory/GPR.
xa_be_a64_op_fpr_id(Xloc) ->
    case ((is_list(Xloc) andalso Xloc =/= []) andalso (al_car(Xloc) =:= fpr)) of
        true -> al_cdr(Xloc);
        false -> -1
    end.

%% Return the first candidate register id not in the forbidden list (defaulting to x8).
% -spec xa_be_a64_pick_temp_loop(xa_be_a64_i64_list(), xa_be_a64_i64_list()) -> integer().
xa_be_a64_pick_temp_loop(Cands, Forbid) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> 8;
        false -> case al_truthy(xa_be_a64_in_list_p(al_car(Cands), Forbid)) of
            true -> xa_be_a64_pick_temp_loop(al_cdr(Cands), Forbid);
            false -> al_car(Cands)
        end
    end.

%% Scratch temps from caller-saved x8..x15, x0..x7 (never x16/x17/x18/x26..x31)
% -spec xa_be_a64_pick_gpr_temp(xa_be_a64_i64_list()) -> integer().
xa_be_a64_pick_gpr_temp(Forbid) ->
    xa_be_a64_pick_temp_loop([11, 12, 13, 14, 15, 8, 9, 10, 0, 1, 2, 3, 4, 5, 6, 7], Forbid).

%% Pick a temporary caller-saved FPR outside the forbidden list (preferring d29..d22, never d30/d31).
% -spec xa_be_a64_pick_fpr_temp(xa_be_a64_i64_list()) -> integer().
xa_be_a64_pick_fpr_temp(Forbid) ->
    xa_be_a64_pick_temp_loop([29, 28, 27, 26, 25, 24, 23, 22, 0, 1, 2, 3, 4, 5], Forbid).

%% Load a resolved GPR, any `x29`-relative slot (8 bytes, the low lane of a 16-byte `mem-simd`/`mem-16tmp` slot such as
%% a parcopy FP cycle temp), or FPR operand into GPR `reg`; a dead (nil) location is a no-op, anything else fails closed.
xa_be_a64_load_gpr(Xloc, Reg, St) ->
    Tag = al_car(Xloc),
    Val = al_cdr(Xloc),
    case (Tag =:= gpr) of
        true -> case (Val =:= Reg) of
            true -> St;
            false -> xa_be_a64_emit(['mov-rr', Reg, Val], St)
        end;
        false -> case ((Tag =:= mem) orelse (Tag =:= 'mem-simd') orelse (Tag =:= 'mem-16tmp')) of
            true -> xa_be_a64_emit_load_off(
                x,
                Reg,
                29,
                Val,
                case (Reg =:= 17) of
                    true -> 16;
                    false -> 17
                end,
                St
            );
            false -> case (Tag =:= fpr) of
                true -> xa_be_a64_emit(['fmov-xd', Reg, Val], St);
                false -> case (Tag =:= nil orelse Tag =:= []) of
                    true -> St;
                    false -> error(("a64: GPR load from unsupported location " ++ format_sexp(Xloc)))
                end
            end
        end
    end.

%% Store GPR `reg` into a resolved GPR, any `x29`-relative slot (8 bytes, including `mem-simd`/`mem-16tmp`), or FPR,
%% preserving `x16` via a temporary stack push if storing `x17` to a deep frame offset; nil is a no-op, else fail closed.
xa_be_a64_store_gpr(Xloc, Reg, St) ->
    Tag = al_car(Xloc),
    Val = al_cdr(Xloc),
    case (Tag =:= gpr) of
        true -> case (Val =:= Reg) of
            true -> St;
            false -> xa_be_a64_emit(['mov-rr', Val, Reg], St)
        end;
        false -> case ((Tag =:= mem) orelse (Tag =:= 'mem-simd') orelse (Tag =:= 'mem-16tmp')) of
            true -> case ((Reg =:= 17) andalso (not al_truthy(xa_be_a64_off_direct_p(Val, 8)))) of
                true ->
                    _Th1 = St,
                    _Th2 = xa_be_a64_emit(['sub-i', 31, 31, 16], _Th1),
                    _Th3 = xa_be_a64_emit(['str-x', 16, 31, 0], _Th2),
                    _Th4 = xa_be_a64_emit_add_off(16, 29, Val, 16, _Th3),
                    _Th5 = xa_be_a64_emit(['str-x', 17, 16, 0], _Th4),
                    _Th6 = xa_be_a64_emit(['ldr-x', 16, 31, 0], _Th5),
                    xa_be_a64_emit(['add-i', 31, 31, 16], _Th6);
                false ->
                    xa_be_a64_emit_store_off(
                        x,
                        Reg,
                        29,
                        Val,
                        case (Reg =:= 17) of
                            true -> 16;
                            false -> 17
                        end,
                        St
                    )
            end;
            false -> case (Tag =:= fpr) of
                true -> xa_be_a64_emit(['fmov-dx', Val, Reg], St);
                false -> case (Tag =:= nil orelse Tag =:= []) of
                    true -> St;
                    false -> error(("a64: GPR store to unsupported location " ++ format_sexp(Xloc)))
                end
            end
        end
    end.

%% Load a resolved operand into FPR `freg`; FPR->FPR copies keep all 128 bits (`v-mov`) when SIMD is active. A dead
%% (nil) location is a no-op and any unknown location fails closed.
xa_be_a64_load_fpr(Xloc, Freg, Fr, St) ->
    Tag = al_car(Xloc),
    Val = al_cdr(Xloc),
    case (Tag =:= fpr) of
        true -> case (Val =:= Freg) of
            true -> St;
            false -> case al_truthy(xa_be_a64_fr_has_simd(Fr)) of
                true -> xa_be_a64_emit(['v-mov', Freg, Val], St);
                false -> xa_be_a64_emit(['fmov-dd', Freg, Val], St)
            end
        end;
        false -> case (Tag =:= mem) of
            true -> xa_be_a64_emit_load_off(d, Freg, 29, Val, 17, St);
            false -> case ((Tag =:= 'mem-simd') orelse (Tag =:= 'mem-16tmp')) of
                true -> xa_be_a64_emit_load_off(q, Freg, 29, Val, 17, St);
                false -> case (Tag =:= gpr) of
                    true -> xa_be_a64_emit(['fmov-dx', Freg, Val], St);
                    false -> case (Tag =:= nil orelse Tag =:= []) of
                        true -> St;
                        false -> error(("a64: FPR load from unsupported location " ++ format_sexp(Xloc)))
                    end
                end
            end
        end
    end.

%% Save an FPR to `[base + off]` using 16B `str-q`/`stur-q` when SIMD is active, else 8B `str-d`/`stur-d`.
xa_be_a64_fpr_save_st(Fr, Base, Off, Freg, St) ->
    xa_be_a64_emit_store_off(
        case al_truthy(xa_be_a64_fr_has_simd(Fr)) of
            true -> q;
            false -> d
        end,
        Freg,
        Base,
        Off,
        17,
        St
    ).

%% Restore an FPR from `[base + off]` using 16B `ldr-q`/`ldur-q` when SIMD is active, else 8B `ldr-d`/`ldur-d`.
xa_be_a64_fpr_rest_st(Fr, Freg, Base, Off, St) ->
    xa_be_a64_emit_load_off(
        case al_truthy(xa_be_a64_fr_has_simd(Fr)) of
            true -> q;
            false -> d
        end,
        Freg,
        Base,
        Off,
        17,
        St
    ).

%% Store FPR `freg` into a resolved destination, preserving full 128-bit lanes when SIMD is active. A dead (nil)
%% location is a no-op and any unknown location fails closed.
xa_be_a64_store_fpr(Xloc, Freg, Fr, St) ->
    Tag = al_car(Xloc),
    Val = al_cdr(Xloc),
    case (Tag =:= fpr) of
        true -> case (Val =:= Freg) of
            true -> St;
            false -> case al_truthy(xa_be_a64_fr_has_simd(Fr)) of
                true -> xa_be_a64_emit(['v-mov', Val, Freg], St);
                false -> xa_be_a64_emit(['fmov-dd', Val, Freg], St)
            end
        end;
        false -> case (Tag =:= mem) of
            true -> xa_be_a64_emit_store_off(d, Freg, 29, Val, 17, St);
            false -> case ((Tag =:= 'mem-simd') orelse (Tag =:= 'mem-16tmp')) of
                true -> xa_be_a64_emit_store_off(q, Freg, 29, Val, 17, St);
                false -> case (Tag =:= gpr) of
                    true -> xa_be_a64_emit(['fmov-xd', Val, Freg], St);
                    false -> case (Tag =:= nil orelse Tag =:= []) of
                        true -> St;
                        false -> error(("a64: FPR store to unsupported location " ++ format_sexp(Xloc)))
                    end
                end
            end
        end
    end.

%% Never clobbers x16 (parcopy cycle temp)!
%% Emit a move between any two resolved AArch64 locations (routing mem-to-mem via x17 or q30)
%% while strictly preserving parcopy cycle temporary `x16`.
xa_be_a64_mov_xloc(DstXloc, SrcXloc, Fr, St) ->
    case (DstXloc =:= SrcXloc) of
        true -> St;
        false ->
            Dt = al_car(DstXloc),
            Dv = al_cdr(DstXloc),
            ST = al_car(SrcXloc),
            Sv = al_cdr(SrcXloc),
            case (Dt =:= gpr) of
                true -> xa_be_a64_load_gpr(SrcXloc, Dv, St);
                false -> case (ST =:= gpr) of
                    true -> xa_be_a64_store_gpr(DstXloc, Sv, St);
                    false -> case (Dt =:= fpr) of
                        true -> xa_be_a64_load_fpr(SrcXloc, Dv, Fr, St);
                        false -> case (ST =:= fpr) of
                            true -> xa_be_a64_store_fpr(DstXloc, Sv, Fr, St);
                            false -> case (((Dt =:= 'mem-simd') orelse (Dt =:= 'mem-16tmp')) andalso
                                ((ST =:= 'mem-simd') orelse (ST =:= 'mem-16tmp'))) of
                                true -> case (al_truthy(xa_be_a64_off_direct_p(Sv, 16)) andalso al_truthy(xa_be_a64_off_direct_p(Dv, 16))) of
                                    true ->
                                        _Th1 = St,
                                        _Th2 = xa_be_a64_emit_load_off(q, 30, 29, Sv, 17, _Th1),
                                        xa_be_a64_emit_store_off(q, 30, 29, Dv, 17, _Th2);
                                    false ->
                                        _Th1_1 = St,
                                        _Th2_1 = xa_be_a64_emit(['sub-i', 31, 31, 16], _Th1_1),
                                        _Th3 = xa_be_a64_emit(['str-x', 16, 31, 0], _Th2_1),
                                        _Th4 = xa_be_a64_emit_load_off(q, 30, 29, Sv, 17, _Th3),
                                        _Th5 = xa_be_a64_emit_store_off(q, 30, 29, Dv, 17, _Th4),
                                        _Th6 = xa_be_a64_emit(['ldr-x', 16, 31, 0], _Th5),
                                        xa_be_a64_emit(['add-i', 31, 31, 16], _Th6)
                                end;
                                false -> St1 = xa_be_a64_emit_load_off(x, 17, 29, Sv, 17, St),
                                case al_truthy(xa_be_a64_off_direct_p(Dv, 8)) of
                                    true -> xa_be_a64_emit_store_off(x, 17, 29, Dv, 17, St1);
                                    false ->
                                        _Th1_2 = St1,
                                        _Th2_2 = xa_be_a64_emit(['sub-i', 31, 31, 16], _Th1_2),
                                        _Th3_1 = xa_be_a64_emit(['str-x', 16, 31, 0], _Th2_2),
                                        _Th4_1 = xa_be_a64_emit_add_off(16, 29, Dv, 16, _Th3_1),
                                        _Th5_1 = xa_be_a64_emit(['str-x', 17, 16, 0], _Th4_1),
                                        _Th6_1 = xa_be_a64_emit(['ldr-x', 16, 31, 0], _Th5_1),
                                        xa_be_a64_emit(['add-i', 31, 31, 16], _Th6_1)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Fast O(1) resolver for 0- and 1-move parallel copies, delegating 2+ moves to `xa-air-ra-resolve-parcopy`.
xa_be_a64_resolve_parcopy_fast(Pairs) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Pairs)) of
            true -> P = al_car(Pairs),
            case (al_car(P) =:= al_cdr(P)) of
                true -> nil;
                false -> [[mov, al_car(P), al_cdr(P)]]
            end;
            false -> xa_air_ra_resolve_parcopy(Pairs, "x16")
        end
    end.

%% Lower a cycle-free RA parallel-copy move list into AArch64 instructions.
xa_be_a64_emit_parcopy_movs(Movs, Fr, St) ->
    case (Movs =:= nil orelse Movs =:= []) of
        true -> St;
        false ->
            M = al_car(Movs),
            Dloc = xa_be_a64_resolve_loc(al_nth(1, M), Fr),
            Sloc = xa_be_a64_resolve_loc(al_nth(2, M), Fr),
            xa_be_a64_emit_parcopy_movs(al_cdr(Movs), Fr, xa_be_a64_mov_xloc(Dloc, Sloc, Fr, St))
    end.

%% Emit an 8B-aligned immutable f64 heap box (header 4312 + bits) in `.data` and load its tag-5 pointer.
xa_be_a64_emit_static_f64_box(Bits, Reg, St) ->
    Lp = xa_be_a64_new_data_lbl("xba_df64_", St),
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
    xa_be_a64_emit(['adr-lbl-add', Reg, Lbl, 5], _Th2_1).

%% Append a raw string .data record: 8-aligned label, the bytes, then 1..8 NULs so it stays NUL-terminated AND ends
%% 8-aligned. Records after it assume an aligned start (a static closure at an odd address tags as 5, "Not callable").
xa_be_a64_emit_raw_str_data(Lbl, Payload, Cm) ->
    N = al_len(Payload),
    _Th1 = Cm,
    _Th2 = xa_cmod_emit_data([50], _Th1),
    _Th3 = xa_cmod_emit_data([0, Lbl], _Th2),
    _Th4 = xa_cmod_emit_data([48, Payload], _Th3),
    xa_cmod_emit_data([49, (xa_be_a64_align_up((N + 1), 8) - N)], _Th4).

%% Self-test helper: a (data "rs" "raw" s) operand of every length n..0, materialized by xa-be-a64-load-const-reg and laid
%% out by the AArch64 data pipeline from an odd offset, must get an 8-aligned label and >= 1 NUL, and end 8-aligned.
xa_be_a64_raw_str_align_ok_p(N) ->
    case (N < 0) of
        true -> true;
        false ->
            Dm = xa_sb_put("rs", ["raw", al_sub("0123456789abcdefghijklmnopqrstuvwxyz", 0, N)], #{}),
            St = xa_be_a64_load_const_reg(['imm-data', "rs"], 0, nil, Dm, [nil, nil, xa_cmod_new()]),
            Forms = xa_be_a64_x86data_to_a64_loop(lists:reverse(xa_cmod_xcmdata(al_nth(2, St))), nil),
            Lay = xa_be_a64_layout_loop(Forms, 3, 0, nil, #{}),
            Li = al_nth(1, Forms),
            case ((al_car(Li) =:= lbl) andalso
                (xa_be_a64_lookup_lbl(al_nth(1, Li), al_cdr(Lay), nil) == 8) andalso
                (al_car(Lay) == (8 + xa_be_a64_align_up((N + 1), 8)))) of
                true -> xa_be_a64_raw_str_align_ok_p((N - 1));
                false -> nil
            end
    end.

%% Self-test helper: an xa-rt-data-bclo static closure record, converted and laid out like AArch64 .data from an odd
%% offset, must self-align to 8 (its tagged value is address + 4) and span exactly 40 bytes.
xa_be_a64_bclo_align_ok_p() ->
    Lay = xa_be_a64_layout_loop(
        xa_be_a64_x86data_to_a64_loop(lists:reverse(xa_rt_data_bclo("c", "f", 1, nil)), nil),
        3,
        0,
        nil,
        #{}
    ),
    ((xa_be_a64_lookup_lbl("c", al_cdr(Lay), nil) == 8) andalso (al_car(Lay) == 48)).

%% Pack a list of bytes little-endian into 64-bit data words in the module data section.
xa_be_a64_emit_byte_list_data(Xs, Cm) ->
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
            Qw = xa_be_a64_u64_to_i64((Lo32 + (Hi32 * 4294967296))),
            xa_be_a64_emit_byte_list_data(Rest, xa_cmod_emit_data([46, Qw], Cm))
    end.

%% Emit a sequence of 64-bit integer words into the module data section.
xa_be_a64_emit_i64_list_data(Xs, Cm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Cm;
        false -> xa_be_a64_emit_i64_list_data(al_cdr(Xs), xa_cmod_emit_data([46, al_car(Xs)], Cm))
    end.

%% Pack pairs of 32-bit integers little-endian into 64-bit words in the module data section.
xa_be_a64_emit_i32_list_data(Xs, Cm) ->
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
            Qw = xa_be_a64_u64_to_i64((W0 + (W1 * 4294967296))),
            xa_be_a64_emit_i32_list_data(Rest, xa_cmod_emit_data([46, Qw], Cm))
    end.

%% Load constant operand into GPR `reg` (reg != x17 if cmod load/adr needed)
xa_be_a64_load_const_reg(Op, Reg, BoxIntP, DataMap, St) ->
    Tag = xa_air_v_op_tag(Op),
    A1 = xa_air_v_op_arg1(Op),
    case (Tag =:= 'imm-nil') of
        true -> xa_be_a64_emit([movz, Reg, 7, 0], St);
        false -> case (Tag =:= 'imm-t') of
            true -> xa_be_a64_emit(['adr-ldr-x', Reg, "rt_val_t"], St);
            false -> case (Tag =:= 'imm-i') of
                true -> case al_truthy(BoxIntP) of
                    true ->
                        case al_truthy(xa_be_a64_fixnum_fits(A1)) of
                            true -> xa_be_a64_emit_imm64(Reg, (A1 * 8), St);
                            false ->
                                Pair = xa_cmod_intern_big(al_str(A1), al_nth(2, St)),
                                Lbl = xa_obj_sym("xbig_", al_car(Pair), al_cdr(Pair)),
                                St1 = [al_nth(0, St), al_nth(1, St), al_cdr(Pair)],
                                xa_be_a64_emit(['adr-ldr-x', Reg, Lbl], St1)
                        end;
                    false -> xa_be_a64_emit_imm64(Reg, A1, St)
                end;
                false -> case (Tag =:= 'imm-sym') of
                    true -> Low = string:lowercase(A1),
                    case (Low =:= "t") of
                        true -> xa_be_a64_emit(['adr-ldr-x', Reg, "rt_val_t"], St);
                        false ->
                            Pair_1 = xa_cmod_intern_sym(Low, al_nth(2, St)),
                            Lbl_1 = xa_obj_sym("xsym_", al_car(Pair_1), al_cdr(Pair_1)),
                            St1_1 = [al_nth(0, St), al_nth(1, St), al_cdr(Pair_1)],
                            xa_be_a64_emit(['adr-ldr-x', Reg, Lbl_1], St1_1)
                    end;
                    false -> case (Tag =:= 'imm-str') of
                        true -> case (al_len(A1) =:= 0) of
                            true -> xa_be_a64_emit(['adr-ldr-x', Reg, "rt_val_empty_str"], St);
                            false ->
                                Pair_2 = xa_cmod_intern_str(A1, al_nth(2, St)),
                                Lbl_2 = xa_obj_sym("xstr_", al_car(Pair_2), al_cdr(Pair_2)),
                                St1_2 = [al_nth(0, St), al_nth(1, St), al_cdr(Pair_2)],
                                xa_be_a64_emit(['adr-lbl-add', Reg, Lbl_2, 2], St1_2)
                        end;
                        false -> case (Tag =:= 'imm-f') of
                            true -> Spbits = xa_be_a64_float_special_bits(A1),
                            case (not (Spbits =:= nil orelse Spbits =:= [])) of
                                true -> case al_truthy(BoxIntP) of
                                    true -> xa_be_a64_emit_static_f64_box(Spbits, Reg, St);
                                    false -> xa_be_a64_emit_imm64(Reg, Spbits, St)
                                end;
                                false -> case al_truthy(xa_air_hex_imm_p(A1)) of
                                    true -> Hbits = xa_be_a64_parse_hex_i64(A1),
                                    case al_truthy(BoxIntP) of
                                        true -> xa_be_a64_emit_static_f64_box(Hbits, Reg, St);
                                        false -> xa_be_a64_emit_imm64(Reg, Hbits, St)
                                    end;
                                    false -> Bits = xa_be_a64_f64_to_bits(al_f64(A1)),
                                    case al_truthy(BoxIntP) of
                                        true -> xa_be_a64_emit_static_f64_box(Bits, Reg, St);
                                        false -> xa_be_a64_emit_imm64(Reg, Bits, St)
                                    end
                                end
                            end;
                            false -> case (Tag =:= 'imm-data') of
                                true -> Entry = case (DataMap =:= nil orelse DataMap =:= []) of
                                    true -> nil;
                                    false -> maps:get(A1, DataMap, nil)
                                end,
                                case (Entry =:= nil orelse Entry =:= []) of
                                    true -> xa_be_a64_emit([movz, Reg, 7, 0], St);
                                    false ->
                                        Kind = al_nth(0, Entry),
                                        Payload = al_nth(1, Entry),
                                        case (Kind =:= "string") of
                                            true -> xa_be_a64_load_const_reg(['imm-str', Payload], Reg, BoxIntP, DataMap, St);
                                            false -> case (Kind =:= "bytes") of
                                                true -> case is_list(Payload) of
                                                    true -> xa_be_a64_load_const_reg(['imm-str', Payload], Reg, BoxIntP, DataMap, St);
                                                    false ->
                                                        Lp = xa_be_a64_new_data_lbl("xba_db_", St),
                                                        Lbl_3 = al_car(Lp),
                                                        St1_3 = al_cdr(Lp),
                                                        Bs = xa_be_a64_vec_to_list(Payload),
                                                        N = xa_list_len(Bs),
                                                        Aligned = xa_be_a64_align_up((17 + N), 8),
                                                        Hdr = (16 + (Aligned * 256)),
                                                        Cm0 = begin
                                                            _Th1 = al_nth(2, St1_3),
                                                            _Th2 = xa_cmod_emit_data([50], _Th1),
                                                            _Th3 = xa_cmod_emit_data([0, Lbl_3], _Th2),
                                                            _Th4 = xa_cmod_emit_data([46, Hdr], _Th3),
                                                            _Th5 = xa_cmod_emit_data([46, N], _Th4),
                                                            xa_be_a64_emit_byte_list_data(Bs, _Th5)
                                                        end,
                                                        Cm1 = case (al_mod(N, 8) =:= 0) of
                                                            true -> xa_cmod_emit_data([46, 0], Cm0);
                                                            false -> Cm0
                                                        end,
                                                        xa_be_a64_emit(['adr-lbl-add', Reg, Lbl_3, 2], [al_nth(0, St1_3), al_nth(1, St1_3), Cm1])
                                                end;
                                                false -> case (Kind =:= "raw") of
                                                    true -> case is_number(Payload) of
                                                        true -> xa_be_a64_emit_imm64(Reg, Payload, St);
                                                        false -> case is_list(Payload) of
                                                            true -> Lp_1 = xa_be_a64_new_data_lbl("xba_dr_", St),
                                                            Lbl_4 = al_car(Lp_1),
                                                            St1_4 = al_cdr(Lp_1),
                                                            Cm1_1 = xa_be_a64_emit_raw_str_data(Lbl_4, Payload, al_nth(2, St1_4)),
                                                            xa_be_a64_emit(['adr-lbl', Reg, Lbl_4], [al_nth(0, St1_4), al_nth(1, St1_4), Cm1_1]);
                                                            false -> case ((is_list(Payload) andalso Payload =/= []) orelse
                                                                (is_tuple(Payload) andalso element(1, Payload) =:= al_vec)) of
                                                                true -> Lp_2 = xa_be_a64_new_data_lbl("xba_dr_", St),
                                                                Lbl_5 = al_car(Lp_2),
                                                                St1_5 = al_cdr(Lp_2),
                                                                Bs_1 = xa_be_a64_vec_to_list(Payload),
                                                                Cm1_2 = xa_be_a64_emit_byte_list_data(
                                                                    Bs_1,
                                                                    xa_cmod_emit_data([0, Lbl_5], xa_cmod_emit_data([50], al_nth(2, St1_5)))
                                                                ),
                                                                xa_be_a64_emit(['adr-lbl', Reg, Lbl_5], [al_nth(0, St1_5), al_nth(1, St1_5), Cm1_2]);
                                                                false -> xa_be_a64_emit([movz, Reg, 0, 0], St)
                                                            end
                                                        end
                                                    end;
                                                    false -> case (Kind =:= "symbol") of
                                                        true -> xa_be_a64_load_const_reg(['imm-sym', al_str(Payload)], Reg, BoxIntP, DataMap, St);
                                                        false -> case (Kind =:= "bigint") of
                                                            true -> Dec = case is_list(Payload) of
                                                                true -> Payload;
                                                                false -> al_str(Payload)
                                                            end,
                                                            Pair_3 = xa_cmod_intern_big(Dec, al_nth(2, St)),
                                                            Lbl_6 = xa_obj_sym("xbig_", al_car(Pair_3), al_cdr(Pair_3)),
                                                            St1_6 = [al_nth(0, St), al_nth(1, St), al_cdr(Pair_3)],
                                                            xa_be_a64_emit(['adr-ldr-x', Reg, Lbl_6], St1_6);
                                                            false -> case (Kind =:= "f64") of
                                                                true -> S = case is_float(Payload) of
                                                                    true -> al_str(Payload);
                                                                    false -> al_str(Payload)
                                                                end,
                                                                case (al_truthy(BoxIntP) andalso is_float(Payload) andalso al_null(xa_be_a64_float_special_bits(S))) of
                                                                    true ->
                                                                        Pair_4 = xa_be_a64_data_quote(Kind, A1, Payload, al_nth(2, St)),
                                                                        Lbl_7 = xa_obj_sym("xq_", al_car(Pair_4), al_cdr(Pair_4)),
                                                                        St1_7 = [al_nth(0, St), al_nth(1, St), al_cdr(Pair_4)],
                                                                        xa_be_a64_emit(['adr-ldr-x', Reg, Lbl_7], St1_7);
                                                                    false -> xa_be_a64_load_const_reg(['imm-f', S], Reg, BoxIntP, DataMap, St)
                                                                end;
                                                                false -> case ((Kind =:= "u8-vec") orelse (Kind =:= "i32-vec") orelse (Kind =:= "i64-vec")) of
                                                                    true -> Lp_3 = xa_be_a64_new_data_lbl("xba_dtv_", St),
                                                                    Lbl_8 = al_car(Lp_3),
                                                                    St1_8 = al_cdr(Lp_3),
                                                                    Xs = case (Payload =:= nil orelse Payload =:= []) of
                                                                        true -> nil;
                                                                        false -> xa_be_a64_vec_to_list(Payload)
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
                                                                    Aligned_1 = xa_be_a64_align_up((16 + (N_1 * Eb)), 8),
                                                                    Hdr_1 = (Knum + (Aligned_1 * 256)),
                                                                    Cm1_3 = begin
                                                                        _Th1_1 = al_nth(2, St1_8),
                                                                        _Th2_1 = xa_cmod_emit_data([50], _Th1_1),
                                                                        _Th3_1 = xa_cmod_emit_data([0, Lbl_8], _Th2_1),
                                                                        _Th4_1 = xa_cmod_emit_data([46, Hdr_1], _Th3_1),
                                                                        xa_cmod_emit_data([46, N_1], _Th4_1)
                                                                    end,
                                                                    _Th1_2 = case (Kind =:= "u8-vec") of
                                                                        true -> xa_be_a64_emit_byte_list_data(Xs, Cm1_3);
                                                                        false -> case (Kind =:= "i32-vec") of
                                                                            true -> xa_be_a64_emit_i32_list_data(Xs, Cm1_3);
                                                                            false -> xa_be_a64_emit_i64_list_data(Xs, Cm1_3)
                                                                        end
                                                                    end,
                                                                    _Th2_2 = [al_nth(0, St1_8), al_nth(1, St1_8), _Th1_2],
                                                                    xa_be_a64_emit(['adr-lbl-add', Reg, Lbl_8, 5], _Th2_2);
                                                                    false -> case ((Kind =:= "pair") orelse (Kind =:= "vec") orelse (Kind =:= "map")) of
                                                                        true -> Cm = al_nth(2, St),
                                                                        Pair_5 = xa_be_a64_data_quote(Kind, A1, Payload, Cm),
                                                                        Lbl_9 = xa_obj_sym("xq_", al_car(Pair_5), al_cdr(Pair_5)),
                                                                        St1_9 = [al_nth(0, St), al_nth(1, St), al_cdr(Pair_5)],
                                                                        xa_be_a64_emit(['adr-ldr-x', Reg, Lbl_9], St1_9);
                                                                        false -> xa_be_a64_emit([movz, Reg, 7, 0], St)
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                end;
                                false -> xa_be_a64_emit([movz, Reg, 7, 0], St)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Look up an AIR vreg's concrete AArch64 operand by id, preserving missing-vreg diagnostics.
xa_be_a64_vreg_loc(Vname, LocMap, Vmap, Fr) ->
    Vid = xa_air_ra_vmap_get(Vmap, Vname),
    case (Vid =:= nil orelse Vid =:= []) of
        true -> error(("Unknown AIR vreg: " ++ Vname));
        false ->
            Tbl = al_at(Fr, 25),
            Xloc = case (is_tuple(Tbl) andalso element(1, Tbl) =:= al_vec) of
                true -> al_at(Tbl, Vid);
                false -> maps:get(Vname, Tbl, nil)
            end,
            case (not (Xloc =:= nil orelse Xloc =:= [])) of
                true -> Xloc;
                false ->
                    Loc = xa_be_a64_ra_loc(LocMap, Vid),
                    case (Loc =:= nil orelse Loc =:= []) of
                        true -> error(("Unallocated AIR vreg: " ++ Vname));
                        false -> xa_be_a64_resolve_loc_typed(Loc, (xa_air_ra_vrep_get(xa_be_a64_fr_vrep_m(Fr), Vid) =:= "simd"), Fr)
                    end
            end
    end.

%% Load either a vreg or a constant AIR operand into target GPR `reg`.
xa_be_a64_load_op_gpr(Op, Reg, LocMap, Vmap, Fr, BoxIntP, DataMap, St) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true -> xa_be_a64_load_gpr(xa_be_a64_vreg_loc(xa_air_v_op_arg1(Op), LocMap, Vmap, Fr), Reg, St);
        false -> xa_be_a64_load_const_reg(Op, Reg, BoxIntP, DataMap, St)
    end.

%% Load a vreg or constant AIR operand into FPR `freg`; f64 immediates take the shortest `movi`/`fmov #imm`/pool form and
%% other constants are staged through `tmp-gpr` (see `xa-be-a64-load-const-fpr`).
xa_be_a64_load_op_fpr_with_tmp(Op, Freg, TmpGpr, LocMap, Vmap, Fr, DataMap, St) ->
    Tag = xa_air_v_op_tag(Op),
    case (Tag =:= var) of
        true -> xa_be_a64_load_fpr(xa_be_a64_vreg_loc(xa_air_v_op_arg1(Op), LocMap, Vmap, Fr), Freg, Fr, St);
        false -> xa_be_a64_load_const_fpr(Op, Freg, TmpGpr, DataMap, St)
    end.

%% Load a vreg or constant AIR operand into FPR `freg` using default scratch `x16`.
xa_be_a64_load_op_fpr(Op, Freg, LocMap, Vmap, Fr, DataMap, St) ->
    xa_be_a64_load_op_fpr_with_tmp(Op, Freg, 16, LocMap, Vmap, Fr, DataMap, St).

%% Materialize a constant AIR operand into a GPR or memory destination (routing mem stores through `x16`).
xa_be_a64_store_const_xloc(DstXloc, Op, BoxIntP, DataMap, St) ->
    case (al_car(DstXloc) =:= gpr) of
        true -> xa_be_a64_load_const_reg(Op, al_cdr(DstXloc), BoxIntP, DataMap, St);
        false ->
            _Th1 = St,
            _Th2 = xa_be_a64_load_const_reg(Op, 16, BoxIntP, DataMap, _Th1),
            xa_be_a64_store_gpr(DstXloc, 16, _Th2)
    end.

%% Move any AIR operand (vreg or constant) into any resolved AArch64 destination.
xa_be_a64_move_op_to_xloc(DstXloc, Op, LocMap, Vmap, Fr, BoxIntP, DataMap, St) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true -> Sloc = xa_be_a64_vreg_loc(xa_air_v_op_arg1(Op), LocMap, Vmap, Fr),
        xa_be_a64_mov_xloc(DstXloc, Sloc, Fr, St);
        false -> case (al_car(DstXloc) =:= fpr) of
            true -> xa_be_a64_load_op_fpr(Op, al_cdr(DstXloc), LocMap, Vmap, Fr, DataMap, St);
            false -> xa_be_a64_store_const_xloc(DstXloc, Op, BoxIntP, DataMap, St)
        end
    end.

%% Classify an AIR-L opcode's fixed AArch64 input register constraint family (0 none, 1 memcpy/memset, 2 l.sys).
xa_be_a64_mir_use_kind(Opstr) ->
    N = al_len(Opstr),
    case ((N < 5) orelse (not (al_at(Opstr, 0) =:= 108))) of
        true -> 0;
        false ->
            case al_at(Opstr, 2) of
                109 -> case ((Opstr =:= "l.memcpy") orelse (Opstr =:= "l.memset")) of
                    true -> 1;
                    false -> 0
                end;
                115 -> case (Opstr =:= "l.sys") of
                    true -> 2;
                    false -> 0
                end;
                _ -> 0
            end
    end.

%% Bundle per-instruction AArch64 RA use-constraint parameters (op name, arg/ret regs, FP regs, call flag).
xa_be_a64_mir_mk_use_cfg(Opstr, Target, FixedCallP, RetP, Lay) ->
    Ukind = case al_truthy(FixedCallP) of
        true -> 0;
        false -> xa_be_a64_mir_use_kind(Opstr)
    end,
    ArgRegs = case al_truthy(FixedCallP) of
        true ->
            case al_truthy(RetP) of
                true -> xa_air_ra_tgt_rets(Target);
                false -> xa_air_ra_tgt_args(Target)
            end;
        false -> nil
    end,
    NTargs = case (ArgRegs =:= nil orelse ArgRegs =:= []) of
        true -> 0;
        false -> xa_list_len(ArgRegs)
    end,
    Tfp = case al_truthy(FixedCallP) of
        true -> xa_air_ra_tgt_fp(Target);
        false -> nil
    end,
    [Ukind, ArgRegs, Tfp, FixedCallP, NTargs, Lay, RetP].

%% Fast O(1) first-byte check whether a normalized RA representation string is `"f64"`, `"f32"`, or `"simd"`.
xa_be_a64_rep_fp_simd_p(Rh) ->
    case (not (Rh =:= nil orelse Rh =:= [])) of
        true ->
            begin
                C0 = al_at(Rh, 0),
                (((C0 =:= 102) andalso ((Rh =:= "f64") orelse (Rh =:= "f32"))) orelse
                    ((C0 =:= 115) andalso (Rh =:= "simd")))
            end;
        false -> nil
    end.

%% Fast-path operand use builder for integer/val-only functions (no FP/SIMD vregs, skips `vrep-m` lookups).
% local
xa_be_a64_mir_add_uses_nofixed_int(RawArgs, Vmap, Acc) ->
    case (RawArgs =:= nil orelse RawArgs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(RawArgs),
            case (not (xa_air_v_op_tag(A) =:= var)) of
                true -> xa_be_a64_mir_add_uses_nofixed_int(al_cdr(RawArgs), Vmap, Acc);
                false ->
                    Vid = xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(A)),
                    case (Vid =:= nil orelse Vid =:= []) of
                        true -> xa_be_a64_mir_add_uses_nofixed_int(al_cdr(RawArgs), Vmap, Acc);
                        false -> xa_be_a64_mir_add_uses_nofixed_int(al_cdr(RawArgs), Vmap, al_cons(xa_air_ra_mk_use(Vid, any), Acc))
                    end
            end
    end.

%% Fast path translating AIR operand uses with no fixed-register constraints into `'any`/`'fp` MIR use descriptors.
xa_be_a64_mir_add_uses_nofixed(RawArgs, Vmap, VrepM, Acc) ->
    case (VrepM =:= nil orelse VrepM =:= []) of
        true -> xa_be_a64_mir_add_uses_nofixed_int(RawArgs, Vmap, Acc);
        false -> case (RawArgs =:= nil orelse RawArgs =:= []) of
            true -> lists:reverse(Acc);
            false -> A = al_car(RawArgs),
            case (not (xa_air_v_op_tag(A) =:= var)) of
                true -> xa_be_a64_mir_add_uses_nofixed(al_cdr(RawArgs), Vmap, VrepM, Acc);
                false ->
                    Vid = xa_air_ra_vmap_get(Vmap, xa_air_v_op_arg1(A)),
                    case (Vid =:= nil orelse Vid =:= []) of
                        true -> xa_be_a64_mir_add_uses_nofixed(al_cdr(RawArgs), Vmap, VrepM, Acc);
                        false ->
                            Con = case al_truthy(xa_be_a64_rep_fp_simd_p(xa_air_ra_vrep_get(VrepM, Vid))) of
                                true -> fp;
                                false -> any
                            end,
                            xa_be_a64_mir_add_uses_nofixed(
                                al_cdr(RawArgs),
                                Vmap,
                                VrepM,
                                al_cons(xa_air_ra_mk_use(Vid, Con), Acc)
                            )
                    end
            end
        end
    end.

%% Translate AIR operand uses into AArch64 RA constraints (x0..x7 / d0..d7 for calls/rets,
%% x0..x2 for memcpy/memset, x8+x0..x5 for Linux AArch64 syscalls), relaxing duplicate fixed vreg uses.
xa_be_a64_mir_add_uses_raw(RawArgs, RawIdx, Vmap, VrepM, Ucfg, Gidx, Fidx, FixedSeen, Acc) ->
    case (RawArgs =:= nil orelse RawArgs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(RawArgs),
            case (not (xa_air_v_op_tag(A) =:= var)) of
                true ->
                    xa_be_a64_mir_add_uses_raw(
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
                            xa_be_a64_mir_add_uses_raw(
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
                            FpOrSimd = case (not (VrepM =:= nil orelse VrepM =:= [])) of
                                true ->
                                    xa_be_a64_rep_fp_simd_p(xa_air_ra_vrep_get(VrepM, Vid));
                                false -> nil
                            end,
                            Ukind = al_nth(0, Ucfg),
                            Targs = al_nth(1, Ucfg),
                            Tfp = al_nth(2, Ucfg),
                            FixedCallP = al_nth(3, Ucfg),
                            NTargs = al_nth(4, Ucfg),
                            ConRaw = case al_truthy(FixedCallP) of
                                true -> case al_truthy(FpOrSimd) of
                                    true -> case al_truthy(case al_truthy(al_nth(6, Ucfg)) of
                                        true -> xa_air_int_fp_ret_reg_p(al_nth(5, Ucfg), Fidx);
                                        false -> xa_air_int_fp_arg_reg_p(al_nth(5, Ucfg), Fidx)
                                    end) of
                                        true -> [fixed, al_nth(Fidx, Tfp)];
                                        false -> fp
                                    end;
                                    false -> case (Gidx < NTargs) of
                                        true -> [fixed, al_nth(Gidx, Targs)];
                                        false -> any
                                    end
                                end;
                                false -> case ((Ukind =:= 1) andalso (RawIdx < 3)) of
                                    true -> [fixed, al_nth(RawIdx, ["x0", "x1", "x2"])];
                                    false -> case ((Ukind =:= 2) andalso (RawIdx < 7)) of
                                        true -> [fixed, al_nth(RawIdx, ["x8", "x0", "x1", "x2", "x3", "x4", "x5"])];
                                        false -> case al_truthy(FpOrSimd) of
                                            true -> fp;
                                            false -> any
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
                            xa_be_a64_mir_add_uses_raw(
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

%% Attach AArch64 RA definition constraints (x0 for `l.sys`, x0..x7 / d0..d7 for calls/rets) to instruction defs.
xa_be_a64_mir_build_defs_loop(Dvids, Idx, VrepM, SysP, Trets, NTrets, Tfp, CallOrRet, Gidx, Fidx, Acc, Lay) ->
    case (Dvids =:= nil orelse Dvids =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Vid = al_car(Dvids),
            FpOrSimd = case (not (VrepM =:= nil orelse VrepM =:= [])) of
                true ->
                    xa_be_a64_rep_fp_simd_p(xa_air_ra_vrep_get(VrepM, Vid));
                false -> nil
            end,
            Con = case ((Idx =:= 0) andalso al_truthy(SysP)) of
                true -> [fixed, "x0"];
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
            end,
            Gidx1 = case (al_truthy(CallOrRet) andalso (not al_truthy(FpOrSimd))) of
                true -> al_wrap((Gidx + 1));
                false -> Gidx
            end,
            Fidx1 = case (al_truthy(CallOrRet) andalso al_truthy(FpOrSimd)) of
                true -> al_wrap((Fidx + 1));
                false -> Fidx
            end,
            xa_be_a64_mir_build_defs_loop(
                al_cdr(Dvids),
                al_wrap((Idx + 1)),
                VrepM,
                SysP,
                Trets,
                NTrets,
                Tfp,
                CallOrRet,
                Gidx1,
                Fidx1,
                al_cons(xa_air_ra_mk_def(Vid, Con), Acc),
                Lay
            )
    end.

%% Build RA MIR definition constraints for an AArch64 instruction using its opcode and call/return ABI registers (the
%% result half of the call's layout `lay`, nil for today's convention).
xa_be_a64_mir_build_defs(Dvids, Idx, VrepM, Opstr, Target, CallP, RetP, Gidx, Fidx, Acc, Lay) ->
    CallOrRet = case CallP of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> RetP end,
    SysP = ((not al_truthy(CallOrRet)) andalso (Opstr =:= "l.sys")),
    Trets = case al_truthy(CallOrRet) of
        true -> xa_air_ra_tgt_rets(Target);
        false -> nil
    end,
    NTrets = case al_truthy(CallOrRet) of
        true -> xa_list_len(Trets);
        false -> 0
    end,
    Tfp = case al_truthy(CallOrRet) of
        true -> xa_air_ra_tgt_fp(Target);
        false -> nil
    end,
    xa_be_a64_mir_build_defs_loop(
        Dvids,
        Idx,
        VrepM,
        SysP,
        Trets,
        NTrets,
        Tfp,
        CallOrRet,
        Gidx,
        Fidx,
        Acc,
        Lay
    ).

%% Check whether any vreg in a function carries an FP or SIMD representation so integer-only functions skip `vrep-m` lookups.
% local
xa_be_a64_vregs_has_fp_p(Vregs, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_be_a64_rep_fp_simd_p(al_at(al_at(Vregs, I), 2))) of
            true -> true;
            false -> xa_be_a64_vregs_has_fp_p(Vregs, al_wrap((I + 1)), N)
        end
    end.

%% Return true when plain `l.alloc` arguments qualify for the constant-size bump-pointer fast path.
xa_be_a64_alloc_const_fast_p(Args) ->
    case ((Args =:= nil orelse Args =:= []) orelse al_null(al_cdr(Args))) of
        true -> nil;
        false ->
            OpSz = al_nth(0, Args),
            OpHdr = al_nth(1, Args),
            SzImmP = case (xa_air_v_op_tag(OpSz) =:= 'imm-i') of
                true ->
                    xa_be_a64_i32_fits(xa_air_v_op_arg1(OpSz));
                false -> nil
            end,
            ImmRawSz = case al_truthy(SzImmP) of
                true -> xa_air_v_op_arg1(OpSz);
                false -> 0
            end,
            case al_truthy(SzImmP) of
                true ->
                    ((ImmRawSz > 0) andalso
                        (ImmRawSz =< 536870912) andalso
                        (al_mod(ImmRawSz, 8) =:= 0) andalso
                        (xa_air_v_op_tag(OpHdr) =:= 'imm-i'));
                false -> nil
            end
    end.

%% Lower one AIR instruction into an RA MIR instruction with safepoint/call/arena/catch flags and clobbers.
xa_be_a64_mir_inst(Ins, Vmap, VrepM, Target, AllCallerClobs) ->
    Opstr = xa_be_a64_op_str(xa_air_inst_op(Ins)),
    C0 = case (al_len(Opstr) > 0) of
        true -> al_at(Opstr, 0);
        false -> 0
    end,
    xa_be_a64_mir_inst_op(Ins, Opstr, C0, Vmap, VrepM, Target, AllCallerClobs).

%% Build MIR defs for a normal non-call non-syscall instruction without loop allocation on 0/1 integer defs.
% local
xa_be_a64_mir_plain_defs(DefVids, VrepM) ->
    case (DefVids =:= nil orelse DefVids =:= []) of
        true -> nil;
        false -> case ((VrepM =:= nil orelse VrepM =:= []) andalso al_null(al_cdr(DefVids))) of
            true -> [xa_air_ra_mk_def(al_car(DefVids), any)];
            false -> xa_be_a64_mir_build_defs_loop(DefVids, 0, VrepM, nil, nil, 0, nil, nil, 0, 0, nil, nil)
        end
    end.

%% Lower one AIR instruction using its already-decoded opcode string and leading byte without symbol interning.
% local
xa_be_a64_mir_inst_op(Ins, Opstr, C0, Vmap, VrepM, Target, AllCallerClobs) ->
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
        case ((C2 =:= 99) andalso (Opstr =:= "l.clo.self")) of
            true -> xa_air_ra_mk_minst(Opstr, xa_be_a64_mir_add_uses_nofixed(RawArgs, Vmap, VrepM, nil), nil, nil, 0);
            false -> case ((C2 =:= 97) andalso (Opstr =:= "l.alloc")) of
                true -> ColdConstP = xa_be_a64_alloc_const_fast_p(RawArgs),
                Clobbers = case al_truthy(ColdConstP) of
                    true -> nil;
                    false -> ["x0", "x1"]
                end,
                Uses = xa_be_a64_mir_add_uses_nofixed(RawArgs, Vmap, VrepM, nil),
                Defs = xa_be_a64_mir_plain_defs(DefVids, VrepM),
                xa_air_ra_mk_minst(Opstr, Uses, Defs, Clobbers, 257);
                false -> case ((C2 =:= 97) andalso (Opstr =:= "l.alloc.fill")) of
                    true -> Uses_1 = xa_be_a64_mir_add_uses_nofixed(RawArgs, Vmap, VrepM, nil),
                    Defs_1 = xa_be_a64_mir_plain_defs(DefVids, VrepM),
                    xa_air_ra_mk_minst(Opstr, Uses_1, Defs_1, AllCallerClobs, 1);
                    false -> case ((C2 =:= 115) andalso (Opstr =:= "l.store.wb")) of
                        true -> xa_air_ra_mk_minst(
                            Opstr,
                            xa_be_a64_mir_add_uses_nofixed(RawArgs, Vmap, VrepM, nil),
                            nil,
                            AllCallerClobs,
                            0
                        );
                        false -> case ((C2 =:= 109) andalso ((Opstr =:= "l.memcpy") orelse (Opstr =:= "l.memset"))) of
                            true -> Uses_2 = xa_be_a64_mir_add_uses_raw(RawArgs, 0, Vmap, VrepM, [1, nil, nil, nil, 0], 0, 0, nil, nil),
                            Clobbers_1 = case (Opstr =:= "l.memset") of
                                true -> AllCallerClobs;
                                false -> ["x0", "x1", "x2", "x3"]
                            end,
                            xa_air_ra_mk_minst(Opstr, Uses_2, nil, Clobbers_1, 0);
                            false -> case ((C2 =:= 115) andalso (Opstr =:= "l.sys")) of
                                true -> Uses_3 = xa_be_a64_mir_add_uses_raw(RawArgs, 0, Vmap, VrepM, [2, nil, nil, nil, 0], 0, 0, nil, nil),
                                Defs_2 = case (DefVids =:= nil orelse DefVids =:= []) of
                                    true -> nil;
                                    false -> xa_be_a64_mir_build_defs_loop(DefVids, 0, VrepM, true, nil, 0, nil, nil, 0, 0, nil, nil)
                                end,
                                xa_air_ra_mk_minst(Opstr, Uses_3, Defs_2, ["x0", "x1", "x2", "x3", "x4", "x5", "x8"], 0);
                                false -> case ((C2 =:= 105) andalso (Opstr =:= "l.isa")) of
                                    true -> Ka = xa_air_v_get_attr(xa_air_inst_attrs(Ins), "isa"),
                                    Kind = case ((not (Ka =:= nil orelse Ka =:= [])) andalso is_list(al_cdr(Ka))) of
                                        true -> al_cdr(Ka);
                                        false -> ""
                                    end,
                                    Clobbers_2 = case ((Kind =:= "a64-hvc0") orelse (Kind =:= "a64-smc0")) of
                                        true -> al_cons("flags", AllCallerClobs);
                                        false -> case ((Kind =:= "a64-rndr") orelse (Kind =:= "a64-rndrrs")) of
                                            true -> ["flags"];
                                            false -> nil
                                        end
                                    end,
                                    Uses_4 = xa_be_a64_mir_add_uses_nofixed(RawArgs, Vmap, VrepM, nil),
                                    Defs_3 = xa_be_a64_mir_plain_defs(DefVids, VrepM),
                                    xa_air_ra_mk_minst(Opstr, Uses_4, Defs_3, Clobbers_2, 0);
                                    false -> Uses_5 = xa_be_a64_mir_add_uses_nofixed(RawArgs, Vmap, VrepM, nil),
                                    Defs_4 = xa_be_a64_mir_plain_defs(DefVids, VrepM),
                                    xa_air_ra_mk_minst(Opstr, Uses_5, Defs_4, nil, 0)
                                end
                            end
                        end
                    end
                end
            end
        end;
        false -> case ((C0 =:= 118) orelse
            ((C0 =:= 104) andalso ((Opstr =:= "h.const") orelse (Opstr =:= "h.refine")))) of
            true -> Uses_6 = xa_be_a64_mir_add_uses_nofixed(RawArgs, Vmap, VrepM, nil),
            Defs_5 = xa_be_a64_mir_plain_defs(DefVids, VrepM),
            xa_air_ra_mk_minst(Opstr, Uses_6, Defs_5, nil, 0);
            false -> case ((C0 =:= 99) andalso (Opstr =:= "call.ext")) of
                true -> Cargs = case ((is_list(RawArgs) andalso RawArgs =/= []) andalso al_pairp(al_cdr(RawArgs))) of
                    true -> al_cdr(al_cdr(RawArgs));
                    false -> nil
                end,
                Uses_7 = xa_be_a64_mir_add_uses_nofixed(Cargs, Vmap, VrepM, nil),
                Defs_6 = case (DefVids =:= nil orelse DefVids =:= []) of
                    true -> nil;
                    false -> xa_be_a64_mir_build_defs(DefVids, 0, VrepM, Opstr, Target, true, nil, 0, 0, nil, nil)
                end,
                Clobs = xa_append_fast(AllCallerClobs, xa_air_ra_tgt_root(Target)),
                xa_air_ra_mk_minst(Opstr, Uses_7, Defs_6, Clobs, 3);
                false -> case ((C0 =:= 99) andalso (Opstr =:= "call.ext.raw")) of
                    true -> Cargs_1 = case ((is_list(RawArgs) andalso RawArgs =/= []) andalso al_pairp(al_cdr(RawArgs))) of
                        true -> al_cdr(al_cdr(RawArgs));
                        false -> nil
                    end,
                    Uses_8 = xa_be_a64_mir_add_uses_nofixed(Cargs_1, Vmap, VrepM, nil),
                    Defs_7 = case (DefVids =:= nil orelse DefVids =:= []) of
                        true -> nil;
                        false -> xa_be_a64_mir_build_defs(DefVids, 0, VrepM, Opstr, Target, true, nil, 0, 0, nil, nil)
                    end,
                    xa_air_ra_mk_minst(Opstr, Uses_8, Defs_7, AllCallerClobs, 2);
                    false -> Attrs = xa_air_inst_attrs(Ins),
                    CallP = case (C0 =:= 99) of
                        true ->
                            ((Opstr =:= "call") orelse
                                (Opstr =:= "call.u") orelse
                                (Opstr =:= "call.clo") orelse
                                (Opstr =:= "call.rt"));
                        false -> (Opstr =:= "h.mv.call")
                    end,
                    CloCallP = ((Opstr =:= "call.clo") orelse (Opstr =:= "h.mv.call")),
                    RtCallP = ((C0 =:= 99) andalso (Opstr =:= "call.rt")),
                    RtCallee = case (al_truthy(RtCallP) andalso (is_list(RawArgs) andalso RawArgs =/= [])) of
                        true -> xa_air_v_callee_name(RawArgs);
                        false -> nil
                    end,
                    RtGcP = case (RtCallee =:= nil orelse RtCallee =:= []) of
                        true -> true;
                        false -> (not al_truthy(xa_be_a64_rt_nogc_p(RtCallee)))
                    end,
                    NogcCallP = case al_truthy(RtCallP) of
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
                    end,
                    ArenaEnterP = ((C0 =:= 104) andalso (Opstr =:= "h.arena.enter")),
                    ArenaExitP = ((C0 =:= 104) andalso (Opstr =:= "h.arena.exit")),
                    CatchEnterP = ((C0 =:= 104) andalso (Opstr =:= "h.catch.enter")),
                    CatchExitP = ((C0 =:= 104) andalso (Opstr =:= "h.catch.exit")),
                    CloNewSpP = ((C0 =:= 104) andalso (Opstr =:= "h.clo.new") andalso (xa_list_len(RawArgs) > 1)),
                    SafepointP = case case al_truthy(CallP) of true -> (not al_truthy(NogcCallP)); false -> nil end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case ArenaExitP of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case CatchEnterP of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case CloNewSpP of
                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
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
                    Flags = case al_truthy(CatchExitP) of
                        true -> (F6 bor 128);
                        false -> F6
                    end,
                    Clobbers_3 = case (al_truthy(CallP) orelse
                        al_truthy(ArenaExitP) orelse
                        al_truthy(SafepointP) orelse
                        al_truthy(ArenaEnterP)) of
                        true -> AllCallerClobs;
                        false -> nil
                    end,
                    VarRtP = case al_truthy(RtCallP) of
                        true ->
                            case (not (RtCallee =:= nil orelse RtCallee =:= [])) of
                                true ->
                                    xa_be_a64_rt_variadic_p(RtCallee);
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
                    Uses_9 = case al_truthy(FixedCallP) of
                        true ->
                            Ucfg = xa_be_a64_mir_mk_use_cfg(Opstr, Target, true, nil, Lay),
                            xa_be_a64_mir_add_uses_raw(RawArgs, 0, Vmap, VrepM, Ucfg, 0, 0, nil, nil);
                        false -> xa_be_a64_mir_add_uses_nofixed(RawArgs, Vmap, VrepM, nil)
                    end,
                    Defs_8 = case (DefVids =:= nil orelse DefVids =:= []) of
                        true -> nil;
                        false -> xa_be_a64_mir_build_defs(DefVids, 0, VrepM, Opstr, Target, CallP, nil, 0, 0, nil, Lay)
                    end,
                    xa_air_ra_mk_minst(Opstr, Uses_9, Defs_8, Clobbers_3, Flags)
                end
            end
        end
    end.

%% Collect `l.clo.self` destination vreg ids in one block so closure-self is captured from `x9` at entry.
xa_be_a64_collect_clo_self_insts(Insts, I, N, Vmap, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            case ((Op =:= 'l.clo.self') orelse (Op =:= "l.clo.self")) of
                true ->
                    Dvids = xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(Ins), Vmap, nil),
                    xa_be_a64_collect_clo_self_insts(Insts, al_wrap((I + 1)), N, Vmap, xa_rev_prepend(Dvids, Acc));
                false -> xa_be_a64_collect_clo_self_insts(Insts, al_wrap((I + 1)), N, Vmap, Acc)
            end
    end.

%% Scan all blocks for `l.clo.self` destinations to attach them to the entry block's live parameters.
xa_be_a64_collect_clo_self_blks(Blocks, I, N, Vmap, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Blk = xa_air_v_blk_at(Blocks, I),
            Insts = xa_air_blk_insts(Blk),
            Acc1 = xa_be_a64_collect_clo_self_insts(Insts, 0, xa_air_v_ninsts(Insts), Vmap, Acc),
            xa_be_a64_collect_clo_self_blks(Blocks, al_wrap((I + 1)), N, Vmap, Acc1)
    end.

%% Lower a block's AIR instructions into a list of RA MIR instructions.
xa_be_a64_mir_insts_loop(Insts, I, N, Vmap, VrepM, Target, AllCallerClobs, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_a64_mir_insts_loop(
                Insts,
                al_wrap((I + 1)),
                N,
                Vmap,
                VrepM,
                Target,
                AllCallerClobs,
                al_cons(xa_be_a64_mir_inst(xa_air_v_inst_at(Insts, I), Vmap, VrepM, Target, AllCallerClobs), Acc)
            )
    end.

%% Lower a block's AIR instructions into reversed RA MIR order while collecting flag bitmask (bit 512 for `h.case`)
%% and `l.clo.self` destination vreg ids in one pass.
% local
xa_be_a64_mir_insts_rev_cs(Insts, I, N, Vmap, VrepM, Target, AllCallerClobs, Acc, Fmask, CsAcc) ->
    case (I >= N) of
        true -> [Acc, Fmask, CsAcc];
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_be_a64_op_str(xa_air_inst_op(Ins)),
            C0 = case (al_len(Op) > 0) of
                true -> al_at(Op, 0);
                false -> 0
            end,
            Mi = xa_be_a64_mir_inst_op(Ins, Op, C0, Vmap, VrepM, Target, AllCallerClobs),
            Cs1 = case ((C0 =:= 108) andalso
                (al_len(Op) > 2) andalso
                (al_at(Op, 2) =:= 99) andalso
                (Op =:= "l.clo.self")) of
                true -> xa_rev_prepend(xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(Ins), Vmap, nil), CsAcc);
                false -> CsAcc
            end,
            Extra = case ((C0 =:= 104) andalso (Op =:= "h.case")) of
                true -> 512;
                false -> 0
            end,
            xa_be_a64_mir_insts_rev_cs(
                Insts,
                al_wrap((I + 1)),
                N,
                Vmap,
                VrepM,
                Target,
                AllCallerClobs,
                al_cons(Mi, Acc),
                (Fmask bor (xa_air_ra_minst_flags(Mi) bor Extra)),
                Cs1
            )
    end.

%% Lower a block's AIR instructions into reversed RA MIR order while OR-ing their safepoint/call/catch flag bitmask.
xa_be_a64_mir_insts_rev(Insts, I, N, Vmap, VrepM, Target, AllCallerClobs, Acc, Fmask) ->
    R = xa_be_a64_mir_insts_rev_cs(Insts, I, N, Vmap, VrepM, Target, AllCallerClobs, Acc, Fmask, nil),
    al_cons(al_car(R), al_car(al_cdr(R))).

%% Lower all AIR blocks and terminators into RA MIR blocks while collecting `l.clo.self` vreg ids,
%% `h.case` hints, frame-retaining tailcall safepoints, and abnormal catch edges in a single pass.
% local
xa_be_a64_mir_blocks_loop_cs(Blocks, I, N, Bmap, Bpvids, Vmap, VrepM, AbnEdgesM, Target, AllCallerClobs, BlkAcc, SpP, CatchP, CsAcc, FnLay) ->
    case (I >= N) of
        true ->
            CsVids = case (CsAcc =:= nil orelse CsAcc =:= []) of
                true -> nil;
                false -> lists:reverse(CsAcc)
            end,
            Mblks0 = xa_air_list_to_vec(lists:reverse(BlkAcc)),
            Mblks = case ((is_list(CsVids) andalso CsVids =/= []) andalso (al_len(Mblks0) > 0)) of
                true ->
                    B0 = al_at(Mblks0, 0),
                    al_put(Mblks0, 0, al_put(B0, 3, xa_append_fast(al_at(B0, 3), CsVids)));
                false -> Mblks0
            end,
            [Mblks, SpP, CatchP, CsVids];
        false ->
            Blk = xa_air_v_blk_at(Blocks, I),
            Bname = xa_air_blk_name(Blk),
            Battrs = xa_air_blk_attrs(Blk),
            ColdP = case (is_list(Battrs) andalso Battrs =/= []) of
                true ->
                    xa_air_v_has_attr_p(Battrs, "cold");
                false -> nil
            end,
            HandlerP = case (is_list(Battrs) andalso Battrs =/= []) of
                true ->
                    xa_air_v_has_attr_p(Battrs, "handler");
                false -> nil
            end,
            Params = al_at(Bpvids, I),
            Insts = xa_air_blk_insts(Blk),
            Ni = xa_air_v_ninsts(Insts),
            MiRes = xa_be_a64_mir_insts_rev_cs(Insts, 0, Ni, Vmap, VrepM, Target, AllCallerClobs, nil, 0, CsAcc),
            MinstsRev = al_nth(0, MiRes),
            BodyFmask = al_nth(1, MiRes),
            CsAcc1 = al_nth(2, MiRes),
            Tm = xa_air_blk_term(Blk),
            TmOp = xa_be_a64_op_str(xa_air_term_op(Tm)),
            TmArgs = xa_air_term_args(Tm),
            TcallP = xa_air_v_tailcall_op_p(TmOp),
            CloTcallP = (TmOp =:= "tailcall.clo"),
            RetP = (TmOp =:= "ret"),
            CretP = (TmOp =:= "h.catch-ret"),
            UserTrapP = ((TmOp =:= "trap") andalso
                (is_list(TmArgs) andalso TmArgs =/= []) andalso
                (xa_be_a64_op_str(xa_air_v_op_arg1(al_car(TmArgs))) =:= "user")),
            VarTrtP = case (TmOp =:= "tailcall.rt") of
                true ->
                    case (is_list(TmArgs) andalso TmArgs =/= []) of
                        true ->
                            xa_be_a64_rt_variadic_p(xa_air_v_callee_name(TmArgs));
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
                true ->
                    TmUcfg = xa_be_a64_mir_mk_use_cfg(TmOp, Target, true, RetP, xa_air_int_term_layout(Tm, TmOp, FnLay, Target)),
                    xa_be_a64_mir_add_uses_raw(TmArgs, 0, Vmap, VrepM, TmUcfg, 0, 0, nil, nil);
                false -> xa_be_a64_mir_add_uses_nofixed(TmArgs, Vmap, VrepM, nil)
            end,
            TmFlags = (case al_truthy(TcallP) of
    true -> 2;
    false -> 0
end bor case (al_truthy(CloTcallP) orelse
    al_truthy(VarTrtP) orelse
    al_truthy(CretP) orelse
    al_truthy(UserTrapP)) of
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
            NormSuccs = xa_air_ra_iset_from_list(
                case al_null(al_car(HcaseRefs)) of
                    true -> al_car(Trefs);
                    false -> xa_append_fast(al_car(HcaseRefs), al_car(Trefs))
                end
            ),
            Succs = case (AbnSuccs =:= nil orelse AbnSuccs =:= []) of
                true -> NormSuccs;
                false -> xa_air_ra_iset_union(AbnSuccs, NormSuccs)
            end,
            Ecs = case al_null(al_cdr(HcaseRefs)) of
                true -> al_cdr(Trefs);
                false -> xa_append_fast(al_cdr(HcaseRefs), al_cdr(Trefs))
            end,
            CeTargets = case (not ((BodyFmask band 64) =:= 0)) of
                true -> xa_air_ra_bridge_catch_enters_insts(Insts, 0, Ni, Bmap, nil);
                false -> nil
            end,
            BlkCatch = case HandlerP of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not ((AllFmask band 192) =:= 0)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            CretP
                    end
            end,
            BlkSp = case BlkCatch of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    (not ((AllFmask band 1) =:= 0))
            end,
            Mblk = case (AbnSuccs =:= nil orelse AbnSuccs =:= []) of
                true -> xa_air_ra_mk_mblk_hc(I, Bname, ColdP, HandlerP, Params, Minsts, Succs, Ecs, CeTargets);
                false -> xa_air_ra_mk_mblk_hca(I, Bname, ColdP, HandlerP, Params, Minsts, Succs, Ecs, CeTargets, NormSuccs)
            end,
            xa_be_a64_mir_blocks_loop_cs(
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
                al_cons(Mblk, BlkAcc),
                case SpP of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> BlkSp end,
                case CatchP of AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5; _ -> BlkCatch end,
                CsAcc1,
                FnLay
            )
    end.

%% Lower all AIR blocks and terminators into RA MIR blocks, marking frame-retaining tailcalls
%% (`tailcall.clo`, variadic `tailcall.rt`) as safepoints and attaching abnormal catch edges.
xa_be_a64_mir_blocks_loop(Blocks, I, N, Bmap, Bpvids, Vmap, VrepM, AbnEdgesM, Target, AllCallerClobs, CloSelfVids, BlkAcc, SpP, CatchP) ->
    Res = xa_be_a64_mir_blocks_loop_cs(
        Blocks,
        I,
        N,
        Bmap,
        Bpvids,
        Vmap,
        VrepM,
        AbnEdgesM,
        Target,
        AllCallerClobs,
        BlkAcc,
        SpP,
        CatchP,
        nil,
        nil
    ),
    Mblks0 = al_nth(0, Res),
    Mblks = case ((is_list(CloSelfVids) andalso CloSelfVids =/= []) andalso
        al_null(al_nth(3, Res)) andalso
        (al_len(Mblks0) > 0)) of
        true ->
            B0 = al_at(Mblks0, 0),
            al_put(Mblks0, 0, al_put(B0, 3, xa_append_fast(al_at(B0, 3), CloSelfVids)));
        false -> Mblks0
    end,
    [Mblks, al_nth(1, Res), al_nth(2, Res)].

%% Fast pre-check for any `handler` block so catch-reachability worklist is skipped in non-catching functions.
xa_be_a64_any_handler_blk_p(Blocks, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(xa_air_v_blk_at(Blocks, I)), "handler")) of
            true -> true;
            false -> xa_be_a64_any_handler_blk_p(Blocks, al_wrap((I + 1)), N)
        end
    end.

%% Read vreg use count from either a dense `(vmap . i64-vec)` pair or a legacy HAMT map (nil when 0/absent).
xa_be_a64_use_cnt_get(UseCnt, Vname) ->
    case is_map(UseCnt) of
        true -> maps:get(Vname, UseCnt, nil);
        false ->
            Vid = xa_air_ra_vmap_get(al_car(UseCnt), Vname),
            case (Vid =:= nil orelse Vid =:= []) of
                true -> nil;
                false ->
                    C = al_at(al_cdr(UseCnt), Vid),
                    case (C > 0) of
                        true -> C;
                        false -> nil
                    end
            end
    end.

%% Test whether `vname` has at least one recorded use in either a dense `(vmap . i64-vec)` pair or a legacy HAMT map.
xa_be_a64_use_cnt_has(UseCnt, Vname) ->
    case is_map(UseCnt) of
        true -> maps:is_key(Vname, UseCnt);
        false ->
            Vid = xa_air_ra_vmap_get(al_car(UseCnt), Vname),
            ((not (Vid =:= nil orelse Vid =:= [])) andalso (al_at(al_cdr(UseCnt), Vid) > 0))
    end.

%% Single self-tail-recursive 6-arg scanner counting all vreg uses across all blocks directly into mutable `!i64-vec` `uvec`
%% (`binfo = (vec blks nb vmap)`, `iinfo = (cons insts ni)`). Zero HAMT allocations and zero cross-function `!i64-vec` calls.
% local
% !unique: Uvec: !i64-vec
% -spec xa_be_a64_count_fn_uses_loop(any(), any(), any(), any(), any(), list(integer())) -> any().
xa_be_a64_count_fn_uses_loop(Binfo, Bi, Iinfo, Ii, Ops, Uvec) ->
    case (is_list(Ops) andalso Ops =/= []) of
        true -> Op = al_car(Ops),
        Rest = al_cdr(Ops),
        Tag = xa_air_v_op_tag(Op),
        case (Tag =:= var) of
            true -> Vid = xa_air_ra_vmap_get(al_at(Binfo, 2), xa_air_v_op_arg1(Op)),
            xa_be_a64_count_fn_uses_loop(
                Binfo,
                Bi,
                Iinfo,
                Ii,
                Rest,
                case (Vid =:= nil orelse Vid =:= []) of
                    true -> Uvec;
                    false -> i64_vec_set(Uvec, Vid, al_wrap((al_at(Uvec, Vid) + 1)))
                end
            );
            false -> case (Tag =:= 'blk-ref') of
                true -> Ba = xa_air_v_op_arg2(Op),
                xa_be_a64_count_fn_uses_loop(
                    Binfo,
                    Bi,
                    Iinfo,
                    Ii,
                    case (Ba =:= nil orelse Ba =:= []) of
                        true -> Rest;
                        false -> xa_append_fast(Ba, Rest)
                    end,
                    Uvec
                );
                false -> case (Tag =:= 'sw-arm') of
                    true -> Ba_1 = xa_air_v_op_arg2(xa_air_v_op_arg2(Op)),
                    xa_be_a64_count_fn_uses_loop(
                        Binfo,
                        Bi,
                        Iinfo,
                        Ii,
                        case (Ba_1 =:= nil orelse Ba_1 =:= []) of
                            true -> Rest;
                            false -> xa_append_fast(Ba_1, Rest)
                        end,
                        Uvec
                    );
                    false -> xa_be_a64_count_fn_uses_loop(Binfo, Bi, Iinfo, Ii, Rest, Uvec)
                end
            end
        end;
        false -> case ((not (Iinfo =:= nil orelse Iinfo =:= [])) andalso (Ii < al_cdr(Iinfo))) of
            true -> xa_be_a64_count_fn_uses_loop(
                Binfo,
                Bi,
                Iinfo,
                al_wrap((Ii + 1)),
                xa_air_inst_args(xa_air_v_inst_at(al_car(Iinfo), Ii)),
                Uvec
            );
            false -> case (not (Iinfo =:= nil orelse Iinfo =:= [])) of
                true -> Tm = xa_air_blk_term(xa_air_v_blk_at(al_at(Binfo, 0), Bi)),
                xa_be_a64_count_fn_uses_loop(
                    Binfo,
                    al_wrap((Bi + 1)),
                    nil,
                    0,
                    case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Tm)
                    end,
                    Uvec
                );
                false -> case (Bi < al_at(Binfo, 1)) of
                    true -> Blk = xa_air_v_blk_at(al_at(Binfo, 0), Bi),
                    Insts = xa_air_blk_insts(Blk),
                    Ni = xa_air_v_ninsts(Insts),
                    case (Ni > 0) of
                        true ->
                            xa_be_a64_count_fn_uses_loop(
                                Binfo,
                                Bi,
                                al_cons(Insts, Ni),
                                1,
                                xa_air_inst_args(xa_air_v_inst_at(Insts, 0)),
                                Uvec
                            );
                        false ->
                            Tm_1 = xa_air_blk_term(Blk),
                            xa_be_a64_count_fn_uses_loop(
                                Binfo,
                                al_wrap((Bi + 1)),
                                nil,
                                0,
                                case (Tm_1 =:= nil orelse Tm_1 =:= []) of
                                    true -> nil;
                                    false -> xa_air_term_args(Tm_1)
                                end,
                                Uvec
                            )
                    end;
                    false -> Uvec
                end
            end
        end
    end.

%% Accumulate per-vreg use counts across all blocks into a dense `!i64-vec` with zero HAMT allocations.
xa_be_a64_count_fn_uses_v(Blks, Nblks, Vmap, NVregs) ->
    xa_be_a64_count_fn_uses_loop(
        al_vec([Blks, Nblks, Vmap]),
        0,
        nil,
        0,
        nil,
        al_vec(lists:duplicate(NVregs, 0))
    ).

%% Update fused `(mx hc hfp cmap)` scan tuple for one instruction during MIR lowering (zero allocation on plain ALU/mem ops).
% local
xa_be_a64_mir_scan_inst(Ins, Op, C0, Valtbl, FnLblMap, Sc) ->
    case (C0 =:= 108) of
        true -> C2 = case (al_len(Op) > 2) of
            true -> al_at(Op, 2);
            false -> 0
        end,
        case ((C2 =:= 97) andalso (Op =:= "l.alloc")) of
            true -> [al_nth(0, Sc), true, al_nth(2, Sc), xa_be_a64_call_use_put(al_nth(3, Sc), "rt_alloc", 1)];
            false -> case ((C2 =:= 97) andalso (Op =:= "l.alloc.fill")) of
                true -> [
                    xa_be_a64_max2(al_nth(0, Sc), 1),
                    true,
                    al_nth(2, Sc),
                    xa_be_a64_call_use_put(xa_be_a64_call_use_put(al_nth(3, Sc), "rt_alloc", 1), "rt_rem_slot", 3)
                ];
                false -> case ((C2 =:= 115) andalso (Op =:= "l.store.wb")) of
                    true -> [al_nth(0, Sc), true, al_nth(2, Sc), xa_be_a64_call_use_put(al_nth(3, Sc), "rt_rem_slot", 3)];
                    false -> case ((C2 =:= 109) andalso (Op =:= "l.memset")) of
                        true -> case al_truthy(al_nth(1, Sc)) of
                            true -> Sc;
                            false -> [al_nth(0, Sc), true, al_nth(2, Sc), al_nth(3, Sc)]
                        end;
                        false -> case ((C2 =:= 102) andalso (Op =:= "l.fp.get")) of
                            true -> case al_truthy(al_nth(2, Sc)) of
                                true -> Sc;
                                false -> [al_nth(0, Sc), al_nth(1, Sc), true, al_nth(3, Sc)]
                            end;
                            false -> Sc
                        end
                    end
                end
            end
        end;
        false -> case (C0 =:= 99) of
            true -> Args = xa_air_inst_args(Ins),
            case ((Op =:= "call") orelse (Op =:= "call.u")) of
                true -> Flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(Args), FnLblMap),
                [
                    al_nth(0, Sc),
                    true,
                    al_nth(2, Sc),
                    xa_be_a64_call_use_put(al_nth(3, Sc), Flbl, xa_be_a64_args_gpr_mask(al_cdr(Args), Valtbl))
                ];
                false -> case ((Op =:= "call.ext") orelse (Op =:= "call.ext.raw")) of
                    true -> case al_truthy(al_nth(1, Sc)) of
                        true -> Sc;
                        false -> [al_nth(0, Sc), true, al_nth(2, Sc), al_nth(3, Sc)]
                    end;
                    false -> case (Op =:= "call.rt") of
                        true -> RtName = xa_air_v_callee_name(Args),
                        VarP = case is_list(RtName) of true -> xa_be_a64_rt_variadic_p(RtName); false -> nil end,
                        Need = case al_truthy(VarP) of
                            true -> xa_be_a64_max2(0, al_wrap((xa_list_len(Args) - 1)));
                            false -> 0
                        end,
                        Cm1 = case is_list(RtName) of
                            true ->
                                xa_be_a64_call_use_put(
                                    al_nth(3, Sc),
                                    RtName,
                                    case al_truthy(VarP) of
                                        true -> 3;
                                        false -> xa_be_a64_args_gpr_mask(al_cdr(Args), Valtbl)
                                    end
                                );
                            false -> al_nth(3, Sc)
                        end,
                        [xa_be_a64_max2(al_nth(0, Sc), Need), true, al_nth(2, Sc), Cm1];
                        false -> case (Op =:= "call.clo") of
                            true -> Need_1 = xa_be_a64_max2(0, al_wrap((xa_list_len(Args) - 1))),
                            [
                                xa_be_a64_max2(al_nth(0, Sc), Need_1),
                                true,
                                al_nth(2, Sc),
                                xa_be_a64_call_use_put(al_nth(3, Sc), "rt_call_clo", 7)
                            ];
                            false -> Sc
                        end
                    end
                end
            end;
            false -> case (C0 =:= 104) of
                true -> Args_1 = xa_air_inst_args(Ins),
                case (Op =:= "h.mv.call") of
                    true -> Need_2 = xa_be_a64_max2(0, al_wrap((xa_list_len(Args_1) - 1))),
                    [
                        xa_be_a64_max2(al_nth(0, Sc), Need_2),
                        true,
                        al_nth(2, Sc),
                        xa_be_a64_call_use_put(al_nth(3, Sc), "rt_call_clo", 7)
                    ];
                    false -> case (Op =:= "h.arena.enter") of
                        true -> [al_nth(0, Sc), true, al_nth(2, Sc), xa_be_a64_call_use_put(al_nth(3, Sc), "rt_arena_enter", 0)];
                        false -> case (Op =:= "h.arena.exit") of
                            true -> MvP = (xa_list_len(xa_air_inst_dsts(Ins)) > 1),
                            Need_3 = case al_truthy(MvP) of
                                true -> xa_list_len(Args_1);
                                false -> 0
                            end,
                            [
                                xa_be_a64_max2(al_nth(0, Sc), Need_3),
                                true,
                                al_nth(2, Sc),
                                xa_be_a64_call_use_put(
                                    al_nth(3, Sc),
                                    case al_truthy(MvP) of
                                        true -> "rt_arena_exit_mv";
                                        false -> "rt_arena_exit"
                                    end,
                                    case al_truthy(MvP) of
                                        true -> 0;
                                        false -> 1
                                    end
                                )
                            ];
                            false -> case (Op =:= "h.clo.new") of
                                true -> Na = xa_list_len(Args_1),
                                case (Na > 1) of
                                    true ->
                                        [
                                            xa_be_a64_max2(al_nth(0, Sc), Na),
                                            true,
                                            al_nth(2, Sc),
                                            xa_be_a64_call_use_put(xa_be_a64_call_use_put(al_nth(3, Sc), "rt_alloc_clo", 15), "rt_rem_slot", 3)
                                        ];
                                    false -> Sc
                                end;
                                false -> case (Op =:= "h.catch.enter") of
                                    true -> case al_truthy(al_nth(1, Sc)) of
                                        true -> Sc;
                                        false -> [al_nth(0, Sc), true, al_nth(2, Sc), al_nth(3, Sc)]
                                    end;
                                    false -> Sc
                                end
                            end
                        end
                    end
                end;
                false -> Sc
            end
        end
    end.

%% Compact 7-arg fused MIR + frame/callee-mask instruction loop
%% (`menv = (vec blocks bmap bpvids vmap vrep-m abn target clobs valtbl fn-lbl-map nhr-m fn-lay csp-ok)`); bit 1024 of
%% the seed `fmask` marks a cold block whose safepoint calls become cold safepoints (xa-be-a64-mir-cold-call).
% local
xa_be_a64_mir_insts_rev_scan(Insts, I, N, Menv, Acc, Fmask, CsSc) ->
    case (I >= N) of
        true -> [Acc, Fmask, al_car(CsSc), al_cdr(CsSc)];
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_be_a64_op_str(xa_air_inst_op(Ins)),
            C0 = case (al_len(Op) > 0) of
                true -> al_at(Op, 0);
                false -> 0
            end,
            Vmap = al_at(Menv, 3),
            Mi0 = xa_be_a64_nhr_demote_call(
                xa_be_a64_mir_inst_op(Ins, Op, C0, Vmap, al_at(Menv, 4), al_at(Menv, 6), al_at(Menv, 7)),
                Ins,
                Op,
                C0,
                al_at(Menv, 10)
            ),
            Mi = case ((Fmask band 1024) =:= 0) of
                true -> Mi0;
                false -> xa_be_a64_mir_cold_call(Op, Mi0)
            end,
            Cs0 = al_car(CsSc),
            Sc0 = al_cdr(CsSc),
            Cs1 = case ((C0 =:= 108) andalso
                (al_len(Op) > 2) andalso
                (al_at(Op, 2) =:= 99) andalso
                (Op =:= "l.clo.self")) of
                true -> xa_rev_prepend(xa_air_ra_bridge_dst_vids(xa_air_inst_dsts(Ins), Vmap, nil), Cs0);
                false -> Cs0
            end,
            Sc1 = xa_be_a64_mir_scan_inst(Ins, Op, C0, al_at(Menv, 8), al_at(Menv, 9), Sc0),
            Extra = case ((C0 =:= 104) andalso (Op =:= "h.case")) of
                true -> 512;
                false -> 0
            end,
            xa_be_a64_mir_insts_rev_scan(
                Insts,
                al_wrap((I + 1)),
                N,
                Menv,
                al_cons(Mi, Acc),
                (Fmask bor (xa_air_ra_minst_flags(Mi) bor Extra)),
                case ((Cs1 =:= Cs0) andalso (Sc1 =:= Sc0)) of
                    true -> CsSc;
                    false -> al_cons(Cs1, Sc1)
                end
            )
    end.

%% Compact 7-arg fused MIR + frame/callee-mask block loop skipping `blk-refs-loop` on non-CFG terminators.
%% `bflags`: bit 0 = `sp-p`, bit 1 = `catch-p`, bit 2 = `has-sw`.
% local
xa_be_a64_mir_blocks_loop_scan(I, N, Menv, BlkAcc, Bflags, CsAcc, Sc) ->
    case (I >= N) of
        true ->
            CsVids = case (CsAcc =:= nil orelse CsAcc =:= []) of
                true -> nil;
                false -> lists:reverse(CsAcc)
            end,
            Mblks0 = xa_air_list_to_vec(lists:reverse(BlkAcc)),
            Mblks = case ((is_list(CsVids) andalso CsVids =/= []) andalso (al_len(Mblks0) > 0)) of
                true ->
                    B0 = al_at(Mblks0, 0),
                    al_put(Mblks0, 0, al_put(B0, 3, xa_append_fast(al_at(B0, 3), CsVids)));
                false -> Mblks0
            end,
            [
                Mblks,
                (not ((Bflags band 1) =:= 0)),
                (not ((Bflags band 2) =:= 0)),
                CsVids,
                [al_nth(0, Sc), al_nth(1, Sc), (not ((Bflags band 4) =:= 0)), al_nth(2, Sc)],
                al_nth(3, Sc)
            ];
        false ->
            Blocks = al_at(Menv, 0),
            Bmap = al_at(Menv, 1),
            Bpvids = al_at(Menv, 2),
            Vmap = al_at(Menv, 3),
            VrepM = al_at(Menv, 4),
            AbnEdgesM = al_at(Menv, 5),
            Target = al_at(Menv, 6),
            Valtbl = al_at(Menv, 8),
            FnLblMap = al_at(Menv, 9),
            Blk = xa_air_v_blk_at(Blocks, I),
            Bname = xa_air_blk_name(Blk),
            Battrs = xa_air_blk_attrs(Blk),
            ColdP = case (is_list(Battrs) andalso Battrs =/= []) of
                true ->
                    xa_air_v_has_attr_p(Battrs, "cold");
                false -> nil
            end,
            HandlerP = case (is_list(Battrs) andalso Battrs =/= []) of
                true ->
                    xa_air_v_has_attr_p(Battrs, "handler");
                false -> nil
            end,
            Params = al_at(Bpvids, I),
            Insts = xa_air_blk_insts(Blk),
            Ni = xa_air_v_ninsts(Insts),
            MiRes = xa_be_a64_mir_insts_rev_scan(
                Insts,
                0,
                Ni,
                Menv,
                nil,
                case (al_truthy(ColdP) andalso (al_len(Menv) > 12) andalso al_truthy(al_at(Menv, 12))) of
                    true -> 1024;
                    false -> 0
                end,
                al_cons(CsAcc, Sc)
            ),
            MinstsRev = al_nth(0, MiRes),
            BodyFmask = al_nth(1, MiRes),
            CsAcc1 = al_nth(2, MiRes),
            Sc1 = al_nth(3, MiRes),
            Tm = xa_air_blk_term(Blk),
            TmOp = xa_be_a64_op_str(xa_air_term_op(Tm)),
            TmArgs = xa_air_term_args(Tm),
            Tc0 = case (al_len(TmOp) > 0) of
                true -> al_at(TmOp, 0);
                false -> 0
            end,
            TcallP = case (Tc0 =:= 116) of true -> xa_air_v_tailcall_op_p(TmOp); false -> nil end,
            CloTcallP = case al_truthy(TcallP) of true -> (TmOp =:= "tailcall.clo"); false -> nil end,
            RetP = ((Tc0 =:= 114) andalso (TmOp =:= "ret")),
            CretP = ((Tc0 =:= 104) andalso (TmOp =:= "h.catch-ret")),
            UserTrapP = ((Tc0 =:= 116) andalso
                (TmOp =:= "trap") andalso
                (is_list(TmArgs) andalso TmArgs =/= []) andalso
                (xa_be_a64_op_str(xa_air_v_op_arg1(al_car(TmArgs))) =:= "user")),
            VarTrtP = case al_truthy(TcallP) of
                true ->
                    case (TmOp =:= "tailcall.rt") of
                        true ->
                            case (is_list(TmArgs) andalso TmArgs =/= []) of
                                true ->
                                    xa_be_a64_rt_variadic_p(xa_air_v_callee_name(TmArgs));
                                false -> nil
                            end;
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
                true ->
                    TmUcfg = xa_be_a64_mir_mk_use_cfg(
                        TmOp,
                        Target,
                        true,
                        RetP,
                        xa_air_int_term_layout(Tm, TmOp, al_at(Menv, 11), Target)
                    ),
                    xa_be_a64_mir_add_uses_raw(TmArgs, 0, Vmap, VrepM, TmUcfg, 0, 0, nil, nil);
                false -> xa_be_a64_mir_add_uses_nofixed(TmArgs, Vmap, VrepM, nil)
            end,
            TmFlags = (case al_truthy(TcallP) of
    true -> 2;
    false -> 0
end bor case (al_truthy(CloTcallP) orelse
    al_truthy(VarTrtP) orelse
    al_truthy(CretP) orelse
    al_truthy(UserTrapP)) of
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
            HasCfgP = (((Tc0 =:= 98) andalso (TmOp =:= "br")) orelse
                ((Tc0 =:= 106) andalso (TmOp =:= "jump")) orelse
                ((Tc0 =:= 115) andalso (TmOp =:= "switch"))),
            Trefs = case al_truthy(HasCfgP) of
                true -> xa_air_ra_bridge_blk_refs_loop(TmArgs, Bmap, Bpvids, Vmap, nil, nil);
                false -> [nil]
            end,
            AbnSuccs = maps:get(I, AbnEdgesM, nil),
            NormSuccs = xa_air_ra_iset_from_list(
                case al_null(al_car(HcaseRefs)) of
                    true -> al_car(Trefs);
                    false -> xa_append_fast(al_car(HcaseRefs), al_car(Trefs))
                end
            ),
            Succs = case (AbnSuccs =:= nil orelse AbnSuccs =:= []) of
                true -> NormSuccs;
                false -> xa_air_ra_iset_union(AbnSuccs, NormSuccs)
            end,
            Ecs = case al_null(al_cdr(HcaseRefs)) of
                true -> al_cdr(Trefs);
                false -> xa_append_fast(al_cdr(HcaseRefs), al_cdr(Trefs))
            end,
            CeTargets = case (not ((BodyFmask band 64) =:= 0)) of
                true -> xa_air_ra_bridge_catch_enters_insts(Insts, 0, Ni, Bmap, nil);
                false -> nil
            end,
            BlkCatch = case HandlerP of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not ((AllFmask band 192) =:= 0)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            CretP
                    end
            end,
            BlkSp = case BlkCatch of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    (not ((AllFmask band 1) =:= 0))
            end,
            IsSw = ((Tc0 =:= 115) andalso (TmOp =:= "switch")),
            Bf1 = (Bflags bor (case al_truthy(BlkSp) of
    true -> 1;
    false -> 0
end bor (case al_truthy(BlkCatch) of
    true -> 2;
    false -> 0
end bor case al_truthy(IsSw) of
    true -> 4;
    false -> 0
end))),
            Sc2 = case al_truthy(TcallP) of
                true -> case ((TmOp =:= "tailcall") orelse (TmOp =:= "tailcall.u")) of
                    true -> Flbl = xa_be_a64_fn_lbl(xa_air_v_callee_name(TmArgs), FnLblMap),
                    [
                        al_nth(0, Sc1),
                        al_nth(1, Sc1),
                        al_nth(2, Sc1),
                        xa_be_a64_call_use_put(al_nth(3, Sc1), Flbl, xa_be_a64_args_gpr_mask(al_cdr(TmArgs), Valtbl))
                    ];
                    false -> case al_truthy(CloTcallP) of
                        true -> Tneed = xa_be_a64_max2(0, al_wrap((xa_list_len(TmArgs) - 1))),
                        [
                            xa_be_a64_max2(al_nth(0, Sc1), Tneed),
                            true,
                            al_nth(2, Sc1),
                            xa_be_a64_call_use_put(al_nth(3, Sc1), "rt_call_clo", 7)
                        ];
                        false -> case (TmOp =:= "tailcall.rt") of
                            true -> RtName = xa_air_v_callee_name(TmArgs),
                            Tneed_1 = case al_truthy(VarTrtP) of
                                true -> xa_be_a64_max2(0, al_wrap((xa_list_len(TmArgs) - 1)));
                                false -> 0
                            end,
                            Cm2 = case is_list(RtName) of
                                true ->
                                    xa_be_a64_call_use_put(
                                        al_nth(3, Sc1),
                                        RtName,
                                        case al_truthy(VarTrtP) of
                                            true -> 3;
                                            false -> xa_be_a64_args_gpr_mask(al_cdr(TmArgs), Valtbl)
                                        end
                                    );
                                false -> al_nth(3, Sc1)
                            end,
                            [xa_be_a64_max2(al_nth(0, Sc1), Tneed_1), true, al_nth(2, Sc1), Cm2];
                            false -> Sc1
                        end
                    end
                end;
                false -> case al_truthy(UserTrapP) of
                    true -> Tneed_2 = xa_be_a64_max2(0, al_wrap((xa_list_len(TmArgs) - 1))),
                    [
                        xa_be_a64_max2(al_nth(0, Sc1), Tneed_2),
                        true,
                        al_nth(2, Sc1),
                        xa_be_a64_call_use_put(al_nth(3, Sc1), "rt_b_error", 3)
                    ];
                    false -> case al_truthy(CretP) of
                        true -> [
                            al_nth(0, Sc1),
                            true,
                            al_nth(2, Sc1),
                            xa_be_a64_call_use_put(al_nth(3, Sc1), "rt_arena_unwind_to", 3)
                        ];
                        false -> Sc1
                    end
                end
            end,
            Mblk = case (AbnSuccs =:= nil orelse AbnSuccs =:= []) of
                true -> xa_air_ra_mk_mblk_hc(I, Bname, ColdP, HandlerP, Params, Minsts, Succs, Ecs, CeTargets);
                false -> xa_air_ra_mk_mblk_hca(I, Bname, ColdP, HandlerP, Params, Minsts, Succs, Ecs, CeTargets, NormSuccs)
            end,
            xa_be_a64_mir_blocks_loop_scan(al_wrap((I + 1)), N, Menv, al_cons(Mblk, BlkAcc), Bf1, CsAcc1, Sc2)
    end.

%% Build AArch64 MIR together with fused frame scan `(max-stage has-call has-sw has-fp)` and `call-use-m` in one pass.
xa_be_a64_build_mir_with_scan(AirFn, Target, FnLblMap) ->
    xa_be_a64_build_mir_with_scan_nhr(AirFn, Target, FnLblMap, nil).

%% `xa-be-a64-build-mir-with-scan` with an NHR callee map `nhr-m`: direct calls to its members are not GC safepoints.
xa_be_a64_build_mir_with_scan_nhr(AirFn, Target, FnLblMap, NhrM) ->
    xa_be_a64_build_mir_with_scan_nhr_csp(AirFn, Target, FnLblMap, NhrM, true).

%% `xa-be-a64-build-mir-with-scan-nhr` whose cold-block calls become cold safepoints only when the compile mode admits
%% them (`csp-on`, xa-be-a64-csp-mode-ok-p) and the function passes xa-be-a64-cold-csp-ok-p.
xa_be_a64_build_mir_with_scan_nhr_csp(AirFn, Target, FnLblMap, NhrM, CspOn) ->
    Blocks = xa_air_fn_blocks(AirFn),
    Nblks = xa_air_v_nblks(Blocks),
    Valtbl = xa_air_fn_valtbl(AirFn),
    Vars = xa_air_v_ordered_vars(AirFn),
    Vr = xa_air_ra_bridge_vregs_v(Vars, Valtbl),
    Vmap = al_nth(0, Vr),
    VrepM = al_nth(1, Vr),
    Vregs = al_nth(2, Vr),
    Bmap = xa_air_ra_bridge_blk_map_loop(Blocks, 0, Nblks, #{}),
    Bpvids = xa_air_ra_bridge_blk_param_vids_loop(Blocks, 0, Nblks, Vmap, nil),
    AbnEdgesM = case ((Nblks =:= 0) orelse (not al_truthy(xa_be_a64_any_handler_blk_p(Blocks, 0, Nblks)))) of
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
    AllCallerClobs = xa_air_ra_tgt_all_caller(Target),
    MirVrepM = case al_truthy(xa_be_a64_vregs_has_fp_p(Vregs, 0, al_len(Vregs))) of
        true -> VrepM;
        false -> nil
    end,
    Menv = al_vec([
        Blocks,
        Bmap,
        Bpvids,
        Vmap,
        MirVrepM,
        AbnEdgesM,
        Target,
        AllCallerClobs,
        Valtbl,
        FnLblMap,
        NhrM,
        xa_air_int_fn_layout(AirFn, Target),
        case al_truthy(CspOn) of true -> xa_be_a64_cold_csp_ok_p(AirFn); false -> nil end
    ]),
    Bres = xa_be_a64_mir_blocks_loop_scan(0, Nblks, Menv, nil, 0, nil, [0, nil, nil, #{}]),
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
        al_nth(3, Bres),
        al_nth(4, Bres),
        al_nth(5, Bres)
    ].

%% Build the AArch64 MIR function, vreg/block maps, representation map, and closure-self vregs for RA.
xa_be_a64_build_mir(AirFn, Target) ->
    Blocks = xa_air_fn_blocks(AirFn),
    Nblks = xa_air_v_nblks(Blocks),
    Valtbl = xa_air_fn_valtbl(AirFn),
    Vars = xa_air_v_ordered_vars(AirFn),
    Vr = xa_air_ra_bridge_vregs_v(Vars, Valtbl),
    Vmap = al_nth(0, Vr),
    VrepM = al_nth(1, Vr),
    Vregs = al_nth(2, Vr),
    Bmap = xa_air_ra_bridge_blk_map_loop(Blocks, 0, Nblks, #{}),
    Bpvids = xa_air_ra_bridge_blk_param_vids_loop(Blocks, 0, Nblks, Vmap, nil),
    AbnEdgesM = case ((Nblks =:= 0) orelse (not al_truthy(xa_be_a64_any_handler_blk_p(Blocks, 0, Nblks)))) of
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
    AllCallerClobs = xa_air_ra_tgt_all_caller(Target),
    MirVrepM = case al_truthy(xa_be_a64_vregs_has_fp_p(Vregs, 0, al_len(Vregs))) of
        true -> VrepM;
        false -> nil
    end,
    Bres = xa_be_a64_mir_blocks_loop_cs(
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
        nil,
        nil,
        nil,
        nil,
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

%% Lower one AIR `c` instruction (`call`, `call.u`, `call.rt`, `call.ext*`, `call.clo`). A cold-safepoint call (MIR flag
%% 256, bound to its RA save plan by xa-be-a64-csp-call-sites) is wrapped inline on the main stream: saves before the
%% argument staging, then the ordinary call and result capture, then reloads and the GC save-slot nil scrub.
xa_be_a64_lower_inst_op_c(Ins, Ctx, St, Opstr, Args, Dsts, Valtbl) ->
    Saves = xa_be_a64_csp_site_saves(xa_be_a64_fr_csp_call_sites(al_at(Ctx, 4)), Ins),
    case (Saves =:= nil orelse Saves =:= []) of
        true -> xa_be_a64_lower_call_core(Ins, Ctx, St, Opstr, Args, Dsts, Valtbl);
        false ->
            Fr = al_at(Ctx, 4),
            St1 = [xa_be_a64_emit_csp_saves_cold_onto(Saves, Fr, al_nth(0, St)), al_nth(1, St), al_nth(2, St)],
            St2 = xa_be_a64_lower_call_core(Ins, Ctx, St1, Opstr, Args, Dsts, Valtbl),
            H1 = xa_be_a64_emit_csp_reloads_cold_onto(Saves, Fr, al_nth(0, St2)),
            [xa_be_a64_emit_csp_scrub_gc_cold_onto(Saves, Fr, nil, H1), al_nth(1, St2), al_nth(2, St2)]
    end.

%% Ordinary lowering of one AIR `c` instruction; direct calls stage arguments and receive results only through the
%% B-owned xa-be-a64-call-stage-args / xa-be-a64-call-recv protocol helpers.
xa_be_a64_lower_call_core(Ins, Ctx, St, Opstr, Args, Dsts, Valtbl) ->
    FnLblMap = al_at(Ctx, 0),
    DataMap = al_at(Ctx, 1),
    LocMap = al_at(Ctx, 2),
    Vmap = al_at(Ctx, 3),
    Fr = al_at(Ctx, 4),
    case ((Opstr =:= "call") orelse (Opstr =:= "call.u")) of
        true -> Cname = xa_air_v_callee_name(Args),
        Flbl = xa_be_a64_fn_lbl(Cname, FnLblMap),
        UseCntM = al_at(Ctx, 8),
        St0 = case al_truthy(xa_be_a64_dsts_need_mv_p(Dsts, UseCntM, nil)) of
            true -> xa_be_a64_emit(['str-x', 31, 28, 224], St);
            false -> St
        end,
        St1 = begin
            _Th1 = St0,
            _Th2 = xa_be_a64_call_stage_args(Ins, Args, Valtbl, LocMap, Vmap, Fr, DataMap, _Th1),
            xa_be_a64_emit([bl, Flbl], _Th2)
        end,
        xa_be_a64_call_recv(Ins, Dsts, LocMap, Vmap, Fr, UseCntM, St1);
        false -> case (Opstr =:= "call.rt") of
            true -> xa_be_a64_emit_call_rt_ex(Dsts, Args, LocMap, Vmap, Fr, Valtbl, DataMap, al_at(Ctx, 8), St);
            false -> case ((Opstr =:= "call.ext") orelse (Opstr =:= "call.ext.raw")) of
                true -> CmodC = case (al_len(Ctx) > 13) of
                    true -> al_at(Ctx, 13);
                    false -> nil
                end,
                Td = case (CmodC =:= nil orelse CmodC =:= []) of
                    true -> nil;
                    false -> xa_cmod_target_desc(CmodC)
                end,
                xa_be_a64_emit_call_ext(
                    (Opstr =:= "call.ext.raw"),
                    Dsts,
                    Args,
                    LocMap,
                    Vmap,
                    Fr,
                    Valtbl,
                    DataMap,
                    CmodC,
                    Td,
                    St
                );
                false -> case (Opstr =:= "call.clo") of
                    true -> xa_be_a64_emit_call_clo_ex(Dsts, Args, LocMap, Vmap, Fr, Valtbl, DataMap, al_at(Ctx, 8), St);
                    false -> error(("Unsupported AIR-L instruction in xa_be_a64: " ++ Opstr))
                end
            end
        end
    end.

%% True for an AIR opcode string A1 may turn into a cold safepoint call.
xa_be_a64_csp_call_op_p(Op) ->
    ((Op =:= "call") orelse (Op =:= "call.u") orelse (Op =:= "call.rt")).

%% True when instructions [i, n) open no catch or arena region (`h.catch.enter`, `h.arena.enter`, `h.arena.exit`).
xa_be_a64_csp_insts_ok_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(begin
            Op = xa_be_a64_op_str(xa_air_inst_op(xa_air_v_inst_at(Insts, I))),
            ((Op =:= "h.catch.enter") orelse (Op =:= "h.arena.enter") orelse (Op =:= "h.arena.exit"))
        end) of
            true -> nil;
            false -> xa_be_a64_csp_insts_ok_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% True when blocks [i, n) hold no `handler` block and no catch or arena region.
xa_be_a64_csp_blks_ok_p(Blocks, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(begin
            Ba = xa_air_blk_attrs(xa_air_v_blk_at(Blocks, I)),
            case (is_list(Ba) andalso Ba =/= []) of
                true ->
                    xa_air_v_has_attr_p(Ba, "handler");
                false -> nil
            end
        end) of
            true -> nil;
            false -> case (not al_truthy(begin
                Insts = xa_air_blk_insts(xa_air_v_blk_at(Blocks, I)),
                xa_be_a64_csp_insts_ok_p(Insts, 0, xa_air_v_ninsts(Insts))
            end)) of
                true -> nil;
                false -> xa_be_a64_csp_blks_ok_p(Blocks, al_wrap((I + 1)), N)
            end
        end
    end.

%% Count the instructions of blocks [i, n) that are `eq` to `ins` (shared instruction objects bind ambiguously).
xa_be_a64_csp_count_eq(Blocks, I, N, Ins, K) ->
    case (I >= N) of
        true -> K;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blocks, I)),
            xa_be_a64_csp_count_eq(
                Blocks,
                al_wrap((I + 1)),
                N,
                Ins,
                xa_be_a64_csp_count_eq_insts(Insts, 0, xa_air_v_ninsts(Insts), Ins, K)
            )
    end.

%% Count the instructions of insts[i, n) that are `eq` to `ins`, added to `k`.
xa_be_a64_csp_count_eq_insts(Insts, I, N, Ins, K) ->
    case (I >= N) of
        true -> K;
        false -> case (xa_air_v_inst_at(Insts, I) =:= Ins) of
            true -> xa_be_a64_csp_count_eq_insts(Insts, al_wrap((I + 1)), N, Ins, al_wrap((K + 1)));
            false -> xa_be_a64_csp_count_eq_insts(Insts, al_wrap((I + 1)), N, Ins, K)
        end
    end.

%% True when no candidate call in insts[i, n) (a cold block's instructions) is an instruction object shared with another
%% position of `blocks`; the emitter binds a call to its save plan by object identity, so sharing turns conversion off.
xa_be_a64_csp_cold_unshared_p(Insts, I, N, Blocks, Nb) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(begin
            Ins = xa_air_v_inst_at(Insts, I),
            case al_truthy(xa_be_a64_csp_call_op_p(xa_be_a64_op_str(xa_air_inst_op(Ins)))) of
                true ->
                    (xa_be_a64_csp_count_eq(Blocks, 0, Nb, Ins, 0) > 1);
                false -> nil
            end
        end) of
            true -> nil;
            false -> xa_be_a64_csp_cold_unshared_p(Insts, al_wrap((I + 1)), N, Blocks, Nb)
        end
    end.

%% True when every cold block of [i, n) satisfies xa-be-a64-csp-cold-unshared-p.
xa_be_a64_csp_blks_unshared_p(Blocks, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(begin
            Blk = xa_air_v_blk_at(Blocks, I),
            case al_pairp(xa_air_blk_attrs(Blk)) of
                true ->
                    case al_truthy(xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "cold")) of
                        true ->
                            (not al_truthy(xa_be_a64_csp_cold_unshared_p(
            xa_air_blk_insts(Blk),
            0,
            xa_air_v_ninsts(xa_air_blk_insts(Blk)),
            Blocks,
            N
        )));
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> nil;
            false -> xa_be_a64_csp_blks_unshared_p(Blocks, al_wrap((I + 1)), N)
        end
    end.

%% Function-level gate of A1 cold-safepoint calls: no handler, catch or arena region, no ISR or preemptive-ACR attribute,
%% and no cold candidate call sharing its instruction object with another position.
xa_be_a64_cold_csp_ok_p(AirFn) ->
    Attrs = xa_air_fn_attrs(AirFn),
    Blocks = xa_air_fn_blocks(AirFn),
    Nb = xa_air_v_nblks(Blocks),
    case (not al_truthy(xa_air_v_has_attr_p(Attrs, "isr"))) of
        true ->
            case (not al_truthy(xa_air_v_has_attr_p(Attrs, "acr-preempt"))) of
                true ->
                    case al_truthy(xa_be_a64_csp_blks_ok_p(Blocks, 0, Nb)) of
                        true ->
                            xa_be_a64_csp_blks_unshared_p(Blocks, 0, Nb);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Compile-mode gate of A1 cold-safepoint calls: off for the O(N) fast allocator and sandboxed compiles (`fast-ra-p`,
%% the sandbox flag) and for every ACR compile (preemptive by its cflags, cooperative by the ACR builtin closure labels
%% xa-acr-rt-bclo-fn-lbls adds to its function label map), whose cold calls stay ordinary calls.
xa_be_a64_csp_mode_ok_p(Cmod, FastRaP, FnLblMap) ->
    (not (al_truthy(FastRaP) orelse
    al_truthy(xa_cmod_sandbox_p(Cmod)) orelse
    al_truthy(xa_cmod_acr_preempt_p(Cmod)) orelse
    ((not (FnLblMap =:= nil orelse FnLblMap =:= [])) andalso
        (not is_number(FnLblMap)) andalso
        (not al_null(maps:get("__acr_b_self", FnLblMap, nil)))))).

%% Turn the MIR of a `call`, `call.u` or `call.rt` in a cold block into a cold safepoint (flag 256, no clobbers) when its
%% safepoint bit `1` survived NHR demotion and its call bit `2` is set; every other instruction is returned unchanged.
xa_be_a64_mir_cold_call(Op, Mi) ->
    Fl = xa_air_ra_minst_flags(Mi),
    case (((Fl band 259) =:= 3) andalso al_truthy(xa_be_a64_csp_call_op_p(Op))) of
        true -> xa_air_ra_mk_minst(al_at(Mi, 0), al_at(Mi, 1), al_at(Mi, 2), nil, (Fl bor 256));
        false -> Mi
    end.

%% Save entries bound to the AIR call object `ins` in the frame's cold-safepoint call sites, or nil.
xa_be_a64_csp_site_saves(Sites, Ins) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Sites)) =:= Ins) of
            true -> al_cdr(al_car(Sites));
            false -> xa_be_a64_csp_site_saves(al_cdr(Sites), Ins)
        end
    end.

%% Walk insts[i, n) of one block starting at linear position `bstart`: `(sites . bound)` with each call whose position
%% `bstart + 2*(i+1)` holds a plan entry in `pm` consed onto `sites`, and every bound position (call or `l.alloc`)
%% counted in `bound`.
xa_be_a64_csp_sites_insts(Insts, I, N, Bstart, Pm, Sites, Bound) ->
    case (I >= N) of
        true -> al_cons(Sites, Bound);
        false ->
            Ipos = al_wrap((Bstart + al_wrap((2 * al_wrap((I + 1)))))),
            Saves = maps:get(Ipos, Pm, nil),
            case (Saves =:= nil orelse Saves =:= []) of
                true -> xa_be_a64_csp_sites_insts(Insts, al_wrap((I + 1)), N, Bstart, Pm, Sites, Bound);
                false ->
                    Ins = xa_air_v_inst_at(Insts, I),
                    Op = xa_be_a64_op_str(xa_air_inst_op(Ins)),
                    case al_truthy(xa_be_a64_csp_call_op_p(Op)) of
                        true -> xa_be_a64_csp_sites_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Bstart,
                            Pm,
                            al_cons(al_cons(Ins, Saves), Sites),
                            al_wrap((Bound + 1))
                        );
                        false -> case (Op =:= "l.alloc") of
                            true -> xa_be_a64_csp_sites_insts(Insts, al_wrap((I + 1)), N, Bstart, Pm, Sites, al_wrap((Bound + 1)));
                            false -> xa_be_a64_csp_sites_insts(Insts, al_wrap((I + 1)), N, Bstart, Pm, Sites, Bound)
                        end
                    end
            end
    end.

%% Walk blocks [i, n) with xa-be-a64-csp-sites-insts using the RA block spans `spans`.
xa_be_a64_csp_sites_blks(Blocks, I, N, Spans, Pm, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Bs = maps:get(I, Spans, nil),
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blocks, I)),
            xa_be_a64_csp_sites_blks(
                Blocks,
                al_wrap((I + 1)),
                N,
                Spans,
                Pm,
                case (Bs =:= nil orelse Bs =:= []) of
                    true -> Acc;
                    false ->
                        xa_be_a64_csp_sites_insts(
                            Insts,
                            0,
                            xa_air_v_ninsts(Insts),
                            al_car(Bs),
                            Pm,
                            al_car(Acc),
                            al_cdr(Acc)
                        )
                end
            )
    end.

%% Bind every cold-safepoint call of `air-fn` to its RA save entries: `((ins . saves) ...)`, nil without a save plan.
%% Fails the compile when a plan position names no `l.alloc` and no A1 call, so a plan can never be silently dropped.
xa_be_a64_csp_call_sites(AirFn, RaRes) ->
    Plan = xa_air_ra_res_save_plan(RaRes),
    case (Plan =:= nil orelse Plan =:= []) of
        true -> nil;
        false ->
            Pm = xa_be_a64_save_plan_map(Plan, #{}),
            Blocks = xa_air_fn_blocks(AirFn),
            R = xa_be_a64_csp_sites_blks(
                Blocks,
                0,
                xa_air_v_nblks(Blocks),
                xa_air_ra_ivinfo_blk_spans(xa_air_ra_res_ivinfo(RaRes)),
                Pm,
                al_cons(nil, 0)
            ),
            case (al_cdr(R) =:= al_len(Pm)) of
                true -> al_car(R);
                false -> error(("A64 cold safepoint: save plan position bound to no l.alloc or call in " ++ xa_air_fn_name(AirFn)))
            end
    end.

%% Collect all rodata pool labels referenced by `adr-lbl`/`adrp`/`add-lo12` in AArch64 MIR `insts`.
xa_be_a64_t2_collect_ro_lbls(Insts, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Insts),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            Lbl = case (((Op =:= 'adr-lbl') orelse (Op =:= adrp)) andalso
                (xa_list_len(Ins) >= 3) andalso
                is_list(al_nth(2, Ins))) of
                true -> al_nth(2, Ins);
                false -> case ((Op =:= 'add-lo12') andalso (xa_list_len(Ins) >= 4) andalso is_list(al_nth(3, Ins))) of
                    true -> al_nth(3, Ins);
                    false -> nil
                end
            end,
            xa_be_a64_t2_collect_ro_lbls(
                al_cdr(Insts),
                case is_list(Lbl) of
                    true -> al_put(Acc, Lbl, true);
                    false -> Acc
                end
            )
    end.

%% Scan reversed `xcmdata` for immutable 8B AArch64 pool entries `(50) (0 lbl) (46 bits)` whose `lbl` is in `want`.
xa_be_a64_t2_rodata_scan(Xs, Want, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            D0 = al_car(Xs),
            R1 = al_cdr(Xs),
            case ((is_list(D0) andalso D0 =/= []) andalso
                (al_car(D0) =:= 46) andalso
                is_number(al_car(al_cdr(D0))) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                al_pairp(al_car(R1)) andalso
                (al_car(al_car(R1)) =:= 0) andalso
                is_list(al_car(al_cdr(al_car(R1)))) andalso
                maps:is_key(al_car(al_cdr(al_car(R1))), Want) andalso
                (not maps:is_key(al_car(al_cdr(al_car(R1))), Seen)) andalso
                al_pairp(al_cdr(R1)) andalso
                (al_car(al_cdr(R1)) =:= [50])) of
                true ->
                    Lbl = al_car(al_cdr(al_car(R1))),
                    Bits = al_car(al_cdr(D0)),
                    Row = (" (" ++ (xa_ir_sexp_esc(Lbl) ++ (" " ++ (al_str(Bits) ++ ")")))),
                    xa_be_a64_t2_rodata_scan(al_cdr(R1), Want, al_put(Seen, Lbl, true), (Row ++ Acc));
                false -> xa_be_a64_t2_rodata_scan(R1, Want, Seen, Acc)
            end
    end.

%% Format optional ` (rodata (LBL BITS) ...)` evidence section for AArch64 rodata constants referenced in `ir-list`.
xa_be_a64_t2_fmt_rodata(IrList, Xcmdata) ->
    case (Xcmdata =:= nil orelse Xcmdata =:= []) of
        true -> "";
        false ->
            Want = xa_be_a64_t2_collect_ro_lbls(IrList, #{}),
            case (al_len(Want) =:= 0) of
                true -> "";
                false ->
                    Rows = xa_be_a64_t2_rodata_scan(Xcmdata, Want, #{}, ""),
                    case (Rows =:= "") of
                        true -> "";
                        false -> (" (rodata" ++ (Rows ++ ")"))
                    end
            end
    end.

%% Root symbol of AArch64 MIR dumps: the versioned `xa-air-a64-mir-dump-v2` whose entries carry mandatory evidence.
xa_be_a64_mir_dump_root() ->
    "xa-air-a64-mir-dump-v2".

%% Text appended to one AArch64 dump entry for AIR function `afn`, MIR `ir-list` and `xcmdata`: combines the `csp-v1`
%% section with xa-be-a64-tier2-dump-ev and optional `(rodata ...)` for Tier-2 out-slot pool constants.
xa_be_a64_mir_dump_ev_data(Afn, IrList, Xcmdata) ->
    T2 = case (Afn =:= nil orelse Afn =:= []) of
        true -> "";
        false -> xa_be_a64_tier2_dump_ev(Afn, IrList)
    end,
    Csp = xa_be_a64_csp_ev_text(xa_air_list_to_vec(IrList)),
    Ro = case ((not (T2 =:= "")) andalso (xa_be_a64_tier2_out_bytes(Afn) > 0)) of
        true -> xa_be_a64_t2_fmt_rodata(IrList, Xcmdata);
        false -> ""
    end,
    (" (ev 1 " ++ (Csp ++ case (T2 =:= "") of
    true -> ")";
    false -> (" " ++ (T2 ++ (Ro ++ ")")))
end)).

%% Text appended to one AArch64 dump entry for AIR function `afn` and its final MIR `ir-list` without rodata pool data.
xa_be_a64_mir_dump_ev(Afn, IrList) ->
    xa_be_a64_mir_dump_ev_data(Afn, IrList, nil).

%% Header of a Typed Alien-S AArch64 MIR dump in `mode`: the versioned `-v2` root with no AIR-H and no AIR-L text (the
%% verified module `air-l` is a privileged Layer-0 module, which alien-ir-verify refuses to check as user AIR-L), so its
%% entries carry the AIR-free csp-v1 evidence (empty binding, no site).
xa_be_a64_mir_dump_head(Mode, AirH, AirL) ->
    ("(xa-air-a64-mir-dump-v2 \"" ++ (Mode ++ "\" nil nil\n")).

%% True for a machine instruction that ends a straight-line run: a label, branch, call, return or trap.
xa_be_a64_csp_ev_cut_p(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cbz; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= cbnz; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= tbz; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= tbnz; AlCase_1 =:= 'tbnz-far'; AlCase_1 =:= ret; AlCase_1 =:= br; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= brk -> true;
        _ -> nil
    end.

%% Noreturn routine set of the evidence (`bl` of one followed by `brk #0` is a `(rt trap)`): every `rt_err_*` except
%% returning `rt_err_i64_msg`, plus the bounds, divide, stack, fuel, capability, out-of-memory and fatal traps.
xa_be_a64_csp_ev_noreturn_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case (not (Lbl =:= "rt_err_i64_msg")) of
                true ->
                    case case (al_len(Lbl) >= 7) of true -> string_eq_at(Lbl, 0, "rt_err_"); false -> nil end of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((Lbl =:= "rt_prim_oob") orelse
                                (Lbl =:= "rt_prim_oob_val") orelse
                                (Lbl =:= "rt_div_zero") orelse
                                (Lbl =:= "rt_sb_stack_err") orelse
                                (Lbl =:= "rt_sandbox_fuel_err") orelse
                                (Lbl =:= "rt_sb_cap_err") orelse
                                (Lbl =:= "rt_gc_oom") orelse
                                (Lbl =:= "rt_fatal_str"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Constant held by GPR `r` at index `k` from a `movz`/`movk` chain in v[i, k) of a prologue region (xzr is 0), or -1
%% when unknown; an `add`/`sub` into `r` forgets it.
xa_be_a64_csp_ev_const(V, I, K, R, Acc) ->
    case (R =:= 31) of
        true -> 0;
        false -> case (I >= K) of
            true -> Acc;
            false -> Ins = al_at(V, I),
            xa_be_a64_csp_ev_const(
                V,
                al_wrap((I + 1)),
                K,
                R,
                case ((al_car(Ins) =:= movz) andalso (al_nth(1, Ins) =:= R)) of
                    true -> al_wrap((al_nth(2, Ins) bsl (al_wrap((16 * al_nth(3, Ins))) band 63)));
                    false -> case ((al_car(Ins) =:= movk) andalso (al_nth(1, Ins) =:= R) andalso (Acc >= 0)) of
                        true -> (al_wrap((Acc - (Acc band al_wrap((65535 bsl (al_wrap((16 * al_nth(3, Ins))) band 63)))))) bor al_wrap((al_nth(2, Ins) bsl (al_wrap((16 * al_nth(3, Ins))) band 63))));
                        false -> case (((al_car(Ins) =:= 'add-i') orelse (al_car(Ins) =:= 'sub-i') orelse (al_car(Ins) =:= 'sub-i12')) andalso
                            (al_nth(1, Ins) =:= R)) of
                            true -> -1;
                            false -> Acc
                        end
                    end
                end
            )
        end
    end.

%% Index of the first `(stp-pre 29 30 31 -2)` frame push in v[i, n), or -1.
xa_be_a64_csp_ev_push(V, I, N) ->
    case (I >= N) of
        true -> -1;
        false -> case (al_at(V, I) =:= ['stp-pre', 29, 30, 31, -2]) of
            true -> I;
            false -> xa_be_a64_csp_ev_push(V, al_wrap((I + 1)), N)
        end
    end.

%% `(base lo . hi)` byte span of a store (stur/str x/d/w/h/b/s/q, stp-off, stp-d-off, stp-q-off), else nil.
xa_be_a64_csp_ev_st_span(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-d' -> [al_nth(2, Ins) | al_cons(al_nth(3, Ins), al_wrap((al_nth(3, Ins) + 8)))];
        AlCase_2 when AlCase_2 =:= 'stur-w'; AlCase_2 =:= 'str-w'; AlCase_2 =:= 'stur-s'; AlCase_2 =:= 'str-s' -> [al_nth(2, Ins) | al_cons(al_nth(3, Ins), al_wrap((al_nth(3, Ins) + 4)))];
        AlCase_3 when AlCase_3 =:= 'stur-h'; AlCase_3 =:= 'str-h' -> [al_nth(2, Ins) | al_cons(al_nth(3, Ins), al_wrap((al_nth(3, Ins) + 2)))];
        AlCase_4 when AlCase_4 =:= 'stur-b'; AlCase_4 =:= 'str-b' -> [al_nth(2, Ins) | al_cons(al_nth(3, Ins), al_wrap((al_nth(3, Ins) + 1)))];
        AlCase_5 when AlCase_5 =:= 'stur-q'; AlCase_5 =:= 'str-q' -> [al_nth(2, Ins) | al_cons(al_nth(3, Ins), al_wrap((al_nth(3, Ins) + 16)))];
        AlCase_6 when AlCase_6 =:= 'stp-off'; AlCase_6 =:= 'stp-d-off' -> [al_nth(3, Ins) | al_cons(al_wrap((8 * al_nth(4, Ins))), al_wrap((al_wrap((8 * al_nth(4, Ins))) + 16)))];
        'stp-q-off' -> [al_nth(3, Ins) | al_cons(al_wrap((16 * al_nth(4, Ins))), al_wrap((al_wrap((16 * al_nth(4, Ins))) + 32)))];
        _ -> nil
    end.

%% Association pair of key `k` in alist `xs`, or nil.
xa_be_a64_csp_ev_assq(K, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Xs)) =:= K) of
            true -> al_car(Xs);
            false -> xa_be_a64_csp_ev_assq(K, al_cdr(Xs))
        end
    end.

%% `(lo . hi)` x29-relative span of store `ins` under the x29-derived address registers `xb`, or nil.
xa_be_a64_csp_ev_fspan(Ins, Xb) ->
    Sp = xa_be_a64_csp_ev_st_span(Ins),
    Base = case (is_list(Sp) andalso Sp =/= []) of
        true -> al_car(Sp);
        false -> -1
    end,
    Hit = xa_be_a64_csp_ev_assq(Base, Xb),
    Adj = case (Base =:= 29) of
        true -> 0;
        false -> case (is_list(Hit) andalso Hit =/= []) of
            true -> al_cdr(Hit);
            false -> nil
        end
    end,
    case (Adj =:= nil orelse Adj =:= []) of
        true -> nil;
        false -> al_cons(al_wrap((Adj + al_car(al_cdr(Sp)))), al_wrap((Adj + al_cdr(al_cdr(Sp)))))
    end.

%% `xb` without the entries of register `r` (order kept).
xa_be_a64_csp_ev_xb_drop(R, Xb) ->
    xa_be_a64_csp_ev_xb_drop_acc(R, Xb, nil).

%% Tail loop of xa-be-a64-csp-ev-xb-drop accumulating the kept entries in reverse on `acc`.
xa_be_a64_csp_ev_xb_drop_acc(R, Xb, Acc) ->
    case (Xb =:= nil orelse Xb =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(al_car(Xb)) =:= R) of
            true -> xa_be_a64_csp_ev_xb_drop_acc(R, al_cdr(Xb), Acc);
            false -> xa_be_a64_csp_ev_xb_drop_acc(R, al_cdr(Xb), al_cons(al_car(Xb), Acc))
        end
    end.

%% `xb` after a prologue-region instruction: `add-i`/`sub-i`/`add-i12`/`sub-i12 x16|x17, base, #imm` from x29 or a
%% recorded x16/x17 frame address record a frame address (`i12` forms shifted by 12); any other write of x16/x17
%% forgets one. alien-ir-verify tracks the same addresses.
xa_be_a64_csp_ev_xb_step(Ins, Xb) ->
    Op = al_car(Ins),
    D = al_nth(1, Ins),
    Sc = case ((Op =:= 'add-i12') orelse (Op =:= 'sub-i12')) of
        true -> 4096;
        false -> 1
    end,
    B = case (not is_number(al_nth(2, Ins))) of
        true -> nil;
        false -> case (al_nth(2, Ins) =:= 29) of
            true -> 0;
            false -> H = xa_be_a64_csp_ev_assq(al_nth(2, Ins), Xb),
            case (is_list(H) andalso H =/= []) of
                true -> al_cdr(H);
                false -> nil
            end
        end
    end,
    case (not ((D =:= 16) orelse (D =:= 17))) of
        true -> Xb;
        false -> case ((not (B =:= nil orelse B =:= [])) andalso ((Op =:= 'add-i') orelse (Op =:= 'add-i12'))) of
            true -> al_cons(al_cons(D, al_wrap((B + al_wrap((Sc * al_nth(3, Ins)))))), xa_be_a64_csp_ev_xb_drop(D, Xb));
            false -> case ((not (B =:= nil orelse B =:= [])) andalso ((Op =:= 'sub-i') orelse (Op =:= 'sub-i12'))) of
                true -> al_cons(al_cons(D, al_wrap((B - al_wrap((Sc * al_nth(3, Ins)))))), xa_be_a64_csp_ev_xb_drop(D, Xb));
                false -> case al_pairp(xa_be_a64_csp_ev_st_span(Ins)) of
                    true -> Xb;
                    false -> xa_be_a64_csp_ev_xb_drop(D, Xb)
                end
            end
        end
    end.

%% True when vector register `r` holds a nil vector at `j`: its last `v-dup-gpr` in v(p, j] reads a GPR holding 7.
xa_be_a64_csp_ev_vnil_p(V, P, J, R) ->
    case (J =< P) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_at(V, J),
            ((al_car(Ins) =:= 'v-dup-gpr') andalso (al_nth(2, Ins) =:= R))
        end) of
            true -> (xa_be_a64_csp_ev_const(V, al_wrap((P + 1)), J, al_nth(3, al_at(V, J)), -1) =:= 7);
            false -> xa_be_a64_csp_ev_vnil_p(V, P, al_wrap((J - 1)), R)
        end
    end.

%% True when GPR `r` may source the prologue word at x29 offset `woff` (nil when unknown) at index `i` (push at `p`):
%% `xzr`, a callee-saved GPR `x19..x25`, or `x16`/`x17` holding nil (7), or any known constant for the header word.
xa_be_a64_csp_ev_pro_src_ok(V, P, I, R, Woff) ->
    case (not is_number(R)) of
        true -> nil;
        false -> case ((R =:= 31) orelse ((R >= 19) andalso (R =< 25))) of
            true -> true;
            false -> case ((R =:= 16) orelse (R =:= 17)) of
                true -> C = xa_be_a64_csp_ev_const(V, al_wrap((P + 1)), I, R, -1),
                case (Woff =:= -8) of
                    true -> (C >= 0);
                    false -> (C =:= 7)
                end;
                false -> nil
            end
        end
    end.

%% True for a callee-saved FP register `d8..d15`.
xa_be_a64_csp_ev_fpsave_p(R) ->
    (is_number(R) andalso (R >= 8) andalso (R =< 15)).

%% True for a non-store instruction of the frame-setup sequence: frame pointer and stack adjustments, `x16`/`x17`
%% constants and frame addresses, and the nil vector.
xa_be_a64_csp_ev_pro_op_p(Ins) ->
    case al_car(Ins) of
        'mov-rr' -> (Ins =:= ['mov-rr', 29, 31]);
        AlCase_1 when AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'sub-i12' -> (((al_nth(1, Ins) =:= 31) andalso (al_nth(2, Ins) =:= 31)) orelse
            (((al_nth(1, Ins) =:= 16) orelse (al_nth(1, Ins) =:= 17)) andalso (al_nth(2, Ins) =:= 29)));
        'add-i' -> (((al_nth(1, Ins) =:= 16) orelse (al_nth(1, Ins) =:= 17)) andalso (al_nth(2, Ins) =:= 29));
        'sub-ext' -> ((al_nth(1, Ins) =:= 31) andalso (al_nth(2, Ins) =:= 31));
        AlCase_2 when AlCase_2 =:= movz; AlCase_2 =:= movk -> ((al_nth(1, Ins) =:= 16) orelse (al_nth(1, Ins) =:= 17));
        'v-dup-gpr' -> ((al_nth(3, Ins) =:= 16) orelse (al_nth(3, Ins) =:= 17));
        _ -> nil
    end.

%% True for the instruction at `i` of the prologue region of the push at `p` (`xb`: x29-derived address registers): a
%% frame-setup operation (xa-be-a64-csp-ev-pro-op-p), a frame store of prologue sources (xa-be-a64-csp-ev-pro-src-ok,
%% `d8..d15`, nil vectors) or the uncounted `stp Rt, xzr, [x29, #-16]` raw save. alien-ir-verify recognizes the same
%% region.
xa_be_a64_csp_ev_pro_p(V, P, I, Xb) ->
    Ins = al_at(V, I),
    Fs = xa_be_a64_csp_ev_fspan(Ins, Xb),
    W0 = case (is_list(Fs) andalso Fs =/= []) of
        true -> al_car(Fs);
        false -> nil
    end,
    W1 = case (is_list(Fs) andalso Fs =/= []) of
        true -> al_wrap((al_car(Fs) + 8));
        false -> nil
    end,
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x' -> case (is_list(Fs) andalso Fs =/= []) of
            true ->
                xa_be_a64_csp_ev_pro_src_ok(V, P, I, al_nth(1, Ins), W0);
            false -> nil
        end;
        'stp-off' -> case (is_list(Fs) andalso Fs =/= []) of
            true ->
                case ((al_nth(2, Ins) =:= 31) andalso (al_nth(3, Ins) =:= 29) andalso (al_nth(4, Ins) =:= -2)) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case al_truthy(xa_be_a64_csp_ev_pro_src_ok(V, P, I, al_nth(1, Ins), W0)) of
                            true ->
                                xa_be_a64_csp_ev_pro_src_ok(V, P, I, al_nth(2, Ins), W1);
                            false -> nil
                        end
                end;
            false -> nil
        end;
        AlCase_2 when AlCase_2 =:= 'stur-d'; AlCase_2 =:= 'str-d' -> case (is_list(Fs) andalso Fs =/= []) of
            true ->
                xa_be_a64_csp_ev_fpsave_p(al_nth(1, Ins));
            false -> nil
        end;
        'stp-d-off' -> case (is_list(Fs) andalso Fs =/= []) of
            true ->
                case al_truthy(xa_be_a64_csp_ev_fpsave_p(al_nth(1, Ins))) of
                    true ->
                        xa_be_a64_csp_ev_fpsave_p(al_nth(2, Ins));
                    false -> nil
                end;
            false -> nil
        end;
        AlCase_3 when AlCase_3 =:= 'stur-q'; AlCase_3 =:= 'str-q' -> case (is_list(Fs) andalso Fs =/= []) of
            true ->
                xa_be_a64_csp_ev_vnil_p(V, P, al_wrap((I - 1)), al_nth(1, Ins));
            false -> nil
        end;
        'stp-q-off' -> case (is_list(Fs) andalso Fs =/= []) of
            true ->
                case al_truthy(xa_be_a64_csp_ev_vnil_p(V, P, al_wrap((I - 1)), al_nth(1, Ins))) of
                    true ->
                        xa_be_a64_csp_ev_vnil_p(V, P, al_wrap((I - 1)), al_nth(2, Ins));
                    false -> nil
                end;
            false -> nil
        end;
        _ -> xa_be_a64_csp_ev_pro_op_p(Ins)
    end.

%% First index at or after `i` outside the prologue region of the push at `p`, or n.
xa_be_a64_csp_ev_pro_end(V, P, I, N, Xb) ->
    case (I >= N) of
        true -> N;
        false -> case al_truthy(xa_be_a64_csp_ev_pro_p(V, P, I, Xb)) of
            true -> xa_be_a64_csp_ev_pro_end(V, P, al_wrap((I + 1)), N, xa_be_a64_csp_ev_xb_step(al_at(V, I), Xb));
            false -> I
        end
    end.

%% Index of the count-header store (span covering `[x29 - 8, x29)`) in the region v[i, e), or -1.
xa_be_a64_csp_ev_hdr(V, I, E, Xb) ->
    case (I >= E) of
        true -> -1;
        false ->
            Fs = xa_be_a64_csp_ev_fspan(al_at(V, I), Xb),
            case ((is_list(Fs) andalso Fs =/= []) andalso (al_car(Fs) < 0) andalso (al_cdr(Fs) > -8)) of
                true -> I;
                false -> xa_be_a64_csp_ev_hdr(V, al_wrap((I + 1)), E, xa_be_a64_csp_ev_xb_step(al_at(V, I), Xb))
            end
    end.

%% Index of the last store into `[x29 - 8*(N+1), x29)` in the region v[i, e), at least `last`.
xa_be_a64_csp_ev_pend(V, I, E, Nn, Last, Xb) ->
    case (I >= E) of
        true -> Last;
        false ->
            Fs = xa_be_a64_csp_ev_fspan(al_at(V, I), Xb),
            xa_be_a64_csp_ev_pend(
                V,
                al_wrap((I + 1)),
                E,
                Nn,
                case ((is_list(Fs) andalso Fs =/= []) andalso
                    (al_car(Fs) < 0) andalso
                    (al_cdr(Fs) > al_wrap((-8 * al_wrap((Nn + 1)))))) of
                    true -> I;
                    false -> Last
                end,
                xa_be_a64_csp_ev_xb_step(al_at(V, I), Xb)
            )
    end.

%% Slot count written by the header store at `h` (push at `p`): the constant of `Rt2` of `stp Rt1, Rt2, [x29, #-16]`
%% or of `Rt` of `stur Rt, [x29, #-8]`, else 0.
xa_be_a64_csp_ev_hdr_count(V, P, H) ->
    Ins = al_at(V, H),
    case ((al_car(Ins) =:= 'stp-off') andalso (al_nth(3, Ins) =:= 29) andalso (al_nth(4, Ins) =:= -2)) of
        true -> xa_be_a64_csp_ev_const(V, al_wrap((P + 1)), H, al_nth(2, Ins), -1);
        false -> case ((al_car(Ins) =:= 'stur-x') andalso (al_nth(2, Ins) =:= 29) andalso (al_nth(3, Ins) =:= -8)) of
            true -> xa_be_a64_csp_ev_const(V, al_wrap((P + 1)), H, al_nth(1, Ins), -1);
            false -> 0
        end
    end.

%% `(N . PEND)` of the first counted prologue region of v[i, n) (from a frame push): the slot count its header writes
%% and the index of its last footprint store, or `(0 . -1)` when no region writes a count (frameless, uncounted, bare
%% trap pads).
xa_be_a64_csp_ev_frame_from(V, I, N) ->
    P = xa_be_a64_csp_ev_push(V, I, N),
    E = case (P < 0) of
        true -> -1;
        false -> xa_be_a64_csp_ev_pro_end(V, P, al_wrap((P + 1)), N, nil)
    end,
    H = case (P < 0) of
        true -> -1;
        false -> xa_be_a64_csp_ev_hdr(V, al_wrap((P + 1)), E, nil)
    end,
    Nn = case (H < 0) of
        true -> 0;
        false -> xa_be_a64_csp_ev_hdr_count(V, P, H)
    end,
    case (P < 0) of
        true -> al_cons(0, -1);
        false -> case (Nn > 0) of
            true -> al_cons(Nn, xa_be_a64_csp_ev_pend(V, al_wrap((P + 1)), E, Nn, H, nil));
            false -> xa_be_a64_csp_ev_frame_from(V, al_wrap((P + 1)), N)
        end
    end.

%% `(N . PEND)` of machine vector `v` (xa-be-a64-csp-ev-frame-from over the whole vector).
xa_be_a64_csp_ev_frame(V) ->
    xa_be_a64_csp_ev_frame_from(V, 0, al_len(V)).

%% True when v[i, ...) reaches `ret` through straight-line code, with no label, call, trap or branch.
xa_be_a64_csp_ev_ret_ahead_p(V, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case (al_car(al_at(V, I)) =:= ret) of
            true -> true;
            false -> case al_truthy(xa_be_a64_csp_ev_cut_p(al_at(V, I))) of
                true -> nil;
                false -> xa_be_a64_csp_ev_ret_ahead_p(V, al_wrap((I + 1)), N)
            end
        end
    end.

%% True when the instructions after the `bl rt_b_error` at `k - 1` are the stage-slot scrub (`movz x16, #7`, X stores
%% of x16 to the frame, single, pair or through the far-offset `sub x17, x29, #k` address) followed by the exact
%% forwarding epilogue of xa-be-a64-emit-mv-fwd-epilogue (`ldr x16, [x28, #224]`, `cmp x16, x29`, `b.ne L`, the marker
%% forward, `L:`) and straight-line code to `ret`. alien-ir-verify applies the same rule.
xa_be_a64_csp_ev_fwd_p(V, K, N) ->
    J = xa_be_a64_csp_ev_scrub_end(V, K, N),
    case (al_wrap((J + 5)) < N) of
        true ->
            case (al_at(V, J) =:= ['ldr-x', 16, 28, 224]) of
                true ->
                    case (al_at(V, al_wrap((J + 1))) =:= ['cmp-r', 16, 29]) of
                        true ->
                            case (al_car(al_at(V, al_wrap((J + 2)))) =:= bcond) of
                                true ->
                                    case (al_nth(1, al_at(V, al_wrap((J + 2)))) =:= "ne") of
                                        true ->
                                            case (al_at(V, al_wrap((J + 3))) =:= ['ldr-x', 16, 29, 0]) of
                                                true ->
                                                    case (al_at(V, al_wrap((J + 4))) =:= ['str-x', 16, 28, 224]) of
                                                        true ->
                                                            case (al_at(V, al_wrap((J + 5))) =:= [lbl, al_nth(2, al_at(V, al_wrap((J + 2))))]) of
                                                                true ->
                                                                    xa_be_a64_csp_ev_ret_ahead_p(V, al_wrap((J + 6)), N);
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

%% Index after the stage-slot scrub starting at `k` (xa-be-a64-csp-ev-fwd-p).
xa_be_a64_csp_ev_scrub_end(V, K, N) ->
    case (K >= N) of
        true -> K;
        false ->
            Ins = al_at(V, K),
            case (Ins =:= [movz, 16, 7, 0]) of
                true -> xa_be_a64_csp_ev_scrub_end(V, al_wrap((K + 1)), N);
                false -> case (((al_car(Ins) =:= 'stur-x') orelse (al_car(Ins) =:= 'str-x')) andalso
                    (al_nth(1, Ins) =:= 16) andalso
                    (al_nth(2, Ins) =:= 29)) of
                    true -> xa_be_a64_csp_ev_scrub_end(V, al_wrap((K + 1)), N);
                    false -> case ((al_car(Ins) =:= 'stp-off') andalso
                        (al_nth(1, Ins) =:= 16) andalso
                        (al_nth(2, Ins) =:= 16) andalso
                        (al_nth(3, Ins) =:= 29)) of
                        true -> xa_be_a64_csp_ev_scrub_end(V, al_wrap((K + 1)), N);
                        false -> case (((al_car(Ins) =:= 'sub-i') orelse (al_car(Ins) =:= 'sub-i12')) andalso
                            (al_nth(1, Ins) =:= 17) andalso
                            (al_nth(2, Ins) =:= 29) andalso
                            (al_wrap((K + 1)) < N) andalso
                            al_truthy(begin
                                Nx = al_at(V, al_wrap((K + 1))),
                                (((al_car(Nx) =:= 'stur-x') orelse (al_car(Nx) =:= 'str-x')) andalso
                                    (al_nth(1, Nx) =:= 16) andalso
                                    (al_nth(2, Nx) =:= 17))
                            end)) of
                            true -> xa_be_a64_csp_ev_scrub_end(V, al_wrap((K + 2)), N);
                            false -> K
                        end
                    end
                end
            end
    end.

%% Origin text of the call at index `k` of `v` (`n` instructions): `(rt trap)`, `(rt trap-user)`, `(rt alloc)`,
%% `(call "sym")` or `(icall)`.
xa_be_a64_csp_ev_origin(V, K, N) ->
    Ins = al_at(V, K),
    Tgt = al_nth(1, Ins),
    case (al_car(Ins) =:= blr) of
        true -> "(icall)";
        false -> case (al_truthy(xa_be_a64_csp_ev_noreturn_p(Tgt)) andalso
            (al_wrap((K + 1)) < N) andalso
            (al_car(al_at(V, al_wrap((K + 1)))) =:= brk)) of
            true -> "(rt trap)";
            false -> case ((Tgt =:= "rt_b_error") andalso al_truthy(xa_be_a64_csp_ev_fwd_p(V, al_wrap((K + 1)), N))) of
                true -> "(rt trap-user)";
                false -> case (Tgt =:= "rt_alloc") of
                    true -> "(rt alloc)";
                    false -> case is_list(Tgt) of
                        true -> ("(call " ++ (xa_ir_sexp_esc(Tgt) ++ ")"));
                        false -> "(icall)"
                    end
                end
            end
        end
    end.

%% Text of the `(calls ...)` records of every `bl` / `blr` in v[i, n), accumulated in reverse on `acc`.
xa_be_a64_csp_ev_calls(V, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Op = al_car(al_at(V, I)),
            case ((Op =:= bl) orelse (Op =:= blr)) of
                true ->
                    O = xa_be_a64_csp_ev_origin(V, I, N),
                    xa_be_a64_csp_ev_calls(
                        V,
                        al_wrap((I + 1)),
                        N,
                        al_cons((" (" ++ (al_str(I) ++ (" " ++ (O ++ case al_truthy(string_eq_at(O, 0, "(rt trap")) of
                            true -> " 0)";
                            false -> " 1)"
                        end)))), Acc)
                    );
                false -> xa_be_a64_csp_ev_calls(V, al_wrap((I + 1)), N, Acc)
            end
    end.

%% True for a caller-saved register `(kind . id)` a save plan may hold (`x0..x15`, `d0..d7`, `d16..d31`).
xa_be_a64_csp_ev_cs_p(Kind, R) ->
    case is_number(R) of
        true ->
            case (R >= 0) of
                true ->
                    case (Kind =:= x) of
                        true -> (R =< 15);
                        false -> ((R =< 31) andalso ((R =< 7) orelse (R >= 16)))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% `xb` (x29-relative address registers) after `ins`: moves and immediate adds and subtracts from x29 or a recorded
%% register record an exact offset (`i12` forms shifted by 12), any other write of a register drops it, labels clear all.
xa_be_a64_csp_ev_axb(Ins, Xb) ->
    Op = al_car(Ins),
    D = al_nth(1, Ins),
    B = case is_number(al_nth(2, Ins)) of
        true ->
            case (al_nth(2, Ins) =:= 29) of
                true -> 0;
                false ->
                    H = xa_be_a64_csp_ev_assq(al_nth(2, Ins), Xb),
                    case (is_list(H) andalso H =/= []) of
                        true -> al_cdr(H);
                        false -> nil
                    end
            end;
        false -> nil
    end,
    K = case ((Op =:= 'add-i12') orelse (Op =:= 'sub-i12')) of
        true -> al_wrap((al_nth(3, Ins) * 4096));
        false -> case ((Op =:= 'add-i') orelse (Op =:= 'sub-i')) of
            true -> al_nth(3, Ins);
            false -> 0
        end
    end,
    case (Op =:= lbl) of
        true -> nil;
        false -> case ((Op =:= bl) orelse (Op =:= blr)) of
            true -> nil;
            false -> case (is_number(D) andalso
                (D < 29) andalso
                (not (B =:= nil orelse B =:= [])) andalso
                ((Op =:= 'mov-rr') orelse (Op =:= 'add-i') orelse (Op =:= 'add-i12'))) of
                true -> al_cons(al_cons(D, al_wrap((B + K))), xa_be_a64_csp_ev_xb_drop(D, Xb));
                false -> case (is_number(D) andalso
                    (D < 29) andalso
                    (not (B =:= nil orelse B =:= [])) andalso
                    ((Op =:= 'sub-i') orelse (Op =:= 'sub-i12'))) of
                    true -> al_cons(al_cons(D, al_wrap((B - K))), xa_be_a64_csp_ev_xb_drop(D, Xb));
                    false -> case (is_number(D) andalso
                        al_pairp(xa_be_a64_csp_ev_assq(D, Xb)) andalso
                        (not al_pairp(xa_be_a64_csp_ev_st_span(Ins)))) of
                        true -> xa_be_a64_csp_ev_xb_drop(D, Xb);
                        false -> Xb
                    end
                end
            end
        end
    end.

%% Frame span vectors `(vec stores loads)` of v[j, n): `stores[j] = (lo . hi)` and `loads[j] = (off . width)` for the
%% frame accesses through x29 or an adjacent x29-relative address register (alien-ir-verify recognizes the same spans).
xa_be_a64_csp_ev_spans(V, J, N, Xb, Sa, La) ->
    case (J >= N) of
        true -> al_vec([xa_air_list_to_vec(lists:reverse(Sa)), xa_air_list_to_vec(lists:reverse(La))]);
        false ->
            Ins = al_at(V, J),
            Ss = xa_be_a64_csp_ev_st_span(Ins),
            Sb = case (is_list(Ss) andalso Ss =/= []) of
                true ->
                    case (al_car(Ss) =:= 29) of
                        true -> 0;
                        false ->
                            H = xa_be_a64_csp_ev_assq(al_car(Ss), Xb),
                            case (is_list(H) andalso H =/= []) of
                                true -> al_cdr(H);
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            Ls = xa_be_a64_csp_ev_ld_span(Ins),
            Lb = case (is_list(Ls) andalso Ls =/= []) of
                true ->
                    case (al_car(Ls) =:= 29) of
                        true -> 0;
                        false ->
                            H_1 = xa_be_a64_csp_ev_assq(al_car(Ls), Xb),
                            case (is_list(H_1) andalso H_1 =/= []) of
                                true -> al_cdr(H_1);
                                false -> nil
                            end
                    end;
                false -> nil
            end,
            xa_be_a64_csp_ev_spans(
                V,
                al_wrap((J + 1)),
                N,
                xa_be_a64_csp_ev_axb(Ins, Xb),
                al_cons(case (Sb =:= nil orelse Sb =:= []) of
                    true -> nil;
                    false -> al_cons(al_wrap((Sb + al_car(al_cdr(Ss)))), al_wrap((Sb + al_cdr(al_cdr(Ss)))))
                end, Sa),
                al_cons(case (Lb =:= nil orelse Lb =:= []) of
                    true -> nil;
                    false -> al_cons(al_wrap((Lb + al_car(al_cdr(Ls)))), al_cdr(al_cdr(Ls)))
                end, La)
            )
    end.

%% True for a multi-value receiver label or branch to one (`.Lmvsng_`, `.Lmvdon_`, `.Lmv8n_`), which a site scan walks
%% across.
xa_be_a64_csp_ev_mv_cut_p(Ins) ->
    L = case (al_car(Ins) =:= lbl) of
        true -> al_nth(1, Ins);
        false -> case ((al_car(Ins) =:= b) orelse (al_car(Ins) =:= 'b-far')) of
            true -> al_nth(1, Ins);
            false -> case ((al_car(Ins) =:= bcond) orelse (al_car(Ins) =:= 'bcond-far')) of
                true -> al_nth(2, Ins);
                false -> nil
            end
        end
    end,
    case is_list(L) of
        true ->
            case string_eq_at(L, 0, ".Lmvsng_") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case string_eq_at(L, 0, ".Lmvdon_") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            string_eq_at(L, 0, ".Lmv8n_")
                    end
            end;
        false -> nil
    end.

%% True for an instruction that ends a site scan (a cut other than a multi-value receiver label or branch).
xa_be_a64_csp_ev_scut_p(Ins) ->
    case al_truthy(xa_be_a64_csp_ev_cut_p(Ins)) of
        true ->
            (not al_truthy(xa_be_a64_csp_ev_mv_cut_p(Ins)));
        false -> nil
    end.

%% Entries `((kind id off) ...)` of the caller-saved registers that the 8-byte frame access at `j` stores (`ld-p` nil)
%% or loads (`ld-p` t), from the span vectors `sp`: X and D singles and pairs.
xa_be_a64_csp_ev_acc_ents(V, Sp, J, LdP) ->
    Ins = al_at(V, J),
    Op = al_car(Ins),
    S = al_at(al_at(Sp, case al_truthy(LdP) of
    true -> 1;
    false -> 0
end), J),
    Xs = case al_truthy(LdP) of
        true -> ['ldur-x', 'ldr-x'];
        false -> ['stur-x', 'str-x']
    end,
    Ds = case al_truthy(LdP) of
        true -> ['ldur-d', 'ldr-d'];
        false -> ['stur-d', 'str-d']
    end,
    Kind = case al_truthy(member(Op, Xs)) of
        true -> x;
        false -> case al_truthy(member(Op, Ds)) of
            true -> d;
            false -> case (Op =:= case al_truthy(LdP) of
                true -> 'ldp-off';
                false -> 'stp-off'
            end) of
                true -> xp;
                false -> case (Op =:= case al_truthy(LdP) of
                    true -> 'ldp-d-off';
                    false -> 'stp-d-off'
                end) of
                    true -> dp;
                    false -> nil
                end
            end
        end
    end,
    case ((Kind =:= nil orelse Kind =:= []) orelse (not (is_list(S) andalso S =/= []))) of
        true -> nil;
        false -> case ((Kind =:= x) orelse (Kind =:= d)) of
            true -> case al_truthy(xa_be_a64_csp_ev_cs_p(Kind, al_nth(1, Ins))) of
                true -> [[Kind, al_nth(1, Ins), al_car(S)]];
                false -> nil
            end;
            false -> K = case (Kind =:= xp) of
                true -> x;
                false -> d
            end,
            E1 = case al_truthy(xa_be_a64_csp_ev_cs_p(K, al_nth(1, Ins))) of
                true -> [[K, al_nth(1, Ins), al_car(S)]];
                false -> nil
            end,
            case al_truthy(xa_be_a64_csp_ev_cs_p(K, al_nth(2, Ins))) of
                true -> al_cons([K, al_nth(2, Ins), al_wrap((al_car(S) + 8))], E1);
                false -> E1
            end
        end
    end.

%% Saved entries of v[i, k), accumulated on `acc`.
xa_be_a64_csp_ev_saves(V, Sp, I, K, Acc) ->
    case (I >= K) of
        true -> Acc;
        false ->
            xa_be_a64_csp_ev_saves(
                V,
                Sp,
                al_wrap((I + 1)),
                K,
                xa_append_fast(xa_be_a64_csp_ev_acc_ents(V, Sp, I, nil), Acc)
            )
    end.

%% First index of the site scan containing `k` (just after the previous site cut).
xa_be_a64_csp_ev_run_start(V, K) ->
    case ((K < 0) orelse al_truthy(xa_be_a64_csp_ev_scut_p(al_at(V, K)))) of
        true -> al_wrap((K + 1));
        false -> xa_be_a64_csp_ev_run_start(V, al_wrap((K - 1)))
    end.

%% True when the span `s` (`(lo . hi)`, or `(off . width)` when `w-p`) overlaps the word `[off, off + 8)`.
xa_be_a64_csp_ev_sp_hits_p(S, Off, WP) ->
    ((is_list(S) andalso S =/= []) andalso
        (al_car(S) < al_wrap((Off + 8))) andalso
        (case al_truthy(WP) of
            true -> al_wrap((al_car(S) + al_cdr(S)));
            false -> al_cdr(S)
        end > Off)).

%% `(base off . width)` of an immediate-offset load (single, pair, acquire), else nil.
xa_be_a64_csp_ev_ld_span(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'ldur-d' -> [al_nth(2, Ins) | al_cons(al_nth(3, Ins), 8)];
        AlCase_2 when AlCase_2 =:= 'ldr-w'; AlCase_2 =:= 'ldur-w'; AlCase_2 =:= 'ldrsw-x'; AlCase_2 =:= 'ldursw-x'; AlCase_2 =:= 'ldr-s'; AlCase_2 =:= 'ldur-s' -> [al_nth(2, Ins) | al_cons(al_nth(3, Ins), 4)];
        AlCase_3 when AlCase_3 =:= 'ldr-h'; AlCase_3 =:= 'ldur-h'; AlCase_3 =:= 'ldrsh-x'; AlCase_3 =:= 'ldursh-x' -> [al_nth(2, Ins) | al_cons(al_nth(3, Ins), 2)];
        AlCase_4 when AlCase_4 =:= 'ldr-b'; AlCase_4 =:= 'ldur-b'; AlCase_4 =:= 'ldrsb-x'; AlCase_4 =:= 'ldursb-x' -> [al_nth(2, Ins) | al_cons(al_nth(3, Ins), 1)];
        AlCase_5 when AlCase_5 =:= 'ldr-q'; AlCase_5 =:= 'ldur-q' -> [al_nth(2, Ins) | al_cons(al_nth(3, Ins), 16)];
        AlCase_6 when AlCase_6 =:= 'ldp-off'; AlCase_6 =:= 'ldp-d-off' -> [al_nth(3, Ins) | al_cons(al_wrap((8 * al_nth(4, Ins))), 16)];
        'ldp-q-off' -> [al_nth(3, Ins) | al_cons(al_wrap((16 * al_nth(4, Ins))), 32)];
        _ -> nil
    end.

%% Register stored to the frame word `off` by the X store at `j` (single or either half of a pair), or -1.
xa_be_a64_csp_ev_word_src(V, Sp, J, Off) ->
    Ins = al_at(V, J),
    S = al_at(al_at(Sp, 0), J),
    case (not (is_list(S) andalso S =/= [])) of
        true -> -1;
        false -> case (((al_car(Ins) =:= 'stur-x') orelse (al_car(Ins) =:= 'str-x')) andalso (al_car(S) =:= Off)) of
            true -> al_nth(1, Ins);
            false -> case ((al_car(Ins) =:= 'stp-off') andalso (al_car(S) =:= Off)) of
                true -> al_nth(1, Ins);
                false -> case ((al_car(Ins) =:= 'stp-off') andalso (al_wrap((al_car(S) + 8)) =:= Off)) of
                    true -> al_nth(2, Ins);
                    false -> -1
                end
            end
        end
    end.

%% Index of the last store to the word `off` in v[s, j], or -1.
xa_be_a64_csp_ev_last_store(Sp, J, S, Off) ->
    case (J < S) of
        true -> -1;
        false -> case al_truthy(xa_be_a64_csp_ev_sp_hits_p(al_at(al_at(Sp, 0), J), Off, nil)) of
            true -> J;
            false -> xa_be_a64_csp_ev_last_store(Sp, al_wrap((J - 1)), S, Off)
        end
    end.

%% True when no load in v[i, k) reads the word `off`.
xa_be_a64_csp_ev_no_load_p(Sp, I, K, Off) ->
    case (I >= K) of
        true -> true;
        false -> case al_truthy(xa_be_a64_csp_ev_sp_hits_p(al_at(al_at(Sp, 1), I), Off, true)) of
            true -> nil;
            false -> xa_be_a64_csp_ev_no_load_p(Sp, al_wrap((I + 1)), K, Off)
        end
    end.

%% Index of the first instruction from `j` in its site scan that loads (`any-p`) or stores the word `off`, or -1.
xa_be_a64_csp_ev_first_touch(V, Sp, J, N, Off, AnyP) ->
    case ((J >= N) orelse al_truthy(xa_be_a64_csp_ev_scut_p(al_at(V, J)))) of
        true -> -1;
        false -> case ((al_truthy(AnyP) andalso
                al_truthy(xa_be_a64_csp_ev_sp_hits_p(al_at(al_at(Sp, 1), J), Off, true))) orelse
            al_truthy(xa_be_a64_csp_ev_sp_hits_p(al_at(al_at(Sp, 0), J), Off, nil))) of
            true -> J;
            false -> xa_be_a64_csp_ev_first_touch(V, Sp, al_wrap((J + 1)), N, Off, AnyP)
        end
    end.

%% True when entry `e` = `(kind id off)` is a cold-safepoint save of the `bl` at `k` (run start `s`): its word's last
%% store before the call is the save and no load reads it before the call, the first access after the call is the
%% reload, and (GC slot, `gc-p`) the first store after the reload is the nil scrub from `x16` / `x17`.
xa_be_a64_csp_ev_site_p(V, Sp, K, S, N, E, GcP) ->
    Off = al_nth(2, E),
    Si = xa_be_a64_csp_ev_last_store(Sp, al_wrap((K - 1)), S, Off),
    Ri = case ((Si >= 0) andalso
        al_truthy(member(E, xa_be_a64_csp_ev_acc_ents(V, Sp, Si, nil))) andalso
        al_truthy(xa_be_a64_csp_ev_no_load_p(Sp, al_wrap((Si + 1)), K, Off))) of
        true -> xa_be_a64_csp_ev_first_touch(V, Sp, al_wrap((K + 1)), N, Off, true);
        false -> -1
    end,
    Ok = case (Ri >= 0) of
        true ->
            member(E, xa_be_a64_csp_ev_acc_ents(V, Sp, Ri, true));
        false -> nil
    end,
    Sc = case (al_truthy(Ok) andalso al_truthy(GcP)) of
        true -> xa_be_a64_csp_ev_first_touch(V, Sp, al_wrap((Ri + 1)), N, Off, nil);
        false -> 0
    end,
    case (not al_truthy(Ok)) of
        true -> nil;
        false -> case (not al_truthy(GcP)) of
            true -> true;
            false -> case (Sc < 0) of
                true -> nil;
                false -> R = xa_be_a64_csp_ev_word_src(V, Sp, Sc, Off),
                case ((R =:= 16) orelse (R =:= 17)) of
                    true ->
                        xa_be_a64_csp_ev_nil_src_p(V, al_wrap((Sc - 1)), K, R);
                    false -> nil
                end
            end
        end
    end.

%% True when GPR `r` holds nil at the scrub store after `lo` (the call): scanning back from `j`, a `(movz r 7 0)` comes before any
%% instruction other than a store or an address computation into another register that names `r` (a syntactic rule
%% alien-ir-verify applies identically).
xa_be_a64_csp_ev_nil_src_p(V, J, Lo, R) ->
    case (J =< Lo) of
        true -> nil;
        false -> case (al_at(V, J) =:= [movz, R, 7, 0]) of
            true -> true;
            false -> case al_pairp(xa_be_a64_csp_ev_st_span(al_at(V, J))) of
                true -> xa_be_a64_csp_ev_nil_src_p(V, al_wrap((J - 1)), Lo, R);
                false -> case (al_nth(1, al_at(V, J)) =:= R) of
                    true -> nil;
                    false -> xa_be_a64_csp_ev_nil_src_p(V, al_wrap((J - 1)), Lo, R)
                end
            end
        end
    end.

%% Class of a plan entry `(kind id off)`: `fp` for a D register, `val` for a counted GC slot word, `raw` otherwise.
xa_be_a64_csp_ev_class(E, Nn) ->
    case (al_nth(0, E) =:= d) of
        true -> "fp";
        false -> case ((Nn > 0) andalso
            (al_nth(2, E) =< -16) andalso
            (al_nth(2, E) >= al_wrap((-8 * al_wrap((Nn + 1)))))) of
            true -> "val";
            false -> "raw"
        end
    end.

%% Plan entries of the saved entries `ss` of the `bl` at `k` (run start `s`) that are cold-safepoint saves, deduplicated.
xa_be_a64_csp_ev_plan(Ss, V, Sp, K, S, N, Nn, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Acc;
        false ->
            E = al_car(Ss),
            xa_be_a64_csp_ev_plan(
                al_cdr(Ss),
                V,
                Sp,
                K,
                S,
                N,
                Nn,
                case ((not al_truthy(member(E, Acc))) andalso
                    al_truthy(xa_be_a64_csp_ev_site_p(V, Sp, K, S, N, E, (xa_be_a64_csp_ev_class(E, Nn) =:= "val")))) of
                    true -> al_cons(E, Acc);
                    false -> Acc
                end
            )
    end.

%% Text of plan entries `es`, accumulated on `acc`.
xa_be_a64_csp_ev_plan_text(Es, Nn, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false ->
            E = al_car(Es),
            xa_be_a64_csp_ev_plan_text(
                al_cdr(Es),
                Nn,
                al_cons((" (\"" ++ (al_str(al_nth(0, E)) ++ (al_str(al_nth(1, E)) ++ ("\" " ++ (xa_be_a64_csp_ev_class(E, Nn) ++ (" " ++ (al_str(al_nth(2, E)) ++ ")"))))))), Acc)
            )
    end.

%% Text of the `(site ...)` records of every `bl` in v[i, n) outside `skip` (the ordinary AIR calls, whose frame
%% stores and loads are spills) with a non-empty recognized save plan, on `acc`.
xa_be_a64_csp_ev_sites(V, Sp, I, N, Nn, Acc, Skip) ->
    case (I >= N) of
        true -> Acc;
        false -> case ((al_car(al_at(V, I)) =:= bl) andalso (not maps:is_key(I, Skip))) of
            true -> S = xa_be_a64_csp_ev_run_start(V, al_wrap((I - 1))),
            Pl = xa_be_a64_csp_ev_plan(xa_be_a64_csp_ev_saves(V, Sp, S, I, nil), V, Sp, I, S, N, Nn, nil),
            xa_be_a64_csp_ev_sites(
                V,
                Sp,
                al_wrap((I + 1)),
                N,
                Nn,
                case (Pl =:= nil orelse Pl =:= []) of
                    true -> Acc;
                    false -> al_cons((" (site " ++ (al_str(I) ++ (" (plan" ++ (xa_join_rev(xa_be_a64_csp_ev_plan_text(Pl, Nn, nil)) ++ "))")))), Acc)
                end,
                Skip
            );
            false -> xa_be_a64_csp_ev_sites(V, Sp, al_wrap((I + 1)), N, Nn, Acc, Skip)
        end
    end.

%% Full `(csp-v1 ...)` section text of one machine vector `v`.
xa_be_a64_csp_ev_text(V) ->
    N = al_len(V),
    Fp = xa_be_a64_csp_ev_frame(V),
    Calls = xa_be_a64_csp_ev_calls(V, 0, N, nil),
    Sites = xa_be_a64_csp_ev_sites(
        V,
        xa_be_a64_csp_ev_spans(V, 0, N, nil, nil, nil),
        0,
        N,
        al_car(Fp),
        nil,
        #{}
    ),
    ("(csp-v1 " ++ (al_str(al_car(Fp)) ++ (" " ++ (al_str(al_cdr(Fp)) ++ (" (imap) (def) (use) (calls" ++ (xa_join_rev(Calls) ++ (")" ++ (xa_join_rev(Sites) ++ ")")))))))).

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

