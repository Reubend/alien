% [Alien pure view (erlang) | 221 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_cat3/3, xa_cat4/4, xa_cat5/5, xa_join_pass/2, xa_join_chunks/1, xa_join_rev/1, xa_rev_prepend/2, xa_append_fast/2, xa_list_len/1, xa_op_id_bad/1, xa_x64_mir_unknown_err/1, xa_op_id_a/1, xa_op_id_c/1, xa_op_id_m/1, xa_op_id_m2/1, xa_op_id_p/1, xa_op_id_s/1, xa_op_id_v/1, xa_op_id_v2/1, xa_op_id/1, xa_norm_insts_loop/2, xa_has_str_op_p/1, xa_norm_insts/1, xa_op0/2, xa_op1/3, xa_op2/4, xa_op3/5, xa_asm_is_xa_sym_p/1, xa_asm_forbid_nested_p/1, xa_asm_proper_list_p/1, xa_asm_step/1, xa_asm_steps_loop/2, xa_emit_step/1, xa_emit_steps_loop/2, xa_sys_memq/2, xa_rt_pro_loop/2, xa_rt_pro_push7_loop/2, xa_rt_pro_slots/2, xa_rt_pro_with/3, xa_rt_epi_onto/1, xa_rt_data_cstr/3, xa_rt_data_packed_cstr/3, xa_rt_data_q/3, xa_slot_off/1, xa_frame_max_slots/0, xa_frame_slots_check/1, xa_init_qvec_slot_budget/0, xa_init_qvec_staged_p/2, xa_rt_data_bclo/4, xa_rt_act_emit_u32s_onto/2, xa_rt_act_sha_k_list/0, xa_rt_act_emit_shani_group_onto/2, xa_rt_act_emit_shani_groups_loop/2, xa_rt_act_emit_shani_64rounds_onto/1, xa_rt_crc32c_q_bytes/0, xa_rt_crc32c_b_bytes/0, xa_rt_crc32c_hw_onto/1, xa_rt_crc32c_detect_onto/1, xa_rt_x64_detect_avx2_onto/1, xa_str_cmp_rev/3, xa_str_cmp/2, xa_max2/2, xa_avl_put/3, xa_avl_get/2, xa_sb_get/2, xa_sb_put/3, xa_sb_get_val/2, xa_sb_has_p/2, xa_lbl_put/3, xa_reg_name/1, xa_reg8_name/1, xa_reg32_name/1, xa_reg16_name/1, xa_xmm_name/1, xa_ymm_name/1, xa_cc_code/1, xa_hex_byte/1, xa_hex_zeros_loop/2, xa_hex_str_loop/4, xa_hex_ascii/1, xa_pk1/1, xa_pk2/2, xa_pk3/3, xa_pk4/4, xa_pk5/5, xa_pk6/6, xa_pk_u32/1, xa_pk1_u32/2, xa_pk2_u32/3, xa_pk3_u32/4, xa_push_u64_raw/2, xa_push_nops_raw/2, xa_u32_fits/1, xa_i32_fits/1, xa_chk_i32/2, xa_i8_fits/1, xa_reg_hi/1, xa_reg_lo/1, xa_rex/4, xa_rex_w1/2, xa_rex_b/1, xa_modrm/3, xa_peep_emit/2, xa_peep_fold_movmov/3, xa_peep_fold_pp/3, xa_peep_nop_p/1, xa_peep_loop/2, xa_peephole/1, xa_o2_branch_to_p/2, xa_o2_overwrites_reg_p/2, xa_o2_skip_labels/1, xa_o2_fwd_alist_to_map/2, xa_o2_fwd_put/4, xa_o2_build_fwd_loop/3, xa_o2_resolve_lbl/4, xa_o2_thread_inst/2, xa_peep_fwd_dst/1, xa_peep_fwd_find/4, xa_peep_fwd_storeload2/2, xa_peep_o2_fold_lea/5, xa_peep_op_modifies_reg_p/2, xa_peep_eflags_safe_next_p/1, xa_peep_eflags_dead_p/2, xa_peep_next_real_ins/1, xa_peep_o2_dead_before_store/4, xa_peep_o2_zero_ri/3, xa_peep_o2_emit/3, xa_peep_o2_emit_lbl/3, xa_peep_o2_copy3_src_p/1, xa_peep_o2_copy3_rewrite/2, xa_peep_o2_alu_ri_p/1, xa_peep_o2_emit_copy3/4, xa_peep_o2_fold_movmov/4, xa_peep_o2_fold_pp/4, xa_peep_o2_pass_chg/1, xa_peep_o2_pass/1, xa_peephole_o2/1, xa_gcd_lowmask/1, xa_gcd_hibit/2, xa_gcd_memop/1, xa_gcd_regpos/1, xa_gcd_reg_at_p/3, xa_gcd_range_mask/3, xa_gcd_window_ok_p/2, xa_gcd_scratch_reg_p/1, xa_gcd_jtables/3, xa_gcd_new_data/3, xa_gcd_label_ids/6, xa_gcd_local_ids/3, xa_gcd_jt_touch_p/2, xa_gcd_jt_gap_ok_p/4, xa_gcd_jt_match_p/2, xa_gcd_table_ids/3, xa_gcd_flush/3, xa_gcd_fwd_rbp/6, xa_gcd_fwd_mem/5, xa_gcd_fwd_gen/6, xa_gcd_fwd_exit/6, xa_gcd_fwd/6, xa_gcd_lv/4, xa_gcd_lv_union/6, xa_gcd_iota/2, xa_gcd_bwd/6, xa_gcd_solve/5, xa_gcd_zeros/2, xa_gcd_entry_kill/3, xa_gcd_decide/5, xa_gcd_emit_fills/3, xa_gcd_label_pos/2, xa_gcd_min_back/4, xa_gcd_back_edges/5, xa_gcd_loop_head_p/3, xa_gcd_loop_floor/5, xa_gcd_needs_above_p/2, xa_gcd_rewrite/5, xa_gcd_run_ex/7, xa_gcd_run/7, xa_gas_mem/2, xa_gas_idxmem_disp/4, xa_gas_bytes_loop/4, xa_gas_alu_op/1, xa_gas_ascii/1, xa_gas_lbl/1, xa_gas_inst/1, xa_gas_movsx_rr/3, xa_gas_rm/4, xa_gas_learm/3, xa_gas_mr/4, xa_gas_rx_disp/7, xa_gas_xidx/3, xa_gas_vsib/1, xa_gas_xr_disp/6, xa_gas_movzxrm/3, xa_gas_xm/5, xa_gas_movdquxm/3, xa_gas_movsdxm/3, xa_gas_xx/3, xa_gas_ym/5, xa_gas_yyy/4, xa_gas_xxx/4, xa_gas_fpx/2, xa_gas_alu_line/3, xa_emit_gas_loop/2, xa_emit_gas/3, xa_add32ri_size/2, xa_enc_add32ri_raw/3]).
-export_type([xa_ir_str_list/0, xa_ir_int_list/0, xa_ir_str_pair/0, xa_ir_int_pair/0, xa_ir_id_map/0, xa_ir_str_set/0]).

%% List of string chunks, label names, or mnemonics used across IR and assembler passes.
-type xa_ir_str_list() :: list(string()).

%% List of fixnum integers used for register indices, opcodes, and packed byte chunks.
-type xa_ir_int_list() :: list(integer()).

%% Pair of strings for two-part assembler and label records.
-type xa_ir_str_pair() :: {string(), string()}.

%% Pair of fixnum integers for offset/size and code/data records.
-type xa_ir_int_pair() :: {integer(), integer()}.

%% String-to-integer map alias for assembler label and symbol tables.
-type xa_ir_id_map() :: #{string() => integer()}.

%% String membership set alias for assembler label and routine tables.
-type xa_ir_str_set() :: #{string() => boolean()}.

%% Concatenate three strings using Stage-0-safe fixed-arity cat.
% -spec xa_cat3(string(), string(), string()) -> string().
xa_cat3(S1, S2, S3) ->
    (S1 ++ S2 ++ S3).

%% Concatenate four strings without variadic cat overhead in Stage-0.
% -spec xa_cat4(string(), string(), string(), string()) -> string().
xa_cat4(S1, S2, S3, S4) ->
    (S1 ++ (S2 ++ S3 ++ S4)).

%% Concatenate five strings via nested fixed-arity cat calls for Stage-0 compatibility.
% -spec xa_cat5(string(), string(), string(), string(), string()) -> string().
xa_cat5(S1, S2, S3, S4, S5) ->
    (S1 ++ xa_cat4(S2, S3, S4, S5)).

%% Pairwise-merge adjacent strings in one O(n) pass so tree-joining avoids quadratic copying.
% -spec xa_join_pass(xa_ir_str_list(), xa_ir_str_list()) -> xa_ir_str_list().
xa_join_pass(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Xs)) of
            true -> lists:reverse(al_cons(al_car(Xs), Acc));
            false -> Merged = (al_car(Xs) ++ al_nth(1, Xs)),
            xa_join_pass(al_cdr(al_cdr(Xs)), al_cons(Merged, Acc))
        end
    end.

