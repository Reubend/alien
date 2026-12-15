% [Alien pure view (erlang) | 247 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_mem_tail_len/2, xa_idx_disp/1, xa_idx_disp_tail_len/2, xa_align8_pad/1, xa_align16_pad/1, xa_align32_pad/1, xa_align64_pad/1, xa_align_op_pad/3, xa_inst_size/2, xa_pushi_size/1, xa_movri_size/2, xa_testri_size/2, xa_testri8_size/1, xa_imm8_or32_size/1, xa_aluri_size/2, xa_shiftri_size/1, xa_alu_rr_opcode/1, xa_alu_ri_ext/1, xa_unary_ext/1, xa_shift_ext/1, xa_alist_get_val/2, xa_lbl_get_val/2, xa_lookup_label/2, xa_push_zeros_raw/2, xa_push_ascii_raw/2, xa_enc_rr_word/3, xa_enc_movrr_raw/3, xa_enc_fence_raw/2, xa_enc_inst_raw/4, xa_enc_avx2_int_raw/3, xa_gas_avx2_int/2, xa_enc_gsbase_raw/3, xa_enc_jmps_raw_to/4, xa_enc_jccs_raw/5, xa_enc_rel5_dst/5, xa_enc_rel5_raw/5, xa_enc_jcc_dst/5, xa_enc_jcc_raw/5, xa_enc_movrr32_raw/3, xa_enc_xorrr32_raw/3, xa_chk_reg16/2, xa_enc_ror32_raw/3, xa_enc_ror64_raw/3, xa_enc_bswap32_raw/2, xa_enc_bswap64_raw/2, xa_enc_memop32_raw/5, xa_enc_memop32_nr/5, xa_chk_shift/1, xa_enc_shiftcl_raw/3, xa_enc_pushpop_raw/3, xa_enc_pushi_raw/2, xa_enc_regff_raw/3, xa_enc_cmovcc_raw/4, xa_enc_imulrri_raw/4, xa_enc_bsf_raw/3, xa_enc_tzcnt_raw/3, xa_enc_bsr_raw/3, xa_enc_pfx_rexw_xr_raw/5, xa_enc_pfx_xmem_raw/6, xa_enc_movdquxm_raw/4, xa_enc_xx_raw/5, xa_chk_u8/2, xa_enc_xxi_raw/6, xa_enc_pfx_0f38_xx_raw/5, xa_enc_pfx_0f3a_xxi_raw/6, xa_enc_0f38_xx_raw/4, xa_enc_0f3a_xxi_raw/5, xa_enc_0f_xx_raw/4, xa_enc_pmovmskb_raw/3, xa_enc_cvttsd2si_raw/3, xa_vex_b1/3, xa_vex_b2_pp/4, xa_vex_b2/2, xa_enc_vex_rrr_pp_raw/9, xa_enc_vex_yyy_pp_raw/8, xa_enc_vex_yyy_raw/7, xa_enc_vex_ymem_pp_raw/7, xa_enc_vex_ymem_raw/6, xa_enc_vex_yy_pp_raw/6, xa_enc_fpx_raw/3, xa_enc_vextractf128_raw/4, xa_enc_alurr_raw/3, xa_enc_ripop_dst/6, xa_enc_ripop_raw/6, xa_enc_movdqu_xrip_dst/5, xa_enc_movdqu_xrip_raw/5, xa_enc_movdqu_xrip_ext/2, xa_enc_movri_raw/3, xa_enc_movri_u32/4, xa_enc_memop_raw/6, xa_enc_mem0_raw/5, xa_enc_mem8_raw/6, xa_enc_mem32_raw/6, xa_enc_popcnt_raw/3, xa_enc_gsop_raw/4, xa_enc_mem_tail0_raw/4, xa_enc_mem_tail8_raw/5, xa_enc_mem_tail32_raw/5, xa_enc_mem_tail_raw/4, xa_enc_lock0f_raw/5, xa_enc_lockxchg_raw/4, xa_enc_movx_rm_raw/5, xa_enc_movzx_idx_disp_raw/6, xa_enc_idxop_disp_raw/8, xa_xidx_size/1, xa_enc_pfx_xidx_raw/8, xa_chk_sib_idx/2, xa_enc_sib_tail_raw/6, xa_enc_vsib_raw/2, xa_enc_setcc_raw/3, xa_enc_movzx_rb_raw/2, xa_enc_mov_mi64_raw/4, xa_enc_mov_mr16_raw/4, xa_enc_movsx_rr_raw/4, xa_enc_mov_gsi64_raw/3, xa_enc_imulrr_raw/3, xa_enc_shiftr_raw/4, xa_enc_unary_raw/3, xa_enc_div32_raw/2, xa_enc_testri_raw/3, xa_enc_testri8_raw/3, xa_enc_aluri_raw/4, xa_pass1_loop/4, xa_pass1_data/4, xa_push_data_u64_raw/2, xa_pass2_raw_loop/5, xa_page_align/1, xa_push_elf_ehdr_phnum_raw/3, xa_push_elf_ehdr_raw/2, xa_elf_code_off/0, xa_elf_air_jit_code_off/0, xa_elf_hdr_pad/2, xa_push_air_jit_note_raw/3, xa_push_elf_phdr_raw/6, xa_abs_val/1, xa_pass1_align_loop/5, xa_can_short_br_p/5, xa_relax_pass1_loop/8, xa_relax_p1_align16/9, xa_relax_p1_align8/9, xa_x64_compact_tc_prefix/3, xa_x64_compact_tc_stores/1, xa_relax_code_chunk/4, xa_emit_elf_core/3, xa_emit_elf_packed/3, xa_stream_new/2, xa_stream_push_rel5/4, xa_stream_enc_rel5/5, xa_stream_push_jcc/4, xa_stream_enc_jcc/5, xa_stream_push_ripop/5, xa_stream_enc_ripop/6, xa_stream_enc_movdqu_xrip/5, xa_pack_pos_acnt/2, xa_can_short_br_pos_p/5, xa_stream_pass1_align_fn/5, xa_build_tbla_map/2, xa_build_tbla_alist/2, xa_apply_evts_nobr/5, xa_stream_add_ir/3, xa_relax_fn_events/8, xa_stream_fn_enc_inst/5, xa_stream_fn_pass2_loop/6, xa_stream_fn_pass2_unaligned/7, xa_align_req_mask/2, xa_stream_fn_pass2/7, xa_stream_add_fn_ir_norm/5, xa_stream_add_fn_ir/3, xa_stream_resolve_rels_rev/5, xa_stream_resolve_rels/5, xa_stream_resolve_chunk/2, xa_stream_resolve_ref/4, xa_stream_resolve_chunk_task/1, xa_stream_collect_vec_tasks/4, xa_stream_tasks_to_vec/1, xa_stream_resolve_par_loop/5, xa_stream_resolve_all/3, xa_stream_resolve_loop/3, xa_rt_bss_buffer_p/1, xa_rt_bss_split/3, xa_rt_bss_bind_labels/3, xa_stream_finish_elf_opts/5, xa_stream_finish_elf_parts/5, xa_stream_finish_jit/3, xa_pk_hex_loop/3, xa_pvec_chunk_hex_loop/7, xa_chunk_to_hex/1, xa_chunks_to_hex_loop/2, xa_chunks_to_hex_safe_loop/3, xa_chunks_to_hex_safe/1, xa_obj_unpack_pk/3, xa_obj_unpack_str/4, xa_obj_unpack_chunks_loop/2, xa_obj_chunks_str/1, xa_obj_dot_lbl_p/1, xa_obj_x64_pass1/4, xa_obj_x64_next_nondot_off/2, xa_obj_x64_mk_sec_syms/5, xa_obj_x64_classify_lbl/5, xa_obj_x64_pass2_code/8, xa_obj_x64_pass2_data/8, xa_obj_x64_str_set/2, xa_obj_x64_index_bss/3, xa_obj_x64_sym_map/2, xa_obj_x64_resolve_globals/3, xa_obj_x64_opt_get/3, xa_obj_x64_apply_sym_names/3, xa_emit_x64_obj_bundle/6, xa_enc_r15op_raw/4, xa_enc_mov_r15i64_raw/3, xa_inst_size_opts/3, xa_enc_inst_raw_opts/6, xa_obj_x64_pass1_opts/5, xa_obj_x64_pass2_code_opts/10, xa_obj_x64_win64_nonvol_p/1, xa_obj_x64_unw_pre_ok_p/1, xa_obj_x64_unw_fp_close/4, xa_obj_x64_unw_drop_allocs/3, xa_obj_x64_unw_chk_cutoff/3, xa_obj_x64_unw_chk_tail_pushes/2, xa_obj_x64_unw_prolog_op_p/1, xa_obj_x64_unw_final/5, xa_obj_x64_unw_emit/6, xa_obj_x64_unw_zero_offs/2, xa_obj_x64_unw_push_op/2, xa_obj_x64_collect_unwind/10, xa_obj_x64_win64_probes/3, xa_obj_x64_win64_probe_expand/2, xa_emit_x64_obj_bundle_opts/6]).

%% Verifies a signed 32-bit relocation fits in `i32`, formatting the label name only on overflow to keep the hot path allocation-free.
% local
% -spec xa_chk_i32_lbl(integer(), any()) -> any().
xa_chk_i32_lbl(N, Lbl) ->
    case ((N >= -2147483648) andalso (N =< 2147483647)) of
        true -> N;
        false -> error(("32-bit immediate/disp/rel out of range: " ++ xa_gas_lbl(Lbl)))
    end.

%% Compute the encoded byte length of ModR/M + optional SIB (rsp/r12) + disp0/8/32 tail.
% -spec xa_mem_tail_len(integer(), integer()) -> integer().
xa_mem_tail_len(Base, Disp) ->
    Bl = (Base band 7),
    Sib = case (Bl =:= 4) of
        true -> 1;
        false -> 0
    end,
    case ((Disp =:= 0) andalso (not (Bl =:= 5))) of
        true -> al_wrap((1 + Sib));
        false -> case ((Disp >= -128) andalso (Disp =< 127)) of
            true -> al_wrap((2 + Sib));
            false -> al_wrap((5 + Sib))
        end
    end.

%% Extract the optional 5th-element displacement from an indexed SIB IR instruction (default 0).
% -spec xa_idx_disp(list()) -> integer().
xa_idx_disp(Ins) ->
    T4 = al_cdr(al_cdr(al_cdr(al_cdr(Ins)))),
    case (is_list(T4) andalso T4 =/= []) of
        true -> al_car(T4);
        false -> 0
    end.

%% Compute ModR/M + SIB + disp0/8/32 tail length for indexed SIB instructions (handling rbp/r13 disp0).
% -spec xa_idx_disp_tail_len(integer(), integer()) -> integer().
xa_idx_disp_tail_len(Base, Disp) ->
    Bl = (Base band 7),
    case ((Disp =:= 0) andalso (not (Bl =:= 5))) of
        true -> 2;
        false -> case ((Disp >= -128) andalso (Disp =< 127)) of
            true -> 3;
            false -> 6
        end
    end.

%% Compute bytes (0..7) needed to align an offset or vaddr up to an 8-byte boundary.
% -spec xa_align8_pad(integer()) -> integer().
xa_align8_pad(N) ->
    (al_wrap((0 - N)) band 7).

%% Compute bytes (0..15) needed to align an offset or vaddr up to a 16-byte boundary.
% -spec xa_align16_pad(integer()) -> integer().
xa_align16_pad(N) ->
    (al_wrap((0 - N)) band 15).

%% Compute bytes (0..31) needed to align an offset up to a 32-byte boundary.
% -spec xa_align32_pad(integer()) -> integer().
xa_align32_pad(N) ->
    (al_wrap((0 - N)) band 31).

%% Compute bytes (0..63) needed to align an offset up to a 64-byte L1I/op-cache line boundary.
% -spec xa_align64_pad(integer()) -> integer().
xa_align64_pad(N) ->
    (al_wrap((0 - N)) band 63).

%% Padding of an `align32` (191) or `align64` (267): explicit byte count `(op n)` from a relaxer, else pad of pos.
% -spec xa_align_op_pad(any(), integer(), integer()) -> integer().
xa_align_op_pad(Ins, Pos, Mask) ->
    case al_pairp(al_cdr(Ins)) of
        true -> al_nth(1, Ins);
        false -> (al_wrap((0 - Pos)) band Mask)
    end.

%% Return exact encoded x86-64 machine-code byte length of any IR instruction (must match xa-enc-inst-raw).
xa_inst_size(Ins, Pos) ->
    case al_car(Ins) of
        0 -> 0;
        AlCase_1 when AlCase_1 =:= 2; AlCase_1 =:= 14; AlCase_1 =:= 261 -> al_wrap((2 + xa_mem_tail_len(al_nth(2, Ins), al_nth(3, Ins))));
        AlCase_2 when AlCase_2 =:= 3; AlCase_2 =:= 39 -> al_wrap((2 + xa_mem_tail_len(al_nth(1, Ins), al_nth(2, Ins))));
        135 -> al_wrap((case ((al_nth(1, Ins) >= 8) orelse (al_nth(2, Ins) >= 8)) of
    true -> 2;
    false -> 1
end + xa_mem_tail_len(al_nth(2, Ins), al_nth(3, Ins))));
        136 -> al_wrap((case ((al_nth(3, Ins) >= 8) orelse (al_nth(1, Ins) >= 8)) of
    true -> 2;
    false -> 1
end + xa_mem_tail_len(al_nth(1, Ins), al_nth(2, Ins))));
        137 -> case (al_nth(1, Ins) >= 8) of
            true -> 4;
            false -> 3
        end;
        AlCase_3 when AlCase_3 =:= 183; AlCase_3 =:= 263 -> 4;
        138 -> case (al_nth(1, Ins) >= 8) of
            true -> 3;
            false -> 2
        end;
        207 -> 3;
        4 -> xa_movri_size(al_nth(1, Ins), al_nth(2, Ins));
        5 -> 6;
        AlCase_4 when AlCase_4 =:= 6; AlCase_4 =:= 8; AlCase_4 =:= 52; AlCase_4 =:= 53; AlCase_4 =:= 54; AlCase_4 =:= 68; AlCase_4 =:= 75; AlCase_4 =:= 228; AlCase_4 =:= 231; AlCase_4 =:= 233; AlCase_4 =:= 234; AlCase_4 =:= 243 -> 2;
        AlCase_5 when AlCase_5 =:= 7; AlCase_5 =:= 9; AlCase_5 =:= 69; AlCase_5 =:= 79; AlCase_5 =:= 80; AlCase_5 =:= 92; AlCase_5 =:= 93 -> 5;
        AlCase_6 when AlCase_6 =:= 10; AlCase_6 =:= 11; AlCase_6 =:= 12; AlCase_6 =:= 31; AlCase_6 =:= 32; AlCase_6 =:= 33 -> xa_aluri_size(al_nth(1, Ins), al_nth(2, Ins));
        266 -> xa_add32ri_size(al_nth(1, Ins), al_nth(2, Ins));
        13 -> xa_testri_size(al_nth(1, Ins), al_nth(2, Ins));
        AlCase_7 when AlCase_7 =:= 15; AlCase_7 =:= 16; AlCase_7 =:= 17 -> 7;
        AlCase_8 when AlCase_8 =:= 18; AlCase_8 =:= 19 -> al_wrap((1 + xa_reg_hi(al_nth(1, Ins))));
        20 -> xa_pushi_size(al_nth(1, Ins));
        AlCase_9 when AlCase_9 =:= 21; AlCase_9 =:= 227; AlCase_9 =:= 229; AlCase_9 =:= 230; AlCase_9 =:= 232; AlCase_9 =:= 237 -> 1;
        AlCase_10 when AlCase_10 =:= 34; AlCase_10 =:= 35; AlCase_10 =:= 36 -> xa_shiftri_size(al_nth(2, Ins));
        AlCase_11 when AlCase_11 =:= 37; AlCase_11 =:= 76; AlCase_11 =:= 78; AlCase_11 =:= 139; AlCase_11 =:= 235; AlCase_11 =:= 236 -> 4;
        189 -> 5;
        AlCase_12 when AlCase_12 =:= 38; AlCase_12 =:= 143; AlCase_12 =:= 245 -> al_wrap((3 + xa_mem_tail_len(al_nth(2, Ins), al_nth(3, Ins))));
        AlCase_13 when AlCase_13 =:= 40; AlCase_13 =:= 246 -> al_wrap((3 + xa_idx_disp_tail_len(al_nth(2, Ins), xa_idx_disp(Ins))));
        AlCase_14 when AlCase_14 =:= 41; AlCase_14 =:= 43; AlCase_14 =:= 45; AlCase_14 =:= 188; AlCase_14 =:= 190; AlCase_14 =:= 248 -> al_wrap((2 + xa_idx_disp_tail_len(al_nth(1, Ins), xa_idx_disp(Ins))));
        AlCase_15 when AlCase_15 =:= 42; AlCase_15 =:= 44; AlCase_15 =:= 187; AlCase_15 =:= 247 -> al_wrap((2 + xa_idx_disp_tail_len(al_nth(2, Ins), xa_idx_disp(Ins))));
        AlCase_16 when AlCase_16 =:= 196; AlCase_16 =:= 197; AlCase_16 =:= 210; AlCase_16 =:= 211 -> xa_xidx_size(Ins);
        AlCase_17 when AlCase_17 =:= 215; AlCase_17 =:= 216; AlCase_17 =:= 225 -> 5;
        226 -> 6;
        AlCase_18 when AlCase_18 =:= 217; AlCase_18 =:= 218; AlCase_18 =:= 219; AlCase_18 =:= 222; AlCase_18 =:= 224; AlCase_18 =:= 221; AlCase_18 =:= 223 -> case ((al_nth(1, Ins) >= 8) orelse (al_nth(2, Ins) >= 8)) of
            true -> 5;
            false -> 4
        end;
        220 -> case (al_nth(1, Ins) >= 8) of
            true -> 6;
            false -> 5
        end;
        AlCase_19 when AlCase_19 =:= 46; AlCase_19 =:= 47 -> 8;
        48 -> al_len(al_nth(1, Ins));
        49 -> al_nth(1, Ins);
        50 -> xa_align8_pad(Pos);
        51 -> xa_align16_pad(Pos);
        191 -> xa_align_op_pad(Ins, Pos, 31);
        267 -> xa_align_op_pad(Ins, Pos, 63);
        AlCase_20 when AlCase_20 =:= 59; AlCase_20 =:= 60 -> al_wrap((2 + xa_reg_hi(al_nth(1, Ins))));
        AlCase_21 when AlCase_21 =:= 70; AlCase_21 =:= 71 -> 9;
        AlCase_22 when AlCase_22 =:= 72; AlCase_22 =:= 74 -> al_wrap((4 + xa_mem_tail_len(al_nth(1, Ins), al_nth(2, Ins))));
        73 -> al_wrap((3 + xa_mem_tail_len(al_nth(1, Ins), al_nth(2, Ins))));
        77 -> xa_imm8_or32_size(al_nth(3, Ins));
        AlCase_23 when AlCase_23 =:= 82; AlCase_23 =:= 83; AlCase_23 =:= 84; AlCase_23 =:= 85; AlCase_23 =:= 86; AlCase_23 =:= 87; AlCase_23 =:= 88; AlCase_23 =:= 89; AlCase_23 =:= 90; AlCase_23 =:= 91; AlCase_23 =:= 94; AlCase_23 =:= 99; AlCase_23 =:= 100; AlCase_23 =:= 101; AlCase_23 =:= 102; AlCase_23 =:= 116; AlCase_23 =:= 117; AlCase_23 =:= 118; AlCase_23 =:= 119; AlCase_23 =:= 168 -> case ((al_nth(1, Ins) >= 8) orelse (al_nth(2, Ins) >= 8)) of
            true -> 5;
            false -> 4
        end;
        AlCase_24 when AlCase_24 =:= 81; AlCase_24 =:= 95; AlCase_24 =:= 97; AlCase_24 =:= 114 -> Tl = xa_mem_tail_len(al_nth(2, Ins), al_nth(3, Ins)),
        case ((al_nth(1, Ins) >= 8) orelse (al_nth(2, Ins) >= 8)) of
            true -> al_wrap((4 + Tl));
            false -> al_wrap((3 + Tl))
        end;
        AlCase_25 when AlCase_25 =:= 96; AlCase_25 =:= 98; AlCase_25 =:= 115; AlCase_25 =:= 151 -> Tl_1 = xa_mem_tail_len(al_nth(1, Ins), al_nth(2, Ins)),
        case ((al_nth(1, Ins) >= 8) orelse (al_nth(3, Ins) >= 8)) of
            true -> al_wrap((4 + Tl_1));
            false -> al_wrap((3 + Tl_1))
        end;
        103 -> 2;
        AlCase_26 when AlCase_26 =:= 104; AlCase_26 =:= 105; AlCase_26 =:= 186 -> 3;
        AlCase_27 when AlCase_27 =:= 106; AlCase_27 =:= 111; AlCase_27 =:= 121; AlCase_27 =:= 126; AlCase_27 =:= 127; AlCase_27 =:= 134 -> al_wrap((4 + xa_mem_tail_len(al_nth(2, Ins), al_nth(3, Ins))));
        AlCase_28 when AlCase_28 =:= 107; AlCase_28 =:= 122; AlCase_28 =:= 128 -> al_wrap((4 + xa_mem_tail_len(al_nth(1, Ins), al_nth(2, Ins))));
        AlCase_29 when AlCase_29 =:= 108; AlCase_29 =:= 109; AlCase_29 =:= 110; AlCase_29 =:= 113; AlCase_29 =:= 123; AlCase_29 =:= 124; AlCase_29 =:= 125; AlCase_29 =:= 129; AlCase_29 =:= 130; AlCase_29 =:= 131; AlCase_29 =:= 132; AlCase_29 =:= 133; AlCase_29 =:= 161; AlCase_29 =:= 162 -> 5;
        AlCase_30 when AlCase_30 =:= 112; AlCase_30 =:= 253; AlCase_30 =:= 254; AlCase_30 =:= 255; AlCase_30 =:= 257; AlCase_30 =:= 258; AlCase_30 =:= 264; AlCase_30 =:= 270 -> 6;
        265 -> 7;
        120 -> al_wrap((2 + xa_idx_disp_tail_len(al_nth(2, Ins), xa_idx_disp(Ins))));
        140 -> case (al_nth(2, Ins) >= 4) of
            true -> 4;
            false -> 3
        end;
        141 -> case (al_nth(1, Ins) >= 4) of
            true -> 4;
            false -> 3
        end;
        142 -> al_wrap((6 + xa_mem_tail_len(al_nth(1, Ins), al_nth(2, Ins))));
        144 -> al_wrap((case ((al_nth(1, Ins) >= 8) orelse (al_nth(3, Ins) >= 8)) of
    true -> 3;
    false -> 2
end + xa_mem_tail_len(al_nth(1, Ins), al_nth(2, Ins))));
        145 -> case (al_nth(1, Ins) =:= 32) of
            true -> 3;
            false -> 4
        end;
        148 -> al_wrap((2 + xa_idx_disp_tail_len(al_nth(2, Ins), al_nth(5, Ins))));
        150 -> 13;
        AlCase_31 when AlCase_31 =:= 152; AlCase_31 =:= 153; AlCase_31 =:= 154; AlCase_31 =:= 158; AlCase_31 =:= 159; AlCase_31 =:= 160; AlCase_31 =:= 179; AlCase_31 =:= 181; AlCase_31 =:= 184; AlCase_31 =:= 185; AlCase_31 =:= 192; AlCase_31 =:= 193; AlCase_31 =:= 194; AlCase_31 =:= 195; AlCase_31 =:= 199; AlCase_31 =:= 201; AlCase_31 =:= 203; AlCase_31 =:= 204; AlCase_31 =:= 205; AlCase_31 =:= 206; AlCase_31 =:= 208; AlCase_31 =:= 209; AlCase_31 =:= 240; AlCase_31 =:= 241; AlCase_31 =:= 242 -> case ((al_nth(1, Ins) >= 8) orelse (al_nth(2, Ins) >= 8)) of
            true -> 5;
            false -> 4
        end;
        180 -> case (al_nth(1, Ins) >= 8) of
            true -> 9;
            false -> 8
        end;
        AlCase_32 when AlCase_32 =:= 164; AlCase_32 =:= 165; AlCase_32 =:= 166; AlCase_32 =:= 167; AlCase_32 =:= 172; AlCase_32 =:= 173; AlCase_32 =:= 174; AlCase_32 =:= 175; AlCase_32 =:= 176; AlCase_32 =:= 177; AlCase_32 =:= 178; AlCase_32 =:= 212; AlCase_32 =:= 213; AlCase_32 =:= 214; AlCase_32 =:= 249; AlCase_32 =:= 250; AlCase_32 =:= 251; AlCase_32 =:= 252; AlCase_32 =:= 256; AlCase_32 =:= 259; AlCase_32 =:= 260; AlCase_32 =:= 268; AlCase_32 =:= 269; AlCase_32 =:= 271; AlCase_32 =:= 272 -> 5;
        AlCase_33 when AlCase_33 =:= 169; AlCase_33 =:= 170; AlCase_33 =:= 198; AlCase_33 =:= 200; AlCase_33 =:= 202 -> case ((al_nth(1, Ins) >= 8) orelse (al_nth(2, Ins) >= 8)) of
            true -> 4;
            false -> 3
        end;
        171 -> al_wrap((4 + xa_mem_tail_len(al_nth(2, Ins), al_nth(3, Ins))));
        AlCase_34 when AlCase_34 =:= 155; AlCase_34 =:= 156; AlCase_34 =:= 239 -> case ((al_nth(1, Ins) >= 8) orelse (al_nth(2, Ins) >= 8)) of
            true -> 6;
            false -> 5
        end;
        AlCase_35 when AlCase_35 =:= 157; AlCase_35 =:= 262 -> case ((al_nth(1, Ins) >= 8) orelse (al_nth(2, Ins) >= 8)) of
            true -> 7;
            false -> 6
        end;
        163 -> case ((al_nth(1, Ins) >= 8) orelse (al_nth(2, Ins) >= 8)) of
            true -> 3;
            false -> 2
        end;
        238 -> case (al_nth(1, Ins) >= 8) of
            true -> 3;
            false -> 2
        end;
        AlCase_36 when AlCase_36 =:= 1; AlCase_36 =:= 22; AlCase_36 =:= 23; AlCase_36 =:= 24; AlCase_36 =:= 25; AlCase_36 =:= 26; AlCase_36 =:= 27; AlCase_36 =:= 28; AlCase_36 =:= 29; AlCase_36 =:= 30; AlCase_36 =:= 55; AlCase_36 =:= 56; AlCase_36 =:= 57; AlCase_36 =:= 58; AlCase_36 =:= 61; AlCase_36 =:= 62; AlCase_36 =:= 63; AlCase_36 =:= 64; AlCase_36 =:= 65; AlCase_36 =:= 66; AlCase_36 =:= 67; AlCase_36 =:= 182; AlCase_36 =:= 244 -> 3;
        _ -> xa_x64_mir_unknown_err(al_car(Ins))
    end.

%% Return encoded byte size of push imm (2 bytes for i8, 5 bytes for i32).
xa_pushi_size(Imm) ->
    case al_truthy(xa_i8_fits(Imm)) of
        true -> 2;
        false -> 5
    end.

%% Return exact byte size of mov-ri: 5/6 (u32 zero-ext), 7 (sign-ext i32), or 10 (full movabs i64).
xa_movri_size(Dst, Imm) ->
    case al_truthy(xa_u32_fits(Imm)) of
        true -> al_wrap((5 + xa_reg_hi(Dst)));
        false -> case al_truthy(xa_i32_fits(Imm)) of
            true -> 7;
            false -> 10
        end
    end.

%% Return exact byte size of test-ri: compact 8-bit test for 0..127, else 7-byte REX.W test imm32.
xa_testri_size(Dst, Imm) ->
    case ((Imm >= 0) andalso (Imm =< 127)) of
        true -> xa_testri8_size(Dst);
        false -> 7
    end.

%% Return exact byte size of compact 8-bit test r8, imm8 (2 for al, 3 for cl/dl/bl, 4 with REX).
xa_testri8_size(Dst) ->
    case (Dst =:= 0) of
        true -> 2;
        false -> case (Dst =< 3) of
            true -> 3;
            false -> 4
        end
    end.

%% Size immediate encodings with ModR/M and either a sign-extended byte or a full imm32.
xa_imm8_or32_size(Imm) ->
    case al_truthy(xa_i8_fits(Imm)) of
        true -> 4;
        false -> 7
    end.

%% Wide immediates targeting RAX can use the accumulator opcode without a ModR/M byte.
xa_aluri_size(Dst, Imm) ->
    case al_truthy(xa_i8_fits(Imm)) of
        true -> 4;
        false -> case (Dst =:= 0) of
            true -> 6;
            false -> 7
        end
    end.

%% x86 has an implicit-one immediate shift encoding that omits the count byte.
xa_shiftri_size(Cnt) ->
    case (Cnt =:= 1) of
        true -> 3;
        false -> 4
    end.

%% Map register-register ALU/compare/test IR opcodes to their primary x86-64 opcode byte.
xa_alu_rr_opcode(Op) ->
    case Op of
        23 -> 1;
        25 -> 9;
        29 -> 17;
        30 -> 25;
        26 -> 33;
        24 -> 41;
        27 -> 49;
        22 -> 57;
        28 -> 133;
        _ -> 137
    end.

%% Map register-immediate ALU IR opcodes to their ModR/M /reg opcode extension (0..7).
xa_alu_ri_ext(Op) ->
    case Op of
        11 -> 0;
        32 -> 1;
        31 -> 4;
        12 -> 5;
        33 -> 6;
        _ -> 7
    end.

%% Map unary/wide-mul/div IR opcodes (61..66) to their 0xF7 ModR/M /reg extension (2..7).
xa_unary_ext(Op) ->
    case Op of
        62 -> 2;
        61 -> 3;
        63 -> 4;
        64 -> 5;
        65 -> 6;
        _ -> 7
    end.

%% Map shift IR opcodes (shl/shr/sar) to their 0xC1/0xD3 ModR/M /reg extension (4/5/7).
xa_shift_ext(Op) ->
    case Op of
        34 -> 4;
        35 -> 5;
        _ -> 7
    end.