%% Concatenate a list of string chunks in O(n log n) via repeated pairwise merges.
% -spec xa_join_chunks(xa_ir_str_list()) -> string().
xa_join_chunks(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> "";
        false -> case al_null(al_cdr(Xs)) of
            true -> al_car(Xs);
            false -> xa_join_chunks(xa_join_pass(Xs, nil))
        end
    end.

%% Reverse an accumulated string-chunk list and join it via balanced pairwise concatenation.
% -spec xa_join_rev(xa_ir_str_list()) -> string().
xa_join_rev(Revxs) ->
    xa_join_chunks(lists:reverse(Revxs)).

%% Prepend two cells at a time so the native compiler can combine their allocation checks.
% local
xa_rev_prepend_pairs(Xs, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> Rest = al_cdr(Xs),
        case (is_list(Rest) andalso Rest =/= []) of
            true -> xa_rev_prepend_pairs(al_cdr(Rest), [al_car(Rest) | al_cons(al_car(Xs), Acc)]);
            false -> case (Rest =:= nil orelse Rest =:= []) of
                true -> al_cons(al_car(Xs), Acc);
                false -> error("Expected a proper list")
            end
        end;
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> Acc;
            false -> error("Expected a proper list")
        end
    end.

%% Reverse-prepend without copying the destination tail. An empty tail needs only the native reverse.
% -spec xa_rev_prepend(list(), any()) -> any().
xa_rev_prepend(Xs, Acc) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> lists:reverse(Xs);
        false -> xa_rev_prepend_pairs(Xs, Acc)
    end.

%% Append two lists, copying only the first rather than building and then copying its reversal.
% -spec xa_append_fast(list(), list()) -> list().
xa_append_fast(Xs, Ys) ->
    (Xs ++ Ys).

%% Count a proper compiler list using the native unrolled list traversal.
% -spec xa_list_len(list()) -> integer().
xa_list_len(Xs) ->
    al_len(Xs).

%% Abort compilation with an explicit diagnostic when an unknown x86-64 IR mnemonic is encountered.
% -spec xa_op_id_bad(string()) -> integer().
xa_op_id_bad(Op) ->
    error(("Unknown IR opcode: " ++ Op)).

%% Fail closed on an x86-64 MIR opcode that no sizer, encoder or GAS printer arm names (an unassigned id from 227 up, a
%% negative id): their catch-all arms used to size it as 3 bytes, encode it as the 0xF7 unary `idiv` and print `imul`.
xa_x64_mir_unknown_err(Op) ->
    error(("Unknown x86-64 MIR opcode: " ++ al_str(Op))).

%% Map 'a'-prefixed x86-64 IR mnemonics (add/and/adc/ascii/align/SSE add) to dense integer opcode IDs.
% -spec xa_op_id_a(string()) -> integer().
xa_op_id_a(Op) ->
    case (Op =:= "add-ri") of
        true -> 11;
        false -> case (Op =:= "add32-ri") of
            true -> 266;
            false -> case (Op =:= "add-rr") of
                true -> 23;
                false -> case (Op =:= "and-ri") of
                    true -> 31;
                    false -> case (Op =:= "and-rr") of
                        true -> 26;
                        false -> case (Op =:= "adc-rr") of
                            true -> 29;
                            false -> case (Op =:= "ascii") of
                                true -> 48;
                                false -> case (Op =:= "align8") of
                                    true -> 50;
                                    false -> case (Op =:= "align16") of
                                        true -> 51;
                                        false -> case (Op =:= "align32") of
                                            true -> 191;
                                            false -> case (Op =:= "align64") of
                                                true -> 267;
                                                false -> case (Op =:= "addsd-xx") of
                                                    true -> 86;
                                                    false -> case (Op =:= "addpd-xx") of
                                                        true -> 99;
                                                        false -> case (Op =:= "addss-xx") of
                                                            true -> 118;
                                                            false -> case (Op =:= "addps-xx") of
                                                                true -> 169;
                                                                false -> xa_op_id_bad(Op)
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Map 'c'-prefixed x86-64 IR mnemonics (cmp/call/cpuid/cqo/cmovcc/FP conversions) to opcode IDs.
% -spec xa_op_id_c(string()) -> integer().
xa_op_id_c(Op) ->
    case (Op =:= "cmp-ri") of
        true -> 10;
        false -> case (Op =:= "cmp-rr") of
            true -> 22;
            false -> case (Op =:= "call") of
                true -> 9;
                false -> case (Op =:= "call-r") of
                    true -> 59;
                    false -> case (Op =:= "cpuid") of
                        true -> 103;
                        false -> case (Op =:= "cqo") of
                            true -> 52;
                            false -> case (Op =:= "cmovcc") of
                                true -> 76;
                                false -> case (Op =:= "cvtsi2sd-xr") of
                                    true -> 92;
                                    false -> case (Op =:= "cvttsd2si-rx") of
                                        true -> 93;
                                        false -> case (Op =:= "cvtss2sd-xx") of
                                            true -> 116;
                                            false -> case (Op =:= "cvtsd2ss-xx") of
                                                true -> 117;
                                                false -> case (Op =:= "cmpps-xxi") of
                                                    true -> 223;
                                                    false -> xa_op_id_bad(Op)
                                                end
                                            end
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

%% Map the primary 'm'-prefixed x86-64 IR mov/movzx mnemonics to dense integer opcode IDs.
% -spec xa_op_id_m(string()) -> integer().
xa_op_id_m(Op) ->
    case (Op =:= "mov-rr") of
        true -> 1;
        false -> case (Op =:= "mov-rm") of
            true -> 2;
            false -> case (Op =:= "mov-mr") of
                true -> 3;
                false -> case (Op =:= "mov-ri") of
                    true -> 4;
                    false -> case (Op =:= "mov-rrip") of
                        true -> 16;
                        false -> case (Op =:= "mov-ripr") of
                            true -> 17;
                            false -> case (Op =:= "mov-mr8") of
                                true -> 39;
                                false -> case (Op =:= "movzx-rm8") of
                                    true -> 38;
                                    false -> case (Op =:= "movzx-rx8") of
                                        true -> 40;
                                        false -> case (Op =:= "mov-xr8") of
                                            true -> 41;
                                            false -> case (Op =:= "mov-rx32") of
                                                true -> 42;
                                                false -> xa_op_id_m2(Op)
                                            end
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

%% Map extended 'm'-prefixed IR mnemonics (indexed/32-bit/16-bit/TLS/SSE/mul) to opcode IDs.
% -spec xa_op_id_m2(string()) -> integer().
xa_op_id_m2(Op) ->
    case (Op =:= "mov-xr32") of
        true -> 43;
        false -> case (Op =:= "mov-rx64") of
            true -> 44;
            false -> case (Op =:= "mov-xr64") of
                true -> 45;
                false -> case (Op =:= "mov-rr32") of
                    true -> 56;
                    false -> case (Op =:= "mov-rgs") of
                        true -> 70;
                        false -> case (Op =:= "mov-gsr") of
                            true -> 71;
                            false -> case (Op =:= "mul-r") of
                                true -> 63;
                                false -> case (Op =:= "movq-xr") of
                                    true -> 79;
                                    false -> case (Op =:= "movq-rx") of
                                        true -> 80;
                                        false -> case (Op =:= "movdqu-xm") of
                                            true -> 81;
                                            false -> case (Op =:= "mulsd-xx") of
                                                true -> 88;
                                                false -> case (Op =:= "minsd-xx") of
                                                    true -> 184;
                                                    false -> case (Op =:= "maxsd-xx") of
                                                        true -> 185;
                                                        false -> case (Op =:= "minps-xx") of
                                                            true -> 200;
                                                            false -> case (Op =:= "minpd-xx") of
                                                                true -> 201;
                                                                false -> case (Op =:= "maxps-xx") of
                                                                    true -> 202;
                                                                    false -> case (Op =:= "maxpd-xx") of
                                                                        true -> 203;
                                                                        false -> case (Op =:= "mulpd-xx") of
                                                                            true -> 100;
                                                                            false -> case (Op =:= "movsd-xx") of
                                                                                true -> 94;
                                                                                false -> case (Op =:= "movsd-xm") of
                                                                                    true -> 95;
                                                                                    false -> case (Op =:= "movsd-mx") of
                                                                                        true -> 96;
                                                                                        false -> case (Op =:= "movupd-xm") of
                                                                                            true -> 97;
                                                                                            false -> case (Op =:= "movupd-mx") of
                                                                                                true -> 98;
                                                                                                false -> case (Op =:= "movss-xm") of
                                                                                                    true -> 114;
                                                                                                    false -> case (Op =:= "movss-mx") of
                                                                                                        true -> 115;
                                                                                                        false -> case (Op =:= "mulss-xx") of
                                                                                                            true -> 119;
                                                                                                            false -> case (Op =:= "mulps-xx") of
                                                                                                                true -> 170;
                                                                                                                false -> case (Op =:= "movsxd-rx32") of
                                                                                                                    true -> 120;
                                                                                                                    false -> case (Op =:= "mov-rm32") of
                                                                                                                        true -> 135;
                                                                                                                        false -> case (Op =:= "movsxd-rm32") of
                                                                                                                            true -> 261;
                                                                                                                            false -> case (Op =:= "bt-rr") of
                                                                                                                                true -> 263;
                                                                                                                                false -> case (Op =:= "mov-mr32") of
                                                                                                                                    true -> 136;
                                                                                                                                    false -> case (Op =:= "movzx-rb") of
                                                                                                                                        true -> 141;
                                                                                                                                        false -> case (Op =:= "mov-mi64") of
                                                                                                                                            true -> 142;
                                                                                                                                            false -> case (Op =:= "movsx-rm16") of
                                                                                                                                                true -> 143;
                                                                                                                                                false -> case (Op =:= "movzx-rm16") of
                                                                                                                                                    true -> 245;
                                                                                                                                                    false -> case (Op =:= "movzx-rx16") of
                                                                                                                                                        true -> 246;
                                                                                                                                                        false -> case (Op =:= "mov-rx32-1") of
                                                                                                                                                            true -> 247;
                                                                                                                                                            false -> case (Op =:= "mov-xr32-1") of
                                                                                                                                                                true -> 248;
                                                                                                                                                                false -> case (Op =:= "mov-mr16") of
                                                                                                                                                                    true -> 144;
                                                                                                                                                                    false -> case (Op =:= "movsx-rr") of
                                                                                                                                                                        true -> 145;
                                                                                                                                                                        false -> case (Op =:= "mov-gsi64") of
                                                                                                                                                                            true -> 150;
                                                                                                                                                                            false -> case (Op =:= "movdqu-mx") of
                                                                                                                                                                                true -> 151;
                                                                                                                                                                                false -> case (Op =:= "movdqa-xx") of
                                                                                                                                                                                    true -> 152;
                                                                                                                                                                                    false -> case (Op =:= "movdqu-xrip") of
                                                                                                                                                                                        true -> 180;
                                                                                                                                                                                        false -> xa_op_id_bad(Op)
                                                                                                                                                                                    end
                                                                                                                                                                                end
                                                                                                                                                                            end
                                                                                                                                                                        end
                                                                                                                                                                    end
                                                                                                                                                                end
                                                                                                                                                            end
                                                                                                                                                        end
                                                                                                                                                    end
                                                                                                                                                end
                                                                                                                                            end
                                                                                                                                        end
                                                                                                                                    end
                                                                                                                                end
                                                                                                                            end
                                                                                                                        end
                                                                                                                    end
                                                                                                                end
                                                                                                            end
                                                                                                        end
                                                                                                    end
                                                                                                end
                                                                                            end
                                                                                        end
                                                                                    end
                                                                                end
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Map 'p'-prefixed IR mnemonics (push/pop/popcnt/pause/SSE/SSSE3 packed ops) to dense opcode IDs.
% -spec xa_op_id_p(string()) -> integer().
xa_op_id_p(Op) ->
    case (Op =:= "push") of
        true -> 18;
        false -> case (Op =:= "pop") of
            true -> 19;
            false -> case (Op =:= "push-i") of
                true -> 20;
                false -> case (Op =:= "popcnt-rr") of
                    true -> 69;
                    false -> case (Op =:= "pause") of
                        true -> 75;
                        false -> case (Op =:= "pcmpeqb-xx") of
                            true -> 82;
                            false -> case (Op =:= "por-xx") of
                                true -> 83;
                                false -> case (Op =:= "pmovmskb-rx") of
                                    true -> 84;
                                    false -> case (Op =:= "punpcklqdq-xx") of
                                        true -> 85;
                                        false -> case (Op =:= "punpckhqdq-xx") of
                                            true -> 153;
                                            false -> case (Op =:= "paddd-xx") of
                                                true -> 154;
                                                false -> case (Op =:= "paddb-xx") of
                                                    true -> 179;
                                                    false -> case (Op =:= "pcmpgtb-xx") of
                                                        true -> 181;
                                                        false -> case (Op =:= "paddq-xx") of
                                                            true -> 192;
                                                            false -> case (Op =:= "psubq-xx") of
                                                                true -> 193;
                                                                false -> case (Op =:= "pand-xx") of
                                                                    true -> 195;
                                                                    false -> case (Op =:= "psubd-xx") of
                                                                        true -> 199;
                                                                        false -> case (Op =:= "pcmpgtd-xx") of
                                                                            true -> 204;
                                                                            false -> case (Op =:= "pmuludq-xx") of
                                                                                true -> 205;
                                                                                false -> case (Op =:= "punpckldq-xx") of
                                                                                    true -> 206;
                                                                                    false -> case (Op =:= "pshufd-xxi") of
                                                                                        true -> 155;
                                                                                        false -> case (Op =:= "pshufb-xx") of
                                                                                            true -> 156;
                                                                                            false -> case (Op =:= "palignr-xxi") of
                                                                                                true -> 157;
                                                                                                false -> case (Op =:= "pxor-xx") of
                                                                                                    true -> 168;
                                                                                                    false -> case (Op =:= "pmaddwd-xx") of
                                                                                                        true -> 217;
                                                                                                        false -> case (Op =:= "punpcklbw-xx") of
                                                                                                            true -> 218;
                                                                                                            false -> case (Op =:= "punpckhbw-xx") of
                                                                                                                true -> 219;
                                                                                                                false -> case (Op =:= "psraw-xi") of
                                                                                                                    true -> 220;
                                                                                                                    false -> case (Op =:= "packssdw-xx") of
                                                                                                                        true -> 222;
                                                                                                                        false -> case (Op =:= "pandn-xx") of
                                                                                                                            true -> 224;
                                                                                                                            false -> xa_op_id_bad(Op)
                                                                                                                        end
                                                                                                                    end
                                                                                                                end
                                                                                                            end
                                                                                                        end
                                                                                                    end
                                                                                                end
                                                                                            end
                                                                                        end
                                                                                    end
                                                                                end
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Map 's'-prefixed IR mnemonics (sub/sbb/shifts/syscall/SSE scalar/setcc/SHA-NI) to opcode IDs.
% -spec xa_op_id_s(string()) -> integer().
xa_op_id_s(Op) ->
    case (Op =:= "sub-ri") of
        true -> 12;
        false -> case (Op =:= "sub-rr") of
            true -> 24;
            false -> case (Op =:= "sbb-rr") of
                true -> 30;
                false -> case (Op =:= "shl-ri") of
                    true -> 34;
                    false -> case (Op =:= "shr-ri") of
                        true -> 35;
                        false -> case (Op =:= "sar-ri") of
                            true -> 36;
                            false -> case (Op =:= "syscall") of
                                true -> 53;
                                false -> case (Op =:= "shl-rcl") of
                                    true -> 57;
                                    false -> case (Op =:= "shr-rcl") of
                                        true -> 58;
                                        false -> case (Op =:= "sar-rcl") of
                                            true -> 67;
                                            false -> case (Op =:= "subsd-xx") of
                                                true -> 87;
                                                false -> case (Op =:= "subpd-xx") of
                                                    true -> 194;
                                                    false -> case (Op =:= "subps-xx") of
                                                        true -> 198;
                                                        false -> case (Op =:= "sqrtsd-xx") of
                                                            true -> 90;
                                                            false -> case (Op =:= "sqrtpd-xx") of
                                                                true -> 209;
                                                                false -> case (Op =:= "setcc") of
                                                                    true -> 140;
                                                                    false -> case (Op =:= "sha256rnds2-xx") of
                                                                        true -> 158;
                                                                        false -> case (Op =:= "sha256msg1-xx") of
                                                                            true -> 159;
                                                                            false -> case (Op =:= "sha256msg2-xx") of
                                                                                true -> 160;
                                                                                false -> case (Op =:= "sha1rnds4-xxi") of
                                                                                    true -> 239;
                                                                                    false -> case (Op =:= "sha1nexte-xx") of
                                                                                        true -> 240;
                                                                                        false -> case (Op =:= "sha1msg1-xx") of
                                                                                            true -> 241;
                                                                                            false -> case (Op =:= "sha1msg2-xx") of
                                                                                                true -> 242;
                                                                                                false -> case (Op =:= "shufps-xxi") of
                                                                                                    true -> 221;
                                                                                                    false -> xa_op_id_bad(Op)
                                                                                                end
                                                                                            end
                                                                                        end
                                                                                    end
                                                                                end
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Map primary AVX/AVX2/FMA 'v'-prefixed f64 and vzeroupper IR mnemonics to opcode IDs.
% -spec xa_op_id_v(string()) -> integer().
xa_op_id_v(Op) ->
    case (Op =:= "vzeroupper") of
        true -> 105;
        false -> case (Op =:= "vmovupd-ym") of
            true -> 106;
            false -> case (Op =:= "vmovupd-my") of
                true -> 107;
                false -> case (Op =:= "vaddpd-yyy") of
                    true -> 108;
                    false -> case (Op =:= "vmulpd-yyy") of
                        true -> 109;
                        false -> case (Op =:= "vfmadd231pd-yyy") of
                            true -> 110;
                            false -> case (Op =:= "vfmadd231sd-xxx") of
                                true -> 161;
                                false -> case (Op =:= "vbroadcastsd-ym") of
                                    true -> 111;
                                    false -> case (Op =:= "vextractf128-xyi") of
                                        true -> 112;
                                        false -> case (Op =:= "vpxor-yyy") of
                                            true -> 113;
                                            false -> case (Op =:= "vsubpd-yyy") of
                                                true -> 212;
                                                false -> case (Op =:= "vdivpd-yyy") of
                                                    true -> 213;
                                                    false -> case (Op =:= "vsqrtpd-yy") of
                                                        true -> 214;
                                                        false -> case (Op =:= "vfnmadd231sd-xxx") of
                                                            true -> 215;
                                                            false -> case (Op =:= "vfnmadd231ss-xxx") of
                                                                true -> 216;
                                                                false -> case (Op =:= "vcvtph2ps-xx") of
                                                                    true -> 225;
                                                                    false -> case (Op =:= "vcvtps2ph-xxi") of
                                                                        true -> 226;
                                                                        false -> xa_op_id_v2(Op)
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Map secondary AVX/AVX2/FMA 'v'-prefixed f32 and packed-integer IR mnemonics to opcode IDs.
% -spec xa_op_id_v2(string()) -> integer().
xa_op_id_v2(Op) ->
    case (Op =:= "vmovups-ym") of
        true -> 121;
        false -> case (Op =:= "vmovups-my") of
            true -> 122;
            false -> case (Op =:= "vaddps-yyy") of
                true -> 123;
                false -> case (Op =:= "vmulps-yyy") of
                    true -> 124;
                    false -> case (Op =:= "vfmadd231ps-yyy") of
                        true -> 125;
                        false -> case (Op =:= "vfmadd231ss-xxx") of
                            true -> 162;
                            false -> case (Op =:= "vbroadcastss-ym") of
                                true -> 126;
                                false -> case (Op =:= "vmovdqu-ym") of
                                    true -> 127;
                                    false -> case (Op =:= "vmovdqu-my") of
                                        true -> 128;
                                        false -> case (Op =:= "vpaddd-yyy") of
                                            true -> 129;
                                            false -> case (Op =:= "vpmulld-yyy") of
                                                true -> 130;
                                                false -> case (Op =:= "vpcmpeqb-yyy") of
                                                    true -> 131;
                                                    false -> case (Op =:= "vpmovmskb-ry") of
                                                        true -> 132;
                                                        false -> case (Op =:= "vpbroadcastb-yx") of
                                                            true -> 133;
                                                            false -> case (Op =:= "vcvtps2pd-ym") of
                                                                true -> 134;
                                                                false -> case (Op =:= "vmovapd-yy") of
                                                                    true -> 164;
                                                                    false -> case (Op =:= "vbroadcastsd-yx") of
                                                                        true -> 165;
                                                                        false -> case (Op =:= "vbroadcastss-yx") of
                                                                            true -> 166;
                                                                            false -> case (Op =:= "vcvtps2pd-yx") of
                                                                                true -> 167;
                                                                                false -> case (Op =:= "vpmovsxdq-ym") of
                                                                                    true -> 171;
                                                                                    false -> case (Op =:= "vpaddq-yyy") of
                                                                                        true -> 172;
                                                                                        false -> case (Op =:= "vpmovsxdq-yx") of
                                                                                            true -> 173;
                                                                                            false -> case (Op =:= "vpor-yyy") of
                                                                                                true -> 174;
                                                                                                false -> case (Op =:= "vfmadd213pd-yyy") of
                                                                                                    true -> 175;
                                                                                                    false -> case (Op =:= "vfmadd213ps-yyy") of
                                                                                                        true -> 176;
                                                                                                        false -> case (Op =:= "vpsubq-yyy") of
                                                                                                            true -> 249;
                                                                                                            false -> case (Op =:= "vpand-yyy") of
                                                                                                                true -> 250;
                                                                                                                false -> case (Op =:= "vpmuludq-yyy") of
                                                                                                                    true -> 251;
                                                                                                                    false -> case (Op =:= "vpunpcklqdq-yyy") of
                                                                                                                        true -> 252;
                                                                                                                        false -> case (Op =:= "vpsrlq-yyi") of
                                                                                                                            true -> 253;
                                                                                                                            false -> case (Op =:= "vpsllq-yyi") of
                                                                                                                                true -> 254;
                                                                                                                                false -> case (Op =:= "vpshufd-yyi") of
                                                                                                                                    true -> 255;
                                                                                                                                    false -> case (Op =:= "vpbroadcastq-yx") of
                                                                                                                                        true -> 256;
                                                                                                                                        false -> case (Op =:= "vinserti128-yyxi") of
                                                                                                                                            true -> 257;
                                                                                                                                            false -> case (Op =:= "vextracti128-xyi") of
                                                                                                                                                true -> 258;
                                                                                                                                                false -> case (Op =:= "vmovq-xr") of
                                                                                                                                                    true -> 259;
                                                                                                                                                    false -> case (Op =:= "vmovq-rx") of
                                                                                                                                                        true -> 260;
                                                                                                                                                        false -> case (Op =:= "vpmullq-yyy") of
                                                                                                                                                            true -> 264;
                                                                                                                                                            false -> case (Op =:= "vprolq-yyi") of
                                                                                                                                                                true -> 265;
                                                                                                                                                                false -> case (Op =:= "vpcmpgtb-yyy") of
                                                                                                                                                                    true -> 268;
                                                                                                                                                                    false -> case (Op =:= "vpcmpgtd-yyy") of
                                                                                                                                                                        true -> 269;
                                                                                                                                                                        false -> case (Op =:= "vcmppd-yyyi") of
                                                                                                                                                                            true -> 270;
                                                                                                                                                                            false -> case (Op =:= "vmovmskps-ry") of
                                                                                                                                                                                true -> 271;
                                                                                                                                                                                false -> case (Op =:= "vmovmskpd-ry") of
                                                                                                                                                                                    true -> 272;
                                                                                                                                                                                    false -> xa_op_id_bad(Op)
                                                                                                                                                                                end
                                                                                                                                                                            end
                                                                                                                                                                        end
                                                                                                                                                                    end
                                                                                                                                                                end
                                                                                                                                                            end
                                                                                                                                                        end
                                                                                                                                                    end
                                                                                                                                                end
                                                                                                                                            end
                                                                                                                                        end
                                                                                                                                    end
                                                                                                                                end
                                                                                                                            end
                                                                                                                        end
                                                                                                                    end
                                                                                                                end
                                                                                                            end
                                                                                                        end
                                                                                                    end
                                                                                                end
                                                                                            end
                                                                                        end
                                                                                    end
                                                                                end
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Dispatch an IR mnemonic string (or passthrough integer ID) by first byte to its numeric opcode.
% -spec xa_op_id(any()) -> integer().
xa_op_id(Op) ->
    case is_number(Op) of
        true -> Op;
        false -> case (al_len(Op) =:= 0) of
            true -> error("Empty IR opcode");
            false -> case al_at(Op, 0) of
                97 -> xa_op_id_a(Op);
                98 -> case (Op =:= "bsf-rr") of
                    true -> 78;
                    false -> case (Op =:= "bsr-rr") of
                        true -> 139;
                        false -> case (Op =:= "bswap32") of
                            true -> 138;
                            false -> case (Op =:= "bswap64") of
                                true -> 207;
                                false -> xa_op_id_bad(Op)
                            end
                        end
                    end
                end;
                99 -> xa_op_id_c(Op);
                100 -> case (Op =:= "div-r") of
                    true -> 65;
                    false -> case (Op =:= "div-r32") of
                        true -> 238;
                        false -> case (Op =:= "divsd-xx") of
                            true -> 89;
                            false -> case (Op =:= "divpd-xx") of
                                true -> 208;
                                false -> xa_op_id_bad(Op)
                            end
                        end
                    end
                end;
                102 -> case (Op =:= "fence") of
                    true -> 186;
                    false -> xa_op_id_bad(Op)
                end;
                104 -> case (Op =:= "hlt") of
                    true -> 237;
                    false -> xa_op_id_bad(Op)
                end;
                105 -> case (Op =:= "imul-rr") of
                    true -> 37;
                    false -> case (Op =:= "imul-r") of
                        true -> 64;
                        false -> case (Op =:= "idiv-r") of
                            true -> 66;
                            false -> case (Op =:= "imul-rri") of
                                true -> 77;
                                false -> case (Op =:= "in-al-dx") of
                                    true -> 227;
                                    false -> case (Op =:= "in-ax-dx") of
                                        true -> 228;
                                        false -> case (Op =:= "in-eax-dx") of
                                            true -> 229;
                                            false -> xa_op_id_bad(Op)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                106 -> case (Op =:= "jcc") of
                    true -> 5;
                    false -> case (Op =:= "jcc-s") of
                        true -> 6;
                        false -> case (Op =:= "jmp") of
                            true -> 7;
                            false -> case (Op =:= "jmp-s") of
                                true -> 8;
                                false -> case (Op =:= "jmp-r") of
                                    true -> 60;
                                    false -> xa_op_id_bad(Op)
                                end
                            end
                        end
                    end
                end;
                108 -> case (Op =:= "label") of
                    true -> 0;
                    false -> case (Op =:= "lea-rm") of
                        true -> 14;
                        false -> case (Op =:= "lea-rip") of
                            true -> 15;
                            false -> case (Op =:= "lea-sib") of
                                true -> 148;
                                false -> case (Op =:= "lock-xadd-mr") of
                                    true -> 72;
                                    false -> case (Op =:= "lock-xchg-mr") of
                                        true -> 73;
                                        false -> case (Op =:= "lock-cmpxchg-mr") of
                                            true -> 74;
                                            false -> xa_op_id_bad(Op)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                109 -> xa_op_id_m(Op);
                110 -> case (Op =:= "neg-r") of
                    true -> 61;
                    false -> case (Op =:= "not-r") of
                        true -> 62;
                        false -> xa_op_id_bad(Op)
                    end
                end;
                111 -> case (Op =:= "or-rr") of
                    true -> 25;
                    false -> case (Op =:= "or-ri") of
                        true -> 32;
                        false -> case (Op =:= "out-dx-al") of
                            true -> 230;
                            false -> case (Op =:= "out-dx-ax") of
                                true -> 231;
                                false -> case (Op =:= "out-dx-eax") of
                                    true -> 232;
                                    false -> xa_op_id_bad(Op)
                                end
                            end
                        end
                    end
                end;
                112 -> xa_op_id_p(Op);
                113 -> case (Op =:= "quad-data") of
                    true -> 46;
                    false -> case (Op =:= "quad-label") of
                        true -> 47;
                        false -> xa_op_id_bad(Op)
                    end
                end;
                114 -> case (Op =:= "ret") of
                    true -> 21;
                    false -> case (Op =:= "rep-movsb") of
                        true -> 54;
                        false -> case (Op =:= "rep-movsq") of
                            true -> 55;
                            false -> case (Op =:= "rep-stosb") of
                                true -> 243;
                                false -> case (Op =:= "rep-stosq") of
                                    true -> 244;
                                    false -> case (Op =:= "rdtsc") of
                                        true -> 68;
                                        false -> case (Op =:= "ror-ri32") of
                                            true -> 137;
                                            false -> case (Op =:= "ror-ri64") of
                                                true -> 183;
                                                false -> case (Op =:= "rdgsbase") of
                                                    true -> 177;
                                                    false -> case (Op =:= "rdmsr") of
                                                        true -> 233;
                                                        false -> case (Op =:= "rdrand-r") of
                                                            true -> 235;
                                                            false -> case (Op =:= "rdseed-r") of
                                                                true -> 236;
                                                                false -> case (Op =:= "roundsd-xxi") of
                                                                    true -> 262;
                                                                    false -> xa_op_id_bad(Op)
                                                                end
                                                            end
                                                        end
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
                115 -> xa_op_id_s(Op);
                116 -> case (Op =:= "test-ri") of
                    true -> 13;
                    false -> case (Op =:= "test-rr") of
                        true -> 28;
                        false -> xa_op_id_bad(Op)
                    end
                end;
                117 -> case (Op =:= "ucomisd-xx") of
                    true -> 91;
                    false -> case (Op =:= "unpcklpd-xx") of
                        true -> 101;
                        false -> case (Op =:= "unpckhpd-xx") of
                            true -> 102;
                            false -> xa_op_id_bad(Op)
                        end
                    end
                end;
                118 -> xa_op_id_v(Op);
                119 -> case (Op =:= "wrgsbase") of
                    true -> 178;
                    false -> case (Op =:= "wrmsr") of
                        true -> 234;
                        false -> xa_op_id_bad(Op)
                    end
                end;
                120 -> case (Op =:= "xor-rr") of
                    true -> 27;
                    false -> case (Op =:= "xor-rr32") of
                        true -> 163;
                        false -> case (Op =:= "xor-ri") of
                            true -> 33;
                            false -> case (Op =:= "xgetbv") of
                                true -> 104;
                                false -> xa_op_id_bad(Op)
                            end
                        end
                    end
                end;
                122 -> case (Op =:= "zero-bytes") of
                    true -> 49;
                    false -> xa_op_id_bad(Op)
                end;
                _ -> xa_op_id_bad(Op)
            end
        end
    end.

%% Tail-recursively convert any string-head IR instructions into dense numeric-opcode form.
xa_norm_insts_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case is_number(Op) of
                true -> xa_norm_insts_loop(al_cdr(Xs), al_cons(Ins, Acc));
                false ->
                    Nins = al_cons(xa_op_id(Op), al_cdr(Ins)),
                    xa_norm_insts_loop(al_cdr(Xs), al_cons(Nins, Acc))
            end
    end.

%% Fast-path scan checking whether an instruction list still contains string mnemonics needing normalization.
xa_has_str_op_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_null(is_number(al_car(al_car(Xs)))) of
            true -> true;
            false -> xa_has_str_op_p(al_cdr(Xs))
        end
    end.

%% Normalize an IR stream to numeric opcodes only if any string mnemonics are present.
xa_norm_insts(Xs) ->
    case al_null(xa_has_str_op_p(Xs)) of
        true -> Xs;
        false -> xa_norm_insts_loop(Xs, nil)
    end.

%% Prepend a zero-operand x86-64 IR instruction onto a reverse instruction accumulator.
xa_op0(Op, Acc) ->
    al_cons([xa_op_id(Op)], Acc).

%% Prepend a one-operand x86-64 IR instruction onto a reverse instruction accumulator.
xa_op1(Op, X, Acc) ->
    al_cons([xa_op_id(Op), X], Acc).

%% Prepend a two-operand x86-64 IR instruction onto a reverse instruction accumulator.
xa_op2(Op, X, Y, Acc) ->
    al_cons([xa_op_id(Op), X, Y], Acc).

%% Prepend a three-operand x86-64 IR instruction onto a reverse instruction accumulator.
xa_op3(Op, X, Y, Z, Acc) ->
    al_cons([xa_op_id(Op), X, Y, Z], Acc).

%% Detect symbols with the 'xa-' prefix so xa-asm/xa-emit pass helper calls through unchanged.
xa_asm_is_xa_sym_p(S) ->
    case al_null(is_atom(S)) of
        true -> nil;
        false ->
            St = string:lowercase(al_str(S)),
            ((al_len(St) >= 3) andalso (al_sub(St, 0, 3) =:= "xa-"))
    end.

%% Reject nested xa-asm/xa-emit/xa-cmod-upd/xa-fnctx-upd macros inside instruction pipelines.
xa_asm_forbid_nested_p(S) ->
    case al_null(is_atom(S)) of
        true -> nil;
        false ->
            St = string:lowercase(al_str(S)),
            ((St =:= "xa-asm") orelse
                (St =:= "xa-emit") orelse
                (St =:= "xa-cmod-upd") orelse
                (St =:= "xa-fnctx-upd"))
    end.

%% Verify an S-expression operand list is nil-terminated before macro-expanding IR steps.
xa_asm_proper_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_asm_proper_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Lower one xa-asm step into a threaded xa-op0..3 call or pass through a valid xa-* helper.
xa_asm_step(Op) ->
    case (is_atom(Op) andalso (not (Op =:= nil orelse Op =:= [])) andalso (not (Op =:= true))) of
        true -> case al_truthy(xa_asm_forbid_nested_p(Op)) of
            true -> error(("xa-asm: nested macro step not allowed: " ++ al_str(Op)));
            false -> Op
        end;
        false -> case ((is_list(Op) andalso Op =/= []) andalso al_truthy(xa_asm_is_xa_sym_p(al_car(Op)))) of
            true -> case al_truthy(xa_asm_forbid_nested_p(al_car(Op))) of
                true -> error(("xa-asm: nested macro step not allowed: " ++ al_str(al_car(Op))));
                false -> Op
            end;
            false -> case ((is_list(Op) andalso Op =/= []) andalso
                is_atom(al_car(Op)) andalso
                al_truthy(xa_asm_proper_list_p(al_cdr(Op)))) of
                true -> Mn = string:lowercase(al_str(al_car(Op))),
                Id = xa_op_id(Mn),
                Args = al_cdr(Op),
                N = xa_list_len(Args),
                case (N =:= 0) of
                    true -> ['xa-op0', Id];
                    false -> case (N =:= 1) of
                        true -> ['xa-op1', Id, al_nth(0, Args)];
                        false -> case (N =:= 2) of
                            true -> ['xa-op2', Id, al_nth(0, Args), al_nth(1, Args)];
                            false -> case (N =:= 3) of
                                true -> ['xa-op3', Id, al_nth(0, Args), al_nth(1, Args), al_nth(2, Args)];
                                false -> error(("xa-asm: invalid operand count for " ++ Mn))
                            end
                        end
                    end
                end;
                false -> error("xa-asm: invalid instruction form")
            end
        end
    end.

%% Tail-recursively expand every step in an xa-asm body into a list of ->> pipeline forms.
xa_asm_steps_loop(Ops, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_asm_steps_loop(al_cdr(Ops), al_cons(xa_asm_step(al_car(Ops)), Acc))
    end.

%% Compile-time macro threading x86-64 IR instructions onto a reverse accumulator via ->>.
% @macro
xa_asm(Acc, Ops) ->
    ['->>' | al_cons(Acc, xa_asm_steps_loop(Ops, nil))].

%% Lower one xa-emit step into an xa-cmod-emit call or pass through a valid xa-* module helper.
xa_emit_step(Op) ->
    case (is_atom(Op) andalso (not (Op =:= nil orelse Op =:= [])) andalso (not (Op =:= true))) of
        true -> case al_truthy(xa_asm_forbid_nested_p(Op)) of
            true -> error(("xa-emit: nested macro step not allowed: " ++ al_str(Op)));
            false -> Op
        end;
        false -> case ((is_list(Op) andalso Op =/= []) andalso al_truthy(xa_asm_is_xa_sym_p(al_car(Op)))) of
            true -> case al_truthy(xa_asm_forbid_nested_p(al_car(Op))) of
                true -> error(("xa-emit: nested macro step not allowed: " ++ al_str(al_car(Op))));
                false -> Op
            end;
            false -> case ((is_list(Op) andalso Op =/= []) andalso
                is_atom(al_car(Op)) andalso
                al_truthy(xa_asm_proper_list_p(al_cdr(Op)))) of
                true -> Mn = string:lowercase(al_str(al_car(Op))),
                Id = xa_op_id(Mn),
                Args = al_cdr(Op),
                N = xa_list_len(Args),
                case (N > 4) of
                    true -> error(("xa-emit: invalid operand count for " ++ Mn));
                    false -> ['xa-cmod-emit', [list | al_cons(Id, Args)]]
                end;
                false -> error("xa-emit: invalid instruction form")
            end
        end
    end.

%% Tail-recursively expand every step in an xa-emit body into a list of ->> pipeline forms.
xa_emit_steps_loop(Ops, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_emit_steps_loop(al_cdr(Ops), al_cons(xa_emit_step(al_car(Ops)), Acc))
    end.

%% Compile-time macro threading x86-64 IR instructions directly onto a compiler module state via ->>.
% @macro
xa_emit(Mod, Ops) ->
    ['->>' | al_cons(Mod, xa_emit_steps_loop(Ops, nil))].

%% Linear membership test over small keyword, register, and label lists.
% -spec xa_sys_memq(A, list(A)) -> boolean().
xa_sys_memq(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= X) of
            true -> true;
            false -> xa_sys_memq(X, al_cdr(Xs))
        end
    end.

%% Emit cnt pushes of rax (= tag 7 nil) to zero-initialize large GC root frames.
xa_rt_pro_loop(Cnt, Acc) ->
    case (Cnt =< 0) of
        true -> Acc;
        false ->
            Buf = xa_asm(Acc, [push(0)]),
            xa_rt_pro_loop((Cnt - 1), Buf)
    end.

%% Emit cnt compact push-imm 7 instructions to initialize small GC root slots to nil.
xa_rt_pro_push7_loop(Cnt, Acc) ->
    case (Cnt =< 0) of
        true -> Acc;
        false ->
            Buf = xa_asm(Acc, [push_i(7)]),
            xa_rt_pro_push7_loop((Cnt - 1), Buf)
    end.

%% Initialize extra GC-traced stack frame slots with tagged nil (7) using inline pushes or rax.
xa_rt_pro_slots(Extra, Acc) ->
    case (Extra =< 0) of
        true -> Acc;
        false -> case (Extra =< 4) of
            true -> xa_rt_pro_push7_loop(Extra, Acc);
            false -> Buf = xa_asm(Acc, [mov_ri(0, 7)]),
            xa_rt_pro_loop(Extra, Buf)
        end
    end.

%% Emit the standard Alien runtime GC-scannable frame prologue: push rbp, nslots tag, rbx/r14/r15, nil slots, and raw scratch.
%% A frame needing more GC slots than the walkers scan fails the compile (`xa-frame-slots-check`).
xa_rt_pro_with(Nslots, Rawb, Acc) ->
    _N = xa_frame_slots_check(Nslots),
    Buf = xa_asm(Acc, [push(5)]),
    Buf_1 = xa_asm(Buf, [mov_rr(5, 4)]),
    Buf_2 = xa_asm(Buf_1, [push_i(Nslots)]),
    Buf_3 = xa_asm(Buf_2, [push(3)]),
    Buf_4 = xa_asm(Buf_3, [push(14)]),
    Buf_5 = xa_asm(Buf_4, [push(15)]),
    Extra = (Nslots - 3),
    Buf_6 = xa_rt_pro_slots(Extra, Buf_5),
    case (Rawb > 0) of
        true -> xa_asm(Buf_6, [sub_ri(4, Rawb)]);
        false -> Buf_6
    end.

%% Emit the standard Alien runtime frame epilogue restoring r15/r14/rbx/rsp/rbp and returning.
xa_rt_epi_onto(Acc) ->
    xa_asm(
        Acc,
        [mov_rm(15, 5, -32), mov_rm(14, 5, -24), mov_rm(3, 5, -16), mov_rr(4, 5), pop(5), ret()]
    ).

%% Emit a NUL-terminated 8-byte-aligned C string literal into .data under label lbl (shared by the
%% portable-runtime and AIR XAO data emitters).
xa_rt_data_cstr(Lbl, Text, Acc) ->
    xa_asm(Acc, [label(Lbl), ascii(Text), zero_bytes(1), align8()]).

%% Emit a byte-addressed C string without padding; callers must align any following tagged objects.
xa_rt_data_packed_cstr(Lbl, Text, Acc) ->
    xa_asm(Acc, [label(Lbl), ascii(Text), zero_bytes(1)]).

%% Emit a labeled 64-bit integer scalar word into .data.
xa_rt_data_q(Lbl, Val, Acc) ->
    Buf = xa_asm(Acc, [label(Lbl)]),
    xa_asm(Buf, [quad_data(Val)]).

%% Convert a 0-based local frame slot index to its negative rbp byte offset below the saved prologue registers
%% (shared by the buffer-based init/quote emitters).
% -spec xa_slot_off(integer()) -> integer().
xa_slot_off(Slot) ->
    S8 = (Slot * 8),
    (-40 - S8).

%% Largest GC slot count a counted frame may declare in its `[fp-8]` header: the runtime GC stack walkers scan a frame
%% only while that header is below 65536, so the slots of a larger frame would never be traced or updated.
% -spec xa_frame_max_slots() -> integer().
xa_frame_max_slots() ->
    65535.

%% Return `nslots` when a counted frame of that many GC slots stays within `xa-frame-max-slots`; otherwise fail the
%% compile, since the GC would silently skip the whole frame and leave its objects stale after the first collection.
% -spec xa_frame_slots_check(integer()) -> integer().
xa_frame_slots_check(Nslots) ->
    case (Nslots > xa_frame_max_slots()) of
        true -> error(("Frame error: a counted GC frame needs " ++ (al_str(Nslots) ++ " slots, above the 65535 the GC stack walkers scan (nest quoted literals less deeply or split the function)")));
        false -> Nslots
    end.

%% Highest init-frame GC slot a quoted `#(...)` literal may stage its elements in for one `rt_b_vec` call (16 KiB of
%% slots, half the 4096-slot sandbox frame cap). A literal whose `n` staging slots would end past it is built in place in
%% a heap vector instead (one slot), which keeps every startup init frame small and far below `xa-frame-max-slots`
%% however wide its quoted vectors are.
% -spec xa_init_qvec_slot_budget() -> integer().
xa_init_qvec_slot_budget() ->
    2048.

%% True when a quoted vector literal of `n` elements whose staging slots start at init-frame slot `slot` evaluates its
%% elements into consecutive GC slots for `rt_b_vec`; nil selects the in-place build (`rt_w2p_alloc_vec_nil`, then one
%% `rt_rem_slot` barrier store per element). Every x86-64 and AArch64 quote emitter and slot counter uses this test.
% -spec xa_init_qvec_staged_p(integer(), integer()) -> boolean().
xa_init_qvec_staged_p(Slot, N) ->
    (al_wrap((Slot + N)) =< xa_init_qvec_slot_budget()).

%% Emits one static 40-byte first-class builtin closure descriptor (header 10272, entry label, arity, nenv=0, self=nil),
%% self-aligned to 8 bytes: its tagged value is address + 4, so an odd start after an unaligned record reads as tag 5.
xa_rt_data_bclo(Clbl, Flbl, Arity, Acc) ->
    xa_asm(
        Acc,
        [align8(), label(Clbl), quad_data(10272), quad_label(Flbl), quad_data(Arity), quad_data(0), quad_data(7)]
    ).

%% Pack an even-length list of 32-bit unsigned constants into little-endian 64-bit .data quad words.
xa_rt_act_emit_u32s_onto(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            W0 = al_car(Xs),
            W1 = al_nth(1, Xs),
            Q = ((W1 * 4294967296) + W0),
            xa_rt_act_emit_u32s_onto(al_cdr(al_cdr(Xs)), xa_asm(Acc, [quad_data(Q)]))
    end.

%% Return the 64 FIPS 180-4 SHA-256 round constants K[0..63].
xa_rt_act_sha_k_list() ->
    [
        1116352408,
        1899447441,
        3049323471,
        3921009573,
        961987163,
        1508970993,
        2453635748,
        2870763221,
        3624381080,
        310598401,
        607225278,
        1426881987,
        1925078388,
        2162078206,
        2614888103,
        3248222580,
        3835390401,
        4022224774,
        264347078,
        604807628,
        770255983,
        1249150122,
        1555081692,
        1996064986,
        2554220882,
        2821834349,
        2952996808,
        3210313671,
        3336571891,
        3584528711,
        113926993,
        338241895,
        666307205,
        773529912,
        1294757372,
        1396182291,
        1695183700,
        1986661051,
        2177026350,
        2456956037,
        2730485921,
        2820302411,
        3259730800,
        3345764771,
        3516065817,
        3600352804,
        4094571909,
        275423344,
        430227734,
        506948616,
        659060556,
        883997877,
        958139571,
        1322822218,
        1537002063,
        1747873779,
        1955562222,
        2024104815,
        2227730452,
        2361852424,
        2428436474,
        2756734187,
        3204031479,
        3329325298
    ].

%% Emit one 4-round Intel SHA-NI group g (0..15) with interleaved message schedule expansion.
%% Expects rsi=block64, r8=&K32[0], xmm1=STATE0[A,B,E,F], xmm2=STATE1[C,D,G,H], xmm8=SHUF_MASK,
%% xmm3..xmm6 preloaded & byte-swapped with W[0..15], and xmm11..xmm14 preloaded with K[0..3].
%% Places `pshufd xmm0, xmm0, 14` immediately after the first `sha256rnds2` to hide its latency behind msg2.
xa_rt_act_emit_shani_group_onto(G, Acc) ->
    M0 = (3 + (G band 3)),
    M1 = (3 + ((G + 1) band 3)),
    M3 = (3 + ((G + 3) band 3)),
    Koff = (G * 16),
    A2 = case (G < 4) of
        true -> xa_asm(Acc, [movdqa_xx(0, (11 + G)), paddd_xx(0, M0), sha256rnds2_xx(2, 1), pshufd_xxi(0, 0, 14)]);
        false -> xa_asm(Acc, [movdqu_xm(0, 8, Koff), paddd_xx(0, M0), sha256rnds2_xx(2, 1), pshufd_xxi(0, 0, 14)])
    end,
    A3 = case ((G >= 3) andalso (G =< 14)) of
        true -> xa_asm(A2, [movdqa_xx(7, M0), palignr_xxi(7, M3, 4), paddd_xx(M1, 7), sha256msg2_xx(M1, M0)]);
        false -> A2
    end,
    A4 = case ((G >= 1) andalso (G =< 12)) of
        true -> xa_asm(A3, [sha256msg1_xx(M3, M0)]);
        false -> A3
    end,
    xa_asm(A4, [sha256rnds2_xx(1, 2)]).

%% Tail-recursively emit all 16 4-round SHA-NI groups (rounds 0..63).
xa_rt_act_emit_shani_groups_loop(G, Acc) ->
    case (G >= 16) of
        true -> Acc;
        false -> xa_rt_act_emit_shani_groups_loop((G + 1), xa_rt_act_emit_shani_group_onto(G, Acc))
    end.

%% Emit the shared 64-round SHA-NI block compression core: preloads all 4 message words W[0..15] up front,
%% saves initial STATE0/STATE1 in xmm9/xmm10, runs 16 4-round groups using preloaded K[0..3] in xmm11..xmm14,
%% and accumulates back into xmm1/xmm2. Preserves GPRs, xmm8, and xmm11..xmm14; clobbers xmm0, xmm3..7, xmm9..10.
xa_rt_act_emit_shani_64rounds_onto(Acc) ->
    _Th1 = xa_asm(
        Acc,
        [movdqu_xm(3, 6, 0), movdqu_xm(4, 6, 16), movdqu_xm(5, 6, 32), movdqu_xm(6, 6, 48), pshufb_xx(3, 8), pshufb_xx(4, 8), pshufb_xx(5, 8), pshufb_xx(6, 8), movdqa_xx(9, 1), movdqa_xx(10, 2)]
    ),
    _Th2 = xa_rt_act_emit_shani_groups_loop(0, _Th1),
    _Th3 = xa_op2("paddd-xx", 1, 9, _Th2),
    xa_op2("paddd-xx", 2, 10, _Th3).

%% Return the 6-byte encoding of SSE4.2 `crc32 rax, qword ptr [rsi]` (F2 48 0F 38 F1 06).
xa_rt_crc32c_q_bytes() ->
    bytes_concat([bytes_byte(242), bytes_byte(72), bytes_byte(15), bytes_byte(56), bytes_byte(241), bytes_byte(6)]).

%% Return the 5-byte encoding of SSE4.2 `crc32 eax, byte ptr [rsi]` (F2 0F 38 F0 06).
xa_rt_crc32c_b_bytes() ->
    bytes_concat([bytes_byte(242), bytes_byte(15), bytes_byte(56), bytes_byte(240), bytes_byte(6)]).

%% Emit the x86-64 SSE4.2 (+ optional PCLMULQDQ / AVX2+VPCLMULQDQ) CRC32C leaf `rt_crc32c_hw(rdi=seed_u32, rsi=ptr, rdx=len) -> rax=crc_u32`.
%% Frameless SysV nogc leaf; callers gate on `(rt_has_sse42 & 1) != 0` (`1`=SSE4.2, `3`=SSE4.2+PCLMUL, `7`=+VPCLMUL, `2`=SW).
%% Negative len runs `m4b_detect_sse42` and returns the flag stored.
xa_rt_crc32c_hw_onto(Acc) ->
    A0 = xa_asm(
        Acc,
        [label("rt_crc32c_hw"), cmp_ri(2, 0), jcc("l", ".Lrt_crc32c_hw_probe"), mov_rr32(0, 7), not_r(0), mov_rr32(0, 0)]
    ),
    A1 = xa_rt_crc32c_fast_onto(A0),
    xa_asm(
        A1,
        [label(".Lrt_crc32c_hw_1w"), cmp_ri(2, 8), jcc("b", ".Lrt_crc32c_hw_tail"), label(".Lrt_crc32c_hw_q"), ascii(xa_rt_crc32c_q_bytes()), add_ri(6, 8), sub_ri(2, 8), cmp_ri(2, 8), jcc("ae", ".Lrt_crc32c_hw_q"), label(".Lrt_crc32c_hw_tail"), cmp_ri(2, 0), jcc("e", ".Lrt_crc32c_hw_done"), label(".Lrt_crc32c_hw_b"), ascii(xa_rt_crc32c_b_bytes()), add_ri(6, 1), sub_ri(2, 1), jcc("ne", ".Lrt_crc32c_hw_b"), label(".Lrt_crc32c_hw_done"), not_r(0), mov_rr32(0, 0), ret(), label(".Lrt_crc32c_hw_probe"), call("m4b_detect_sse42"), mov_rrip(0, "rt_has_sse42"), ret(), fun xa_rt_crc32c_detect_onto/1]
    ).

%% Emit `m4b_detect_sse42()`, called by `m4b_detect_cpu_features`: sets `rt_has_sse42` to 1 when CPUID.1:ECX bit 20
%% (SSE4.2) is set and `ALIEN_NO_SSE42=1` is absent from the environment, else to 2 (portable CRC32C loop). Keeps rbx.
xa_rt_crc32c_detect_onto(Acc) ->
    xa_asm(
        Acc,
        [label("m4b_detect_sse42"), push(3), mov_ri(0, 1), xor_rr(1, 1), cpuid(), pop(3), mov_ri(0, 2), test_ri(1, 1048576), jcc("e", ".Lrt_sse42_store"), mov_rrip(8, "rt_cli_envp"), cmp_ri(8, 0), jcc("e", ".Lrt_sse42_set"), label(".Lrt_sse42_env_lp"), mov_rm(9, 8, 0), cmp_ri(9, 0), jcc("e", ".Lrt_sse42_set"), add_ri(8, 8), lea_rip(10, ".Lrt_sse42_env_key"), mov_ri(11, 15), label(".Lrt_sse42_env_cmp"), cmp_ri(11, 0), jcc("e", ".Lrt_sse42_env_hit"), movzx_rm8(0, 9, 0), movzx_rm8(2, 10, 0), cmp_rr(0, 2), jcc("ne", ".Lrt_sse42_env_lp"), add_ri(9, 1), add_ri(10, 1), sub_ri(11, 1), jmp(".Lrt_sse42_env_cmp"), label(".Lrt_sse42_env_hit"), movzx_rm8(0, 9, 0), cmp_ri(0, 49), jcc("ne", ".Lrt_sse42_env_lp"), movzx_rm8(0, 9, 1), cmp_ri(0, 0), jcc("e", ".Lrt_sse42_no"), jmp(".Lrt_sse42_env_lp"), label(".Lrt_sse42_no"), mov_ri(0, 2), jmp(".Lrt_sse42_store"), label(".Lrt_sse42_set"), mov_ri(0, 1), test_ri(1, 2), jcc("e", ".Lrt_sse42_store"), mov_ri(0, 3), mov_rr(10, 1), and_ri(10, 402653184), cmp_ri(10, 402653184), jcc("ne", ".Lrt_sse42_store"), mov_rrip(8, "rt_has_sse42"), test_ri(8, 8), jcc("ne", ".Lrt_sse42_cap3_sticky"), mov_rrip(8, "rt_cli_envp"), cmp_ri(8, 0), jcc("e", ".Lrt_sse42_vpchk"), label(".Lrt_sse42_noavx_lp"), mov_rm(9, 8, 0), cmp_ri(9, 0), jcc("e", ".Lrt_sse42_vpchk"), add_ri(8, 8), lea_rip(10, ".Lrt_sse42_noavx_key"), mov_ri(11, 14), label(".Lrt_sse42_noavx_cmp"), cmp_ri(11, 0), jcc("e", ".Lrt_sse42_noavx_hit"), movzx_rm8(0, 9, 0), movzx_rm8(2, 10, 0), cmp_rr(0, 2), jcc("ne", ".Lrt_sse42_noavx_lp"), add_ri(9, 1), add_ri(10, 1), sub_ri(11, 1), jmp(".Lrt_sse42_noavx_cmp"), label(".Lrt_sse42_noavx_hit"), movzx_rm8(0, 9, 0), cmp_ri(0, 49), jcc("ne", ".Lrt_sse42_noavx_lp"), movzx_rm8(0, 9, 1), cmp_ri(0, 0), jcc("e", ".Lrt_sse42_cap3"), jmp(".Lrt_sse42_noavx_lp"), label(".Lrt_sse42_cap3"), mov_ri(0, 3), jmp(".Lrt_sse42_store"), label(".Lrt_sse42_vpchk"), push(3), mov_ri(0, 0), cpuid(), cmp_ri(0, 7), jcc("b", ".Lrt_sse42_novp"), xor_rr(1, 1), xgetbv(), and_ri(0, 6), cmp_ri(0, 6), jcc("ne", ".Lrt_sse42_novp"), mov_ri(0, 7), xor_rr(1, 1), cpuid(), test_ri(3, 32), jcc("e", ".Lrt_sse42_novp"), test_ri(1, 1024), jcc("e", ".Lrt_sse42_novp"), pop(3), mov_ri(0, 7), jmp(".Lrt_sse42_store"), label(".Lrt_sse42_novp"), pop(3), mov_ri(0, 3), jmp(".Lrt_sse42_store"), label(".Lrt_sse42_cap3_sticky"), mov_ri(0, 11), label(".Lrt_sse42_store"), mov_ripr("rt_has_sse42", 0), ret(), label(".Lrt_sse42_env_key"), ascii("ALIEN_NO_SSE42="), label(".Lrt_sse42_noavx_key"), ascii("ALIEN_NO_AVX2=")]
    ).

%% Emit `rt_x64_detect_avx2_fma()` and `rt_x64_detect_avx512vl_dq()`: probe CPUID + OSXSAVE + XGETBV(0) + F16C + AVX2
%% and AVX-512F+DQ+VL for C-hosted `--out-obj`/`--lib`/ACR/Win64 binaries. Preserves rbx, rsi, rdi (SysV & Win64 safe).
xa_rt_x64_detect_avx2_onto(Acc) ->
    xa_asm(
        Acc,
        [label("rt_x64_detect_avx2_fma"), push(3), xor_rr(0, 0), mov_ripr("rt_has_avx512vl_dq", 0), cpuid(), mov_rr(8, 0), cmp_ri(8, 1), jcc("b", ".Lrt_det_avx2_done"), mov_ri(0, 1), cpuid(), mov_rr(9, 1), mov_rr(10, 9), and_ri(10, 939524096), cmp_ri(10, 939524096), jcc("ne", ".Lrt_det_chk_avx2"), xor_rr(1, 1), xgetbv(), and_ri(0, 6), cmp_ri(0, 6), jcc("ne", ".Lrt_det_avx2_done"), mov_ri(0, 1), mov_ripr("rt_has_f16c", 0), label(".Lrt_det_chk_avx2"), cmp_ri(8, 7), jcc("b", ".Lrt_det_avx2_done"), mov_rr(10, 9), and_ri(10, 402657280), cmp_ri(10, 402657280), jcc("ne", ".Lrt_det_avx2_done"), xor_rr(1, 1), xgetbv(), and_ri(0, 6), cmp_ri(0, 6), jcc("ne", ".Lrt_det_avx2_done"), mov_ri(0, 7), xor_rr(1, 1), cpuid(), test_ri(3, 32), jcc("e", ".Lrt_det_avx2_done"), mov_ri(0, 1), mov_ripr("rt_has_avx2_fma", 0), label(".Lrt_det_avx2_done"), pop(3), ret(), label("rt_x64_detect_avx512vl_dq"), push(3), mov_rrip(0, "rt_has_avx2_fma"), cmp_ri(0, 0), jcc("e", ".Lrt_det_a512_done"), mov_ri(0, 7), xor_rr(1, 1), cpuid(), shr_ri(3, 16), and_ri(3, 32771), cmp_ri(3, 32771), jcc("ne", ".Lrt_det_a512_done"), xor_rr(1, 1), xgetbv(), and_ri(0, 230), cmp_ri(0, 230), jcc("ne", ".Lrt_det_a512_done"), mov_ri(0, 1), mov_ripr("rt_has_avx512vl_dq", 0), label(".Lrt_det_a512_done"), pop(3), ret()]
    ).

%% Compare two equal-length strings right-to-left so label suffixes (e.g. .L123) diverge immediately.
% -spec xa_str_cmp_rev(string(), string(), integer()) -> integer().
xa_str_cmp_rev(S1, S2, Idx) ->
    case (Idx < 0) of
        true -> 0;
        false ->
            C1 = al_at(S1, Idx),
            C2 = al_at(S2, Idx),
            case (C1 < C2) of
                true -> -1;
                false -> case (C1 > C2) of
                    true -> 1;
                    false -> xa_str_cmp_rev(S1, S2, al_wrap((Idx - 1)))
                end
            end
    end.

%% Fast length-first, reverse-byte string comparator providing a total order for AVL symbol trees.
% -spec xa_str_cmp(string(), string()) -> integer().
xa_str_cmp(S1, S2) ->
    case (S1 =:= S2) of
        true -> 0;
        false ->
            L1 = al_len(S1),
            L2 = al_len(S2),
            case (L1 < L2) of
                true -> -1;
                false -> case (L1 > L2) of
                    true -> 1;
                    false -> xa_str_cmp_rev(S1, S2, al_wrap((L1 - 1)))
                end
            end
    end.

%% Return the greater of two numbers (used for AVL subtree height maintenance).
xa_max2(X, Y) ->
    case (X > Y) of
        true -> X;
        false -> Y
    end.

%% Insert or update a key-value entry in an immutable Stage-0 AVL map.
xa_avl_put(K, V, Tr) ->
    al_put(case (Tr =:= nil orelse Tr =:= []) of
    true -> #{};
    false -> Tr
end, K, V).

%% Look up a string key in an AVL tree, returning (t . val) if present or nil if absent.
xa_avl_get(K, Tr) ->
    case (Tr =:= nil orelse Tr =:= []) of
        true -> nil;
        false ->
            V = maps:get(K, Tr, nil),
            case (V =:= nil orelse V =:= []) of
                true ->
                    case maps:is_key(K, Tr) of
                        true -> [true];
                        false -> nil
                    end;
                false -> al_cons(true, V)
            end
    end.

%% Look up a key in a hash-map symbol table, returning (t . val) to disambiguate stored nil from absent.
xa_sb_get(S, Sb) ->
    case (Sb =:= nil orelse Sb =:= []) of
        true -> nil;
        false ->
            V = maps:get(S, Sb, nil),
            case (V =:= nil orelse V =:= []) of
                true ->
                    case maps:is_key(S, Sb) of
                        true -> [true];
                        false -> nil
                    end;
                false -> al_cons(true, V)
            end
    end.

%% Insert or update a key in a hash-map symbol table, lazily allocating the map when nil.
xa_sb_put(S, V, Sb) ->
    al_put(case (Sb =:= nil orelse Sb =:= []) of
    true -> #{};
    false -> Sb
end, S, V).

%% Non-consing lookup: returns the stored value directly (nil if absent).
%% ONLY use on maps whose stored values are never nil (else absent vs nil is ambiguous).
xa_sb_get_val(S, Sb) ->
    case (Sb =:= nil orelse Sb =:= []) of
        true -> nil;
        false -> maps:get(S, Sb, nil)
    end.

%% Non-consing membership test.
xa_sb_has_p(S, Sb) ->
    case (Sb =:= nil orelse Sb =:= []) of
        true -> nil;
        false -> maps:is_key(S, Sb)
    end.

%% Record a label's address/entry in the assembler label map, lazily creating the map if nil.
xa_lbl_put(Lbl, V, Ltbl) ->
    al_put(case (Ltbl =:= nil orelse Ltbl =:= []) of
    true -> #{};
    false -> Ltbl
end, Lbl, V).

%% Map x86-64 GPR number 0..15 to its 64-bit Intel/GAS register name (rax..r15).
% -spec xa_reg_name(integer()) -> string().
xa_reg_name(R) ->
    case R of
        0 -> "rax";
        1 -> "rcx";
        2 -> "rdx";
        3 -> "rbx";
        4 -> "rsp";
        5 -> "rbp";
        6 -> "rsi";
        7 -> "rdi";
        8 -> "r8";
        9 -> "r9";
        10 -> "r10";
        11 -> "r11";
        12 -> "r12";
        13 -> "r13";
        14 -> "r14";
        _ -> "r15"
    end.

%% Map x86-64 GPR number 0..15 to its low 8-bit register name (al..r15b).
% -spec xa_reg8_name(integer()) -> string().
xa_reg8_name(R) ->
    case R of
        0 -> "al";
        1 -> "cl";
        2 -> "dl";
        3 -> "bl";
        4 -> "spl";
        5 -> "bpl";
        6 -> "sil";
        7 -> "dil";
        8 -> "r8b";
        9 -> "r9b";
        10 -> "r10b";
        11 -> "r11b";
        12 -> "r12b";
        13 -> "r13b";
        14 -> "r14b";
        _ -> "r15b"
    end.

%% Map x86-64 GPR number 0..15 to its 32-bit register name (eax..r15d).
% -spec xa_reg32_name(integer()) -> string().
xa_reg32_name(R) ->
    case R of
        0 -> "eax";
        1 -> "ecx";
        2 -> "edx";
        3 -> "ebx";
        4 -> "esp";
        5 -> "ebp";
        6 -> "esi";
        7 -> "edi";
        8 -> "r8d";
        9 -> "r9d";
        10 -> "r10d";
        11 -> "r11d";
        12 -> "r12d";
        13 -> "r13d";
        14 -> "r14d";
        _ -> "r15d"
    end.

%% Map x86-64 GPR number 0..15 to its 16-bit register name (ax..r15w).
% -spec xa_reg16_name(integer()) -> string().
xa_reg16_name(R) ->
    case R of
        0 -> "ax";
        1 -> "cx";
        2 -> "dx";
        3 -> "bx";
        4 -> "sp";
        5 -> "bp";
        6 -> "si";
        7 -> "di";
        8 -> "r8w";
        9 -> "r9w";
        10 -> "r10w";
        11 -> "r11w";
        12 -> "r12w";
        13 -> "r13w";
        14 -> "r14w";
        _ -> "r15w"
    end.

%% Format an XMM vector register index as its Intel/GAS name (xmm0..xmm15).
% -spec xa_xmm_name(integer()) -> string().
xa_xmm_name(R) ->
    ("xmm" ++ al_str(R)).

%% Format a YMM AVX register index as its Intel/GAS name (ymm0..ymm15).
% -spec xa_ymm_name(integer()) -> string().
xa_ymm_name(R) ->
    ("ymm" ++ al_str(R)).

%% Map a canonical x86-64 condition-code mnemonic (o/no/b/ae/e/ne/be/a/s/ns/l/ge/le/g) to its 4-bit opcode nibble 0..15; fail closed on any other string.
% -spec xa_cc_code(string()) -> integer().
xa_cc_code(Cc) ->
    case (al_len(Cc) =:= 0) of
        true -> error("xa-cc-code: empty condition code");
        false ->
            case al_at(Cc, 0) of
                110 -> case (Cc =:= "ne") of
                    true -> 5;
                    false -> case (Cc =:= "no") of
                        true -> 1;
                        false -> case (Cc =:= "ns") of
                            true -> 9;
                            false -> error(("xa-cc-code: unknown condition code: " ++ Cc))
                        end
                    end
                end;
                101 -> case (Cc =:= "e") of
                    true -> 4;
                    false -> error(("xa-cc-code: unknown condition code: " ++ Cc))
                end;
                108 -> case (Cc =:= "l") of
                    true -> 12;
                    false -> case (Cc =:= "le") of
                        true -> 14;
                        false -> error(("xa-cc-code: unknown condition code: " ++ Cc))
                    end
                end;
                103 -> case (Cc =:= "g") of
                    true -> 15;
                    false -> case (Cc =:= "ge") of
                        true -> 13;
                        false -> error(("xa-cc-code: unknown condition code: " ++ Cc))
                    end
                end;
                97 -> case (Cc =:= "a") of
                    true -> 7;
                    false -> case (Cc =:= "ae") of
                        true -> 3;
                        false -> error(("xa-cc-code: unknown condition code: " ++ Cc))
                    end
                end;
                98 -> case (Cc =:= "b") of
                    true -> 2;
                    false -> case (Cc =:= "be") of
                        true -> 6;
                        false -> error(("xa-cc-code: unknown condition code: " ++ Cc))
                    end
                end;
                111 -> case (Cc =:= "o") of
                    true -> 0;
                    false -> error(("xa-cc-code: unknown condition code: " ++ Cc))
                end;
                115 -> case (Cc =:= "s") of
                    true -> 8;
                    false -> error(("xa-cc-code: unknown condition code: " ++ Cc))
                end;
                _ -> error(("xa-cc-code: unknown condition code: " ++ Cc))
            end
    end.

%% Format the low 8 bits of an integer as a two-character lowercase hex string via table slice.
% -spec xa_hex_byte(integer()) -> string().
xa_hex_byte(B) ->
    U = (B band 255),
    Off = al_wrap((U bsl 1)),
    al_sub("000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f909192939495969798999a9b9c9d9e9fa0a1a2a3a4a5a6a7a8a9aaabacadaeafb0b1b2b3b4b5b6b7b8b9babbbcbdbebfc0c1c2c3c4c5c6c7c8c9cacbcccdcecfd0d1d2d3d4d5d6d7d8d9dadbdcdddedfe0e1e2e3e4e5e6e7e8e9eaebecedeeeff0f1f2f3f4f5f6f7f8f9fafbfcfdfeff", Off, al_wrap((Off + 2))).

%% Build a hex string of cnt zero bytes using 8-byte chunks for fast padding.
% -spec xa_hex_zeros_loop(integer(), xa_ir_str_list()) -> string().
xa_hex_zeros_loop(Cnt, Acc) ->
    case (Cnt =< 0) of
        true -> xa_join_rev(Acc);
        false -> case (Cnt >= 8) of
            true -> xa_hex_zeros_loop(al_wrap((Cnt - 8)), al_cons("0000000000000000", Acc));
            false -> xa_hex_zeros_loop(al_wrap((Cnt - 1)), al_cons("00", Acc))
        end
    end.

%% Tail-recursively hex-encode bytes of an ASCII/raw string slice into a chunk accumulator.
% -spec xa_hex_str_loop(string(), integer(), integer(), xa_ir_str_list()) -> string().
xa_hex_str_loop(S, Idx, Lim, Acc) ->
    case (Idx >= Lim) of
        true -> xa_join_rev(Acc);
        false ->
            Cc = al_at(S, Idx),
            xa_hex_str_loop(S, al_wrap((Idx + 1)), Lim, al_cons(xa_hex_byte(Cc), Acc))
    end.

%% Encode a raw byte string into lowercase hex for ELF hex output.
% -spec xa_hex_ascii(string()) -> string().
xa_hex_ascii(S) ->
    xa_hex_str_loop(S, 0, al_len(S), nil).

%% Pack 1 machine-code byte into a tagged fixnum chunk (byte count 1 in bits 56..63).
% -spec xa_pk1(integer()) -> integer().
xa_pk1(B0) ->
    (72057594037927936 bor (B0 band 255)).

%% Pack 2 machine-code bytes little-endian into a single fixnum chunk (length 2 in high byte).
% -spec xa_pk2(integer(), integer()) -> integer().
xa_pk2(B0, B1) ->
    (144115188075855872 bor ((B0 band 255) bor al_wrap(((B1 band 255) bsl 8)))).

%% Pack 3 machine-code bytes little-endian into a single fixnum chunk (length 3 in high byte).
% -spec xa_pk3(integer(), integer(), integer()) -> integer().
xa_pk3(B0, B1, B2) ->
    (216172782113783808 bor ((B0 band 255) bor (al_wrap(((B1 band 255) bsl 8)) bor al_wrap(((B2 band 255) bsl 16))))).

%% Pack 4 machine-code bytes little-endian into a single fixnum chunk (length 4 in high byte).
% -spec xa_pk4(integer(), integer(), integer(), integer()) -> integer().
xa_pk4(B0, B1, B2, B3) ->
    (288230376151711744 bor ((B0 band 255) bor (al_wrap(((B1 band 255) bsl 8)) bor (al_wrap(((B2 band 255) bsl 16)) bor al_wrap(((B3 band 255) bsl 24)))))).

%% Pack 5 machine-code bytes little-endian into a single fixnum chunk (length 5 in high byte).
% -spec xa_pk5(integer(), integer(), integer(), integer(), integer()) -> integer().
xa_pk5(B0, B1, B2, B3, B4) ->
    (360287970189639680 bor ((B0 band 255) bor (al_wrap(((B1 band 255) bsl 8)) bor (al_wrap(((B2 band 255) bsl 16)) bor (al_wrap(((B3 band 255) bsl 24)) bor al_wrap(((B4 band 255) bsl 32))))))).

%% Pack 6 machine-code bytes little-endian into a single fixnum chunk (length 6 in high byte).
% -spec xa_pk6(integer(), integer(), integer(), integer(), integer(), integer()) -> integer().
xa_pk6(B0, B1, B2, B3, B4, B5) ->
    (432345564227567616 bor ((B0 band 255) bor (al_wrap(((B1 band 255) bsl 8)) bor (al_wrap(((B2 band 255) bsl 16)) bor (al_wrap(((B3 band 255) bsl 24)) bor (al_wrap(((B4 band 255) bsl 32)) bor al_wrap(((B5 band 255) bsl 40)))))))).

%% Pack a little-endian 32-bit word into a 4-byte fixnum chunk (length 4 in bits 56..63).
% -spec xa_pk_u32(integer()) -> integer().
xa_pk_u32(N) ->
    (288230376151711744 bor (N band 4294967295)).

%% Pack 1 prefix/opcode byte followed by a little-endian 32-bit word into a 5-byte fixnum chunk.
% -spec xa_pk1_u32(integer(), integer()) -> integer().
xa_pk1_u32(B0, N) ->
    (360287970189639680 bor ((B0 band 255) bor al_wrap(((N band 4294967295) bsl 8)))).

%% Pack 2 prefix/opcode bytes followed by a little-endian 32-bit word into a 6-byte fixnum chunk.
% -spec xa_pk2_u32(integer(), integer(), integer()) -> integer().
xa_pk2_u32(B0, B1, N) ->
    (432345564227567616 bor ((B0 band 255) bor (al_wrap(((B1 band 255) bsl 8)) bor al_wrap(((N band 4294967295) bsl 16))))).

%% Pack 3 prefix/opcode/ModRM bytes followed by a little-endian 32-bit word into a 7-byte fixnum chunk.
% -spec xa_pk3_u32(integer(), integer(), integer(), integer()) -> integer().
xa_pk3_u32(B0, B1, B2, N) ->
    (504403158265495552 bor ((B0 band 255) bor (al_wrap(((B1 band 255) bsl 8)) bor (al_wrap(((B2 band 255) bsl 16)) bor al_wrap(((N band 4294967295) bsl 24)))))).

%% Emit a 64-bit little-endian integer as two 4-byte packed chunks onto the raw byte stream.
xa_push_u64_raw(N, Acc) ->
    case ((N >= 0) andalso (N =< 1152921504606846975)) of
        true ->
            Lo = (N band 4294967295),
            Hi = (N bsr 32),
            [xa_pk_u32(Hi) | al_cons(xa_pk_u32(Lo), Acc)];
        false ->
            Lo_1 = al_mod(N, 4294967296),
            Diff = (N - Lo_1),
            Q = al_div(Diff, 4294967296),
            Hi_1 = al_mod(Q, 4294967296),
            A1 = al_cons(xa_pk_u32(Lo_1), Acc),
            al_cons(xa_pk_u32(Hi_1), A1)
    end.

%% Emit cnt bytes of NOP alignment padding as few instructions using Intel/AMD/GAS canonical 1..10-byte forms
%% (66 90 for 2B, 0F 1F /0 for 3..10B) pre-packed into fixnum chunks so fall-through paths decode fast.
xa_push_nops_raw(Cnt, Acc) ->
    case (Cnt =< 0) of
        true -> Acc;
        false -> case (Cnt >= 10) of
            true -> xa_push_nops_raw(al_wrap((Cnt - 10)), [288230376151711744 | al_cons(432346131684339302, Acc)]);
            false -> case Cnt of
                9 -> [288230376151711744 | al_cons(360287972406267750, Acc)];
                8 -> [288230376151711744 | al_cons(288230376160370447, Acc)];
                7 -> al_cons(504403158273892111, Acc);
                6 -> al_cons(432345565370453862, Acc);
                5 -> al_cons(360287970194104079, Acc);
                4 -> al_cons(288230376155913999, Acc);
                3 -> al_cons(216172782113791759, Acc);
                2 -> al_cons(144115188075892838, Acc);
                _ -> al_cons(72057594037928080, Acc)
            end
        end
    end.

%% Test whether an integer fits in unsigned 32-bit range [0, 2^32 - 1] (enables shorter mov r32, imm32).
xa_u32_fits(N) ->
    ((N >= 0) andalso (N =< 4294967295)).

%% Test whether an integer fits in signed 32-bit range [-2^31, 2^31 - 1].
xa_i32_fits(N) ->
    ((N >= -2147483648) andalso (N =< 2147483647)).

%% Assert that a displacement, immediate, or branch offset fits in signed 32-bit range.
xa_chk_i32(N, Ctx) ->
    case al_truthy(xa_i32_fits(N)) of
        true -> N;
        false -> error(("32-bit immediate/disp/rel out of range: " ++ Ctx))
    end.

%% Test whether a displacement, immediate, or short-branch offset fits in signed 8-bit [-128, 127].
% -spec xa_i8_fits(integer()) -> boolean().
xa_i8_fits(N) ->
    ((N >= -128) andalso (N =< 127)).

%% Return 1 if register index is extended (r8..r15 / xmm8..xmm15), else 0 for REX/VEX encoding.
% -spec xa_reg_hi(integer()) -> integer().
xa_reg_hi(R) ->
    case (R >= 8) of
        true -> 1;
        false -> 0
    end.

%% Extract the low 3-bit hardware register encoding field (0..7).
% -spec xa_reg_lo(integer()) -> integer().
xa_reg_lo(R) ->
    (R band 7).

%% Compose an x86-64 REX prefix byte (0x40 | W<<3 | R<<2 | X<<1 | B).
% -spec xa_rex(integer(), integer(), integer(), integer()) -> integer().
xa_rex(W, R, X, B) ->
    (64 bor (al_wrap((W bsl 3)) bor (al_wrap((R bsl 2)) bor (al_wrap((X bsl 1)) bor B)))).

%% Encodes a 64-bit x86-64 REX.W (`0x48`) prefix byte with `R` and `B` high-register bits and `X=0`.
% -spec xa_rex_w1(integer(), integer()) -> integer().
xa_rex_w1(Rhi, Bhi) ->
    (72 bor (al_wrap((Rhi bsl 2)) bor Bhi)).

%% Encodes a 64-bit REX.W (`0x48`) prefix byte with only the `B` register-extension bit set.
% -spec xa_rex_b(integer()) -> integer().
xa_rex_b(Bhi) ->
    (72 bor Bhi).

%% Compose an x86-64 ModR/M byte (mod<<6 | reg<<3 | rm).
% -spec xa_modrm(integer(), integer(), integer()) -> integer().
xa_modrm(M, Reg, Rm) ->
    (al_wrap((M bsl 6)) bor (al_wrap((Reg bsl 3)) bor Rm)).

%% O1 streaming peephole emitter: folds push/pop, jmp-to-next-label, redundant movs, and dead imm loads.
%% It has no lookahead, so only flag-preserving shifts by 0 are dropped here (never `add/sub/or/xor r, 0`).
xa_peep_emit(Ins, Acc) ->
    Op2 = al_car(Ins),
    case (Acc =:= nil orelse Acc =:= []) of
        true ->
            case Op2 of
                AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 94 -> case (al_car(al_cdr(Ins)) =:= al_car(al_cdr(al_cdr(Ins)))) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end;
                AlCase_2 when AlCase_2 =:= 34; AlCase_2 =:= 35; AlCase_2 =:= 36 -> case (al_car(al_cdr(al_cdr(Ins))) =:= 0) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end;
                _ -> al_cons(Ins, Acc)
            end;
        false ->
            Prev = al_car(Acc),
            Op1 = al_car(Prev),
            case Op2 of
                0 -> case (((Op1 =:= 7) orelse (Op1 =:= 8)) andalso (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins)))) of
                    true -> al_cons(Ins, al_cdr(Acc));
                    false -> al_cons(Ins, Acc)
                end;
                1 -> case (al_car(al_cdr(Ins)) =:= al_car(al_cdr(al_cdr(Ins)))) of
                    true -> Acc;
                    false -> case (Op1 =:= 1) of
                        true -> xa_peep_fold_movmov(Prev, Ins, Acc);
                        false -> case ((Op1 =:= 4) andalso (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins)))) of
                            true -> xa_peep_emit(Ins, al_cdr(Acc));
                            false -> al_cons(Ins, Acc)
                        end
                    end
                end;
                2 -> case ((Op1 =:= 3) andalso
                    (al_car(al_cdr(Prev)) =:= 5) andalso
                    (al_car(al_cdr(al_cdr(Ins))) =:= 5) andalso
                    (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(al_cdr(al_cdr(Ins)))))) of
                    true -> xa_peep_fold_pp(al_car(al_cdr(al_cdr(al_cdr(Prev)))), al_car(al_cdr(Ins)), Acc);
                    false -> case ((Op1 =:= 2) andalso
                        (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) andalso
                        (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(al_cdr(Ins)))) andalso
                        (al_car(al_cdr(al_cdr(al_cdr(Prev)))) =:= al_car(al_cdr(al_cdr(al_cdr(Ins))))) andalso
                        (not (al_car(al_cdr(Prev)) =:= al_car(al_cdr(al_cdr(Prev)))))) of
                        true -> Acc;
                        false -> case (al_car(al_cdr(al_cdr(Ins))) =:= 5) of
                            true ->
                                Fw = xa_peep_fwd_storeload2(Ins, Acc),
                                case (Fw =:= nil orelse Fw =:= []) of
                                    true -> al_cons(Ins, Acc);
                                    false -> Fw
                                end;
                            false -> al_cons(Ins, Acc)
                        end
                    end
                end;
                4 -> case (((Op1 =:= 4) orelse (Op1 =:= 1)) andalso (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins)))) of
                    true -> xa_peep_emit(Ins, al_cdr(Acc));
                    false -> al_cons(Ins, Acc)
                end;
                AlCase_3 when AlCase_3 =:= 34; AlCase_3 =:= 35; AlCase_3 =:= 36 -> case (al_car(al_cdr(al_cdr(Ins))) =:= 0) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end;
                19 -> case (Op1 =:= 18) of
                    true -> xa_peep_fold_pp(al_car(al_cdr(Prev)), al_car(al_cdr(Ins)), al_cdr(Acc));
                    false -> al_cons(Ins, Acc)
                end;
                79 -> case ((Op1 =:= 79) andalso
                    (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) andalso
                    (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(al_cdr(Ins))))) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end;
                80 -> case (((Op1 =:= 79) andalso
                        (al_car(al_cdr(Prev)) =:= al_car(al_cdr(al_cdr(Ins)))) andalso
                        (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(Ins)))) orelse
                    ((Op1 =:= 80) andalso
                        (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) andalso
                        (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(al_cdr(Ins)))))) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end;
                94 -> case (al_car(al_cdr(Ins)) =:= al_car(al_cdr(al_cdr(Ins)))) of
                    true -> Acc;
                    false -> case ((Op1 =:= 94) andalso
                        (((al_car(al_cdr(Prev)) =:= al_car(al_cdr(al_cdr(Ins)))) andalso
                                (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(Ins)))) orelse
                            ((al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) andalso
                                (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(al_cdr(Ins))))))) of
                        true -> Acc;
                        false -> al_cons(Ins, Acc)
                    end
                end;
                _ -> al_cons(Ins, Acc)
            end
    end.

%% O1 peephole rule canceling back-to-back inverse or overwritten mov-rr pairs.
xa_peep_fold_movmov(Prev, Ins, Acc) ->
    P1 = al_car(al_cdr(Prev)),
    P2 = al_car(al_cdr(al_cdr(Prev))),
    I1 = al_car(al_cdr(Ins)),
    I2 = al_car(al_cdr(al_cdr(Ins))),
    case ((P1 =:= I2) andalso (P2 =:= I1)) of
        true -> Acc;
        false -> case (P1 =:= I1) of
            true -> case (P2 =:= I2) of
                true -> Acc;
                false -> case (not (I2 =:= I1)) of
                    true -> xa_peep_emit(Ins, al_cdr(Acc));
                    false -> al_cons(Ins, Acc)
                end
            end;
            false -> al_cons(Ins, Acc)
        end
    end.

%% Fold push src; pop dst into nothing (same reg) or mov-rr dst, src during O1 peephole.
xa_peep_fold_pp(Src, Dst, Acc) ->
    case (Src =:= Dst) of
        true -> Acc;
        false -> xa_peep_emit([1, Dst, Src], Acc)
    end.

%% Detect flag-preserving no-op IR instructions (self-moves, shifts by 0) to drop anywhere. `add/sub/or/xor r, 0`
%% are NOT listed: they rewrite ZF/SF/PF/CF/OF, so they may only be elided when the next real instruction kills EFLAGS.
xa_peep_nop_p(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 94 -> (al_nth(1, Ins) =:= al_nth(2, Ins));
        AlCase_2 when AlCase_2 =:= 34; AlCase_2 =:= 35; AlCase_2 =:= 36 -> (al_nth(2, Ins) =:= 0);
        _ -> nil
    end.

%% Tail-recursively drive the O1 peephole pass over an IR stream; returns `'xa-need-norm` if symbolic opcodes appear.
xa_peep_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            I1 = al_car(Xs),
            R1 = al_cdr(Xs),
            Op = al_car(I1),
            case Op of
                AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 1; AlCase_1 =:= 2; AlCase_1 =:= 4; AlCase_1 =:= 19; AlCase_1 =:= 79; AlCase_1 =:= 80; AlCase_1 =:= 94 -> xa_peep_loop(R1, xa_peep_emit(I1, Acc));
                AlCase_2 when AlCase_2 =:= 34; AlCase_2 =:= 35; AlCase_2 =:= 36 -> case (al_nth(2, I1) =:= 0) of
                    true -> xa_peep_loop(R1, Acc);
                    false -> xa_peep_loop(R1, al_cons(I1, Acc))
                end;
                AlCase_3 when AlCase_3 =:= 11; AlCase_3 =:= 12; AlCase_3 =:= 32; AlCase_3 =:= 33 -> case ((al_nth(2, I1) =:= 0) andalso al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(R1)))) of
                    true -> xa_peep_loop(R1, Acc);
                    false -> xa_peep_loop(R1, al_cons(I1, Acc))
                end;
                _ -> case is_number(Op) of
                    true -> xa_peep_loop(R1, al_cons(I1, Acc));
                    false -> 'xa-need-norm'
                end
            end
    end.

%% Run the O1 peephole optimizer over an instruction list, normalizing symbolic opcodes lazily on demand (`-g`
%% statement labels are kept out of its way by `xa-dws-peep`).
xa_peephole(Insts) ->
    case al_truthy(xa_dws_ir_marked_p(Insts)) of
        true -> xa_dws_peep(Insts, nil);
        false ->
            Res = xa_peep_loop(Insts, nil),
            case (Res =:= 'xa-need-norm') of
                true -> xa_peep_loop(xa_norm_insts_loop(Insts, nil), nil);
                false -> Res
            end
    end.

%% Test whether an instruction is a direct jmp or jcc targeting a specific label.
xa_o2_branch_to_p(Ins, Lbl) ->
    Op = al_car(Ins),
    case ((Op =:= 7) orelse (Op =:= 8)) of
        true -> (al_nth(1, Ins) =:= Lbl);
        false -> case ((Op =:= 5) orelse (Op =:= 6)) of
            true -> (al_nth(2, Ins) =:= Lbl);
            false -> nil
        end
    end.