%% Linearly looks up a key in a small `(key . val)` alist (returning `nil` if absent) so small functions avoid hash-map allocation.
xa_alist_get_val(K, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            E = al_car(Xs),
            case (al_car(E) =:= K) of
                true -> al_cdr(E);
                false -> xa_alist_get_val(K, al_cdr(Xs))
            end
    end.

%% Looks up a label in a polymorphic table (`nil`, small alist, or hash map), returning its bound value or `nil`.
xa_lbl_get_val(Lbl, Tbl) ->
    case (Tbl =:= nil orelse Tbl =:= []) of
        true -> nil;
        false -> case (is_list(Tbl) andalso Tbl =/= []) of
            true -> xa_alist_get_val(Lbl, Tbl);
            false -> maps:get(Lbl, Tbl, nil)
        end
    end.

%% Resolve a label's virtual address from the symbol table or abort on an undefined label.
xa_lookup_label(Lbl, Tbl) ->
    Dst = xa_lbl_get_val(Lbl, Tbl),
    case (Dst =:= nil orelse Dst =:= []) of
        true -> error(("Unknown x86 label: " ++ xa_gas_lbl(Lbl)));
        false -> Dst
    end.

%% Represent cnt zero-padding bytes compactly as a negative integer run-length chunk.
xa_push_zeros_raw(Cnt, Acc) ->
    case (Cnt =< 0) of
        true -> Acc;
        false -> al_cons(al_wrap((0 - Cnt)), Acc)
    end.

%% Push a non-empty raw byte string directly onto the packed machine-code chunk list.
xa_push_ascii_raw(S, Acc) ->
    case (al_len(S) =:= 0) of
        true -> Acc;
        false -> al_cons(S, Acc)
    end.

%% Pack a REX.W register-register encoding directly, without dispatching each REX and ModR/M field separately.
% -spec xa_enc_rr_word(integer(), integer(), integer()) -> integer().
xa_enc_rr_word(Opc, Dst, Src) ->
    (216172782126366792 bor (case (Src >= 8) of
    true -> 4;
    false -> 0
end bor (case (Dst >= 8) of
    true -> 1;
    false -> 0
end bor (al_wrap((Opc bsl 8)) bor (al_wrap(((Src band 7) bsl 19)) bor al_wrap(((Dst band 7) bsl 16))))))).

%% Encode 64-bit register-to-register mov (REX.W 0x89 ModRM) into a packed 3-byte chunk.
xa_enc_movrr_raw(Dst, Src, Acc) ->
    al_cons(xa_enc_rr_word(137, Dst, Src), Acc).

%% Encodes low opcodes (moves, branches, ALU and indexed memory ops) into packed byte chunks.
% local
xa_enc_inst_raw_low(Ins, Vaddr, Lbls, Acc) ->
    Op = al_car(Ins),
    case Op of
        0 -> Acc;
        1 -> xa_enc_movrr_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        2 -> xa_enc_memop_raw(1, 139, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        3 -> xa_enc_memop_raw(1, 137, al_nth(3, Ins), al_nth(1, Ins), al_nth(2, Ins), Acc);
        4 -> xa_enc_movri_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        5 -> xa_enc_jcc_raw(al_nth(1, Ins), al_nth(2, Ins), Vaddr, Lbls, Acc);
        6 -> xa_enc_jccs_raw(al_nth(1, Ins), al_nth(2, Ins), Vaddr, Lbls, Acc);
        7 -> xa_enc_rel5_raw(233, al_nth(1, Ins), Vaddr, Lbls, Acc);
        8 -> xa_enc_jmps_raw_to(al_nth(1, Ins), Vaddr, Lbls, Acc);
        9 -> xa_enc_rel5_raw(232, al_nth(1, Ins), Vaddr, Lbls, Acc);
        AlCase_1 when AlCase_1 =:= 10; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33 -> xa_enc_aluri_raw(Op, al_nth(1, Ins), al_nth(2, Ins), Acc);
        13 -> xa_enc_testri_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        14 -> xa_enc_memop_raw(1, 141, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        15 -> xa_enc_ripop_raw(141, al_nth(1, Ins), al_nth(2, Ins), Vaddr, Lbls, Acc);
        16 -> xa_enc_ripop_raw(139, al_nth(1, Ins), al_nth(2, Ins), Vaddr, Lbls, Acc);
        17 -> xa_enc_ripop_raw(137, al_nth(2, Ins), al_nth(1, Ins), Vaddr, Lbls, Acc);
        18 -> xa_enc_pushpop_raw(80, al_nth(1, Ins), Acc);
        19 -> xa_enc_pushpop_raw(88, al_nth(1, Ins), Acc);
        20 -> xa_enc_pushi_raw(al_nth(1, Ins), Acc);
        21 -> al_cons(xa_pk1(195), Acc);
        AlCase_2 when AlCase_2 =:= 22; AlCase_2 =:= 23; AlCase_2 =:= 24; AlCase_2 =:= 25; AlCase_2 =:= 26; AlCase_2 =:= 27; AlCase_2 =:= 28; AlCase_2 =:= 29; AlCase_2 =:= 30 -> xa_enc_alurr_raw(Ins, Op, Acc);
        AlCase_3 when AlCase_3 =:= 34; AlCase_3 =:= 35; AlCase_3 =:= 36 -> xa_enc_shiftr_raw(Op, al_nth(1, Ins), al_nth(2, Ins), Acc);
        37 -> xa_enc_imulrr_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        38 -> xa_enc_movx_rm_raw(182, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        39 -> xa_enc_memop_raw(0, 136, al_nth(3, Ins), al_nth(1, Ins), al_nth(2, Ins), Acc);
        40 -> xa_enc_movzx_idx_disp_raw(
            182,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins),
            xa_idx_disp(Ins),
            Acc
        );
        41 -> xa_enc_idxop_disp_raw(
            0,
            136,
            al_nth(3, Ins),
            al_nth(1, Ins),
            al_nth(2, Ins),
            0,
            xa_idx_disp(Ins),
            Acc
        );
        42 -> xa_enc_idxop_disp_raw(
            0,
            139,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins),
            2,
            xa_idx_disp(Ins),
            Acc
        );
        43 -> xa_enc_idxop_disp_raw(
            0,
            137,
            al_nth(3, Ins),
            al_nth(1, Ins),
            al_nth(2, Ins),
            2,
            xa_idx_disp(Ins),
            Acc
        );
        44 -> xa_enc_idxop_disp_raw(
            1,
            139,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins),
            3,
            xa_idx_disp(Ins),
            Acc
        );
        45 -> xa_enc_idxop_disp_raw(
            1,
            137,
            al_nth(3, Ins),
            al_nth(1, Ins),
            al_nth(2, Ins),
            3,
            xa_idx_disp(Ins),
            Acc
        );
        46 -> xa_push_u64_raw(al_nth(1, Ins), Acc);
        47 -> xa_push_u64_raw(xa_lookup_label(al_nth(1, Ins), Lbls), Acc);
        48 -> xa_push_ascii_raw(al_nth(1, Ins), Acc);
        49 -> xa_push_zeros_raw(al_nth(1, Ins), Acc);
        50 -> xa_push_zeros_raw(xa_align8_pad(Vaddr), Acc);
        51 -> xa_push_nops_raw(xa_align16_pad(Vaddr), Acc);
        52 -> al_cons(xa_pk2(72, 153), Acc);
        53 -> al_cons(xa_pk2(15, 5), Acc);
        54 -> al_cons(xa_pk2(243, 164), Acc);
        55 -> al_cons(xa_pk3(243, 72, 165), Acc);
        56 -> xa_enc_movrr32_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        57 -> xa_enc_shiftcl_raw(4, al_nth(1, Ins), Acc);
        58 -> xa_enc_shiftcl_raw(5, al_nth(1, Ins), Acc);
        59 -> xa_enc_regff_raw(2, al_nth(1, Ins), Acc);
        60 -> xa_enc_regff_raw(4, al_nth(1, Ins), Acc);
        67 -> xa_enc_shiftcl_raw(7, al_nth(1, Ins), Acc);
        68 -> al_cons(xa_pk2(15, 49), Acc);
        69 -> xa_enc_popcnt_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        70 -> xa_enc_gsop_raw(139, al_nth(1, Ins), al_nth(2, Ins), Acc);
        71 -> xa_enc_gsop_raw(137, al_nth(2, Ins), al_nth(1, Ins), Acc);
        72 -> xa_enc_lock0f_raw(193, al_nth(3, Ins), al_nth(1, Ins), al_nth(2, Ins), Acc);
        73 -> xa_enc_lockxchg_raw(al_nth(3, Ins), al_nth(1, Ins), al_nth(2, Ins), Acc);
        74 -> xa_enc_lock0f_raw(177, al_nth(3, Ins), al_nth(1, Ins), al_nth(2, Ins), Acc);
        75 -> al_cons(xa_pk2(243, 144), Acc);
        76 -> xa_enc_cmovcc_raw(al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        77 -> xa_enc_imulrri_raw(al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        78 -> xa_enc_bsf_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        79 -> xa_enc_pfx_rexw_xr_raw(102, 110, al_nth(1, Ins), al_nth(2, Ins), Acc);
        AlCase_4 when AlCase_4 =:= 61; AlCase_4 =:= 62; AlCase_4 =:= 63; AlCase_4 =:= 64; AlCase_4 =:= 65; AlCase_4 =:= 66 -> xa_enc_unary_raw(Op, al_nth(1, Ins), Acc);
        _ -> xa_x64_mir_unknown_err(Op)
    end.

%% Encodes mid opcodes (GS, locks, SSE2 scalar, VEX and indexed ops) into packed byte chunks.
% local
xa_enc_inst_raw_mid(Ins, Vaddr, Lbls, Acc) ->
    Op = al_car(Ins),
    case Op of
        80 -> xa_enc_pfx_rexw_xr_raw(102, 126, al_nth(2, Ins), al_nth(1, Ins), Acc);
        81 -> xa_enc_movdquxm_raw(al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        AlCase_1 when AlCase_1 =:= 82; AlCase_1 =:= 83; AlCase_1 =:= 85; AlCase_1 =:= 91; AlCase_1 =:= 99; AlCase_1 =:= 100; AlCase_1 =:= 101; AlCase_1 =:= 102 -> xa_enc_xx_raw(
            102,
            case Op of
                82 -> 116;
                83 -> 235;
                85 -> 108;
                91 -> 46;
                99 -> 88;
                100 -> 89;
                101 -> 20;
                _ -> 21
            end,
            al_nth(1, Ins),
            al_nth(2, Ins),
            Acc
        );
        84 -> xa_enc_pmovmskb_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        AlCase_2 when AlCase_2 =:= 86; AlCase_2 =:= 87; AlCase_2 =:= 88; AlCase_2 =:= 89; AlCase_2 =:= 90; AlCase_2 =:= 94; AlCase_2 =:= 117 -> xa_enc_xx_raw(
            242,
            case Op of
                86 -> 88;
                87 -> 92;
                88 -> 89;
                89 -> 94;
                90 -> 81;
                94 -> 16;
                _ -> 90
            end,
            al_nth(1, Ins),
            al_nth(2, Ins),
            Acc
        );
        92 -> xa_enc_pfx_rexw_xr_raw(242, 42, al_nth(1, Ins), al_nth(2, Ins), Acc);
        93 -> xa_enc_cvttsd2si_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        AlCase_3 when AlCase_3 =:= 95; AlCase_3 =:= 97; AlCase_3 =:= 114 -> xa_enc_pfx_xmem_raw(
            case Op of
                95 -> 242;
                97 -> 102;
                _ -> 243
            end,
            16,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins),
            Acc
        );
        AlCase_4 when AlCase_4 =:= 96; AlCase_4 =:= 98; AlCase_4 =:= 115 -> xa_enc_pfx_xmem_raw(
            case Op of
                96 -> 242;
                98 -> 102;
                _ -> 243
            end,
            17,
            al_nth(3, Ins),
            al_nth(1, Ins),
            al_nth(2, Ins),
            Acc
        );
        103 -> al_cons(xa_pk2(15, 162), Acc);
        104 -> al_cons(xa_pk3(15, 1, 208), Acc);
        105 -> al_cons(xa_pk3(197, 248, 119), Acc);
        106 -> xa_enc_vex_ymem_raw(1, 16, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        107 -> xa_enc_vex_ymem_raw(1, 17, al_nth(3, Ins), al_nth(1, Ins), al_nth(2, Ins), Acc);
        AlCase_5 when AlCase_5 =:= 108; AlCase_5 =:= 109; AlCase_5 =:= 113 -> xa_enc_vex_yyy_raw(
            1,
            0,
            case Op of
                108 -> 88;
                109 -> 89;
                _ -> 239
            end,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins),
            Acc
        );
        110 -> xa_enc_vex_rrr_pp_raw(
            2,
            1,
            1,
            case (al_nth(4, Ins) =:= 0) of
                true -> 0;
                false -> 1
            end,
            184,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins),
            Acc
        );
        111 -> xa_enc_vex_ymem_raw(2, 25, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        112 -> xa_enc_vextractf128_raw(al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        AlCase_6 when AlCase_6 =:= 116; AlCase_6 =:= 118; AlCase_6 =:= 119 -> xa_enc_xx_raw(
            243,
            case Op of
                116 -> 90;
                118 -> 88;
                _ -> 89
            end,
            al_nth(1, Ins),
            al_nth(2, Ins),
            Acc
        );
        120 -> xa_enc_idxop_disp_raw(
            1,
            99,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins),
            2,
            xa_idx_disp(Ins),
            Acc
        );
        121 -> xa_enc_vex_ymem_pp_raw(1, 0, 16, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        122 -> xa_enc_vex_ymem_pp_raw(1, 0, 17, al_nth(3, Ins), al_nth(1, Ins), al_nth(2, Ins), Acc);
        123 -> xa_enc_vex_yyy_pp_raw(1, 0, 0, 88, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        124 -> xa_enc_vex_yyy_pp_raw(1, 0, 0, 89, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        125 -> xa_enc_vex_rrr_pp_raw(
            2,
            1,
            0,
            case (al_nth(4, Ins) =:= 0) of
                true -> 0;
                false -> 1
            end,
            184,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins),
            Acc
        );
        126 -> xa_enc_vex_ymem_pp_raw(2, 1, 24, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        127 -> xa_enc_vex_ymem_pp_raw(1, 2, 111, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        128 -> xa_enc_vex_ymem_pp_raw(1, 2, 127, al_nth(3, Ins), al_nth(1, Ins), al_nth(2, Ins), Acc);
        129 -> xa_enc_vex_yyy_pp_raw(1, 1, 0, 254, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        _ -> xa_x64_mir_unknown_err(Op)
    end.

%% Encodes high opcodes (32-bit, AVX, SHA-NI and GS-base ops) into packed byte chunks.
% local
xa_enc_inst_raw_high(Ins, Vaddr, Lbls, Acc) ->
    Op = al_car(Ins),
    case Op of
        135 -> xa_enc_memop32_raw(139, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        261 -> xa_enc_memop_raw(1, 99, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        263 -> B = al_nth(1, Ins),
        K = al_nth(2, Ins),
        al_cons(xa_pk4(xa_rex(1, xa_reg_hi(K), 0, xa_reg_hi(B)), 15, 163, xa_modrm(3, xa_reg_lo(K), xa_reg_lo(B))), Acc);
        266 -> xa_enc_add32ri_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        136 -> xa_enc_memop32_raw(137, al_nth(3, Ins), al_nth(1, Ins), al_nth(2, Ins), Acc);
        137 -> xa_enc_ror32_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        183 -> xa_enc_ror64_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        182 -> error("xa-enc-inst-raw: op 182 is the Win64 page-probe pseudo-op, valid only in a Win64 object");
        138 -> xa_enc_bswap32_raw(al_nth(1, Ins), Acc);
        207 -> xa_enc_bswap64_raw(al_nth(1, Ins), Acc);
        139 -> xa_enc_bsr_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        134 -> xa_enc_vex_ymem_pp_raw(1, 0, 90, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        130 -> xa_enc_vex_yyy_pp_raw(2, 1, 0, 64, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        131 -> xa_enc_vex_yyy_pp_raw(1, 1, 0, 116, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        132 -> xa_enc_vex_yy_pp_raw(1, 1, 215, al_nth(1, Ins), al_nth(2, Ins), Acc);
        133 -> xa_enc_vex_yy_pp_raw(2, 1, 120, al_nth(1, Ins), al_nth(2, Ins), Acc);
        140 -> xa_enc_setcc_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        141 -> xa_enc_movzx_rb_raw(al_nth(1, Ins), Acc);
        142 -> xa_enc_mov_mi64_raw(al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        143 -> xa_enc_movx_rm_raw(191, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        144 -> xa_enc_mov_mr16_raw(al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        145 -> xa_enc_movsx_rr_raw(al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        148 -> xa_enc_idxop_disp_raw(
            1,
            141,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins),
            al_nth(4, Ins),
            al_nth(5, Ins),
            Acc
        );
        150 -> xa_enc_mov_gsi64_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        151 -> xa_enc_pfx_xmem_raw(243, 127, al_nth(3, Ins), al_nth(1, Ins), al_nth(2, Ins), Acc);
        AlCase_1 when AlCase_1 =:= 152; AlCase_1 =:= 153; AlCase_1 =:= 154; AlCase_1 =:= 168; AlCase_1 =:= 179; AlCase_1 =:= 181; AlCase_1 =:= 192; AlCase_1 =:= 193; AlCase_1 =:= 194; AlCase_1 =:= 195; AlCase_1 =:= 199; AlCase_1 =:= 201; AlCase_1 =:= 203; AlCase_1 =:= 204; AlCase_1 =:= 205; AlCase_1 =:= 206; AlCase_1 =:= 208; AlCase_1 =:= 209 -> xa_enc_xx_raw(
            102,
            case Op of
                152 -> 111;
                153 -> 109;
                154 -> 254;
                168 -> 239;
                179 -> 252;
                181 -> 100;
                192 -> 212;
                193 -> 251;
                194 -> 92;
                195 -> 219;
                199 -> 250;
                201 -> 93;
                203 -> 95;
                204 -> 102;
                205 -> 244;
                206 -> 98;
                208 -> 94;
                _ -> 81
            end,
            al_nth(1, Ins),
            al_nth(2, Ins),
            Acc
        );
        AlCase_2 when AlCase_2 =:= 169; AlCase_2 =:= 170; AlCase_2 =:= 198; AlCase_2 =:= 200; AlCase_2 =:= 202 -> xa_enc_0f_xx_raw(
            case Op of
                169 -> 88;
                170 -> 89;
                198 -> 92;
                200 -> 93;
                _ -> 95
            end,
            al_nth(1, Ins),
            al_nth(2, Ins),
            Acc
        );
        AlCase_3 when AlCase_3 =:= 158; AlCase_3 =:= 159; AlCase_3 =:= 160; AlCase_3 =:= 240; AlCase_3 =:= 241; AlCase_3 =:= 242 -> xa_enc_0f38_xx_raw(
            case Op of
                158 -> 203;
                159 -> 204;
                160 -> 205;
                240 -> 200;
                241 -> 201;
                _ -> 202
            end,
            al_nth(1, Ins),
            al_nth(2, Ins),
            Acc
        );
        155 -> xa_enc_xxi_raw(102, 112, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        156 -> xa_enc_pfx_0f38_xx_raw(102, 0, al_nth(1, Ins), al_nth(2, Ins), Acc);
        157 -> xa_enc_pfx_0f3a_xxi_raw(102, 15, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        262 -> xa_enc_pfx_0f3a_xxi_raw(102, 11, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        239 -> xa_enc_0f3a_xxi_raw(204, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        243 -> al_cons(xa_pk2(243, 170), Acc);
        244 -> al_cons(xa_pk3(243, 72, 171), Acc);
        245 -> xa_enc_movx_rm_raw(183, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        246 -> xa_enc_movzx_idx_disp_raw(
            183,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins),
            xa_idx_disp(Ins),
            Acc
        );
        247 -> xa_enc_idxop_disp_raw(
            0,
            139,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins),
            0,
            xa_idx_disp(Ins),
            Acc
        );
        248 -> xa_enc_idxop_disp_raw(
            0,
            137,
            al_nth(3, Ins),
            al_nth(1, Ins),
            al_nth(2, Ins),
            0,
            xa_idx_disp(Ins),
            Acc
        );
        161 -> xa_enc_vex_rrr_pp_raw(2, 1, 1, 0, 185, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        162 -> xa_enc_vex_rrr_pp_raw(2, 1, 0, 0, 185, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        163 -> xa_enc_xorrr32_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        164 -> xa_enc_vex_yy_pp_raw(1, 1, 40, al_nth(1, Ins), al_nth(2, Ins), Acc);
        165 -> xa_enc_vex_yy_pp_raw(2, 1, 25, al_nth(1, Ins), al_nth(2, Ins), Acc);
        166 -> xa_enc_vex_yy_pp_raw(2, 1, 24, al_nth(1, Ins), al_nth(2, Ins), Acc);
        167 -> xa_enc_vex_yy_pp_raw(1, 0, 90, al_nth(1, Ins), al_nth(2, Ins), Acc);
        171 -> xa_enc_vex_ymem_pp_raw(2, 1, 37, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        172 -> xa_enc_vex_yyy_pp_raw(1, 1, 0, 212, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        173 -> xa_enc_vex_yy_pp_raw(2, 1, 37, al_nth(1, Ins), al_nth(2, Ins), Acc);
        174 -> xa_enc_vex_yyy_pp_raw(1, 1, 0, 235, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        175 -> xa_enc_vex_yyy_raw(2, 1, 168, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        176 -> xa_enc_vex_yyy_pp_raw(2, 1, 0, 168, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        177 -> xa_enc_gsbase_raw(1, al_nth(1, Ins), Acc);
        178 -> xa_enc_gsbase_raw(3, al_nth(1, Ins), Acc);
        180 -> xa_enc_movdqu_xrip_raw(al_nth(1, Ins), al_nth(2, Ins), Vaddr, Lbls, Acc);
        184 -> xa_enc_xx_raw(242, 93, al_nth(1, Ins), al_nth(2, Ins), Acc);
        185 -> xa_enc_xx_raw(242, 95, al_nth(1, Ins), al_nth(2, Ins), Acc);
        212 -> xa_enc_vex_yyy_raw(1, 0, 92, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        213 -> xa_enc_vex_yyy_raw(1, 0, 94, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Acc);
        214 -> xa_enc_vex_yy_pp_raw(1, 1, 81, al_nth(1, Ins), al_nth(2, Ins), Acc);
        186 -> xa_enc_fence_raw(al_nth(1, Ins), Acc);
        187 -> xa_enc_idxop_disp_raw(
            1,
            139,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins),
            0,
            xa_idx_disp(Ins),
            Acc
        );
        188 -> xa_enc_idxop_disp_raw(
            1,
            137,
            al_nth(3, Ins),
            al_nth(1, Ins),
            al_nth(2, Ins),
            0,
            xa_idx_disp(Ins),
            Acc
        );
        196 -> xa_enc_pfx_xidx_raw(
            242,
            16,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins),
            al_nth(5, Ins),
            al_nth(4, Ins),
            Acc
        );
        197 -> xa_enc_pfx_xidx_raw(
            243,
            16,
            al_nth(1, Ins),
            al_nth(2, Ins),
            al_nth(3, Ins),
            al_nth(5, Ins),
            al_nth(4, Ins),
            Acc
        );
        AlCase_4 when AlCase_4 =:= 210; AlCase_4 =:= 211 -> xa_enc_vsib_raw(Ins, Acc);
        AlCase_5 when AlCase_5 =:= 215; AlCase_5 =:= 216; AlCase_5 =:= 217; AlCase_5 =:= 218; AlCase_5 =:= 219; AlCase_5 =:= 220; AlCase_5 =:= 221; AlCase_5 =:= 222; AlCase_5 =:= 223; AlCase_5 =:= 224; AlCase_5 =:= 225; AlCase_5 =:= 226 -> xa_enc_fpx_raw(Op, Ins, Acc);
        AlCase_6 when AlCase_6 =:= 227; AlCase_6 =:= 229; AlCase_6 =:= 230; AlCase_6 =:= 232; AlCase_6 =:= 237 -> al_cons(xa_pk1(
    case Op of
        227 -> 236;
        229 -> 237;
        230 -> 238;
        232 -> 239;
        _ -> 244
    end
), Acc);
        AlCase_7 when AlCase_7 =:= 228; AlCase_7 =:= 231; AlCase_7 =:= 233; AlCase_7 =:= 234 -> al_cons(case Op of
    228 -> xa_pk2(102, 237);
    231 -> xa_pk2(102, 239);
    233 -> xa_pk2(15, 50);
    _ -> xa_pk2(15, 48)
end, Acc);
        235 -> R = xa_chk_reg16(al_nth(1, Ins), "rdrand"),
        al_cons(xa_pk4((72 bor xa_reg_hi(R)), 15, 199, (240 bor (R band 7))), Acc);
        236 -> R_1 = xa_chk_reg16(al_nth(1, Ins), "rdseed"),
        al_cons(xa_pk4((72 bor xa_reg_hi(R_1)), 15, 199, (248 bor (R_1 band 7))), Acc);
        238 -> xa_enc_div32_raw(al_nth(1, Ins), Acc);
        189 -> xa_enc_tzcnt_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
        191 -> xa_push_nops_raw(xa_align_op_pad(Ins, Vaddr, 31), Acc);
        267 -> xa_push_nops_raw(xa_align_op_pad(Ins, Vaddr, 63), Acc);
        190 -> xa_enc_idxop_disp_raw(
            1,
            xa_alu_rr_opcode(al_nth(5, Ins)),
            al_nth(3, Ins),
            al_nth(1, Ins),
            al_nth(2, Ins),
            0,
            al_nth(4, Ins),
            Acc
        );
        _ -> xa_x64_mir_unknown_err(Op)
    end.

%% Encode x86-64 hardware fence opcode 186: 0=lfence (0F AE E8), 1=sfence (0F AE F8), 2=mfence (0F AE F0).
%% Note: x86-64 sfence orders stores only (not a full release fence on loads); mfence is the full fence.
xa_enc_fence_raw(K, Acc) ->
    case (K =:= 0) of
        true -> al_cons(xa_pk3(15, 174, 232), Acc);
        false -> case (K =:= 1) of
            true -> al_cons(xa_pk3(15, 174, 248), Acc);
            false -> case (K =:= 2) of
                true -> al_cons(xa_pk3(15, 174, 240), Acc);
                false -> error(("xa-enc-fence-raw: invalid fence kind (expected 0=lfence, 1=sfence, 2=mfence): " ++ al_str(K)))
            end
        end
    end.

%% Direct x86-64/SSE/AVX2/SHA-NI binary encoder emitting packed byte chunks.
xa_enc_inst_raw(Ins, Vaddr, Lbls, Acc) ->
    Op = al_car(Ins),
    case (Op < 80) of
        true -> xa_enc_inst_raw_low(Ins, Vaddr, Lbls, Acc);
        false -> case (Op < 130) of
            true -> xa_enc_inst_raw_mid(Ins, Vaddr, Lbls, Acc);
            false -> case (((Op >= 249) andalso (Op =< 260)) orelse
                (Op =:= 264) orelse
                (Op =:= 265) orelse
                ((Op >= 268) andalso (Op =< 272))) of
                true -> xa_enc_avx2_int_raw(Op, Ins, Acc);
                false -> xa_enc_inst_raw_high(Ins, Vaddr, Lbls, Acc)
            end
        end
    end.

%% Validate a 1-bit AVX2 128-bit lane selector immediate (0 or 1).
% local
xa_chk_u1(N, What) ->
    case (is_number(N) andalso (not is_float(N)) andalso ((N =:= 0) orelse (N =:= 1))) of
        true -> N;
        false -> error(("Invalid 0..1 lane immediate in " ++ What ++ ": " ++ al_str(N)))
    end.

%% Encode first-class 256-bit AVX/AVX2/AVX-512VL+DQ & VEX.128 vmovq opcodes 249..260, 264..265, 268..272.
xa_enc_avx2_int_raw(Op, Ins, Acc) ->
    D = xa_chk_reg16(al_nth(1, Ins), "avx2-int"),
    S = xa_chk_reg16(al_nth(2, Ins), "avx2-int"),
    case Op of
        AlCase_1 when AlCase_1 =:= 249; AlCase_1 =:= 250; AlCase_1 =:= 251; AlCase_1 =:= 252; AlCase_1 =:= 268; AlCase_1 =:= 269 -> xa_enc_vex_yyy_pp_raw(
            1,
            1,
            0,
            case Op of
                249 -> 251;
                250 -> 219;
                251 -> 244;
                268 -> 100;
                269 -> 102;
                _ -> 108
            end,
            D,
            S,
            xa_chk_reg16(al_nth(3, Ins), "avx2-int"),
            Acc
        );
        AlCase_2 when AlCase_2 =:= 253; AlCase_2 =:= 254 -> B1 = xa_vex_b1(0, xa_reg_hi(S), 1),
        B2 = xa_vex_b2_pp(0, D, 1, 1),
        Mrm = xa_modrm(
            3,
            case (Op =:= 253) of
                true -> 2;
                false -> 6
            end,
            xa_reg_lo(S)
        ),
        Ib = xa_chk_u8(al_nth(3, Ins), "vpsrlq/vpsllq"),
        al_cons(xa_pk6(196, B1, B2, 115, Mrm, Ib), Acc);
        255 -> B1_1 = xa_vex_b1(xa_reg_hi(D), xa_reg_hi(S), 1),
        B2_1 = xa_vex_b2_pp(0, 0, 1, 1),
        Mrm_1 = xa_modrm(3, xa_reg_lo(D), xa_reg_lo(S)),
        Ib_1 = xa_chk_u8(al_nth(3, Ins), "vpshufd"),
        al_cons(xa_pk6(196, B1_1, B2_1, 112, Mrm_1, Ib_1), Acc);
        256 -> xa_enc_vex_yy_pp_raw(2, 1, 89, D, S, Acc);
        257 -> S2 = xa_chk_reg16(al_nth(3, Ins), "vinserti128"),
        Ib_2 = xa_chk_u1(al_nth(4, Ins), "vinserti128"),
        B1_2 = xa_vex_b1(xa_reg_hi(D), xa_reg_hi(S2), 3),
        B2_2 = xa_vex_b2_pp(0, S, 1, 1),
        Mrm_2 = xa_modrm(3, xa_reg_lo(D), xa_reg_lo(S2)),
        al_cons(xa_pk6(196, B1_2, B2_2, 56, Mrm_2, Ib_2), Acc);
        258 -> Ib_3 = xa_chk_u1(al_nth(3, Ins), "vextracti128"),
        B1_3 = xa_vex_b1(xa_reg_hi(S), xa_reg_hi(D), 3),
        B2_3 = xa_vex_b2_pp(0, 0, 1, 1),
        Mrm_3 = xa_modrm(3, xa_reg_lo(S), xa_reg_lo(D)),
        al_cons(xa_pk6(196, B1_3, B2_3, 57, Mrm_3, Ib_3), Acc);
        259 -> xa_enc_vex_rrr_pp_raw(1, 1, 1, 0, 110, D, 0, S, Acc);
        260 -> xa_enc_vex_rrr_pp_raw(1, 1, 1, 0, 126, S, 0, D, Acc);
        264 -> S2_1 = xa_chk_reg16(al_nth(3, Ins), "vpmullq"),
        B1_4 = (82 bor (al_wrap((al_wrap((1 - xa_reg_hi(D))) bsl 7)) bor al_wrap((al_wrap((1 - xa_reg_hi(S2_1))) bsl 5)))),
        al_cons(xa_pk6(
    98,
    B1_4,
    (133 bor al_wrap((al_wrap((15 - S)) bsl 3))),
    40,
    64,
    xa_modrm(3, xa_reg_lo(D), xa_reg_lo(S2_1))
), Acc);
        265 -> Ib_4 = xa_chk_u8(al_nth(3, Ins), "vprolq"),
        B1_5 = (209 bor al_wrap((al_wrap((1 - xa_reg_hi(S))) bsl 5))),
        [xa_pk1(Ib_4) | al_cons(xa_pk6(
    98,
    B1_5,
    (133 bor al_wrap((al_wrap((15 - D)) bsl 3))),
    40,
    114,
    xa_modrm(3, 1, xa_reg_lo(S))
), Acc)];
        270 -> S2_2 = xa_chk_reg16(al_nth(3, Ins), "vcmppd"),
        Ib_5 = al_nth(4, Ins),
        case (is_number(Ib_5) andalso (not is_float(Ib_5)) andalso (Ib_5 >= 0) andalso (Ib_5 =< 31)) of
            true ->
                al_cons(xa_pk6(
    196,
    xa_vex_b1(xa_reg_hi(D), xa_reg_hi(S2_2), 1),
    xa_vex_b2_pp(0, S, 1, 1),
    194,
    xa_modrm(3, xa_reg_lo(D), xa_reg_lo(S2_2)),
    Ib_5
), Acc);
            false -> error(("vcmppd: predicate imm8 out of range 0..31: " ++ al_str(Ib_5)))
        end;
        AlCase_3 when AlCase_3 =:= 271; AlCase_3 =:= 272 -> xa_enc_vex_yy_pp_raw(
            1,
            case (Op =:= 271) of
                true -> 0;
                false -> 1
            end,
            80,
            D,
            S,
            Acc
        );
        _ -> xa_x64_mir_unknown_err(Op)
    end.

%% Render first-class 256-bit AVX/AVX2/AVX-512VL+DQ & VEX.128 vmovq opcodes 249..260, 264..265, 268..272 in Intel-syntax GAS.
xa_gas_avx2_int(Op, Ins) ->
    D = xa_chk_reg16(al_nth(1, Ins), "avx2-int"),
    S = xa_chk_reg16(al_nth(2, Ins), "avx2-int"),
    case Op of
        AlCase_1 when AlCase_1 =:= 249; AlCase_1 =:= 250; AlCase_1 =:= 251; AlCase_1 =:= 252; AlCase_1 =:= 264; AlCase_1 =:= 268; AlCase_1 =:= 269 -> xa_gas_yyy(
            case Op of
                249 -> "  vpsubq ";
                250 -> "  vpand ";
                251 -> "  vpmuludq ";
                264 -> "  vpmullq ";
                268 -> "  vpcmpgtb ";
                269 -> "  vpcmpgtd ";
                _ -> "  vpunpcklqdq "
            end,
            D,
            S,
            xa_chk_reg16(al_nth(3, Ins), "avx2-int")
        );
        AlCase_2 when AlCase_2 =:= 253; AlCase_2 =:= 254; AlCase_2 =:= 255; AlCase_2 =:= 265 -> xa_cat5(
            case Op of
                253 -> "  vpsrlq ";
                254 -> "  vpsllq ";
                265 -> "  vprolq ";
                _ -> "  vpshufd "
            end,
            xa_ymm_name(D),
            ", ",
            xa_ymm_name(S),
            xa_cat3(", ", al_str(xa_chk_u8(al_nth(3, Ins), "avx2-int")), "\n")
        );
        256 -> xa_cat5("  vpbroadcastq ", xa_ymm_name(D), ", ", xa_xmm_name(S), "\n");
        257 -> xa_cat5(
            "  vinserti128 ",
            xa_ymm_name(D),
            ", ",
            xa_ymm_name(S),
            xa_cat5(
                ", ",
                xa_xmm_name(xa_chk_reg16(al_nth(3, Ins), "vinserti128")),
                ", ",
                al_str(xa_chk_u1(al_nth(4, Ins), "vinserti128")),
                "\n"
            )
        );
        258 -> xa_cat5(
            "  vextracti128 ",
            xa_xmm_name(D),
            ", ",
            xa_ymm_name(S),
            xa_cat3(", ", al_str(xa_chk_u1(al_nth(3, Ins), "vextracti128")), "\n")
        );
        259 -> xa_cat5("  vmovq ", xa_xmm_name(D), ", ", xa_reg_name(S), "\n");
        260 -> xa_cat5("  vmovq ", xa_reg_name(D), ", ", xa_xmm_name(S), "\n");
        270 -> Ib = al_nth(4, Ins),
        case (is_number(Ib) andalso (not is_float(Ib)) andalso (Ib >= 0) andalso (Ib =< 31)) of
            true ->
                xa_cat5(
                    "  vcmppd ",
                    xa_ymm_name(D),
                    ", ",
                    xa_ymm_name(S),
                    xa_cat5(", ", xa_ymm_name(xa_chk_reg16(al_nth(3, Ins), "vcmppd")), ", ", al_str(Ib), "\n")
                );
            false -> error(("vcmppd: predicate imm8 out of range 0..31: " ++ al_str(Ib)))
        end;
        AlCase_3 when AlCase_3 =:= 271; AlCase_3 =:= 272 -> xa_cat5(
            case (Op =:= 271) of
                true -> "  vmovmskps ";
                false -> "  vmovmskpd "
            end,
            xa_reg32_name(D),
            ", ",
            xa_ymm_name(S),
            "\n"
        );
        _ -> xa_x64_mir_unknown_err(Op)
    end.

%% Encode rdgsbase (ext=1: F3 REX.W 0F AE /1) or wrgsbase (ext=3: F3 REX.W 0F AE /3) for 64-bit GPR r.
xa_enc_gsbase_raw(Ext, R, Acc) ->
    al_cons(xa_pk5(243, xa_rex_b(xa_reg_hi(R)), 15, 174, xa_modrm(3, Ext, xa_reg_lo(R))), Acc).

%% Encode a 2-byte short unconditional jump (0xEB rel8), failing closed if target exceeds i8.
xa_enc_jmps_raw_to(Lbl, Vaddr, Lbls, Acc) ->
    Dst = xa_lookup_label(Lbl, Lbls),
    Nxt = al_wrap((Vaddr + 2)),
    Rel = al_wrap((Dst - Nxt)),
    case al_null(xa_i8_fits(Rel)) of
        true -> error(("Short jmp out of range: " ++ xa_gas_lbl(Lbl)));
        false -> al_cons(xa_pk2(235, Rel), Acc)
    end.

%% Encode a 2-byte short conditional jump (0x70+cc rel8), failing closed if target exceeds i8.
xa_enc_jccs_raw(Cc, Lbl, Vaddr, Lbls, Acc) ->
    Ccnum = xa_cc_code(Cc),
    Dst = xa_lookup_label(Lbl, Lbls),
    Nxt = al_wrap((Vaddr + 2)),
    Rel = al_wrap((Dst - Nxt)),
    case al_null(xa_i8_fits(Rel)) of
        true -> error(("Short jcc out of range: " ++ xa_gas_lbl(Lbl)));
        false ->
            Opc = al_wrap((112 + Ccnum)),
            al_cons(xa_pk2(Opc, Rel), Acc)
    end.

%% Encodes a 5-byte PC-relative `jmp`/`call` (`opc` + checked `rel32` from `vaddr+5`) using a pre-resolved target address.
xa_enc_rel5_dst(Opc, Lbl, Dst, Vaddr, Acc) ->
    Nxt = al_wrap((Vaddr + 5)),
    Rel = xa_chk_i32_lbl(al_wrap((Dst - Nxt)), Lbl),
    al_cons((360287970189639680 bor (Opc bor al_wrap(((Rel band 4294967295) bsl 8)))), Acc).

%% Encode a 5-byte rel32 direct jmp (0xE9) or call (0xE8) relative to the next instruction vaddr.
xa_enc_rel5_raw(Opc, Lbl, Vaddr, Lbls, Acc) ->
    xa_enc_rel5_dst(Opc, Lbl, xa_lookup_label(Lbl, Lbls), Vaddr, Acc).

%% Encodes a 6-byte near `jcc` (`0F 80+cc` + checked `rel32` from `vaddr+6`) using a pre-resolved target address.
xa_enc_jcc_dst(Cc, Lbl, Dst, Vaddr, Acc) ->
    Ccnum = xa_cc_code(Cc),
    Nxt = al_wrap((Vaddr + 6)),
    Rel = xa_chk_i32_lbl(al_wrap((Dst - Nxt)), Lbl),
    al_cons((432345564227567631 bor (al_wrap((al_wrap((128 + Ccnum)) bsl 8)) bor al_wrap(((Rel band 4294967295) bsl 16)))), Acc).

%% Encode a 6-byte near conditional jump (0x0F 0x80+cc rel32) relative to the next instruction vaddr.
xa_enc_jcc_raw(Cc, Lbl, Vaddr, Lbls, Acc) ->
    xa_enc_jcc_dst(Cc, Lbl, xa_lookup_label(Lbl, Lbls), Vaddr, Acc).

%% Encode a 32-bit zero-extending mov r32, r32 (REX 0x89 ModRM).
xa_enc_movrr32_raw(Dst, Src, Acc) ->
    Rex = xa_rex(0, xa_reg_hi(Src), 0, xa_reg_hi(Dst)),
    Mrm = xa_modrm(3, xa_reg_lo(Src), xa_reg_lo(Dst)),
    al_cons(xa_pk3(Rex, 137, Mrm), Acc).

%% Emit a 32-bit XOR with only the REX bits needed to address extended registers.
xa_enc_xorrr32_raw(Dst, Src, Acc) ->
    R = xa_reg_hi(Src),
    B = xa_reg_hi(Dst),
    Mrm = xa_modrm(3, xa_reg_lo(Src), xa_reg_lo(Dst)),
    case ((R bor B) =:= 0) of
        true -> al_cons(xa_pk2(49, Mrm), Acc);
        false -> al_cons(xa_pk3(xa_rex(0, R, 0, B), 49, Mrm), Acc)
    end.

%% Assert that a register number lies in 0..15 (exact integer, never f64) before emitting REX/ModRM bits.
xa_chk_reg16(R, What) ->
    case (is_number(R) andalso (not is_float(R)) andalso (R >= 0) andalso (R =< 15)) of
        true -> R;
        false -> error((What ++ ": register out of range 0..15: " ++ al_str(R)))
    end.

%% 32-bit forms: the REX prefix (0x40|R<<2|B) is emitted only when an extension bit is needed
%% Encode 32-bit immediate rotate-right (optional REX.B 0xC1 /1 imm8) with range checks.
xa_enc_ror32_raw(Dst, Cnt, Acc) ->
    D = xa_chk_reg16(Dst, "ror-ri32"),
    Mrm = xa_modrm(3, 1, xa_reg_lo(D)),
    C = xa_chk_shift(Cnt),
    case (xa_reg_hi(D) =:= 1) of
        true -> al_cons(xa_pk4(65, 193, Mrm, C), Acc);
        false -> al_cons(xa_pk3(193, Mrm, C), Acc)
    end.

%% Encode the 64-bit rotate `ror r64, imm8` (REX.W 0xC1 /1 ib, always 4 bytes) emitted for the AIR-L rotate idiom.
xa_enc_ror64_raw(Dst, Cnt, Acc) ->
    D = xa_chk_reg16(Dst, "ror-ri64"),
    Mrm = xa_modrm(3, 1, xa_reg_lo(D)),
    case ((Cnt >= 0) andalso (Cnt =< 63)) of
        true -> al_cons(xa_pk4(xa_rex(1, 0, 0, xa_reg_hi(D)), 193, Mrm, Cnt), Acc);
        false -> error(("ror-ri64: rotate count out of range 0..63: " ++ al_str(Cnt)))
    end.

%% Encode 32-bit byte-swap (optional REX.B 0x0F 0xC8+rd) for big-endian/hash conversions.
xa_enc_bswap32_raw(Dst, Acc) ->
    D = xa_chk_reg16(Dst, "bswap32"),
    case (xa_reg_hi(D) =:= 1) of
        true -> al_cons(xa_pk3(65, 15, al_wrap((200 + xa_reg_lo(D)))), Acc);
        false -> al_cons(xa_pk2(15, al_wrap((200 + xa_reg_lo(D)))), Acc)
    end.

%% Encode 64-bit byte-swap (REX.W [+ REX.B] 0x0F 0xC8+rd) for big-endian/hash conversions.
xa_enc_bswap64_raw(Dst, Acc) ->
    D = xa_chk_reg16(Dst, "bswap64"),
    al_cons(xa_pk3(al_wrap((72 + xa_reg_hi(D))), 15, al_wrap((200 + xa_reg_lo(D)))), Acc).

%% mov r32,[m] (opc 139) / mov [m],r32 (opc 137): REX only for r8-r15
xa_enc_memop32_raw(Opc, R, Base, Disp, Acc) ->
    Rr = xa_chk_reg16(R, "mov r32,[m]"),
    Bb = xa_chk_reg16(Base, "mov r32,[m]"),
    case ((xa_reg_hi(Rr) =:= 0) andalso (xa_reg_hi(Bb) =:= 0)) of
        true -> xa_enc_memop32_nr(Opc, Rr, Bb, Disp, Acc);
        false -> xa_enc_memop_raw(0, Opc, Rr, Bb, Disp, Acc)
    end.

%% Encode 32-bit memory load/store without a REX prefix when both registers are in rax..rdi.
xa_enc_memop32_nr(Opc, R, Base, Disp, Acc) ->
    Rl = xa_reg_lo(R),
    Bl = xa_reg_lo(Base),
    Hassib = (Bl =:= 4),
    case ((Disp =:= 0) andalso (not (Bl =:= 5))) of
        true -> case al_truthy(Hassib) of
            true -> al_cons(xa_pk3(Opc, xa_modrm(0, Rl, Bl), 36), Acc);
            false -> al_cons(xa_pk2(Opc, xa_modrm(0, Rl, Bl)), Acc)
        end;
        false -> case al_truthy(xa_i8_fits(Disp)) of
            true -> case al_truthy(Hassib) of
                true -> al_cons(xa_pk4(Opc, xa_modrm(1, Rl, Bl), 36, Disp), Acc);
                false -> al_cons(xa_pk3(Opc, xa_modrm(1, Rl, Bl), Disp), Acc)
            end;
            false -> D32 = xa_chk_i32(Disp, "mem32"),
            case al_truthy(Hassib) of
                true -> [xa_pk1_u32(36, D32) | al_cons(xa_pk2(Opc, xa_modrm(2, Rl, Bl)), Acc)];
                false -> al_cons(xa_pk2_u32(Opc, xa_modrm(2, Rl, Bl), D32), Acc)
            end
        end
    end.

%% Validate that a 32-bit rotate immediate lies in 0..31 before encoding.
xa_chk_shift(N) ->
    case ((N >= 0) andalso (N =< 31)) of
        true -> N;
        false -> error(("ror-ri32: rotate count out of range 0..31: " ++ al_str(N)))
    end.

%% Encode 64-bit variable shift by cl (REX.W 0xD3 /ext).
xa_enc_shiftcl_raw(Ext, Dst, Acc) ->
    Rex = xa_rex(1, 0, 0, xa_reg_hi(Dst)),
    Mrm = xa_modrm(3, Ext, xa_reg_lo(Dst)),
    al_cons(xa_pk3(Rex, 211, Mrm), Acc).

%% Encode 64-bit push (0x50+rd) or pop (0x58+rd), prepending REX.B (0x41) for r8..r15.
xa_enc_pushpop_raw(Baseop, R, Acc) ->
    Opb = al_wrap((Baseop + xa_reg_lo(R))),
    case (xa_reg_hi(R) =:= 1) of
        true -> al_cons(xa_pk2(65, Opb), Acc);
        false -> al_cons(xa_pk1(Opb), Acc)
    end.

%% Encode push immediate using 2-byte sign-extended 0x6A for i8 or 5-byte 0x68 for i32.
xa_enc_pushi_raw(Imm, Acc) ->
    case al_truthy(xa_i8_fits(Imm)) of
        true -> al_cons(xa_pk2(106, Imm), Acc);
        false -> al_cons(xa_pk1_u32(104, xa_chk_i32(Imm, "push-i")), Acc)
    end.

%% Encode indirect register call (0xFF /2) or jmp (0xFF /4) with optional REX.B for r8..r15.
xa_enc_regff_raw(Ext, R, Acc) ->
    Mrm = xa_modrm(3, Ext, xa_reg_lo(R)),
    case (xa_reg_hi(R) =:= 1) of
        true -> al_cons(xa_pk3(65, 255, Mrm), Acc);
        false -> al_cons(xa_pk2(255, Mrm), Acc)
    end.

%% Encode 64-bit conditional move (REX.W 0x0F 0x40+cc ModRM).
xa_enc_cmovcc_raw(Cc, Dst, Src, Acc) ->
    Rex = xa_rex(1, xa_reg_hi(Dst), 0, xa_reg_hi(Src)),
    Opc2 = (64 + xa_cc_code(Cc)),
    Mrm = xa_modrm(3, xa_reg_lo(Dst), xa_reg_lo(Src)),
    al_cons(xa_pk4(Rex, 15, Opc2, Mrm), Acc).

%% Encode 3-operand 64-bit imul r64, r64, imm using 0x6B (i8) or 0x69 (i32).
xa_enc_imulrri_raw(Dst, Src, Imm, Acc) ->
    Rex = xa_rex(1, xa_reg_hi(Dst), 0, xa_reg_hi(Src)),
    Mrm = xa_modrm(3, xa_reg_lo(Dst), xa_reg_lo(Src)),
    case al_truthy(xa_i8_fits(Imm)) of
        true -> al_cons(xa_pk4(Rex, 107, Mrm, Imm), Acc);
        false -> al_cons(xa_pk3_u32(Rex, 105, Mrm, xa_chk_i32(Imm, "imul-rri")), Acc)
    end.

%% Encode 64-bit bit-scan-forward (REX.W 0x0F 0xBC ModRM) for trailing-zero counts.
xa_enc_bsf_raw(Dst, Src, Acc) ->
    Rex = xa_rex(1, xa_reg_hi(Dst), 0, xa_reg_hi(Src)),
    Mrm = xa_modrm(3, xa_reg_lo(Dst), xa_reg_lo(Src)),
    al_cons(xa_pk4(Rex, 15, 188, Mrm), Acc).

%% Encode 64-bit tzcnt (F3 REX.W 0x0F 0xBC ModRM). Pre-BMI1 CPUs run it as bsf, which agrees for a nonzero source,
%% so the backend only selects it for an `l.ctz` operand proven nonzero.
xa_enc_tzcnt_raw(Dst, Src, Acc) ->
    Rex = xa_rex(1, xa_reg_hi(Dst), 0, xa_reg_hi(Src)),
    Mrm = xa_modrm(3, xa_reg_lo(Dst), xa_reg_lo(Src)),
    al_cons(xa_pk5(243, Rex, 15, 188, Mrm), Acc).

%% Encode 64-bit bit-scan-reverse (REX.W 0x0F 0xBD ModRM) for highest-set-bit/CLZ.
xa_enc_bsr_raw(Dst, Src, Acc) ->
    Rex = xa_rex(1, xa_reg_hi(Dst), 0, xa_reg_hi(Src)),
    Mrm = xa_modrm(3, xa_reg_lo(Dst), xa_reg_lo(Src)),
    al_cons(xa_pk4(Rex, 15, 189, Mrm), Acc).

%% Encode prefixed REX.W 0x0F XMM/GPR transfer or conversion ops (movq, cvtsi2sd).
xa_enc_pfx_rexw_xr_raw(Pfx, Opc2, Xmm, Gpr, Acc) ->
    Rex = xa_rex(1, xa_reg_hi(Xmm), 0, xa_reg_hi(Gpr)),
    Mrm = xa_modrm(3, xa_reg_lo(Xmm), xa_reg_lo(Gpr)),
    al_cons(xa_pk5(Pfx, Rex, 15, Opc2, Mrm), Acc).

%% Encode prefixed 0x0F XMM memory load/store (movsd/movss/movupd/movdqu) with optional REX.
xa_enc_pfx_xmem_raw(Pfx, Opc2, Xmm, Base, Disp, Acc) ->
    X = xa_chk_reg16(Xmm, "pfx-xmem"),
    B = xa_chk_reg16(Base, "pfx-xmem"),
    Xhi = xa_reg_hi(X),
    Bhi = xa_reg_hi(B),
    Xlo = xa_reg_lo(X),
    Blo = xa_reg_lo(B),
    A1 = case ((Xhi == 1) orelse (Bhi == 1)) of
        true -> al_cons(xa_pk4(Pfx, xa_rex(0, Xhi, 0, Bhi), 15, Opc2), Acc);
        false -> al_cons(xa_pk3(Pfx, 15, Opc2), Acc)
    end,
    xa_enc_mem_tail_raw(Xlo, Blo, Disp, A1).

%% Encode unaligned 128-bit XMM load (0xF3 [REX] 0x0F 0x6F [base+disp]).
xa_enc_movdquxm_raw(Xmm, Base, Disp, Acc) ->
    xa_enc_pfx_xmem_raw(243, 111, Xmm, Base, Disp, Acc).

%% Encode prefixed 0x0F XMM-to-XMM SSE2 ops (arithmetic, compare, unpack, move) with optional REX.
xa_enc_xx_raw(Pfx, Opc2, Xdst, Xsrc, Acc) ->
    D = xa_chk_reg16(Xdst, "xx"),
    S = xa_chk_reg16(Xsrc, "xx"),
    Dhi = xa_reg_hi(D),
    Shi = xa_reg_hi(S),
    Mrm = xa_modrm(3, xa_reg_lo(D), xa_reg_lo(S)),
    case ((Dhi == 1) orelse (Shi == 1)) of
        true -> al_cons(xa_pk5(Pfx, xa_rex(0, Dhi, 0, Shi), 15, Opc2, Mrm), Acc);
        false -> al_cons(xa_pk4(Pfx, 15, Opc2, Mrm), Acc)
    end.

%% Validate an unsigned 8-bit immediate (0..255) for SSE/SSSE3 immediate instructions.
xa_chk_u8(N, What) ->
    case (is_number(N) andalso (not is_float(N)) andalso (N >= 0) andalso (N =< 255)) of
        true -> N;
        false -> error(("Invalid u8 immediate in " ++ What ++ ": " ++ al_str(N)))
    end.

%% Encode prefixed 0x0F XMM-to-XMM immediate ops (e.g. pshufd: 0x66 [REX] 0x0F opc2 ModRM imm8).
xa_enc_xxi_raw(Pfx, Opc2, Xdst, Xsrc, Imm8, Acc) ->
    D = xa_chk_reg16(Xdst, "xxi"),
    S = xa_chk_reg16(Xsrc, "xxi"),
    Ib = xa_chk_u8(Imm8, "xxi"),
    Dhi = xa_reg_hi(D),
    Shi = xa_reg_hi(S),
    Mrm = xa_modrm(3, xa_reg_lo(D), xa_reg_lo(S)),
    case ((Dhi == 1) orelse (Shi == 1)) of
        true -> al_cons(xa_pk6(Pfx, xa_rex(0, Dhi, 0, Shi), 15, Opc2, Mrm, Ib), Acc);
        false -> al_cons(xa_pk5(Pfx, 15, Opc2, Mrm, Ib), Acc)
    end.

%% Encode prefixed 3-byte 0x0F 0x38 XMM-to-XMM ops (e.g. pshufb: 0x66 [REX] 0x0F 0x38 opc3 ModRM).
xa_enc_pfx_0f38_xx_raw(Pfx, Opc3, Xdst, Xsrc, Acc) ->
    D = xa_chk_reg16(Xdst, "pfx-0f38"),
    S = xa_chk_reg16(Xsrc, "pfx-0f38"),
    Dhi = xa_reg_hi(D),
    Shi = xa_reg_hi(S),
    Mrm = xa_modrm(3, xa_reg_lo(D), xa_reg_lo(S)),
    case ((Dhi == 1) orelse (Shi == 1)) of
        true -> al_cons(xa_pk6(Pfx, xa_rex(0, Dhi, 0, Shi), 15, 56, Opc3, Mrm), Acc);
        false -> al_cons(xa_pk5(Pfx, 15, 56, Opc3, Mrm), Acc)
    end.

%% Encode prefixed 3-byte 0x0F 0x3A XMM-to-XMM immediate ops (e.g. palignr: 0x66 [REX] 0x0F 0x3A opc3 ModRM imm8).
xa_enc_pfx_0f3a_xxi_raw(Pfx, Opc3, Xdst, Xsrc, Imm8, Acc) ->
    D = xa_chk_reg16(Xdst, "pfx-0f3a"),
    S = xa_chk_reg16(Xsrc, "pfx-0f3a"),
    Ib = xa_chk_u8(Imm8, "pfx-0f3a"),
    Dhi = xa_reg_hi(D),
    Shi = xa_reg_hi(S),
    Mrm = xa_modrm(3, xa_reg_lo(D), xa_reg_lo(S)),
    case ((Dhi == 1) orelse (Shi == 1)) of
        true -> [xa_pk1(Ib) | al_cons(xa_pk6(Pfx, xa_rex(0, Dhi, 0, Shi), 15, 58, Opc3, Mrm), Acc)];
        false -> al_cons(xa_pk6(Pfx, 15, 58, Opc3, Mrm, Ib), Acc)
    end.

%% Encode unprefixed 3-byte 0x0F 0x38 XMM-to-XMM SHA-NI ops ([REX] 0x0F 0x38 opc3 ModRM: sha1nexte/msg1/msg2, sha256rnds2/msg1/msg2).
xa_enc_0f38_xx_raw(Opc3, Xdst, Xsrc, Acc) ->
    D = xa_chk_reg16(Xdst, "0f38-xx"),
    S = xa_chk_reg16(Xsrc, "0f38-xx"),
    Dhi = xa_reg_hi(D),
    Shi = xa_reg_hi(S),
    Mrm = xa_modrm(3, xa_reg_lo(D), xa_reg_lo(S)),
    case ((Dhi == 1) orelse (Shi == 1)) of
        true -> al_cons(xa_pk5(xa_rex(0, Dhi, 0, Shi), 15, 56, Opc3, Mrm), Acc);
        false -> al_cons(xa_pk4(15, 56, Opc3, Mrm), Acc)
    end.

%% Encode unprefixed 3-byte 0x0F 0x3A XMM-to-XMM immediate SHA-NI ops ([REX] 0x0F 0x3A opc3 ModRM imm8: sha1rnds4).
xa_enc_0f3a_xxi_raw(Opc3, Xdst, Xsrc, Imm8, Acc) ->
    D = xa_chk_reg16(Xdst, "0f3a-xxi"),
    S = xa_chk_reg16(Xsrc, "0f3a-xxi"),
    Ib = xa_chk_u8(Imm8, "0f3a-xxi"),
    Dhi = xa_reg_hi(D),
    Shi = xa_reg_hi(S),
    Mrm = xa_modrm(3, xa_reg_lo(D), xa_reg_lo(S)),
    case ((Dhi == 1) orelse (Shi == 1)) of
        true -> al_cons(xa_pk6(xa_rex(0, Dhi, 0, Shi), 15, 58, Opc3, Mrm, Ib), Acc);
        false -> al_cons(xa_pk5(15, 58, Opc3, Mrm, Ib), Acc)
    end.

%% Encode unprefixed 2-byte 0x0F XMM-to-XMM packed-single SSE ops ([REX] 0x0F opc2 ModRM: addps/mulps).
xa_enc_0f_xx_raw(Opc2, Xdst, Xsrc, Acc) ->
    D = xa_chk_reg16(Xdst, "0f-xx"),
    S = xa_chk_reg16(Xsrc, "0f-xx"),
    Dhi = xa_reg_hi(D),
    Shi = xa_reg_hi(S),
    Mrm = xa_modrm(3, xa_reg_lo(D), xa_reg_lo(S)),
    case ((Dhi == 1) orelse (Shi == 1)) of
        true -> al_cons(xa_pk4(xa_rex(0, Dhi, 0, Shi), 15, Opc2, Mrm), Acc);
        false -> al_cons(xa_pk3(15, Opc2, Mrm), Acc)
    end.

%% Encode SSE2 pmovmskb r32, xmm (0x66 [REX] 0x0F 0xD7) extracting 16 byte sign bits.
xa_enc_pmovmskb_raw(Gpr, Xsrc, Acc) ->
    Ghi = xa_reg_hi(Gpr),
    Xhi = xa_reg_hi(Xsrc),
    Mrm = xa_modrm(3, xa_reg_lo(Gpr), xa_reg_lo(Xsrc)),
    case ((Ghi == 1) orelse (Xhi == 1)) of
        true -> al_cons(xa_pk5(102, xa_rex(0, Ghi, 0, Xhi), 15, 215, Mrm), Acc);
        false -> al_cons(xa_pk4(102, 15, 215, Mrm), Acc)
    end.

%% Encode truncating f64-to-i64 conversion (0xF2 REX.W 0x0F 0x2C ModRM).
xa_enc_cvttsd2si_raw(Gpr, Xmm, Acc) ->
    Rex = xa_rex(1, xa_reg_hi(Gpr), 0, xa_reg_hi(Xmm)),
    Mrm = xa_modrm(3, xa_reg_lo(Gpr), xa_reg_lo(Xmm)),
    al_cons(xa_pk5(242, Rex, 15, 44, Mrm), Acc).

%% Compose 3-byte VEX byte 1 (~R<<7 | ~X=1<<6 | ~B<<5 | mmmmm) with no SIB index extension.
xa_vex_b1(R, B, M5) ->
    ((al_wrap((al_wrap((1 - R)) bsl 7)) bor 64) bor (al_wrap((al_wrap((1 - B)) bsl 5)) bor M5)).

%% Compose 3-byte VEX byte 2 (W<<7 | ~vvvv<<3 | L<<2 | pp) for AVX/AVX2/FMA.
xa_vex_b2_pp(W, Vreg, L, Pp) ->
    (al_wrap((W bsl 7)) bor (al_wrap((al_wrap((15 - (Vreg band 15))) bsl 3)) bor (al_wrap((L bsl 2)) bor Pp))).

%% Compose 3-byte VEX byte 2 with fixed pp=0x66 (1) for double-precision AVX/FMA ops.
xa_vex_b2(W, Vreg) ->
    xa_vex_b2_pp(W, Vreg, 1, 1).

%% Encode a 3-operand VEX register instruction with the selected vector length.
xa_enc_vex_rrr_pp_raw(M5, Pp, W, L, Opc, Dst, Src1, Src2, Acc) ->
    B1 = xa_vex_b1(xa_reg_hi(Dst), xa_reg_hi(Src2), M5),
    B2 = xa_vex_b2_pp(W, Src1, L, Pp),
    Mrm = xa_modrm(3, xa_reg_lo(Dst), xa_reg_lo(Src2)),
    al_cons(xa_pk5(196, B1, B2, Opc, Mrm), Acc).

%% Encode a 3-operand 256-bit VEX register-register instruction (0xC4 b1 b2 opc ModRM).
xa_enc_vex_yyy_pp_raw(M5, Pp, W, Opc, Ydst, Ysrc1, Ysrc2, Acc) ->
    xa_enc_vex_rrr_pp_raw(M5, Pp, W, 1, Opc, Ydst, Ysrc1, Ysrc2, Acc).

%% Encode a 3-operand 256-bit VEX instruction with mandatory 0x66 prefix (pp=1).
xa_enc_vex_yyy_raw(M5, W, Opc, Ydst, Ysrc1, Ysrc2, Acc) ->
    xa_enc_vex_yyy_pp_raw(M5, 1, W, Opc, Ydst, Ysrc1, Ysrc2, Acc).

%% Encode a 256-bit VEX YMM memory load/store/broadcast with base+disp tail.
xa_enc_vex_ymem_pp_raw(M5, Pp, Opc, Yreg, Base, Disp, Acc) ->
    B1 = xa_vex_b1(xa_reg_hi(Yreg), xa_reg_hi(Base), M5),
    B2 = xa_vex_b2_pp(0, 0, 1, Pp),
    A1 = al_cons(xa_pk4(196, B1, B2, Opc), Acc),
    xa_enc_mem_tail_raw(xa_reg_lo(Yreg), xa_reg_lo(Base), Disp, A1).

%% Encode a 256-bit VEX YMM memory op with mandatory 0x66 prefix (pp=1).
xa_enc_vex_ymem_raw(M5, Opc, Yreg, Base, Disp, Acc) ->
    xa_enc_vex_ymem_pp_raw(M5, 1, Opc, Yreg, Base, Disp, Acc).

%% Encode a 2-operand 256-bit VEX register-register op (vpmovmskb, vpbroadcastb) with vvvv=0.
xa_enc_vex_yy_pp_raw(M5, Pp, Opc, Dst, Src, Acc) ->
    B1 = xa_vex_b1(xa_reg_hi(Dst), xa_reg_hi(Src), M5),
    B2 = xa_vex_b2_pp(0, 0, 1, Pp),
    Mrm = xa_modrm(3, xa_reg_lo(Dst), xa_reg_lo(Src)),
    al_cons(xa_pk5(196, B1, B2, Opc, Mrm), Acc).

%% Encode the W13-D SSE2 dot/mask and VEX scalar FMA / F16C forms, with no implicit operands.
xa_enc_fpx_raw(Op, Ins, Acc) ->
    D = xa_chk_reg16(al_nth(1, Ins), "fpx"),
    S = al_nth(2, Ins),
    U = al_nth(3, Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 215; AlCase_1 =:= 216 -> xa_enc_vex_rrr_pp_raw(
            2,
            1,
            case (Op =:= 215) of
                true -> 1;
                false -> 0
            end,
            0,
            189,
            D,
            xa_chk_reg16(S, "vfnmadd231"),
            xa_chk_reg16(U, "vfnmadd231"),
            Acc
        );
        AlCase_2 when AlCase_2 =:= 217; AlCase_2 =:= 218; AlCase_2 =:= 219; AlCase_2 =:= 222; AlCase_2 =:= 224 -> xa_enc_xx_raw(
            102,
            case Op of
                217 -> 245;
                218 -> 96;
                219 -> 104;
                222 -> 107;
                _ -> 223
            end,
            D,
            S,
            Acc
        );
        220 -> Imm = xa_chk_u8(S, "psraw"),
        M = xa_modrm(3, 4, xa_reg_lo(D)),
        case (D >= 8) of
            true -> al_cons(xa_pk6(102, 65, 15, 113, M, Imm), Acc);
            false -> al_cons(xa_pk5(102, 15, 113, M, Imm), Acc)
        end;
        AlCase_3 when AlCase_3 =:= 221; AlCase_3 =:= 223 -> R = xa_chk_reg16(S, "shufps/cmpps"),
        Imm_1 = xa_chk_u8(U, "shufps/cmpps"),
        Opc = case (Op =:= 221) of
            true -> 198;
            false -> 194
        end,
        M_1 = xa_modrm(3, xa_reg_lo(D), xa_reg_lo(R)),
        case ((D >= 8) orelse (R >= 8)) of
            true -> al_cons(xa_pk5(xa_rex(0, xa_reg_hi(D), 0, xa_reg_hi(R)), 15, Opc, M_1, Imm_1), Acc);
            false -> al_cons(xa_pk4(15, Opc, M_1, Imm_1), Acc)
        end;
        225 -> xa_enc_vex_rrr_pp_raw(2, 1, 0, 0, 19, D, 0, xa_chk_reg16(S, "vcvtph2ps"), Acc);
        _ -> R_1 = xa_chk_reg16(S, "vcvtps2ph"),
        B1 = xa_vex_b1(xa_reg_hi(R_1), xa_reg_hi(D), 3),
        M_2 = xa_modrm(3, xa_reg_lo(R_1), xa_reg_lo(D)),
        case (U =:= 0) of
            true -> al_cons(xa_pk6(196, B1, 121, 29, M_2, 0), Acc);
            false -> error("vcvtps2ph requires the RNE immediate 0")
        end
    end.

%% Encode AVX vextractf128 xmm, ymm, imm8 (3-byte VEX map 0F3A, opcode 0x19).
xa_enc_vextractf128_raw(Xdst, Ysrc, Imm8, Acc) ->
    B1 = xa_vex_b1(xa_reg_hi(Ysrc), xa_reg_hi(Xdst), 3),
    B2 = xa_vex_b2(0, 0),
    Mrm = xa_modrm(3, xa_reg_lo(Ysrc), xa_reg_lo(Xdst)),
    al_cons(xa_pk6(196, B1, B2, 25, Mrm, (Imm8 band 255)), Acc).

%% Encode a register-register ALU/compare/test operation using its opcode and the shared REX.W register fields.
xa_enc_alurr_raw(Ins, Op, Acc) ->
    Operands = al_cdr(Ins),
    al_cons(xa_enc_rr_word(xa_alu_rr_opcode(Op), al_car(Operands), al_car(al_cdr(Operands))), Acc).

%% Encodes a 7-byte REX.W RIP-relative instruction (`lea`/`mov` from `vaddr+7`) using a pre-resolved target address.
xa_enc_ripop_dst(Opc, R, Lbl, Dst, Vaddr, Acc) ->
    Rex = xa_rex_w1(xa_reg_hi(R), 0),
    Mrm = xa_modrm(0, xa_reg_lo(R), 5),
    Nxt = al_wrap((Vaddr + 7)),
    Rel = xa_chk_i32_lbl(al_wrap((Dst - Nxt)), Lbl),
    al_cons((504403158265495552 bor (Rex bor (al_wrap((Opc bsl 8)) bor (al_wrap((Mrm bsl 16)) bor al_wrap(((Rel band 4294967295) bsl 24)))))), Acc).

%% Encode a 7-byte RIP-relative 64-bit lea/load/store (REX.W opc ModRM(0,r,5) rel32).
xa_enc_ripop_raw(Opc, R, Lbl, Vaddr, Lbls, Acc) ->
    xa_enc_ripop_dst(Opc, R, Lbl, xa_lookup_label(Lbl, Lbls), Vaddr, Acc).

%% Encodes an 8/9-byte RIP-relative 128-bit XMM load (`F3 [44] 0F 6F ModRM(0,xmm&7,5) rel32`) using a resolved target.
xa_enc_movdqu_xrip_dst(Xmm, Lbl, Dst, Vaddr, Acc) ->
    X = xa_chk_reg16(Xmm, "movdqu-xrip"),
    Hi = xa_reg_hi(X),
    Mrm = xa_modrm(0, xa_reg_lo(X), 5),
    Sz = case (Hi =:= 1) of
        true -> 9;
        false -> 8
    end,
    Rel = xa_chk_i32_lbl(al_wrap((Dst - al_wrap((Vaddr + Sz)))), Lbl),
    Pfx = case (Hi =:= 1) of
        true -> xa_pk5(243, 68, 15, 111, Mrm);
        false -> xa_pk4(243, 15, 111, Mrm)
    end,
    [xa_pk_u32(Rel) | al_cons(Pfx, Acc)].

%% Encode an 8/9-byte RIP-relative 128-bit XMM load (`movdqu xmm, [rip + lbl]`).
xa_enc_movdqu_xrip_raw(Xmm, Lbl, Vaddr, Lbls, Acc) ->
    xa_enc_movdqu_xrip_dst(Xmm, Lbl, xa_lookup_label(Lbl, Lbls), Vaddr, Acc).

%% Encode a placeholder 8/9-byte RIP-relative `movdqu` (`rel32` zeroed at `+4` for xmm0..7, `+5` for xmm8..15).
xa_enc_movdqu_xrip_ext(Xmm, Acc) ->
    X = xa_chk_reg16(Xmm, "movdqu-xrip"),
    Hi = xa_reg_hi(X),
    Mrm = xa_modrm(0, xa_reg_lo(X), 5),
    Pfx = case (Hi =:= 1) of
        true -> xa_pk5(243, 68, 15, 111, Mrm);
        false -> xa_pk4(243, 15, 111, Mrm)
    end,
    [xa_pk_u32(0) | al_cons(Pfx, Acc)].

%% Encode 64-bit immediate load using shortest form: 32-bit zero-ext, sign-ext i32, or 10-byte movabs.
xa_enc_movri_raw(Dst, Imm, Acc) ->
    Hi = xa_reg_hi(Dst),
    Dlo = xa_reg_lo(Dst),
    case al_truthy(xa_u32_fits(Imm)) of
        true -> xa_enc_movri_u32(Hi, Dlo, Imm, Acc);
        false ->
            Rex = xa_rex(1, 0, 0, Hi),
            case al_truthy(xa_i32_fits(Imm)) of
                true -> al_cons(xa_pk3_u32(Rex, 199, xa_modrm(3, 0, Dlo), Imm), Acc);
                false ->
                    Opb = (184 + Dlo),
                    A1 = al_cons(xa_pk2(Rex, Opb), Acc),
                    xa_push_u64_raw(Imm, A1)
            end
    end.

%% Encode 5/6-byte mov r32, imm32 which implicitly zero-extends to the full 64-bit GPR.
xa_enc_movri_u32(Hi, Dlo, Imm, Acc) ->
    Opb = (184 + Dlo),
    case (Hi =:= 1) of
        true -> al_cons(xa_pk2_u32(65, Opb, Imm), Acc);
        false -> al_cons(xa_pk1_u32(Opb, Imm), Acc)
    end.

%% Encode base+disp memory load/store/lea with REX and automatic rsp/r12 SIB and rbp/r13 disp8 handling.
xa_enc_memop_raw(W, Opc, R, Base, Disp, Acc) ->
    Rex = xa_rex(W, xa_reg_hi(R), 0, xa_reg_hi(Base)),
    Rl = xa_reg_lo(R),
    Bl = xa_reg_lo(Base),
    Hassib = (Bl =:= 4),
    case ((Disp =:= 0) andalso (not (Bl =:= 5))) of
        true -> xa_enc_mem0_raw(Rex, Opc, xa_modrm(0, Rl, Bl), Hassib, Acc);
        false -> case al_truthy(xa_i8_fits(Disp)) of
            true -> xa_enc_mem8_raw(Rex, Opc, xa_modrm(1, Rl, Bl), Hassib, Disp, Acc);
            false -> xa_enc_mem32_raw(Rex, Opc, xa_modrm(2, Rl, Bl), Hassib, Disp, Acc)
        end
    end.

%% Emit mod=00 memory encoding bytes with optional 0x24 SIB byte when base is rsp/r12.
xa_enc_mem0_raw(Rex, Opc, Mrm, Hassib, Acc) ->
    case al_truthy(Hassib) of
        true -> al_cons(xa_pk4(Rex, Opc, Mrm, 36), Acc);
        false -> al_cons(xa_pk3(Rex, Opc, Mrm), Acc)
    end.

%% Emit mod=01 disp8 memory encoding bytes with optional 0x24 SIB byte.
xa_enc_mem8_raw(Rex, Opc, Mrm, Hassib, Disp, Acc) ->
    case al_truthy(Hassib) of
        true -> al_cons(xa_pk5(Rex, Opc, Mrm, 36, Disp), Acc);
        false -> al_cons(xa_pk4(Rex, Opc, Mrm, Disp), Acc)
    end.

%% Emit mod=10 disp32 memory encoding bytes with optional 0x24 SIB byte.
xa_enc_mem32_raw(Rex, Opc, Mrm, Hassib, Disp, Acc) ->
    D32 = xa_chk_i32(Disp, "mem32"),
    case al_truthy(Hassib) of
        true -> [xa_pk1_u32(36, D32) | al_cons(xa_pk3(Rex, Opc, Mrm), Acc)];
        false -> al_cons(xa_pk3_u32(Rex, Opc, Mrm, D32), Acc)
    end.

%% Encode 64-bit population count (0xF3 REX.W 0x0F 0xB8 ModRM).
xa_enc_popcnt_raw(Dst, Src, Acc) ->
    Rex = xa_rex(1, xa_reg_hi(Dst), 0, xa_reg_hi(Src)),
    Mrm = xa_modrm(3, xa_reg_lo(Dst), xa_reg_lo(Src)),
    al_cons(xa_pk5(243, Rex, 15, 184, Mrm), Acc).

%% Encode 9-byte GS-segment TLS load/store (0x65 REX.W opc ModRM(0,r,4) SIB(0x25) disp32).
xa_enc_gsop_raw(Opc, R, Off, Acc) ->
    Rex = xa_rex(1, xa_reg_hi(R), 0, 0),
    Mrm = xa_modrm(0, xa_reg_lo(R), 4),
    A1 = al_cons(xa_pk5(101, Rex, Opc, Mrm, 37), Acc),
    al_cons(xa_pk_u32(xa_chk_i32(Off, "gs-offset")), A1).

%% Emit mod=00 ModRM(+SIB) tail bytes after a multi-byte prefix/opcode.
xa_enc_mem_tail0_raw(Rl, Bl, Hassib, Acc) ->
    Mrm = xa_modrm(0, Rl, Bl),
    case al_truthy(Hassib) of
        true -> al_cons(xa_pk2(Mrm, 36), Acc);
        false -> al_cons(xa_pk1(Mrm), Acc)
    end.

%% Emit mod=01 ModRM(+SIB)+disp8 tail bytes after a multi-byte prefix/opcode.
xa_enc_mem_tail8_raw(Rl, Bl, Hassib, Disp, Acc) ->
    Mrm = xa_modrm(1, Rl, Bl),
    case al_truthy(Hassib) of
        true -> al_cons(xa_pk3(Mrm, 36, Disp), Acc);
        false -> al_cons(xa_pk2(Mrm, Disp), Acc)
    end.

%% Emit mod=10 ModRM(+SIB)+disp32 tail bytes after a multi-byte prefix/opcode.
xa_enc_mem_tail32_raw(Rl, Bl, Hassib, Disp, Acc) ->
    D32 = xa_chk_i32(Disp, "mem-tail32"),
    Mrm = xa_modrm(2, Rl, Bl),
    case al_truthy(Hassib) of
        true -> al_cons(xa_pk2_u32(Mrm, 36, D32), Acc);
        false -> al_cons(xa_pk1_u32(Mrm, D32), Acc)
    end.

%% Emit ModRM + optional rsp/r12 SIB + disp0/8/32 tail for SSE, VEX, LOCK, and 16-bit memory ops.
xa_enc_mem_tail_raw(Rl, Bl, Disp, Acc) ->
    Hassib = (Bl =:= 4),
    case ((Disp =:= 0) andalso (not (Bl =:= 5))) of
        true -> xa_enc_mem_tail0_raw(Rl, Bl, Hassib, Acc);
        false -> case al_truthy(xa_i8_fits(Disp)) of
            true -> xa_enc_mem_tail8_raw(Rl, Bl, Hassib, Disp, Acc);
            false -> xa_enc_mem_tail32_raw(Rl, Bl, Hassib, Disp, Acc)
        end
    end.

%% Encode 64-bit LOCK 0x0F atomic memory ops (lock xadd 0xC1, lock cmpxchg 0xB1).
xa_enc_lock0f_raw(Opc2, R, Base, Disp, Acc) ->
    Rex = xa_rex(1, xa_reg_hi(R), 0, xa_reg_hi(Base)),
    Rl = xa_reg_lo(R),
    Bl = xa_reg_lo(Base),
    A1 = al_cons(xa_pk4(240, Rex, 15, Opc2), Acc),
    xa_enc_mem_tail_raw(Rl, Bl, Disp, A1).

%% Encode 64-bit LOCK XCHG [base+disp], r64 (0xF0 REX.W 0x87 + memory tail).
xa_enc_lockxchg_raw(R, Base, Disp, Acc) ->
    Rex = xa_rex(1, xa_reg_hi(R), 0, xa_reg_hi(Base)),
    Rl = xa_reg_lo(R),
    Bl = xa_reg_lo(Base),
    A1 = al_cons(xa_pk3(240, Rex, 135), Acc),
    xa_enc_mem_tail_raw(Rl, Bl, Disp, A1).

%% Encode 64-bit extending memory load (REX.W 0x0F opc2 [base+disp]): 0xB6 movzbq, 0xB7 movzwq, 0xBF movswq.
xa_enc_movx_rm_raw(Opc2, Rd, Base, Disp, Acc) ->
    R = xa_chk_reg16(Rd, "movx-rm"),
    B = xa_chk_reg16(Base, "movx-rm"),
    Rex = xa_rex(1, xa_reg_hi(R), 0, xa_reg_hi(B)),
    A1 = al_cons(xa_pk3(Rex, 15, Opc2), Acc),
    xa_enc_mem_tail_raw(xa_reg_lo(R), xa_reg_lo(B), Disp, A1).

%% Encode indexed zero-extending load movzx r64, byte/word ptr [base + idx + disp] (opc2 0xB6/0xB7), rejecting rsp index.
xa_enc_movzx_idx_disp_raw(Opc2, R, Base, Idx, Disp, Acc) ->
    case (Idx =:= 4) of
        true -> error("x86-64 SIB index cannot be rsp (reg 4)");
        false ->
            Rex = xa_rex(1, xa_reg_hi(R), xa_reg_hi(Idx), xa_reg_hi(Base)),
            Rl = xa_reg_lo(R),
            Bl = xa_reg_lo(Base),
            Il = xa_reg_lo(Idx),
            Sib = ((Il * 8) + Bl),
            case ((Disp =:= 0) andalso (not (Bl =:= 5))) of
                true -> al_cons(xa_pk5(Rex, 15, Opc2, xa_modrm(0, Rl, 4), Sib), Acc);
                false -> case al_truthy(xa_i8_fits(Disp)) of
                    true -> [xa_pk3(xa_modrm(1, Rl, 4), Sib, Disp) | al_cons(xa_pk3(Rex, 15, Opc2), Acc)];
                    false -> D32 = xa_chk_i32(Disp, "mz-idx32"),
                    [xa_pk_u32(D32) | al_cons(xa_pk5(Rex, 15, Opc2, xa_modrm(2, Rl, 4), Sib), Acc)]
                end
            end
    end.

%% Encode scaled SIB indexed load/store/lea [base + idx*(1<<sc) + disp], validating index != rsp and scale 0..3.
xa_enc_idxop_disp_raw(W, Opc, R, Base, Idx, Sc, Disp, Acc) ->
    case (Idx =:= 4) of
        true -> error("x86-64 SIB index cannot be rsp (reg 4)");
        false ->
            _Sc = case ((Sc >= 0) andalso (Sc =< 3)) of
                true -> Sc;
                false -> error(("Invalid SIB scale log2: " ++ al_str(Sc)))
            end,
            Rex = xa_rex(W, xa_reg_hi(R), xa_reg_hi(Idx), xa_reg_hi(Base)),
            Rl = xa_reg_lo(R),
            Bl = xa_reg_lo(Base),
            Il = xa_reg_lo(Idx),
            Sib = (((_Sc * 64) + (Il * 8)) + Bl),
            case ((Disp =:= 0) andalso (not (Bl =:= 5))) of
                true -> al_cons(xa_pk4(Rex, Opc, xa_modrm(0, Rl, 4), Sib), Acc);
                false -> case al_truthy(xa_i8_fits(Disp)) of
                    true -> al_cons(xa_pk5(Rex, Opc, xa_modrm(1, Rl, 4), Sib, Disp), Acc);
                    false -> D32 = xa_chk_i32(Disp, "idxop-disp32"),
                    [xa_pk_u32(D32) | al_cons(xa_pk4(Rex, Opc, xa_modrm(2, Rl, 4), Sib), Acc)]
                end
            end
    end.

%% Exact byte length of an XMM SIB memory op, the movsd / movss loads (196 / 197) and the vector moves (210 load, 211
%% store): `pfx [REX] 0F opc` (REX only for an extended XMM, base or index register) or, for kinds 2 / 3 of 210 / 211,
%% a 3-byte VEX + opc, then ModR/M, SIB and disp0/8/32.
xa_xidx_size(Ins) ->
    al_wrap((case (((al_car(Ins) >= 210) andalso (al_nth(6, Ins) >= 2)) orelse
    (al_nth(1, Ins) >= 8) orelse
    (al_nth(2, Ins) >= 8) orelse
    (al_nth(3, Ins) >= 8)) of
    true -> 4;
    false -> 3
end + xa_idx_disp_tail_len(
    case (al_car(Ins) =:= 211) of
        true -> al_nth(1, Ins);
        false -> al_nth(2, Ins)
    end,
    al_nth(4, Ins)
))).

%% Encode an XMM SIB memory op `pfx [REX] 0F opc2 /r` of xmm and [base + idx*2^sc + disp] (movsd / movss loads 196 /
%% 197, the movupd / movdqu kinds of 210 / 211): rbp/r13 bases keep a disp8 0, rsp/r12 bases need no extra SIB, an
%% rsp index is rejected and r12 is a legal index.
xa_enc_pfx_xidx_raw(Pfx, Opc2, Xmm, Base, Idx, Sc, Disp, Acc) ->
    X = xa_chk_reg16(Xmm, "pfx-xidx"),
    B = xa_chk_reg16(Base, "pfx-xidx"),
    I = xa_chk_sib_idx(Idx, Sc),
    Rex = xa_rex(0, xa_reg_hi(X), xa_reg_hi(I), xa_reg_hi(B)),
    xa_enc_sib_tail_raw(
        xa_reg_lo(X),
        B,
        I,
        Sc,
        Disp,
        case (Rex =:= 64) of
            true -> al_cons(xa_pk3(Pfx, 15, Opc2), Acc);
            false -> al_cons(xa_pk4(Pfx, Rex, 15, Opc2), Acc)
        end
    ).

%% Validate a SIB index register (reg 4 is the no-index encoding, so rsp is never an index) and scale log2 0..3.
xa_chk_sib_idx(Idx, Sc) ->
    I = xa_chk_reg16(Idx, "sib-index"),
    case (I =:= 4) of
        true -> error("x86-64 SIB index cannot be rsp (reg 4)");
        false -> case ((Sc >= 0) andalso (Sc =< 3)) of
            true -> I;
            false -> error(("Invalid SIB scale log2: " ++ al_str(Sc)))
        end
    end.

%% Emit the ModR/M (rm = 100) + SIB + disp0/8/32 tail of [base + idx*2^sc + disp] with `rl` in ModR/M.reg; an
%% rbp/r13 base has no disp0 form, so it keeps a disp8 of 0.
xa_enc_sib_tail_raw(Rl, B, I, Sc, Disp, Acc) ->
    Bl = xa_reg_lo(B),
    Sib = al_wrap((al_wrap((al_wrap((Sc * 64)) + al_wrap((xa_reg_lo(I) * 8)))) + xa_reg_lo(B))),
    case ((Disp =:= 0) andalso (not (Bl =:= 5))) of
        true -> al_cons(xa_pk2(xa_modrm(0, Rl, 4), Sib), Acc);
        false -> case al_truthy(xa_i8_fits(Disp)) of
            true -> al_cons(xa_pk3(xa_modrm(1, Rl, 4), Sib, Disp), Acc);
            false -> [xa_pk_u32(xa_chk_i32(Disp, "sib-disp32")) | al_cons(xa_pk2(xa_modrm(2, Rl, 4), Sib), Acc)]
        end
    end.

%% Encode a SIB vector move, load `(210 x base idx disp sc kind)` or store `(211 base idx x disp sc kind)`: kind 0
%% movupd (66 0F 10/11), 1 movdqu (F3 0F 6F/7F), 2 vmovupd ymm and 3 vmovdqu ymm (3-byte VEX.256 66/F3 0F carrying
%% ~R, ~X and ~B; vvvv unused).
xa_enc_vsib_raw(Ins, Acc) ->
    StP = (al_car(Ins) =:= 211),
    X = case al_truthy(StP) of
        true -> al_nth(3, Ins);
        false -> al_nth(1, Ins)
    end,
    B = case al_truthy(StP) of
        true -> al_nth(1, Ins);
        false -> al_nth(2, Ins)
    end,
    I = case al_truthy(StP) of
        true -> al_nth(2, Ins);
        false -> al_nth(3, Ins)
    end,
    K = al_nth(6, Ins),
    Opc = case ((K band 1) =:= 0) of
        true -> case al_truthy(StP) of
            true -> 17;
            false -> 16
        end;
        false -> case al_truthy(StP) of
            true -> 127;
            false -> 111
        end
    end,
    case (not ((K >= 0) andalso (K =< 3))) of
        true -> error(("Invalid SIB vector move kind (0..3): " ++ al_str(K)));
        false -> case (K < 2) of
            true -> xa_enc_pfx_xidx_raw(
                case (K =:= 0) of
                    true -> 102;
                    false -> 243
                end,
                Opc,
                X,
                B,
                I,
                al_nth(5, Ins),
                al_nth(4, Ins),
                Acc
            );
            false -> Xc = xa_chk_reg16(X, "vsib"),
            Bc = xa_chk_reg16(B, "vsib"),
            Ic = xa_chk_sib_idx(I, al_nth(5, Ins)),
            xa_enc_sib_tail_raw(
                xa_reg_lo(Xc),
                Bc,
                Ic,
                al_nth(5, Ins),
                al_nth(4, Ins),
                al_cons(xa_pk4(
                    196,
                    (xa_vex_b1(xa_reg_hi(Xc), xa_reg_hi(Bc), 1) bxor al_wrap((xa_reg_hi(Ic) bsl 6))),
                    xa_vex_b2_pp(0, 0, 1, al_wrap((K - 1))),
                    Opc
                ), Acc)
            )
        end
    end.

%% Encode byte conditional set (0x0F 0x90+cc r8), inserting REX=0x40 for spl/bpl/sil/dil and 0x41 for r8b..r15b.
xa_enc_setcc_raw(Cc, Dst, Acc) ->
    D = xa_chk_reg16(Dst, "setcc"),
    Opc2 = al_wrap((144 + xa_cc_code(Cc))),
    Mrm = xa_modrm(3, 0, xa_reg_lo(D)),
    case (D =< 3) of
        true -> al_cons(xa_pk3(15, Opc2, Mrm), Acc);
        false -> case (D =< 7) of
            true -> al_cons(xa_pk4(64, 15, Opc2, Mrm), Acc);
            false -> al_cons(xa_pk4(65, 15, Opc2, Mrm), Acc)
        end
    end.

%% Encode in-place byte-to-64-bit zero-extension movzx r32, r8 with proper REX for regs 4..15.
xa_enc_movzx_rb_raw(Dst, Acc) ->
    D = xa_chk_reg16(Dst, "movzx-rb"),
    Dl = xa_reg_lo(D),
    Mrm = xa_modrm(3, Dl, Dl),
    case (D =< 3) of
        true -> al_cons(xa_pk3(15, 182, Mrm), Acc);
        false -> case (D =< 7) of
            true -> al_cons(xa_pk4(64, 15, 182, Mrm), Acc);
            false -> al_cons(xa_pk4(69, 15, 182, Mrm), Acc)
        end
    end.

%% Encode sign-extended 32-bit immediate store to 64-bit memory (REX.W 0xC7 /0 [base+disp], imm32).
xa_enc_mov_mi64_raw(Base, Disp, Imm, Acc) ->
    B = xa_chk_reg16(Base, "mov-mi64"),
    I32 = xa_chk_i32(Imm, "mov-mi64"),
    Rex = xa_rex(1, 0, 0, xa_reg_hi(B)),
    _Th1 = Acc,
    _Th2 = al_cons(xa_pk2(Rex, 199), _Th1),
    _Th3 = xa_enc_mem_tail_raw(0, xa_reg_lo(B), Disp, _Th2),
    al_cons(xa_pk_u32(I32), _Th3).

%% Encode 16-bit register store to memory (0x66 [REX] 0x89 [base+disp], r16).
xa_enc_mov_mr16_raw(Base, Disp, Rs, Acc) ->
    B = xa_chk_reg16(Base, "mov-mr16"),
    R = xa_chk_reg16(Rs, "mov-mr16"),
    Rhi = xa_reg_hi(R),
    Bhi = xa_reg_hi(B),
    A1 = case ((Rhi =:= 1) orelse (Bhi =:= 1)) of
        true -> al_cons(xa_pk3(102, xa_rex(0, Rhi, 0, Bhi), 137), Acc);
        false -> al_cons(xa_pk2(102, 137), Acc)
    end,
    xa_enc_mem_tail_raw(xa_reg_lo(R), xa_reg_lo(B), Disp, A1).

%% Encode 8/16/32-to-64-bit sign-extending register move (0x0F 0xBE / 0x0F 0xBF / 0x63).
xa_enc_movsx_rr_raw(Wty, Rd, Rs, Acc) ->
    R = xa_chk_reg16(Rd, "movsx-rr"),
    S = xa_chk_reg16(Rs, "movsx-rr"),
    Rex = xa_rex(1, xa_reg_hi(R), 0, xa_reg_hi(S)),
    Mrm = xa_modrm(3, xa_reg_lo(R), xa_reg_lo(S)),
    case Wty of
        32 -> al_cons(xa_pk3(Rex, 99, Mrm), Acc);
        16 -> al_cons(xa_pk4(Rex, 15, 191, Mrm), Acc);
        8 -> al_cons(xa_pk4(Rex, 15, 190, Mrm), Acc);
        _ -> error(("movsx-rr: invalid width: " ++ al_str(Wty)))
    end.

%% Encode 13-byte GS-segment 64-bit immediate store (0x65 0x48 0xC7 0x04 0x25 off32 imm32).
xa_enc_mov_gsi64_raw(Off, Imm, Acc) ->
    O32 = xa_chk_i32(Off, "mov-gsi64-off"),
    I32 = xa_chk_i32(Imm, "mov-gsi64-imm"),
    _Th1 = Acc,
    _Th2 = al_cons(xa_pk5(101, 72, 199, 4, 37), _Th1),
    _Th3 = al_cons(xa_pk_u32(O32), _Th2),
    al_cons(xa_pk_u32(I32), _Th3).

%% Encode 2-operand 64-bit signed multiply (REX.W 0x0F 0xAF ModRM).
xa_enc_imulrr_raw(Dst, Src, Acc) ->
    Rex = xa_rex(1, xa_reg_hi(Dst), 0, xa_reg_hi(Src)),
    Mrm = xa_modrm(3, xa_reg_lo(Dst), xa_reg_lo(Src)),
    al_cons(xa_pk4(Rex, 15, 175, Mrm), Acc).

%% Encode 64-bit immediate shift, using 0xD1 with an implicit count of one.
xa_enc_shiftr_raw(Op, Dst, Cnt, Acc) ->
    Rex = xa_rex(1, 0, 0, xa_reg_hi(Dst)),
    Mrm = xa_modrm(3, xa_shift_ext(Op), xa_reg_lo(Dst)),
    case (Cnt =:= 1) of
        true -> al_cons(xa_pk3(Rex, 209, Mrm), Acc);
        false -> al_cons(xa_pk4(Rex, 193, Mrm, Cnt), Acc)
    end.

%% Encode 64-bit 0xF7 unary/wide-mul/div ops (not, neg, mul, imul, div, idiv).
xa_enc_unary_raw(Op, Dst, Acc) ->
    Rex = xa_rex(1, 0, 0, xa_reg_hi(Dst)),
    Mrm = xa_modrm(3, xa_unary_ext(Op), xa_reg_lo(Dst)),
    al_cons(xa_pk3(Rex, 247, Mrm), Acc).

%% Encode 32-bit unsigned `div r32` ([REX.B] 0xF7 /6), zero-extending quotient EAX -> RAX.
xa_enc_div32_raw(Dst, Acc) ->
    Mrm = xa_modrm(3, 6, xa_reg_lo(Dst)),
    case (Dst >= 8) of
        true -> al_cons(xa_pk3(65, 247, Mrm), Acc);
        false -> al_cons(xa_pk2(247, Mrm), Acc)
    end.

%% Encode test r64, imm using compact 8-bit test for 0..127 or REX.W 0xF7 /0 imm32 otherwise.
xa_enc_testri_raw(Dst, Imm, Acc) ->
    case ((Imm >= 0) andalso (Imm =< 127)) of
        true -> xa_enc_testri8_raw(Dst, Imm, Acc);
        false ->
            Rex = xa_rex(1, 0, 0, xa_reg_hi(Dst)),
            Mrm = xa_modrm(3, 0, xa_reg_lo(Dst)),
            al_cons(xa_pk3_u32(Rex, 247, Mrm, xa_chk_i32(Imm, "test-ri")), Acc)
    end.

%% Encode compact 8-bit test r8, imm8 (0xA8 for al, 0xF6 /0 with REX for spl..r15b).
xa_enc_testri8_raw(Dst, Imm, Acc) ->
    case (Dst =:= 0) of
        true -> al_cons(xa_pk2(168, Imm), Acc);
        false -> case (Dst =< 3) of
            true -> al_cons(xa_pk3(246, xa_modrm(3, 0, Dst), Imm), Acc);
            false -> case (Dst =< 7) of
                true -> al_cons(xa_pk4(64, 246, xa_modrm(3, 0, Dst), Imm), Acc);
                false -> al_cons(xa_pk4(65, 246, xa_modrm(3, 0, xa_reg_lo(Dst)), Imm), Acc)
            end
        end
    end.

%% Prefer the sign-extended imm8 form, then the shorter accumulator imm32 form when available.
xa_enc_aluri_raw(Op, Dst, Imm, Acc) ->
    Rex = xa_rex(1, 0, 0, xa_reg_hi(Dst)),
    Ext = xa_alu_ri_ext(Op),
    Mrm = xa_modrm(3, Ext, xa_reg_lo(Dst)),
    case al_truthy(xa_i8_fits(Imm)) of
        true -> al_cons(xa_pk4(Rex, 131, Mrm, Imm), Acc);
        false -> case (Dst =:= 0) of
            true -> al_cons(xa_pk2_u32(Rex, al_wrap((5 + al_wrap((Ext bsl 3)))), xa_chk_i32(Imm, "alu-ri")), Acc);
            false -> al_cons(xa_pk3_u32(Rex, 129, Mrm, xa_chk_i32(Imm, "alu-ri")), Acc)
        end
    end.

%% Assembler pass 1: walk numeric IR computing exact section size and recording label addresses.
%% Return nil on a symbolic opcode so callers with mixed input can normalize and retry.
xa_pass1_loop(Insts, Pos, Vbase, Tbl) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> al_cons(Pos, Tbl);
        false ->
            Ins = al_car(Insts),
            Rest = al_cdr(Insts),
            Op = al_car(Ins),
            case Op of
                0 -> xa_pass1_loop(Rest, Pos, Vbase, xa_lbl_put(al_car(al_cdr(Ins)), al_wrap((Vbase + Pos)), Tbl));
                AlCase_1 when AlCase_1 =:= 46; AlCase_1 =:= 47 -> xa_pass1_loop(Rest, al_wrap((Pos + 8)), Vbase, Tbl);
                48 -> xa_pass1_loop(Rest, al_wrap((Pos + al_len(al_car(al_cdr(Ins))))), Vbase, Tbl);
                49 -> xa_pass1_loop(Rest, al_wrap((Pos + al_car(al_cdr(Ins)))), Vbase, Tbl);
                50 -> xa_pass1_loop(Rest, al_wrap((Pos + xa_align8_pad(Pos))), Vbase, Tbl);
                _ -> case is_number(Op) of
                    true -> xa_pass1_loop(Rest, al_wrap((Pos + xa_inst_size(Ins, Pos))), Vbase, Tbl);
                    false -> nil
                end
            end
    end.

%% Fuse the all-numeric check into sizing when emitting data. A mixed stream retries from the original
%% position and label table, returning `(numeric-insts size . labels)` for pass 2. Public: src/xa_comp_mod_mir.aln
%% sizes its data the same way, so a per-module XAO build must link it.
xa_pass1_data(Insts, Pos, Vbase, Tbl) ->
    P1 = xa_pass1_loop(Insts, Pos, Vbase, Tbl),
    case (P1 =:= nil orelse P1 =:= []) of
        true ->
            Norm = xa_norm_insts_loop(Insts, nil),
            al_cons(Norm, xa_pass1_loop(Norm, Pos, Vbase, Tbl));
        false -> al_cons(Insts, P1)
    end.

%% Use one chunk for common data words. The generic encoder handles arbitrary-precision integers.
xa_push_data_u64_raw(N, Acc) ->
    case (N =:= 0) of
        true -> al_cons(-8, Acc);
        false -> case ((N >= -1152921504606846976) andalso (N =< 1152921504606846975)) of
            true -> al_cons(bytes_u64(N), Acc);
            false -> xa_push_u64_raw(N, Acc)
        end
    end.

%% Assembler pass 2: encode IR at its resolved vaddr, using one byte chunk per data word.
xa_pass2_raw_loop(Insts, Pos, Vbase, Lbls, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Insts),
            Rest = al_cdr(Insts),
            Op = al_car(Ins),
            case Op of
                0 -> xa_pass2_raw_loop(Rest, Pos, Vbase, Lbls, Acc);
                46 -> xa_pass2_raw_loop(
                    Rest,
                    al_wrap((Pos + 8)),
                    Vbase,
                    Lbls,
                    xa_push_data_u64_raw(al_car(al_cdr(Ins)), Acc)
                );
                47 -> xa_pass2_raw_loop(
                    Rest,
                    al_wrap((Pos + 8)),
                    Vbase,
                    Lbls,
                    xa_push_data_u64_raw(xa_lookup_label(al_car(al_cdr(Ins)), Lbls), Acc)
                );
                48 -> S = al_car(al_cdr(Ins)),
                N = al_len(S),
                xa_pass2_raw_loop(
                    Rest,
                    al_wrap((Pos + N)),
                    Vbase,
                    Lbls,
                    case (N =:= 0) of
                        true -> Acc;
                        false -> al_cons(S, Acc)
                    end
                );
                49 -> N_1 = al_car(al_cdr(Ins)),
                xa_pass2_raw_loop(Rest, al_wrap((Pos + N_1)), Vbase, Lbls, xa_push_zeros_raw(N_1, Acc));
                50 -> Pad = xa_align8_pad(Pos),
                xa_pass2_raw_loop(
                    Rest,
                    al_wrap((Pos + Pad)),
                    Vbase,
                    Lbls,
                    xa_push_zeros_raw(xa_align8_pad(al_wrap((Vbase + Pos))), Acc)
                );
                _ -> Sz = xa_inst_size(Ins, Pos),
                Va = al_wrap((Vbase + Pos)),
                Nacc = xa_enc_inst_raw(Ins, Va, Lbls, Acc),
                xa_pass2_raw_loop(Rest, al_wrap((Pos + Sz)), Vbase, Lbls, Nacc)
            end
    end.

%% Round a byte offset up to the next 4096-byte Linux ELF page boundary.
xa_page_align(N) ->
    Rem = al_mod(N, 4096),
    case (Rem =:= 0) of
        true -> N;
        false ->
            Diff = (4096 - Rem),
            (N + Diff)
    end.

%% Emit the 64-byte static Linux x86-64 ELF64 executable header (ET_EXEC, EM_X86_64) declaring `phnum` PHDRs at offset 64.
xa_push_elf_ehdr_phnum_raw(Entry, Phnum, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons(xa_pk4(127, 69, 76, 70), _Th1),
    _Th3 = al_cons(xa_pk4(2, 1, 1, 0), _Th2),
    _Th4 = al_cons(-8, _Th3),
    _Th5 = al_cons(xa_pk4(2, 0, 62, 0), _Th4),
    _Th6 = al_cons(xa_pk4(1, 0, 0, 0), _Th5),
    _Th7 = xa_push_u64_raw(Entry, _Th6),
    _Th8 = xa_push_u64_raw(64, _Th7),
    _Th9 = al_cons(-12, _Th8),
    _Th10 = al_cons(xa_pk4(64, 0, 56, 0), _Th9),
    _Th11 = al_cons(xa_pk_u32(Phnum), _Th10),
    al_cons(-4, _Th11).

%% Emit the 64-byte static Linux x86-64 ELF64 executable header (ET_EXEC, EM_X86_64, 2 PHDRs).
xa_push_elf_ehdr_raw(Entry, Acc) ->
    xa_push_elf_ehdr_phnum_raw(Entry, 2, Acc).

%% First code byte offset of a standard 2-PHDR ELF64 image: 64B header + 2x56B PHDRs (176B) padded to 32B (192B = 0xc0).
xa_elf_code_off() ->
    192.

%% First code byte offset of a 3-PHDR AIR ELF image: 64-byte header + 3 x 56-byte PHDRs + 40-byte JIT note (272B)
%% padded to a 32-byte boundary (288B = 0x120).
xa_elf_air_jit_code_off() ->
    288.

%% Validate that `code-off` is 32-byte aligned and >= `hdr-bytes`, returning the zero-pad byte count.
xa_elf_hdr_pad(CodeOff, HdrBytes) ->
    Pad = (CodeOff - HdrBytes),
    case ((not ((CodeOff band 31) =:= 0)) orelse (Pad < 0)) of
        true -> error(("ELF code-off not 32-byte aligned or < headers: " ++ al_str(CodeOff)));
        false -> Pad
    end.

%% Emit the PT_NOTE PHDR (file offset 232, inside the first PT_LOAD) followed by the 40-byte `ALIEN_AIR_1` note
%% (type 0x41495201) whose NUL-terminated 15-char `desc` (`M4B_X64_JIT_V01`, `A64_AIR_JIT_V01`) tags JIT-capable
%% AIR compiler binaries; it must be the last PHDR so the note bytes land at 232..272.
xa_push_air_jit_note_raw(Vbase, Desc, Acc) ->
    case (not (is_list(Desc) andalso (al_len(Desc) =:= 15))) of
        true -> error("AIR JIT ELF note descriptor must be a 15-byte string");
        false ->
            Nva = (Vbase + 232),
            _Th1 = Acc,
            _Th2 = al_cons(xa_pk_u32(4), _Th1),
            _Th3 = al_cons(xa_pk_u32(4), _Th2),
            _Th4 = xa_push_u64_raw(232, _Th3),
            _Th5 = xa_push_u64_raw(Nva, _Th4),
            _Th6 = xa_push_u64_raw(Nva, _Th5),
            _Th7 = xa_push_u64_raw(40, _Th6),
            _Th8 = xa_push_u64_raw(40, _Th7),
            _Th9 = xa_push_u64_raw(4, _Th8),
            _Th10 = al_cons(xa_pk_u32(12), _Th9),
            _Th11 = al_cons(xa_pk_u32(16), _Th10),
            _Th12 = al_cons(xa_pk_u32(1095324161), _Th11),
            _Th13 = al_cons(("ALIEN_" ++ "AIR_1"), _Th12),
            _Th14 = al_cons(-1, _Th13),
            _Th15 = al_cons(Desc, _Th14),
            al_cons(-1, _Th15)
    end.

%% Emit one 56-byte PT_LOAD ELF64 program header with 4096-byte page alignment.
xa_push_elf_phdr_raw(Flags, Off, Vaddr, Filesz, Memsz, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons(xa_pk_u32(1), _Th1),
    _Th3 = al_cons(xa_pk_u32(Flags), _Th2),
    _Th4 = xa_push_u64_raw(Off, _Th3),
    _Th5 = xa_push_u64_raw(Vaddr, _Th4),
    _Th6 = xa_push_u64_raw(Vaddr, _Th5),
    _Th7 = xa_push_u64_raw(Filesz, _Th6),
    _Th8 = xa_push_u64_raw(Memsz, _Th7),
    xa_push_u64_raw(4096, _Th8).

%% Return the non-negative magnitude of an integer for branch-relaxation distance bounds.
xa_abs_val(N) ->
    case (N < 0) of
        true -> (0 - N);
        false -> N
    end.

%% Pre-relaxation pass recording each label's initial vaddr and cumulative alignment-directive count.
xa_pass1_align_loop(Insts, Pos, Vbase, Acnt, Tbl) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> al_cons(Pos, Tbl);
        false ->
            Ins = al_car(Insts),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true ->
                    xa_pass1_align_loop(
                        al_cdr(Insts),
                        Pos,
                        Vbase,
                        Acnt,
                        xa_lbl_put(al_nth(1, Ins), al_cons(al_wrap((Vbase + Pos)), Acnt), Tbl)
                    );
                false ->
                    Sz = xa_inst_size(Ins, Pos),
                    case ((Op =:= 51) orelse (Op =:= 50)) of
                        true -> xa_pass1_align_loop(al_cdr(Insts), al_wrap((Pos + Sz)), Vbase, al_wrap((Acnt + 1)), Tbl);
                        false -> case (((Op =:= 191) orelse (Op =:= 267)) andalso al_null(al_cdr(Ins))) of
                            true -> xa_pass1_align_loop(
                                al_cdr(Insts),
                                al_wrap((Pos + Sz)),
                                Vbase,
                                al_wrap((Acnt + case (Op =:= 267) of
                                    true -> 5;
                                    false -> 3
                                end)),
                                Tbl
                            );
                            false -> xa_pass1_align_loop(al_cdr(Insts), al_wrap((Pos + Sz)), Vbase, Acnt, Tbl)
                        end
                    end
            end
    end.

%% Bound rel8 using the full signed range, accounting for the branch's own shrink on forward edges.
%% Intervening instructions never grow; each alignment directive adds <= 15B (align32 counts as 3, align64 as 5).
% local
xa_rel8_span_p(Dst, Pos, Aligns, NearSize) ->
    Gap = al_wrap((Dst - Pos)),
    Pad = al_wrap((xa_abs_val(Aligns) * 15)),
    case (Gap > 0) of
        true -> (al_wrap((al_wrap((Gap - NearSize)) + Pad)) =< 127);
        false -> (al_wrap((al_wrap((2 - Gap)) + Pad)) =< 128)
    end.

%% Test a branch's short displacement against the pre-relaxation label table.
xa_can_short_br_p(Lbl, Va, Acnt, Tbl, NearSize) ->
    Info = xa_sb_get_val(Lbl, Tbl),
    case (not (Info =:= nil orelse Info =:= [])) of
        true ->
            xa_rel8_span_p(al_car(Info), Va, al_wrap((al_cdr(Info) - Acnt)), NearSize);
        false -> nil
    end.

%% Single-pass branch relaxation: shrink qualifying jmp/jcc to 2-byte short forms while recording final label vaddrs.
xa_relax_pass1_loop(Insts, Oldp, Newp, Vbase, Acnt, Tbla, Tbl1, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> [Newp, Tbl1, lists:reverse(Acc)];
        false ->
            Ins = al_car(Insts),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true -> xa_relax_pass1_loop(
                    al_cdr(Insts),
                    Oldp,
                    Newp,
                    Vbase,
                    Acnt,
                    Tbla,
                    xa_lbl_put(al_nth(1, Ins), al_wrap((Vbase + Newp)), Tbl1),
                    al_cons(Ins, Acc)
                );
                false -> case (Op =:= 51) of
                    true -> xa_relax_p1_align16(Ins, al_cdr(Insts), Oldp, Newp, Vbase, Acnt, Tbla, Tbl1, Acc);
                    false -> case (Op =:= 50) of
                        true -> xa_relax_p1_align8(Ins, al_cdr(Insts), Oldp, Newp, Vbase, Acnt, Tbla, Tbl1, Acc);
                        false -> case (((Op =:= 191) orelse (Op =:= 267)) andalso al_null(al_cdr(Ins))) of
                            true -> M = case (Op =:= 267) of
                                true -> 63;
                                false -> 31
                            end,
                            Osz = (al_wrap((0 - Oldp)) band M),
                            Nsz = (al_wrap((0 - Newp)) band M),
                            xa_relax_pass1_loop(
                                al_cdr(Insts),
                                al_wrap((Oldp + Osz)),
                                al_wrap((Newp + Nsz)),
                                Vbase,
                                al_wrap((Acnt + case (Op =:= 267) of
                                    true -> 5;
                                    false -> 3
                                end)),
                                Tbla,
                                Tbl1,
                                al_cons([Op, Nsz], Acc)
                            );
                            false -> Va = al_wrap((Vbase + Oldp)),
                            case ((Op =:= 5) andalso al_truthy(xa_can_short_br_p(al_nth(2, Ins), Va, Acnt, Tbla, 6))) of
                                true -> xa_relax_pass1_loop(
                                    al_cdr(Insts),
                                    al_wrap((Oldp + 6)),
                                    al_wrap((Newp + 2)),
                                    Vbase,
                                    Acnt,
                                    Tbla,
                                    Tbl1,
                                    al_cons([6, al_nth(1, Ins), al_nth(2, Ins)], Acc)
                                );
                                false -> case ((Op =:= 7) andalso al_truthy(xa_can_short_br_p(al_nth(1, Ins), Va, Acnt, Tbla, 5))) of
                                    true -> xa_relax_pass1_loop(
                                        al_cdr(Insts),
                                        al_wrap((Oldp + 5)),
                                        al_wrap((Newp + 2)),
                                        Vbase,
                                        Acnt,
                                        Tbla,
                                        Tbl1,
                                        al_cons([8, al_nth(1, Ins)], Acc)
                                    );
                                    false -> Sz = xa_inst_size(Ins, Oldp),
                                    xa_relax_pass1_loop(
                                        al_cdr(Insts),
                                        al_wrap((Oldp + Sz)),
                                        al_wrap((Newp + Sz)),
                                        Vbase,
                                        Acnt,
                                        Tbla,
                                        Tbl1,
                                        al_cons(Ins, Acc)
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Track old vs relaxed 16-byte alignment padding deltas during branch relaxation.
xa_relax_p1_align16(Ins, Rem, Oldp, Newp, Vbase, Acnt, Tbla, Tbl1, Acc) ->
    Osz = xa_align16_pad(Oldp),
    Nsz = xa_align16_pad(Newp),
    xa_relax_pass1_loop(
        Rem,
        al_wrap((Oldp + Osz)),
        al_wrap((Newp + Nsz)),
        Vbase,
        al_wrap((Acnt + 1)),
        Tbla,
        Tbl1,
        al_cons(Ins, Acc)
    ).

%% Track old vs relaxed 8-byte alignment padding deltas during branch relaxation.
xa_relax_p1_align8(Ins, Rem, Oldp, Newp, Vbase, Acnt, Tbla, Tbl1, Acc) ->
    Osz = xa_align8_pad(Oldp),
    Nsz = xa_align8_pad(Newp),
    xa_relax_pass1_loop(
        Rem,
        al_wrap((Oldp + Osz)),
        al_wrap((Newp + Nsz)),
        Vbase,
        al_wrap((Acnt + 1)),
        Tbla,
        Tbl1,
        al_cons(Ins, Acc)
    ).

%% A straight-line immediate load or self-XOR already supplies the exact qword for a TC store.
%% Never look past a label (alternate entry), nor change an out-of-range immediate diagnostic.
% local
xa_x64_tc_store_src(Prev, Ins) ->
    Imm = al_nth(2, Ins),
    Op = al_car(Prev),
    case ((Op =:= 4) andalso (al_nth(2, Prev) =:= Imm) andalso al_truthy(xa_i32_fits(Imm))) of
        true -> al_car(al_cdr(Prev));
        false -> case (((Op =:= 27) orelse (Op =:= 163)) andalso
            (Imm =:= 0) andalso
            (al_car(al_cdr(Prev)) =:= al_nth(2, Prev))) of
            true -> al_car(al_cdr(Prev));
            false -> nil
        end
    end.

%% Copy just the prefix leading up to a rewrite. The unchanged tail can be shared with the original IR.
xa_x64_compact_tc_prefix(Xs, End, Acc) ->
    case (Xs =:= End) of
        true -> Acc;
        false -> xa_x64_compact_tc_prefix(al_cdr(Xs), End, al_cons(al_car(Xs), Acc))
    end.

%% Replace immediate TC stores after existing producers, saving four bytes without new instructions or clobbers.
% local
xa_x64_compact_tc_loop(Xs, Prev, Start, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_rev_prepend(Acc, Start);
        false -> case (caar(Xs) =:= 150) of
            true -> Reg = xa_x64_tc_store_src(Prev, al_car(Xs)),
            case (Reg =:= nil orelse Reg =:= []) of
                true -> xa_x64_compact_tc_loop(al_cdr(Xs), al_car(Xs), Start, Acc);
                false ->
                    xa_x64_compact_tc_loop(
                        al_cdr(Xs),
                        al_car(Xs),
                        al_cdr(Xs),
                        al_cons([71, al_car(al_cdr(al_car(Xs))), Reg], xa_x64_compact_tc_prefix(Start, Xs, Acc))
                    )
            end;
            false -> xa_x64_compact_tc_loop(al_cdr(Xs), al_car(Xs), Start, Acc)
        end
    end.

%% Compact numeric x86 code after the IR optimizers and ABI checks, before sizing and relocations.
xa_x64_compact_tc_stores(Insts) ->
    xa_x64_compact_tc_loop(Insts, nil, Insts, nil).

%% Normalize, pre-measure, and relax a code IR chunk into final size, label table, and shrunk IR.
xa_relax_code_chunk(Insts, Startpos, Vbase, Seedtbl) ->
    Ninsts = xa_x64_compact_tc_stores(xa_norm_insts(Insts)),
    P1a = xa_pass1_align_loop(Ninsts, Startpos, Vbase, 0, nil),
    xa_relax_pass1_loop(Ninsts, Startpos, Startpos, Vbase, 0, al_cdr(P1a), Seedtbl, nil).

%% Assemble code/data/bss into a 2-segment (RX text + RW data/bss) static ELF64 image at vbase 0x400000.
xa_emit_elf_core(Codeinsts, Datainsts, Bsssize) ->
    Vbase = 4194304,
    Codeoff = xa_elf_code_off(),
    Rel = xa_relax_code_chunk(Codeinsts, Codeoff, Vbase, nil),
    Codeend = al_car(Rel),
    Tbl1 = al_nth(1, Rel),
    Rcode = al_nth(2, Rel),
    Dnorm = xa_norm_insts(Datainsts),
    Dataoff = xa_page_align(Codeend),
    Datavaddr = (Vbase + Dataoff),
    P1d = xa_pass1_loop(Dnorm, 0, Datavaddr, Tbl1),
    Datasz = al_car(P1d),
    Tbl2 = al_cdr(P1d),
    Bsspad = xa_align8_pad(Datasz),
    Bssvaddr = ((Datavaddr + Datasz) + Bsspad),
    Tbl3 = xa_lbl_put("xa_bss_base", Bssvaddr, Tbl2),
    Entry = xa_lookup_label("_start", Tbl3),
    Dmemsz = ((Datasz + Bsspad) + Bsssize),
    R0 = xa_push_elf_ehdr_raw(Entry, nil),
    R1 = xa_push_elf_phdr_raw(5, 0, Vbase, Codeend, Codeend, R0),
    R2 = xa_push_elf_phdr_raw(6, Dataoff, Datavaddr, Datasz, Dmemsz, R1),
    R2p = xa_push_zeros_raw(xa_elf_hdr_pad(Codeoff, 176), R2),
    R3 = xa_pass2_raw_loop(Rcode, Codeoff, Vbase, Tbl3, R2p),
    Padlen = (Dataoff - Codeend),
    R4 = xa_push_zeros_raw(Padlen, R3),
    R5 = xa_pass2_raw_loop(Dnorm, 0, Datavaddr, Tbl3, R4),
    Chunks = lists:reverse(R5),
    Totbytes = (Dataoff + Datasz),
    Codesz = (Codeend - Codeoff),
    [Chunks, Totbytes, Codesz, Datasz, Tbl3].

%% Assemble code/data/bss into (totbytes . packed-chunks) ready for direct binary ELF output.
xa_emit_elf_packed(Codeinsts, Datainsts, Bsssize) ->
    Core = xa_emit_elf_core(Codeinsts, Datainsts, Bsssize),
    al_cons(al_nth(1, Core), al_car(Core)).

%% Initialize a streaming incremental assembler state (current-pos global-label-map reverse-chunk-acc).
xa_stream_new(Startpos, Seedtbl) ->
    [Startpos, Seedtbl, nil].

%% Emit a rel32 jmp/call opcode byte plus an unresolved (label . next-vaddr) patch placeholder.
xa_stream_push_rel5(Opc, Lbl, Vaddr, Acc) ->
    Pfx = xa_pk1(Opc),
    A1 = al_cons(Pfx, Acc),
    Nxt = al_wrap((Vaddr + 5)),
    Ref = al_cons(Lbl, Nxt),
    al_cons(Ref, A1).

%% Emit a resolved rel32 jmp/call immediately if target is known, else emit a streaming patch ref.
xa_stream_enc_rel5(Opc, Lbl, Vaddr, Lbls, Acc) ->
    Dst = xa_lbl_get_val(Lbl, Lbls),
    case (Dst =:= nil orelse Dst =:= []) of
        true -> xa_stream_push_rel5(Opc, Lbl, Vaddr, Acc);
        false -> xa_enc_rel5_dst(Opc, Lbl, Dst, Vaddr, Acc)
    end.

%% Emit a near jcc 2-byte opcode plus an unresolved (label . next-vaddr) patch placeholder.
xa_stream_push_jcc(Cc, Lbl, Vaddr, Acc) ->
    Ccnum = xa_cc_code(Cc),
    Opc2 = al_wrap((128 + Ccnum)),
    Pfx = xa_pk2(15, Opc2),
    A1 = al_cons(Pfx, Acc),
    Nxt = al_wrap((Vaddr + 6)),
    Ref = al_cons(Lbl, Nxt),
    al_cons(Ref, A1).

%% Emit a resolved near jcc immediately if target is known, else emit a streaming patch ref.
xa_stream_enc_jcc(Cc, Lbl, Vaddr, Lbls, Acc) ->
    Dst = xa_lbl_get_val(Lbl, Lbls),
    case (Dst =:= nil orelse Dst =:= []) of
        true -> xa_stream_push_jcc(Cc, Lbl, Vaddr, Acc);
        false -> xa_enc_jcc_dst(Cc, Lbl, Dst, Vaddr, Acc)
    end.

%% Emit a RIP-relative op's REX+opcode+ModRM prefix plus an unresolved (label . next-vaddr) placeholder.
xa_stream_push_ripop(Opc, R, Lbl, Vaddr, Acc) ->
    Rex = xa_rex_w1(xa_reg_hi(R), 0),
    Mrm = xa_modrm(0, xa_reg_lo(R), 5),
    Pfx = (216172782113783808 bor (Rex bor (al_wrap((Opc bsl 8)) bor al_wrap((Mrm bsl 16))))),
    A1 = al_cons(Pfx, Acc),
    Nxt = al_wrap((Vaddr + 7)),
    Ref = al_cons(Lbl, Nxt),
    al_cons(Ref, A1).

%% Emit a resolved RIP-relative op immediately if target is known, else emit a streaming patch ref.
xa_stream_enc_ripop(Opc, R, Lbl, Vaddr, Lbls, Acc) ->
    Dst = xa_lbl_get_val(Lbl, Lbls),
    case (Dst =:= nil orelse Dst =:= []) of
        true -> xa_stream_push_ripop(Opc, R, Lbl, Vaddr, Acc);
        false -> xa_enc_ripop_dst(Opc, R, Lbl, Dst, Vaddr, Acc)
    end.

%% Emit a resolved RIP-relative movdqu load if target is known, else emit prefix + streaming rel32 patch ref.
xa_stream_enc_movdqu_xrip(Xmm, Lbl, Vaddr, Lbls, Acc) ->
    Dst = xa_lbl_get_val(Lbl, Lbls),
    case (Dst =:= nil orelse Dst =:= []) of
        true ->
            X = xa_chk_reg16(Xmm, "movdqu-xrip"),
            Hi = xa_reg_hi(X),
            Mrm = xa_modrm(0, xa_reg_lo(X), 5),
            Sz = case (Hi =:= 1) of
                true -> 9;
                false -> 8
            end,
            Pfx = case (Hi =:= 1) of
                true -> xa_pk5(243, 68, 15, 111, Mrm);
                false -> xa_pk4(243, 15, 111, Mrm)
            end,
            [al_cons(Lbl, al_wrap((Vaddr + Sz))) | al_cons(Pfx, Acc)];
        false -> xa_enc_movdqu_xrip_dst(Xmm, Lbl, Dst, Vaddr, Acc)
    end.

%% Packs a pass-1 byte offset and alignment count into one fixnum `(pos << 20) | acnt` (falling back to a
%% cons pair) for allocation-free short-branch checks.
xa_pack_pos_acnt(Pos, Acnt) ->
    case ((Pos >= 0) andalso (Pos < 1099511627776) andalso (Acnt >= 0) andalso (Acnt < 1048576)) of
        true -> (al_wrap((Pos bsl 20)) bor Acnt);
        false -> al_cons(Pos, Acnt)
    end.

%% Apply the same rel8 bound to the compact streaming label table.
xa_can_short_br_pos_p(Lbl, Pos, Acnt, Tbl, NearSize) ->
    Info = xa_lbl_get_val(Lbl, Tbl),
    case (Info =:= nil orelse Info =:= []) of
        true -> nil;
        false ->
            Dstp = case (is_list(Info) andalso Info =/= []) of
                true -> al_car(Info);
                false -> (Info bsr 20)
            end,
            Dstac = case (is_list(Info) andalso Info =/= []) of
                true -> al_cdr(Info);
                false -> (Info band 1048575)
            end,
            xa_rel8_span_p(Dstp, Pos, al_wrap((Dstac - Acnt)), NearSize)
    end.

%% Fused pass-1 scan over one function's numeric IR. The public cursor is a byte run since the last event;
%% the inner loop keeps the run's origin fixed and only computes its length when it records an event.
xa_stream_pass1_align_fn(Insts, Pos, Run, Evts, Meta) ->
    xa_stream_pass1_align_cursor(Insts, Pos, al_wrap((Pos - Run)), Evts, Meta).

%% Sizes instructions and records compact label, branch and alignment events. `meta` packs
%% hasbr|acnt<<1|nlbls<<21. Returns nil if symbolic opcodes require normalization.
% local
xa_stream_pass1_align_cursor(Insts, Pos, Origin, Evts, Meta) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> [Pos, al_wrap((Pos - Origin)), Evts, (Meta bsr 21), (not ((Meta band 1) =:= 0))];
        false ->
            Ins = al_car(Insts),
            Rest = al_cdr(Insts),
            Op = al_car(Ins),
            case Op of
                0 -> Lbl = al_car(al_cdr(Ins)),
                Pa = xa_pack_pos_acnt(Pos, ((Meta bsr 1) band 1048575)),
                xa_stream_pass1_align_cursor(
                    Rest,
                    Pos,
                    Pos,
                    al_cons([al_wrap((al_wrap((Pos - Origin)) bsl 6)) | al_cons(Pa, Lbl)], Evts),
                    al_wrap((Meta + 2097152))
                );
                AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 22; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 28; AlCase_1 =:= 29; AlCase_1 =:= 30 -> xa_stream_pass1_align_cursor(Rest, al_wrap((Pos + 3)), Origin, Evts, Meta);
                AlCase_2 when AlCase_2 =:= 2; AlCase_2 =:= 14 -> T1 = al_cdr(Ins),
                T2 = al_cdr(T1),
                Bl = (al_car(T2) band 7),
                Disp = al_car(al_cdr(T2)),
                Sib = case (Bl =:= 4) of
                    true -> 1;
                    false -> 0
                end,
                Sz = case ((Disp =:= 0) andalso (not (Bl =:= 5))) of
                    true -> al_wrap((3 + Sib));
                    false -> case ((Disp >= -128) andalso (Disp =< 127)) of
                        true -> al_wrap((4 + Sib));
                        false -> al_wrap((7 + Sib))
                    end
                end,
                xa_stream_pass1_align_cursor(Rest, al_wrap((Pos + Sz)), Origin, Evts, Meta);
                AlCase_3 when AlCase_3 =:= 3; AlCase_3 =:= 39 -> T1_1 = al_cdr(Ins),
                Bl_1 = (al_car(T1_1) band 7),
                Disp_1 = al_car(al_cdr(T1_1)),
                Sib_1 = case (Bl_1 =:= 4) of
                    true -> 1;
                    false -> 0
                end,
                Sz_1 = case ((Disp_1 =:= 0) andalso (not (Bl_1 =:= 5))) of
                    true -> al_wrap((3 + Sib_1));
                    false -> case ((Disp_1 >= -128) andalso (Disp_1 =< 127)) of
                        true -> al_wrap((4 + Sib_1));
                        false -> al_wrap((7 + Sib_1))
                    end
                end,
                xa_stream_pass1_align_cursor(Rest, al_wrap((Pos + Sz_1)), Origin, Evts, Meta);
                4 -> T1_2 = al_cdr(Ins),
                Sz_2 = xa_movri_size(al_car(T1_2), al_car(al_cdr(T1_2))),
                xa_stream_pass1_align_cursor(Rest, al_wrap((Pos + Sz_2)), Origin, Evts, Meta);
                5 -> Lbl_1 = al_car(al_cdr(al_cdr(Ins))),
                Pa_1 = xa_pack_pos_acnt(Pos, ((Meta bsr 1) band 1048575)),
                Next = al_wrap((Pos + 6)),
                xa_stream_pass1_align_cursor(
                    Rest,
                    Next,
                    Next,
                    al_cons([(al_wrap((al_wrap((Pos - Origin)) bsl 6)) bor 5) | al_cons(Pa_1, Lbl_1)], Evts),
                    (Meta bor 1)
                );
                AlCase_4 when AlCase_4 =:= 6; AlCase_4 =:= 8 -> xa_stream_pass1_align_cursor(Rest, al_wrap((Pos + 2)), Origin, Evts, Meta);
                7 -> Lbl_2 = al_car(al_cdr(Ins)),
                Pa_2 = xa_pack_pos_acnt(Pos, ((Meta bsr 1) band 1048575)),
                Next_1 = al_wrap((Pos + 5)),
                xa_stream_pass1_align_cursor(
                    Rest,
                    Next_1,
                    Next_1,
                    al_cons([(al_wrap((al_wrap((Pos - Origin)) bsl 6)) bor 7) | al_cons(Pa_2, Lbl_2)], Evts),
                    (Meta bor 1)
                );
                9 -> xa_stream_pass1_align_cursor(Rest, al_wrap((Pos + 5)), Origin, Evts, Meta);
                AlCase_5 when AlCase_5 =:= 10; AlCase_5 =:= 11; AlCase_5 =:= 12; AlCase_5 =:= 31; AlCase_5 =:= 32; AlCase_5 =:= 33; AlCase_5 =:= 266 -> Args = al_cdr(Ins),
                Sz_3 = case (Op =:= 266) of
                    true -> xa_add32ri_size(al_car(Args), al_car(al_cdr(Args)));
                    false -> xa_aluri_size(al_car(Args), al_car(al_cdr(Args)))
                end,
                xa_stream_pass1_align_cursor(Rest, al_wrap((Pos + Sz_3)), Origin, Evts, Meta);
                13 -> T1_3 = al_cdr(Ins),
                Sz_4 = xa_testri_size(al_car(T1_3), al_car(al_cdr(T1_3))),
                xa_stream_pass1_align_cursor(Rest, al_wrap((Pos + Sz_4)), Origin, Evts, Meta);
                AlCase_6 when AlCase_6 =:= 15; AlCase_6 =:= 16; AlCase_6 =:= 17 -> xa_stream_pass1_align_cursor(Rest, al_wrap((Pos + 7)), Origin, Evts, Meta);
                AlCase_7 when AlCase_7 =:= 18; AlCase_7 =:= 19 -> Sz_5 = case (al_car(al_cdr(Ins)) >= 8) of
                    true -> 2;
                    false -> 1
                end,
                xa_stream_pass1_align_cursor(Rest, al_wrap((Pos + Sz_5)), Origin, Evts, Meta);
                21 -> xa_stream_pass1_align_cursor(Rest, al_wrap((Pos + 1)), Origin, Evts, Meta);
                AlCase_8 when AlCase_8 =:= 34; AlCase_8 =:= 35; AlCase_8 =:= 36 -> xa_stream_pass1_align_cursor(
                    Rest,
                    al_wrap((Pos + xa_shiftri_size(al_nth(2, Ins)))),
                    Origin,
                    Evts,
                    Meta
                );
                37 -> xa_stream_pass1_align_cursor(Rest, al_wrap((Pos + 4)), Origin, Evts, Meta);
                AlCase_9 when AlCase_9 =:= 50; AlCase_9 =:= 51 -> Next_2 = al_wrap((Pos + case (Op =:= 51) of
    true -> xa_align16_pad(Pos);
    false -> xa_align8_pad(Pos)
end)),
                xa_stream_pass1_align_cursor(
                    Rest,
                    Next_2,
                    Next_2,
                    al_cons((al_wrap((al_wrap((Pos - Origin)) bsl 6)) bor Op), Evts),
                    al_wrap((Meta + 2))
                );
                _ -> case (((Op =:= 191) orelse (Op =:= 267)) andalso al_null(al_cdr(Ins))) of
                    true -> M = case (Op =:= 267) of
                        true -> 63;
                        false -> 31
                    end,
                    Next_3 = al_wrap((Pos + (al_wrap((0 - Pos)) band M))),
                    xa_stream_pass1_align_cursor(
                        Rest,
                        Next_3,
                        Next_3,
                        al_cons((al_wrap((al_wrap((Pos - Origin)) bsl 6)) bor M), Evts),
                        al_wrap((Meta + case (Op =:= 267) of
                            true -> 10;
                            false -> 6
                        end))
                    );
                    false -> case is_number(Op) of
                        true -> xa_stream_pass1_align_cursor(Rest, al_wrap((Pos + xa_inst_size(Ins, Pos))), Origin, Evts, Meta);
                        false -> nil
                    end
                end
            end
    end.

%% Populates a hash map of label -> packed `(pos, acnt)` from compact pass-1 events for branch-relaxation lookup (>8 labels).
xa_build_tbla_map(Fevts, Tbl) ->
    case (Fevts =:= nil orelse Fevts =:= []) of
        true -> Tbl;
        false ->
            Ev = al_car(Fevts),
            case ((is_list(Ev) andalso Ev =/= []) andalso ((al_car(Ev) band 63) =:= 0)) of
                true ->
                    Pl = al_cdr(Ev),
                    xa_build_tbla_map(al_cdr(Fevts), al_put(Tbl, al_cdr(Pl), al_car(Pl)));
                false -> xa_build_tbla_map(al_cdr(Fevts), Tbl)
            end
    end.

%% Builds an alist of `(lbl . packed (pos, acnt))` from compact pass-1 events for branch relaxation (<=8 labels).
xa_build_tbla_alist(Fevts, Tbl) ->
    case (Fevts =:= nil orelse Fevts =:= []) of
        true -> Tbl;
        false ->
            Ev = al_car(Fevts),
            case ((is_list(Ev) andalso Ev =/= []) andalso ((al_car(Ev) band 63) =:= 0)) of
                true ->
                    Pl = al_cdr(Ev),
                    xa_build_tbla_alist(al_cdr(Fevts), al_cons(al_cons(al_cdr(Pl), al_car(Pl)), Tbl));
                false -> xa_build_tbla_alist(al_cdr(Fevts), Tbl)
            end
    end.

%% Commits final global and local label virtual addresses directly from compact pass-1 events when a function has no relaxable branches.
xa_apply_evts_nobr(Fevts, Vbase, Usemap, Gtbl, Ltbl) ->
    case (Fevts =:= nil orelse Fevts =:= []) of
        true -> al_cons(Gtbl, Ltbl);
        false ->
            Ev = al_car(Fevts),
            case ((is_list(Ev) andalso Ev =/= []) andalso ((al_car(Ev) band 63) =:= 0)) of
                true ->
                    Pl = al_cdr(Ev),
                    Pa = al_car(Pl),
                    Lbl = al_cdr(Pl),
                    Pos = case (is_list(Pa) andalso Pa =/= []) of
                        true -> al_car(Pa);
                        false -> (Pa bsr 20)
                    end,
                    Addr = al_wrap((Vbase + Pos)),
                    case is_number(Lbl) of
                        true ->
                            xa_apply_evts_nobr(
                                al_cdr(Fevts),
                                Vbase,
                                Usemap,
                                Gtbl,
                                case al_truthy(Usemap) of
                                    true -> al_put(Ltbl, Lbl, Addr);
                                    false -> al_cons(al_cons(Lbl, Addr), Ltbl)
                                end
                            );
                        false ->
                            xa_apply_evts_nobr(
                                al_cdr(Fevts),
                                Vbase,
                                Usemap,
                                al_put(case (Gtbl =:= nil orelse Gtbl =:= []) of
                                    true -> #{};
                                    false -> Gtbl
                                end, Lbl, Addr),
                                Ltbl
                            )
                    end;
                false -> xa_apply_evts_nobr(al_cdr(Fevts), Vbase, Usemap, Gtbl, Ltbl)
            end
    end.

%% Relax and stream-encode a top-level IR chunk, updating position, global labels, and chunk accumulator.
xa_stream_add_ir(Insts, Vbase, Sst) ->
    xa_stream_add_fn_ir(Insts, Vbase, Sst).

%% Walks compact pass-1 events in one pass to relax eligible `jcc`/`jmp` branches to 2-byte `rel8` form, recompute
%% align padding and label addresses, and record per-branch short flags.
xa_relax_fn_events(Evts, Newp, Vbase, Tbla, Usemap, Gtbl, Ltbl, Brflags) ->
    case (Evts =:= nil orelse Evts =:= []) of
        true -> [Newp, Gtbl, Ltbl, lists:reverse(Brflags)];
        false ->
            Ev = al_car(Evts),
            Rest = al_cdr(Evts),
            case (is_list(Ev) andalso Ev =/= []) of
                true ->
                    Hdr = al_car(Ev),
                    Op = (Hdr band 63),
                    P0 = al_wrap((Newp + (Hdr bsr 6))),
                    Pl = al_cdr(Ev),
                    Pa = al_car(Pl),
                    Lbl = al_cdr(Pl),
                    case Op of
                        0 -> Addr = al_wrap((Vbase + P0)),
                        case is_number(Lbl) of
                            true ->
                                xa_relax_fn_events(
                                    Rest,
                                    P0,
                                    Vbase,
                                    Tbla,
                                    Usemap,
                                    Gtbl,
                                    case al_truthy(Usemap) of
                                        true -> al_put(Ltbl, Lbl, Addr);
                                        false -> al_cons(al_cons(Lbl, Addr), Ltbl)
                                    end,
                                    Brflags
                                );
                            false ->
                                xa_relax_fn_events(
                                    Rest,
                                    P0,
                                    Vbase,
                                    Tbla,
                                    Usemap,
                                    al_put(case (Gtbl =:= nil orelse Gtbl =:= []) of
                                        true -> #{};
                                        false -> Gtbl
                                    end, Lbl, Addr),
                                    Ltbl,
                                    Brflags
                                )
                        end;
                        5 -> Oldp = case (is_list(Pa) andalso Pa =/= []) of
                            true -> al_car(Pa);
                            false -> (Pa bsr 20)
                        end,
                        Acnt = case (is_list(Pa) andalso Pa =/= []) of
                            true -> al_cdr(Pa);
                            false -> (Pa band 1048575)
                        end,
                        case al_truthy(xa_can_short_br_pos_p(Lbl, Oldp, Acnt, Tbla, 6)) of
                            true -> xa_relax_fn_events(Rest, al_wrap((P0 + 2)), Vbase, Tbla, Usemap, Gtbl, Ltbl, al_cons(true, Brflags));
                            false -> xa_relax_fn_events(Rest, al_wrap((P0 + 6)), Vbase, Tbla, Usemap, Gtbl, Ltbl, al_cons(nil, Brflags))
                        end;
                        _ -> Oldp_1 = case (is_list(Pa) andalso Pa =/= []) of
                            true -> al_car(Pa);
                            false -> (Pa bsr 20)
                        end,
                        Acnt_1 = case (is_list(Pa) andalso Pa =/= []) of
                            true -> al_cdr(Pa);
                            false -> (Pa band 1048575)
                        end,
                        case al_truthy(xa_can_short_br_pos_p(Lbl, Oldp_1, Acnt_1, Tbla, 5)) of
                            true -> xa_relax_fn_events(Rest, al_wrap((P0 + 2)), Vbase, Tbla, Usemap, Gtbl, Ltbl, al_cons(true, Brflags));
                            false -> xa_relax_fn_events(Rest, al_wrap((P0 + 5)), Vbase, Tbla, Usemap, Gtbl, Ltbl, al_cons(nil, Brflags))
                        end
                    end;
                false ->
                    Op_1 = (Ev band 63),
                    P0_1 = al_wrap((Newp + (Ev bsr 6))),
                    case (Op_1 =:= 51) of
                        true -> xa_relax_fn_events(
                            Rest,
                            al_wrap((P0_1 + xa_align16_pad(P0_1))),
                            Vbase,
                            Tbla,
                            Usemap,
                            Gtbl,
                            Ltbl,
                            Brflags
                        );
                        false -> case (Op_1 =:= 31) of
                            true -> xa_relax_fn_events(
                                Rest,
                                al_wrap((P0_1 + xa_align32_pad(P0_1))),
                                Vbase,
                                Tbla,
                                Usemap,
                                Gtbl,
                                Ltbl,
                                Brflags
                            );
                            false -> case (Op_1 =:= 63) of
                                true -> xa_relax_fn_events(
                                    Rest,
                                    al_wrap((P0_1 + xa_align64_pad(P0_1))),
                                    Vbase,
                                    Tbla,
                                    Usemap,
                                    Gtbl,
                                    Ltbl,
                                    Brflags
                                );
                                false -> xa_relax_fn_events(
                                    Rest,
                                    al_wrap((P0_1 + xa_align8_pad(P0_1))),
                                    Vbase,
                                    Tbla,
                                    Usemap,
                                    Gtbl,
                                    Ltbl,
                                    Brflags
                                )
                            end
                        end
                    end
            end
    end.

%% Per-function streaming encoder routing numeric local labels to ltbl and named labels to gtbl.
xa_stream_fn_enc_inst(Ins, Vaddr, Gtbl, Ltbl, Acc) ->
    Op = al_car(Ins),
    case Op of
        7 -> Lbl = al_nth(1, Ins),
        xa_stream_enc_rel5(
            233,
            Lbl,
            Vaddr,
            case is_number(Lbl) of
                true -> Ltbl;
                false -> Gtbl
            end,
            Acc
        );
        9 -> Lbl_1 = al_nth(1, Ins),
        xa_stream_enc_rel5(
            232,
            Lbl_1,
            Vaddr,
            case is_number(Lbl_1) of
                true -> Ltbl;
                false -> Gtbl
            end,
            Acc
        );
        5 -> Lbl_2 = al_nth(2, Ins),
        xa_stream_enc_jcc(
            al_nth(1, Ins),
            Lbl_2,
            Vaddr,
            case is_number(Lbl_2) of
                true -> Ltbl;
                false -> Gtbl
            end,
            Acc
        );
        15 -> Lbl_3 = al_nth(2, Ins),
        xa_stream_enc_ripop(
            141,
            al_nth(1, Ins),
            Lbl_3,
            Vaddr,
            case is_number(Lbl_3) of
                true -> Ltbl;
                false -> Gtbl
            end,
            Acc
        );
        16 -> Lbl_4 = al_nth(2, Ins),
        xa_stream_enc_ripop(
            139,
            al_nth(1, Ins),
            Lbl_4,
            Vaddr,
            case is_number(Lbl_4) of
                true -> Ltbl;
                false -> Gtbl
            end,
            Acc
        );
        17 -> Lbl_5 = al_nth(1, Ins),
        xa_stream_enc_ripop(
            137,
            al_nth(2, Ins),
            Lbl_5,
            Vaddr,
            case is_number(Lbl_5) of
                true -> Ltbl;
                false -> Gtbl
            end,
            Acc
        );
        180 -> Lbl_6 = al_nth(2, Ins),
        xa_stream_enc_movdqu_xrip(
            al_nth(1, Ins),
            Lbl_6,
            Vaddr,
            case is_number(Lbl_6) of
                true -> Ltbl;
                false -> Gtbl
            end,
            Acc
        );
        6 -> Lbl_7 = al_nth(2, Ins),
        xa_enc_jccs_raw(
            al_nth(1, Ins),
            Lbl_7,
            Vaddr,
            case is_number(Lbl_7) of
                true -> Ltbl;
                false -> Gtbl
            end,
            Acc
        );
        8 -> Lbl_8 = al_nth(1, Ins),
        xa_enc_jmps_raw_to(
            Lbl_8,
            Vaddr,
            case is_number(Lbl_8) of
                true -> Ltbl;
                false -> Gtbl
            end,
            Acc
        );
        47 -> Lbl_9 = al_nth(1, Ins),
        xa_enc_inst_raw(
            Ins,
            Vaddr,
            case is_number(Lbl_9) of
                true -> Ltbl;
                false -> Gtbl
            end,
            Acc
        );
        _ -> xa_enc_inst_raw(Ins, Vaddr, Gtbl, Acc)
    end.

%% 6-register direct self-TCO pass-2 encoder for one function's relaxed IR (valid whenever `vbase` is 16-byte aligned).
%% Inlines the hot `memop`/`movri`/`aluri`/`testri` encoders to eliminate mutual tail-call frame churn.
xa_stream_fn_pass2_loop(Insts, Va, Gtbl, Ltbl, Brflags, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Insts),
            Rest = al_cdr(Insts),
            Op = al_car(Ins),
            case Op of
                0 -> xa_stream_fn_pass2_loop(Rest, Va, Gtbl, Ltbl, Brflags, Acc);
                1 -> Fields = al_cdr(Ins),
                xa_stream_fn_pass2_loop(
                    Rest,
                    al_wrap((Va + 3)),
                    Gtbl,
                    Ltbl,
                    Brflags,
                    al_cons(xa_enc_rr_word(137, al_car(Fields), al_car(al_cdr(Fields))), Acc)
                );
                AlCase_1 when AlCase_1 =:= 2; AlCase_1 =:= 14 -> T1 = al_cdr(Ins),
                T2 = al_cdr(T1),
                R = al_car(T1),
                Base = al_car(T2),
                Disp = al_car(al_cdr(T2)),
                Opc8 = case (Op =:= 2) of
                    true -> 35584;
                    false -> 36096
                end,
                Bl = (Base band 7),
                Hassib = (Bl =:= 4),
                Rex = (case (R >= 8) of
    true -> 76;
    false -> 72
end bor case (Base >= 8) of
    true -> 1;
    false -> 0
end),
                Hdr = ((Rex bor Opc8) bor al_wrap(((al_wrap(((R band 7) bsl 3)) bor Bl) bsl 16))),
                case ((Disp =:= 0) andalso (not (Bl =:= 5))) of
                    true -> case al_truthy(Hassib) of
                        true ->
                            xa_stream_fn_pass2_loop(
                                Rest,
                                al_wrap((Va + 4)),
                                Gtbl,
                                Ltbl,
                                Brflags,
                                al_cons((288230376755691520 bor Hdr), Acc)
                            );
                        false ->
                            xa_stream_fn_pass2_loop(
                                Rest,
                                al_wrap((Va + 3)),
                                Gtbl,
                                Ltbl,
                                Brflags,
                                al_cons((216172782113783808 bor Hdr), Acc)
                            )
                    end;
                    false -> case ((Disp >= -128) andalso (Disp =< 127)) of
                        true -> H3 = (Hdr bor 4194304),
                        case al_truthy(Hassib) of
                            true ->
                                xa_stream_fn_pass2_loop(
                                    Rest,
                                    al_wrap((Va + 5)),
                                    Gtbl,
                                    Ltbl,
                                    Brflags,
                                    al_cons((360287970793619456 bor (H3 bor al_wrap(((Disp band 255) bsl 32)))), Acc)
                                );
                            false ->
                                xa_stream_fn_pass2_loop(
                                    Rest,
                                    al_wrap((Va + 4)),
                                    Gtbl,
                                    Ltbl,
                                    Brflags,
                                    al_cons((288230376151711744 bor (H3 bor al_wrap(((Disp band 255) bsl 24)))), Acc)
                                )
                        end;
                        false -> D32 = (xa_chk_i32(Disp, "mem32") band 4294967295),
                        H3_1 = (Hdr bor 8388608),
                        case al_truthy(Hassib) of
                            true ->
                                xa_stream_fn_pass2_loop(
                                    Rest,
                                    al_wrap((Va + 8)),
                                    Gtbl,
                                    Ltbl,
                                    Brflags,
                                    [(360287970189639716 bor al_wrap((D32 bsl 8))) | al_cons((216172782113783808 bor H3_1), Acc)]
                                );
                            false ->
                                xa_stream_fn_pass2_loop(
                                    Rest,
                                    al_wrap((Va + 7)),
                                    Gtbl,
                                    Ltbl,
                                    Brflags,
                                    al_cons((504403158265495552 bor (H3_1 bor al_wrap((D32 bsl 24)))), Acc)
                                )
                        end
                    end
                end;
                AlCase_2 when AlCase_2 =:= 3; AlCase_2 =:= 39 -> T1_1 = al_cdr(Ins),
                T2_1 = al_cdr(T1_1),
                Base_1 = al_car(T1_1),
                Disp_1 = al_car(T2_1),
                R_1 = al_car(al_cdr(T2_1)),
                Is3 = (Op =:= 3),
                Opc8_1 = case al_truthy(Is3) of
                    true -> 35072;
                    false -> 34816
                end,
                Bl_1 = (Base_1 band 7),
                Hassib_1 = (Bl_1 =:= 4),
                Rex_1 = (case al_truthy(Is3) of
    true -> 72;
    false -> 64
end bor (case (R_1 >= 8) of
    true -> 4;
    false -> 0
end bor case (Base_1 >= 8) of
    true -> 1;
    false -> 0
end)),
                Hdr_1 = ((Rex_1 bor Opc8_1) bor al_wrap(((al_wrap(((R_1 band 7) bsl 3)) bor Bl_1) bsl 16))),
                case ((Disp_1 =:= 0) andalso (not (Bl_1 =:= 5))) of
                    true -> case al_truthy(Hassib_1) of
                        true ->
                            xa_stream_fn_pass2_loop(
                                Rest,
                                al_wrap((Va + 4)),
                                Gtbl,
                                Ltbl,
                                Brflags,
                                al_cons((288230376755691520 bor Hdr_1), Acc)
                            );
                        false ->
                            xa_stream_fn_pass2_loop(
                                Rest,
                                al_wrap((Va + 3)),
                                Gtbl,
                                Ltbl,
                                Brflags,
                                al_cons((216172782113783808 bor Hdr_1), Acc)
                            )
                    end;
                    false -> case ((Disp_1 >= -128) andalso (Disp_1 =< 127)) of
                        true -> H3_2 = (Hdr_1 bor 4194304),
                        case al_truthy(Hassib_1) of
                            true ->
                                xa_stream_fn_pass2_loop(
                                    Rest,
                                    al_wrap((Va + 5)),
                                    Gtbl,
                                    Ltbl,
                                    Brflags,
                                    al_cons((360287970793619456 bor (H3_2 bor al_wrap(((Disp_1 band 255) bsl 32)))), Acc)
                                );
                            false ->
                                xa_stream_fn_pass2_loop(
                                    Rest,
                                    al_wrap((Va + 4)),
                                    Gtbl,
                                    Ltbl,
                                    Brflags,
                                    al_cons((288230376151711744 bor (H3_2 bor al_wrap(((Disp_1 band 255) bsl 24)))), Acc)
                                )
                        end;
                        false -> D32_1 = (xa_chk_i32(Disp_1, "mem32") band 4294967295),
                        H3_3 = (Hdr_1 bor 8388608),
                        case al_truthy(Hassib_1) of
                            true ->
                                xa_stream_fn_pass2_loop(
                                    Rest,
                                    al_wrap((Va + 8)),
                                    Gtbl,
                                    Ltbl,
                                    Brflags,
                                    [(360287970189639716 bor al_wrap((D32_1 bsl 8))) | al_cons((216172782113783808 bor H3_3), Acc)]
                                );
                            false ->
                                xa_stream_fn_pass2_loop(
                                    Rest,
                                    al_wrap((Va + 7)),
                                    Gtbl,
                                    Ltbl,
                                    Brflags,
                                    al_cons((504403158265495552 bor (H3_3 bor al_wrap((D32_1 bsl 24)))), Acc)
                                )
                        end
                    end
                end;
                4 -> T1_2 = al_cdr(Ins),
                Dst = al_car(T1_2),
                Imm = al_car(al_cdr(T1_2)),
                Hi = xa_reg_hi(Dst),
                Dlo = xa_reg_lo(Dst),
                case al_truthy(xa_u32_fits(Imm)) of
                    true ->
                        Opb = al_wrap((184 + Dlo)),
                        case (Hi =:= 1) of
                            true ->
                                xa_stream_fn_pass2_loop(
                                    Rest,
                                    al_wrap((Va + 6)),
                                    Gtbl,
                                    Ltbl,
                                    Brflags,
                                    al_cons((432345564227567681 bor (al_wrap((Opb bsl 8)) bor al_wrap((Imm bsl 16)))), Acc)
                                );
                            false ->
                                xa_stream_fn_pass2_loop(
                                    Rest,
                                    al_wrap((Va + 5)),
                                    Gtbl,
                                    Ltbl,
                                    Brflags,
                                    al_cons((360287970189639680 bor (Opb bor al_wrap((Imm bsl 8)))), Acc)
                                )
                        end;
                    false ->
                        Rex_2 = xa_rex_b(Hi),
                        case al_truthy(xa_i32_fits(Imm)) of
                            true ->
                                xa_stream_fn_pass2_loop(
                                    Rest,
                                    al_wrap((Va + 7)),
                                    Gtbl,
                                    Ltbl,
                                    Brflags,
                                    al_cons((504403158265546496 bor (Rex_2 bor (al_wrap((xa_modrm(3, 0, Dlo) bsl 16)) bor al_wrap(((Imm band 4294967295) bsl 24))))), Acc)
                                );
                            false ->
                                xa_stream_fn_pass2_loop(
                                    Rest,
                                    al_wrap((Va + 10)),
                                    Gtbl,
                                    Ltbl,
                                    Brflags,
                                    xa_push_u64_raw(Imm, al_cons(xa_pk2(Rex_2, al_wrap((184 + Dlo))), Acc))
                                )
                        end
                end;
                5 -> T1_3 = al_cdr(Ins),
                Cc = al_car(T1_3),
                Lbl = al_car(al_cdr(T1_3)),
                Issh = case (is_list(Brflags) andalso Brflags =/= []) of true -> al_car(Brflags); false -> nil end,
                Nbr = case (is_list(Brflags) andalso Brflags =/= []) of
                    true -> al_cdr(Brflags);
                    false -> nil
                end,
                case al_truthy(Issh) of
                    true ->
                        xa_stream_fn_pass2_loop(
                            Rest,
                            al_wrap((Va + 2)),
                            Gtbl,
                            Ltbl,
                            Nbr,
                            xa_enc_jccs_raw(
                                Cc,
                                Lbl,
                                Va,
                                case is_number(Lbl) of
                                    true -> Ltbl;
                                    false -> Gtbl
                                end,
                                Acc
                            )
                        );
                    false ->
                        xa_stream_fn_pass2_loop(
                            Rest,
                            al_wrap((Va + 6)),
                            Gtbl,
                            Ltbl,
                            Nbr,
                            xa_stream_enc_jcc(
                                Cc,
                                Lbl,
                                Va,
                                case is_number(Lbl) of
                                    true -> Ltbl;
                                    false -> Gtbl
                                end,
                                Acc
                            )
                        )
                end;
                6 -> T1_4 = al_cdr(Ins),
                Cc_1 = al_car(T1_4),
                Lbl_1 = al_car(al_cdr(T1_4)),
                xa_stream_fn_pass2_loop(
                    Rest,
                    al_wrap((Va + 2)),
                    Gtbl,
                    Ltbl,
                    Brflags,
                    xa_enc_jccs_raw(
                        Cc_1,
                        Lbl_1,
                        Va,
                        case is_number(Lbl_1) of
                            true -> Ltbl;
                            false -> Gtbl
                        end,
                        Acc
                    )
                );
                7 -> Lbl_2 = al_car(al_cdr(Ins)),
                Issh_1 = case (is_list(Brflags) andalso Brflags =/= []) of true -> al_car(Brflags); false -> nil end,
                Nbr_1 = case (is_list(Brflags) andalso Brflags =/= []) of
                    true -> al_cdr(Brflags);
                    false -> nil
                end,
                case al_truthy(Issh_1) of
                    true ->
                        xa_stream_fn_pass2_loop(
                            Rest,
                            al_wrap((Va + 2)),
                            Gtbl,
                            Ltbl,
                            Nbr_1,
                            xa_enc_jmps_raw_to(
                                Lbl_2,
                                Va,
                                case is_number(Lbl_2) of
                                    true -> Ltbl;
                                    false -> Gtbl
                                end,
                                Acc
                            )
                        );
                    false ->
                        xa_stream_fn_pass2_loop(
                            Rest,
                            al_wrap((Va + 5)),
                            Gtbl,
                            Ltbl,
                            Nbr_1,
                            xa_stream_enc_rel5(
                                233,
                                Lbl_2,
                                Va,
                                case is_number(Lbl_2) of
                                    true -> Ltbl;
                                    false -> Gtbl
                                end,
                                Acc
                            )
                        )
                end;
                8 -> Lbl_3 = al_car(al_cdr(Ins)),
                xa_stream_fn_pass2_loop(
                    Rest,
                    al_wrap((Va + 2)),
                    Gtbl,
                    Ltbl,
                    Brflags,
                    xa_enc_jmps_raw_to(
                        Lbl_3,
                        Va,
                        case is_number(Lbl_3) of
                            true -> Ltbl;
                            false -> Gtbl
                        end,
                        Acc
                    )
                );
                9 -> Lbl_4 = al_car(al_cdr(Ins)),
                xa_stream_fn_pass2_loop(
                    Rest,
                    al_wrap((Va + 5)),
                    Gtbl,
                    Ltbl,
                    Brflags,
                    xa_stream_enc_rel5(
                        232,
                        Lbl_4,
                        Va,
                        case is_number(Lbl_4) of
                            true -> Ltbl;
                            false -> Gtbl
                        end,
                        Acc
                    )
                );
                AlCase_3 when AlCase_3 =:= 10; AlCase_3 =:= 11; AlCase_3 =:= 12; AlCase_3 =:= 31; AlCase_3 =:= 32; AlCase_3 =:= 33; AlCase_3 =:= 266 -> Args = al_cdr(Ins),
                Dst_1 = al_car(Args),
                Imm_1 = al_car(al_cdr(Args)),
                xa_stream_fn_pass2_loop(
                    Rest,
                    al_wrap((Va + case (Op =:= 266) of
                        true -> xa_add32ri_size(Dst_1, Imm_1);
                        false -> xa_aluri_size(Dst_1, Imm_1)
                    end)),
                    Gtbl,
                    Ltbl,
                    Brflags,
                    case (Op =:= 266) of
                        true -> xa_enc_add32ri_raw(Dst_1, Imm_1, Acc);
                        false -> xa_enc_aluri_raw(Op, Dst_1, Imm_1, Acc)
                    end
                );
                13 -> T1_5 = al_cdr(Ins),
                Dst_2 = al_car(T1_5),
                Imm_2 = al_car(al_cdr(T1_5)),
                case ((Imm_2 >= 0) andalso (Imm_2 =< 127)) of
                    true ->
                        case (Dst_2 =:= 0) of
                            true -> xa_stream_fn_pass2_loop(
                                Rest,
                                al_wrap((Va + 2)),
                                Gtbl,
                                Ltbl,
                                Brflags,
                                al_cons(xa_pk2(168, Imm_2), Acc)
                            );
                            false -> case (Dst_2 =< 3) of
                                true -> xa_stream_fn_pass2_loop(
                                    Rest,
                                    al_wrap((Va + 3)),
                                    Gtbl,
                                    Ltbl,
                                    Brflags,
                                    al_cons((216172782113784054 bor (al_wrap((xa_modrm(3, 0, Dst_2) bsl 8)) bor al_wrap((Imm_2 bsl 16)))), Acc)
                                );
                                false -> case (Dst_2 =< 7) of
                                    true -> xa_stream_fn_pass2_loop(
                                        Rest,
                                        al_wrap((Va + 4)),
                                        Gtbl,
                                        Ltbl,
                                        Brflags,
                                        al_cons((288230376151774784 bor (al_wrap((xa_modrm(3, 0, Dst_2) bsl 16)) bor al_wrap((Imm_2 bsl 24)))), Acc)
                                    );
                                    false -> xa_stream_fn_pass2_loop(
                                        Rest,
                                        al_wrap((Va + 4)),
                                        Gtbl,
                                        Ltbl,
                                        Brflags,
                                        al_cons((288230376151774785 bor (al_wrap((xa_modrm(3, 0, xa_reg_lo(Dst_2)) bsl 16)) bor al_wrap((Imm_2 bsl 24)))), Acc)
                                    )
                                end
                            end
                        end;
                    false ->
                        Rex_3 = xa_rex_b(xa_reg_hi(Dst_2)),
                        Mrm = xa_modrm(3, 0, xa_reg_lo(Dst_2)),
                        xa_stream_fn_pass2_loop(
                            Rest,
                            al_wrap((Va + 7)),
                            Gtbl,
                            Ltbl,
                            Brflags,
                            al_cons((504403158265558784 bor (Rex_3 bor (al_wrap((Mrm bsl 16)) bor al_wrap(((xa_chk_i32(Imm_2, "test-ri") band 4294967295) bsl 24))))), Acc)
                        )
                end;
                15 -> T1_6 = al_cdr(Ins),
                R_2 = al_car(T1_6),
                Lbl_5 = al_car(al_cdr(T1_6)),
                xa_stream_fn_pass2_loop(
                    Rest,
                    al_wrap((Va + 7)),
                    Gtbl,
                    Ltbl,
                    Brflags,
                    xa_stream_enc_ripop(
                        141,
                        R_2,
                        Lbl_5,
                        Va,
                        case is_number(Lbl_5) of
                            true -> Ltbl;
                            false -> Gtbl
                        end,
                        Acc
                    )
                );
                16 -> T1_7 = al_cdr(Ins),
                R_3 = al_car(T1_7),
                Lbl_6 = al_car(al_cdr(T1_7)),
                xa_stream_fn_pass2_loop(
                    Rest,
                    al_wrap((Va + 7)),
                    Gtbl,
                    Ltbl,
                    Brflags,
                    xa_stream_enc_ripop(
                        139,
                        R_3,
                        Lbl_6,
                        Va,
                        case is_number(Lbl_6) of
                            true -> Ltbl;
                            false -> Gtbl
                        end,
                        Acc
                    )
                );
                17 -> T1_8 = al_cdr(Ins),
                Lbl_7 = al_car(T1_8),
                R_4 = al_car(al_cdr(T1_8)),
                xa_stream_fn_pass2_loop(
                    Rest,
                    al_wrap((Va + 7)),
                    Gtbl,
                    Ltbl,
                    Brflags,
                    xa_stream_enc_ripop(
                        137,
                        R_4,
                        Lbl_7,
                        Va,
                        case is_number(Lbl_7) of
                            true -> Ltbl;
                            false -> Gtbl
                        end,
                        Acc
                    )
                );
                18 -> R_5 = al_car(al_cdr(Ins)),
                Hi_1 = xa_reg_hi(R_5),
                Opb_1 = al_wrap((80 + xa_reg_lo(R_5))),
                case (Hi_1 =:= 1) of
                    true ->
                        xa_stream_fn_pass2_loop(
                            Rest,
                            al_wrap((Va + 2)),
                            Gtbl,
                            Ltbl,
                            Brflags,
                            al_cons((144115188075855937 bor al_wrap((Opb_1 bsl 8))), Acc)
                        );
                    false ->
                        xa_stream_fn_pass2_loop(
                            Rest,
                            al_wrap((Va + 1)),
                            Gtbl,
                            Ltbl,
                            Brflags,
                            al_cons((72057594037927936 bor Opb_1), Acc)
                        )
                end;
                19 -> R_6 = al_car(al_cdr(Ins)),
                Hi_2 = xa_reg_hi(R_6),
                Opb_2 = al_wrap((88 + xa_reg_lo(R_6))),
                case (Hi_2 =:= 1) of
                    true ->
                        xa_stream_fn_pass2_loop(
                            Rest,
                            al_wrap((Va + 2)),
                            Gtbl,
                            Ltbl,
                            Brflags,
                            al_cons((144115188075855937 bor al_wrap((Opb_2 bsl 8))), Acc)
                        );
                    false ->
                        xa_stream_fn_pass2_loop(
                            Rest,
                            al_wrap((Va + 1)),
                            Gtbl,
                            Ltbl,
                            Brflags,
                            al_cons((72057594037927936 bor Opb_2), Acc)
                        )
                end;
                21 -> xa_stream_fn_pass2_loop(
                    Rest,
                    al_wrap((Va + 1)),
                    Gtbl,
                    Ltbl,
                    Brflags,
                    al_cons(72057594037928131, Acc)
                );
                AlCase_4 when AlCase_4 =:= 22; AlCase_4 =:= 23; AlCase_4 =:= 24; AlCase_4 =:= 25; AlCase_4 =:= 26; AlCase_4 =:= 27; AlCase_4 =:= 28; AlCase_4 =:= 29; AlCase_4 =:= 30 -> Fields_1 = al_cdr(Ins),
                xa_stream_fn_pass2_loop(
                    Rest,
                    al_wrap((Va + 3)),
                    Gtbl,
                    Ltbl,
                    Brflags,
                    al_cons(xa_enc_rr_word(xa_alu_rr_opcode(Op), al_car(Fields_1), al_car(al_cdr(Fields_1))), Acc)
                );
                AlCase_5 when AlCase_5 =:= 34; AlCase_5 =:= 35; AlCase_5 =:= 36 -> Args_1 = al_cdr(Ins),
                Dst_3 = al_car(Args_1),
                Cnt = al_car(al_cdr(Args_1)),
                xa_stream_fn_pass2_loop(
                    Rest,
                    al_wrap((Va + xa_shiftri_size(Cnt))),
                    Gtbl,
                    Ltbl,
                    Brflags,
                    xa_enc_shiftr_raw(Op, Dst_3, Cnt, Acc)
                );
                37 -> T1_9 = al_cdr(Ins),
                xa_stream_fn_pass2_loop(
                    Rest,
                    al_wrap((Va + 4)),
                    Gtbl,
                    Ltbl,
                    Brflags,
                    xa_enc_imulrr_raw(al_car(T1_9), al_car(al_cdr(T1_9)), Acc)
                );
                _ -> Sz = xa_inst_size(Ins, Va),
                Nacc = xa_stream_fn_enc_inst(Ins, Va, Gtbl, Ltbl, Acc),
                xa_stream_fn_pass2_loop(Rest, al_wrap((Va + Sz)), Gtbl, Ltbl, Brflags, Nacc)
            end
    end.

%% Fallback pass-2 loop for rare unaligned `vbase` values where `align8`/`align16` padding depends on `pos` rather than `vbase + pos`.
xa_stream_fn_pass2_unaligned(Insts, Pos, Vbase, Gtbl, Ltbl, Brflags, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Insts),
            Rest = al_cdr(Insts),
            Op = al_car(Ins),
            Va = al_wrap((Vbase + Pos)),
            case Op of
                50 -> Pad = xa_align8_pad(Pos),
                xa_stream_fn_pass2_unaligned(
                    Rest,
                    al_wrap((Pos + Pad)),
                    Vbase,
                    Gtbl,
                    Ltbl,
                    Brflags,
                    xa_push_zeros_raw(Pad, Acc)
                );
                AlCase_1 when AlCase_1 =:= 51; AlCase_1 =:= 191; AlCase_1 =:= 267 -> Pad_1 = case (Op =:= 51) of
                    true -> xa_align16_pad(Pos);
                    false ->
                        xa_align_op_pad(
                            Ins,
                            Pos,
                            case (Op =:= 267) of
                                true -> 63;
                                false -> 31
                            end
                        )
                end,
                xa_stream_fn_pass2_unaligned(
                    Rest,
                    al_wrap((Pos + Pad_1)),
                    Vbase,
                    Gtbl,
                    Ltbl,
                    Brflags,
                    xa_push_nops_raw(Pad_1, Acc)
                );
                5 -> T1 = al_cdr(Ins),
                Cc = al_car(T1),
                Lbl = al_car(al_cdr(T1)),
                Issh = case (is_list(Brflags) andalso Brflags =/= []) of true -> al_car(Brflags); false -> nil end,
                Nbr = case (is_list(Brflags) andalso Brflags =/= []) of
                    true -> al_cdr(Brflags);
                    false -> nil
                end,
                case al_truthy(Issh) of
                    true ->
                        xa_stream_fn_pass2_unaligned(
                            Rest,
                            al_wrap((Pos + 2)),
                            Vbase,
                            Gtbl,
                            Ltbl,
                            Nbr,
                            xa_enc_jccs_raw(
                                Cc,
                                Lbl,
                                Va,
                                case is_number(Lbl) of
                                    true -> Ltbl;
                                    false -> Gtbl
                                end,
                                Acc
                            )
                        );
                    false ->
                        xa_stream_fn_pass2_unaligned(
                            Rest,
                            al_wrap((Pos + 6)),
                            Vbase,
                            Gtbl,
                            Ltbl,
                            Nbr,
                            xa_stream_enc_jcc(
                                Cc,
                                Lbl,
                                Va,
                                case is_number(Lbl) of
                                    true -> Ltbl;
                                    false -> Gtbl
                                end,
                                Acc
                            )
                        )
                end;
                7 -> Lbl_1 = al_car(al_cdr(Ins)),
                Issh_1 = case (is_list(Brflags) andalso Brflags =/= []) of true -> al_car(Brflags); false -> nil end,
                Nbr_1 = case (is_list(Brflags) andalso Brflags =/= []) of
                    true -> al_cdr(Brflags);
                    false -> nil
                end,
                case al_truthy(Issh_1) of
                    true ->
                        xa_stream_fn_pass2_unaligned(
                            Rest,
                            al_wrap((Pos + 2)),
                            Vbase,
                            Gtbl,
                            Ltbl,
                            Nbr_1,
                            xa_enc_jmps_raw_to(
                                Lbl_1,
                                Va,
                                case is_number(Lbl_1) of
                                    true -> Ltbl;
                                    false -> Gtbl
                                end,
                                Acc
                            )
                        );
                    false ->
                        xa_stream_fn_pass2_unaligned(
                            Rest,
                            al_wrap((Pos + 5)),
                            Vbase,
                            Gtbl,
                            Ltbl,
                            Nbr_1,
                            xa_stream_enc_rel5(
                                233,
                                Lbl_1,
                                Va,
                                case is_number(Lbl_1) of
                                    true -> Ltbl;
                                    false -> Gtbl
                                end,
                                Acc
                            )
                        )
                end;
                _ -> Sz = xa_inst_size(Ins, Pos),
                Nacc = xa_stream_fn_enc_inst(Ins, Va, Gtbl, Ltbl, Acc),
                xa_stream_fn_pass2_unaligned(Rest, al_wrap((Pos + Sz)), Vbase, Gtbl, Ltbl, Brflags, Nacc)
            end
    end.

%% Return the required base-alignment mask (`15`, `31`, or `63`) for `insts` to use the vaddr-aligned pass-2 fast path.
% -spec xa_align_req_mask(any(), integer()) -> integer().
xa_align_req_mask(Insts, M) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> M;
        false ->
            Op = al_car(al_car(Insts)),
            case (Op =:= 267) of
                true -> 63;
                false -> case (Op =:= 191) of
                    true -> xa_align_req_mask(al_cdr(Insts), 31);
                    false -> xa_align_req_mask(al_cdr(Insts), M)
                end
            end
    end.

%% Dispatch pass-2 encoding to the aligned fast path (when `vbase` satisfies `xa-align-req-mask`) or unaligned fallback.
xa_stream_fn_pass2(Insts, Pos, Vbase, Gtbl, Ltbl, Brflags, Acc) ->
    case (((Vbase band 63) =:= 0) orelse ((Vbase band xa_align_req_mask(Insts, 15)) =:= 0)) of
        true -> xa_stream_fn_pass2_loop(Insts, al_wrap((Vbase + Pos)), Gtbl, Ltbl, Brflags, Acc);
        false -> xa_stream_fn_pass2_unaligned(Insts, Pos, Vbase, Gtbl, Ltbl, Brflags, Acc)
    end.

%% Per-function streaming assembler: runs pass-1 sizing (normalizing symbolic IR on demand), applies fast-path
%% or relaxed label layout, and encodes pass-2 bytes.
xa_stream_add_fn_ir_norm(Ninsts, Pos, Vbase, Gtbl, Acc) ->
    P1 = xa_stream_pass1_align_fn(Ninsts, Pos, 0, nil, 0),
    case (P1 =:= nil orelse P1 =:= []) of
        true -> xa_stream_add_fn_ir_norm(xa_norm_insts_loop(Ninsts, nil), Pos, Vbase, Gtbl, Acc);
        false ->
            Endpos = al_nth(0, P1),
            Tailrun = al_nth(1, P1),
            Evts = al_nth(2, P1),
            Nlbls = al_nth(3, P1),
            Hasbr = al_nth(4, P1),
            case (Nlbls =:= 0) of
                true -> [Endpos, Gtbl, xa_stream_fn_pass2(Ninsts, Pos, Vbase, Gtbl, nil, nil, Acc)];
                false -> case (Hasbr =:= nil orelse Hasbr =:= []) of
                    true -> Fevts = lists:reverse(Evts),
                    Usemap = (Nlbls > 8),
                    Tp = xa_apply_evts_nobr(
                        Fevts,
                        Vbase,
                        Usemap,
                        Gtbl,
                        case al_truthy(Usemap) of
                            true -> #{};
                            false -> nil
                        end
                    ),
                    Gtbl1 = al_car(Tp),
                    Ltbl1 = al_cdr(Tp),
                    Nacc = xa_stream_fn_pass2(Ninsts, Pos, Vbase, Gtbl1, Ltbl1, nil, Acc),
                    [Endpos, Gtbl1, Nacc];
                    false -> Fevts_1 = lists:reverse(Evts),
                    Usemap_1 = (Nlbls > 8),
                    Tbla = case al_truthy(Usemap_1) of
                        true -> xa_build_tbla_map(Fevts_1, #{});
                        false -> xa_build_tbla_alist(Fevts_1, nil)
                    end,
                    Rel = xa_relax_fn_events(
                        Fevts_1,
                        Pos,
                        Vbase,
                        Tbla,
                        Usemap_1,
                        Gtbl,
                        case al_truthy(Usemap_1) of
                            true -> #{};
                            false -> nil
                        end,
                        nil
                    ),
                    Newpos = al_wrap((al_car(Rel) + Tailrun)),
                    Gtbl1_1 = al_nth(1, Rel),
                    Ltbl1_1 = al_nth(2, Rel),
                    Brflags = al_nth(3, Rel),
                    Nacc_1 = xa_stream_fn_pass2(Ninsts, Pos, Vbase, Gtbl1_1, Ltbl1_1, Brflags, Acc),
                    [Newpos, Gtbl1_1, Nacc_1]
                end
            end
    end.

%% Relax and stream-encode one function's IR without polluting the global label table with numeric local labels.
xa_stream_add_fn_ir(Insts, Vbase, Sst) ->
    xa_stream_add_fn_ir_norm(
        xa_x64_compact_tc_stores(xa_norm_insts(Insts)),
        al_car(Sst),
        Vbase,
        al_nth(1, Sst),
        al_nth(2, Sst)
    ).

%% Resolves reversed XAO chunk relocations against the final label table into an `i64-vec` of
%% `(fwd-idx, packed-rel32)` patches, failing on unknown labels or `i32` overflow.
xa_stream_resolve_rels_rev(Rrels, Last, Cvbase, Tbl, Acc) ->
    case (Rrels =:= nil orelse Rrels =:= []) of
        true -> al_vec(Acc);
        false ->
            Rent = al_car(Rrels),
            FwdIdx = al_wrap((Last - al_car(Rent))),
            El = al_cdr(Rent),
            Lbl = al_car(El),
            Dst = maps:get(Lbl, Tbl, nil),
            case (Dst =:= nil orelse Dst =:= []) of
                true -> error(("Unknown x86 label: " ++ xa_gas_lbl(Lbl)));
                false ->
                    Nxt = al_wrap((Cvbase + al_cdr(El))),
                    Rel = al_wrap((Dst - Nxt)),
                    case ((Rel >= -2147483648) andalso (Rel =< 2147483647)) of
                        true ->
                            Pk = (288230376151711744 bor (Rel band 4294967295)),
                            xa_stream_resolve_rels_rev(al_cdr(Rrels), Last, Cvbase, Tbl, [FwdIdx | al_cons(Pk, Acc)]);
                        false -> error(("32-bit immediate/disp/rel out of range: " ++ xa_gas_lbl(Lbl)))
                    end
            end
    end.

%% Resolve deferred relocations for a pre-assembled XAO cache chunk into an i64-vec of (idx, packed-rel32) patches.
xa_stream_resolve_rels(Rels, Last, Cvbase, Tbl, Acc) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> al_vec(nil);
        false -> case (Tbl =:= nil orelse Tbl =:= []) of
            true -> error(("Unknown x86 label: " ++ xa_gas_lbl(al_car(al_cdr(al_car(Rels))))));
            false -> xa_stream_resolve_rels_rev(lists:reverse(Rels), Last, Cvbase, Tbl, nil)
        end
    end.

%% Produce a patched (pvec rvec) pair for an XAO cached code chunk against the final global label map.
xa_stream_resolve_chunk(El, Tbl) ->
    Pvec = al_at(El, 0),
    Plen = al_at(El, 1),
    Rels = al_at(El, 2),
    Cvbase = al_at(El, 3),
    Rvec = xa_stream_resolve_rels(Rels, al_wrap((Plen - 1)), Cvbase, Tbl, nil),
    al_vec([Pvec, Rvec]).

%% Resolve one deferred streaming (label . next-vaddr) pair into a packed 4-byte rel32 chunk.
xa_stream_resolve_ref(El, Rem, Tbl, Out) ->
    Lbl = al_car(El),
    Dst = xa_lookup_label(Lbl, Tbl),
    Nxt = al_cdr(El),
    Rel = xa_chk_i32_lbl(al_wrap((Dst - Nxt)), Lbl),
    Pk = xa_pk_u32(Rel),
    xa_stream_resolve_loop(Rem, Tbl, al_cons(Pk, Out)).

%% Worker resolving one `(el . tbl)` chunk-relocation task in parallel. It returns only the patch `i64-vec`: the code
%% `pvec` stays in the parent heap (the parent pairs them), so the worker result transfer never copies chunk code.
xa_stream_resolve_chunk_task(Task) ->
    El = al_car(Task),
    xa_stream_resolve_rels(al_at(El, 2), al_wrap((al_at(El, 1) - 1)), al_at(El, 3), al_cdr(Task), nil).

%% Collect all deferred XAO/parallel chunk vectors from `revacc` into a reverse task list for parallel resolution.
xa_stream_collect_vec_tasks(Revacc, Tbl, Cnt, Acc) ->
    case (Revacc =:= nil orelse Revacc =:= []) of
        true -> al_cons(Cnt, Acc);
        false ->
            El = al_car(Revacc),
            case (is_tuple(El) andalso element(1, El) =:= al_vec) of
                true -> xa_stream_collect_vec_tasks(al_cdr(Revacc), Tbl, al_wrap((Cnt + 1)), al_cons(al_cons(El, Tbl), Acc));
                false -> xa_stream_collect_vec_tasks(al_cdr(Revacc), Tbl, Cnt, Acc)
            end
    end.

%% Convert a list of tasks into a vector for `pmap-vec`.
xa_stream_tasks_to_vec(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_vec([]);
        false -> al_apply(vec, Xs)
    end.

%% Reverse the streaming chunk accumulator while pairing each chunk's code with its pre-resolved patch vector and
%% patching scalar rel32 refs.
xa_stream_resolve_par_loop(Revacc, Tbl, ResVec, Vidx, Out) ->
    case (Revacc =:= nil orelse Revacc =:= []) of
        true -> Out;
        false ->
            El = al_car(Revacc),
            case (is_list(El) andalso El =/= []) of
                true -> Lbl = al_car(El),
                Dst = xa_lookup_label(Lbl, Tbl),
                Nxt = al_cdr(El),
                Rel = xa_chk_i32_lbl(al_wrap((Dst - Nxt)), Lbl),
                Pk = xa_pk_u32(Rel),
                xa_stream_resolve_par_loop(al_cdr(Revacc), Tbl, ResVec, Vidx, al_cons(Pk, Out));
                false -> case (is_tuple(El) andalso element(1, El) =:= al_vec) of
                    true -> xa_stream_resolve_par_loop(
                        al_cdr(Revacc),
                        Tbl,
                        ResVec,
                        al_wrap((Vidx + 1)),
                        al_cons(al_vec([al_at(El, 0), al_at(ResVec, Vidx)]), Out)
                    );
                    false -> xa_stream_resolve_par_loop(al_cdr(Revacc), Tbl, ResVec, Vidx, al_cons(El, Out))
                end
            end
    end.

%% Resolve code chunks into the existing forward data tail, parallelizing when at least four vectors exist.
xa_stream_resolve_all(Revacc, Tbl, Out) ->
    Vc = xa_stream_collect_vec_tasks(Revacc, Tbl, 0, nil),
    Cnt = al_car(Vc),
    case (Cnt >= 4) of
        true ->
            Tasks = xa_stream_tasks_to_vec(lists:reverse(al_cdr(Vc))),
            ResVec = pmap_vec(fun xa_stream_resolve_chunk_task/1, Tasks),
            xa_stream_resolve_par_loop(Revacc, Tbl, ResVec, 0, Out);
        false -> xa_stream_resolve_loop(Revacc, Tbl, Out)
    end.

%% Reverse the streaming chunk accumulator while patching every deferred relocation and XAO chunk vector.
xa_stream_resolve_loop(Revacc, Tbl, Out) ->
    case (Revacc =:= nil orelse Revacc =:= []) of
        true -> Out;
        false ->
            El = al_car(Revacc),
            case (is_list(El) andalso El =/= []) of
                true -> xa_stream_resolve_ref(El, al_cdr(Revacc), Tbl, Out);
                false -> case (is_tuple(El) andalso element(1, El) =:= al_vec) of
                    true -> xa_stream_resolve_loop(al_cdr(Revacc), Tbl, al_cons(xa_stream_resolve_chunk(El, Tbl), Out));
                    false -> xa_stream_resolve_loop(al_cdr(Revacc), Tbl, al_cons(El, Out))
                end
            end
    end.

%% Only standalone runtime buffers may move. Other zero runs can be string padding, parts of
%% initialized records, or members of a range traversed through start/end labels.
xa_rt_bss_buffer_p(Lbl) ->
    ((Lbl =:= "rt_actor_buckets") orelse
        (Lbl =:= "rt_pool_l0_inline_job") orelse
        (Lbl =:= "rt_pool_l1_inline_job") orelse
        (Lbl =:= "rt_peer_buckets") orelse
        (Lbl =:= "rt_conn_pend") orelse
        (Lbl =:= "rt_hs_slots") orelse
        (Lbl =:= "rt_unix_fd_tab") orelse
        (Lbl =:= "rt_shm_tab") orelse
        (Lbl =:= "rt_proc_tab") orelse
        (Lbl =:= "rt_mmap_tab") orelse
        (Lbl =:= "rt_uring_tab") orelse
        (Lbl =:= "rt_pal_futex_table") orelse
        (Lbl =:= "rt_lib_init_errbuf") orelse
        (Lbl =:= "rt_lib_pool_thr") orelse
        (Lbl =:= "rt_slab_pool") orelse
        (Lbl =:= "xa_qs_cells")).

%% Recognize an optional alignment before the next object in either target's data IR.
% local
xa_rt_bss_next_label_p(Forms, LabelOp) ->
    Op = caar(Forms),
    ((Forms =:= nil orelse Forms =:= []) orelse
        (Op =:= LabelOp) orelse
        (((Op =:= 50) orelse (Op =:= 51) orelse (Op =:= align8) orelse (Op =:= align16)) andalso
            (al_car(al_car(al_cdr(Forms))) =:= LabelOp))).

%% Collect NOBITS offsets without encoding zero bytes. Only remove whole aligned-size runs,
%% so every remaining directive sees the same offset modulo the strongest data alignment (16).
% local
xa_rt_bss_split_loop(Forms, LabelOp, ZeroOp, Acc, Size, Labels) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [lists:reverse(Acc) | al_cons(Size, lists:reverse(Labels))];
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            Z = al_car(Rem),
            N = case ((al_car(F) =:= LabelOp) andalso (al_car(Z) =:= ZeroOp)) of
                true -> al_nth(1, Z);
                false -> 0
            end,
            case ((N > 0) andalso
                ((N band 15) =:= 0) andalso
                al_truthy(xa_rt_bss_buffer_p(al_nth(1, F))) andalso
                (not (caar(Acc) =:= LabelOp)) andalso
                al_truthy(xa_rt_bss_next_label_p(al_cdr(Rem), LabelOp))) of
                true ->
                    xa_rt_bss_split_loop(
                        al_cdr(Rem),
                        LabelOp,
                        ZeroOp,
                        Acc,
                        al_wrap((Size + N)),
                        al_cons(al_cons(al_nth(1, F), Size), Labels)
                    );
                false -> xa_rt_bss_split_loop(Rem, LabelOp, ZeroOp, al_cons(F, Acc), Size, Labels)
            end
    end.

%% Partition the runtime data IR before layout, returning (file-forms bss-size . bss-label-offsets).
xa_rt_bss_split(Forms, LabelOp, ZeroOp) ->
    xa_rt_bss_split_loop(Forms, LabelOp, ZeroOp, nil, 0, nil).

%% Bind the relocated zero-buffer labels in a static address table or an object offset map.
xa_rt_bss_bind_labels(Labels, Base, Tbl) ->
    case (Labels =:= nil orelse Labels =:= []) of
        true -> Tbl;
        false ->
            LblOff = al_car(Labels),
            xa_rt_bss_bind_labels(
                al_cdr(Labels),
                Base,
                xa_lbl_put(al_car(LblOff), al_wrap((Base + al_cdr(LblOff))), Tbl)
            )
    end.

%% Finalize a streaming assembler session with .data/.bss layout, ELF64 headers, and relocation patching; a non-nil
%% `note-desc` adds the AIR JIT capability PT_NOTE (the stream must then start at `xa-elf-air-jit-code-off`).
xa_stream_finish_elf_opts(Sst, Rtdata, Udata, Bsssize, NoteDesc) ->
    al_at(xa_stream_finish_elf_parts(Sst, Rtdata, Udata, Bsssize, NoteDesc), 0).

%% `xa-stream-finish-elf-opts` that also returns the final layout, `#(elf labels code-end data-off data-size
%% data-memsize note-p)`: elf is the packed image and labels the final label -> address table, from which a `-g`
%% build (src/xa_dwarf.aln) describes the unchanged image.
xa_stream_finish_elf_parts(Sst, Rtdata, Udata, Bsssize, NoteDesc) ->
    Vbase = 4194304,
    Codeend = al_car(Sst),
    Tbl1 = al_nth(1, Sst),
    Codeacc = al_nth(2, Sst),
    Dataoff = xa_page_align(Codeend),
    Datavaddr = (Vbase + Dataoff),
    RtSplit = xa_rt_bss_split(Rtdata, 0, 49),
    USplit = xa_rt_bss_split(Udata, 0, 49),
    Prd = xa_pass1_data(al_car(RtSplit), 0, Datavaddr, Tbl1),
    Rtnorm = al_car(Prd),
    Rtdsz = al_car(al_cdr(Prd)),
    Pud = xa_pass1_data(al_car(USplit), Rtdsz, Datavaddr, al_cdr(al_cdr(Prd))),
    Unorm = al_car(Pud),
    Datasz = al_car(al_cdr(Pud)),
    Tbl2 = al_cdr(al_cdr(Pud)),
    Bssbase = al_wrap((Datasz + xa_align8_pad(Datasz))),
    Bssend = al_wrap((Bssbase + Bsssize)),
    RtBssSize = al_car(al_cdr(RtSplit)),
    RtBssBase = case (RtBssSize =:= 0) of
        true -> Bssend;
        false -> al_wrap((Bssend + xa_align16_pad(Bssend)))
    end,
    UBssSize = al_car(al_cdr(USplit)),
    UBssBase = begin
        E = al_wrap((RtBssBase + RtBssSize)),
        case (UBssSize =:= 0) of
            true -> E;
            false -> al_wrap((E + xa_align16_pad(E)))
        end
    end,
    Tbl3a = xa_rt_bss_bind_labels(
        al_cdr(al_cdr(RtSplit)),
        al_wrap((Datavaddr + RtBssBase)),
        xa_lbl_put("xa_bss_base", al_wrap((Datavaddr + Bssbase)), Tbl2)
    ),
    Tbl3 = xa_rt_bss_bind_labels(al_cdr(al_cdr(USplit)), al_wrap((Datavaddr + UBssBase)), Tbl3a),
    Entry = xa_lookup_label("_start", Tbl3),
    Dmemsz = al_wrap((UBssBase + UBssSize)),
    Padlen = (Dataoff - Codeend),
    R5a = xa_pass2_raw_loop(Rtnorm, 0, Datavaddr, Tbl3, nil),
    R5 = xa_pass2_raw_loop(Unorm, Rtdsz, Datavaddr, Tbl3, R5a),
    Datachunks = lists:reverse(R5),
    Bodychunks = xa_stream_resolve_all(Codeacc, Tbl3, xa_push_zeros_raw(Padlen, Datachunks)),
    NoteP = (not (NoteDesc =:= nil orelse NoteDesc =:= [])),
    H0 = xa_push_elf_ehdr_phnum_raw(
        Entry,
        case al_truthy(NoteP) of
            true -> 3;
            false -> 2
        end,
        nil
    ),
    H1 = xa_push_elf_phdr_raw(5, 0, Vbase, Codeend, Codeend, H0),
    H2 = xa_push_elf_phdr_raw(6, Dataoff, Datavaddr, Datasz, Dmemsz, H1),
    H3 = xa_push_zeros_raw(
        xa_elf_hdr_pad(
            case al_truthy(NoteP) of
                true -> xa_elf_air_jit_code_off();
                false -> xa_elf_code_off()
            end,
            case al_truthy(NoteP) of
                true -> 272;
                false -> 176
            end
        ),
        case al_truthy(NoteP) of
            true -> xa_push_air_jit_note_raw(Vbase, NoteDesc, H2);
            false -> H2
        end
    ),
    Chunks = xa_rev_prepend(H3, Bodychunks),
    Totbytes = (Dataoff + Datasz),
    al_vec([al_cons(Totbytes, Chunks), Tbl3, Codeend, Dataoff, Datasz, Dmemsz, NoteP]).

%% Finalize a streaming W^X JIT session with page-aligned user data, relocation patching, and export addresses.
xa_stream_finish_jit(Sst, Udata, Jitvbase) ->
    Codeend = al_car(Sst),
    Tbl1 = al_nth(1, Sst),
    Codeacc = al_nth(2, Sst),
    Dnorm = xa_norm_insts(Udata),
    Dataoff = xa_page_align(Codeend),
    Datavaddr = (Jitvbase + Dataoff),
    P1d = xa_pass1_loop(Dnorm, 0, Datavaddr, Tbl1),
    Datasz = al_car(P1d),
    Tbl2 = al_cdr(P1d),
    Initaddr = xa_lookup_label("xa_init_program", Tbl2),
    Expaddr = xa_lookup_label("xa_exports_table", Tbl2),
    Gsaddr = xa_lookup_label("xa_user_globals_start", Tbl2),
    Geaddr = xa_lookup_label("xa_user_globals_end", Tbl2),
    Padlen = (Dataoff - Codeend),
    R2 = xa_push_zeros_raw(Padlen, Codeacc),
    R3 = xa_pass2_raw_loop(Dnorm, 0, Datavaddr, Tbl2, R2),
    Chunks = xa_stream_resolve_loop(R3, Tbl2, nil),
    Totbytes = (Dataoff + Datasz),
    [Totbytes, Dataoff, Initaddr, Expaddr, Gsaddr, Geaddr, Chunks].

%% Decode cnt packed little-endian bytes from a fixnum chunk into lowercase hex text.
% -spec xa_pk_hex_loop(integer(), integer(), xa_ir_str_list()) -> string().
xa_pk_hex_loop(Val, Cnt, Acc) ->
    case (Cnt =< 0) of
        true -> xa_join_rev(Acc);
        false ->
            B = (Val band 255),
            Nxt = (Val bsr 8),
            xa_pk_hex_loop(Nxt, al_wrap((Cnt - 1)), al_cons(xa_hex_byte(B), Acc))
    end.

%% Hex-render an XAO i64-vec chunk while splicing patched relocation words from rvec in index order.
% -spec xa_pvec_chunk_hex_loop(list(integer()), integer(), list(integer()), integer(), integer(), integer(), xa_ir_str_list()) -> string().
xa_pvec_chunk_hex_loop(Pvec, Plen, Rvec, Rlen, Pi, Ri, Acc) ->
    case (Pi >= Plen) of
        true -> xa_join_rev(Acc);
        false ->
            HasRel = ((Ri < Rlen) andalso (Pi =:= al_at(Rvec, Ri))),
            V = case al_truthy(HasRel) of
                true -> al_at(Rvec, al_wrap((Ri + 1)));
                false -> al_at(Pvec, Pi)
            end,
            Nri = case al_truthy(HasRel) of
                true -> al_wrap((Ri + 2));
                false -> Ri
            end,
            H = case (V < 0) of
                true -> xa_hex_zeros_loop((0 - V), nil);
                false -> xa_pk_hex_loop(V, (V bsr 56), nil)
            end,
            xa_pvec_chunk_hex_loop(Pvec, Plen, Rvec, Rlen, al_wrap((Pi + 1)), Nri, al_cons(H, Acc))
    end.

%% Convert any emitted chunk form (string, XAO patch vector, negative zero-run, or packed fixnum) to hex.
% -spec xa_chunk_to_hex(any()) -> string().
xa_chunk_to_hex(Ch) ->
    case is_list(Ch) of
        true -> xa_hex_ascii(Ch);
        false -> case (is_tuple(Ch) andalso element(1, Ch) =:= al_vec) of
            true -> Pvec = al_at(Ch, 0),
            Rvec = al_at(Ch, 1),
            xa_pvec_chunk_hex_loop(Pvec, al_len(Pvec), Rvec, al_len(Rvec), 0, 0, nil);
            false -> case (Ch < 0) of
                true -> xa_hex_zeros_loop((0 - Ch), nil);
                false -> Cnt = (Ch bsr 56),
                xa_pk_hex_loop(Ch, Cnt, nil)
            end
        end
    end.

%% Tail-recursively convert an entire packed ELF chunk list into one hex string.
% -spec xa_chunks_to_hex_loop(list(), xa_ir_str_list()) -> string().
xa_chunks_to_hex_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_join_rev(Acc);
        false -> xa_chunks_to_hex_loop(al_cdr(Xs), al_cons(xa_chunk_to_hex(al_car(Xs)), Acc))
    end.

%% Tail-recursively convert packed ELF chunks into hex strings, joining into one string when total hex length fits
%% within the 64 MiB string limit, else returning the forward list of hex chunk strings for streaming `--out-elf-hex`.
% -spec xa_chunks_to_hex_safe_loop(list(), integer(), xa_ir_str_list()) -> any().
xa_chunks_to_hex_safe_loop(Xs, Tot, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case (Tot =< 67108864) of
                true -> xa_join_rev(Acc);
                false -> lists:reverse(Acc)
            end;
        false ->
            H = xa_chunk_to_hex(al_car(Xs)),
            xa_chunks_to_hex_safe_loop(al_cdr(Xs), (Tot + al_len(H)), al_cons(H, Acc))
    end.

%% Convert packed ELF chunks to one hex string (<= 32 MiB ELF) or a list of hex chunk strings (> 32 MiB ELF).
% -spec xa_chunks_to_hex_safe(list()) -> any().
xa_chunks_to_hex_safe(Xs) ->
    xa_chunks_to_hex_safe_loop(Xs, 0, nil).

%% Unpack cnt little-endian bytes from a packed fixnum chunk onto reversed byte list acc.
xa_obj_unpack_pk(Val, Cnt, Acc) ->
    case (Cnt =< 0) of
        true -> Acc;
        false -> xa_obj_unpack_pk((Val bsr 8), al_wrap((Cnt - 1)), al_cons((Val band 255), Acc))
    end.

%% Push raw bytes of string s[i..lim) onto reversed byte list acc.
xa_obj_unpack_str(S, I, Lim, Acc) ->
    case (I >= Lim) of
        true -> Acc;
        false -> xa_obj_unpack_str(S, al_wrap((I + 1)), Lim, al_cons(al_at(S, I), Acc))
    end.

%% Convert a forward-ordered list of packed IR byte chunks into a forward byte list (0..255).
xa_obj_unpack_chunks_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ch = al_car(Xs),
            xa_obj_unpack_chunks_loop(
                al_cdr(Xs),
                case is_list(Ch) of
                    true -> xa_obj_unpack_str(Ch, 0, al_len(Ch), Acc);
                    false -> case (Ch < 0) of
                        true -> xa_gcd_zeros((0 - Ch), Acc);
                        false -> xa_obj_unpack_pk(Ch, (Ch bsr 56), Acc)
                    end
                end
            )
    end.

%% Grow zero padding geometrically so a large .zero form never allocates one cell per byte.
% local
xa_obj_zero_str_loop(N, Zeros) ->
    Sz = al_len(Zeros),
    Left = al_wrap((N - Sz)),
    case (Left =:= 0) of
        true -> Zeros;
        false -> case (Left < 0) of
            true -> al_sub(Zeros, 0, N);
            false -> case (Left < Sz) of
                true -> (Zeros ++ al_sub(Zeros, 0, Left));
                false -> xa_obj_zero_str_loop(N, (Zeros ++ Zeros))
            end
        end
    end.

%% Decode one raw-encoder chunk without exploding its packed bytes into individual cells.
% local
xa_obj_chunk_str(Ch) ->
    case is_list(Ch) of
        true -> Ch;
        false -> case (Ch < 0) of
            true -> xa_obj_zero_str_loop(al_wrap((0 - Ch)), bytes_u64(0));
            false -> N = (Ch bsr 56),
            case N of
                1 -> bytes_byte((Ch band 255));
                4 -> bytes_u32((Ch band 4294967295));
                _ -> al_sub(bytes_u64(Ch), 0, N)
            end
        end
    end.

%% Read newest chunks first: prepending reverses each block and orders the finished blocks without another list copy.
% local
xa_obj_chunks_str_loop(Xs, Blk, Nblk, Done) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> bytes_concat(
            case (Blk =:= nil orelse Blk =:= []) of
                true -> Done;
                false -> al_cons(bytes_concat(Blk), Done)
            end
        );
        false -> case (Nblk >= 1024) of
            true -> xa_obj_chunks_str_loop(Xs, nil, 0, al_cons(bytes_concat(Blk), Done));
            false -> xa_obj_chunks_str_loop(
                al_cdr(Xs),
                al_cons(xa_obj_chunk_str(al_car(Xs)), Blk),
                al_wrap((Nblk + 1)),
                Done
            )
        end
    end.

%% Make a flat binary section from the encoders' reversed packed chunks using Stage-0 byte primitives.
xa_obj_chunks_str(Xs) ->
    xa_obj_chunks_str_loop(Xs, nil, 0, nil).

%% Return true when label string starts with '.' (compiler-internal basic-block label).
xa_obj_dot_lbl_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) > 0) of
                true ->
                    case (al_at(S, 0) =:= 46) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (al_len(S) >= 5) of true -> string_eq_at(S, 0, "xdbg_"); false -> nil end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Pass 1 for relocatable .text/.data: compute section size, label map (name -> off), and ordered (name . off) list;
%% a label defined twice is a hard error (it would silently alias two symbols, e.g. an export and a trampoline).
xa_obj_x64_pass1(Insts, Pos, Lmap, RevOrd) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> [Pos, Lmap, lists:reverse(RevOrd)];
        false ->
            Ins = al_car(Insts),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true ->
                    Lbl = al_nth(1, Ins),
                    case maps:is_key(Lbl, Lmap) of
                        true -> error(("xa-emit-x64-obj-bundle: duplicate label definition: " ++ al_str(Lbl)));
                        false -> xa_obj_x64_pass1(al_cdr(Insts), Pos, al_put(Lmap, Lbl, Pos), al_cons(al_cons(Lbl, Pos), RevOrd))
                    end;
                false -> xa_obj_x64_pass1(al_cdr(Insts), al_wrap((Pos + xa_inst_size(Ins, Pos))), Lmap, RevOrd)
            end
    end.

%% Find the next non-dot label offset in ordered (name . off) pairs, or sec-end if none.
xa_obj_x64_next_nondot_off(Ord, SecEnd) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> SecEnd;
        false -> case ((not is_list(al_car(al_car(Ord)))) orelse al_truthy(xa_obj_dot_lbl_p(al_car(al_car(Ord))))) of
            true -> xa_obj_x64_next_nondot_off(al_cdr(Ord), SecEnd);
            false -> al_cdr(al_car(Ord))
        end
    end.

%% Convert ordered (name . off) pairs into local symbol definitions with accurate function/object st_size.
xa_obj_x64_mk_sec_syms(Ord, Sec, SecEnd, Kind, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cur = al_car(Ord),
            Nm = al_car(Cur),
            Off = al_cdr(Cur),
            case (not is_list(Nm)) of
                true -> xa_obj_x64_mk_sec_syms(al_cdr(Ord), Sec, SecEnd, Kind, Acc);
                false ->
                    Sz = case al_truthy(xa_obj_dot_lbl_p(Nm)) of
                        true -> 0;
                        false -> case (Kind =:= func) of
                            true -> al_wrap((xa_obj_x64_next_nondot_off(al_cdr(Ord), SecEnd) - Off));
                            false -> case al_pairp(al_cdr(Ord)) of
                                true -> al_wrap((al_cdr(al_car(al_cdr(Ord))) - Off));
                                false -> al_wrap((SecEnd - Off))
                            end
                        end
                    end,
                    xa_obj_x64_mk_sec_syms(
                        al_cdr(Ord),
                        Sec,
                        SecEnd,
                        Kind,
                        al_cons([
                            Nm,
                            Sec,
                            Off,
                            case (Sz < 0) of
                                true -> 0;
                                false -> Sz
                            end,
                            Kind
                        ], Acc)
                    )
            end
    end.

%% Look up which section symbol (text, data, bss, or ext) owns lbl, failing closed if undefined.
xa_obj_x64_classify_lbl(Lbl, TextM, DataM, BssM, ExtM) ->
    case maps:is_key(Lbl, TextM) of
        true -> text;
        false -> case maps:is_key(Lbl, DataM) of
            true -> data;
            false -> case maps:is_key(Lbl, BssM) of
                true -> bss;
                false -> case maps:is_key(Lbl, ExtM) of
                    true -> ext;
                    false -> error(("xa-emit-x64-obj-bundle: undefined symbol reference: " ++ Lbl))
                end
            end
        end
    end.

%% Encode a relocatable `movdqu-xrip` (op 180) and its PC32 relocation, returning `(bytes-acc . rels-acc)`.
% local
xa_obj_x64_enc_movdqu_xrip(Ins, Pos, Sz, TextM, DataM, BssM, ExtM, BytesAcc, RelsAcc) ->
    X = xa_chk_reg16(al_nth(1, Ins), "movdqu-xrip"),
    Lbl = al_nth(2, Ins),
    Hi = xa_reg_hi(X),
    Mrm = xa_modrm(0, xa_reg_lo(X), 5),
    Skind = xa_obj_x64_classify_lbl(Lbl, TextM, DataM, BssM, ExtM),
    LocalP = ((Skind =:= text) andalso (not is_list(Lbl))),
    Disp = case al_truthy(LocalP) of
        true -> al_wrap((maps:get(Lbl, TextM, nil) - al_wrap((Pos + Sz))));
        false -> 0
    end,
    Pfx = case (Hi =:= 1) of
        true -> xa_pk5(243, 68, 15, 111, Mrm);
        false -> xa_pk4(243, 15, 111, Mrm)
    end,
    Nb = [xa_pk_u32(Disp) | al_cons(Pfx, BytesAcc)],
    Nr = case al_truthy(LocalP) of
        true -> RelsAcc;
        false ->
            al_cons([
    al_wrap((Pos + case (Hi =:= 1) of
        true -> 5;
        false -> 4
    end)),
    'x64-pc32',
    Skind,
    Lbl,
    0,
    al_wrap((Pos + Sz))
], RelsAcc)
    end,
    al_cons(Nb, Nr).

%% Pass 2 for relocatable .text: resolve intra-.text branches and RIP refs to gensym labels directly, record cross-section
%% RIP and external PLT32 relocs.
xa_obj_x64_pass2_code(Insts, Pos, TextM, DataM, BssM, ExtM, BytesAcc, RelsAcc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> al_cons(BytesAcc, lists:reverse(RelsAcc));
        false ->
            Ins = al_car(Insts),
            Op = al_car(Ins),
            Sz = xa_inst_size(Ins, Pos),
            case Op of
                0 -> xa_obj_x64_pass2_code(al_cdr(Insts), Pos, TextM, DataM, BssM, ExtM, BytesAcc, RelsAcc);
                AlCase_1 when AlCase_1 =:= 7; AlCase_1 =:= 9 -> Lbl = al_nth(1, Ins),
                case maps:is_key(Lbl, TextM) of
                    true -> xa_obj_x64_pass2_code(
                        al_cdr(Insts),
                        al_wrap((Pos + Sz)),
                        TextM,
                        DataM,
                        BssM,
                        ExtM,
                        xa_enc_rel5_dst(
                            case (Op =:= 9) of
                                true -> 232;
                                false -> 233
                            end,
                            Lbl,
                            maps:get(Lbl, TextM, nil),
                            Pos,
                            BytesAcc
                        ),
                        RelsAcc
                    );
                    false -> case maps:is_key(Lbl, ExtM) of
                        true -> xa_obj_x64_pass2_code(
                            al_cdr(Insts),
                            al_wrap((Pos + Sz)),
                            TextM,
                            DataM,
                            BssM,
                            ExtM,
                            al_cons(xa_pk1_u32(
                                case (Op =:= 9) of
                                    true -> 232;
                                    false -> 233
                                end,
                                0
                            ), BytesAcc),
                            al_cons([al_wrap((Pos + 1)), 'x64-plt32', ext, Lbl, 0, al_wrap((Pos + 5))], RelsAcc)
                        );
                        false -> error(("xa-emit-x64-obj-bundle: undefined call/jmp target: " ++ Lbl))
                    end
                end;
                AlCase_2 when AlCase_2 =:= 5; AlCase_2 =:= 6; AlCase_2 =:= 8 -> Lbl_1 = case (Op =:= 8) of
                    true -> al_nth(1, Ins);
                    false -> al_nth(2, Ins)
                end,
                Dst = maps:get(Lbl_1, TextM, nil),
                case (Dst =:= nil orelse Dst =:= []) of
                    true -> error(("xa-emit-x64-obj-bundle: undefined intra-text branch target: " ++ Lbl_1));
                    false ->
                        Nb = case Op of
                            5 -> xa_enc_jcc_dst(al_nth(1, Ins), Lbl_1, Dst, Pos, BytesAcc);
                            6 -> xa_enc_jccs_raw(al_nth(1, Ins), Lbl_1, Pos, TextM, BytesAcc);
                            _ -> xa_enc_jmps_raw_to(Lbl_1, Pos, TextM, BytesAcc)
                        end,
                        xa_obj_x64_pass2_code(al_cdr(Insts), al_wrap((Pos + Sz)), TextM, DataM, BssM, ExtM, Nb, RelsAcc)
                end;
                AlCase_3 when AlCase_3 =:= 15; AlCase_3 =:= 16; AlCase_3 =:= 17 -> Lbl_2 = case (Op =:= 17) of
                    true -> al_nth(1, Ins);
                    false -> al_nth(2, Ins)
                end,
                R = case (Op =:= 17) of
                    true -> al_nth(2, Ins);
                    false -> al_nth(1, Ins)
                end,
                Opc = case Op of
                    15 -> 141;
                    16 -> 139;
                    _ -> 137
                end,
                Skind = xa_obj_x64_classify_lbl(Lbl_2, TextM, DataM, BssM, ExtM),
                LocalP = ((Skind =:= text) andalso (not is_list(Lbl_2))),
                Disp = case al_truthy(LocalP) of
                    true -> al_wrap((maps:get(Lbl_2, TextM, nil) - al_wrap((Pos + 7))));
                    false -> 0
                end,
                Nb_1 = al_cons(xa_pk3_u32(xa_rex_w1(xa_reg_hi(R), 0), Opc, xa_modrm(0, xa_reg_lo(R), 5), Disp), BytesAcc),
                Nr = case al_truthy(LocalP) of
                    true -> RelsAcc;
                    false -> al_cons([al_wrap((Pos + 3)), 'x64-pc32', Skind, Lbl_2, 0, al_wrap((Pos + 7))], RelsAcc)
                end,
                xa_obj_x64_pass2_code(al_cdr(Insts), al_wrap((Pos + Sz)), TextM, DataM, BssM, ExtM, Nb_1, Nr);
                180 -> Res = xa_obj_x64_enc_movdqu_xrip(Ins, Pos, Sz, TextM, DataM, BssM, ExtM, BytesAcc, RelsAcc),
                xa_obj_x64_pass2_code(
                    al_cdr(Insts),
                    al_wrap((Pos + Sz)),
                    TextM,
                    DataM,
                    BssM,
                    ExtM,
                    al_car(Res),
                    al_cdr(Res)
                );
                47 -> error(("xa-emit-x64-obj-bundle: quad-label (op 47) is not permitted in .text: " ++ al_str(al_nth(1, Ins))));
                _ -> xa_obj_x64_pass2_code(
                    al_cdr(Insts),
                    al_wrap((Pos + Sz)),
                    TextM,
                    DataM,
                    BssM,
                    ExtM,
                    xa_enc_inst_raw(Ins, Pos, TextM, BytesAcc),
                    RelsAcc
                )
            end
    end.

%% Pass 2 for relocatable .data: emit raw data bytes and record 64-bit relocations for quad-label entries.
xa_obj_x64_pass2_data(Insts, Pos, TextM, DataM, BssM, ExtM, BytesAcc, RelsAcc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> al_cons(BytesAcc, lists:reverse(RelsAcc));
        false ->
            Ins = al_car(Insts),
            Op = al_car(Ins),
            Sz = xa_inst_size(Ins, Pos),
            case Op of
                0 -> xa_obj_x64_pass2_data(al_cdr(Insts), Pos, TextM, DataM, BssM, ExtM, BytesAcc, RelsAcc);
                46 -> xa_obj_x64_pass2_data(
                    al_cdr(Insts),
                    al_wrap((Pos + 8)),
                    TextM,
                    DataM,
                    BssM,
                    ExtM,
                    xa_push_data_u64_raw(al_nth(1, Ins), BytesAcc),
                    RelsAcc
                );
                47 -> Lbl = al_nth(1, Ins),
                Skind = xa_obj_x64_classify_lbl(Lbl, TextM, DataM, BssM, ExtM),
                xa_obj_x64_pass2_data(
                    al_cdr(Insts),
                    al_wrap((Pos + 8)),
                    TextM,
                    DataM,
                    BssM,
                    ExtM,
                    xa_push_zeros_raw(8, BytesAcc),
                    al_cons([Pos, Skind, Lbl, 0], RelsAcc)
                );
                48 -> S = al_nth(1, Ins),
                xa_obj_x64_pass2_data(
                    al_cdr(Insts),
                    al_wrap((Pos + al_len(S))),
                    TextM,
                    DataM,
                    BssM,
                    ExtM,
                    xa_push_ascii_raw(S, BytesAcc),
                    RelsAcc
                );
                49 -> N = al_nth(1, Ins),
                xa_obj_x64_pass2_data(
                    al_cdr(Insts),
                    al_wrap((Pos + N)),
                    TextM,
                    DataM,
                    BssM,
                    ExtM,
                    xa_push_zeros_raw(N, BytesAcc),
                    RelsAcc
                );
                50 -> Pad = xa_align8_pad(Pos),
                xa_obj_x64_pass2_data(
                    al_cdr(Insts),
                    al_wrap((Pos + Pad)),
                    TextM,
                    DataM,
                    BssM,
                    ExtM,
                    xa_push_zeros_raw(Pad, BytesAcc),
                    RelsAcc
                );
                51 -> Pad_1 = xa_align16_pad(Pos),
                xa_obj_x64_pass2_data(
                    al_cdr(Insts),
                    al_wrap((Pos + Pad_1)),
                    TextM,
                    DataM,
                    BssM,
                    ExtM,
                    xa_push_zeros_raw(Pad_1, BytesAcc),
                    RelsAcc
                );
                _ -> error(("xa-emit-x64-obj-bundle: unsupported .data opcode: " ++ al_str(Op)))
            end
    end.

%% Build a lookup map from a list of string keys to t.
xa_obj_x64_str_set(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xa_obj_x64_str_set(al_cdr(Xs), al_put(M, al_car(Xs), true))
    end.

%% Build a lookup map from an alist of (name . off) pairs and produce corresponding .bss local symbol records.
xa_obj_x64_index_bss(Pairs, M, Syms) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> al_cons(M, lists:reverse(Syms));
        false ->
            P = al_car(Pairs),
            Nm = al_car(P),
            Off = al_cdr(P),
            xa_obj_x64_index_bss(al_cdr(Pairs), al_put(M, Nm, Off), al_cons([Nm, bss, Off, 0, obj], Syms))
    end.

%% Build a name -> sym-record lookup map from local symbol definitions.
xa_obj_x64_sym_map(Syms, M) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> M;
        false -> xa_obj_x64_sym_map(al_cdr(Syms), al_put(M, al_nth(0, al_car(Syms)), al_car(Syms)))
    end.

%% Resolve global-defs entries (either symbol name strings or prebuilt 5-tuple records) against local-defs.
xa_obj_x64_resolve_globals(Gdefs, SymM, Acc) ->
    case (Gdefs =:= nil orelse Gdefs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            G = al_car(Gdefs),
            case (is_list(G) andalso G =/= []) of
                true -> xa_obj_x64_resolve_globals(al_cdr(Gdefs), SymM, al_cons(G, Acc));
                false ->
                    Hit = maps:get(G, SymM, nil),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> error(("xa-emit-x64-obj-bundle: exported global symbol not defined: " ++ al_str(G)));
                        false -> xa_obj_x64_resolve_globals(al_cdr(Gdefs), SymM, al_cons(Hit, Acc))
                    end
            end
    end.

%% Look up an optional key in opts alist, returning default when absent.
xa_obj_x64_opt_get(Opts, Key, Defval) ->
    case (Opts =:= nil orelse Opts =:= []) of
        true -> Defval;
        false -> case (al_pairp(al_car(Opts)) andalso (al_car(al_car(Opts)) =:= Key)) of
            true -> al_cdr(al_car(Opts));
            false -> xa_obj_x64_opt_get(al_cdr(Opts), Key, Defval)
        end
    end.

%% Attach optional human-readable display names (6th tuple element) to local symbol definitions for .symtab profiling.
xa_obj_x64_apply_sym_names(Syms, NameM, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Syms),
            Hit = case (NameM =:= nil orelse NameM =:= []) of
                true -> nil;
                false -> maps:get(al_nth(0, S), NameM, nil)
            end,
            xa_obj_x64_apply_sym_names(
                al_cdr(Syms),
                NameM,
                al_cons(case is_list(Hit) of
                    true -> [al_nth(0, S), al_nth(1, S), al_nth(2, S), al_nth(3, S), al_nth(4, S), Hit];
                    false -> S
                end, Acc)
            )
    end.

%% Keep raw list output for direct assembler callers without a target request; the CLI uses flat payloads.
% local
xa_obj_x64_section_payload(Chunks, FlatP) ->
    case al_truthy(FlatP) of
        true -> xa_obj_chunks_str(Chunks);
        false -> xa_obj_unpack_chunks_loop(lists:reverse(Chunks), nil)
    end.

%% Fails closed unless pass 2 emitted exactly the `sz` bytes pass 1 sized for a section (`what`): every label,
%% relocation and symbol size was placed from the pass-1 sizes, so an opcode the two passes read differently (the
%% old Win64 probe pseudo-op 180 sized as a 9-byte movdqu-xrip) would otherwise shift them silently.
% local
xa_obj_x64_chk_sec_size(Bytes, Sz, What) ->
    case (al_len(Bytes) =:= Sz) of
        true -> Bytes;
        false -> error(("xa-emit-x64-obj-bundle: pass 2 emitted " ++ (al_str(al_len(Bytes)) ++ (" " ++ (What ++ (" bytes but pass 1 sized " ++ al_str(Sz)))))))
    end.

%% Assemble x86-64 code/data IR, selecting the payload representation after encoding the packed chunks.
% local
xa_emit_x64_obj_bundle_format(CodeInsts, DataInsts, BssSize, GlobalDefs, ExtSyms, Opts, FlatP) ->
    Ncode0 = xa_norm_insts(CodeInsts),
    Ncode = case al_truthy(FlatP) of
        true -> al_nth(2, xa_relax_code_chunk(Ncode0, 0, 0, nil));
        false -> Ncode0
    end,
    Ndata = xa_norm_insts(DataInsts),
    Cp1 = xa_obj_x64_pass1(Ncode, 0, #{}, nil),
    TextSz = al_nth(0, Cp1),
    TextM = al_nth(1, Cp1),
    TextOrd = al_nth(2, Cp1),
    Dp1 = xa_obj_x64_pass1(Ndata, 0, #{}, nil),
    DataSz = al_nth(0, Dp1),
    DataM = al_nth(1, Dp1),
    DataOrd = al_nth(2, Dp1),
    BssPairs0 = xa_obj_x64_opt_get(Opts, 'bss-labels', nil),
    BssPairs = case al_null(assoc("xa_bss_base", BssPairs0)) of
        true -> al_cons(al_cons("xa_bss_base", 0), BssPairs0);
        false -> BssPairs0
    end,
    BssR = xa_obj_x64_index_bss(BssPairs, #{}, nil),
    RtBssLabels = xa_obj_x64_opt_get(Opts, 'rt-bss-labels', nil),
    BssM = xa_rt_bss_bind_labels(RtBssLabels, 0, al_car(BssR)),
    BssSyms = xa_append_fast(al_cdr(BssR), xa_obj_x64_mk_sec_syms(RtBssLabels, bss, BssSize, obj, nil)),
    ExtM = xa_obj_x64_str_set(ExtSyms, #{}),
    SymNames = xa_obj_x64_opt_get(Opts, 'sym-names', nil),
    TextSyms0 = xa_obj_x64_mk_sec_syms(TextOrd, text, TextSz, func, nil),
    TextSyms = case (SymNames =:= nil orelse SymNames =:= []) of
        true -> TextSyms0;
        false -> xa_obj_x64_apply_sym_names(TextSyms0, SymNames, nil)
    end,
    DataSyms = xa_obj_x64_mk_sec_syms(DataOrd, data, DataSz, obj, nil),
    LocalDefs = (TextSyms ++ (DataSyms ++ BssSyms)),
    SymM = xa_obj_x64_sym_map(LocalDefs, #{}),
    GdefsResolved = xa_obj_x64_resolve_globals(GlobalDefs, SymM, nil),
    Cp2 = xa_obj_x64_pass2_code(Ncode, 0, TextM, DataM, BssM, ExtM, nil, nil),
    TextBytes = xa_obj_x64_chk_sec_size(xa_obj_x64_section_payload(al_car(Cp2), FlatP), TextSz, ".text"),
    Dp2 = xa_obj_x64_pass2_data(Ndata, 0, TextM, DataM, BssM, ExtM, nil, nil),
    DataBytes = xa_obj_x64_chk_sec_size(xa_obj_x64_section_payload(al_car(Dp2), FlatP), DataSz, ".data"),
    Tmap = xa_obj_map_num_trelocs(al_cdr(Cp2), TextM, DataM, #{}, nil, nil),
    Dmap = xa_obj_map_num_drelocs(al_cdr(Dp2), TextM, DataM, al_nth(2, Tmap), al_nth(1, Tmap), nil),
    Trelocs = al_nth(0, Tmap),
    Drelocs = al_nth(0, Dmap),
    LocalDefsAll = xa_append_fast(LocalDefs, lists:reverse(al_nth(1, Dmap))),
    LibP = xa_obj_x64_opt_get(Opts, 'lib-p', nil),
    LibPfx = xa_obj_x64_opt_get(Opts, 'lib-pfx', ""),
    [
        "x86-64",
        "linux",
        "elf64",
        LibP,
        LibPfx,
        0,
        0,
        TextBytes,
        DataBytes,
        BssSize,
        Trelocs,
        Drelocs,
        LocalDefsAll,
        GdefsResolved,
        ExtSyms
    ].

%% Preserve the byte-list bundle interface for direct, unoptioned assembler callers.
xa_emit_x64_obj_bundle(CodeInsts, DataInsts, BssSize, GlobalDefs, ExtSyms, Opts) ->
    xa_emit_x64_obj_bundle_format(CodeInsts, DataInsts, BssSize, GlobalDefs, ExtSyms, Opts, nil).

%% Encode 7-byte r15-pinned TC load/store (REX.W|B opc ModRM(10,r,7) disp32).
xa_enc_r15op_raw(Opc, R, Off, Acc) ->
    Rex = xa_rex(1, xa_reg_hi(R), 0, 1),
    Mrm = xa_modrm(2, xa_reg_lo(R), 7),
    D32 = xa_chk_i32(Off, "tc-r15-offset"),
    al_cons(xa_pk3_u32(Rex, Opc, Mrm, D32), Acc).

%% Encode 11-byte r15-pinned TC 64-bit immediate store (0x49 0xC7 0x87 off32 imm32).
xa_enc_mov_r15i64_raw(Off, Imm, Acc) ->
    O32 = xa_chk_i32(Off, "tc-r15-imm-off"),
    I32 = xa_chk_i32(Imm, "tc-r15-imm-val"),
    _Th1 = Acc,
    _Th2 = al_cons(xa_pk3_u32(73, 199, 135, O32), _Th1),
    al_cons(xa_pk_u32(I32), _Th2).

%% Return exact encoded byte length of an IR instruction, honoring tc-r15 sizing for ops 70/71/150; the Win64 probe
%% pseudo-op 182 is always the 8-byte `test [rsp-disp32], rsp`, so pass 1 matches pass 2 whatever the tc-r15 setting.
xa_inst_size_opts(Ins, Pos, TcR15P) ->
    Op = al_car(Ins),
    case (Op =:= 182) of
        true -> 8;
        false -> case (al_truthy(TcR15P) andalso ((Op =:= 70) orelse (Op =:= 71))) of
            true -> 7;
            false -> case (al_truthy(TcR15P) andalso (Op =:= 150)) of
                true -> 11;
                false -> xa_inst_size(Ins, Pos)
            end
        end
    end.

%% Encode one x86-64 IR instruction honoring tc-r15 TC lowering and fail-closed target checks.
xa_enc_inst_raw_opts(Ins, Vaddr, Lbls, Acc, TcR15P, Win64P) ->
    Op = al_car(Ins),
    case (al_truthy(Win64P) andalso (Op =:= 53)) of
        true -> error("xa-enc-inst-raw-opts: raw syscall instruction (op 53) is forbidden on Windows x64");
        false -> case (al_truthy(TcR15P) andalso ((Op =:= 177) orelse (Op =:= 178))) of
            true -> error("xa-enc-inst-raw-opts: rdgsbase/wrgsbase (ops 177/178) are forbidden in tc-r15 mode");
            false -> case (al_truthy(TcR15P) andalso (Op =:= 70)) of
                true -> xa_enc_r15op_raw(139, al_nth(1, Ins), al_nth(2, Ins), Acc);
                false -> case (al_truthy(TcR15P) andalso (Op =:= 71)) of
                    true -> xa_enc_r15op_raw(137, al_nth(2, Ins), al_nth(1, Ins), Acc);
                    false -> case (al_truthy(TcR15P) andalso (Op =:= 150)) of
                        true -> xa_enc_mov_r15i64_raw(al_nth(1, Ins), al_nth(2, Ins), Acc);
                        false -> case (al_truthy(Win64P) andalso (Op =:= 182)) of
                            true -> [xa_pk_u32(xa_chk_i32(al_nth(1, Ins), "win64-probe")) | al_cons(xa_pk4(72, 133, 164, 36), Acc)];
                            false -> xa_enc_inst_raw(Ins, Vaddr, Lbls, Acc)
                        end
                    end
                end
            end
        end
    end.

%% Pass 1 for relocatable .text/.data with optional tc-r15 instruction sizing (duplicate labels are a hard error).
xa_obj_x64_pass1_opts(Insts, Pos, Lmap, RevOrd, TcR15P) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> [Pos, Lmap, lists:reverse(RevOrd)];
        false ->
            Ins = al_car(Insts),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true ->
                    Lbl = al_nth(1, Ins),
                    case maps:is_key(Lbl, Lmap) of
                        true -> error(("xa-emit-x64-obj-bundle-opts: duplicate label definition: " ++ al_str(Lbl)));
                        false ->
                            xa_obj_x64_pass1_opts(
                                al_cdr(Insts),
                                Pos,
                                al_put(Lmap, Lbl, Pos),
                                al_cons(al_cons(Lbl, Pos), RevOrd),
                                TcR15P
                            )
                    end;
                false ->
                    xa_obj_x64_pass1_opts(
                        al_cdr(Insts),
                        al_wrap((Pos + xa_inst_size_opts(Ins, Pos, TcR15P))),
                        Lmap,
                        RevOrd,
                        TcR15P
                    )
            end
    end.

%% Pass 2 for relocatable .text honoring tc-r15 encoding, Win64 page probes and fail-closed checks (RIP refs to gensym labels
%% are resolved in place).
xa_obj_x64_pass2_code_opts(Insts, Pos, TextM, DataM, BssM, ExtM, BytesAcc, RelsAcc, TcR15P, Win64P) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> al_cons(BytesAcc, lists:reverse(RelsAcc));
        false ->
            Ins = al_car(Insts),
            Op = al_car(Ins),
            Sz = xa_inst_size_opts(Ins, Pos, TcR15P),
            case Op of
                0 -> xa_obj_x64_pass2_code_opts(
                    al_cdr(Insts),
                    Pos,
                    TextM,
                    DataM,
                    BssM,
                    ExtM,
                    BytesAcc,
                    RelsAcc,
                    TcR15P,
                    Win64P
                );
                AlCase_1 when AlCase_1 =:= 7; AlCase_1 =:= 9 -> Lbl = al_nth(1, Ins),
                case maps:is_key(Lbl, TextM) of
                    true -> xa_obj_x64_pass2_code_opts(
                        al_cdr(Insts),
                        al_wrap((Pos + Sz)),
                        TextM,
                        DataM,
                        BssM,
                        ExtM,
                        xa_enc_rel5_dst(
                            case (Op =:= 9) of
                                true -> 232;
                                false -> 233
                            end,
                            Lbl,
                            maps:get(Lbl, TextM, nil),
                            Pos,
                            BytesAcc
                        ),
                        RelsAcc,
                        TcR15P,
                        Win64P
                    );
                    false -> case maps:is_key(Lbl, ExtM) of
                        true -> xa_obj_x64_pass2_code_opts(
                            al_cdr(Insts),
                            al_wrap((Pos + Sz)),
                            TextM,
                            DataM,
                            BssM,
                            ExtM,
                            al_cons(xa_pk1_u32(
                                case (Op =:= 9) of
                                    true -> 232;
                                    false -> 233
                                end,
                                0
                            ), BytesAcc),
                            al_cons([al_wrap((Pos + 1)), 'x64-plt32', ext, Lbl, 0, al_wrap((Pos + 5))], RelsAcc),
                            TcR15P,
                            Win64P
                        );
                        false -> error(("xa-emit-x64-obj-bundle-opts: undefined call/jmp target: " ++ Lbl))
                    end
                end;
                AlCase_2 when AlCase_2 =:= 5; AlCase_2 =:= 6; AlCase_2 =:= 8 -> Lbl_1 = case (Op =:= 8) of
                    true -> al_nth(1, Ins);
                    false -> al_nth(2, Ins)
                end,
                Dst = maps:get(Lbl_1, TextM, nil),
                case (Dst =:= nil orelse Dst =:= []) of
                    true -> error(("xa-emit-x64-obj-bundle-opts: undefined intra-text branch target: " ++ Lbl_1));
                    false ->
                        Nb = case Op of
                            5 -> xa_enc_jcc_dst(al_nth(1, Ins), Lbl_1, Dst, Pos, BytesAcc);
                            6 -> xa_enc_jccs_raw(al_nth(1, Ins), Lbl_1, Pos, TextM, BytesAcc);
                            _ -> xa_enc_jmps_raw_to(Lbl_1, Pos, TextM, BytesAcc)
                        end,
                        xa_obj_x64_pass2_code_opts(
                            al_cdr(Insts),
                            al_wrap((Pos + Sz)),
                            TextM,
                            DataM,
                            BssM,
                            ExtM,
                            Nb,
                            RelsAcc,
                            TcR15P,
                            Win64P
                        )
                end;
                AlCase_3 when AlCase_3 =:= 15; AlCase_3 =:= 16; AlCase_3 =:= 17 -> Lbl_2 = case (Op =:= 17) of
                    true -> al_nth(1, Ins);
                    false -> al_nth(2, Ins)
                end,
                R = case (Op =:= 17) of
                    true -> al_nth(2, Ins);
                    false -> al_nth(1, Ins)
                end,
                Opc = case Op of
                    15 -> 141;
                    16 -> 139;
                    _ -> 137
                end,
                Skind = xa_obj_x64_classify_lbl(Lbl_2, TextM, DataM, BssM, ExtM),
                LocalP = ((Skind =:= text) andalso (not is_list(Lbl_2))),
                Disp = case al_truthy(LocalP) of
                    true -> al_wrap((maps:get(Lbl_2, TextM, nil) - al_wrap((Pos + 7))));
                    false -> 0
                end,
                Nb_1 = al_cons(xa_pk3_u32(xa_rex_w1(xa_reg_hi(R), 0), Opc, xa_modrm(0, xa_reg_lo(R), 5), Disp), BytesAcc),
                Nr = case al_truthy(LocalP) of
                    true -> RelsAcc;
                    false -> al_cons([al_wrap((Pos + 3)), 'x64-pc32', Skind, Lbl_2, 0, al_wrap((Pos + 7))], RelsAcc)
                end,
                xa_obj_x64_pass2_code_opts(
                    al_cdr(Insts),
                    al_wrap((Pos + Sz)),
                    TextM,
                    DataM,
                    BssM,
                    ExtM,
                    Nb_1,
                    Nr,
                    TcR15P,
                    Win64P
                );
                180 -> Res = xa_obj_x64_enc_movdqu_xrip(Ins, Pos, Sz, TextM, DataM, BssM, ExtM, BytesAcc, RelsAcc),
                xa_obj_x64_pass2_code_opts(
                    al_cdr(Insts),
                    al_wrap((Pos + Sz)),
                    TextM,
                    DataM,
                    BssM,
                    ExtM,
                    al_car(Res),
                    al_cdr(Res),
                    TcR15P,
                    Win64P
                );
                47 -> error(("xa-emit-x64-obj-bundle-opts: quad-label (op 47) is not permitted in .text: " ++ al_str(al_nth(1, Ins))));
                _ -> xa_obj_x64_pass2_code_opts(
                    al_cdr(Insts),
                    al_wrap((Pos + Sz)),
                    TextM,
                    DataM,
                    BssM,
                    ExtM,
                    xa_enc_inst_raw_opts(Ins, Pos, TextM, BytesAcc, TcR15P, Win64P),
                    RelsAcc,
                    TcR15P,
                    Win64P
                )
            end
    end.

%% Return true when x86-64 GPR number r is nonvolatile under the Windows x64 ABI (rbx,rbp,rsi,rdi,r12..r15).
xa_obj_x64_win64_nonvol_p(R) ->
    ((R =:= 3) orelse
        (R =:= 5) orelse
        (R =:= 6) orelse
        (R =:= 7) orelse
        (R =:= 12) orelse
        (R =:= 13) orelse
        (R =:= 14) orelse
        (R =:= 15)).

%% Return true when an IR instruction outside a frame (before the prologue) leaves rsp and rbp untouched: GPR-destination
%% ops must not target rsp/rbp, pop is rejected; stores, compares, branches, calls and SSE ops never write them.
xa_obj_x64_unw_pre_ok_p(Ins) ->
    Op = al_car(Ins),
    case Op of
        19 -> nil;
        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 2; AlCase_1 =:= 4; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 14; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 29; AlCase_1 =:= 30; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 37; AlCase_1 =:= 38; AlCase_1 =:= 40; AlCase_1 =:= 42; AlCase_1 =:= 44; AlCase_1 =:= 187; AlCase_1 =:= 245; AlCase_1 =:= 246; AlCase_1 =:= 247; AlCase_1 =:= 52; AlCase_1 =:= 56; AlCase_1 =:= 57; AlCase_1 =:= 58; AlCase_1 =:= 61; AlCase_1 =:= 62; AlCase_1 =:= 63; AlCase_1 =:= 64; AlCase_1 =:= 65; AlCase_1 =:= 66; AlCase_1 =:= 238; AlCase_1 =:= 67; AlCase_1 =:= 69; AlCase_1 =:= 70; AlCase_1 =:= 77; AlCase_1 =:= 78; AlCase_1 =:= 189; AlCase_1 =:= 80; AlCase_1 =:= 84; AlCase_1 =:= 93; AlCase_1 =:= 120; AlCase_1 =:= 132; AlCase_1 =:= 135; AlCase_1 =:= 137; AlCase_1 =:= 138; AlCase_1 =:= 207; AlCase_1 =:= 139; AlCase_1 =:= 141; AlCase_1 =:= 143; AlCase_1 =:= 145; AlCase_1 =:= 148; AlCase_1 =:= 163; AlCase_1 =:= 183; AlCase_1 =:= 260; AlCase_1 =:= 261; AlCase_1 =:= 266; AlCase_1 =:= 271; AlCase_1 =:= 272 -> D = al_nth(1, Ins),
        (not ((D =:= 4) orelse (D =:= 5)));
        76 -> D_1 = al_nth(2, Ins),
        (not ((D_1 =:= 4) orelse (D_1 =:= 5)));
        _ -> true
    end.

%% Close a push-rbp / mov-rbp-rsp prologue followed by nk pushes: pad with a virtual 8-byte alloc when nk is odd so
%% rbp == described rsp + 16*F, then append SET_FPREG(rbp, F) so later rsp moves in the body never affect unwinding.
%% With more than 30 pushes F would overflow the 4-bit FrameOffset (240 bytes), so SET_FPREG(rbp, 15) goes right after
%% the 30th push and the later pushes (8-byte allocations such as counted-frame nil slots) are left undescribed: the
%% unwinder resets rsp from rbp before undoing the first 30, and the prolog then ends at that SET_FPREG. Returns the
%% reversed op list; a nonvolatile register pushed past the 30th push cannot be described and fails compilation.
xa_obj_x64_unw_fp_close(Fn, Ops, Pro, Nk) ->
    case (Nk =< 30) of
        true ->
            Pad = case ((Nk band 1) =:= 1) of
                true -> 8;
                false -> 0
            end,
            F = (al_wrap((al_wrap((Nk * 8)) + Pad)) bsr 4),
            Ops1 = case (Pad =:= 8) of
                true -> al_cons([alloc, Pro, 8], Ops);
                false -> Ops
            end,
            al_cons(['set-fpreg', Pro, 5, F], Ops1);
        false ->
            Kept = xa_obj_x64_unw_drop_allocs(Fn, Ops, al_wrap((Nk - 30))),
            al_cons(['set-fpreg', al_nth(1, al_car(Kept)), 5, 15], Kept)
    end.

%% Drop the k newest ops of a reversed rbp-frame push list for xa-obj-x64-unw-fp-close; each must be an 8-byte alloc
%% (an immediate or volatile register push), since a nonvolatile push there would never be restored by the unwinder.
xa_obj_x64_unw_drop_allocs(Fn, Ops, K) ->
    case (K =< 0) of
        true -> Ops;
        false -> case (al_car(al_car(Ops)) =:= alloc) of
            true -> xa_obj_x64_unw_drop_allocs(Fn, al_cdr(Ops), al_wrap((K - 1)));
            false -> error(("xa-emit-x64-obj-bundle-opts: Win64 unwind: nonvolatile push past the 30-push SET_FPREG window in " ++ al_str(Fn)))
        end
    end.

%% Fail closed when the 255-byte PrologSize limit cuts a prologue short: in an rbp frame the remaining run of pushes is
%% left to the frame register like the pushes past the 30th, so it must hold no nonvolatile register; in an rsp-only
%% prologue a push, stack allocation, xmm save or frame-register set past the limit could never be described.
xa_obj_x64_unw_chk_cutoff(Fn, Mode, Insts) ->
    case (Mode =:= fppush) of
        true -> xa_obj_x64_unw_chk_tail_pushes(Fn, Insts);
        false -> case ((Mode =:= nofp) andalso
            (is_list(Insts) andalso Insts =/= []) andalso
            al_truthy(xa_obj_x64_unw_prolog_op_p(al_car(Insts)))) of
            true -> error(("xa-emit-x64-obj-bundle-opts: Win64 unwind: prologue longer than 255 bytes in " ++ al_str(Fn)));
            false -> true
        end
    end.

%% Walk the run of pushes (op 18 register, op 20 immediate) at the head of insts, rejecting any nonvolatile register.
xa_obj_x64_unw_chk_tail_pushes(Fn, Insts) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> true;
        false -> case (al_car(al_car(Insts)) =:= 20) of
            true -> xa_obj_x64_unw_chk_tail_pushes(Fn, al_cdr(Insts));
            false -> case ((al_car(al_car(Insts)) =:= 18) andalso
                (not al_truthy(xa_obj_x64_win64_nonvol_p(al_nth(1, al_car(Insts)))))) of
                true -> xa_obj_x64_unw_chk_tail_pushes(Fn, al_cdr(Insts));
                false -> case (al_car(al_car(Insts)) =:= 18) of
                    true -> error(("xa-emit-x64-obj-bundle-opts: Win64 unwind: nonvolatile push past the 30-push SET_FPREG window in " ++ al_str(Fn)));
                    false -> true
                end
            end
        end
    end.

%% True for a nofp prologue insn or Win64 stack probe before sub rsp (push, probe 182, sub rsp 8k, mov/lea rbp, xmm save).
xa_obj_x64_unw_prolog_op_p(Ins) ->
    Op = al_car(Ins),
    ((Op =:= 18) orelse
        (Op =:= 20) orelse
        (Op =:= 182) orelse
        ((Op =:= 1) andalso (al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) =:= 4)) orelse
        ((Op =:= 12) andalso
            (al_nth(1, Ins) =:= 4) andalso
            (al_nth(2, Ins) > 0) andalso
            ((al_nth(2, Ins) band 7) =:= 0)) orelse
        ((Op =:= 14) andalso (al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) =:= 4)) orelse
        (((Op =:= 151) orelse (Op =:= 98)) andalso (al_nth(1, Ins) =:= 4) andalso (al_nth(3, Ins) >= 6))).

%% Finish the reversed op list of the current collection mode (only an open rbp frame needs closing).
xa_obj_x64_unw_final(Fn, Mode, Ops, Pro, Nk) ->
    case (Mode =:= fppush) of
        true -> xa_obj_x64_unw_fp_close(Fn, Ops, Pro, Nk);
        false -> Ops
    end.

%% Append a finished unwind entry (fn-name start end prolog-size ops-asc) if non-empty; prolog ends at newest op (or SET_FPREG cap).
xa_obj_x64_unw_emit(Fn, Start, Pos, Pro, Ops, Acc) ->
    case ((not (Fn =:= nil orelse Fn =:= [])) andalso (is_list(Ops) andalso Ops =/= [])) of
        true ->
            al_cons([
    Fn,
    Start,
    Pos,
    case (al_nth(1, al_car(Ops)) < Pro) of
        true -> al_nth(1, al_car(Ops));
        false -> Pro
    end,
    lists:reverse(Ops)
], Acc);
        false -> Acc
    end.

%% Rewrite a reversed op list so every op applies at offset 0 (continuation label reusing preceding frame, e.g. rt_try_catch).
xa_obj_x64_unw_zero_offs(Ops, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            O = al_car(Ops),
            xa_obj_x64_unw_zero_offs(al_cdr(Ops), al_cons([al_car(O) | al_cons(0, al_cdr(al_cdr(O)))], Acc))
    end.

%% Return the unwind op for a push of GPR r (PUSH_NONVOL for Win64 nonvolatile registers, else an 8-byte alloc).
xa_obj_x64_unw_push_op(R, Rel) ->
    case al_truthy(xa_obj_x64_win64_nonvol_p(R)) of
        true -> ['push-nonvol', Rel, R];
        false -> [alloc, Rel, 8]
    end.

%% Collect per-function Win64 SEH unwind records from normalized .text IR (design 5.3).
%% Modes: pre (stack check / tests before the frame), fpwait (after push rbp), fppush (rbp frame established; pushes
%% follow), nofp (rsp-only prologue: pushes, sub rsp, xmm saves, optional SET_FPREG last), done.
%% rbp frames are described with SET_FPREG so body pushes and call.ext areas stay unwindable; the continuation labels
%% rt_tail_guard_ret and rt_try_catch run inside an already established rbp frame and get offset-0 records.
%% Each record is (fn-name start-off end-off prolog-size ops-asc) in ascending function order.
xa_obj_x64_collect_unwind(Insts, Pos, TcR15P, Fn, Start, Mode, Pro, Ops, Nk, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> lists:reverse(xa_obj_x64_unw_emit(Fn, Start, Pos, Pro, xa_obj_x64_unw_final(Fn, Mode, Ops, Pro, Nk), Acc));
        false ->
            Ins = al_car(Insts),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true ->
                    Lbl = al_nth(1, Ins),
                    case (Lbl =:= "rt_tail_guard_ret") of
                        true -> xa_obj_x64_collect_unwind(
                            al_cdr(Insts),
                            Pos,
                            TcR15P,
                            Lbl,
                            Pos,
                            done,
                            0,
                            [['set-fpreg', 0, 5, 1], [alloc, 0, 16], ['push-nonvol', 0, 5]],
                            0,
                            xa_obj_x64_unw_emit(Fn, Start, Pos, Pro, xa_obj_x64_unw_final(Fn, Mode, Ops, Pro, Nk), Acc)
                        );
                        false -> case (Lbl =:= "rt_try_catch") of
                            true -> xa_obj_x64_collect_unwind(
                                al_cdr(Insts),
                                Pos,
                                TcR15P,
                                Lbl,
                                Pos,
                                done,
                                0,
                                xa_obj_x64_unw_zero_offs(xa_obj_x64_unw_final(Fn, Mode, Ops, Pro, Nk), nil),
                                0,
                                xa_obj_x64_unw_emit(Fn, Start, Pos, Pro, xa_obj_x64_unw_final(Fn, Mode, Ops, Pro, Nk), Acc)
                            );
                            false -> case (is_list(Lbl) andalso (not al_truthy(xa_obj_dot_lbl_p(Lbl)))) of
                                true -> xa_obj_x64_collect_unwind(
                                    al_cdr(Insts),
                                    Pos,
                                    TcR15P,
                                    Lbl,
                                    Pos,
                                    pre,
                                    0,
                                    nil,
                                    0,
                                    xa_obj_x64_unw_emit(Fn, Start, Pos, Pro, xa_obj_x64_unw_final(Fn, Mode, Ops, Pro, Nk), Acc)
                                );
                                false -> case (Mode =:= pre) of
                                    true -> xa_obj_x64_collect_unwind(al_cdr(Insts), Pos, TcR15P, Fn, Start, Mode, Pro, Ops, Nk, Acc);
                                    false -> xa_obj_x64_collect_unwind(
                                        al_cdr(Insts),
                                        Pos,
                                        TcR15P,
                                        Fn,
                                        Start,
                                        done,
                                        Pro,
                                        xa_obj_x64_unw_final(Fn, Mode, Ops, Pro, Nk),
                                        0,
                                        Acc
                                    )
                                end
                            end
                        end
                    end;
                false ->
                    Npos = al_wrap((Pos + xa_inst_size_opts(Ins, Pos, TcR15P))),
                    Rel = al_wrap((Npos - Start)),
                    case ((Mode =:= done) orelse ((not (Mode =:= pre)) andalso (Rel > 255))) of
                        true -> _Cut = xa_obj_x64_unw_chk_cutoff(Fn, Mode, Insts),
                        xa_obj_x64_collect_unwind(
                            al_cdr(Insts),
                            Npos,
                            TcR15P,
                            Fn,
                            Start,
                            done,
                            Pro,
                            xa_obj_x64_unw_final(Fn, Mode, Ops, Pro, Nk),
                            0,
                            Acc
                        );
                        false -> case (Mode =:= pre) of
                            true -> case ((Op =:= 18) andalso (al_nth(1, Ins) =:= 5)) of
                                true -> xa_obj_x64_collect_unwind(
                                    al_cdr(Insts),
                                    Npos,
                                    TcR15P,
                                    Fn,
                                    Pos,
                                    fpwait,
                                    al_wrap((Npos - Pos)),
                                    [['push-nonvol', al_wrap((Npos - Pos)), 5]],
                                    0,
                                    Acc
                                );
                                false -> case ((Op =:= 18) orelse (Op =:= 20) orelse ((Op =:= 12) andalso (al_nth(1, Ins) =:= 4))) of
                                    true -> xa_obj_x64_collect_unwind(Insts, Pos, TcR15P, Fn, Pos, nofp, 0, Ops, Nk, Acc);
                                    false -> case al_truthy(xa_obj_x64_unw_pre_ok_p(Ins)) of
                                        true -> xa_obj_x64_collect_unwind(al_cdr(Insts), Npos, TcR15P, Fn, Start, pre, Pro, Ops, Nk, Acc);
                                        false -> xa_obj_x64_collect_unwind(al_cdr(Insts), Npos, TcR15P, Fn, Start, done, Pro, Ops, 0, Acc)
                                    end
                                end
                            end;
                            false -> case (Mode =:= fpwait) of
                                true -> case ((Op =:= 1) andalso (al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) =:= 4)) of
                                    true -> xa_obj_x64_collect_unwind(al_cdr(Insts), Npos, TcR15P, Fn, Start, fppush, Rel, Ops, 0, Acc);
                                    false -> xa_obj_x64_collect_unwind(Insts, Pos, TcR15P, Fn, Start, nofp, Pro, Ops, Nk, Acc)
                                end;
                                false -> case (Mode =:= fppush) of
                                    true -> case (Op =:= 18) of
                                        true -> xa_obj_x64_collect_unwind(
                                            al_cdr(Insts),
                                            Npos,
                                            TcR15P,
                                            Fn,
                                            Start,
                                            fppush,
                                            Rel,
                                            al_cons(xa_obj_x64_unw_push_op(al_nth(1, Ins), Rel), Ops),
                                            al_wrap((Nk + 1)),
                                            Acc
                                        );
                                        false -> case (Op =:= 20) of
                                            true -> xa_obj_x64_collect_unwind(
                                                al_cdr(Insts),
                                                Npos,
                                                TcR15P,
                                                Fn,
                                                Start,
                                                fppush,
                                                Rel,
                                                al_cons([alloc, Rel, 8], Ops),
                                                al_wrap((Nk + 1)),
                                                Acc
                                            );
                                            false -> Lc = xa_obj_x64_leaf_unw_close(Fn, Ins, Ops, Pro, Rel, Nk),
                                            xa_obj_x64_collect_unwind(
                                                al_cdr(Insts),
                                                Npos,
                                                TcR15P,
                                                Fn,
                                                Start,
                                                done,
                                                al_car(Lc),
                                                al_cdr(Lc),
                                                0,
                                                Acc
                                            )
                                        end
                                    end;
                                    false -> case (Op =:= 18) of
                                        true -> xa_obj_x64_collect_unwind(
                                            al_cdr(Insts),
                                            Npos,
                                            TcR15P,
                                            Fn,
                                            Start,
                                            nofp,
                                            Rel,
                                            al_cons(xa_obj_x64_unw_push_op(al_nth(1, Ins), Rel), Ops),
                                            Nk,
                                            Acc
                                        );
                                        false -> case (Op =:= 20) of
                                            true -> xa_obj_x64_collect_unwind(
                                                al_cdr(Insts),
                                                Npos,
                                                TcR15P,
                                                Fn,
                                                Start,
                                                nofp,
                                                Rel,
                                                al_cons([alloc, Rel, 8], Ops),
                                                Nk,
                                                Acc
                                            );
                                            false -> case (Op =:= 182) of
                                                true -> xa_obj_x64_collect_unwind(al_cdr(Insts), Npos, TcR15P, Fn, Start, nofp, Pro, Ops, Nk, Acc);
                                                false -> case ((Op =:= 1) andalso (al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) =:= 4)) of
                                                    true -> xa_obj_x64_collect_unwind(
                                                        al_cdr(Insts),
                                                        Npos,
                                                        TcR15P,
                                                        Fn,
                                                        Start,
                                                        done,
                                                        Rel,
                                                        al_cons(['set-fpreg', Rel, 5, 0], Ops),
                                                        0,
                                                        Acc
                                                    );
                                                    false -> case ((Op =:= 12) andalso
                                                        (al_nth(1, Ins) =:= 4) andalso
                                                        (al_nth(2, Ins) > 0) andalso
                                                        ((al_nth(2, Ins) band 7) =:= 0)) of
                                                        true -> xa_obj_x64_collect_unwind(
                                                            al_cdr(Insts),
                                                            Npos,
                                                            TcR15P,
                                                            Fn,
                                                            Start,
                                                            nofp,
                                                            Rel,
                                                            al_cons([alloc, Rel, al_nth(2, Ins)], Ops),
                                                            Nk,
                                                            Acc
                                                        );
                                                        false -> case ((Op =:= 14) andalso
                                                            (al_nth(1, Ins) =:= 5) andalso
                                                            (al_nth(2, Ins) =:= 4) andalso
                                                            (al_nth(3, Ins) >= 0) andalso
                                                            (al_nth(3, Ins) =< 240) andalso
                                                            ((al_nth(3, Ins) band 15) =:= 0)) of
                                                            true -> xa_obj_x64_collect_unwind(
                                                                al_cdr(Insts),
                                                                Npos,
                                                                TcR15P,
                                                                Fn,
                                                                Start,
                                                                done,
                                                                Rel,
                                                                al_cons(['set-fpreg', Rel, 5, (al_nth(3, Ins) bsr 4)], Ops),
                                                                0,
                                                                Acc
                                                            );
                                                            false -> case (((Op =:= 151) orelse (Op =:= 98)) andalso
                                                                (al_nth(1, Ins) =:= 4) andalso
                                                                (al_nth(3, Ins) >= 6) andalso
                                                                (al_nth(2, Ins) >= 0) andalso
                                                                ((al_nth(2, Ins) band 15) =:= 0)) of
                                                                true -> xa_obj_x64_collect_unwind(
                                                                    al_cdr(Insts),
                                                                    Npos,
                                                                    TcR15P,
                                                                    Fn,
                                                                    Start,
                                                                    nofp,
                                                                    Rel,
                                                                    al_cons(['save-xmm128', Rel, al_nth(3, Ins), al_nth(2, Ins)], Ops),
                                                                    Nk,
                                                                    Acc
                                                                );
                                                                false -> xa_obj_x64_collect_unwind(al_cdr(Insts), Npos, TcR15P, Fn, Start, done, Pro, Ops, 0, Acc)
                                                            end
                                                        end
                                                    end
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

%% Emit Win64 page probes (op 182 = test [rsp+d], rsp) for every 4 KiB page from rsp-4096 down to rsp-n.
xa_obj_x64_win64_probes(K, N, Acc) ->
    case (K > N) of
        true ->
            case ((N band 4095) =:= 0) of
                true -> Acc;
                false -> al_cons([182, al_wrap((0 - N))], Acc)
            end;
        false -> xa_obj_x64_win64_probes(al_wrap((K + 4096)), N, al_cons([182, al_wrap((0 - K))], Acc))
    end.

%% Precede each Win64 `sub rsp, N` with N >= 4096 by page probes (the __chkstk rule) so a large frame can never
%% skip the thread's guard page on a partially committed stack.
xa_obj_x64_win64_probe_expand(Insts, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Insts),
            case ((al_car(Ins) =:= 12) andalso (al_nth(1, Ins) =:= 4) andalso (al_nth(2, Ins) >= 4096)) of
                true ->
                    xa_obj_x64_win64_probe_expand(
                        al_cdr(Insts),
                        al_cons(Ins, xa_obj_x64_win64_probes(4096, al_nth(2, Ins), Acc))
                    );
                false -> xa_obj_x64_win64_probe_expand(al_cdr(Insts), al_cons(Ins, Acc))
            end
    end.

%% Assemble x86-64 code/data IR honoring tc-r15 and Win64 unwind options; target-aware callers get flat sections.
xa_emit_x64_obj_bundle_opts(CodeInsts, DataInsts, BssSize, GlobalDefs, ExtSyms, Opts) ->
    TcR15P = (not al_null(xa_obj_x64_opt_get(Opts, 'tc-r15', nil))),
    Win64P = (not al_null(xa_obj_x64_opt_get(Opts, win64, nil))),
    FlatP = (not al_null(assoc(target, Opts))),
    case ((not al_truthy(TcR15P)) andalso (not al_truthy(Win64P))) of
        true -> xa_emit_x64_obj_bundle_format(CodeInsts, DataInsts, BssSize, GlobalDefs, ExtSyms, Opts, FlatP);
        false ->
            Ncode0 = xa_norm_insts(CodeInsts),
            Ncode = case al_truthy(Win64P) of
                true -> xa_obj_x64_win64_probe_expand(Ncode0, nil);
                false -> Ncode0
            end,
            Ndata = xa_norm_insts(DataInsts),
            Cp1 = xa_obj_x64_pass1_opts(Ncode, 0, #{}, nil, TcR15P),
            TextSz = al_nth(0, Cp1),
            TextM = al_nth(1, Cp1),
            TextOrd = al_nth(2, Cp1),
            Dp1 = xa_obj_x64_pass1_opts(Ndata, 0, #{}, nil, nil),
            DataSz = al_nth(0, Dp1),
            DataM = al_nth(1, Dp1),
            DataOrd = al_nth(2, Dp1),
            BssPairs0 = xa_obj_x64_opt_get(Opts, 'bss-labels', nil),
            BssPairs = case al_null(assoc("xa_bss_base", BssPairs0)) of
                true -> al_cons(al_cons("xa_bss_base", 0), BssPairs0);
                false -> BssPairs0
            end,
            BssR = xa_obj_x64_index_bss(BssPairs, #{}, nil),
            RtBssLabels = xa_obj_x64_opt_get(Opts, 'rt-bss-labels', nil),
            BssM = xa_rt_bss_bind_labels(RtBssLabels, 0, al_car(BssR)),
            BssSyms = xa_append_fast(al_cdr(BssR), xa_obj_x64_mk_sec_syms(RtBssLabels, bss, BssSize, obj, nil)),
            ExtM = xa_obj_x64_str_set(ExtSyms, #{}),
            TextSyms = xa_obj_x64_mk_sec_syms(TextOrd, text, TextSz, func, nil),
            DataSyms = xa_obj_x64_mk_sec_syms(DataOrd, data, DataSz, obj, nil),
            LocalDefs = (TextSyms ++ (DataSyms ++ BssSyms)),
            SymM = xa_obj_x64_sym_map(LocalDefs, #{}),
            GdefsResolved = xa_obj_x64_resolve_globals(GlobalDefs, SymM, nil),
            Cp2 = xa_obj_x64_pass2_code_opts(Ncode, 0, TextM, DataM, BssM, ExtM, nil, nil, TcR15P, Win64P),
            TextBytes = xa_obj_x64_chk_sec_size(xa_obj_x64_section_payload(al_car(Cp2), FlatP), TextSz, ".text"),
            Trelocs = al_cdr(Cp2),
            Dp2 = xa_obj_x64_pass2_data(Ndata, 0, TextM, DataM, BssM, ExtM, nil, nil),
            DataBytes = xa_obj_x64_chk_sec_size(xa_obj_x64_section_payload(al_car(Dp2), FlatP), DataSz, ".data"),
            Drelocs = al_cdr(Dp2),
            LibP = xa_obj_x64_opt_get(Opts, 'lib-p', nil),
            LibPfx = xa_obj_x64_opt_get(Opts, 'lib-pfx', ""),
            Td = xa_obj_x64_opt_get(Opts, target, nil),
            OsName = case al_truthy(Win64P) of
                true -> "windows";
                false -> case (is_list(Td) andalso Td =/= []) of
                    true -> al_nth(2, Td);
                    false -> "android"
                end
            end,
            ObjFmt = case al_truthy(Win64P) of
                true -> "coff64";
                false -> "elf64"
            end,
            case al_truthy(Win64P) of
                true ->
                    Unw = xa_obj_x64_collect_unwind(Ncode, 0, TcR15P, nil, 0, pre, 0, nil, 0, nil),
                    [
                        "x86-64",
                        OsName,
                        ObjFmt,
                        LibP,
                        LibPfx,
                        0,
                        0,
                        TextBytes,
                        DataBytes,
                        BssSize,
                        Trelocs,
                        Drelocs,
                        LocalDefs,
                        GdefsResolved,
                        ExtSyms,
                        Unw
                    ];
                false ->
                    [
                        "x86-64",
                        OsName,
                        ObjFmt,
                        LibP,
                        LibPfx,
                        0,
                        0,
                        TextBytes,
                        DataBytes,
                        BssSize,
                        Trelocs,
                        Drelocs,
                        LocalDefs,
                        GdefsResolved,
                        ExtSyms
                    ]
            end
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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