%% Test whether an instruction unconditionally overwrites a register without reading it first.
xa_o2_overwrites_reg_p(Ins, Reg) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 4; AlCase_1 =:= 16 -> (al_nth(1, Ins) =:= Reg);
        AlCase_2 when AlCase_2 =:= 1; AlCase_2 =:= 2; AlCase_2 =:= 14 -> ((al_nth(1, Ins) =:= Reg) andalso (not (al_nth(2, Ins) =:= Reg)));
        _ -> nil
    end.

%% Advance past consecutive numeric label definitions to inspect the first real instruction at that address.
xa_o2_skip_labels(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Xs)) =:= 0) of
            true -> xa_o2_skip_labels(al_cdr(Xs));
            false -> Xs
        end
    end.

%% Promote a small jump-threading alist to a hash map when more than 8 labels are recorded.
xa_o2_fwd_alist_to_map(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            E = al_car(Xs),
            xa_o2_fwd_alist_to_map(al_cdr(Xs), al_put(M, al_car(E), al_cdr(E)))
    end.

%% Insert a label -> forward-target entry into the O2 jump-threading table (alist for <=8 entries, hash map above).
xa_o2_fwd_put(Lbl, Val, Tbl, Cnt) ->
    case (Cnt < 8) of
        true -> al_cons(al_cons(Lbl, Val), Tbl);
        false -> case (Cnt =:= 8) of
            true -> al_put(xa_o2_fwd_alist_to_map(lists:reverse(Tbl), #{}), Lbl, Val);
            false -> al_put(Tbl, Lbl, Val)
        end
    end.

%% Build the O2 jump-threading table mapping labels that land directly on jmp or ret to their targets;
%% returns `'xa-need-norm` if any symbolic (non-numeric) opcode is encountered.
xa_o2_build_fwd_loop(Xs, Tbl, Cnt) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Tbl;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true -> Nxt = xa_o2_skip_labels(al_cdr(Xs)),
                case (Nxt =:= nil orelse Nxt =:= []) of
                    true -> xa_o2_build_fwd_loop(al_cdr(Xs), Tbl, Cnt);
                    false ->
                        Lbl = al_nth(1, Ins),
                        Ni = al_car(Nxt),
                        Nop = al_car(Ni),
                        case (not is_number(Nop)) of
                            true -> 'xa-need-norm';
                            false -> case ((Nop =:= 7) orelse (Nop =:= 8)) of
                                true -> Dst = al_nth(1, Ni),
                                case (not (Lbl =:= Dst)) of
                                    true -> xa_o2_build_fwd_loop(al_cdr(Xs), xa_o2_fwd_put(Lbl, al_cons(1, Dst), Tbl, Cnt), al_wrap((Cnt + 1)));
                                    false -> xa_o2_build_fwd_loop(al_cdr(Xs), Tbl, Cnt)
                                end;
                                false -> case (Nop =:= 21) of
                                    true -> xa_o2_build_fwd_loop(al_cdr(Xs), xa_o2_fwd_put(Lbl, al_cons(2, true), Tbl, Cnt), al_wrap((Cnt + 1)));
                                    false -> xa_o2_build_fwd_loop(al_cdr(Xs), Tbl, Cnt)
                                end
                            end
                        end
                end;
                false -> case is_number(Op) of
                    true -> xa_o2_build_fwd_loop(al_cdr(Xs), Tbl, Cnt);
                    false -> 'xa-need-norm'
                end
            end
    end.

%% Chase up to hops entries in the O2 jump-threading table, collapsing jump chains and jmp-to-ret.
xa_o2_resolve_lbl(Lbl, Ftbl, Hops, Isjmp) ->
    case (Hops =< 0) of
        true -> al_cons(1, Lbl);
        false ->
            Ent = xa_lbl_get_val(Lbl, Ftbl),
            case (Ent =:= nil orelse Ent =:= []) of
                true -> al_cons(1, Lbl);
                false -> case (al_car(Ent) =:= 2) of
                    true -> case al_truthy(Isjmp) of
                        true -> al_cons(2, true);
                        false -> al_cons(1, Lbl)
                    end;
                    false -> Dst = al_cdr(Ent),
                    case (Dst =:= Lbl) of
                        true -> al_cons(1, Lbl);
                        false -> xa_o2_resolve_lbl(Dst, Ftbl, al_wrap((Hops - 1)), Isjmp)
                    end
                end
            end
    end.

%% Rewrite jmp/jcc targets through the O2 jump-threading table (converting jmp-to-ret into ret).
xa_o2_thread_inst(Ins, Ftbl) ->
    case (Ftbl =:= nil orelse Ftbl =:= []) of
        true -> Ins;
        false ->
            Op = al_car(Ins),
            case ((Op =:= 7) orelse (Op =:= 8)) of
                true -> Lbl = al_nth(1, Ins),
                Res = xa_o2_resolve_lbl(Lbl, Ftbl, 4, true),
                case (al_car(Res) =:= 2) of
                    true -> [21];
                    false -> case (not (al_cdr(Res) =:= Lbl)) of
                        true -> [7, al_cdr(Res)];
                        false -> Ins
                    end
                end;
                false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                    true -> Lbl_1 = al_nth(2, Ins),
                    Res_1 = xa_o2_resolve_lbl(Lbl_1, Ftbl, 4, nil),
                    case (not (al_cdr(Res_1) =:= Lbl_1)) of
                        true -> [5, al_nth(1, Ins), al_cdr(Res_1)];
                        false -> Ins
                    end;
                    false -> Ins
                end
            end
    end.

%% Register-only instruction (no store, call, branch, label or implicit register) that a stack-slot reload may be
%% forwarded across: returns its destination register, -1 if it writes only flags, or nil if it is not such an op.
xa_peep_fwd_dst(X) ->
    case al_car(X) of
        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 2; AlCase_1 =:= 4; AlCase_1 =:= 14; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 37; AlCase_1 =:= 77; AlCase_1 =:= 61; AlCase_1 =:= 62; AlCase_1 =:= 38; AlCase_1 =:= 40; AlCase_1 =:= 42; AlCase_1 =:= 44; AlCase_1 =:= 187; AlCase_1 =:= 163; AlCase_1 =:= 245; AlCase_1 =:= 246; AlCase_1 =:= 247; AlCase_1 =:= 261; AlCase_1 =:= 266 -> al_nth(1, X);
        AlCase_2 when AlCase_2 =:= 10; AlCase_2 =:= 13; AlCase_2 =:= 22; AlCase_2 =:= 28; AlCase_2 =:= 263 -> -1;
        _ -> nil
    end.

%% Walk back over at most `k` already-emitted instructions looking for a store `mov [rbp+off], S` or prior load
%% `mov R, [rbp+off]` that a reload of [rbp+off] can be forwarded from; `wmask` accumulates registers written on the
%% way. Only register-only ops, conditional branches (fall-through path), and 8-byte stores (`mov-mr`/`mov-mi64`) to
%% OTHER, non-overlapping rbp slots may intervene; anything writing rbp is a blocker. Returns source reg, or nil.
xa_peep_fwd_find(Xs, Off, K, Wmask) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K =< 0)) of
        true -> nil;
        false ->
            X = al_car(Xs),
            Op = al_car(X),
            case (Op =:= 3) of
                true -> case (not (al_nth(1, X) =:= 5)) of
                    true -> nil;
                    false -> case (al_nth(2, X) =:= Off) of
                        true -> Sr = al_nth(3, X),
                        case ((Sr =:= 5) orelse (Sr =:= 4) orelse (not ((Wmask band al_wrap((1 bsl (Sr band 63)))) =:= 0))) of
                            true -> nil;
                            false -> Sr
                        end;
                        false -> case ((al_wrap((al_nth(2, X) - Off)) >= 8) orelse (al_wrap((Off - al_nth(2, X))) >= 8)) of
                            true -> xa_peep_fwd_find(al_cdr(Xs), Off, al_wrap((K - 1)), Wmask);
                            false -> nil
                        end
                    end
                end;
                false -> case (Op =:= 142) of
                    true -> case ((al_nth(1, X) =:= 5) andalso
                        ((al_wrap((al_nth(2, X) - Off)) >= 8) orelse (al_wrap((Off - al_nth(2, X))) >= 8))) of
                        true -> xa_peep_fwd_find(al_cdr(Xs), Off, al_wrap((K - 1)), Wmask);
                        false -> nil
                    end;
                    false -> case (Op =:= 2) of
                        true -> Xd = al_nth(1, X),
                        case (Xd =:= 5) of
                            true -> nil;
                            false -> case ((al_nth(2, X) =:= 5) andalso
                                (al_nth(3, X) =:= Off) andalso
                                (not (Xd =:= 4)) andalso
                                ((Wmask band al_wrap((1 bsl (Xd band 63)))) =:= 0)) of
                                true -> Xd;
                                false -> xa_peep_fwd_find(al_cdr(Xs), Off, al_wrap((K - 1)), (Wmask bor al_wrap((1 bsl (Xd band 63)))))
                            end
                        end;
                        false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                            true -> xa_peep_fwd_find(al_cdr(Xs), Off, al_wrap((K - 1)), Wmask);
                            false -> Xd_1 = xa_peep_fwd_dst(X),
                            case (Xd_1 =:= nil orelse Xd_1 =:= []) of
                                true -> nil;
                                false -> case (Xd_1 =:= -1) of
                                    true -> xa_peep_fwd_find(al_cdr(Xs), Off, al_wrap((K - 1)), Wmask);
                                    false -> case (Xd_1 =:= 5) of
                                        true -> nil;
                                        false -> xa_peep_fwd_find(al_cdr(Xs), Off, al_wrap((K - 1)), (Wmask bor al_wrap((1 bsl (Xd_1 band 63)))))
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Store/load-to-load forwarding: `mov [rbp+off], S` or `mov S, [rbp+off]` followed by `mov D, [rbp+off]` becomes
%% `mov D, S` (or drops the reload when D = S) when intervening instructions leave S and the slot intact (no GC).
%% Returns the new accumulator, or nil when the pattern does not apply.
xa_peep_fwd_storeload2(Ins, Acc) ->
    case ((Acc =:= nil orelse Acc =:= []) orelse (not (al_car(al_cdr(al_cdr(Ins))) =:= 5))) of
        true -> nil;
        false ->
            Sr = xa_peep_fwd_find(Acc, al_car(al_cdr(al_cdr(al_cdr(Ins)))), 8, 0),
            case (Sr =:= nil orelse Sr =:= []) of
                true -> nil;
                false -> case (Sr =:= al_car(al_cdr(Ins))) of
                    true -> Acc;
                    false -> al_cons([1, al_car(al_cdr(Ins)), Sr], Acc)
                end
            end
    end.

%% O2 peephole rule folding dead lea overwrites and combining lea + mov-rm/lea displacements within i32.
xa_peep_o2_fold_lea(Prev, Ins, Op2, Acc, Rem) ->
    case (al_nth(1, Prev) =:= al_nth(1, Ins)) of
        true ->
            case (Op2 =:= 4) of
                true -> xa_peep_o2_emit(Ins, al_cdr(Acc), Rem);
                false -> case ((Op2 =:= 1) andalso (not (al_nth(2, Ins) =:= al_nth(1, Ins)))) of
                    true -> xa_peep_o2_emit(Ins, al_cdr(Acc), Rem);
                    false -> case (((Op2 =:= 2) orelse (Op2 =:= 14)) andalso (al_nth(1, Prev) =:= al_nth(2, Ins))) of
                        true -> Sum = (al_nth(3, Prev) + al_nth(3, Ins)),
                        case al_truthy(xa_i32_fits(Sum)) of
                            true -> xa_peep_o2_emit([Op2, al_nth(1, Ins), al_nth(2, Prev), Sum], al_cdr(Acc), Rem);
                            false -> al_cons(Ins, Acc)
                        end;
                        false -> al_cons(Ins, Acc)
                    end
                end
            end;
        false -> al_cons(Ins, Acc)
    end.

%% Test whether an instruction writes a register or imposes a barrier to cross-instruction peephole copy tracking.
xa_peep_op_modifies_reg_p(Ins, Reg) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 3; AlCase_1 =:= 10; AlCase_1 =:= 13; AlCase_1 =:= 17; AlCase_1 =:= 22; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 39; AlCase_1 =:= 41; AlCase_1 =:= 43; AlCase_1 =:= 45; AlCase_1 =:= 188; AlCase_1 =:= 190; AlCase_1 =:= 248; AlCase_1 =:= 71; AlCase_1 =:= 75; AlCase_1 =:= 136; AlCase_1 =:= 142; AlCase_1 =:= 144; AlCase_1 =:= 150; AlCase_1 =:= 79; AlCase_1 =:= 81; AlCase_1 =:= 82; AlCase_1 =:= 83; AlCase_1 =:= 85; AlCase_1 =:= 86; AlCase_1 =:= 87; AlCase_1 =:= 88; AlCase_1 =:= 89; AlCase_1 =:= 90; AlCase_1 =:= 91; AlCase_1 =:= 92; AlCase_1 =:= 94; AlCase_1 =:= 95; AlCase_1 =:= 96; AlCase_1 =:= 97; AlCase_1 =:= 98; AlCase_1 =:= 99; AlCase_1 =:= 100; AlCase_1 =:= 101; AlCase_1 =:= 102; AlCase_1 =:= 105; AlCase_1 =:= 106; AlCase_1 =:= 107; AlCase_1 =:= 108; AlCase_1 =:= 109; AlCase_1 =:= 110; AlCase_1 =:= 111; AlCase_1 =:= 112; AlCase_1 =:= 113; AlCase_1 =:= 114; AlCase_1 =:= 115; AlCase_1 =:= 116; AlCase_1 =:= 117; AlCase_1 =:= 118; AlCase_1 =:= 119; AlCase_1 =:= 121; AlCase_1 =:= 122; AlCase_1 =:= 123; AlCase_1 =:= 124; AlCase_1 =:= 125; AlCase_1 =:= 126; AlCase_1 =:= 127; AlCase_1 =:= 128; AlCase_1 =:= 129; AlCase_1 =:= 130; AlCase_1 =:= 131; AlCase_1 =:= 133; AlCase_1 =:= 134; AlCase_1 =:= 161; AlCase_1 =:= 162; AlCase_1 =:= 164; AlCase_1 =:= 165; AlCase_1 =:= 166; AlCase_1 =:= 167; AlCase_1 =:= 168; AlCase_1 =:= 169; AlCase_1 =:= 170; AlCase_1 =:= 171; AlCase_1 =:= 172; AlCase_1 =:= 173; AlCase_1 =:= 174; AlCase_1 =:= 175; AlCase_1 =:= 176; AlCase_1 =:= 178; AlCase_1 =:= 179; AlCase_1 =:= 180; AlCase_1 =:= 181; AlCase_1 =:= 184; AlCase_1 =:= 185; AlCase_1 =:= 192; AlCase_1 =:= 193; AlCase_1 =:= 194; AlCase_1 =:= 195; AlCase_1 =:= 196; AlCase_1 =:= 197; AlCase_1 =:= 198; AlCase_1 =:= 199; AlCase_1 =:= 200; AlCase_1 =:= 201; AlCase_1 =:= 202; AlCase_1 =:= 203; AlCase_1 =:= 204; AlCase_1 =:= 205; AlCase_1 =:= 206; AlCase_1 =:= 208; AlCase_1 =:= 209; AlCase_1 =:= 210; AlCase_1 =:= 211; AlCase_1 =:= 212; AlCase_1 =:= 213; AlCase_1 =:= 214; AlCase_1 =:= 215; AlCase_1 =:= 216; AlCase_1 =:= 217; AlCase_1 =:= 218; AlCase_1 =:= 219; AlCase_1 =:= 220; AlCase_1 =:= 221; AlCase_1 =:= 222; AlCase_1 =:= 223; AlCase_1 =:= 224; AlCase_1 =:= 225; AlCase_1 =:= 226; AlCase_1 =:= 249; AlCase_1 =:= 250; AlCase_1 =:= 251; AlCase_1 =:= 252; AlCase_1 =:= 253; AlCase_1 =:= 254; AlCase_1 =:= 255; AlCase_1 =:= 256; AlCase_1 =:= 257; AlCase_1 =:= 258; AlCase_1 =:= 259; AlCase_1 =:= 262; AlCase_1 =:= 264; AlCase_1 =:= 265; AlCase_1 =:= 268; AlCase_1 =:= 269; AlCase_1 =:= 270 -> nil;
        AlCase_2 when AlCase_2 =:= 1; AlCase_2 =:= 2; AlCase_2 =:= 4; AlCase_2 =:= 11; AlCase_2 =:= 12; AlCase_2 =:= 14; AlCase_2 =:= 15; AlCase_2 =:= 16; AlCase_2 =:= 23; AlCase_2 =:= 24; AlCase_2 =:= 25; AlCase_2 =:= 26; AlCase_2 =:= 27; AlCase_2 =:= 29; AlCase_2 =:= 30; AlCase_2 =:= 31; AlCase_2 =:= 32; AlCase_2 =:= 33; AlCase_2 =:= 34; AlCase_2 =:= 35; AlCase_2 =:= 36; AlCase_2 =:= 37; AlCase_2 =:= 38; AlCase_2 =:= 40; AlCase_2 =:= 42; AlCase_2 =:= 44; AlCase_2 =:= 187; AlCase_2 =:= 245; AlCase_2 =:= 246; AlCase_2 =:= 247; AlCase_2 =:= 56; AlCase_2 =:= 57; AlCase_2 =:= 58; AlCase_2 =:= 61; AlCase_2 =:= 62; AlCase_2 =:= 67; AlCase_2 =:= 69; AlCase_2 =:= 70; AlCase_2 =:= 77; AlCase_2 =:= 78; AlCase_2 =:= 189; AlCase_2 =:= 80; AlCase_2 =:= 84; AlCase_2 =:= 93; AlCase_2 =:= 120; AlCase_2 =:= 132; AlCase_2 =:= 135; AlCase_2 =:= 137; AlCase_2 =:= 183; AlCase_2 =:= 138; AlCase_2 =:= 207; AlCase_2 =:= 139; AlCase_2 =:= 141; AlCase_2 =:= 143; AlCase_2 =:= 148; AlCase_2 =:= 163; AlCase_2 =:= 177; AlCase_2 =:= 260; AlCase_2 =:= 261; AlCase_2 =:= 266; AlCase_2 =:= 271; AlCase_2 =:= 272 -> (al_nth(1, Ins) =:= Reg);
        AlCase_3 when AlCase_3 =:= 76; AlCase_3 =:= 140; AlCase_3 =:= 145 -> (al_nth(2, Ins) =:= Reg);
        _ -> true
    end.

%% Test whether a single lookahead instruction is guaranteed to clobber EFLAGS without reading them.
xa_peep_eflags_safe_next_p(Ins) ->
    case al_null((is_list(Ins) andalso Ins =/= [])) of
        true -> nil;
        false ->
            case al_car(Ins) of
                AlCase_1 when AlCase_1 =:= 9; AlCase_1 =:= 10; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 13; AlCase_1 =:= 21; AlCase_1 =:= 22; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 28; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 59; AlCase_1 =:= 163; AlCase_1 =:= 266 -> true;
                _ -> nil
            end
    end.

%% Test whether EFLAGS is provably dead across at most `depth` straight-line non-flag-reading instructions before
%% reaching an instruction that unconditionally kills EFLAGS without reading them.
xa_peep_eflags_dead_p(Xs, Depth) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Depth =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case al_truthy(xa_peep_nop_p(Ins)) of
                true -> xa_peep_eflags_dead_p(al_cdr(Xs), Depth);
                false -> case ((Op =:= 50) orelse (Op =:= 51) orelse (Op =:= 191) orelse (Op =:= 267)) of
                    true -> xa_peep_eflags_dead_p(al_cdr(Xs), Depth);
                    false -> case al_truthy(xa_peep_eflags_safe_next_p(Ins)) of
                        true -> true;
                        false -> case Op of
                            AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 2; AlCase_1 =:= 3; AlCase_1 =:= 4; AlCase_1 =:= 14; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 17; AlCase_1 =:= 18; AlCase_1 =:= 19; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 38; AlCase_1 =:= 39; AlCase_1 =:= 40; AlCase_1 =:= 41; AlCase_1 =:= 42; AlCase_1 =:= 43; AlCase_1 =:= 44; AlCase_1 =:= 187; AlCase_1 =:= 45; AlCase_1 =:= 188; AlCase_1 =:= 196; AlCase_1 =:= 197; AlCase_1 =:= 210; AlCase_1 =:= 211; AlCase_1 =:= 245; AlCase_1 =:= 246; AlCase_1 =:= 247; AlCase_1 =:= 248; AlCase_1 =:= 56; AlCase_1 =:= 70; AlCase_1 =:= 71; AlCase_1 =:= 135; AlCase_1 =:= 136; AlCase_1 =:= 142; AlCase_1 =:= 150; AlCase_1 =:= 261 -> xa_peep_eflags_dead_p(al_cdr(Xs), al_wrap((Depth - 1)));
                            _ -> nil
                        end
                    end
                end
            end
    end.

%% Scan lookahead instruction stream skipping nops and align directives to find the next real instruction.
xa_peep_next_real_ins(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_peep_nop_p(al_car(Xs))) of
            true -> xa_peep_next_real_ins(al_cdr(Xs));
            false -> case al_truthy(begin
                Op = al_car(al_car(Xs)),
                ((Op =:= 50) orelse (Op =:= 51) orelse (Op =:= 191) orelse (Op =:= 267))
            end) of
                true -> xa_peep_next_real_ins(al_cdr(Xs));
                false -> al_car(Xs)
            end
        end
    end.

%% Drop a dead pure register producer `prev2` sitting immediately behind a non-reading `mov-mr`/`mov-mi64` store
%% `prev` when `ins` unconditionally overwrites `prev2`'s destination register without reading it.
xa_peep_o2_dead_before_store(Prev, Ins, Acc, Rem) ->
    case al_null(al_cdr(Acc)) of
        true -> nil;
        false ->
            Prev2 = al_car(al_cdr(Acc)),
            Op2a = al_car(Prev2),
            case ((Op2a =:= 1) orelse
                (Op2a =:= 4) orelse
                (Op2a =:= 14) orelse
                ((Op2a =:= 2) andalso (al_car(al_cdr(al_cdr(Prev2))) =:= 5))) of
                true ->
                    Ra = al_car(al_cdr(Prev2)),
                    Op1 = al_car(Prev),
                    case (al_truthy(xa_o2_overwrites_reg_p(Ins, Ra)) andalso
                        (not (al_car(al_cdr(Prev)) =:= Ra)) andalso
                        ((Op1 =:= 142) orelse (not (al_car(al_cdr(al_cdr(al_cdr(Prev)))) =:= Ra)))) of
                        true -> xa_peep_o2_emit(Ins, al_cons(Prev, al_cdr(al_cdr(Acc))), Rem);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Process mov-rr against immediate previous instruction in O2 peephole pass.
% local
xa_peep_o2_emit_mov(Prev, Op1, Ins, Acc, Rem) ->
    case (Op1 =:= 1) of
        true -> xa_peep_o2_fold_movmov(Prev, Ins, Acc, Rem);
        false -> case (Op1 =:= 14) of
            true -> xa_peep_o2_fold_lea(Prev, Ins, 1, Acc, Rem);
            false -> case ((Op1 =:= 4) andalso
                (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) andalso
                (not (al_car(al_cdr(al_cdr(Ins))) =:= al_car(al_cdr(Ins))))) of
                true -> xa_peep_o2_emit(Ins, al_cdr(Acc), Rem);
                false -> case ((Op1 =:= 2) andalso
                    (al_car(al_cdr(al_cdr(Prev))) =:= 5) andalso
                    (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) andalso
                    (not (al_car(al_cdr(al_cdr(Ins))) =:= al_car(al_cdr(Ins))))) of
                    true -> xa_peep_o2_emit(Ins, al_cdr(Acc), Rem);
                    false -> case ((Op1 =:= 3) orelse (Op1 =:= 142)) of
                        true -> Ds = xa_peep_o2_dead_before_store(Prev, Ins, Acc, Rem),
                        case (Ds =:= nil orelse Ds =:= []) of
                            true -> al_cons(Ins, Acc);
                            false -> Ds
                        end;
                        false -> al_cons(Ins, Acc)
                    end
                end
            end
        end
    end.

%% Fold `mov r, 0` into the shorter zero-latency `xor r64, r64` (`27`) when EFLAGS is provably dead and
%% the next instruction does not immediately overwrite or copy-fold `r`.
xa_peep_o2_zero_ri(Ins, Acc, Rem) ->
    case ((al_car(al_cdr(al_cdr(Ins))) =:= 0) andalso
        (not ((is_list(Rem) andalso Rem =/= []) andalso
            (al_truthy(xa_o2_overwrites_reg_p(al_car(Rem), al_car(al_cdr(Ins)))) orelse
                ((al_car(al_car(Rem)) =:= 1) andalso (al_nth(2, al_car(Rem)) =:= al_car(al_cdr(Ins))))))) andalso
        al_truthy(xa_peep_eflags_dead_p(Rem, 3))) of
        true -> al_cons([27, al_car(al_cdr(Ins)), al_car(al_cdr(Ins))], Acc);
        false -> al_cons(Ins, Acc)
    end.

%% Handles a mov-rr step against the previous instruction, dropping swaps and redundant moves.
% local
xa_peep_o2_emit_op1(Prev, Op1, Ins, Acc, Rem) ->
    case (al_car(al_cdr(Ins)) =:= al_car(al_cdr(al_cdr(Ins)))) of
        true -> Acc;
        false -> case ((not al_null(al_cdr(Acc))) andalso (al_car(al_car(al_cdr(Acc))) =:= 1)) of
            true -> Prev2 = al_car(al_cdr(Acc)),
            Ra = al_car(al_cdr(Prev2)),
            Rb = al_car(al_cdr(al_cdr(Prev2))),
            I1 = al_car(al_cdr(Ins)),
            I2 = al_car(al_cdr(al_cdr(Ins))),
            case ((((I1 =:= Rb) andalso (I2 =:= Ra)) orelse ((I1 =:= Ra) andalso (I2 =:= Rb))) andalso
                al_null(xa_peep_op_modifies_reg_p(Prev, Ra)) andalso
                al_null(xa_peep_op_modifies_reg_p(Prev, Rb))) of
                true -> Acc;
                false -> xa_peep_o2_emit_mov(Prev, Op1, Ins, Acc, Rem)
            end;
            false -> xa_peep_o2_emit_mov(Prev, Op1, Ins, Acc, Rem)
        end
    end.

%% Handles a mov-mi step, folding it into a preceding mov, lea, store or load when safe.
% local
xa_peep_o2_emit_op2(Prev, Op1, Ins, Acc, Rem) ->
    case (Op1 =:= 1) of
        true -> case ((al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) andalso
            (al_car(al_cdr(Prev)) =:= al_car(al_cdr(al_cdr(Ins))))) of
            true ->
                xa_peep_o2_emit(
                    [2, al_car(al_cdr(Ins)), al_car(al_cdr(al_cdr(Prev))), al_car(al_cdr(al_cdr(al_cdr(Ins))))],
                    al_cdr(Acc),
                    Rem
                );
            false -> xa_peep_o2_emit_copy3(Prev, Ins, Acc, Rem)
        end;
        false -> case (Op1 =:= 14) of
            true -> xa_peep_o2_fold_lea(Prev, Ins, 2, Acc, Rem);
            false -> case ((Op1 =:= 3) andalso
                (al_car(al_cdr(Prev)) =:= 5) andalso
                (al_car(al_cdr(al_cdr(Ins))) =:= 5) andalso
                (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(al_cdr(al_cdr(Ins)))))) of
                true -> xa_peep_o2_fold_pp(al_car(al_cdr(al_cdr(al_cdr(Prev)))), al_car(al_cdr(Ins)), Acc, Rem);
                false -> case ((Op1 =:= 2) andalso
                    (al_car(al_cdr(al_cdr(Ins))) =:= 5) andalso
                    (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) andalso
                    (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(al_cdr(Ins)))) andalso
                    (al_car(al_cdr(al_cdr(al_cdr(Prev)))) =:= al_car(al_cdr(al_cdr(al_cdr(Ins))))) andalso
                    (not (al_car(al_cdr(Prev)) =:= al_car(al_cdr(al_cdr(Prev)))))) of
                    true -> Acc;
                    false -> Ds = case ((Op1 =:= 3) orelse (Op1 =:= 142)) of
                        true -> xa_peep_o2_dead_before_store(Prev, Ins, Acc, Rem);
                        false -> nil
                    end,
                    case (not (Ds =:= nil orelse Ds =:= [])) of
                        true -> Ds;
                        false -> case (al_car(al_cdr(al_cdr(Ins))) =:= 5) of
                            true -> Fw = xa_peep_fwd_storeload2(Ins, Acc),
                            case (Fw =:= nil orelse Fw =:= []) of
                                true -> al_cons(Ins, Acc);
                                false -> Fw
                            end;
                            false -> al_cons(Ins, Acc)
                        end
                    end
                end
            end
        end
    end.

%% Handles a store step, folding it against a preceding mov, load or store.
% local
xa_peep_o2_emit_op3(Prev, Op1, Ins, Acc, Rem) ->
    case ((Op1 =:= 1) andalso
        (al_car(al_cdr(al_cdr(al_cdr(Ins)))) =:= al_car(al_cdr(Prev))) andalso
        (not (al_car(al_cdr(Prev)) =:= al_car(al_cdr(al_cdr(Prev)))))) of
        true -> al_cons([3, al_car(al_cdr(Ins)), al_car(al_cdr(al_cdr(Ins))), al_car(al_cdr(al_cdr(Prev)))], Acc);
        false -> case ((Op1 =:= 2) andalso
            (al_car(al_cdr(al_cdr(Prev))) =:= 5) andalso
            (al_car(al_cdr(Ins)) =:= 5) andalso
            (al_car(al_cdr(Prev)) =:= al_car(al_cdr(al_cdr(al_cdr(Ins))))) andalso
            (al_car(al_cdr(al_cdr(al_cdr(Prev)))) =:= al_car(al_cdr(al_cdr(Ins)))) andalso
            (not (al_car(al_cdr(Prev)) =:= 5))) of
            true -> Acc;
            false -> case ((Op1 =:= 3) andalso
                (al_car(al_cdr(Prev)) =:= 5) andalso
                (al_car(al_cdr(Ins)) =:= 5) andalso
                (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(al_cdr(Ins))))) of
                true -> xa_peep_o2_emit(Ins, al_cdr(Acc), Rem);
                false -> al_cons(Ins, Acc)
            end
        end
    end.

%% Handles a mov-ri step, folding it into a preceding lea, mov or store when safe.
% local
xa_peep_o2_emit_op4(Prev, Op1, Ins, Acc, Rem) ->
    case (Op1 =:= 14) of
        true -> xa_peep_o2_fold_lea(Prev, Ins, 4, Acc, Rem);
        false -> case ((Op1 =:= 4) andalso (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins)))) of
            true -> xa_peep_o2_emit(Ins, al_cdr(Acc), Rem);
            false -> case (Op1 =:= 1) of
                true -> case (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) of
                    true -> xa_peep_o2_emit(Ins, al_cdr(Acc), Rem);
                    false -> xa_peep_o2_emit_copy3(Prev, Ins, Acc, Rem)
                end;
                false -> case ((Op1 =:= 2) andalso
                    (al_car(al_cdr(al_cdr(Prev))) =:= 5) andalso
                    (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins)))) of
                    true -> xa_peep_o2_emit(Ins, al_cdr(Acc), Rem);
                    false -> case ((Op1 =:= 3) orelse (Op1 =:= 142)) of
                        true -> Ds = xa_peep_o2_dead_before_store(Prev, Ins, Acc, Rem),
                        case (not (Ds =:= nil orelse Ds =:= [])) of
                            true -> Ds;
                            false -> xa_peep_o2_zero_ri(Ins, Acc, Rem)
                        end;
                        false -> xa_peep_o2_zero_ri(Ins, Acc, Rem)
                    end
                end
            end
        end
    end.

%% Folds consecutive add/sub immediate steps with a zero or fitting sum.
% local
xa_peep_o2_emit_alu_ri(Op2, Prev, Op1, Ins, Acc, Rem) ->
    case Op2 of
        11 -> case ((al_car(al_cdr(al_cdr(Ins))) =:= 0) andalso
            al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(Rem)))) of
            true -> Acc;
            false -> case ((Op1 =:= 11) andalso
                (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) andalso
                al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(Rem)))) of
                true -> Sum = (al_car(al_cdr(al_cdr(Prev))) + al_car(al_cdr(al_cdr(Ins)))),
                case (Sum =:= 0) of
                    true -> al_cdr(Acc);
                    false -> case al_truthy(xa_i32_fits(Sum)) of
                        true -> xa_peep_o2_emit([11, al_car(al_cdr(Ins)), Sum], al_cdr(Acc), Rem);
                        false -> al_cons(Ins, Acc)
                    end
                end;
                false -> al_cons(Ins, Acc)
            end
        end;
        12 -> case ((al_car(al_cdr(al_cdr(Ins))) =:= 0) andalso
            al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(Rem)))) of
            true -> Acc;
            false -> case ((Op1 =:= 12) andalso
                (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) andalso
                al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(Rem)))) of
                true -> Sum_1 = (al_car(al_cdr(al_cdr(Prev))) + al_car(al_cdr(al_cdr(Ins)))),
                case (Sum_1 =:= 0) of
                    true -> al_cdr(Acc);
                    false -> case al_truthy(xa_i32_fits(Sum_1)) of
                        true -> xa_peep_o2_emit([12, al_car(al_cdr(Ins)), Sum_1], al_cdr(Acc), Rem);
                        false -> al_cons(Ins, Acc)
                    end
                end;
                false -> al_cons(Ins, Acc)
            end
        end;
        _ -> nil
    end.

%% Folds consecutive shift steps whose combined count stays below 64.
% local
xa_peep_o2_emit_shift(Op2, Prev, Op1, Ins, Acc, Rem) ->
    case Op2 of
        34 -> case (al_car(al_cdr(al_cdr(Ins))) =:= 0) of
            true -> Acc;
            false -> case ((Op1 =:= 34) andalso
                (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) andalso
                al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(Rem)))) of
                true -> K1 = al_car(al_cdr(al_cdr(Prev))),
                K2 = al_car(al_cdr(al_cdr(Ins))),
                Sum = (K1 + K2),
                case ((K1 > 0) andalso (K1 < 64) andalso (K2 > 0) andalso (K2 < 64) andalso (Sum < 64)) of
                    true -> xa_peep_o2_emit([34, al_car(al_cdr(Ins)), Sum], al_cdr(Acc), Rem);
                    false -> al_cons(Ins, Acc)
                end;
                false -> al_cons(Ins, Acc)
            end
        end;
        36 -> case (al_car(al_cdr(al_cdr(Ins))) =:= 0) of
            true -> Acc;
            false -> case ((Op1 =:= 36) andalso
                (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) andalso
                al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(Rem)))) of
                true -> K1_1 = al_car(al_cdr(al_cdr(Prev))),
                K2_1 = al_car(al_cdr(al_cdr(Ins))),
                Sum_1 = (K1_1 + K2_1),
                case ((K1_1 > 0) andalso (K1_1 < 64) andalso (K2_1 > 0) andalso (K2_1 < 64) andalso (Sum_1 < 64)) of
                    true -> xa_peep_o2_emit([36, al_car(al_cdr(Ins)), Sum_1], al_cdr(Acc), Rem);
                    false -> al_cons(Ins, Acc)
                end;
                false -> al_cons(Ins, Acc)
            end
        end;
        _ -> nil
    end.

%% Handles the remaining SIMD and exchange steps that only fold against an identical predecessor.
% local
xa_peep_o2_emit_misc(Op2, Prev, Op1, Ins, Acc, Rem) ->
    case Op2 of
        79 -> case ((Op1 =:= 79) andalso
            (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) andalso
            (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(al_cdr(Ins))))) of
            true -> Acc;
            false -> al_cons(Ins, Acc)
        end;
        80 -> case (((Op1 =:= 79) andalso
                (al_car(al_cdr(Prev)) =:= al_car(al_cdr(al_cdr(Ins)))) andalso
                (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(Ins)))) orelse
            ((Op1 =:= 80) andalso
                (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) andalso
                (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(al_cdr(Ins)))))) of
            true -> Acc;
            false -> al_cons(Ins, Acc)
        end;
        94 -> case ((Op1 =:= 94) andalso
            (((al_car(al_cdr(Prev)) =:= al_car(al_cdr(al_cdr(Ins)))) andalso
                    (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(Ins)))) orelse
                ((al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) andalso
                    (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(al_cdr(Ins))))))) of
            true -> Acc;
            false -> al_cons(Ins, Acc)
        end;
        _ -> al_cons(Ins, Acc)
    end.

%% Primary O2 streaming peephole emitter adding label branch-fallthrough elimination, base forwarding, and lea folding.
%% EFLAGS-visible rewrites (zero-imm ALU elision, add/sub/shl/sar folds) lazily inspect `rem` for a flag-killing next instruction.
xa_peep_o2_emit(Ins, Acc, Rem) ->
    Op2 = al_car(Ins),
    case (Acc =:= nil orelse Acc =:= []) of
        true ->
            case (Op2 =:= 4) of
                true -> xa_peep_o2_zero_ri(Ins, Acc, Rem);
                false -> case (((Op2 =:= 11) orelse (Op2 =:= 12) orelse (Op2 =:= 32) orelse (Op2 =:= 33)) andalso
                    (al_car(al_cdr(al_cdr(Ins))) =:= 0) andalso
                    al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(Rem)))) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end
            end;
        false ->
            Prev = al_car(Acc),
            Op1 = al_car(Prev),
            case Op2 of
                0 -> xa_peep_o2_emit_lbl(Ins, Acc, Rem);
                1 -> xa_peep_o2_emit_op1(Prev, Op1, Ins, Acc, Rem);
                2 -> xa_peep_o2_emit_op2(Prev, Op1, Ins, Acc, Rem);
                3 -> xa_peep_o2_emit_op3(Prev, Op1, Ins, Acc, Rem);
                4 -> xa_peep_o2_emit_op4(Prev, Op1, Ins, Acc, Rem);
                AlCase_1 when AlCase_1 =:= 11; AlCase_1 =:= 12 -> xa_peep_o2_emit_alu_ri(Op2, Prev, Op1, Ins, Acc, Rem);
                14 -> case (Op1 =:= 1) of
                    true -> case ((al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins))) andalso
                        (al_car(al_cdr(Prev)) =:= al_car(al_cdr(al_cdr(Ins))))) of
                        true ->
                            xa_peep_o2_emit(
                                [14, al_car(al_cdr(Ins)), al_car(al_cdr(al_cdr(Prev))), al_car(al_cdr(al_cdr(al_cdr(Ins))))],
                                al_cdr(Acc),
                                Rem
                            );
                        false -> xa_peep_o2_emit_copy3(Prev, Ins, Acc, Rem)
                    end;
                    false -> case (Op1 =:= 14) of
                        true -> xa_peep_o2_fold_lea(Prev, Ins, 14, Acc, Rem);
                        false -> case ((Op1 =:= 3) orelse (Op1 =:= 142)) of
                            true -> Ds = xa_peep_o2_dead_before_store(Prev, Ins, Acc, Rem),
                            case (Ds =:= nil orelse Ds =:= []) of
                                true -> al_cons(Ins, Acc);
                                false -> Ds
                            end;
                            false -> al_cons(Ins, Acc)
                        end
                    end
                end;
                16 -> case (Op1 =:= 1) of
                    true -> xa_peep_o2_emit_copy3(Prev, Ins, Acc, Rem);
                    false -> case ((Op1 =:= 3) orelse (Op1 =:= 142)) of
                        true -> Ds_1 = xa_peep_o2_dead_before_store(Prev, Ins, Acc, Rem),
                        case (Ds_1 =:= nil orelse Ds_1 =:= []) of
                            true -> al_cons(Ins, Acc);
                            false -> Ds_1
                        end;
                        false -> al_cons(Ins, Acc)
                    end
                end;
                19 -> case (Op1 =:= 18) of
                    true -> xa_peep_o2_fold_pp(al_car(al_cdr(Prev)), al_car(al_cdr(Ins)), al_cdr(Acc), Rem);
                    false -> al_cons(Ins, Acc)
                end;
                31 -> case ((Op1 =:= 31) andalso (al_car(al_cdr(Prev)) =:= al_car(al_cdr(Ins)))) of
                    true ->
                        K = (al_car(al_cdr(al_cdr(Prev))) band al_car(al_cdr(al_cdr(Ins)))),
                        xa_peep_o2_emit([31, al_car(al_cdr(Ins)), K], al_cdr(Acc), Rem);
                    false -> al_cons(Ins, Acc)
                end;
                AlCase_2 when AlCase_2 =:= 34; AlCase_2 =:= 36 -> xa_peep_o2_emit_shift(Op2, Prev, Op1, Ins, Acc, Rem);
                35 -> case (al_car(al_cdr(al_cdr(Ins))) =:= 0) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end;
                AlCase_3 when AlCase_3 =:= 32; AlCase_3 =:= 33 -> case ((al_car(al_cdr(al_cdr(Ins))) =:= 0) andalso
                    al_truthy(xa_peep_eflags_safe_next_p(xa_peep_next_real_ins(Rem)))) of
                    true -> Acc;
                    false -> al_cons(Ins, Acc)
                end;
                _ -> xa_peep_o2_emit_misc(Op2, Prev, Op1, Ins, Acc, Rem)
            end
    end.

%% Drop redundant jumps/conditional branches immediately preceding their target label (even across align16).
xa_peep_o2_emit_lbl(Ins, Acc, Rem) ->
    Lbl = al_nth(1, Ins),
    Prev = al_car(Acc),
    case al_truthy(xa_o2_branch_to_p(Prev, Lbl)) of
        true -> xa_peep_o2_emit(Ins, al_cdr(Acc), Rem);
        false -> case (((al_car(Prev) =:= 51) orelse (al_car(Prev) =:= 191) orelse (al_car(Prev) =:= 267)) andalso
            (not al_null(al_cdr(Acc))) andalso
            al_truthy(xa_o2_branch_to_p(al_car(al_cdr(Acc)), Lbl))) of
            true -> xa_peep_o2_emit(Ins, al_cons(Prev, al_cdr(al_cdr(Acc))), Rem);
            false -> al_cons(Ins, Acc)
        end
    end.

%% Identify single-destination producer ops (mov/lea/mov-rrip) eligible for O2 3-instruction copy retargeting.
xa_peep_o2_copy3_src_p(Op) ->
    ((Op =:= 1) orelse (Op =:= 2) orelse (Op =:= 14) orelse (Op =:= 4) orelse (Op =:= 16)).

%% Retarget a producer instruction directly to the final destination register in O2 copy3 folding.
xa_peep_o2_copy3_rewrite(Prev2, Rc) ->
    Op2a = al_car(Prev2),
    case ((Op2a =:= 2) orelse (Op2a =:= 14)) of
        true -> [Op2a, Rc, al_nth(2, Prev2), al_nth(3, Prev2)];
        false -> [Op2a, Rc, al_nth(2, Prev2)]
    end.

%% Identify register-immediate ALU/shift opcodes eligible for O2 `mov rA,rB; op rA,imm; mov rB,rA; kill rA` folding.
xa_peep_o2_alu_ri_p(Op) ->
    ((Op =:= 11) orelse
        (Op =:= 12) orelse
        (Op =:= 31) orelse
        (Op =:= 32) orelse
        (Op =:= 33) orelse
        (Op =:= 34) orelse
        (Op =:= 35) orelse
        (Op =:= 36)).

%% O2 3/4-instruction window collapsing `prod rB; mov rC, rB; kill rB` into `prod rC`, and collapsing
%% `mov rA, rB; alu-ri rA, imm; mov rB, rA; kill rA` directly into `alu-ri rB, imm` (exact same EFLAGS).
xa_peep_o2_emit_copy3(Prev, Ins, Acc, Rem) ->
    case ((not al_null(al_cdr(Acc))) andalso (al_car(Prev) =:= 1)) of
        true ->
            Prev2 = al_car(al_cdr(Acc)),
            Op2a = al_car(Prev2),
            case (al_truthy(xa_peep_o2_copy3_src_p(Op2a)) andalso
                (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(Prev2))) andalso
                (not (al_car(al_cdr(Prev)) =:= al_car(al_cdr(al_cdr(Prev))))) andalso
                al_truthy(xa_o2_overwrites_reg_p(Ins, al_car(al_cdr(Prev2))))) of
                true -> Rc = al_car(al_cdr(Prev)),
                case ((Op2a =:= 1) andalso (Rc =:= al_car(al_cdr(al_cdr(Prev2))))) of
                    true -> xa_peep_o2_emit(Ins, al_cdr(al_cdr(Acc)), Rem);
                    false -> xa_peep_o2_emit(Ins, al_cons(xa_peep_o2_copy3_rewrite(Prev2, Rc), al_cdr(al_cdr(Acc))), Rem)
                end;
                false -> case (al_truthy(xa_peep_o2_alu_ri_p(Op2a)) andalso
                    (al_car(al_cdr(al_cdr(Prev))) =:= al_car(al_cdr(Prev2))) andalso
                    (not (al_car(al_cdr(Prev)) =:= al_car(al_cdr(al_cdr(Prev))))) andalso
                    (not al_null(al_cdr(al_cdr(Acc)))) andalso
                    al_truthy(xa_o2_overwrites_reg_p(Ins, al_car(al_cdr(Prev2))))) of
                    true -> Prev3 = al_car(al_cdr(al_cdr(Acc))),
                    case ((al_car(Prev3) =:= 1) andalso
                        (al_nth(1, Prev3) =:= al_car(al_cdr(Prev2))) andalso
                        (al_nth(2, Prev3) =:= al_car(al_cdr(Prev)))) of
                        true ->
                            xa_peep_o2_emit(
                                Ins,
                                al_cons([Op2a, al_car(al_cdr(Prev)), al_car(al_cdr(al_cdr(Prev2)))], al_cdr(al_cdr(al_cdr(Acc)))),
                                Rem
                            );
                        false -> al_cons(Ins, Acc)
                    end;
                    false -> al_cons(Ins, Acc)
                end
            end;
        false -> al_cons(Ins, Acc)
    end.

%% O2 peephole rule canceling redundant/inverse mov-rr pairs or delegating to 3-instruction copy folding.
xa_peep_o2_fold_movmov(Prev, Ins, Acc, Rem) ->
    P1 = al_car(al_cdr(Prev)),
    P2 = al_car(al_cdr(al_cdr(Prev))),
    I1 = al_car(al_cdr(Ins)),
    I2 = al_car(al_cdr(al_cdr(Ins))),
    case ((P1 =:= I2) andalso (P2 =:= I1)) of
        true -> Acc;
        false -> case (P1 =:= I1) of
            true -> case (P2 =:= I2) of
                true -> Acc;
                false -> case (not (I2 =:= I1)) of
                    true -> xa_peep_o2_emit(Ins, al_cdr(Acc), Rem);
                    false -> al_cons(Ins, Acc)
                end
            end;
            false -> xa_peep_o2_emit_copy3(Prev, Ins, Acc, Rem)
        end
    end.

%% Fold push src; pop dst into nothing or mov-rr dst, src during O2 peephole.
xa_peep_o2_fold_pp(Src, Dst, Acc, Rem) ->
    case (Src =:= Dst) of
        true -> Acc;
        false -> xa_peep_o2_emit([1, Dst, Src], Acc, Rem)
    end.

%% Combine dead-code elimination, jump threading and folding. Return (insts . t) on change, else nil.
% local
xa_peep_o2_loop(Xs, Acc, Ftbl, Dead, Chg) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case al_truthy(Chg) of
                true -> al_cons(lists:reverse(Acc), true);
                false -> nil
            end;
        false ->
            Orig = al_car(Xs),
            R1 = al_cdr(Xs),
            Op0 = al_car(Orig),
            case al_truthy(Dead) of
                true ->
                    case (Op0 =:= 0) of
                        true -> A1 = xa_peep_o2_emit(Orig, Acc, R1),
                        xa_peep_o2_loop(
                            R1,
                            A1,
                            Ftbl,
                            nil,
                            case Chg of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    (not ((is_list(A1) andalso A1 =/= []) andalso (al_car(A1) =:= Orig) andalso (al_cdr(A1) =:= Acc)))
                            end
                        );
                        false -> case (((Op0 >= 46) andalso (Op0 =< 51)) orelse (Op0 =:= 191) orelse (Op0 =:= 267)) of
                            true -> xa_peep_o2_loop(R1, al_cons(Orig, Acc), Ftbl, true, Chg);
                            false -> xa_peep_o2_loop(R1, Acc, Ftbl, true, true)
                        end
                    end;
                false ->
                    case Op0 of
                        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 2; AlCase_1 =:= 3; AlCase_1 =:= 4; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 16; AlCase_1 =:= 19; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33 -> A1_1 = xa_peep_o2_emit(Orig, Acc, R1),
                        xa_peep_o2_loop(
                            R1,
                            A1_1,
                            Ftbl,
                            nil,
                            case Chg of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    (not ((is_list(A1_1) andalso A1_1 =/= []) andalso
                                (al_car(A1_1) =:= Orig) andalso
                                (al_cdr(A1_1) =:= Acc)))
                            end
                        );
                        1 -> case (al_car(al_cdr(Orig)) =:= al_car(al_cdr(al_cdr(Orig)))) of
                            true -> xa_peep_o2_loop(R1, Acc, Ftbl, nil, true);
                            false ->
                                A1_2 = xa_peep_o2_emit(Orig, Acc, R1),
                                xa_peep_o2_loop(
                                    R1,
                                    A1_2,
                                    Ftbl,
                                    nil,
                                    case Chg of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            (not ((is_list(A1_2) andalso A1_2 =/= []) andalso
                                        (al_car(A1_2) =:= Orig) andalso
                                        (al_cdr(A1_2) =:= Acc)))
                                    end
                                )
                        end;
                        14 -> I0 = case (al_car(al_cdr(al_cdr(al_cdr(Orig)))) =:= 0) of
                            true -> [1, al_car(al_cdr(Orig)), al_car(al_cdr(al_cdr(Orig)))];
                            false -> Orig
                        end,
                        case ((al_car(I0) =:= 1) andalso (al_car(al_cdr(I0)) =:= al_car(al_cdr(al_cdr(I0))))) of
                            true -> xa_peep_o2_loop(R1, Acc, Ftbl, nil, true);
                            false ->
                                A1_3 = xa_peep_o2_emit(I0, Acc, R1),
                                xa_peep_o2_loop(
                                    R1,
                                    A1_3,
                                    Ftbl,
                                    nil,
                                    case Chg of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            (not ((I0 =:= Orig) andalso
                                        (is_list(A1_3) andalso A1_3 =/= []) andalso
                                        (al_car(A1_3) =:= Orig) andalso
                                        (al_cdr(A1_3) =:= Acc)))
                                    end
                                )
                        end;
                        AlCase_2 when AlCase_2 =:= 34; AlCase_2 =:= 36 -> case (al_car(al_cdr(al_cdr(Orig))) =:= 0) of
                            true -> xa_peep_o2_loop(R1, Acc, Ftbl, nil, true);
                            false ->
                                A1_4 = xa_peep_o2_emit(Orig, Acc, R1),
                                xa_peep_o2_loop(
                                    R1,
                                    A1_4,
                                    Ftbl,
                                    nil,
                                    case Chg of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            (not ((is_list(A1_4) andalso A1_4 =/= []) andalso
                                        (al_car(A1_4) =:= Orig) andalso
                                        (al_cdr(A1_4) =:= Acc)))
                                    end
                                )
                        end;
                        35 -> case (al_car(al_cdr(al_cdr(Orig))) =:= 0) of
                            true -> xa_peep_o2_loop(R1, Acc, Ftbl, nil, true);
                            false -> xa_peep_o2_loop(R1, al_cons(Orig, Acc), Ftbl, nil, Chg)
                        end;
                        AlCase_3 when AlCase_3 =:= 7; AlCase_3 =:= 8 -> Ti = case (Ftbl =:= nil orelse Ftbl =:= []) of
                            true -> Orig;
                            false -> xa_o2_thread_inst(Orig, Ftbl)
                        end,
                        Nchg = case Chg of AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6; _ -> (not (Ti =:= Orig)) end,
                        xa_peep_o2_loop(R1, al_cons(Ti, Acc), Ftbl, true, Nchg);
                        AlCase_4 when AlCase_4 =:= 5; AlCase_4 =:= 6 -> Ti_1 = case (Ftbl =:= nil orelse Ftbl =:= []) of
                            true -> Orig;
                            false -> xa_o2_thread_inst(Orig, Ftbl)
                        end,
                        Nchg_1 = case Chg of
                            AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                            _ ->
                                (not (Ti_1 =:= Orig))
                        end,
                        xa_peep_o2_loop(R1, al_cons(Ti_1, Acc), Ftbl, nil, Nchg_1);
                        21 -> xa_peep_o2_loop(R1, al_cons(Orig, Acc), Ftbl, true, Chg);
                        _ -> case Op0 of
                            60 -> xa_peep_o2_loop(R1, al_cons(Orig, Acc), Ftbl, true, Chg);
                            AlCase_5 when AlCase_5 =:= 79; AlCase_5 =:= 80 -> A1_5 = xa_peep_o2_emit(Orig, Acc, R1),
                            xa_peep_o2_loop(
                                R1,
                                A1_5,
                                Ftbl,
                                nil,
                                case Chg of
                                    AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                    _ ->
                                        (not ((is_list(A1_5) andalso A1_5 =/= []) andalso
                                    (al_car(A1_5) =:= Orig) andalso
                                    (al_cdr(A1_5) =:= Acc)))
                                end
                            );
                            94 -> case (al_car(al_cdr(Orig)) =:= al_car(al_cdr(al_cdr(Orig)))) of
                                true -> xa_peep_o2_loop(R1, Acc, Ftbl, nil, true);
                                false ->
                                    A1_6 = xa_peep_o2_emit(Orig, Acc, R1),
                                    xa_peep_o2_loop(
                                        R1,
                                        A1_6,
                                        Ftbl,
                                        nil,
                                        case Chg of
                                            AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                            _ ->
                                                (not ((is_list(A1_6) andalso A1_6 =/= []) andalso
                                            (al_car(A1_6) =:= Orig) andalso
                                            (al_cdr(A1_6) =:= Acc)))
                                        end
                                    )
                            end;
                            _ -> xa_peep_o2_loop(R1, al_cons(Orig, Acc), Ftbl, nil, Chg)
                        end
                    end
            end
    end.

%% Reuse the original forward list if no rewrite changed any instruction or its position.
% local
xa_peep_o2_run(Insts, Ftbl) ->
    Res = xa_peep_o2_loop(Insts, nil, Ftbl, nil, nil),
    case (Res =:= nil orelse Res =:= []) of
        true -> [Insts];
        false -> Res
    end.

%% Runs one `-O2` IR peephole/jump-threading/DCE pass and returns `(insts . changed-p)` so `xa-peephole-o2` skips redundant passes.
xa_peep_o2_pass_chg(Insts) ->
    Ftbl = xa_o2_build_fwd_loop(Insts, nil, 0),
    case (Ftbl =:= 'xa-need-norm') of
        true ->
            N = xa_norm_insts_loop(Insts, nil),
            xa_peep_o2_run(N, xa_o2_build_fwd_loop(N, nil, 0));
        false -> xa_peep_o2_run(Insts, Ftbl)
    end.

%% Build the jump-threading table and execute one full O2 optimization pass over an IR stream.
xa_peep_o2_pass(Insts) ->
    al_car(xa_peep_o2_pass_chg(Insts)).

%% Run two consecutive O2 peephole/threading/DCE passes so secondary simplifications converge (`-g` statement labels
%% are kept out of their way by `xa-dws-peep`).
xa_peephole_o2(Insts) ->
    case al_truthy(xa_dws_ir_marked_p(Insts)) of
        true -> xa_dws_peep(Insts, true);
        false ->
            P1 = xa_peep_o2_pass_chg(Insts),
            case al_truthy(al_cdr(P1)) of
                true -> xa_peep_o2_pass(al_car(P1));
                false -> al_car(P1)
            end
    end.

%% Bitmask with bits 0..k-1 set: the GC slots a running count of k scans.
xa_gcd_lowmask(K) ->
    case (K =< 0) of
        true -> 0;
        false -> al_wrap((al_wrap((1 bsl (K band 63))) - 1))
    end.

%% Count of slots needed to cover a slot mask: one plus the index of its highest set bit (0 when empty).
xa_gcd_hibit(M, I) ->
    case (M =:= 0) of
        true -> I;
        false -> xa_gcd_hibit((M bsr 1), al_wrap((I + 1)))
    end.

%% Memory operand of an IR instruction as (base disp width kind): kind 0 load, 1 validating 8-byte store,
%% 2 other store, 3 read-modify-write, 4 lea, 5 indexed (disp/width unknown); nil when it has none.
xa_gcd_memop(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 2; AlCase_1 =:= 135; AlCase_1 =:= 143; AlCase_1 =:= 245; AlCase_1 =:= 38; AlCase_1 =:= 261 -> [
            al_nth(2, Ins),
            al_nth(3, Ins),
            case Op of
                2 -> 8;
                AlCase_2 when AlCase_2 =:= 135; AlCase_2 =:= 261 -> 4;
                AlCase_3 when AlCase_3 =:= 143; AlCase_3 =:= 245 -> 2;
                _ -> 1
            end,
            0
        ];
        AlCase_4 when AlCase_4 =:= 81; AlCase_4 =:= 95; AlCase_4 =:= 97; AlCase_4 =:= 106; AlCase_4 =:= 111; AlCase_4 =:= 114; AlCase_4 =:= 121; AlCase_4 =:= 126; AlCase_4 =:= 127; AlCase_4 =:= 134; AlCase_4 =:= 171 -> [
            al_nth(2, Ins),
            al_nth(3, Ins),
            case Op of
                AlCase_5 when AlCase_5 =:= 106; AlCase_5 =:= 121; AlCase_5 =:= 127 -> 32;
                AlCase_6 when AlCase_6 =:= 81; AlCase_6 =:= 97; AlCase_6 =:= 134; AlCase_6 =:= 171 -> 16;
                AlCase_7 when AlCase_7 =:= 114; AlCase_7 =:= 126 -> 4;
                _ -> 8
            end,
            0
        ];
        3 -> [al_nth(1, Ins), al_nth(2, Ins), 8, 1];
        142 -> [
            al_nth(1, Ins),
            al_nth(2, Ins),
            8,
            case ((al_nth(3, Ins) =:= 7) orelse ((al_nth(3, Ins) band 7) =:= 0)) of
                true -> 1;
                false -> 2
            end
        ];
        AlCase_8 when AlCase_8 =:= 39; AlCase_8 =:= 136; AlCase_8 =:= 144; AlCase_8 =:= 96; AlCase_8 =:= 98; AlCase_8 =:= 107; AlCase_8 =:= 115; AlCase_8 =:= 122; AlCase_8 =:= 128; AlCase_8 =:= 151 -> [
            al_nth(1, Ins),
            al_nth(2, Ins),
            case Op of
                39 -> 1;
                144 -> 2;
                AlCase_9 when AlCase_9 =:= 136; AlCase_9 =:= 115 -> 4;
                96 -> 8;
                AlCase_10 when AlCase_10 =:= 98; AlCase_10 =:= 151 -> 16;
                _ -> 32
            end,
            2
        ];
        AlCase_11 when AlCase_11 =:= 72; AlCase_11 =:= 73; AlCase_11 =:= 74 -> [al_nth(1, Ins), al_nth(2, Ins), 8, 3];
        14 -> [al_nth(2, Ins), al_nth(3, Ins), 0, 4];
        AlCase_12 when AlCase_12 =:= 40; AlCase_12 =:= 42; AlCase_12 =:= 44; AlCase_12 =:= 187; AlCase_12 =:= 196; AlCase_12 =:= 197; AlCase_12 =:= 210; AlCase_12 =:= 120; AlCase_12 =:= 148; AlCase_12 =:= 246; AlCase_12 =:= 247 -> [al_nth(2, Ins), nil, nil, 5];
        AlCase_13 when AlCase_13 =:= 41; AlCase_13 =:= 43; AlCase_13 =:= 45; AlCase_13 =:= 188; AlCase_13 =:= 190; AlCase_13 =:= 211; AlCase_13 =:= 248 -> [al_nth(1, Ins), nil, nil, 5];
        _ -> nil
    end.

%% Register operand positions (excluding memory bases) of a known IR opcode, or 'unk for an opcode the pass does not model.
xa_gcd_regpos(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 20; AlCase_1 =:= 21; AlCase_1 =:= 46; AlCase_1 =:= 47; AlCase_1 =:= 48; AlCase_1 =:= 49; AlCase_1 =:= 50; AlCase_1 =:= 51; AlCase_1 =:= 191; AlCase_1 =:= 267; AlCase_1 =:= 52; AlCase_1 =:= 53; AlCase_1 =:= 54; AlCase_1 =:= 55; AlCase_1 =:= 68; AlCase_1 =:= 75; AlCase_1 =:= 103; AlCase_1 =:= 104; AlCase_1 =:= 105; AlCase_1 =:= 142; AlCase_1 =:= 150; AlCase_1 =:= 186; AlCase_1 =:= 227; AlCase_1 =:= 228; AlCase_1 =:= 229; AlCase_1 =:= 230; AlCase_1 =:= 231; AlCase_1 =:= 232; AlCase_1 =:= 233; AlCase_1 =:= 234; AlCase_1 =:= 237; AlCase_1 =:= 243; AlCase_1 =:= 244 -> nil;
        AlCase_2 when AlCase_2 =:= 1; AlCase_2 =:= 22; AlCase_2 =:= 23; AlCase_2 =:= 24; AlCase_2 =:= 25; AlCase_2 =:= 26; AlCase_2 =:= 27; AlCase_2 =:= 28; AlCase_2 =:= 29; AlCase_2 =:= 30; AlCase_2 =:= 37; AlCase_2 =:= 56; AlCase_2 =:= 69; AlCase_2 =:= 77; AlCase_2 =:= 78; AlCase_2 =:= 189; AlCase_2 =:= 139; AlCase_2 =:= 163; AlCase_2 =:= 263 -> [1, 2];
        AlCase_3 when AlCase_3 =:= 4; AlCase_3 =:= 10; AlCase_3 =:= 11; AlCase_3 =:= 12; AlCase_3 =:= 13; AlCase_3 =:= 31; AlCase_3 =:= 32; AlCase_3 =:= 33; AlCase_3 =:= 34; AlCase_3 =:= 35; AlCase_3 =:= 36; AlCase_3 =:= 15; AlCase_3 =:= 16; AlCase_3 =:= 18; AlCase_3 =:= 19; AlCase_3 =:= 57; AlCase_3 =:= 58; AlCase_3 =:= 59; AlCase_3 =:= 60; AlCase_3 =:= 61; AlCase_3 =:= 62; AlCase_3 =:= 63; AlCase_3 =:= 64; AlCase_3 =:= 65; AlCase_3 =:= 66; AlCase_3 =:= 238; AlCase_3 =:= 67; AlCase_3 =:= 70; AlCase_3 =:= 80; AlCase_3 =:= 84; AlCase_3 =:= 93; AlCase_3 =:= 132; AlCase_3 =:= 137; AlCase_3 =:= 183; AlCase_3 =:= 138; AlCase_3 =:= 207; AlCase_3 =:= 141; AlCase_3 =:= 177; AlCase_3 =:= 178; AlCase_3 =:= 235; AlCase_3 =:= 236; AlCase_3 =:= 260; AlCase_3 =:= 266; AlCase_3 =:= 271; AlCase_3 =:= 272 -> [1];
        AlCase_4 when AlCase_4 =:= 2; AlCase_4 =:= 14; AlCase_4 =:= 38; AlCase_4 =:= 135; AlCase_4 =:= 143; AlCase_4 =:= 245; AlCase_4 =:= 261 -> [1];
        AlCase_5 when AlCase_5 =:= 3; AlCase_5 =:= 39; AlCase_5 =:= 136; AlCase_5 =:= 144; AlCase_5 =:= 72; AlCase_5 =:= 73; AlCase_5 =:= 74 -> [3];
        AlCase_6 when AlCase_6 =:= 17; AlCase_6 =:= 71; AlCase_6 =:= 79; AlCase_6 =:= 92; AlCase_6 =:= 140; AlCase_6 =:= 259 -> [2];
        AlCase_7 when AlCase_7 =:= 40; AlCase_7 =:= 42; AlCase_7 =:= 44; AlCase_7 =:= 187; AlCase_7 =:= 120; AlCase_7 =:= 148; AlCase_7 =:= 246; AlCase_7 =:= 247 -> [1, 3];
        AlCase_8 when AlCase_8 =:= 196; AlCase_8 =:= 197; AlCase_8 =:= 210 -> [3];
        211 -> [2];
        AlCase_9 when AlCase_9 =:= 41; AlCase_9 =:= 43; AlCase_9 =:= 45; AlCase_9 =:= 188; AlCase_9 =:= 190; AlCase_9 =:= 248 -> [2, 3];
        AlCase_10 when AlCase_10 =:= 76; AlCase_10 =:= 145 -> [2, 3];
        AlCase_11 when AlCase_11 =:= 81; AlCase_11 =:= 82; AlCase_11 =:= 83; AlCase_11 =:= 85; AlCase_11 =:= 86; AlCase_11 =:= 87; AlCase_11 =:= 88; AlCase_11 =:= 89; AlCase_11 =:= 90; AlCase_11 =:= 91; AlCase_11 =:= 94; AlCase_11 =:= 95; AlCase_11 =:= 96; AlCase_11 =:= 97; AlCase_11 =:= 98; AlCase_11 =:= 99; AlCase_11 =:= 100; AlCase_11 =:= 101; AlCase_11 =:= 102; AlCase_11 =:= 106; AlCase_11 =:= 107; AlCase_11 =:= 108; AlCase_11 =:= 109; AlCase_11 =:= 110; AlCase_11 =:= 111; AlCase_11 =:= 112; AlCase_11 =:= 113; AlCase_11 =:= 114; AlCase_11 =:= 115; AlCase_11 =:= 116; AlCase_11 =:= 117; AlCase_11 =:= 118; AlCase_11 =:= 119; AlCase_11 =:= 121; AlCase_11 =:= 122; AlCase_11 =:= 123; AlCase_11 =:= 124; AlCase_11 =:= 125; AlCase_11 =:= 126; AlCase_11 =:= 127; AlCase_11 =:= 128; AlCase_11 =:= 129; AlCase_11 =:= 130; AlCase_11 =:= 131; AlCase_11 =:= 133; AlCase_11 =:= 134; AlCase_11 =:= 151; AlCase_11 =:= 152; AlCase_11 =:= 153; AlCase_11 =:= 154; AlCase_11 =:= 155; AlCase_11 =:= 156; AlCase_11 =:= 157; AlCase_11 =:= 158; AlCase_11 =:= 159; AlCase_11 =:= 160; AlCase_11 =:= 161; AlCase_11 =:= 162; AlCase_11 =:= 164; AlCase_11 =:= 165; AlCase_11 =:= 166; AlCase_11 =:= 167; AlCase_11 =:= 168; AlCase_11 =:= 169; AlCase_11 =:= 170; AlCase_11 =:= 171; AlCase_11 =:= 172; AlCase_11 =:= 173; AlCase_11 =:= 174; AlCase_11 =:= 175; AlCase_11 =:= 176; AlCase_11 =:= 179; AlCase_11 =:= 180; AlCase_11 =:= 181; AlCase_11 =:= 184; AlCase_11 =:= 185; AlCase_11 =:= 192; AlCase_11 =:= 193; AlCase_11 =:= 194; AlCase_11 =:= 195; AlCase_11 =:= 198; AlCase_11 =:= 199; AlCase_11 =:= 200; AlCase_11 =:= 201; AlCase_11 =:= 202; AlCase_11 =:= 203; AlCase_11 =:= 204; AlCase_11 =:= 205; AlCase_11 =:= 206; AlCase_11 =:= 208; AlCase_11 =:= 209; AlCase_11 =:= 212; AlCase_11 =:= 213; AlCase_11 =:= 214; AlCase_11 =:= 215; AlCase_11 =:= 216; AlCase_11 =:= 217; AlCase_11 =:= 218; AlCase_11 =:= 219; AlCase_11 =:= 220; AlCase_11 =:= 221; AlCase_11 =:= 222; AlCase_11 =:= 223; AlCase_11 =:= 224; AlCase_11 =:= 225; AlCase_11 =:= 226; AlCase_11 =:= 239; AlCase_11 =:= 240; AlCase_11 =:= 241; AlCase_11 =:= 242; AlCase_11 =:= 249; AlCase_11 =:= 250; AlCase_11 =:= 251; AlCase_11 =:= 252; AlCase_11 =:= 253; AlCase_11 =:= 254; AlCase_11 =:= 255; AlCase_11 =:= 256; AlCase_11 =:= 257; AlCase_11 =:= 258; AlCase_11 =:= 262; AlCase_11 =:= 264; AlCase_11 =:= 265; AlCase_11 =:= 268; AlCase_11 =:= 269; AlCase_11 =:= 270 -> nil;
        _ -> unk
    end.

%% True when register r occupies one of the given operand positions of ins.
xa_gcd_reg_at_p(Ins, Poss, R) ->
    case (Poss =:= nil orelse Poss =:= []) of
        true -> nil;
        false -> case (al_nth(al_car(Poss), Ins) =:= R) of
            true -> true;
            false -> xa_gcd_reg_at_p(Ins, al_cdr(Poss), R)
        end
    end.

%% Slot mask of the rbp-relative byte range [lo, lo+w) inside the GC area of an n-slot frame, or -1 when the range
%% touches the count header or straddles the GC area boundary (0 when it lies wholly outside the area).
xa_gcd_range_mask(Lo, W, N) ->
    Hi = al_wrap((Lo + al_wrap((case (W < 1) of
    true -> 1;
    false -> W
end - 1)))),
    Gclo = al_wrap((-8 - al_wrap((8 * N)))),
    case (Lo >= 0) of
        true -> 0;
        false -> case (Hi < Gclo) of
            true -> 0;
            false -> case (Hi >= -8) of
                true -> -1;
                false -> case (Lo < Gclo) of
                    true -> -1;
                    false -> Ihi = (al_wrap((-9 - Lo)) bsr 3),
                    Ilo = (al_wrap((-9 - Hi)) bsr 3),
                    (xa_gcd_lowmask(al_wrap((Ihi + 1))) band (xa_gcd_lowmask(Ilo) bxor -1))
                end
            end
        end
    end.

%% True when ins may sit between a slot-address lea and the call that consumes it: a simple move/lea/store that
%% neither reads nor overwrites any pending staged-pointer register.
xa_gcd_window_ok_p(Ins, Regs) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 4; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 70 -> (not al_truthy(xa_sys_memq(al_nth(1, Ins), Regs)));
        1 -> ((not al_truthy(xa_sys_memq(al_nth(1, Ins), Regs))) andalso
            (not al_truthy(xa_sys_memq(al_nth(2, Ins), Regs))));
        AlCase_2 when AlCase_2 =:= 2; AlCase_2 =:= 14 -> ((not al_truthy(xa_sys_memq(al_nth(1, Ins), Regs))) andalso
            (not al_truthy(xa_sys_memq(al_nth(2, Ins), Regs))));
        3 -> ((not al_truthy(xa_sys_memq(al_nth(1, Ins), Regs))) andalso
            (not al_truthy(xa_sys_memq(al_nth(3, Ins), Regs))));
        142 -> (not al_truthy(xa_sys_memq(al_nth(1, Ins), Regs)));
        _ -> nil
    end.

%% Caller-saved registers that may carry a staged-argument slot pointer into the call that consumes it.
xa_gcd_scratch_reg_p(R) ->
    xa_sys_memq(R, [0, 1, 2, 6, 7, 8, 9, 10, 11]).

%% Jump tables emitted to the data section, as label -> list of target labels (data entries in forward order).
xa_gcd_jtables(Ds, Cur, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Acc;
        false -> case (al_car(al_car(Ds)) =:= 0) of
            true -> xa_gcd_jtables(al_cdr(Ds), al_nth(1, al_car(Ds)), Acc);
            false -> case ((al_car(al_car(Ds)) =:= 47) andalso (not (Cur =:= nil orelse Cur =:= []))) of
                true -> xa_gcd_jtables(
                    al_cdr(Ds),
                    Cur,
                    al_put(Acc, Cur, al_cons(al_nth(1, al_car(Ds)), case maps:is_key(Cur, Acc) of
                        true -> maps:get(Cur, Acc, nil);
                        false -> nil
                    end))
                );
                false -> xa_gcd_jtables(al_cdr(Ds), nil, Acc)
            end
        end
    end.

%% Data entries a function added to the module data accumulator: the prefix of CUR before OLD, in forward order.
xa_gcd_new_data(Cur, Old, Acc) ->
    case ((Cur =:= nil orelse Cur =:= []) orelse (Cur =:= Old)) of
        true -> Acc;
        false -> xa_gcd_new_data(al_cdr(Cur), Old, al_cons(al_car(Cur), Acc))
    end.

%% Label pre-pass over the instruction chunks: (ids leas jmpr-p count), IDS numbering the function's labels 0, 1,
%% ... in order (map label -> id), LEAS the labels materialized by lea-rip, JMPR-P whether it has an indirect jump,
%% COUNT the number of label definitions (more than the size of IDS only if a label is defined twice).
xa_gcd_label_ids(Xs, Chunks, K, Ids, Leas, Jr) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> case (Chunks =:= nil orelse Chunks =:= []) of
            true -> [Ids, Leas, Jr, K];
            false -> xa_gcd_label_ids(al_car(Chunks), al_cdr(Chunks), K, Ids, Leas, Jr)
        end;
        false -> case (al_car(al_car(Xs)) =:= 0) of
            true -> xa_gcd_label_ids(
                al_cdr(Xs),
                Chunks,
                al_wrap((K + 1)),
                al_put(Ids, al_car(al_cdr(al_car(Xs))), K),
                Leas,
                Jr
            );
            false -> case (al_car(al_car(Xs)) =:= 15) of
                true -> xa_gcd_label_ids(al_cdr(Xs), Chunks, K, Ids, al_cons(al_car(al_cdr(al_cdr(al_car(Xs)))), Leas), Jr);
                false -> case (al_car(al_car(Xs)) =:= 60) of
                    true -> xa_gcd_label_ids(al_cdr(Xs), Chunks, K, Ids, Leas, true);
                    false -> xa_gcd_label_ids(al_cdr(Xs), Chunks, K, Ids, Leas, Jr)
                end
            end
        end
    end.

%% Ids of the labels of a list that the function defines (address-taken code labels = possible landing pads).
xa_gcd_local_ids(Ls, Ids, Acc) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> Acc;
        false -> case (maps:is_key(al_car(Ls), Ids) andalso
            (not al_truthy(xa_sys_memq(maps:get(al_car(Ls), Ids, nil), Acc)))) of
            true -> xa_gcd_local_ids(al_cdr(Ls), Ids, al_cons(maps:get(al_car(Ls), Ids, nil), Acc));
            false -> xa_gcd_local_ids(al_cdr(Ls), Ids, Acc)
        end
    end.

%% True when ins may disturb a jump-table dispatch register rb between its table load and the jmp-r: control flow,
%% an opcode the pass does not model, or any use of rb as a register operand or memory base.
xa_gcd_jt_touch_p(Ins, Rb) ->
    Op = al_car(Ins),
    Rp = xa_gcd_regpos(Op),
    Mo = xa_gcd_memop(Ins),
    case xa_sys_memq(Op, [0, 5, 6, 7, 8, 9, 21, 46, 47, 48, 49, 59, 60]) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Rp =:= unk) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_gcd_reg_at_p(Ins, Rp, Rb) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            ((not (Mo =:= nil orelse Mo =:= [])) andalso (al_car(Mo) =:= Rb))
                    end
            end
    end.

%% True when the instructions after a table load, up to K of them, reach the jmp-r JINS itself without disturbing rb.
xa_gcd_jt_gap_ok_p(Xs, Jins, Rb, K) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= Jins) of
            true -> true;
            false -> case ((K =< 0) orelse al_truthy(xa_gcd_jt_touch_p(al_car(Xs), Rb))) of
                true -> nil;
                false -> xa_gcd_jt_gap_ok_p(al_cdr(Xs), Jins, Rb, al_wrap((K - 1)))
            end
        end
    end.

%% True when TAIL (the instruction list from a lea-rip of a jump table) is exactly a dispatch through it ending at the
%% jmp-r JINS: lea-rip rA, table; mov rB, [rA + idx*8]; up to two instructions that leave rB alone; jmp-r rB.
xa_gcd_jt_match_p(Tail, Jins) ->
    Lea = al_car(Tail),
    Ld = case al_pairp(al_cdr(Tail)) of
        true -> al_car(al_cdr(Tail));
        false -> nil
    end,
    case (is_list(Ld) andalso Ld =/= []) of
        true ->
            case (al_car(Lea) =:= 15) of
                true ->
                    case (al_car(Ld) =:= 44) of
                        true ->
                            case (al_nth(2, Ld) =:= al_nth(1, Lea)) of
                                true ->
                                    case (al_nth(1, Ld) =:= al_nth(1, Jins)) of
                                        true ->
                                            xa_gcd_jt_gap_ok_p(al_cdr(al_cdr(Tail)), Jins, al_nth(1, Jins), 2);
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

%% Ids of a jump table's targets, or 'all when a target is not a label of this function.
xa_gcd_table_ids(Ls, Ids, Acc) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> Acc;
        false -> case maps:is_key(al_car(Ls), Ids) of
            true -> xa_gcd_table_ids(al_cdr(Ls), Ids, al_cons(maps:get(al_car(Ls), Ids, nil), Acc));
            false -> all
        end
    end.

%% Flush the pending GC slot effects as an event.
xa_gcd_flush(Gen, Kill, Evs) ->
    case ((Gen =:= 0) andalso (Kill =:= 0)) of
        true -> Evs;
        false -> al_cons(al_vec([0, Gen, Kill]), Evs)
    end.

%% Effect of an rbp-based memory operand (base disp width kind) or 'bail: (gen kill st).
xa_gcd_fwd_rbp(Ins, I, Mo, Gen, Kill, St) ->
    M = xa_gcd_range_mask(al_nth(1, Mo), al_nth(2, Mo), al_at(St, 2)),
    Knd = al_nth(3, Mo),
    Pregs = al_at(St, 5),
    case al_truthy(al_at(St, 4)) of
        true -> bail;
        false -> case (Knd =:= 5) of
            true -> bail;
            false -> case (M < 0) of
                true -> bail;
                false -> case (M =:= 0) of
                    true -> [Gen, Kill, St];
                    false -> case ((not (Pregs =:= nil orelse Pregs =:= [])) andalso (not (Knd =:= 4))) of
                        true -> bail;
                        false -> case (Knd =:= 0) of
                            true -> [(Gen bor (M band (Kill bxor -1))), Kill, St];
                            false -> case ((Knd =:= 1) andalso ((al_nth(1, Mo) band 7) =:= 0) andalso (M =:= (M band al_wrap((0 - M))))) of
                                true -> [Gen, (Kill bor M), St];
                                false -> case ((Knd =:= 4) andalso
                                    al_truthy(xa_gcd_scratch_reg_p(al_nth(1, Ins))) andalso
                                    (not al_truthy(xa_sys_memq(al_nth(1, Ins), Pregs)))) of
                                    true -> [
                                        Gen,
                                        Kill,
                                        al_put(al_put(case (Pregs =:= nil orelse Pregs =:= []) of
                                            true -> al_put(St, 11, I);
                                            false -> St
                                        end, 5, al_cons(al_nth(1, Ins), Pregs)), 6, (al_at(St, 6) bor xa_gcd_lowmask(xa_gcd_hibit(M, 0))))
                                    ];
                                    false -> bail
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Effect of any other instruction (register operands, memory operands, lea-rip) or 'bail: (gen kill st).
xa_gcd_fwd_mem(Ins, I, Gen, Kill, St) ->
    Rp = xa_gcd_regpos(al_car(Ins)),
    Pregs = al_at(St, 5),
    case (Rp =:= unk) of
        true -> bail;
        false -> case al_truthy(xa_gcd_reg_at_p(Ins, Rp, 5)) of
            true -> bail;
            false -> case ((not (Pregs =:= nil orelse Pregs =:= [])) andalso
                (not al_truthy(xa_gcd_window_ok_p(Ins, Pregs)))) of
                true -> bail;
                false -> case (al_car(Ins) =:= 15) of
                    true -> [Gen, Kill, al_put(St, 7, al_nth(2, Ins))];
                    false -> Mo = xa_gcd_memop(Ins),
                    case (Mo =:= nil orelse Mo =:= []) of
                        true -> [Gen, Kill, St];
                        false -> case (al_car(Mo) =:= 4) of
                            true -> case ((al_nth(3, Mo) =:= 4) andalso al_truthy(al_at(St, 4))) of
                                true -> [Gen, Kill, St];
                                false -> bail
                            end;
                            false -> case (al_car(Mo) =:= 5) of
                                true -> xa_gcd_fwd_rbp(Ins, I, Mo, Gen, Kill, St);
                                false -> [Gen, Kill, St]
                            end
                        end
                    end
                end
            end
        end
    end.

%% Generic forward step through xa-gcd-fwd-mem.
xa_gcd_fwd_gen(Xs, I, Gen, Kill, Evs, St) ->
    R = xa_gcd_fwd_mem(al_car(Xs), I, Gen, Kill, St),
    case (R =:= bail) of
        true -> bail;
        false -> case (al_car(al_car(Xs)) =:= 15) of
            true -> xa_gcd_fwd(
                al_cdr(Xs),
                al_wrap((I + 1)),
                al_nth(0, R),
                al_nth(1, R),
                Evs,
                al_put(al_nth(2, R), 8, Xs)
            );
            false -> xa_gcd_fwd(al_cdr(Xs), al_wrap((I + 1)), al_nth(0, R), al_nth(1, R), Evs, al_nth(2, R))
        end
    end.

%% Close a block at an exit: flush, emit the exit event and leave frame-dead mode (no staged pointer may be pending).
xa_gcd_fwd_exit(Xs, I, Gen, Kill, Evs, St) ->
    case (not al_null(al_at(St, 5))) of
        true -> bail;
        false ->
            xa_gcd_fwd(
                al_cdr(Xs),
                al_wrap((I + 1)),
                0,
                0,
                al_cons(al_vec([4]), xa_gcd_flush(Gen, Kill, Evs)),
                case al_truthy(al_at(St, 4)) of
                    true -> al_put(St, 4, nil);
                    false -> St
                end
            )
    end.

%% Forward validation pass over the instruction chunks: checks every rbp use, records GC slot effects, labels,
%% branches, calls and exits as reversed events. Returns (events . instruction-count) or 'bail. Code after the
%% epilogue's mov rsp, rbp may only pop rbp, use non-rbp operands and leave the function.
xa_gcd_fwd(Xs, I, Gen, Kill, Evs, St) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            More = al_at(St, 9),
            case (not (More =:= nil orelse More =:= [])) of
                true -> xa_gcd_fwd(al_car(More), I, Gen, Kill, Evs, al_put(St, 9, al_cdr(More)));
                false -> case ((not al_null(al_at(St, 5))) orelse al_truthy(al_at(St, 4))) of
                    true -> bail;
                    false -> al_cons(xa_gcd_flush(Gen, Kill, Evs), I)
                end
            end;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case Op of
                AlCase_1 when AlCase_1 =:= 10; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 13; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 4; AlCase_1 =:= 61; AlCase_1 =:= 62; AlCase_1 =:= 63; AlCase_1 =:= 64; AlCase_1 =:= 65; AlCase_1 =:= 66; AlCase_1 =:= 238; AlCase_1 =:= 57; AlCase_1 =:= 58; AlCase_1 =:= 67; AlCase_1 =:= 18; AlCase_1 =:= 20; AlCase_1 =:= 70; AlCase_1 =:= 137; AlCase_1 =:= 183; AlCase_1 =:= 138; AlCase_1 =:= 207; AlCase_1 =:= 266 -> case ((al_car(al_cdr(Ins)) =:= 5) orelse (not al_null(al_at(St, 5)))) of
                    true -> xa_gcd_fwd_gen(Xs, I, Gen, Kill, Evs, St);
                    false -> xa_gcd_fwd(al_cdr(Xs), al_wrap((I + 1)), Gen, Kill, Evs, St)
                end;
                AlCase_2 when AlCase_2 =:= 22; AlCase_2 =:= 23; AlCase_2 =:= 24; AlCase_2 =:= 25; AlCase_2 =:= 26; AlCase_2 =:= 27; AlCase_2 =:= 28; AlCase_2 =:= 29; AlCase_2 =:= 30; AlCase_2 =:= 37; AlCase_2 =:= 56; AlCase_2 =:= 69; AlCase_2 =:= 77; AlCase_2 =:= 78; AlCase_2 =:= 189; AlCase_2 =:= 139; AlCase_2 =:= 163; AlCase_2 =:= 263 -> case ((al_car(al_cdr(Ins)) =:= 5) orelse
                    (al_car(al_cdr(al_cdr(Ins))) =:= 5) orelse
                    (not al_null(al_at(St, 5)))) of
                    true -> xa_gcd_fwd_gen(Xs, I, Gen, Kill, Evs, St);
                    false -> xa_gcd_fwd(al_cdr(Xs), al_wrap((I + 1)), Gen, Kill, Evs, St)
                end;
                2 -> B = al_car(al_cdr(al_cdr(Ins))),
                case ((B =:= 5) andalso
                    al_null(al_at(St, 5)) andalso
                    (not al_truthy(al_at(St, 4))) andalso
                    (not (al_car(al_cdr(Ins)) =:= 5))) of
                    true -> M = xa_gcd_range_mask(al_nth(3, Ins), 8, al_at(St, 2)),
                    case (M =:= 0) of
                        true -> xa_gcd_fwd(al_cdr(Xs), al_wrap((I + 1)), Gen, Kill, Evs, St);
                        false -> case (M > 0) of
                            true -> xa_gcd_fwd(al_cdr(Xs), al_wrap((I + 1)), (Gen bor (M band (Kill bxor -1))), Kill, Evs, St);
                            false -> bail
                        end
                    end;
                    false -> case ((B =:= 5) orelse
                        (B =:= 4) orelse
                        (al_car(al_cdr(Ins)) =:= 5) orelse
                        (not al_null(al_at(St, 5)))) of
                        true -> xa_gcd_fwd_gen(Xs, I, Gen, Kill, Evs, St);
                        false -> xa_gcd_fwd(al_cdr(Xs), al_wrap((I + 1)), Gen, Kill, Evs, St)
                    end
                end;
                3 -> B_1 = al_car(al_cdr(Ins)),
                case ((B_1 =:= 5) andalso
                    al_null(al_at(St, 5)) andalso
                    (not al_truthy(al_at(St, 4))) andalso
                    (not (al_nth(3, Ins) =:= 5))) of
                    true -> M_1 = xa_gcd_range_mask(al_nth(2, Ins), 8, al_at(St, 2)),
                    case (M_1 =:= 0) of
                        true -> xa_gcd_fwd(al_cdr(Xs), al_wrap((I + 1)), Gen, Kill, Evs, St);
                        false -> case ((M_1 > 0) andalso ((al_nth(2, Ins) band 7) =:= 0)) of
                            true -> xa_gcd_fwd(al_cdr(Xs), al_wrap((I + 1)), Gen, (Kill bor M_1), Evs, St);
                            false -> bail
                        end
                    end;
                    false -> case ((B_1 =:= 5) orelse
                        (B_1 =:= 4) orelse
                        (al_nth(3, Ins) =:= 5) orelse
                        (not al_null(al_at(St, 5)))) of
                        true -> xa_gcd_fwd_gen(Xs, I, Gen, Kill, Evs, St);
                        false -> xa_gcd_fwd(al_cdr(Xs), al_wrap((I + 1)), Gen, Kill, Evs, St)
                    end
                end;
                0 -> case (al_truthy(al_at(St, 4)) orelse (not al_null(al_at(St, 5)))) of
                    true -> bail;
                    false ->
                        xa_gcd_fwd(
                            al_cdr(Xs),
                            al_wrap((I + 1)),
                            0,
                            0,
                            al_cons(al_vec([1, maps:get(al_car(al_cdr(Ins)), al_at(St, 0), nil), I]), xa_gcd_flush(Gen, Kill, Evs)),
                            St
                        )
                end;
                AlCase_3 when AlCase_3 =:= 5; AlCase_3 =:= 6 -> Id = maps:get(al_nth(2, Ins), al_at(St, 0), nil),
                case (al_truthy(al_at(St, 4)) orelse (not al_null(al_at(St, 5)))) of
                    true -> bail;
                    false -> case (not (Id =:= nil orelse Id =:= [])) of
                        true -> xa_gcd_fwd(
                            al_cdr(Xs),
                            al_wrap((I + 1)),
                            0,
                            0,
                            al_cons(al_vec([2, Id, I]), xa_gcd_flush(Gen, Kill, Evs)),
                            St
                        );
                        false -> case al_truthy(al_at(St, 1)) of
                            true -> xa_gcd_fwd(
                                al_cdr(Xs),
                                al_wrap((I + 1)),
                                0,
                                0,
                                al_cons(al_vec([7, I, 0]), xa_gcd_flush(Gen, Kill, Evs)),
                                St
                            );
                            false -> xa_gcd_fwd(
                                al_cdr(Xs),
                                al_wrap((I + 1)),
                                0,
                                0,
                                al_cons(al_vec([8]), xa_gcd_flush(Gen, Kill, Evs)),
                                St
                            )
                        end
                    end
                end;
                AlCase_4 when AlCase_4 =:= 7; AlCase_4 =:= 8 -> Id_1 = maps:get(al_car(al_cdr(Ins)), al_at(St, 0), nil),
                case (not al_null(al_at(St, 5))) of
                    true -> bail;
                    false -> case (not (Id_1 =:= nil orelse Id_1 =:= [])) of
                        true -> case al_truthy(al_at(St, 4)) of
                            true -> bail;
                            false ->
                                xa_gcd_fwd(
                                    al_cdr(Xs),
                                    al_wrap((I + 1)),
                                    0,
                                    0,
                                    al_cons(al_vec([3, Id_1, I]), xa_gcd_flush(Gen, Kill, Evs)),
                                    St
                                )
                        end;
                        false -> case (al_truthy(al_at(St, 1)) andalso (not al_truthy(al_at(St, 4)))) of
                            true -> xa_gcd_fwd(
                                al_cdr(Xs),
                                al_wrap((I + 1)),
                                0,
                                0,
                                [al_vec([4]) | al_cons(al_vec([7, I, 1]), xa_gcd_flush(Gen, Kill, Evs))],
                                St
                            );
                            false -> xa_gcd_fwd_exit(Xs, I, Gen, Kill, Evs, St)
                        end
                    end
                end;
                60 -> case ((not al_null(al_at(St, 5))) orelse (al_car(al_cdr(Ins)) =:= 5)) of
                    true -> bail;
                    false -> case al_truthy(al_at(St, 4)) of
                        true -> xa_gcd_fwd_exit(Xs, I, Gen, Kill, Evs, St);
                        false -> Tl = al_at(St, 7),
                        Jt = al_at(St, 10),
                        Tids = case ((not (Tl =:= nil orelse Tl =:= [])) andalso
                            al_pairp(al_at(St, 8)) andalso
                            maps:is_key(Tl, Jt) andalso
                            al_truthy(xa_gcd_jt_match_p(al_at(St, 8), Ins))) of
                            true -> xa_gcd_table_ids(maps:get(Tl, Jt, nil), al_at(St, 0), nil);
                            false -> all
                        end,
                        xa_gcd_fwd(
                            al_cdr(Xs),
                            al_wrap((I + 1)),
                            0,
                            0,
                            al_cons(al_vec([5, Tids, I]), xa_gcd_flush(Gen, Kill, Evs)),
                            St
                        )
                    end
                end;
                AlCase_5 when AlCase_5 =:= 9; AlCase_5 =:= 59 -> case al_truthy(al_at(St, 4)) of
                    true -> bail;
                    false -> case ((Op =:= 59) andalso (al_car(al_cdr(Ins)) =:= 5)) of
                        true -> bail;
                        false -> Sp = case ((Op =:= 9) andalso maps:is_key(al_car(al_cdr(Ins)), al_at(St, 3))) of
                            true -> 2;
                            false -> 1
                        end,
                        xa_gcd_fwd(
                            al_cdr(Xs),
                            al_wrap((I + 1)),
                            0,
                            0,
                            al_cons(al_vec([
                                6,
                                I,
                                al_at(St, 6),
                                Sp,
                                case al_null(al_at(St, 5)) of
                                    true -> I;
                                    false -> al_at(St, 11)
                                end
                            ]), xa_gcd_flush(Gen, Kill, Evs)),
                            case al_null(al_at(St, 5)) of
                                true -> St;
                                false -> al_put(al_put(St, 5, nil), 6, 0)
                            end
                        )
                    end
                end;
                21 -> case al_truthy(al_at(St, 4)) of
                    true -> xa_gcd_fwd_exit(Xs, I, Gen, Kill, Evs, St);
                    false -> bail
                end;
                AlCase_6 when AlCase_6 =:= 46; AlCase_6 =:= 47; AlCase_6 =:= 48; AlCase_6 =:= 49 -> case al_truthy(al_at(St, 4)) of
                    true -> bail;
                    false -> xa_gcd_fwd_exit(Xs, I, Gen, Kill, Evs, St)
                end;
                1 -> case ((al_car(al_cdr(Ins)) =:= 4) andalso (al_car(al_cdr(al_cdr(Ins))) =:= 5)) of
                    true -> case (al_truthy(al_at(St, 4)) orelse (not al_null(al_at(St, 5)))) of
                        true -> bail;
                        false ->
                            xa_gcd_fwd(
                                al_cdr(Xs),
                                al_wrap((I + 1)),
                                0,
                                0,
                                al_cons(al_vec([4]), xa_gcd_flush(Gen, Kill, Evs)),
                                al_put(St, 4, true)
                            )
                    end;
                    false -> case ((al_car(al_cdr(Ins)) =:= 5) orelse
                        (al_car(al_cdr(al_cdr(Ins))) =:= 5) orelse
                        (not al_null(al_at(St, 5)))) of
                        true -> xa_gcd_fwd_gen(Xs, I, Gen, Kill, Evs, St);
                        false -> xa_gcd_fwd(al_cdr(Xs), al_wrap((I + 1)), Gen, Kill, Evs, St)
                    end
                end;
                19 -> case (al_car(al_cdr(Ins)) =:= 5) of
                    true ->
                        case al_truthy(al_at(St, 4)) of
                            true -> xa_gcd_fwd(al_cdr(Xs), al_wrap((I + 1)), Gen, Kill, Evs, St);
                            false -> bail
                        end;
                    false -> xa_gcd_fwd_gen(Xs, I, Gen, Kill, Evs, St)
                end;
                _ -> xa_gcd_fwd_gen(Xs, I, Gen, Kill, Evs, St)
            end
    end.

%% Live-in of label id t while walking backward: this pass's value when the label was already visited and is
%% near (CUR lists the visited labels k, k+1, ... in order), else -1 - (the previous pass's value), flagging staleness.
xa_gcd_lv(T1, K, Cur, Old) ->
    D = al_wrap((T1 - K)),
    case ((D >= 0) andalso (D < 48)) of
        true -> al_nth(D, Cur);
        false -> al_wrap((-1 - al_at(Old, T1)))
    end.

%% Union of the live-ins of a list of label ids as (mask . stale-p).
xa_gcd_lv_union(Ts, K, Cur, Old, Acc, Stale) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(Acc, Stale);
        false ->
            V = xa_gcd_lv(al_car(Ts), K, Cur, Old),
            case (V < 0) of
                true -> xa_gcd_lv_union(al_cdr(Ts), K, Cur, Old, (Acc bor al_wrap((-1 - V))), true);
                false -> xa_gcd_lv_union(al_cdr(Ts), K, Cur, Old, (Acc bor V), Stale)
            end
    end.

%% List of label ids 0..n-1.
xa_gcd_iota(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_gcd_iota(al_wrap((N - 1)), al_cons(al_wrap((N - 1)), Acc))
    end.

%% Backward state vector: 0 old (previous pass values), 1 handler ids, 2 n labels, 3 changed-p, 4 stale-p.
%% One backward liveness pass over the reversed events. LIVE is the GC slot set live at the current point, K the id
%% of the nearest following label (its block region), CUR this pass's label values. Records every GC safepoint as
%% (vec idx live-after region ins) in program order, INS the index its count store goes before. Returns (vec cur entry-live records changed-p stale-p).
xa_gcd_bwd(Evs, Live, K, Cur, Recs, Bs) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> al_vec([Cur, Live, Recs, al_at(Bs, 3), al_at(Bs, 4)]);
        false ->
            E = al_car(Evs),
            Tag = al_at(E, 0),
            case Tag of
                0 -> xa_gcd_bwd(al_cdr(Evs), (al_at(E, 1) bor (Live band (al_at(E, 2) bxor -1))), K, Cur, Recs, Bs);
                1 -> Id = al_at(E, 1),
                xa_gcd_bwd(
                    al_cdr(Evs),
                    Live,
                    Id,
                    al_cons(Live, Cur),
                    Recs,
                    case (al_truthy(al_at(Bs, 3)) orelse (Live =:= al_at(al_at(Bs, 0), Id))) of
                        true -> Bs;
                        false -> al_put(Bs, 3, true)
                    end
                );
                AlCase_1 when AlCase_1 =:= 2; AlCase_1 =:= 3 -> V = xa_gcd_lv(al_at(E, 1), K, Cur, al_at(Bs, 0)),
                xa_gcd_bwd(
                    al_cdr(Evs),
                    (case (Tag =:= 2) of
                        true -> Live;
                        false -> 0
                    end bor case (V < 0) of
                        true -> al_wrap((-1 - V));
                        false -> V
                    end),
                    K,
                    Cur,
                    Recs,
                    case ((V < 0) andalso (not al_truthy(al_at(Bs, 4)))) of
                        true -> al_put(Bs, 4, true);
                        false -> Bs
                    end
                );
                4 -> xa_gcd_bwd(al_cdr(Evs), 0, K, Cur, Recs, Bs);
                5 -> U = xa_gcd_lv_union(
                    case (al_at(E, 1) =:= all) of
                        true -> xa_gcd_iota(al_at(Bs, 2), nil);
                        false -> al_at(E, 1)
                    end,
                    K,
                    Cur,
                    al_at(Bs, 0),
                    0,
                    nil
                ),
                xa_gcd_bwd(
                    al_cdr(Evs),
                    al_car(U),
                    K,
                    Cur,
                    Recs,
                    case (al_truthy(al_cdr(U)) andalso (not al_truthy(al_at(Bs, 4)))) of
                        true -> al_put(Bs, 4, true);
                        false -> Bs
                    end
                );
                6 -> Hu = case al_null(al_at(Bs, 1)) of
                    true -> [0];
                    false -> xa_gcd_lv_union(al_at(Bs, 1), K, Cur, al_at(Bs, 0), 0, nil)
                end,
                La = ((Live bor al_at(E, 2)) bor al_car(Hu)),
                Bs1 = case (al_truthy(al_cdr(Hu)) andalso (not al_truthy(al_at(Bs, 4)))) of
                    true -> al_put(Bs, 4, true);
                    false -> Bs
                end,
                xa_gcd_bwd(
                    al_cdr(Evs),
                    La,
                    K,
                    Cur,
                    case (al_at(E, 3) =:= 1) of
                        true -> al_cons(al_vec([al_at(E, 1), La, K, al_at(E, 4)]), Recs);
                        false -> Recs
                    end,
                    Bs1
                );
                7 -> Hu_1 = xa_gcd_lv_union(al_at(Bs, 1), K, Cur, al_at(Bs, 0), 0, nil),
                La_1 = (case (al_at(E, 2) =:= 0) of
    true -> Live;
    false -> 0
end bor al_car(Hu_1)),
                Bs1_1 = case (al_truthy(al_cdr(Hu_1)) andalso (not al_truthy(al_at(Bs, 4)))) of
                    true -> al_put(Bs, 4, true);
                    false -> Bs
                end,
                xa_gcd_bwd(
                    al_cdr(Evs),
                    La_1,
                    K,
                    Cur,
                    al_cons(al_vec([al_at(E, 1), La_1, K, al_at(E, 1)]), Recs),
                    Bs1_1
                );
                _ -> xa_gcd_bwd(al_cdr(Evs), Live, K, Cur, Recs, Bs)
            end
    end.

%% Iterate backward passes to a fixed point; returns (entry-live . records) or nil after 40 passes.
xa_gcd_solve(Evs, Nl, Hids, Old, N) ->
    case (N > 40) of
        true -> nil;
        false ->
            R = xa_gcd_bwd(Evs, 0, Nl, nil, nil, al_vec([Old, Hids, Nl, nil, nil])),
            case (al_truthy(al_at(R, 3)) andalso al_truthy(al_at(R, 4))) of
                true -> xa_gcd_solve(Evs, Nl, Hids, al_apply(vec, al_at(R, 0)), al_wrap((N + 1)));
                false -> al_cons(al_at(R, 1), al_at(R, 2))
            end
    end.

%% List of k zeros.
xa_gcd_zeros(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xa_gcd_zeros(al_wrap((K - 1)), al_cons(0, Acc))
    end.

%% Mask of GC slots unconditionally written (and never read before written) in the entry straight-line prefix
%% before the first label, branch, exit, or safepoint. `evs` is in reverse program order, so the entry prefix
%% is the final contiguous run of tag-0 `(vec 0 gen kill)` events.
xa_gcd_entry_kill(Evs, Gen, Kill) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> (Kill band (Gen bxor -1));
        false ->
            E = al_car(Evs),
            case (al_at(E, 0) =:= 0) of
                true ->
                    xa_gcd_entry_kill(
                        al_cdr(Evs),
                        (al_at(E, 1) bor (Gen band (al_at(E, 2) bxor -1))),
                        (Kill bor al_at(E, 2))
                    );
                false -> xa_gcd_entry_kill(al_cdr(Evs), 0, 0)
            end
    end.

%% Decide the count stores over the GC safepoint records in program order. BASE here is the count floor F: the
%% count in [rbp-8] never drops below it and slots below it stay valid (filled by the prologue or entry prefix, always
%% scanned). The count known to be in [rbp-8] is F at every block region start (label) and the stored need after each
%% store; a safepoint whose live slots reach past it stores its need (F or one past its highest live slot) after
%% nil-filling every dead slot between `l1` and `nd` (slots < `l1` were already scanned at every earlier safepoint in
%% this straight-line region, while slots >= `l1` may hold stale pointers from an earlier GC and must be nil-filled).
xa_gcd_decide(Recs, L, Rg, Base, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Rc = al_car(Recs),
            L1 = case (al_at(Rc, 2) =:= Rg) of
                true -> L;
                false -> Base
            end,
            Le = al_at(Rc, 1),
            H = xa_gcd_hibit(Le, 0),
            Nd = case (H > Base) of
                true -> H;
                false -> Base
            end,
            case (L1 >= Nd) of
                true -> xa_gcd_decide(al_cdr(Recs), L1, al_at(Rc, 2), Base, Acc);
                false ->
                    xa_gcd_decide(
                        al_cdr(Recs),
                        Nd,
                        al_at(Rc, 2),
                        Base,
                        al_cons([al_at(Rc, 3), (xa_gcd_lowmask(Nd) band ((Le bor xa_gcd_lowmask(L1)) bxor -1)), Nd], Acc)
                    )
            end
    end.

%% Prepend nil stores for every slot in mask m (slot i lives at [rbp-16-8i]) onto a reversed accumulator.
xa_gcd_emit_fills(M, I, Acc) ->
    case (M =:= 0) of
        true -> Acc;
        false -> case ((M band 1) =:= 1) of
            true -> xa_gcd_emit_fills(
                (M bsr 1),
                al_wrap((I + 1)),
                al_cons([142, 5, al_wrap((-16 - al_wrap((8 * I)))), 7], Acc)
            );
            false -> xa_gcd_emit_fills((M bsr 1), al_wrap((I + 1)), Acc)
        end
    end.

%% Instruction indices of the labels, in id order (label events arrive in reverse program order, highest id first).
xa_gcd_label_pos(Evs, Acc) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> Acc;
        false -> case (al_at(al_car(Evs), 0) =:= 1) of
            true -> xa_gcd_label_pos(al_cdr(Evs), al_cons(al_at(al_car(Evs), 2), Acc));
            false -> xa_gcd_label_pos(al_cdr(Evs), Acc)
        end
    end.

%% Smallest index among label ids TS whose position is at or before instruction i, or -1.
xa_gcd_min_back(Ts, Pos, I, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false ->
            Q = al_at(Pos, al_car(Ts)),
            xa_gcd_min_back(
                al_cdr(Ts),
                Pos,
                I,
                case ((Q =< I) andalso ((Acc < 0) orelse (Q < Acc))) of
                    true -> Q;
                    false -> Acc
                end
            )
    end.

%% Back-edge intervals (start . end) of the event CFG: a local jump, jump-table jump (any label for 'all) or, with
%% landing pads HIDS, a safepoint that may reach a label at or before it closes a possible cycle [start, end].
xa_gcd_back_edges(Evs, Pos, Hids, All, Acc) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> Acc;
        false ->
            E = al_car(Evs),
            Tag = al_at(E, 0),
            B = case Tag of
                AlCase_1 when AlCase_1 =:= 2; AlCase_1 =:= 3 -> case (al_at(Pos, al_at(E, 1)) =< al_at(E, 2)) of
                    true -> al_at(Pos, al_at(E, 1));
                    false -> -1
                end;
                5 -> xa_gcd_min_back(
                    case (al_at(E, 1) =:= all) of
                        true -> All;
                        false -> al_at(E, 1)
                    end,
                    Pos,
                    al_at(E, 2),
                    -1
                );
                AlCase_2 when AlCase_2 =:= 6; AlCase_2 =:= 7 -> case (Hids =:= nil orelse Hids =:= []) of
                    true -> -1;
                    false -> xa_gcd_min_back(Hids, Pos, al_at(E, 1), -1)
                end;
                _ -> -1
            end,
            xa_gcd_back_edges(
                al_cdr(Evs),
                Pos,
                Hids,
                All,
                case (B < 0) of
                    true -> Acc;
                    false ->
                        al_cons(al_cons(B, case (Tag >= 6) of
                    true -> al_at(E, 1);
                    false -> al_at(E, 2)
                end), Acc)
                end
            )
    end.

%% True when position q starts a back-edge interval closed from hot code (before COLD): a loop head label. Jumps
%% from the out-of-line slow paths back into the body are returns from rare paths, not loops.
xa_gcd_loop_head_p(Q, Ivs, Cold) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Ivs)) =:= Q) andalso (al_cdr(al_car(Ivs)) < Cold)) of
            true -> true;
            false -> xa_gcd_loop_head_p(Q, al_cdr(Ivs), Cold)
        end
    end.

%% Largest count needed by a hot GC safepoint record (before instruction COLD) in a loop head's block region (the
%% label opening its region is a back-edge target, so it runs on every iteration that passes the head), at least M.
%% Those needs become the count floor set once by the prologue instead of count stores repeated per iteration;
%% safepoints elsewhere in a loop (one arm of a dispatch, slow paths) keep count stores on their own paths.
xa_gcd_loop_floor(Recs, Cold, Ivs, Pos, M) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> M;
        false ->
            Rc = al_car(Recs),
            H = xa_gcd_hibit(al_at(Rc, 1), 0),
            K = al_at(Rc, 2),
            xa_gcd_loop_floor(
                al_cdr(Recs),
                Cold,
                Ivs,
                Pos,
                case ((H > M) andalso
                    (al_at(Rc, 0) < Cold) andalso
                    (K > 0) andalso
                    al_truthy(xa_gcd_loop_head_p(al_at(Pos, al_wrap((K - 1))), Ivs, Cold))) of
                    true -> H;
                    false -> M
                end
            )
    end.

%% True when some GC safepoint record needs more than M slots.
xa_gcd_needs_above_p(Recs, M) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> nil;
        false -> case (xa_gcd_hibit(al_at(al_car(Recs), 1), 0) > M) of
            true -> true;
            false -> xa_gcd_needs_above_p(al_cdr(Recs), M)
        end
    end.

%% Push the instruction chunks onto the reversed accumulator ACC (the caller's code buffer), each planned
%% safepoint preceded by its nil fills and its count store.
xa_gcd_rewrite(Xs, Chunks, I, Plan, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> case (Chunks =:= nil orelse Chunks =:= []) of
            true -> Acc;
            false -> xa_gcd_rewrite(al_car(Chunks), al_cdr(Chunks), I, Plan, Acc)
        end;
        false -> case (Plan =:= nil orelse Plan =:= []) of
            true -> xa_gcd_rewrite(nil, Chunks, I, Plan, xa_rev_prepend(Xs, Acc));
            false -> case (I =:= al_car(al_car(Plan))) of
                true -> P = al_car(Plan),
                xa_gcd_rewrite(
                    al_cdr(Xs),
                    Chunks,
                    al_wrap((I + 1)),
                    al_cdr(Plan),
                    [al_car(Xs) | al_cons([142, 5, -8, al_nth(2, P)], xa_gcd_emit_fills(al_nth(1, P), 0, Acc))]
                );
                false -> xa_gcd_rewrite(al_cdr(Xs), Chunks, al_wrap((I + 1)), Plan, al_cons(al_car(Xs), Acc))
            end
        end
    end.

%% Entry point. CHUNKS: a counted function's instructions after its prologue, as a list of forward instruction lists
%% (numeric opcodes; anything else makes the pass decline); NS: its GC slot count (slot i at [rbp-16-8i]); BASE:
%% slots 0..BASE-1 the prologue always fills (saved callee roots); DNEW/DOLD: the module data accumulator after and
%% before the function was compiled (its jump tables are the data entries in between, read only when it has an
%% indirect jump); NOGC: call targets that can neither collect nor unwind (map label -> t, nil = none); COLD: index of the first
%% instruction of the out-of-line cold code (slow paths), or a huge number. Returns (initmask plan count) for
%% xa-gcd-rewrite, or nil when the pass does not apply (keep the full nil-filling prologue). COUNT, the count the
%% prologue pushes, is the floor F: the largest need of the hot-code safepoints that may repeat inside a loop (BASE
%% when none). INITMASK = every non-base slot below F plus the slots read before written; PLAN = the count stores
%% raising the count above F where needed. nil when F = NS (that is the full prologue). In a function that
%% materializes the address of one of its own labels (a catch landing pad), every call and external jump may also
%% enter every such label.
%% Extended entry point returning `(initmask plan count ekill)` or nil when the pass declines (`ekill` is the entry
%% straight-line unconditionally-written slot mask, valid only for suppressing prologue nil-fills below the floor).
xa_gcd_run_ex(Chunks, Ns, Base, Dnew, Dold, Nogc, Cold) ->
    case ((Ns =< Base) orelse (Ns > 50) orelse (Chunks =:= nil orelse Chunks =:= [])) of
        true -> nil;
        false ->
            Lp = xa_gcd_label_ids(al_car(Chunks), al_cdr(Chunks), 0, #{}, nil, nil),
            Ids = al_car(Lp),
            Hids = xa_gcd_local_ids(al_nth(1, Lp), Ids, nil),
            Jt = case al_truthy(al_nth(2, Lp)) of
                true -> xa_gcd_jtables(xa_gcd_new_data(Dnew, Dold, nil), nil, #{});
                false -> #{}
            end,
            St0 = al_vec([
                Ids,
                (not (Hids =:= nil orelse Hids =:= [])),
                Ns,
                case (Nogc =:= nil orelse Nogc =:= []) of
                    true -> #{};
                    false -> Nogc
                end,
                nil,
                nil,
                0,
                nil,
                nil,
                al_cdr(Chunks),
                Jt,
                0
            ]),
            Fw = xa_gcd_fwd(al_car(Chunks), 0, 0, 0, nil, St0),
            case ((Fw =:= bail) orelse (not (al_nth(3, Lp) =:= al_len(Ids)))) of
                true -> nil;
                false ->
                    Nl = al_len(Ids),
                    Sol = xa_gcd_solve(al_car(Fw), Nl, Hids, al_apply(vec, xa_gcd_zeros(Nl, nil)), 0),
                    case (Sol =:= nil orelse Sol =:= []) of
                        true -> nil;
                        false ->
                            Fl = case (not al_truthy(xa_gcd_needs_above_p(al_cdr(Sol), Base))) of
                                true -> Base;
                                false ->
                                    Pos = al_apply(vec, xa_gcd_label_pos(al_car(Fw), nil)),
                                    xa_gcd_loop_floor(
                                        al_cdr(Sol),
                                        Cold,
                                        xa_gcd_back_edges(al_car(Fw), Pos, Hids, xa_gcd_iota(Nl, nil), nil),
                                        Pos,
                                        Base
                                    )
                            end,
                            Ekill = case (Fl =< Base) of
                                true -> 0;
                                false -> xa_gcd_entry_kill(al_car(Fw), 0, 0)
                            end,
                            Initm = (((xa_gcd_lowmask(Fl) band (Ekill bxor -1)) bor al_car(Sol)) band (xa_gcd_lowmask(Base) bxor -1)),
                            Fullm = (xa_gcd_lowmask(Ns) band (xa_gcd_lowmask(Base) bxor -1)),
                            case ((Fl >= Ns) andalso (Initm =:= Fullm)) of
                                true -> nil;
                                false ->
                                    [
                                        Initm,
                                        case (Fl >= Ns) of
                                            true -> nil;
                                            false -> xa_gcd_decide(al_cdr(Sol), Fl, -1, Fl, nil)
                                        end,
                                        Fl,
                                        Ekill
                                    ]
                            end
                    end
            end
    end.

%% Public 3-tuple entry point returning `(initmask plan count)` or nil (see `xa-gcd-run-ex`).
xa_gcd_run(Chunks, Ns, Base, Dnew, Dold, Nogc, Cold) ->
    R = xa_gcd_run_ex(Chunks, Ns, Base, Dnew, Dold, Nogc, Cold),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false -> [al_nth(0, R), al_nth(1, R), al_nth(2, R)]
    end.

%% Format a [base +/- disp] memory operand in Intel-syntax GAS assembly.
% -spec xa_gas_mem(integer(), integer()) -> string().
xa_gas_mem(Base, Disp) ->
    Bn = xa_reg_name(Base),
    case (Disp =:= 0) of
        true -> xa_cat3("[", Bn, "]");
        false -> case (Disp > 0) of
            true -> xa_cat5("[", Bn, " + ", al_str(Disp), "]");
            false -> Negd = (0 - Disp),
            xa_cat5("[", Bn, " - ", al_str(Negd), "]")
        end
    end.

%% Format a scaled SIB [base + idx*scale +/- disp] memory operand in Intel-syntax GAS assembly.
% -spec xa_gas_idxmem_disp(integer(), integer(), integer(), integer()) -> string().
xa_gas_idxmem_disp(Base, Idx, Scale, Disp) ->
    Bn = xa_reg_name(Base),
    Iname = xa_reg_name(Idx),
    Idxpart = case (Scale =:= 1) of
        true -> Iname;
        false -> (Iname ++ ("*" ++ al_str(Scale)))
    end,
    Dpart = case (Disp =:= 0) of
        true -> "";
        false -> case (Disp > 0) of
            true -> (" + " ++ al_str(Disp));
            false -> (" - " ++ al_str((0 - Disp)))
        end
    end,
    ("[" ++ (Bn ++ (" + " ++ (Idxpart ++ (Dpart ++ "]"))))).

%% Format a raw string's bytes as a comma-separated decimal list for GAS .byte directives.
% -spec xa_gas_bytes_loop(string(), integer(), integer(), xa_ir_str_list()) -> string().
xa_gas_bytes_loop(S, Idx, Lim, Acc) ->
    case (Idx >= Lim) of
        true -> xa_join_rev(Acc);
        false ->
            Cc = al_at(S, Idx),
            Piece = al_str(Cc),
            case (Acc =:= nil orelse Acc =:= []) of
                true -> xa_gas_bytes_loop(S, al_wrap((Idx + 1)), Lim, [Piece]);
                false -> xa_gas_bytes_loop(S, al_wrap((Idx + 1)), Lim, [Piece | al_cons(", ", Acc)])
            end
    end.

%% Map numeric ALU/shift/compare IR opcodes to their GAS Intel mnemonic strings.
% -spec xa_gas_alu_op(integer()) -> string().
xa_gas_alu_op(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 23; AlCase_1 =:= 11 -> "add";
        AlCase_2 when AlCase_2 =:= 24; AlCase_2 =:= 12 -> "sub";
        AlCase_3 when AlCase_3 =:= 26; AlCase_3 =:= 31 -> "and";
        AlCase_4 when AlCase_4 =:= 25; AlCase_4 =:= 32 -> "or";
        AlCase_5 when AlCase_5 =:= 27; AlCase_5 =:= 33 -> "xor";
        29 -> "adc";
        30 -> "sbb";
        AlCase_6 when AlCase_6 =:= 22; AlCase_6 =:= 10 -> "cmp";
        AlCase_7 when AlCase_7 =:= 28; AlCase_7 =:= 13 -> "test";
        34 -> "shl";
        35 -> "shr";
        36 -> "sar";
        _ -> "imul"
    end.

%% Render a raw byte string as a GAS .byte directive line (or empty string if length 0).
% -spec xa_gas_ascii(string()) -> string().
xa_gas_ascii(S) ->
    case (al_len(S) =:= 0) of
        true -> "";
        false ->
            Body = xa_gas_bytes_loop(S, 0, al_len(S), nil),
            xa_cat3("  .byte ", Body, "\n")
    end.

%% Format a label ID as a GAS symbol name, prefixing numeric local labels with '.L'.
xa_gas_lbl(Lbl) ->
    case is_number(Lbl) of
        true -> (".L" ++ al_str(Lbl));
        false -> Lbl
    end.

%% Renders GAS lines for low opcodes (labels, moves, branches and ALU immediates).
% local
xa_gas_inst_low(Op, Ins) ->
    case Op of
        0 -> (xa_gas_lbl(al_nth(1, Ins)) ++ ":\n");
        1 -> xa_cat5("  mov ", xa_reg_name(al_nth(1, Ins)), ", ", xa_reg_name(al_nth(2, Ins)), "\n");
        2 -> xa_gas_rm("  mov ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        3 -> xa_gas_mr("  mov qword ptr ", al_nth(1, Ins), al_nth(2, Ins), xa_reg_name(al_nth(3, Ins)));
        4 -> xa_cat5("  mov ", xa_reg_name(al_nth(1, Ins)), ", ", al_str(al_nth(2, Ins)), "\n");
        AlCase_1 when AlCase_1 =:= 5; AlCase_1 =:= 6 -> xa_cat5("  j", al_nth(1, Ins), " ", xa_gas_lbl(al_nth(2, Ins)), "\n");
        AlCase_2 when AlCase_2 =:= 7; AlCase_2 =:= 8 -> xa_cat3("  jmp ", xa_gas_lbl(al_nth(1, Ins)), "\n");
        9 -> xa_cat3("  call ", xa_gas_lbl(al_nth(1, Ins)), "\n");
        AlCase_3 when AlCase_3 =:= 10; AlCase_3 =:= 11; AlCase_3 =:= 12; AlCase_3 =:= 13; AlCase_3 =:= 31; AlCase_3 =:= 32; AlCase_3 =:= 33; AlCase_3 =:= 34; AlCase_3 =:= 35; AlCase_3 =:= 36 -> xa_gas_alu_line(("  " ++ xa_gas_alu_op(Op)), xa_reg_name(al_nth(1, Ins)), al_str(al_nth(2, Ins)));
        14 -> xa_gas_learm(al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        15 -> xa_cat5("  lea ", xa_reg_name(al_nth(1, Ins)), ", [rip + ", xa_gas_lbl(al_nth(2, Ins)), "]\n");
        16 -> xa_cat5(
            "  mov ",
            xa_reg_name(al_nth(1, Ins)),
            ", qword ptr [rip + ",
            xa_gas_lbl(al_nth(2, Ins)),
            "]\n"
        );
        17 -> xa_cat5(
            "  mov qword ptr [rip + ",
            xa_gas_lbl(al_nth(1, Ins)),
            "], ",
            xa_reg_name(al_nth(2, Ins)),
            "\n"
        );
        18 -> xa_cat3("  push ", xa_reg_name(al_nth(1, Ins)), "\n");
        19 -> xa_cat3("  pop ", xa_reg_name(al_nth(1, Ins)), "\n");
        20 -> xa_cat3("  push ", al_str(al_nth(1, Ins)), "\n");
        21 -> "  ret\n";
        38 -> xa_gas_movzxrm(al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        39 -> xa_gas_mr("  mov byte ptr ", al_nth(1, Ins), al_nth(2, Ins), xa_reg8_name(al_nth(3, Ins)));
        40 -> xa_gas_rx_disp(
            "  movzx ",
            xa_reg_name(al_nth(1, Ins)),
            ", byte ptr ",
            al_nth(2, Ins),
            al_nth(3, Ins),
            1,
            xa_idx_disp(Ins)
        );
        41 -> xa_gas_xr_disp(
            "  mov byte ptr ",
            al_nth(1, Ins),
            al_nth(2, Ins),
            1,
            xa_idx_disp(Ins),
            xa_reg8_name(al_nth(3, Ins))
        );
        42 -> xa_gas_rx_disp(
            "  mov ",
            xa_reg32_name(al_nth(1, Ins)),
            ", dword ptr ",
            al_nth(2, Ins),
            al_nth(3, Ins),
            4,
            xa_idx_disp(Ins)
        );
        43 -> xa_gas_xr_disp(
            "  mov dword ptr ",
            al_nth(1, Ins),
            al_nth(2, Ins),
            4,
            xa_idx_disp(Ins),
            xa_reg32_name(al_nth(3, Ins))
        );
        44 -> xa_gas_rx_disp(
            "  mov ",
            xa_reg_name(al_nth(1, Ins)),
            ", qword ptr ",
            al_nth(2, Ins),
            al_nth(3, Ins),
            8,
            xa_idx_disp(Ins)
        );
        45 -> xa_gas_xr_disp(
            "  mov qword ptr ",
            al_nth(1, Ins),
            al_nth(2, Ins),
            8,
            xa_idx_disp(Ins),
            xa_reg_name(al_nth(3, Ins))
        );
        46 -> xa_cat3("  .quad ", al_str(al_nth(1, Ins)), "\n");
        47 -> xa_cat3("  .quad ", xa_gas_lbl(al_nth(1, Ins)), "\n");
        48 -> xa_gas_ascii(al_nth(1, Ins));
        49 -> xa_cat3("  .zero ", al_str(al_nth(1, Ins)), "\n");
        50 -> "  .p2align 3\n";
        51 -> "  .p2align 4\n";
        52 -> "  cqo\n";
        53 -> "  syscall\n";
        54 -> "  rep movsb\n";
        55 -> "  rep movsq\n";
        56 -> xa_cat5("  mov ", xa_reg32_name(al_nth(1, Ins)), ", ", xa_reg32_name(al_nth(2, Ins)), "\n");
        57 -> xa_cat3("  shl ", xa_reg_name(al_nth(1, Ins)), ", cl\n");
        58 -> xa_cat3("  shr ", xa_reg_name(al_nth(1, Ins)), ", cl\n");
        59 -> xa_cat3("  call ", xa_reg_name(al_nth(1, Ins)), "\n");
        60 -> xa_cat3("  jmp ", xa_reg_name(al_nth(1, Ins)), "\n");
        61 -> xa_cat3("  neg ", xa_reg_name(al_nth(1, Ins)), "\n");
        62 -> xa_cat3("  not ", xa_reg_name(al_nth(1, Ins)), "\n");
        63 -> xa_cat3("  mul ", xa_reg_name(al_nth(1, Ins)), "\n");
        64 -> xa_cat3("  imul ", xa_reg_name(al_nth(1, Ins)), "\n");
        65 -> xa_cat3("  div ", xa_reg_name(al_nth(1, Ins)), "\n");
        66 -> xa_cat3("  idiv ", xa_reg_name(al_nth(1, Ins)), "\n");
        67 -> xa_cat3("  sar ", xa_reg_name(al_nth(1, Ins)), ", cl\n");
        68 -> "  rdtsc\n";
        69 -> xa_cat5("  popcnt ", xa_reg_name(al_nth(1, Ins)), ", ", xa_reg_name(al_nth(2, Ins)), "\n");
        AlCase_4 when AlCase_4 =:= 22; AlCase_4 =:= 23; AlCase_4 =:= 24; AlCase_4 =:= 25; AlCase_4 =:= 26; AlCase_4 =:= 27; AlCase_4 =:= 28; AlCase_4 =:= 29; AlCase_4 =:= 30; AlCase_4 =:= 37 -> xa_gas_alu_line(
            ("  " ++ xa_gas_alu_op(Op)),
            xa_reg_name(al_nth(1, Ins)),
            xa_reg_name(al_nth(2, Ins))
        );
        _ -> xa_x64_mir_unknown_err(Op)
    end.

%% Renders GAS lines for mid opcodes (shifts, calls, 32-bit ops and SSE2 scalar ops).
% local
xa_gas_inst_mid(Op, Ins) ->
    case Op of
        70 -> xa_cat5("  mov ", xa_reg_name(al_nth(1, Ins)), ", qword ptr gs:[", al_str(al_nth(2, Ins)), "]\n");
        71 -> xa_cat5("  mov qword ptr gs:[", al_str(al_nth(1, Ins)), "], ", xa_reg_name(al_nth(2, Ins)), "\n");
        72 -> xa_gas_mr("  lock xadd qword ptr ", al_nth(1, Ins), al_nth(2, Ins), xa_reg_name(al_nth(3, Ins)));
        73 -> xa_gas_mr("  lock xchg qword ptr ", al_nth(1, Ins), al_nth(2, Ins), xa_reg_name(al_nth(3, Ins)));
        74 -> xa_gas_mr("  lock cmpxchg qword ptr ", al_nth(1, Ins), al_nth(2, Ins), xa_reg_name(al_nth(3, Ins)));
        75 -> "  pause\n";
        76 -> xa_cat5(
            "  cmov",
            al_nth(1, Ins),
            " ",
            xa_reg_name(al_nth(2, Ins)),
            xa_cat3(", ", xa_reg_name(al_nth(3, Ins)), "\n")
        );
        77 -> xa_cat5(
            "  imul ",
            xa_reg_name(al_nth(1, Ins)),
            ", ",
            xa_reg_name(al_nth(2, Ins)),
            xa_cat3(", ", al_str(al_nth(3, Ins)), "\n")
        );
        78 -> xa_cat5("  bsf ", xa_reg_name(al_nth(1, Ins)), ", ", xa_reg_name(al_nth(2, Ins)), "\n");
        79 -> xa_cat5("  movq ", xa_xmm_name(al_nth(1, Ins)), ", ", xa_reg_name(al_nth(2, Ins)), "\n");
        80 -> xa_cat5("  movq ", xa_reg_name(al_nth(1, Ins)), ", ", xa_xmm_name(al_nth(2, Ins)), "\n");
        81 -> xa_gas_movdquxm(al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        82 -> xa_gas_xx("  pcmpeqb ", al_nth(1, Ins), al_nth(2, Ins));
        83 -> xa_gas_xx("  por ", al_nth(1, Ins), al_nth(2, Ins));
        84 -> xa_cat5("  pmovmskb ", xa_reg32_name(al_nth(1, Ins)), ", ", xa_xmm_name(al_nth(2, Ins)), "\n");
        85 -> xa_gas_xx("  punpcklqdq ", al_nth(1, Ins), al_nth(2, Ins));
        86 -> xa_gas_xx("  addsd ", al_nth(1, Ins), al_nth(2, Ins));
        87 -> xa_gas_xx("  subsd ", al_nth(1, Ins), al_nth(2, Ins));
        88 -> xa_gas_xx("  mulsd ", al_nth(1, Ins), al_nth(2, Ins));
        89 -> xa_gas_xx("  divsd ", al_nth(1, Ins), al_nth(2, Ins));
        90 -> xa_gas_xx("  sqrtsd ", al_nth(1, Ins), al_nth(2, Ins));
        91 -> xa_gas_xx("  ucomisd ", al_nth(1, Ins), al_nth(2, Ins));
        92 -> xa_cat5("  cvtsi2sd ", xa_xmm_name(al_nth(1, Ins)), ", ", xa_reg_name(al_nth(2, Ins)), "\n");
        93 -> xa_cat5("  cvttsd2si ", xa_reg_name(al_nth(1, Ins)), ", ", xa_xmm_name(al_nth(2, Ins)), "\n");
        94 -> xa_gas_xx("  movsd ", al_nth(1, Ins), al_nth(2, Ins));
        95 -> xa_gas_movsdxm(al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        96 -> xa_gas_mr("  movsd qword ptr ", al_nth(1, Ins), al_nth(2, Ins), xa_xmm_name(al_nth(3, Ins)));
        97 -> xa_gas_xm("  movupd ", "xmmword ptr ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        98 -> xa_gas_mr("  movupd xmmword ptr ", al_nth(1, Ins), al_nth(2, Ins), xa_xmm_name(al_nth(3, Ins)));
        99 -> xa_gas_xx("  addpd ", al_nth(1, Ins), al_nth(2, Ins));
        100 -> xa_gas_xx("  mulpd ", al_nth(1, Ins), al_nth(2, Ins));
        101 -> xa_gas_xx("  unpcklpd ", al_nth(1, Ins), al_nth(2, Ins));
        102 -> xa_gas_xx("  unpckhpd ", al_nth(1, Ins), al_nth(2, Ins));
        103 -> "  cpuid\n";
        104 -> "  xgetbv\n";
        105 -> "  vzeroupper\n";
        106 -> xa_gas_ym("  vmovupd ", "ymmword ptr ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        107 -> xa_gas_mr("  vmovupd ymmword ptr ", al_nth(1, Ins), al_nth(2, Ins), xa_ymm_name(al_nth(3, Ins)));
        108 -> xa_gas_yyy("  vaddpd ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        109 -> xa_gas_yyy("  vmulpd ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        110 -> xa_gas_packed_fma("  vfmadd231pd ", Ins);
        111 -> xa_gas_ym("  vbroadcastsd ", "qword ptr ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        112 -> xa_cat5(
            "  vextractf128 ",
            xa_xmm_name(al_nth(1, Ins)),
            ", ",
            xa_ymm_name(al_nth(2, Ins)),
            xa_cat3(", ", al_str(al_nth(3, Ins)), "\n")
        );
        113 -> xa_gas_yyy("  vpxor ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        114 -> xa_gas_xm("  movss ", "dword ptr ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        115 -> xa_gas_mr("  movss dword ptr ", al_nth(1, Ins), al_nth(2, Ins), xa_xmm_name(al_nth(3, Ins)));
        116 -> xa_gas_xx("  cvtss2sd ", al_nth(1, Ins), al_nth(2, Ins));
        117 -> xa_gas_xx("  cvtsd2ss ", al_nth(1, Ins), al_nth(2, Ins));
        118 -> xa_gas_xx("  addss ", al_nth(1, Ins), al_nth(2, Ins));
        119 -> xa_gas_xx("  mulss ", al_nth(1, Ins), al_nth(2, Ins));
        _ -> xa_x64_mir_unknown_err(Op)
    end.

%% Renders GAS lines for high opcodes (AVX, packed, SHA-NI, GS-base and setcc ops).
% local
xa_gas_inst_high(Op, Ins) ->
    case Op of
        135 -> xa_cat5(
            "  mov ",
            xa_reg32_name(al_nth(1, Ins)),
            ", dword ptr ",
            xa_gas_mem(al_nth(2, Ins), al_nth(3, Ins)),
            "\n"
        );
        261 -> xa_cat5(
            "  movsxd ",
            xa_reg_name(al_nth(1, Ins)),
            ", dword ptr ",
            xa_gas_mem(al_nth(2, Ins), al_nth(3, Ins)),
            "\n"
        );
        263 -> xa_cat5("  bt ", xa_reg_name(al_nth(1, Ins)), ", ", xa_reg_name(al_nth(2, Ins)), "\n");
        266 -> xa_cat5("  add ", xa_reg32_name(al_nth(1, Ins)), ", ", al_str(al_nth(2, Ins)), "\n");
        136 -> xa_cat5(
            "  mov dword ptr ",
            xa_gas_mem(al_nth(1, Ins), al_nth(2, Ins)),
            ", ",
            xa_reg32_name(al_nth(3, Ins)),
            "\n"
        );
        137 -> xa_cat5("  ror ", xa_reg32_name(al_nth(1, Ins)), ", ", al_str(al_nth(2, Ins)), "\n");
        183 -> xa_cat5("  ror ", xa_reg_name(al_nth(1, Ins)), ", ", al_str(al_nth(2, Ins)), "\n");
        187 -> xa_gas_rx_disp(
            "  mov ",
            xa_reg_name(al_nth(1, Ins)),
            ", qword ptr ",
            al_nth(2, Ins),
            al_nth(3, Ins),
            1,
            xa_idx_disp(Ins)
        );
        188 -> xa_gas_xr_disp(
            "  mov qword ptr ",
            al_nth(1, Ins),
            al_nth(2, Ins),
            1,
            xa_idx_disp(Ins),
            xa_reg_name(al_nth(3, Ins))
        );
        196 -> xa_gas_xidx("  movsd ", "qword ptr ", Ins);
        197 -> xa_gas_xidx("  movss ", "dword ptr ", Ins);
        AlCase_1 when AlCase_1 =:= 210; AlCase_1 =:= 211 -> xa_gas_vsib(Ins);
        AlCase_2 when AlCase_2 =:= 215; AlCase_2 =:= 216; AlCase_2 =:= 217; AlCase_2 =:= 218; AlCase_2 =:= 219; AlCase_2 =:= 220; AlCase_2 =:= 221; AlCase_2 =:= 222; AlCase_2 =:= 223; AlCase_2 =:= 224; AlCase_2 =:= 225; AlCase_2 =:= 226 -> xa_gas_fpx(Op, Ins);
        227 -> "  in al, dx\n";
        228 -> "  in ax, dx\n";
        229 -> "  in eax, dx\n";
        230 -> "  out dx, al\n";
        231 -> "  out dx, ax\n";
        232 -> "  out dx, eax\n";
        233 -> "  rdmsr\n";
        234 -> "  wrmsr\n";
        235 -> xa_cat3("  rdrand ", xa_reg_name(al_nth(1, Ins)), "\n");
        236 -> xa_cat3("  rdseed ", xa_reg_name(al_nth(1, Ins)), "\n");
        237 -> "  hlt\n";
        191 -> case al_pairp(al_cdr(Ins)) of
            true -> ("  .skip " ++ al_str(al_nth(1, Ins)) ++ ", 0x90\n");
            false -> "  .p2align 5\n"
        end;
        267 -> case al_pairp(al_cdr(Ins)) of
            true -> ("  .skip " ++ al_str(al_nth(1, Ins)) ++ ", 0x90\n");
            false -> "  .p2align 6\n"
        end;
        189 -> xa_cat5("  tzcnt ", xa_reg_name(al_nth(1, Ins)), ", ", xa_reg_name(al_nth(2, Ins)), "\n");
        190 -> xa_gas_xr_disp(
            ("  " ++ xa_gas_alu_op(al_nth(5, Ins)) ++ " qword ptr "),
            al_nth(1, Ins),
            al_nth(2, Ins),
            1,
            al_nth(4, Ins),
            xa_reg_name(al_nth(3, Ins))
        );
        138 -> xa_cat3("  bswap ", xa_reg32_name(al_nth(1, Ins)), "\n");
        207 -> xa_cat3("  bswap ", xa_reg_name(al_nth(1, Ins)), "\n");
        139 -> xa_cat5("  bsr ", xa_reg_name(al_nth(1, Ins)), ", ", xa_reg_name(al_nth(2, Ins)), "\n");
        120 -> xa_gas_rx_disp(
            "  movsxd ",
            xa_reg_name(al_nth(1, Ins)),
            ", dword ptr ",
            al_nth(2, Ins),
            al_nth(3, Ins),
            4,
            xa_idx_disp(Ins)
        );
        121 -> xa_gas_ym("  vmovups ", "ymmword ptr ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        134 -> xa_gas_ym("  vcvtps2pd ", "xmmword ptr ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        122 -> xa_gas_mr("  vmovups ymmword ptr ", al_nth(1, Ins), al_nth(2, Ins), xa_ymm_name(al_nth(3, Ins)));
        123 -> xa_gas_yyy("  vaddps ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        124 -> xa_gas_yyy("  vmulps ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        125 -> xa_gas_packed_fma("  vfmadd231ps ", Ins);
        126 -> xa_gas_ym("  vbroadcastss ", "dword ptr ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        127 -> xa_gas_ym("  vmovdqu ", "ymmword ptr ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        128 -> xa_gas_mr("  vmovdqu ymmword ptr ", al_nth(1, Ins), al_nth(2, Ins), xa_ymm_name(al_nth(3, Ins)));
        129 -> xa_gas_yyy("  vpaddd ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        130 -> xa_gas_yyy("  vpmulld ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        131 -> xa_gas_yyy("  vpcmpeqb ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        132 -> xa_cat5("  vpmovmskb ", xa_reg32_name(al_nth(1, Ins)), ", ", xa_ymm_name(al_nth(2, Ins)), "\n");
        133 -> xa_cat5("  vpbroadcastb ", xa_ymm_name(al_nth(1, Ins)), ", ", xa_xmm_name(al_nth(2, Ins)), "\n");
        140 -> xa_cat5("  set", al_nth(1, Ins), " ", xa_reg8_name(al_nth(2, Ins)), "\n");
        141 -> xa_cat5("  movzx ", xa_reg32_name(al_nth(1, Ins)), ", ", xa_reg8_name(al_nth(1, Ins)), "\n");
        142 -> xa_gas_mr("  mov qword ptr ", al_nth(1, Ins), al_nth(2, Ins), al_str(al_nth(3, Ins)));
        143 -> xa_cat5(
            "  movsx ",
            xa_reg_name(al_nth(1, Ins)),
            ", word ptr ",
            xa_gas_mem(al_nth(2, Ins), al_nth(3, Ins)),
            "\n"
        );
        144 -> xa_gas_mr("  mov word ptr ", al_nth(1, Ins), al_nth(2, Ins), xa_reg16_name(al_nth(3, Ins)));
        145 -> xa_gas_movsx_rr(al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        148 -> xa_cat5(
            "  lea ",
            xa_reg_name(al_nth(1, Ins)),
            ", ",
            xa_gas_idxmem_disp(
                al_nth(2, Ins),
                al_nth(3, Ins),
                al_wrap((1 bsl (al_nth(4, Ins) band 63))),
                al_nth(5, Ins)
            ),
            "\n"
        );
        150 -> xa_cat5("  mov qword ptr gs:[", al_str(al_nth(1, Ins)), "], ", al_str(al_nth(2, Ins)), "\n");
        151 -> xa_gas_mr("  movdqu xmmword ptr ", al_nth(1, Ins), al_nth(2, Ins), xa_xmm_name(al_nth(3, Ins)));
        AlCase_3 when AlCase_3 =:= 152; AlCase_3 =:= 153; AlCase_3 =:= 154; AlCase_3 =:= 156; AlCase_3 =:= 159; AlCase_3 =:= 160; AlCase_3 =:= 168; AlCase_3 =:= 169; AlCase_3 =:= 170; AlCase_3 =:= 179; AlCase_3 =:= 181; AlCase_3 =:= 184; AlCase_3 =:= 185; AlCase_3 =:= 192; AlCase_3 =:= 193; AlCase_3 =:= 194; AlCase_3 =:= 195; AlCase_3 =:= 198; AlCase_3 =:= 199; AlCase_3 =:= 200; AlCase_3 =:= 201; AlCase_3 =:= 202; AlCase_3 =:= 203; AlCase_3 =:= 204; AlCase_3 =:= 205; AlCase_3 =:= 206; AlCase_3 =:= 208; AlCase_3 =:= 209; AlCase_3 =:= 240; AlCase_3 =:= 241; AlCase_3 =:= 242 -> xa_gas_xx(
            case Op of
                152 -> "  movdqa ";
                153 -> "  punpckhqdq ";
                154 -> "  paddd ";
                156 -> "  pshufb ";
                159 -> "  sha256msg1 ";
                160 -> "  sha256msg2 ";
                168 -> "  pxor ";
                169 -> "  addps ";
                170 -> "  mulps ";
                179 -> "  paddb ";
                181 -> "  pcmpgtb ";
                184 -> "  minsd ";
                185 -> "  maxsd ";
                192 -> "  paddq ";
                193 -> "  psubq ";
                194 -> "  subpd ";
                195 -> "  pand ";
                198 -> "  subps ";
                199 -> "  psubd ";
                200 -> "  minps ";
                201 -> "  minpd ";
                202 -> "  maxps ";
                203 -> "  maxpd ";
                204 -> "  pcmpgtd ";
                205 -> "  pmuludq ";
                206 -> "  punpckldq ";
                208 -> "  divpd ";
                209 -> "  sqrtpd ";
                240 -> "  sha1nexte ";
                241 -> "  sha1msg1 ";
                _ -> "  sha1msg2 "
            end,
            al_nth(1, Ins),
            al_nth(2, Ins)
        );
        155 -> xa_cat5(
            "  pshufd ",
            xa_xmm_name(al_nth(1, Ins)),
            ", ",
            xa_xmm_name(al_nth(2, Ins)),
            xa_cat3(", ", al_str(al_nth(3, Ins)), "\n")
        );
        157 -> xa_cat5(
            "  palignr ",
            xa_xmm_name(al_nth(1, Ins)),
            ", ",
            xa_xmm_name(al_nth(2, Ins)),
            xa_cat3(", ", al_str(al_nth(3, Ins)), "\n")
        );
        262 -> xa_cat5(
            "  roundsd ",
            xa_xmm_name(al_nth(1, Ins)),
            ", ",
            xa_xmm_name(al_nth(2, Ins)),
            xa_cat3(", ", al_str(al_nth(3, Ins)), "\n")
        );
        158 -> xa_cat5(
            "  sha256rnds2 ",
            xa_xmm_name(al_nth(1, Ins)),
            ", ",
            xa_xmm_name(al_nth(2, Ins)),
            ", xmm0\n"
        );
        239 -> xa_cat5(
            "  sha1rnds4 ",
            xa_xmm_name(al_nth(1, Ins)),
            ", ",
            xa_xmm_name(al_nth(2, Ins)),
            xa_cat3(", ", al_str(al_nth(3, Ins)), "\n")
        );
        243 -> "  rep stosb\n";
        244 -> "  rep stosq\n";
        245 -> xa_cat5(
            "  movzx ",
            xa_reg_name(al_nth(1, Ins)),
            ", word ptr ",
            xa_gas_mem(al_nth(2, Ins), al_nth(3, Ins)),
            "\n"
        );
        246 -> xa_gas_rx_disp(
            "  movzx ",
            xa_reg_name(al_nth(1, Ins)),
            ", word ptr ",
            al_nth(2, Ins),
            al_nth(3, Ins),
            1,
            xa_idx_disp(Ins)
        );
        247 -> xa_gas_rx_disp(
            "  mov ",
            xa_reg32_name(al_nth(1, Ins)),
            ", dword ptr ",
            al_nth(2, Ins),
            al_nth(3, Ins),
            1,
            xa_idx_disp(Ins)
        );
        248 -> xa_gas_xr_disp(
            "  mov dword ptr ",
            al_nth(1, Ins),
            al_nth(2, Ins),
            1,
            xa_idx_disp(Ins),
            xa_reg32_name(al_nth(3, Ins))
        );
        161 -> xa_gas_xxx("  vfmadd231sd ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        162 -> xa_gas_xxx("  vfmadd231ss ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        163 -> xa_cat5("  xor ", xa_reg32_name(al_nth(1, Ins)), ", ", xa_reg32_name(al_nth(2, Ins)), "\n");
        164 -> xa_cat5("  vmovapd ", xa_ymm_name(al_nth(1, Ins)), ", ", xa_ymm_name(al_nth(2, Ins)), "\n");
        165 -> xa_cat5("  vbroadcastsd ", xa_ymm_name(al_nth(1, Ins)), ", ", xa_xmm_name(al_nth(2, Ins)), "\n");
        166 -> xa_cat5("  vbroadcastss ", xa_ymm_name(al_nth(1, Ins)), ", ", xa_xmm_name(al_nth(2, Ins)), "\n");
        167 -> xa_cat5("  vcvtps2pd ", xa_ymm_name(al_nth(1, Ins)), ", ", xa_xmm_name(al_nth(2, Ins)), "\n");
        171 -> xa_gas_ym("  vpmovsxdq ", "xmmword ptr ", al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins));
        173 -> xa_cat5("  vpmovsxdq ", xa_ymm_name(al_nth(1, Ins)), ", ", xa_xmm_name(al_nth(2, Ins)), "\n");
        AlCase_4 when AlCase_4 =:= 172; AlCase_4 =:= 174; AlCase_4 =:= 175; AlCase_4 =:= 176; AlCase_4 =:= 212; AlCase_4 =:= 213 -> xa_gas_yyy(
            case Op of
                172 -> "  vpaddq ";
                174 -> "  vpor ";
                175 -> "  vfmadd213pd ";
                176 -> "  vfmadd213ps ";
                212 -> "  vsubpd ";
                _ -> "  vdivpd "
            end,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins)
        );
        177 -> xa_cat3("  rdgsbase ", xa_reg_name(al_nth(1, Ins)), "\n");
        178 -> xa_cat3("  wrgsbase ", xa_reg_name(al_nth(1, Ins)), "\n");
        180 -> xa_cat5(
            "  movdqu ",
            xa_xmm_name(al_nth(1, Ins)),
            ", xmmword ptr [rip + ",
            xa_gas_lbl(al_nth(2, Ins)),
            "]\n"
        );
        214 -> xa_cat5("  vsqrtpd ", xa_ymm_name(al_nth(1, Ins)), ", ", xa_ymm_name(al_nth(2, Ins)), "\n");
        238 -> xa_cat3("  div ", xa_reg32_name(al_nth(1, Ins)), "\n");
        186 -> case al_nth(1, Ins) of
            0 -> "  lfence\n";
            1 -> "  sfence\n";
            2 -> "  mfence\n";
            _ -> error(("xa-gas-inst: invalid fence kind: " ++ al_str(al_nth(1, Ins))))
        end;
        182 -> error("xa-gas-inst: op 182 is the Win64 page-probe pseudo-op, valid only in a Win64 object");
        _ -> xa_x64_mir_unknown_err(Op)
    end.

%% Render one normalized x86-64 IR instruction as an Intel-syntax GAS assembly line.
xa_gas_inst(Ins) ->
    Op = al_car(Ins),
    case (Op < 70) of
        true -> xa_gas_inst_low(Op, Ins);
        false -> case (Op < 120) of
            true -> xa_gas_inst_mid(Op, Ins);
            false -> case (((Op >= 249) andalso (Op =< 260)) orelse
                (Op =:= 264) orelse
                (Op =:= 265) orelse
                ((Op >= 268) andalso (Op =< 272))) of
                true -> xa_gas_avx2_int(Op, Ins);
                false -> xa_gas_inst_high(Op, Ins)
            end
        end
    end.

%% Render a register-to-register sign-extension (8/16/32 -> 64) in Intel-syntax GAS.
xa_gas_movsx_rr(Wty, Rd, Rs) ->
    Dn = xa_reg_name(Rd),
    case Wty of
        32 -> xa_cat5("  movsxd ", Dn, ", ", xa_reg32_name(Rs), "\n");
        16 -> xa_cat5("  movsx ", Dn, ", ", xa_reg16_name(Rs), "\n");
        _ -> xa_cat5("  movsx ", Dn, ", ", xa_reg8_name(Rs), "\n")
    end.

%% Render a 64-bit memory-to-register load instruction line in Intel-syntax GAS.
xa_gas_rm(Pfx, Dst, Base, Disp) ->
    M = xa_gas_mem(Base, Disp),
    xa_cat5(Pfx, xa_reg_name(Dst), ", qword ptr ", M, "\n").

%% Render a base+disp lea instruction line in Intel-syntax GAS.
xa_gas_learm(Dst, Base, Disp) ->
    M = xa_gas_mem(Base, Disp),
    xa_cat5("  lea ", xa_reg_name(Dst), ", ", M, "\n").

%% Render a register/immediate-to-memory store instruction line in Intel-syntax GAS.
xa_gas_mr(Pfx, Base, Disp, Rname) ->
    M = xa_gas_mem(Base, Disp),
    xa_cat5(Pfx, M, ", ", Rname, "\n").

%% Render an indexed SIB memory-to-register load with optional displacement in GAS.
xa_gas_rx_disp(Pfx, Rname, Mid, Base, Idx, Sc, Disp) ->
    M = xa_gas_idxmem_disp(Base, Idx, Sc, Disp),
    xa_cat5(Pfx, Rname, Mid, M, "\n").

%% Render a scalar SSE SIB load `(196|197 xmm base idx disp sc)` as `movsd/movss xmmN, ptr [base + idx*2^sc + disp]`.
xa_gas_xidx(Pfx, Ptr, Ins) ->
    M = xa_gas_idxmem_disp(
        al_nth(2, Ins),
        al_nth(3, Ins),
        al_wrap((1 bsl (al_nth(5, Ins) band 63))),
        al_nth(4, Ins)
    ),
    xa_cat5(Pfx, xa_xmm_name(al_nth(1, Ins)), (", " ++ Ptr), M, "\n").

%% Render a SIB vector move, load `(210 x base idx disp sc kind)` or store `(211 base idx x disp sc kind)`, as
%% movupd / movdqu (xmmword, kinds 0 / 1) or vmovupd / vmovdqu (ymmword, kinds 2 / 3).
xa_gas_vsib(Ins) ->
    StP = (al_car(Ins) =:= 211),
    K = al_nth(6, Ins),
    R = case al_truthy(StP) of
        true -> al_nth(3, Ins);
        false -> al_nth(1, Ins)
    end,
    Rn = case (K >= 2) of
        true -> xa_ymm_name(R);
        false -> xa_xmm_name(R)
    end,
    M = (case (K >= 2) of
    true -> "ymmword ptr ";
    false -> "xmmword ptr "
end ++ xa_gas_idxmem_disp(
    case al_truthy(StP) of
        true -> al_nth(1, Ins);
        false -> al_nth(2, Ins)
    end,
    case al_truthy(StP) of
        true -> al_nth(2, Ins);
        false -> al_nth(3, Ins)
    end,
    al_wrap((1 bsl (al_nth(5, Ins) band 63))),
    al_nth(4, Ins)
)),
    Mn = case K of
        0 -> "  movupd ";
        1 -> "  movdqu ";
        2 -> "  vmovupd ";
        _ -> "  vmovdqu "
    end,
    case al_truthy(StP) of
        true -> xa_cat5(Mn, M, ", ", Rn, "\n");
        false -> xa_cat5(Mn, Rn, ", ", M, "\n")
    end.

%% Render an indexed SIB register-to-memory store with optional displacement in GAS.
xa_gas_xr_disp(Pfx, Base, Idx, Sc, Disp, Rname) ->
    M = xa_gas_idxmem_disp(Base, Idx, Sc, Disp),
    xa_cat5(Pfx, M, ", ", Rname, "\n").

%% Render a zero-extending byte memory load (movzx r64, byte ptr [base+disp]) in GAS.
xa_gas_movzxrm(Dst, Base, Disp) ->
    M = xa_gas_mem(Base, Disp),
    xa_cat5("  movzx ", xa_reg_name(Dst), ", byte ptr ", M, "\n").

%% Render an XMM memory-load instruction line with explicit pointer width in GAS.
xa_gas_xm(Pfx, Ptr, Xmm, Base, Disp) ->
    M = xa_gas_mem(Base, Disp),
    xa_cat5(Pfx, xa_xmm_name(Xmm), (", " ++ Ptr), M, "\n").

%% Render an unaligned 128-bit movdqu XMM load in Intel-syntax GAS.
xa_gas_movdquxm(Xmm, Base, Disp) ->
    xa_gas_xm("  movdqu ", "xmmword ptr ", Xmm, Base, Disp).

%% Render a scalar 64-bit movsd XMM load in Intel-syntax GAS.
xa_gas_movsdxm(Xmm, Base, Disp) ->
    xa_gas_xm("  movsd ", "qword ptr ", Xmm, Base, Disp).

%% Render a two-operand XMM-to-XMM SSE instruction line in Intel-syntax GAS.
xa_gas_xx(Pfx, Xdst, Xsrc) ->
    xa_cat5(Pfx, xa_xmm_name(Xdst), ", ", xa_xmm_name(Xsrc), "\n").

%% Render a YMM memory-load/broadcast AVX instruction line in Intel-syntax GAS.
xa_gas_ym(Pfx, Ptr, Ymm, Base, Disp) ->
    M = xa_gas_mem(Base, Disp),
    xa_cat5(Pfx, xa_ymm_name(Ymm), (", " ++ Ptr), M, "\n").

%% Render a three-operand YMM AVX/AVX2/FMA instruction line in Intel-syntax GAS.
xa_gas_yyy(Pfx, Ydst, Ysrc1, Ysrc2) ->
    xa_cat5(Pfx, xa_ymm_name(Ydst), ", ", xa_ymm_name(Ysrc1), xa_cat3(", ", xa_ymm_name(Ysrc2), "\n")).

%% Render a scalar three-operand VEX instruction with XMM operands in Intel syntax.
xa_gas_xxx(Pfx, Dst, Src1, Src2) ->
    xa_cat5(Pfx, xa_xmm_name(Dst), ", ", xa_xmm_name(Src1), xa_cat3(", ", xa_xmm_name(Src2), "\n")).

%% Packed FMA defaults to YMM for legacy runtime kernels; an explicit zero selects XMM.
% local
xa_gas_packed_fma(Pfx, Ins) ->
    D = al_nth(1, Ins),
    A = al_nth(2, Ins),
    B = al_nth(3, Ins),
    case (al_nth(4, Ins) =:= 0) of
        true -> xa_gas_xxx(Pfx, D, A, B);
        false -> xa_gas_yyy(Pfx, D, A, B)
    end.

%% Render the SIMD forms used by signed dot, scalar negated FMA and F16C conversion.
xa_gas_fpx(Op, Ins) ->
    D = al_nth(1, Ins),
    S = al_nth(2, Ins),
    U = al_nth(3, Ins),
    Pfx = al_nth(al_wrap((Op - 215)), [
    "  vfnmadd231sd ",
    "  vfnmadd231ss ",
    "  pmaddwd ",
    "  punpcklbw ",
    "  punpckhbw ",
    "  psraw ",
    "  shufps ",
    "  packssdw ",
    "  cmpps ",
    "  pandn ",
    "  vcvtph2ps ",
    "  vcvtps2ph "
]),
    case Op of
        AlCase_1 when AlCase_1 =:= 215; AlCase_1 =:= 216 -> xa_gas_xxx(Pfx, D, S, U);
        220 -> xa_cat5(Pfx, xa_xmm_name(D), ", ", al_str(S), "\n");
        AlCase_2 when AlCase_2 =:= 221; AlCase_2 =:= 223; AlCase_2 =:= 226 -> case ((Op =:= 226) andalso (not (U =:= 0))) of
            true -> error("vcvtps2ph requires the RNE immediate 0");
            false -> (Pfx ++ xa_xmm_name(D) ++ ", " ++ xa_xmm_name(S) ++ ", " ++ al_str(U) ++ "\n")
        end;
        _ -> xa_gas_xx(Pfx, D, S)
    end.

%% Format a generic two-operand Intel-syntax GAS ALU instruction line.
% -spec xa_gas_alu_line(string(), string(), string()) -> string().
xa_gas_alu_line(Pfx, Lhs, Rhs) ->
    Head = (Pfx ++ " "),
    Tail = (", " ++ Rhs),
    xa_cat4(Head, Lhs, Tail, "\n").

%% Tail-recursively render an entire normalized IR list into Intel-syntax GAS text.
% -spec xa_emit_gas_loop(list(), xa_ir_str_list()) -> string().
xa_emit_gas_loop(Insts, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> xa_join_rev(Acc);
        false -> xa_emit_gas_loop(al_cdr(Insts), al_cons(xa_gas_inst(al_car(Insts)), Acc))
    end.

%% Emit a complete Linux x86-64 .s assembly file (.text, .data, .bss) for optional GAS cross-checks.
% -spec xa_emit_gas(list(), list(), integer()) -> string().
xa_emit_gas(Codeinsts, Datainsts, Bsssize) ->
    Hdr = ".intel_syntax noprefix\n.text\n.global _start\n",
    Ctxt = xa_emit_gas_loop(xa_x64_compact_tc_stores(xa_norm_insts(Codeinsts)), nil),
    Dhdr = "\n.data\n.p2align 3\n",
    Dtxt = xa_emit_gas_loop(xa_norm_insts(Datainsts), nil),
    Btxt = xa_cat3("\n.bss\n.p2align 3\nxa_bss_base:\n  .zero ", al_str(Bsssize), "\n"),
    xa_cat5(Hdr, Ctxt, Dhdr, Dtxt, Btxt).

%% Size & raw byte encoding for 32-bit `add r32, imm` (`op 266`, sets 32-bit OF/ZF and zero-extends dst).
% -spec xa_add32ri_size(integer(), integer()) -> integer().
xa_add32ri_size(Dst, Imm) ->
    Hi = xa_reg_hi(Dst),
    case al_truthy(xa_i8_fits(Imm)) of
        true -> al_wrap((3 + Hi));
        false -> case (Dst =:= 0) of
            true -> 5;
            false -> al_wrap((6 + Hi))
        end
    end.

xa_enc_add32ri_raw(Dst, Imm, Acc) ->
    D = case (is_number(Dst) andalso (Dst >= 0) andalso (Dst =< 15)) of
        true -> Dst;
        false -> error("add32-ri: reg out of range")
    end,
    Hi = xa_reg_hi(D),
    Mrm = xa_modrm(3, 0, xa_reg_lo(D)),
    case al_truthy(xa_i8_fits(Imm)) of
        true -> case (Hi =:= 0) of
            true -> al_cons(xa_pk3(131, Mrm, Imm), Acc);
            false -> al_cons(xa_pk4(65, 131, Mrm, Imm), Acc)
        end;
        false -> case (D =:= 0) of
            true -> al_cons(xa_pk1_u32(5, xa_chk_i32(Imm, "add32-ri")), Acc);
            false -> case (Hi =:= 0) of
                true -> al_cons(xa_pk2_u32(129, Mrm, xa_chk_i32(Imm, "add32-ri")), Acc);
                false -> al_cons(xa_pk3_u32(65, 129, Mrm, xa_chk_i32(Imm, "add32-ri")), Acc)
            end
        end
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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

