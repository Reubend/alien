% [Alien pure view (erlang) | 66 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_a64_r4_media_leaf_ir/2, xa_be_a64_swap_rel_cc/1, xa_be_a64_pp_fold_shift_cmp_l/9, xa_be_a64_pp_fold_mul_one/8, xa_be_a64_pp_fold_mov_memrx/9, xa_be_a64_pp_ext_rule_w2/8, xa_be_a64_pp_ext_multi/8, xa_be_a64_pp_clean_rev_mov/1, xa_be_a64_pp_gap1_load/3, xa_be_a64_pp_fold_dead_fp_st/2, xa_be_a64_cd_jsrc/4, xa_be_a64_cold_diam_info/7, xa_be_a64_cd_check_jumps/13, xa_be_a64_lh_check_entries/12, xa_be_a64_pp_hoist_seg_base/6, xa_be_a64_wave2_selftest/0, xa_r5a_vp8_p0_row_onto/1, xa_r5a_vp8_lpf_plane_onto/1, xa_r5a_vp8_res_onto/1]).

%% Encode a 3-register ARMv8 instruction word `(base | rm<<16 | rn<<5 | rd)` as `(raw-u32 w)`.
% local
xa_r4a_r3(Base, Rd, Rn, Rm) ->
    ['raw-u32', (Base bor (al_wrap((Rm bsl 16)) bor (al_wrap((Rn bsl 5)) bor Rd)))].

%% Encode a 2-register ARMv8 instruction word `(base | rn<<5 | rd)` as `(raw-u32 w)`.
% local
xa_r4a_r2(Base, Rd, Rn) ->
    ['raw-u32', (Base bor (al_wrap((Rn bsl 5)) bor Rd))].

%% Emit one NEON 16B/iter byte-op loop onto reversed accumulator `acc` (x1=dst, x2=a, x3=b, x4=cnt16).
% local
xa_r4a_byte_op_arm(Acc, Lhead, Ins, Ldone) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, Lhead], _Th1),
    _Th3 = al_cons(xa_r4a_r2(1019282432, 0, 2), _Th2),
    _Th4 = al_cons(xa_r4a_r2(1019282432, 1, 3), _Th3),
    _Th5 = al_cons(Ins, _Th4),
    _Th6 = al_cons(xa_r4a_r2(1015088128, 0, 1), _Th5),
    _Th7 = al_cons(['sub-i', 4, 4, 16], _Th6),
    _Th8 = al_cons([cbnz, 4, Lhead], _Th7),
    al_cons([b, Ldone], _Th8).

%% Emit `rt_r4_byte_op_hw(x0=op, x1=dst, x2=a, x3=b, x4=cnt16, x5=mode) -> x0=0`.
% local
xa_r4a_byte_op_ir(Lbl) ->
    A0 = begin
        _Th1 = [[lbl, Lbl]],
        _Th2 = al_cons(['cmp-i', 0, 0], _Th1),
        _Th3 = al_cons([bcond, "eq", ".Lr4b_0"], _Th2),
        _Th4 = al_cons(['cmp-i', 0, 1], _Th3),
        _Th5 = al_cons([bcond, "eq", ".Lr4b_1"], _Th4),
        _Th6 = al_cons(['cmp-i', 0, 2], _Th5),
        _Th7 = al_cons([bcond, "eq", ".Lr4b_2"], _Th6),
        _Th8 = al_cons(['cmp-i', 0, 3], _Th7),
        _Th9 = al_cons([bcond, "eq", ".Lr4b_3"], _Th8),
        _Th10 = al_cons(['cmp-i', 0, 4], _Th9),
        _Th11 = al_cons([bcond, "eq", ".Lr4b_4"], _Th10),
        al_cons([b, ".Lr4b_5"], _Th11)
    end,
    A1 = xa_r4a_byte_op_arm(A0, ".Lr4b_0", ['v-add', b16, 0, 0, 1], ".Lr4b_done"),
    A2 = xa_r4a_byte_op_arm(A1, ".Lr4b_1", ['v-sub', b16, 0, 0, 1], ".Lr4b_done"),
    A3 = xa_r4a_byte_op_arm(A2, ".Lr4b_2", xa_r4a_r3(1847591936, 0, 0, 1), ".Lr4b_done"),
    A4 = xa_r4a_byte_op_arm(A3, ".Lr4b_3", xa_r4a_r3(1847620608, 0, 0, 1), ".Lr4b_done"),
    A5 = xa_r4a_byte_op_arm(A4, ".Lr4b_4", xa_r4a_r3(1847618560, 0, 0, 1), ".Lr4b_done"),
    A6 = xa_r4a_byte_op_arm(A5, ".Lr4b_5", xa_r4a_r3(1847616512, 0, 0, 1), ".Lr4b_done"),
    lists:reverse(begin
    _Th1_1 = A6,
    _Th2_1 = al_cons([lbl, ".Lr4b_done"], _Th1_1),
    _Th3_1 = al_cons([movz, 0, 0, 0], _Th2_1),
    _Th4_1 = al_cons(['str-x', 31, 28, 224], _Th3_1),
    al_cons([ret], _Th4_1)
end).

%% Emit `rt_r4_swizzle4_hw(x0=dst, x1=src, x2=perm, x3=cnt_px4, x4=mode) -> x0=0`.
%% Builds 16B TBL index mask (`[sp..sp+15]`) and OR-0xff mask (`[sp+16..sp+31]`), then runs NEON 4 px/iter.
% local
xa_r4a_swizzle4_ir(Lbl) ->
    lists:reverse(begin
    _Th1 = [[lbl, Lbl]],
    _Th2 = al_cons(['sub-i', 31, 31, 32], _Th1),
    _Th3 = al_cons(['add-i', 17, 31, 0], _Th2),
    _Th4 = al_cons([movz, 5, 0, 0], _Th3),
    _Th5 = al_cons([lbl, ".Lr4sw_m"], _Th4),
    _Th6 = al_cons([ubfm, 6, 5, 0, 1], _Th5),
    _Th7 = al_cons(['add-r', 7, 6, 6], _Th6),
    _Th8 = al_cons(['add-r', 7, 7, 6], _Th7),
    _Th9 = al_cons([lsrv, 8, 2, 7], _Th8),
    _Th10 = al_cons([ubfm, 8, 8, 0, 2], _Th9),
    _Th11 = al_cons([ubfm, 9, 5, 2, 63], _Th10),
    _Th12 = al_cons([ubfm, 9, 9, 62, 61], _Th11),
    _Th13 = al_cons(['cmp-i', 8, 4], _Th12),
    _Th14 = al_cons([bcond, "ge", ".Lr4sw_c"], _Th13),
    _Th15 = al_cons(['add-r', 8, 8, 9], _Th14),
    _Th16 = al_cons(['add-r', 10, 17, 5], _Th15),
    _Th17 = al_cons(['str-b', 8, 10, 0], _Th16),
    _Th18 = al_cons(['str-b', 31, 10, 16], _Th17),
    _Th19 = al_cons([b, ".Lr4sw_n"], _Th18),
    _Th20 = al_cons([lbl, ".Lr4sw_c"], _Th19),
    _Th21 = al_cons([movz, 11, 255, 0], _Th20),
    _Th22 = al_cons(['add-r', 10, 17, 5], _Th21),
    _Th23 = al_cons(['str-b', 11, 10, 0], _Th22),
    _Th24 = al_cons(['cmp-i', 8, 5], _Th23),
    _Th25 = al_cons([bcond, "eq", ".Lr4sw_ff"], _Th24),
    _Th26 = al_cons(['str-b', 31, 10, 16], _Th25),
    _Th27 = al_cons([b, ".Lr4sw_n"], _Th26),
    _Th28 = al_cons([lbl, ".Lr4sw_ff"], _Th27),
    _Th29 = al_cons(['str-b', 11, 10, 16], _Th28),
    _Th30 = al_cons([lbl, ".Lr4sw_n"], _Th29),
    _Th31 = al_cons(['add-i', 5, 5, 1], _Th30),
    _Th32 = al_cons(['cmp-i', 5, 16], _Th31),
    _Th33 = al_cons([bcond, "lo", ".Lr4sw_m"], _Th32),
    _Th34 = al_cons(['ldr-q', 1, 31, 0], _Th33),
    _Th35 = al_cons(['ldr-q', 2, 31, 16], _Th34),
    _Th36 = al_cons([lbl, ".Lr4sw_lp"], _Th35),
    _Th37 = al_cons(xa_r4a_r2(1019282432, 0, 1), _Th36),
    _Th38 = al_cons(xa_r4a_r3(1308622848, 0, 0, 1), _Th37),
    _Th39 = al_cons(['v-orr', b16, 0, 0, 2], _Th38),
    _Th40 = al_cons(xa_r4a_r2(1015088128, 0, 0), _Th39),
    _Th41 = al_cons(['sub-i', 3, 3, 4], _Th40),
    _Th42 = al_cons([cbnz, 3, ".Lr4sw_lp"], _Th41),
    _Th43 = al_cons(['add-i', 31, 31, 32], _Th42),
    _Th44 = al_cons([movz, 0, 0, 0], _Th43),
    _Th45 = al_cons(['str-x', 31, 28, 224], _Th44),
    al_cons([ret], _Th45)
end).

%% Emit `rt_r4_deinterleave_hw(x0=dst, x1=dstr, x2=src, x3=ch, x4=cnt16, x5=mode) -> x0=0`.
%% Native ARMv8 NEON `ld2`/`ld3`/`ld4` 16 pixels/iter.
% local
xa_r4a_deinterleave_ir(Lbl) ->
    lists:reverse(begin
    _Th1 = [[lbl, Lbl]],
    _Th2 = al_cons(['add-r', 6, 0, 1], _Th1),
    _Th3 = al_cons(['add-r', 7, 6, 1], _Th2),
    _Th4 = al_cons(['add-r', 8, 7, 1], _Th3),
    _Th5 = al_cons(['cmp-i', 3, 2], _Th4),
    _Th6 = al_cons([bcond, "eq", ".Lr4d_2"], _Th5),
    _Th7 = al_cons(['cmp-i', 3, 3], _Th6),
    _Th8 = al_cons([bcond, "eq", ".Lr4d_3"], _Th7),
    _Th9 = al_cons([lbl, ".Lr4d_4"], _Th8),
    _Th10 = al_cons(xa_r4a_r2(1289682944, 0, 2), _Th9),
    _Th11 = al_cons(xa_r4a_r2(1015088128, 0, 0), _Th10),
    _Th12 = al_cons(xa_r4a_r2(1015088128, 1, 6), _Th11),
    _Th13 = al_cons(xa_r4a_r2(1015088128, 2, 7), _Th12),
    _Th14 = al_cons(xa_r4a_r2(1015088128, 3, 8), _Th13),
    _Th15 = al_cons(['sub-i', 4, 4, 16], _Th14),
    _Th16 = al_cons([cbnz, 4, ".Lr4d_4"], _Th15),
    _Th17 = al_cons([b, ".Lr4d_ok"], _Th16),
    _Th18 = al_cons([lbl, ".Lr4d_2"], _Th17),
    _Th19 = al_cons(xa_r4a_r2(1289715712, 0, 2), _Th18),
    _Th20 = al_cons(xa_r4a_r2(1015088128, 0, 0), _Th19),
    _Th21 = al_cons(xa_r4a_r2(1015088128, 1, 6), _Th20),
    _Th22 = al_cons(['sub-i', 4, 4, 16], _Th21),
    _Th23 = al_cons([cbnz, 4, ".Lr4d_2"], _Th22),
    _Th24 = al_cons([b, ".Lr4d_ok"], _Th23),
    _Th25 = al_cons([lbl, ".Lr4d_3"], _Th24),
    _Th26 = al_cons(xa_r4a_r2(1289699328, 0, 2), _Th25),
    _Th27 = al_cons(xa_r4a_r2(1015088128, 0, 0), _Th26),
    _Th28 = al_cons(xa_r4a_r2(1015088128, 1, 6), _Th27),
    _Th29 = al_cons(xa_r4a_r2(1015088128, 2, 7), _Th28),
    _Th30 = al_cons(['sub-i', 4, 4, 16], _Th29),
    _Th31 = al_cons([cbnz, 4, ".Lr4d_3"], _Th30),
    _Th32 = al_cons([lbl, ".Lr4d_ok"], _Th31),
    _Th33 = al_cons([movz, 0, 0, 0], _Th32),
    _Th34 = al_cons(['str-x', 31, 28, 224], _Th33),
    al_cons([ret], _Th34)
end).

%% Emit `rt_r4_interleave_hw(x0=dst, x1=src, x2=sstr, x3=ch, x4=cnt16, x5=mode) -> x0=0`.
%% Native ARMv8 NEON `st2`/`st3`/`st4` 16 pixels/iter.
% local
xa_r4a_interleave_ir(Lbl) ->
    lists:reverse(begin
    _Th1 = [[lbl, Lbl]],
    _Th2 = al_cons(['add-r', 6, 1, 2], _Th1),
    _Th3 = al_cons(['add-r', 7, 6, 2], _Th2),
    _Th4 = al_cons(['add-r', 8, 7, 2], _Th3),
    _Th5 = al_cons(['cmp-i', 3, 2], _Th4),
    _Th6 = al_cons([bcond, "eq", ".Lr4i_2"], _Th5),
    _Th7 = al_cons(['cmp-i', 3, 3], _Th6),
    _Th8 = al_cons([bcond, "eq", ".Lr4i_3"], _Th7),
    _Th9 = al_cons([lbl, ".Lr4i_4"], _Th8),
    _Th10 = al_cons(xa_r4a_r2(1019282432, 0, 1), _Th9),
    _Th11 = al_cons(xa_r4a_r2(1019282432, 1, 6), _Th10),
    _Th12 = al_cons(xa_r4a_r2(1019282432, 2, 7), _Th11),
    _Th13 = al_cons(xa_r4a_r2(1019282432, 3, 8), _Th12),
    _Th14 = al_cons(xa_r4a_r2(1285488640, 0, 0), _Th13),
    _Th15 = al_cons(['sub-i', 4, 4, 16], _Th14),
    _Th16 = al_cons([cbnz, 4, ".Lr4i_4"], _Th15),
    _Th17 = al_cons([b, ".Lr4i_ok"], _Th16),
    _Th18 = al_cons([lbl, ".Lr4i_2"], _Th17),
    _Th19 = al_cons(xa_r4a_r2(1019282432, 0, 1), _Th18),
    _Th20 = al_cons(xa_r4a_r2(1019282432, 1, 6), _Th19),
    _Th21 = al_cons(xa_r4a_r2(1285521408, 0, 0), _Th20),
    _Th22 = al_cons(['sub-i', 4, 4, 16], _Th21),
    _Th23 = al_cons([cbnz, 4, ".Lr4i_2"], _Th22),
    _Th24 = al_cons([b, ".Lr4i_ok"], _Th23),
    _Th25 = al_cons([lbl, ".Lr4i_3"], _Th24),
    _Th26 = al_cons(xa_r4a_r2(1019282432, 0, 1), _Th25),
    _Th27 = al_cons(xa_r4a_r2(1019282432, 1, 6), _Th26),
    _Th28 = al_cons(xa_r4a_r2(1019282432, 2, 7), _Th27),
    _Th29 = al_cons(xa_r4a_r2(1285505024, 0, 0), _Th28),
    _Th30 = al_cons(['sub-i', 4, 4, 16], _Th29),
    _Th31 = al_cons([cbnz, 4, ".Lr4i_3"], _Th30),
    _Th32 = al_cons([lbl, ".Lr4i_ok"], _Th31),
    _Th33 = al_cons([movz, 0, 0, 0], _Th32),
    _Th34 = al_cons(['str-x', 31, 28, 224], _Th33),
    al_cons([ret], _Th34)
end).

%% Emit NEON lane-loader for `rt_r4_macc_u8_hw`: loads 16 u8s from `[x9]` with stride `x10` into `v16`.
% local
xa_r4a_macc_load(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons(['cmp-i', 10, 1], _Th1),
    _Th3 = al_cons([bcond, "eq", ".Lr4m_s1"], _Th2),
    _Th4 = al_cons(['add-i', 11, 10, 4], _Th3),
    _Th5 = al_cons([cbz, 11, ".Lr4m_sm4"], _Th4),
    _Th6 = al_cons(['add-i', 11, 10, 2], _Th5),
    _Th7 = al_cons([cbz, 11, ".Lr4m_sm2"], _Th6),
    _Th8 = al_cons(['cmp-i', 10, 0], _Th7),
    _Th9 = al_cons([bcond, "eq", ".Lr4m_s0"], _Th8),
    _Th10 = al_cons(['cmp-i', 10, 2], _Th9),
    _Th11 = al_cons([bcond, "eq", ".Lr4m_s2"], _Th10),
    _Th12 = al_cons(['cmp-i', 10, 3], _Th11),
    _Th13 = al_cons([bcond, "eq", ".Lr4m_s3"], _Th12),
    _Th14 = al_cons(xa_r4a_r2(1289682944, 16, 9), _Th13),
    _Th15 = al_cons([b, ".Lr4m_ld"], _Th14),
    _Th16 = al_cons([lbl, ".Lr4m_s1"], _Th15),
    _Th17 = al_cons(xa_r4a_r2(1019282432, 16, 9), _Th16),
    _Th18 = al_cons([b, ".Lr4m_ld"], _Th17),
    _Th19 = al_cons([lbl, ".Lr4m_sm4"], _Th18),
    _Th20 = al_cons(xa_r4a_r2(1019282432, 16, 9), _Th19),
    _Th21 = al_cons(xa_r4a_r3(1308622848, 16, 16, 7), _Th20),
    _Th22 = al_cons([b, ".Lr4m_ld"], _Th21),
    _Th23 = al_cons([lbl, ".Lr4m_sm2"], _Th22),
    _Th24 = al_cons(xa_r4a_r2(4232086528, 16, 9), _Th23),
    _Th25 = al_cons(xa_r4a_r3(1308637184, 16, 16, 16), _Th24),
    _Th26 = al_cons([b, ".Lr4m_ld"], _Th25),
    _Th27 = al_cons([lbl, ".Lr4m_s0"], _Th26),
    _Th28 = al_cons(['ldr-b', 11, 9, 0], _Th27),
    _Th29 = al_cons(xa_r4a_r2(1308691456, 16, 11), _Th28),
    _Th30 = al_cons([b, ".Lr4m_ld"], _Th29),
    _Th31 = al_cons([lbl, ".Lr4m_s2"], _Th30),
    _Th32 = al_cons(xa_r4a_r2(1289715712, 16, 9), _Th31),
    _Th33 = al_cons([b, ".Lr4m_ld"], _Th32),
    _Th34 = al_cons([lbl, ".Lr4m_s3"], _Th33),
    _Th35 = al_cons(xa_r4a_r2(1289699328, 16, 9), _Th34),
    al_cons([lbl, ".Lr4m_ld"], _Th35).

%% Emit `rt_r4_macc_u8_hw(x0=dst, x1=ptrs, x2=spec, x3=cnt16, x4=mode) -> x0=0`.
%% Unified 32-bit NEON `mla.4s` handling all |c_k| <= 65535 and all st_k in {0,1,2,3,4,-2,-4} at 16 B/iter.
% local
xa_r4a_macc_u8_ir(Lbl) ->
    A0 = xa_be_a64_emit_imm64_onto(
        6,
        1012760212052510728,
        xa_be_a64_emit_imm64_onto(5, 434038829347897344, [['sub-i', 31, 31, 48] | [[lbl, Lbl]]])
    ),
    A1 = begin
        _Th1 = A0,
        _Th2 = al_cons(['add-i', 17, 31, 0], _Th1),
        _Th3 = al_cons(['str-x', 5, 31, 32], _Th2),
        _Th4 = al_cons(['str-x', 6, 31, 40], _Th3),
        _Th5 = al_cons(['ldr-q', 7, 31, 32], _Th4),
        _Th6 = al_cons(['ldr-x', 5, 1, 0], _Th5),
        _Th7 = al_cons(['str-x', 5, 31, 0], _Th6),
        _Th8 = al_cons(['ldr-x', 5, 1, 8], _Th7),
        _Th9 = al_cons(['str-x', 5, 31, 8], _Th8),
        _Th10 = al_cons(['ldr-x', 5, 1, 16], _Th9),
        _Th11 = al_cons(['str-x', 5, 31, 16], _Th10),
        _Th12 = al_cons(['ldr-x', 5, 1, 24], _Th11),
        _Th13 = al_cons(['str-x', 5, 31, 24], _Th12),
        _Th14 = al_cons(['ldr-x', 5, 2, 80], _Th13),
        _Th15 = al_cons(xa_r4a_r2(1308888064, 5, 5), _Th14),
        _Th16 = al_cons(['ldr-x', 6, 2, 88], _Th15),
        _Th17 = al_cons(['sub-r', 6, 31, 6], _Th16),
        _Th18 = al_cons(xa_r4a_r2(1308888064, 6, 6), _Th17),
        _Th19 = al_cons(['ldr-x', 12, 2, 0], _Th18),
        _Th20 = al_cons([lbl, ".Lr4m_out"], _Th19),
        _Th21 = al_cons(['v-mov', 0, 5], _Th20),
        _Th22 = al_cons(['v-mov', 1, 5], _Th21),
        _Th23 = al_cons(['v-mov', 2, 5], _Th22),
        _Th24 = al_cons(['v-mov', 3, 5], _Th23),
        _Th25 = al_cons([movz, 8, 0, 0], _Th24),
        _Th26 = al_cons([lbl, ".Lr4m_in"], _Th25),
        _Th27 = al_cons([ubfm, 13, 8, 61, 60], _Th26),
        _Th28 = al_cons(['add-r', 14, 17, 13], _Th27),
        _Th29 = al_cons(['ldr-x', 9, 14, 0], _Th28),
        _Th30 = al_cons(['add-r', 15, 2, 13], _Th29),
        al_cons(['ldr-x', 10, 15, 48], _Th30)
    end,
    A2 = xa_r4a_macc_load(A1),
    lists:reverse(begin
    _Th1_1 = A2,
    _Th2_1 = al_cons(['str-x', 9, 14, 0], _Th1_1),
    _Th3_1 = al_cons(['ldr-x', 11, 15, 16], _Th2_1),
    _Th4_1 = al_cons(xa_r4a_r2(1308888064, 4, 11), _Th3_1),
    _Th5_1 = al_cons(xa_r4a_r2(789095424, 21, 16), _Th4_1),
    _Th6_1 = al_cons(xa_r4a_r2(1862837248, 22, 16), _Th5_1),
    _Th7_1 = al_cons(xa_r4a_r2(789619712, 17, 21), _Th6_1),
    _Th8_1 = al_cons(['v-mla', s4, 0, 17, 4], _Th7_1),
    _Th9_1 = al_cons(xa_r4a_r2(1863361536, 18, 21), _Th8_1),
    _Th10_1 = al_cons(['v-mla', s4, 1, 18, 4], _Th9_1),
    _Th11_1 = al_cons(xa_r4a_r2(789619712, 19, 22), _Th10_1),
    _Th12_1 = al_cons(['v-mla', s4, 2, 19, 4], _Th11_1),
    _Th13_1 = al_cons(xa_r4a_r2(1863361536, 20, 22), _Th12_1),
    _Th14_1 = al_cons(['v-mla', s4, 3, 20, 4], _Th13_1),
    _Th15_1 = al_cons(['add-i', 8, 8, 1], _Th14_1),
    _Th16_1 = al_cons(['cmp-r', 8, 12], _Th15_1),
    _Th17_1 = al_cons([bcond, "lo", ".Lr4m_in"], _Th16_1),
    _Th18_1 = al_cons(xa_r4a_r3(1319126016, 0, 0, 6), _Th17_1),
    _Th19_1 = al_cons(xa_r4a_r3(1319126016, 1, 1, 6), _Th18_1),
    _Th20_1 = al_cons(xa_r4a_r3(1319126016, 2, 2, 6), _Th19_1),
    _Th21_1 = al_cons(xa_r4a_r3(1319126016, 3, 3, 6), _Th20_1),
    _Th22_1 = al_cons(xa_r4a_r2(241256448, 0, 0), _Th21_1),
    _Th23_1 = al_cons(xa_r4a_r2(1314998272, 0, 1), _Th22_1),
    _Th24_1 = al_cons(xa_r4a_r2(241256448, 2, 2), _Th23_1),
    _Th25_1 = al_cons(xa_r4a_r2(1314998272, 2, 3), _Th24_1),
    _Th26_1 = al_cons(xa_r4a_r2(773924864, 0, 0), _Th25_1),
    _Th27_1 = al_cons(xa_r4a_r2(1847666688, 0, 2), _Th26_1),
    _Th28_1 = al_cons(xa_r4a_r2(1015088128, 0, 0), _Th27_1),
    _Th29_1 = al_cons(['sub-i', 3, 3, 16], _Th28_1),
    _Th30_1 = al_cons([cbnz, 3, ".Lr4m_out"], _Th29_1),
    _Th31 = al_cons(['add-i', 31, 31, 48], _Th30_1),
    _Th32 = al_cons([movz, 0, 0, 0], _Th31),
    _Th33 = al_cons(['str-x', 31, 28, 224], _Th32),
    al_cons([ret], _Th33)
end).

%% Emit `rt_r4_resample_h_hw(x0=dst16, x1=src, x2=tidx, x3=tw, x4=toff, x5=params) -> x0=0`.
%% NEON ch==4 horizontal resampler with exact 64-bit `smlal`/`smlal2` accumulators + deterministic clamp_i32.
% local
xa_r4a_resample_h_ir(Lbl) ->
    lists:reverse(begin
    _Th1 = [[lbl, Lbl]],
    _Th2 = al_cons(['sub-i', 31, 31, 32], _Th1),
    _Th3 = al_cons(['add-i', 17, 31, 0], _Th2),
    _Th4 = al_cons(['ldr-x', 6, 5, 0], _Th3),
    _Th5 = al_cons(['ldr-x', 7, 5, 16], _Th4),
    _Th6 = al_cons(['ldr-x', 8, 5, 24], _Th5),
    _Th7 = al_cons(['ldr-x', 9, 5, 32], _Th6),
    _Th8 = al_cons([movz, 10, 0, 0], _Th7),
    _Th9 = al_cons([lbl, ".Lr4rh_d"], _Th8),
    _Th10 = al_cons(['cmp-r', 10, 6], _Th9),
    _Th11 = al_cons([bcond, "hs", ".Lr4rh_ok"], _Th10),
    _Th12 = al_cons([ubfm, 11, 10, 61, 60], _Th11),
    _Th13 = al_cons(['add-r', 11, 4, 11], _Th12),
    _Th14 = al_cons(['ldr-x', 12, 11, 0], _Th13),
    _Th15 = al_cons(['ldr-x', 13, 11, 8], _Th14),
    _Th16 = al_cons(['v-movi0', 0], _Th15),
    _Th17 = al_cons(['v-movi0', 1], _Th16),
    _Th18 = al_cons([lbl, ".Lr4rh_t"], _Th17),
    _Th19 = al_cons(['cmp-r', 12, 13], _Th18),
    _Th20 = al_cons([bcond, "hs", ".Lr4rh_fin"], _Th19),
    _Th21 = al_cons([ubfm, 14, 12, 61, 60], _Th20),
    _Th22 = al_cons(['add-r', 15, 2, 14], _Th21),
    _Th23 = al_cons(['ldr-x', 15, 15, 0], _Th22),
    _Th24 = al_cons([ubfm, 15, 15, 62, 61], _Th23),
    _Th25 = al_cons(['add-r', 15, 1, 15], _Th24),
    _Th26 = al_cons(xa_r4a_r2(3175088128, 2, 15), _Th25),
    _Th27 = al_cons(xa_r4a_r2(789095424, 2, 2), _Th26),
    _Th28 = al_cons(xa_r4a_r2(789619712, 2, 2), _Th27),
    _Th29 = al_cons(['add-r', 15, 3, 14], _Th28),
    _Th30 = al_cons(['ldr-x', 15, 15, 0], _Th29),
    _Th31 = al_cons(xa_r4a_r2(1308888064, 3, 15), _Th30),
    _Th32 = al_cons(xa_r4a_r3(245399552, 0, 2, 3), _Th31),
    _Th33 = al_cons(xa_r4a_r3(1319141376, 1, 2, 3), _Th32),
    _Th34 = al_cons(['add-i', 12, 12, 1], _Th33),
    _Th35 = al_cons([b, ".Lr4rh_t"], _Th34),
    _Th36 = al_cons([lbl, ".Lr4rh_fin"], _Th35),
    _Th37 = al_cons(['str-q', 0, 31, 0], _Th36),
    _Th38 = al_cons(['str-q', 1, 31, 16], _Th37),
    _Th39 = al_cons([movz, 12, 0, 0], _Th38),
    _Th40 = al_cons([lbl, ".Lr4rh_c"], _Th39),
    _Th41 = al_cons([ubfm, 14, 12, 61, 60], _Th40),
    _Th42 = al_cons(['add-r', 14, 17, 14], _Th41),
    _Th43 = al_cons(['ldr-x', 15, 14, 0], _Th42),
    _Th44 = al_cons([cbnz, 7, ".Lr4rh_div"], _Th43),
    _Th45 = al_cons(['add-r', 15, 15, 8], _Th44),
    _Th46 = al_cons([asrv, 15, 15, 9], _Th45),
    _Th47 = al_cons([b, ".Lr4rh_cl"], _Th46),
    _Th48 = al_cons([lbl, ".Lr4rh_div"], _Th47),
    _Th49 = al_cons([ubfm, 15, 15, 56, 55], _Th48),
    _Th50 = al_cons(['add-r', 15, 15, 8], _Th49),
    _Th51 = al_cons([udiv, 15, 15, 9], _Th50),
    _Th52 = al_cons([lbl, ".Lr4rh_cl"], _Th51),
    _Th53 = al_cons([movn, 16, 0, 0], _Th52),
    _Th54 = al_cons([ubfm, 16, 16, 33, 32], _Th53),
    _Th55 = al_cons(['cmp-r', 15, 16], _Th54),
    _Th56 = al_cons([bcond, "ge", ".Lr4rh_hi"], _Th55),
    _Th57 = al_cons(['mov-rr', 15, 16], _Th56),
    _Th58 = al_cons([lbl, ".Lr4rh_hi"], _Th57),
    _Th59 = al_cons([movz, 16, 32767, 1], _Th58),
    _Th60 = al_cons([movk, 16, 65535, 0], _Th59),
    _Th61 = al_cons(['cmp-r', 15, 16], _Th60),
    _Th62 = al_cons([bcond, "le", ".Lr4rh_st"], _Th61),
    _Th63 = al_cons(['mov-rr', 15, 16], _Th62),
    _Th64 = al_cons([lbl, ".Lr4rh_st"], _Th63),
    _Th65 = al_cons([ubfm, 14, 10, 62, 61], _Th64),
    _Th66 = al_cons(['add-r', 14, 14, 12], _Th65),
    _Th67 = al_cons([ubfm, 14, 14, 62, 61], _Th66),
    _Th68 = al_cons(['add-r', 14, 0, 14], _Th67),
    _Th69 = al_cons(['str-w', 15, 14, 0], _Th68),
    _Th70 = al_cons(['add-i', 12, 12, 1], _Th69),
    _Th71 = al_cons(['cmp-i', 12, 4], _Th70),
    _Th72 = al_cons([bcond, "lo", ".Lr4rh_c"], _Th71),
    _Th73 = al_cons(['add-i', 10, 10, 1], _Th72),
    _Th74 = al_cons([b, ".Lr4rh_d"], _Th73),
    _Th75 = al_cons([lbl, ".Lr4rh_ok"], _Th74),
    _Th76 = al_cons(['add-i', 31, 31, 32], _Th75),
    _Th77 = al_cons([movz, 0, 0, 0], _Th76),
    _Th78 = al_cons(['str-x', 31, 28, 224], _Th77),
    al_cons([ret], _Th78)
end).

%% Emit `rt_r4_resample_v16_hw(x0=dst, x1=hbuf, x2=hstr, x3=tidx, x4=tw, x5=desc) -> x0=0`.
%% NEON vertical resampler with exact 64-bit `smlal`/`smlal2` accumulators for all i32 hbuf values.
% local
xa_r4a_resample_v16_ir(Lbl) ->
    lists:reverse(begin
    _Th1 = [[lbl, Lbl]],
    _Th2 = al_cons(['sub-i', 31, 31, 32], _Th1),
    _Th3 = al_cons(['add-i', 17, 31, 0], _Th2),
    _Th4 = al_cons(['ldr-x', 6, 5, 8], _Th3),
    _Th5 = al_cons(['ldr-x', 7, 5, 32], _Th4),
    _Th6 = al_cons(['ldr-x', 8, 5, 40], _Th5),
    _Th7 = al_cons(['ldr-x', 9, 5, 48], _Th6),
    _Th8 = al_cons(['ldr-x', 10, 5, 56], _Th7),
    _Th9 = al_cons([movz, 11, 0, 0], _Th8),
    _Th10 = al_cons([lbl, ".Lr4rv_k"], _Th9),
    _Th11 = al_cons(['cmp-r', 11, 6], _Th10),
    _Th12 = al_cons([bcond, "hs", ".Lr4rv_ok"], _Th11),
    _Th13 = al_cons(['ldr-x', 12, 5, 16], _Th12),
    _Th14 = al_cons(['ldr-x', 13, 5, 24], _Th13),
    _Th15 = al_cons(['v-movi0', 0], _Th14),
    _Th16 = al_cons(['v-movi0', 1], _Th15),
    _Th17 = al_cons([lbl, ".Lr4rv_t"], _Th16),
    _Th18 = al_cons(['cmp-r', 12, 13], _Th17),
    _Th19 = al_cons([bcond, "hs", ".Lr4rv_fin"], _Th18),
    _Th20 = al_cons([ubfm, 14, 12, 61, 60], _Th19),
    _Th21 = al_cons(['add-r', 15, 3, 14], _Th20),
    _Th22 = al_cons(['ldr-x', 15, 15, 0], _Th21),
    _Th23 = al_cons(['sub-r', 15, 15, 7], _Th22),
    _Th24 = al_cons([mul, 15, 15, 2], _Th23),
    _Th25 = al_cons(['add-r', 15, 15, 11], _Th24),
    _Th26 = al_cons([ubfm, 15, 15, 62, 61], _Th25),
    _Th27 = al_cons(['add-r', 15, 1, 15], _Th26),
    _Th28 = al_cons(['ldr-q', 2, 15, 0], _Th27),
    _Th29 = al_cons(['add-r', 15, 4, 14], _Th28),
    _Th30 = al_cons(['ldr-x', 15, 15, 0], _Th29),
    _Th31 = al_cons(xa_r4a_r2(1308888064, 3, 15), _Th30),
    _Th32 = al_cons(xa_r4a_r3(245399552, 0, 2, 3), _Th31),
    _Th33 = al_cons(xa_r4a_r3(1319141376, 1, 2, 3), _Th32),
    _Th34 = al_cons(['add-i', 12, 12, 1], _Th33),
    _Th35 = al_cons([b, ".Lr4rv_t"], _Th34),
    _Th36 = al_cons([lbl, ".Lr4rv_fin"], _Th35),
    _Th37 = al_cons(['str-q', 0, 31, 0], _Th36),
    _Th38 = al_cons(['str-q', 1, 31, 16], _Th37),
    _Th39 = al_cons([movz, 12, 0, 0], _Th38),
    _Th40 = al_cons([lbl, ".Lr4rv_c"], _Th39),
    _Th41 = al_cons([ubfm, 14, 12, 61, 60], _Th40),
    _Th42 = al_cons(['add-r', 14, 17, 14], _Th41),
    _Th43 = al_cons(['ldr-x', 15, 14, 0], _Th42),
    _Th44 = al_cons(['add-r', 15, 15, 9], _Th43),
    _Th45 = al_cons([cbnz, 8, ".Lr4rv_div"], _Th44),
    _Th46 = al_cons([asrv, 15, 15, 10], _Th45),
    _Th47 = al_cons([b, ".Lr4rv_cl"], _Th46),
    _Th48 = al_cons([lbl, ".Lr4rv_div"], _Th47),
    _Th49 = al_cons(['cmp-i', 15, 0], _Th48),
    _Th50 = al_cons([bcond, "gt", ".Lr4rv_dp"], _Th49),
    _Th51 = al_cons([movz, 15, 0, 0], _Th50),
    _Th52 = al_cons([b, ".Lr4rv_cl"], _Th51),
    _Th53 = al_cons([lbl, ".Lr4rv_dp"], _Th52),
    _Th54 = al_cons([udiv, 15, 15, 10], _Th53),
    _Th55 = al_cons([lbl, ".Lr4rv_cl"], _Th54),
    _Th56 = al_cons(['cmp-i', 15, 0], _Th55),
    _Th57 = al_cons([bcond, "ge", ".Lr4rv_hi"], _Th56),
    _Th58 = al_cons([movz, 15, 0, 0], _Th57),
    _Th59 = al_cons([lbl, ".Lr4rv_hi"], _Th58),
    _Th60 = al_cons(['cmp-i', 15, 255], _Th59),
    _Th61 = al_cons([bcond, "le", ".Lr4rv_st"], _Th60),
    _Th62 = al_cons([movz, 15, 255, 0], _Th61),
    _Th63 = al_cons([lbl, ".Lr4rv_st"], _Th62),
    _Th64 = al_cons(['add-r', 14, 11, 12], _Th63),
    _Th65 = al_cons(['add-r', 14, 0, 14], _Th64),
    _Th66 = al_cons(['str-b', 15, 14, 0], _Th65),
    _Th67 = al_cons(['add-i', 12, 12, 1], _Th66),
    _Th68 = al_cons(['cmp-i', 12, 4], _Th67),
    _Th69 = al_cons([bcond, "lo", ".Lr4rv_c"], _Th68),
    _Th70 = al_cons(['add-i', 11, 11, 4], _Th69),
    _Th71 = al_cons([b, ".Lr4rv_k"], _Th70),
    _Th72 = al_cons([lbl, ".Lr4rv_ok"], _Th71),
    _Th73 = al_cons(['add-i', 31, 31, 32], _Th72),
    _Th74 = al_cons([movz, 0, 0, 0], _Th73),
    _Th75 = al_cons(['str-x', 31, 28, 224], _Th74),
    al_cons([ret], _Th75)
end).

%% Dispatch R4 hand-assembled AArch64 NEON `a64-media-hw` routines by name (returns nil if not an R4 leaf).
xa_a64_r4_media_leaf_ir(Fname, Lbl) ->
    case (Fname =:= "rt_r4_byte_op_hw") of
        true -> xa_r4a_byte_op_ir(Lbl);
        false -> case (Fname =:= "rt_r4_swizzle4_hw") of
            true -> xa_r4a_swizzle4_ir(Lbl);
            false -> case (Fname =:= "rt_r4_deinterleave_hw") of
                true -> xa_r4a_deinterleave_ir(Lbl);
                false -> case (Fname =:= "rt_r4_interleave_hw") of
                    true -> xa_r4a_interleave_ir(Lbl);
                    false -> case (Fname =:= "rt_r4_macc_u8_hw") of
                        true -> xa_r4a_macc_u8_ir(Lbl);
                        false -> case (Fname =:= "rt_r4_resample_h_hw") of
                            true -> xa_r4a_resample_h_ir(Lbl);
                            false -> case (Fname =:= "rt_r4_resample_v16_hw") of
                                true -> xa_r4a_resample_v16_ir(Lbl);
                                false -> xa_a64_r5_media_leaf_ir(Fname, Lbl)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Swap an ARMv8 relational condition code for operand-reversed `cmp b, a` (`nil` for non-relational `mi`/`pl`/`vs`/`vc`).
xa_be_a64_swap_rel_cc(Cc) ->
    case ((Cc =:= "eq") orelse (Cc =:= "e")) of
        true -> "eq";
        false -> case (Cc =:= "ne") of
            true -> "ne";
            false -> case ((Cc =:= "lt") orelse (Cc =:= "l")) of
                true -> "gt";
                false -> case ((Cc =:= "gt") orelse (Cc =:= "g")) of
                    true -> "lt";
                    false -> case (Cc =:= "le") of
                        true -> "ge";
                        false -> case (Cc =:= "ge") of
                            true -> "le";
                            false -> case ((Cc =:= "lo") orelse (Cc =:= "cc") orelse (Cc =:= "b")) of
                                true -> "hi";
                                false -> case ((Cc =:= "hi") orelse (Cc =:= "a")) of
                                    true -> "lo";
                                    false -> case ((Cc =:= "ls") orelse (Cc =:= "be")) of
                                        true -> "hs";
                                        false -> case ((Cc =:= "hs") orelse (Cc =:= "cs") orelse (Cc =:= "ae")) of
                                            true -> "ls";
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

%% Fold `(ubfm/sbfm d rn ...) + (cmp-r d other) + <single rel-CC consumer>` -> `(cmp-r-{lsl|lsr|asr} other rn k) + <swapped consumer>`.
xa_be_a64_pp_fold_shift_cmp_l(Ins, I1, Tail, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP) ->
    case ((Tail =:= nil orelse Tail =:= []) orelse
        (FlagM =:= nil orelse FlagM =:= []) orelse
        (not (al_car(I1) =:= 'cmp-r'))) of
        true -> nil;
        false ->
            D = al_nth(1, Ins),
            Rn = al_nth(2, Ins),
            Sk = xa_be_a64_peep_shift_kind(Ins),
            case ((Sk =:= nil orelse Sk =:= []) orelse
                (not (D < 31)) orelse
                (not (Rn < 31)) orelse
                (not (al_nth(1, I1) =:= D)) orelse
                (al_nth(2, I1) =:= D) orelse
                (not (al_nth(2, I1) < 31))) of
                true -> nil;
                false ->
                    Other = al_nth(2, I1),
                    I2 = al_car(Tail),
                    Tail2 = al_cdr(Tail),
                    Op2 = al_car(I2),
                    Cop = case al_car(Sk) of
                        lsl -> 'cmp-r-lsl';
                        lsr -> 'cmp-r-lsr';
                        _ -> 'cmp-r-asr'
                    end,
                    Ncmp = [Cop, Other, Rn, al_cdr(Sk)],
                    case (Op2 =:= bcond) of
                        true -> Scc = xa_be_a64_swap_rel_cc(al_nth(1, I2)),
                        Tgt = al_nth(2, I2),
                        case ((not (Scc =:= nil orelse Scc =:= [])) andalso
                            al_truthy(xa_be_a64_peep_flags_dead_both_p(Tail2, Tgt, FlagM)) andalso
                            al_truthy(xa_be_a64_pp_dead_at_lbl_p(D, Tgt, LblM, LinM)) andalso
                            al_truthy(xa_be_a64_pp_dead_after_p(D, Tail2, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32))) of
                            true -> al_cons([Ncmp, [bcond, Scc, Tgt]], Tail2);
                            false -> nil
                        end;
                        false -> case (Op2 =:= cset) of
                            true -> Scc_1 = xa_be_a64_swap_rel_cc(al_nth(2, I2)),
                            case ((not (Scc_1 =:= nil orelse Scc_1 =:= [])) andalso
                                al_truthy(xa_be_a64_peep_flags_dead_next_p(Tail2, FlagM, 16)) andalso
                                ((al_nth(1, I2) =:= D) orelse
                                    al_truthy(xa_be_a64_pp_dead_after_p(D, Tail2, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32)))) of
                                true -> al_cons([Ncmp, [cset, al_nth(1, I2), Scc_1]], Tail2);
                                false -> nil
                            end;
                            false -> case ((Op2 =:= csel) orelse
                                (Op2 =:= csinc) orelse
                                (Op2 =:= csinv) orelse
                                (Op2 =:= csneg) orelse
                                (Op2 =:= 'fcsel-d')) of
                                true -> Scc_2 = xa_be_a64_swap_rel_cc(al_nth(4, I2)),
                                IsFp = (Op2 =:= 'fcsel-d'),
                                ReadsD = ((not al_truthy(IsFp)) andalso ((al_nth(2, I2) =:= D) orelse (al_nth(3, I2) =:= D))),
                                case ((not (Scc_2 =:= nil orelse Scc_2 =:= [])) andalso
                                    (not al_truthy(ReadsD)) andalso
                                    al_truthy(xa_be_a64_peep_flags_dead_next_p(Tail2, FlagM, 16)) andalso
                                    (((not al_truthy(IsFp)) andalso (al_nth(1, I2) =:= D)) orelse
                                        al_truthy(xa_be_a64_pp_dead_after_p(D, Tail2, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32)))) of
                                    true -> al_cons([Ncmp, [Op2, al_nth(1, I2), al_nth(2, I2), al_nth(3, I2), Scc_2]], Tail2);
                                    false -> nil
                                end;
                                false -> nil
                            end
                        end
                    end
            end
    end.

%% True when `mid` is a pure non-flag, non-store, non-branch op safe to hoist across `(shift/mul d r1 [r2])`.
% local
xa_be_a64_pp_g1_sink_mid_p(Mid, D, R1, R2) ->
    Op = al_car(Mid),
    case al_truthy(case Op of
        AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'add-r'; AlCase_1 =:= 'sub-r'; AlCase_1 =:= 'and-r'; AlCase_1 =:= 'bic-r'; AlCase_1 =:= 'orr-r'; AlCase_1 =:= 'eor-r'; AlCase_1 =:= 'orn-r'; AlCase_1 =:= 'and-bm'; AlCase_1 =:= 'and-bm0'; AlCase_1 =:= 'orr-bm'; AlCase_1 =:= 'orr-bm0'; AlCase_1 =:= 'eor-bm'; AlCase_1 =:= 'eor-bm0'; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm; AlCase_1 =:= 'neg-r'; AlCase_1 =:= 'mvn-r'; AlCase_1 =:= mul; AlCase_1 =:= lslv; AlCase_1 =:= lsrv; AlCase_1 =:= asrv; AlCase_1 =:= 'ror-i32'; AlCase_1 =:= 'ror-i64'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldrsw-x'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'ldrsh-x'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldrsb-x'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'ldr-s'; AlCase_1 =:= 'ldur-s'; AlCase_1 =:= 'ldr-q'; AlCase_1 =:= 'ldur-q'; AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'ldr-rh'; AlCase_1 =:= 'ldrsh-rx'; AlCase_1 =:= 'ldr-rb'; AlCase_1 =:= 'ldrsb-rx' -> true;
        _ -> nil
    end) of
        true ->
            begin
                Ud = xa_be_a64_peep_live_ud(Mid, 0, 0, nil),
                case (Ud =:= 536870911) of
                    true -> nil;
                    false ->
                        U = (Ud band 536870911),
                        Df = (Ud bsr 29),
                        (((U band al_wrap((1 bsl (D band 63)))) =:= 0) andalso
                            ((Df band al_wrap((1 bsl (D band 63)))) =:= 0) andalso
                            ((Df band al_wrap((1 bsl (R1 band 63)))) =:= 0) andalso
                            ((R2 < 0) orelse ((Df band al_wrap((1 bsl (R2 band 63)))) =:= 0)))
                end
            end;
        false -> nil
    end.

%% Fold `(mul d ma mb)` + `(add-r/sub-r ...)` into 1-insn `(madd/msub ...)` when `d` is overwritten or dead.
xa_be_a64_pp_fold_mul_one(Ins, I1, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP) ->
    case (not ((al_car(Ins) =:= mul) andalso
        ((al_car(I1) =:= 'add-r') orelse (al_car(I1) =:= 'sub-r')) andalso
        (al_nth(1, Ins) < 31) andalso
        (al_nth(2, Ins) < 31) andalso
        (al_nth(3, Ins) < 31) andalso
        (al_nth(1, I1) < 31) andalso
        (al_nth(2, I1) < 31) andalso
        (al_nth(3, I1) < 31) andalso
        ((al_nth(1, I1) =:= al_nth(1, Ins)) orelse
            al_truthy(xa_be_a64_pp_dead_after_p(
                al_nth(1, Ins),
                Tail,
                LblM,
                LinM,
                CallUseM,
                SingleRetP,
                SingleRetP,
                RawMvP,
                32
            ))))) of
        true -> nil;
        false ->
            D = al_nth(1, Ins),
            Ma = al_nth(2, Ins),
            Mb = al_nth(3, Ins),
            Dst = al_nth(1, I1),
            X = al_nth(2, I1),
            Y = al_nth(3, I1),
            case ((al_car(I1) =:= 'add-r') andalso (X =:= D) andalso (not (Y =:= D))) of
                true -> al_cons([madd, Dst, Ma, Mb, Y], Tail);
                false -> case ((al_car(I1) =:= 'add-r') andalso (Y =:= D) andalso (not (X =:= D))) of
                    true -> al_cons([madd, Dst, Ma, Mb, X], Tail);
                    false -> case ((al_car(I1) =:= 'sub-r') andalso (Y =:= D) andalso (not (X =:= D))) of
                        true -> al_cons([msub, Dst, Ma, Mb, X], Tail);
                        false -> nil
                    end
                end
            end
    end.

%% Fold `(mov-rr r s)` into register-offset load OR store `(ldr/str-r* rt rn rm sb)` when `r` is overwritten or dead.
xa_be_a64_pp_fold_mov_memrx(R, S, I1, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP) ->
    Op1 = al_car(I1),
    case al_truthy(case Op1 of
        AlCase_1 when AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'ldr-rh'; AlCase_1 =:= 'ldrsh-rx'; AlCase_1 =:= 'ldr-rb'; AlCase_1 =:= 'ldrsb-rx' -> true;
        _ -> nil
    end) of
        true -> Rt = al_nth(1, I1),
        Rn = al_nth(2, I1),
        Rm = al_nth(3, I1),
        Sb = al_nth(4, I1),
        case (((Rn =:= R) orelse (Rm =:= R)) andalso
            ((Rt =:= R) orelse
                al_truthy(xa_be_a64_pp_dead_after_p(R, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32)))) of
            true ->
                al_cons([
    Op1,
    Rt,
    case (Rn =:= R) of
        true -> S;
        false -> Rn
    end,
    case (Rm =:= R) of
        true -> S;
        false -> Rm
    end,
    Sb
], Tail);
            false -> nil
        end;
        false -> case al_truthy(case Op1 of
            AlCase_2 when AlCase_2 =:= 'str-rx'; AlCase_2 =:= 'str-rw'; AlCase_2 =:= 'str-rh'; AlCase_2 =:= 'str-rb' -> true;
            _ -> nil
        end) of
            true -> Rt_1 = al_nth(1, I1),
            Rn_1 = al_nth(2, I1),
            Rm_1 = al_nth(3, I1),
            Sb_1 = al_nth(4, I1),
            case (((Rt_1 =:= R) orelse (Rn_1 =:= R) orelse (Rm_1 =:= R)) andalso
                al_truthy(xa_be_a64_pp_dead_after_p(R, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32))) of
                true ->
                    al_cons([
    Op1,
    case (Rt_1 =:= R) of
        true -> S;
        false -> Rt_1
    end,
    case (Rn_1 =:= R) of
        true -> S;
        false -> Rn_1
    end,
    case (Rm_1 =:= R) of
        true -> S;
        false -> Rm_1
    end,
    Sb_1
], Tail);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Single-instruction Wave-2 extensions for `xa-be-a64-pp-ext-rule`: single-bit `and-bm + cbz/cbnz -> tbz/tbnz`,
%% all-width `movz 0 + str* -> str* xzr/wzr`, and `movz 0 + cmp-r/eor-bm`.
xa_be_a64_pp_ext_rule_w2(Ins, I1, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP) ->
    Op = al_car(Ins),
    Op1 = al_car(I1),
    case ((Op =:= 'and-bm') andalso
        (al_nth(4, Ins) =:= 0) andalso
        (al_nth(1, Ins) < 31) andalso
        (al_nth(2, Ins) < 31) andalso
        ((Op1 =:= cbz) orelse (Op1 =:= cbnz)) andalso
        (al_nth(1, I1) =:= al_nth(1, Ins)) andalso
        al_truthy(xa_be_a64_pp_dead_at_lbl_p(al_nth(1, Ins), al_nth(2, I1), LblM, LinM)) andalso
        al_truthy(xa_be_a64_pp_dead_after_p(
            al_nth(1, Ins),
            Tail,
            LblM,
            LinM,
            CallUseM,
            SingleRetP,
            SingleRetP,
            RawMvP,
            32
        ))) of
        true -> Bit = (al_wrap((64 - al_nth(3, Ins))) band 63),
        al_cons([
    case (Op1 =:= cbnz) of
        true -> tbnz;
        false -> tbz
    end,
    al_nth(2, Ins),
    Bit,
    al_nth(2, I1)
], Tail);
        false -> case ((Op =:= movz) andalso
            (al_nth(2, Ins) =:= 0) andalso
            (al_nth(3, Ins) =:= 0) andalso
            (al_nth(1, Ins) < 29) andalso
            al_truthy(case Op1 of
                AlCase_1 when AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'stur-b' -> true;
                _ -> nil
            end) andalso
            (al_nth(1, I1) =:= al_nth(1, Ins)) andalso
            (not (al_nth(2, I1) =:= al_nth(1, Ins))) andalso
            al_truthy(xa_be_a64_pp_dead_after_p(
                al_nth(1, Ins),
                Tail,
                LblM,
                LinM,
                CallUseM,
                SingleRetP,
                SingleRetP,
                RawMvP,
                32
            ))) of
            true -> al_cons([Op1, 31, al_nth(2, I1), al_nth(3, I1)], Tail);
            false -> case ((Op =:= movz) andalso
                (al_nth(2, Ins) =:= 0) andalso
                (al_nth(3, Ins) =:= 0) andalso
                (al_nth(1, Ins) < 29) andalso
                al_truthy(case Op1 of
                    AlCase_2 when AlCase_2 =:= 'str-rx'; AlCase_2 =:= 'str-rw'; AlCase_2 =:= 'str-rh'; AlCase_2 =:= 'str-rb' -> true;
                    _ -> nil
                end) andalso
                (al_nth(1, I1) =:= al_nth(1, Ins)) andalso
                (not (al_nth(2, I1) =:= al_nth(1, Ins))) andalso
                (not (al_nth(3, I1) =:= al_nth(1, Ins))) andalso
                al_truthy(xa_be_a64_pp_dead_after_p(
                    al_nth(1, Ins),
                    Tail,
                    LblM,
                    LinM,
                    CallUseM,
                    SingleRetP,
                    SingleRetP,
                    RawMvP,
                    32
                ))) of
                true -> al_cons([Op1, 31, al_nth(2, I1), al_nth(3, I1), al_nth(4, I1)], Tail);
                false -> case ((Op =:= movz) andalso
                    (al_nth(2, Ins) =:= 0) andalso
                    (al_nth(3, Ins) =:= 0) andalso
                    (al_nth(1, Ins) < 29) andalso
                    (Op1 =:= 'cmp-r') andalso
                    (al_nth(2, I1) =:= al_nth(1, Ins)) andalso
                    (not (al_nth(1, I1) =:= al_nth(1, Ins))) andalso
                    (al_nth(1, I1) < 31) andalso
                    al_truthy(xa_be_a64_pp_dead_after_p(
                        al_nth(1, Ins),
                        Tail,
                        LblM,
                        LinM,
                        CallUseM,
                        SingleRetP,
                        SingleRetP,
                        RawMvP,
                        32
                    ))) of
                    true -> al_cons(['cmp-i', al_nth(1, I1), 0], Tail);
                    false -> case ((Op =:= movz) andalso
                        (al_nth(2, Ins) =:= 0) andalso
                        (al_nth(3, Ins) =:= 0) andalso
                        (al_nth(1, Ins) < 29) andalso
                        ((Op1 =:= 'eor-bm') orelse (Op1 =:= 'eor-bm0')) andalso
                        (al_nth(2, I1) =:= al_nth(1, Ins)) andalso
                        (al_nth(1, I1) < 29) andalso
                        ((al_nth(1, I1) =:= al_nth(1, Ins)) orelse
                            al_truthy(xa_be_a64_pp_dead_after_p(
                                al_nth(1, Ins),
                                Tail,
                                LblM,
                                LinM,
                                CallUseM,
                                SingleRetP,
                                SingleRetP,
                                RawMvP,
                                32
                            )))) of
                        true -> al_cons([
    case (Op1 =:= 'eor-bm') of
        true -> 'orr-bm';
        false -> 'orr-bm0'
    end,
    al_nth(1, I1),
    31,
    al_nth(3, I1),
    al_nth(4, I1)
], Tail);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Fold `(cset c cc); <0..2 flag-preserving ops not touching c>; (add-r dst a b)` (where a or b == c) -> `<ops>; (csinc dst other other (inv cc))`.
% local
xa_be_a64_pp_fold_cset_add(C, Cc, Xs, Mids, Rem, LblM, LinM, CallUseM, SingleRetP, RawMvP) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            I0 = al_car(Xs),
            Tail = al_cdr(Xs),
            case ((al_car(I0) =:= 'add-r') andalso
                (al_nth(1, I0) < 31) andalso
                (al_nth(2, I0) < 31) andalso
                (al_nth(3, I0) < 31) andalso
                ((al_nth(2, I0) =:= C) orelse (al_nth(3, I0) =:= C))) of
                true -> Dst = al_nth(1, I0),
                A = al_nth(2, I0),
                B = al_nth(3, I0),
                Other = case ((B =:= C) andalso (not (A =:= C))) of
                    true -> A;
                    false -> case ((A =:= C) andalso (not (B =:= C))) of
                        true -> B;
                        false -> -1
                    end
                end,
                case ((Other >= 0) andalso
                    ((Dst =:= C) orelse
                        al_truthy(xa_be_a64_pp_dead_after_p(C, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32)))) of
                    true -> al_cons(xa_append_fast(lists:reverse(Mids), [[csinc, Dst, Other, Other, xa_be_a64_invert_cc(Cc)]]), Tail);
                    false -> nil
                end;
                false -> case ((Rem > 0) andalso al_truthy(xa_be_a64_pp_g1_sink_mid_p(I0, C, C, -1))) of
                    true -> xa_be_a64_pp_fold_cset_add(
                        C,
                        Cc,
                        Tail,
                        al_cons(I0, Mids),
                        al_wrap((Rem - 1)),
                        LblM,
                        LinM,
                        CallUseM,
                        SingleRetP,
                        RawMvP
                    );
                    false -> nil
                end
            end
    end.

%% Multi-instruction Wave-2 post-peephole fusions: left-operand shifted `cmp`, gap-1 `shift/mul/mov-rr`, and `cset..add -> csinc`.
%% Returns `(out-xs . tail)` (strictly shorter than consumed input) or nil.
xa_be_a64_pp_ext_multi(Ins, R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP) ->
    case (R1 =:= nil orelse R1 =:= []) of
        true -> nil;
        false ->
            Op = al_car(Ins),
            I1 = al_car(R1),
            Tail = al_cdr(R1),
            case ((Op =:= cset) andalso (al_nth(1, Ins) < 29) andalso (xa_be_a64_cc_code(al_nth(2, Ins)) < 14)) of
                true -> xa_be_a64_pp_fold_cset_add(
                    al_nth(1, Ins),
                    al_nth(2, Ins),
                    R1,
                    nil,
                    2,
                    LblM,
                    LinM,
                    CallUseM,
                    SingleRetP,
                    RawMvP
                );
                false -> case ((Op =:= ubfm) orelse (Op =:= sbfm)) of
                    true -> Cl = xa_be_a64_pp_fold_shift_cmp_l(Ins, I1, Tail, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP),
                    case (not (Cl =:= nil orelse Cl =:= [])) of
                        true -> Cl;
                        false -> case ((is_list(Tail) andalso Tail =/= []) andalso
                            (al_nth(1, Ins) < 29) andalso
                            (al_nth(2, Ins) < 29) andalso
                            (not al_null(xa_be_a64_peep_shift_kind(Ins))) andalso
                            al_truthy(xa_be_a64_pp_g1_sink_mid_p(I1, al_nth(1, Ins), al_nth(2, Ins), -1))) of
                            true -> F1 = xa_be_a64_pp_fold_shift_pub(
                                Ins,
                                al_car(Tail),
                                al_cdr(Tail),
                                LblM,
                                LinM,
                                CallUseM,
                                SingleRetP,
                                RawMvP
                            ),
                            case (not (F1 =:= nil orelse F1 =:= [])) of
                                true -> al_cons([I1, al_car(F1)], al_cdr(F1));
                                false ->
                                    F2 = xa_be_a64_pp_fold_shift_cmp_l(
                                        Ins,
                                        al_car(Tail),
                                        al_cdr(Tail),
                                        LblM,
                                        LinM,
                                        FlagM,
                                        CallUseM,
                                        SingleRetP,
                                        RawMvP
                                    ),
                                    case (not (F2 =:= nil orelse F2 =:= [])) of
                                        true -> al_cons(al_cons(I1, al_car(F2)), al_cdr(F2));
                                        false -> nil
                                    end
                            end;
                            false -> nil
                        end
                    end;
                    false -> case ((Op =:= mul) andalso
                        (is_list(Tail) andalso Tail =/= []) andalso
                        (al_nth(1, Ins) < 29) andalso
                        (al_nth(2, Ins) < 29) andalso
                        (al_nth(3, Ins) < 29) andalso
                        al_truthy(xa_be_a64_pp_g1_sink_mid_p(I1, al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins)))) of
                        true -> Fm = xa_be_a64_pp_fold_mul_one(Ins, al_car(Tail), al_cdr(Tail), LblM, LinM, CallUseM, SingleRetP, RawMvP),
                        case (not (Fm =:= nil orelse Fm =:= [])) of
                            true -> al_cons([I1, al_car(Fm)], al_cdr(Fm));
                            false -> nil
                        end;
                        false -> case ((Op =:= 'mov-rr') andalso
                            (is_list(Tail) andalso Tail =/= []) andalso
                            (al_nth(1, Ins) < 29) andalso
                            (al_nth(2, Ins) < 29) andalso
                            (not (al_nth(1, Ins) =:= al_nth(2, Ins))) andalso
                            al_truthy(xa_be_a64_pp_g1_sink_mid_p(I1, al_nth(1, Ins), al_nth(2, Ins), -1))) of
                            true -> Fm_1 = xa_be_a64_pp_fold_mov_memrx(
                                al_nth(1, Ins),
                                al_nth(2, Ins),
                                al_car(Tail),
                                al_cdr(Tail),
                                LblM,
                                LinM,
                                CallUseM,
                                SingleRetP,
                                RawMvP
                            ),
                            case (not (Fm_1 =:= nil orelse Fm_1 =:= [])) of
                                true -> al_cons([I1, al_car(Fm_1)], al_cdr(Fm_1));
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Fast intra-block reverse/duplicate copy cleanup (`mov A, B; mov B, A` -> `mov A, B`, `mov A, A` -> drop).
% local
xa_be_a64_pp_clean_rev_mov_loop(Xs, PrevD, PrevS, Acc, Chg) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case al_truthy(Chg) of
                true -> lists:reverse(Acc);
                false -> nil
            end;
        false ->
            Ins = al_car(Xs),
            case ((al_car(Ins) =:= 'mov-rr') andalso (al_nth(1, Ins) < 31) andalso (al_nth(2, Ins) < 31)) of
                true ->
                    D = al_nth(1, Ins),
                    S = al_nth(2, Ins),
                    case (D =:= S) of
                        true -> xa_be_a64_pp_clean_rev_mov_loop(al_cdr(Xs), PrevD, PrevS, Acc, true);
                        false -> case ((PrevD >= 0) andalso
                            (((D =:= PrevS) andalso (S =:= PrevD)) orelse ((D =:= PrevD) andalso (S =:= PrevS)))) of
                            true -> xa_be_a64_pp_clean_rev_mov_loop(al_cdr(Xs), PrevD, PrevS, Acc, true);
                            false -> xa_be_a64_pp_clean_rev_mov_loop(al_cdr(Xs), D, S, al_cons(Ins, Acc), Chg)
                        end
                    end;
                false -> xa_be_a64_pp_clean_rev_mov_loop(al_cdr(Xs), -1, -1, al_cons(Ins, Acc), Chg)
            end
    end.

%% Clean trivial redundant/reverse `mov-rr` pairs exposed by frame-reload forwarding (returns `xs` eq-identical if unchanged).
xa_be_a64_pp_clean_rev_mov(Xs) ->
    R = xa_be_a64_pp_clean_rev_mov_loop(Xs, -1, -1, nil, nil),
    case (R =:= nil orelse R =:= []) of
        true -> Xs;
        false -> R
    end.

%% Gap-1 `ldp` load pairing: `(ldr/ldur r0 b o0); mid; (ldr/ldur r2 b o2)` -> `(ldp-off rlo rhi b q); mid`, or nil.
xa_be_a64_pp_gap1_load(Xs, FpOnly, SafeMin) ->
    case (not ((is_list(Xs) andalso Xs =/= []) andalso
        al_pairp(al_cdr(Xs)) andalso
        al_pairp(al_cdr(al_cdr(Xs))))) of
        true -> nil;
        false ->
            I0 = al_nth(0, Xs),
            I1 = al_nth(1, Xs),
            I2 = al_nth(2, Xs),
            Tail = al_cdr(al_cdr(al_cdr(Xs))),
            M0 = xa_be_a64_peep_mem_info(I0),
            M2 = xa_be_a64_peep_mem_info(I2),
            case (not ((not (M0 =:= nil orelse M0 =:= [])) andalso
                (not (M2 =:= nil orelse M2 =:= [])) andalso
                (al_nth(0, M0) =:= x) andalso
                (al_nth(0, M2) =:= x) andalso
                al_truthy(al_nth(1, M0)) andalso
                al_truthy(al_nth(1, M2)) andalso
                (al_nth(3, M0) =:= al_nth(3, M2)))) of
                true -> nil;
                false ->
                    R0 = al_nth(2, M0),
                    R2 = al_nth(2, M2),
                    B = al_nth(3, M0),
                    O0 = al_nth(4, M0),
                    O2 = al_nth(4, M2),
                    Fwd = (O2 =:= al_wrap((O0 + 8))),
                    Rev = ((not al_truthy(Fwd)) andalso (O0 =:= al_wrap((O2 + 8)))),
                    Lo = case al_truthy(Fwd) of
                        true -> O0;
                        false -> O2
                    end,
                    OkAl = case (al_truthy(Fwd) orelse al_truthy(Rev)) of true -> ((Lo band 7) =:= 0); false -> nil end,
                    Q = case al_truthy(OkAl) of
                        true -> al_div(Lo, 8);
                        false -> 999
                    end,
                    MidOk = case al_truthy(OkAl) of
                        true ->
                            case (Q >= -64) of
                                true ->
                                    case (Q =< 63) of
                                        true ->
                                            case ((not al_truthy(FpOnly)) orelse (B =:= 29)) of
                                                true ->
                                                    case (not (R0 =:= R2)) of
                                                        true ->
                                                            case (R0 < 29) of
                                                                true ->
                                                                    case (R2 < 29) of
                                                                        true ->
                                                                            case (B < 30) of
                                                                                true ->
                                                                                    case (not (B =:= 16)) of
                                                                                        true ->
                                                                                            case (not (B =:= 17)) of
                                                                                                true ->
                                                                                                    case (not (R0 =:= B)) of
                                                                                                        true ->
                                                                                                            case (not (R2 =:= B)) of
                                                                                                                true ->
                                                                                                                    case xa_be_a64_peep_pure_reg_mid_p(I1) of
                                                                                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                                                        _ ->
                                                                                                                            case (B =:= 29) of
                                                                                                                                true ->
                                                                                                                                    case (Lo >= SafeMin) of
                                                                                                                                        true ->
                                                                                                                                            case (Lo < -16) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(case al_car(I1) of
                                                                                                                                                        AlCase_1 when AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'stur-b' -> true;
                                                                                                                                                        _ -> nil
                                                                                                                                                    end) of
                                                                                                                                                        true ->
                                                                                                                                                            ((al_nth(2, I1) < 29) andalso (not (al_nth(2, I1) =:= 16)) andalso (not (al_nth(2, I1) =:= 17)));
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
                    case (not al_truthy(MidOk)) of
                        true -> nil;
                        false ->
                            Ud = xa_be_a64_peep_live_ud(I1, 0, 0, nil),
                            case (Ud =:= 536870911) of
                                true -> nil;
                                false ->
                                    U = (Ud band 536870911),
                                    Df0 = (Ud bsr 29),
                                    Df = case ((al_car(I1) =:= movk) andalso (al_nth(1, I1) < 29)) of
                                        true -> (Df0 bor al_wrap((1 bsl (al_nth(1, I1) band 63))));
                                        false -> Df0
                                    end,
                                    case (((U band al_wrap((1 bsl (R2 band 63)))) =:= 0) andalso
                                        ((Df band al_wrap((1 bsl (R2 band 63)))) =:= 0) andalso
                                        ((Df band al_wrap((1 bsl (B band 63)))) =:= 0)) of
                                        true ->
                                            Rlo = case al_truthy(Fwd) of
                                                true -> R0;
                                                false -> R2
                                            end,
                                            Rhi = case al_truthy(Fwd) of
                                                true -> R2;
                                                false -> R0
                                            end,
                                            [Tail | [['ldp-off', Rlo, Rhi, B, Q], I1]];
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Scan up to `rem` straight-line prologue ops for an overwriting `(stur-x/str-x rNew 29 o1|o2)` after `(stp-off rA rB 29 q)`.
% local
xa_be_a64_dfp_scan(Xs, O1, O2, Wmask, Seen, Rem, Prev) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Rem =< 0)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (((Op =:= 'stur-x') orelse (Op =:= 'str-x')) andalso (al_nth(2, Ins) =:= 29)) of
                true -> Rv = al_nth(1, Ins),
                Off = al_nth(3, Ins),
                case (not ((Off band 7) =:= 0)) of
                    true -> nil;
                    false -> case (((Off =:= O1) orelse (Off =:= O2)) andalso
                        al_null(maps:get(Off, Seen, nil)) andalso
                        (Rv < 29) andalso
                        (not (Rv =:= 16)) andalso
                        (not (Rv =:= 17)) andalso
                        ((Wmask band al_wrap((1 bsl (Rv band 63)))) =:= 0)) of
                        true -> [Off, Rv, xa_rev_prepend(Prev, al_cdr(Xs))];
                        false -> xa_be_a64_dfp_scan(
                            al_cdr(Xs),
                            O1,
                            O2,
                            Wmask,
                            al_put(Seen, Off, true),
                            al_wrap((Rem - 1)),
                            al_cons(Ins, Prev)
                        )
                    end
                end;
                false -> case ((Op =:= 'stp-off') andalso (al_nth(3, Ins) =:= 29)) of
                    true -> S1 = al_wrap((al_nth(4, Ins) * 8)),
                    xa_be_a64_dfp_scan(
                        al_cdr(Xs),
                        O1,
                        O2,
                        Wmask,
                        al_put(al_put(Seen, S1, true), al_wrap((S1 + 8)), true),
                        al_wrap((Rem - 1)),
                        al_cons(Ins, Prev)
                    );
                    false -> case ((Op =:= 'mov-rr') andalso (al_nth(1, Ins) < 29) andalso (al_nth(2, Ins) < 31)) of
                        true -> xa_be_a64_dfp_scan(
                            al_cdr(Xs),
                            O1,
                            O2,
                            (Wmask bor al_wrap((1 bsl (al_nth(1, Ins) band 63)))),
                            Seen,
                            al_wrap((Rem - 1)),
                            al_cons(Ins, Prev)
                        );
                        false -> nil
                    end
                end
            end
    end.

%% Fold dead prologue `nil`-slot stores strictly within the initial frame setup (after `stp-pre 29 30 31 -2; mov-rr 29 31`,
%% stopping permanently at the first call/branch/label so post-call `[A-CSP]` GC-slot nil scrubs are NEVER altered).
% local
xa_be_a64_dfp_loop(Xs, SafeMin, Mode, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (Mode =:= 2) of
            true -> xa_rev_prepend(Acc, Xs);
            false -> Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Mode =:= 0) of
                true -> case ((Op =:= 'stp-pre') andalso
                    (al_nth(1, Ins) =:= 29) andalso
                    (al_nth(2, Ins) =:= 30) andalso
                    (al_nth(3, Ins) =:= 31) andalso
                    al_pairp(al_cdr(Xs)) andalso
                    (al_car(al_cdr(Xs)) =:= ['mov-rr', 29, 31])) of
                    true -> xa_be_a64_dfp_loop(al_cdr(al_cdr(Xs)), SafeMin, 1, [al_car(al_cdr(Xs)) | al_cons(Ins, Acc)]);
                    false -> xa_be_a64_dfp_loop(al_cdr(Xs), SafeMin, 0, al_cons(Ins, Acc))
                end;
                false -> case al_truthy(case Op of
                    AlCase_1 when AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= svc; AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cbz; AlCase_1 =:= cbnz; AlCase_1 =:= tbz; AlCase_1 =:= tbnz; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= brk -> true;
                    _ -> nil
                end) of
                    true -> xa_rev_prepend(Acc, Xs);
                    false -> case ((Op =:= 'stp-off') andalso (al_nth(3, Ins) =:= 29)) of
                        true -> Ra = al_nth(1, Ins),
                        Rb = al_nth(2, Ins),
                        Q = al_nth(4, Ins),
                        O1 = al_wrap((Q * 8)),
                        O2 = al_wrap((O1 + 8)),
                        C1 = ((Ra =:= 16) andalso (O1 >= SafeMin) andalso (O1 < -16)),
                        C2 = ((Rb =:= 16) andalso (O2 >= SafeMin) andalso (O2 < -16)),
                        case (not (al_truthy(C1) orelse al_truthy(C2))) of
                            true -> xa_be_a64_dfp_loop(al_cdr(Xs), SafeMin, 1, al_cons(Ins, Acc));
                            false ->
                                M = xa_be_a64_dfp_scan(
                                    al_cdr(Xs),
                                    case al_truthy(C1) of
                                        true -> O1;
                                        false -> 999999
                                    end,
                                    case al_truthy(C2) of
                                        true -> O2;
                                        false -> 999999
                                    end,
                                    0,
                                    #{},
                                    10,
                                    nil
                                ),
                                case (M =:= nil orelse M =:= []) of
                                    true -> xa_be_a64_dfp_loop(al_cdr(Xs), SafeMin, 1, al_cons(Ins, Acc));
                                    false ->
                                        Mo = al_nth(0, M),
                                        Rv = al_nth(1, M),
                                        Nins = [
                                            'stp-off',
                                            case (Mo =:= O1) of
                                                true -> Rv;
                                                false -> Ra
                                            end,
                                            case (Mo =:= O2) of
                                                true -> Rv;
                                                false -> Rb
                                            end,
                                            29,
                                            Q
                                        ],
                                        xa_be_a64_dfp_loop(al_cons(Nins, al_nth(2, M)), SafeMin, 1, Acc)
                                end
                        end;
                        false -> xa_be_a64_dfp_loop(al_cdr(Xs), SafeMin, 1, al_cons(Ins, Acc))
                    end
                end
            end
        end
    end.

%% Run entry-prologue-only dead private frame-slot `nil`-store folding when `safe-min < -16` (preserves all post-call `[A-CSP]` scrubs).
xa_be_a64_pp_fold_dead_fp_st(Xs, SafeMin) ->
    case (SafeMin >= -16) of
        true -> Xs;
        false -> xa_be_a64_dfp_loop(Xs, SafeMin, 0, nil)
    end.

%% Build `lbl -> list-of-jump-indices` map across IR vector `v[0..n)`.
xa_be_a64_cd_jsrc(V, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Tgt = xa_be_a64_lh_jmp_tgt(al_at(V, I)),
            xa_be_a64_cd_jsrc(
                V,
                al_wrap((I + 1)),
                N,
                case (Tgt =:= nil orelse Tgt =:= []) of
                    true -> M;
                    false ->
                        al_put(M, Tgt, al_cons(I, case maps:is_key(Tgt, M) of
                    true -> maps:get(Tgt, M, nil);
                    false -> nil
                end))
                end
            )
    end.

%% True when instruction `ins` is a pure non-call, non-store op allowed inside a cold negative-index adjustment block.
% local
xa_be_a64_cd_op_ok_p(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'add-r'; AlCase_1 =:= 'sub-r'; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm; AlCase_1 =:= 'and-bm'; AlCase_1 =:= 'and-bm0'; AlCase_1 =:= 'orr-bm'; AlCase_1 =:= 'orr-bm0'; AlCase_1 =:= movz; AlCase_1 =:= movn -> true;
        _ -> nil
    end.

%% True when instruction `ins` is an unconditional terminator preventing fallthrough into the following label.
% local
xa_be_a64_cd_uncond_p(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= ret; AlCase_1 =:= br; AlCase_1 =:= brk -> true;
        _ -> nil
    end.

%% Walk backward from `k` (up to `rem` steps) to find the opening `(lbl clbl)` of a pure cold side-block, accumulating `(use . def)`.
% local
xa_be_a64_cd_scan_back(V, K, Rem, UM, DM) ->
    case ((K < 0) orelse (Rem =< 0)) of
        true -> nil;
        false -> case (al_car(al_at(V, K)) =:= lbl) of
            true -> case ((K > 0) andalso al_truthy(xa_be_a64_cd_uncond_p(al_at(V, al_wrap((K - 1)))))) of
                true -> [al_car(al_cdr(al_at(V, K))), UM, DM];
                false -> nil
            end;
            false -> case al_truthy(xa_be_a64_cd_op_ok_p(al_at(V, K))) of
                true -> Ud = xa_be_a64_peep_live_ud(al_at(V, K), 0, 0, nil),
                case (Ud =:= 536870911) of
                    true -> nil;
                    false ->
                        xa_be_a64_cd_scan_back(
                            V,
                            al_wrap((K - 1)),
                            al_wrap((Rem - 1)),
                            (UM bor (Ud band 536870911)),
                            (DM bor (Ud bsr 29))
                        )
                end;
                false -> nil
            end
        end
    end.

%% Verify external jump `j` targeting `ret-pos` in `[in-s..in-e]` is a single-entry pure cold diamond entered strictly
%% from `[in-s..src-hi]`. Returns `(list use-m def-m ft-tgt)` or nil.
xa_be_a64_cold_diam_info(V, J, N, InS, SrcHi, Jcnt, Jsrc) ->
    Jins = al_at(V, J),
    Jud = xa_be_a64_peep_live_ud(Jins, 0, 0, nil),
    Sb = case (Jud =:= 536870911) of
        true -> nil;
        false -> xa_be_a64_cd_scan_back(V, al_wrap((J - 1)), 8, (Jud band 536870911), (Jud bsr 29))
    end,
    case (Sb =:= nil orelse Sb =:= []) of
        true -> nil;
        false ->
            Clbl = al_nth(0, Sb),
            Srcs = case maps:is_key(Clbl, Jsrc) of
                true -> maps:get(Clbl, Jsrc, nil);
                false -> nil
            end,
            case (not (maps:is_key(Clbl, Jcnt) andalso
                (maps:get(Clbl, Jcnt, nil) =:= 1) andalso
                (is_list(Srcs) andalso Srcs =/= []) andalso
                al_null(al_cdr(Srcs)) andalso
                (al_car(Srcs) >= InS) andalso
                (al_car(Srcs) =< SrcHi))) of
                true -> nil;
                false ->
                    Jop = al_car(Jins),
                    case (Jop =:= b) of
                        true -> [al_nth(1, Sb), al_nth(2, Sb), nil];
                        false -> case ((al_wrap((J + 1)) < N) andalso (al_car(al_at(V, al_wrap((J + 1)))) =:= b)) of
                            true -> [al_nth(1, Sb), al_nth(2, Sb), al_car(al_cdr(al_at(V, al_wrap((J + 1)))))];
                            false -> case ((al_wrap((J + 2)) < N) andalso
                                (al_car(al_at(V, al_wrap((J + 1)))) =:= bl) andalso
                                al_truthy(xa_be_a64_ab_trap_p(al_car(al_cdr(al_at(V, al_wrap((J + 1))))))) andalso
                                (al_car(al_at(V, al_wrap((J + 2)))) =:= brk)) of
                                true -> [al_nth(1, Sb), al_nth(2, Sb), nil];
                                false -> nil
                            end
                        end
                    end
            end
    end.

%% Verify every jump in `js` targeting a label inside `[in-s..in-e]` is either internal or a valid pure cold diamond.
%% Returns `(list extra-use extra-def extra-ex-m)` or nil.
xa_be_a64_cd_check_jumps(V, Js, N, InS, InE, SrcHi, Jcnt, Jsrc, LblM, LinM, Eu, Ed, Ex) ->
    case (Js =:= nil orelse Js =:= []) of
        true -> [Eu, Ed, Ex];
        false ->
            J = al_car(Js),
            case ((J >= InS) andalso (J =< InE)) of
                true -> xa_be_a64_cd_check_jumps(V, al_cdr(Js), N, InS, InE, SrcHi, Jcnt, Jsrc, LblM, LinM, Eu, Ed, Ex);
                false ->
                    Ci = xa_be_a64_cold_diam_info(V, J, N, InS, SrcHi, Jcnt, Jsrc),
                    case (Ci =:= nil orelse Ci =:= []) of
                        true -> nil;
                        false ->
                            Et = al_nth(2, Ci),
                            xa_be_a64_cd_check_jumps(
                                V,
                                al_cdr(Js),
                                N,
                                InS,
                                InE,
                                SrcHi,
                                Jcnt,
                                Jsrc,
                                LblM,
                                LinM,
                                (Eu bor al_nth(0, Ci)),
                                (Ed bor al_nth(1, Ci)),
                                case (Et =:= nil orelse Et =:= []) of
                                    true -> Ex;
                                    false -> (Ex bor xa_be_a64_lh_live_at(Et, LblM, LinM))
                                end
                            )
                    end
            end
    end.

%% Verify every label in `llist` inside `[h..be]` receives jumps ONLY from `[h..be]` or valid pure cold diamonds.
xa_be_a64_lh_check_entries(V, Llist, N, H, Be, Jcnt, Jsrc, LblM, LinM, Eu, Ed, Ex) ->
    case (Llist =:= nil orelse Llist =:= []) of
        true -> [Eu, Ed, Ex];
        false ->
            L = al_car(Llist),
            Js = case maps:is_key(L, Jsrc) of
                true -> maps:get(L, Jsrc, nil);
                false -> nil
            end,
            R = xa_be_a64_cd_check_jumps(V, Js, N, H, Be, Be, Jcnt, Jsrc, LblM, LinM, Eu, Ed, Ex),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    xa_be_a64_lh_check_entries(
                        V,
                        al_cdr(Llist),
                        N,
                        H,
                        Be,
                        Jcnt,
                        Jsrc,
                        LblM,
                        LinM,
                        al_nth(0, R),
                        al_nth(1, R),
                        al_nth(2, R)
                    )
            end
    end.

%% True when instruction `ins` terminates a call-free segment (allows `lbl` when verified as a cold diamond).
% local
xa_be_a64_sb_barrier_p(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= svc; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= brk; AlCase_1 =:= 'stp-pre'; AlCase_1 =:= 'ldp-post'; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add'; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= 'adr-str-x' -> true;
        _ -> nil
    end.

%% Compute OR of all `use|def` GPR masks and non-diamond conditional-branch target live-in masks across `v[i..end]`,
%% including cold-diamond `use|def|exit` masks for any verified cold-diamond `(lbl ...)` inside `[i..end]`.
% local
xa_be_a64_sb_busy(V, I, End, N, SegS, Jcnt, Jsrc, LblM, LinM, Mask) ->
    case (I > End) of
        true -> Mask;
        false ->
            Ins = al_at(V, I),
            case (al_car(Ins) =:= lbl) of
                true ->
                    L = al_car(al_cdr(Ins)),
                    Js = case maps:is_key(L, Jsrc) of
                        true -> maps:get(L, Jsrc, nil);
                        false -> nil
                    end,
                    Ci = xa_be_a64_cd_check_jumps(V, Js, N, SegS, End, al_wrap((I - 1)), Jcnt, Jsrc, LblM, LinM, 0, 0, 0),
                    case (Ci =:= nil orelse Ci =:= []) of
                        true -> 536870911;
                        false ->
                            xa_be_a64_sb_busy(
                                V,
                                al_wrap((I + 1)),
                                End,
                                N,
                                SegS,
                                Jcnt,
                                Jsrc,
                                LblM,
                                LinM,
                                (Mask bor (al_nth(0, Ci) bor (al_nth(1, Ci) bor al_nth(2, Ci))))
                            )
                    end;
                false ->
                    Ud = xa_be_a64_peep_live_ud(Ins, 0, 0, nil),
                    case (Ud =:= 536870911) of
                        true -> 536870911;
                        false ->
                            U = (Ud band 536870911),
                            D0 = (Ud bsr 29),
                            D = case ((al_car(Ins) =:= movk) andalso (al_nth(1, Ins) < 29)) of
                                true -> (D0 bor al_wrap((1 bsl (al_nth(1, Ins) band 63))));
                                false -> D0
                            end,
                            Tgt = xa_be_a64_lh_jmp_tgt(Ins),
                            Tm = case (Tgt =:= nil orelse Tgt =:= []) of
                                true -> 0;
                                false -> xa_be_a64_lh_live_at(Tgt, LblM, LinM)
                            end,
                            xa_be_a64_sb_busy(
                                V,
                                al_wrap((I + 1)),
                                End,
                                N,
                                SegS,
                                Jcnt,
                                Jsrc,
                                LblM,
                                LinM,
                                (Mask bor (U bor (D bor Tm)))
                            )
                    end
            end
    end.

%% True when `base` is never written anywhere in `v[i..end]` or in any cold diamond re-entering `v[i..end]`.
% local
xa_be_a64_sb_base_inv_p(V, I, End, N, SegS, Jcnt, Jsrc, LblM, LinM, Base) ->
    case (I > End) of
        true -> true;
        false ->
            Ins = al_at(V, I),
            case (al_car(Ins) =:= lbl) of
                true ->
                    L = al_car(al_cdr(Ins)),
                    Js = case maps:is_key(L, Jsrc) of
                        true -> maps:get(L, Jsrc, nil);
                        false -> nil
                    end,
                    Ci = xa_be_a64_cd_check_jumps(V, Js, N, SegS, End, al_wrap((I - 1)), Jcnt, Jsrc, LblM, LinM, 0, 0, 0),
                    case ((Ci =:= nil orelse Ci =:= []) orelse
                        (not ((al_nth(1, Ci) band al_wrap((1 bsl (Base band 63)))) =:= 0))) of
                        true -> nil;
                        false -> xa_be_a64_sb_base_inv_p(V, al_wrap((I + 1)), End, N, SegS, Jcnt, Jsrc, LblM, LinM, Base)
                    end;
                false ->
                    Ud = xa_be_a64_peep_live_ud(Ins, 0, 0, nil),
                    case (Ud =:= 536870911) of
                        true -> nil;
                        false ->
                            D0 = (Ud bsr 29),
                            D = case ((al_car(Ins) =:= movk) andalso (al_nth(1, Ins) < 29)) of
                                true -> (D0 bor al_wrap((1 bsl (al_nth(1, Ins) band 63))));
                                false -> D0
                            end,
                            case (not ((D band al_wrap((1 bsl (Base band 63)))) =:= 0)) of
                                true -> nil;
                                false -> xa_be_a64_sb_base_inv_p(V, al_wrap((I + 1)), End, N, SegS, Jcnt, Jsrc, LblM, LinM, Base)
                            end
                    end
            end
    end.

%% Flush active runs matching `def-m` (`def-m < 0` flushes all) into `done` when they have `>= 2` positions.
% local
xa_be_a64_sb_flush(Ks, DefM, Active, Done) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Active, Done);
        false ->
            K = al_car(Ks),
            Ent = maps:get(K, Active, nil),
            Base = al_car(Ent),
            Ps = al_cdr(Ent),
            Hit = ((DefM < 0) orelse (not ((DefM band al_wrap((1 bsl (Base band 63)))) =:= 0))),
            case (not al_truthy(Hit)) of
                true -> xa_be_a64_sb_flush(al_cdr(Ks), DefM, Active, Done);
                false ->
                    Done1 = case ((is_list(Ps) andalso Ps =/= []) andalso al_pairp(al_cdr(Ps))) of
                        true -> al_cons(al_cons(Base, lists:reverse(Ps)), Done);
                        false -> Done
                    end,
                    xa_be_a64_sb_flush(al_cdr(Ks), DefM, maps:remove(K, Active), Done1)
            end
    end.

%% Scan segment `v[i..end]` collecting candidate `(op base disp)` runs `(base . asc-pos-list)`, breaking on base writes.
% local
xa_be_a64_sb_collect(V, I, End, N, LblM, LinM, CallUseM, SingleRetP, RawMvP, Active, Done) ->
    case (I > End) of
        true -> al_cdr(xa_be_a64_sb_flush(maps:keys(Active), -1, Active, Done));
        false ->
            Ins = al_at(V, I),
            Op = al_car(Ins),
            Ud = xa_be_a64_peep_live_ud(Ins, 0, 0, nil),
            D0 = case (Ud =:= 536870911) of
                true -> 536870911;
                false -> (Ud bsr 29)
            end,
            D = case ((not (Ud =:= 536870911)) andalso (Op =:= movk) andalso (al_nth(1, Ins) < 29)) of
                true -> (D0 bor al_wrap((1 bsl (al_nth(1, Ins) band 63))));
                false -> D0
            end,
            Hit = case ((Op =:= 'add-i') orelse (Op =:= 'sub-i')) of
                true ->
                    case (al_nth(1, Ins) =:= 16) of
                        true ->
                            case (al_nth(2, Ins) < 29) of
                                true ->
                                    case (not (al_nth(2, Ins) =:= 16)) of
                                        true ->
                                            case (not (al_nth(2, Ins) =:= 17)) of
                                                true ->
                                                    case (I < End) of
                                                        true ->
                                                            begin
                                                                Nx = al_at(V, al_wrap((I + 1))),
                                                                case al_truthy(xa_be_a64_lh_regoff_op_p(al_car(Nx))) of
                                                                    true ->
                                                                        case (al_nth(2, Nx) =:= 16) of
                                                                            true ->
                                                                                case (not (al_nth(3, Nx) =:= 16)) of
                                                                                    true ->
                                                                                        case ((not al_truthy(xa_be_a64_lh_regoff_st_p(al_car(Nx)))) orelse (not (al_nth(1, Nx) =:= 16))) of
                                                                                            true ->
                                                                                                case case al_truthy(case al_car(Nx) of
                                                                                                    AlCase_1 when AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'ldr-rh'; AlCase_1 =:= 'ldrsh-rx'; AlCase_1 =:= 'ldr-rb'; AlCase_1 =:= 'ldrsb-rx' -> true;
                                                                                                    _ -> nil
                                                                                                end) of
                                                                                                    true ->
                                                                                                        (al_nth(1, Nx) =:= 16);
                                                                                                    false -> nil
                                                                                                end of
                                                                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                                    _ ->
                                                                                                        begin
                                                                                                            P2 = al_wrap((I + 2)),
                                                                                                            E2 = case (al_wrap((P2 + 130)) < N) of
                                                                                                                true -> al_wrap((P2 + 130));
                                                                                                                false -> N
                                                                                                            end,
                                                                                                            xa_be_a64_pp_dead_after_p(
                                                                                                                16,
                                                                                                                xa_be_a64_lh_vec_tail(V, P2, E2, nil),
                                                                                                                LblM,
                                                                                                                LinM,
                                                                                                                CallUseM,
                                                                                                                SingleRetP,
                                                                                                                SingleRetP,
                                                                                                                RawMvP,
                                                                                                                128
                                                                                                            )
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
            case al_truthy(Hit) of
                true ->
                    Base = al_nth(2, Ins),
                    Disp = al_nth(3, Ins),
                    K = (case (Op =:= 'add-i') of
    true -> "+";
    false -> "-"
end ++ (al_str(Base) ++ (":" ++ al_str(Disp)))),
                    Prev = maps:get(K, Active, nil),
                    Ps1 = al_cons(I, case (Prev =:= nil orelse Prev =:= []) of
    true -> nil;
    false -> al_cdr(Prev)
end),
                    Nx_1 = al_at(V, al_wrap((I + 1))),
                    NxUd = xa_be_a64_peep_live_ud(Nx_1, 0, 0, nil),
                    NxD = case (NxUd =:= 536870911) of
                        true -> 536870911;
                        false -> (NxUd bsr 29)
                    end,
                    A1 = al_put(Active, K, al_cons(Base, Ps1)),
                    Fl = xa_be_a64_sb_flush(maps:keys(A1), NxD, A1, Done),
                    xa_be_a64_sb_collect(
                        V,
                        al_wrap((I + 2)),
                        End,
                        N,
                        LblM,
                        LinM,
                        CallUseM,
                        SingleRetP,
                        RawMvP,
                        al_car(Fl),
                        al_cdr(Fl)
                    );
                false ->
                    Fl_1 = case (D =:= 0) of
                        true -> al_cons(Active, Done);
                        false -> xa_be_a64_sb_flush(maps:keys(Active), D, Active, Done)
                    end,
                    xa_be_a64_sb_collect(
                        V,
                        al_wrap((I + 1)),
                        End,
                        N,
                        LblM,
                        LinM,
                        CallUseM,
                        SingleRetP,
                        RawMvP,
                        al_car(Fl_1),
                        al_cdr(Fl_1)
                    )
            end
    end.

%% Find first caller-saved GPR `r in [0..15]` not in `busy-m` and proven dead after non-empty `tail`.
% local
xa_be_a64_sb_find_free(R, BusyM, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP) ->
    case ((R >= 16) orelse (Tail =:= nil orelse Tail =:= [])) of
        true -> -1;
        false -> case (((BusyM band al_wrap((1 bsl (R band 63)))) =:= 0) andalso
            al_truthy(xa_be_a64_pp_dead_after_p(R, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32))) of
            true -> R;
            false -> xa_be_a64_sb_find_free(al_wrap((R + 1)), BusyM, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP)
        end
    end.

%% Last element of a non-empty list `xs`.
% local
xa_be_a64_sb_last(Xs) ->
    case al_null(al_cdr(Xs)) of
        true -> al_car(Xs);
        false -> xa_be_a64_sb_last(al_cdr(Xs))
    end.

%% Mark all subsequent run indices `ps` into `drop-m` pointing to hoisted reg `xt`.
% local
xa_be_a64_sb_mark_drops(Ps, Xt, DropM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> DropM;
        false -> xa_be_a64_sb_mark_drops(al_cdr(Ps), Xt, al_put(DropM, al_car(Ps), Xt))
    end.

%% Assign free caller-saved GPRs `x0..x15` to collected segment runs, returning `(list first-m drop-m seg-used)`.
% local
xa_be_a64_sb_assign(Runs, V, N, SegS, Jcnt, Jsrc, LblM, LinM, CallUseM, SingleRetP, RawMvP, SegUsed, FirstM, DropM) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> [FirstM, DropM, SegUsed];
        false ->
            Run = al_car(Runs),
            Base = al_car(Run),
            Ps = al_cdr(Run),
            P0 = al_car(Ps),
            Pl = xa_be_a64_sb_last(Ps),
            case (not al_truthy(xa_be_a64_sb_base_inv_p(V, P0, Pl, N, P0, Jcnt, Jsrc, LblM, LinM, Base))) of
                true ->
                    xa_be_a64_sb_assign(
                        al_cdr(Runs),
                        V,
                        N,
                        SegS,
                        Jcnt,
                        Jsrc,
                        LblM,
                        LinM,
                        CallUseM,
                        SingleRetP,
                        RawMvP,
                        SegUsed,
                        FirstM,
                        DropM
                    );
                false ->
                    Busy = (SegUsed bor xa_be_a64_sb_busy(V, P0, al_wrap((Pl + 1)), N, P0, Jcnt, Jsrc, LblM, LinM, 0)),
                    P2 = al_wrap((Pl + 2)),
                    E2 = case (al_wrap((P2 + 36)) < N) of
                        true -> al_wrap((P2 + 36));
                        false -> N
                    end,
                    Tail = case (P2 < N) of
                        true -> xa_be_a64_lh_vec_tail(V, P2, E2, nil);
                        false -> nil
                    end,
                    Xt = xa_be_a64_sb_find_free(0, Busy, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP),
                    case (Xt < 0) of
                        true ->
                            xa_be_a64_sb_assign(
                                al_cdr(Runs),
                                V,
                                N,
                                SegS,
                                Jcnt,
                                Jsrc,
                                LblM,
                                LinM,
                                CallUseM,
                                SingleRetP,
                                RawMvP,
                                SegUsed,
                                FirstM,
                                DropM
                            );
                        false ->
                            xa_be_a64_sb_assign(
                                al_cdr(Runs),
                                V,
                                N,
                                SegS,
                                Jcnt,
                                Jsrc,
                                LblM,
                                LinM,
                                CallUseM,
                                SingleRetP,
                                RawMvP,
                                (SegUsed bor al_wrap((1 bsl (Xt band 63)))),
                                al_put(FirstM, P0, Xt),
                                xa_be_a64_sb_mark_drops(al_cdr(Ps), Xt, DropM)
                            )
                    end
            end
    end.

%% Find end index of the maximal barrier-free segment starting at `seg-s`, crossing only unreferenced or cold-diamond labels.
% local
xa_be_a64_sb_seg_end(V, I, SegS, N, Jcnt, Jsrc, LblM, LinM) ->
    case (I >= N) of
        true -> al_wrap((I - 1));
        false -> case al_truthy(xa_be_a64_sb_barrier_p(al_at(V, I))) of
            true -> al_wrap((I - 1));
            false -> case ((I > SegS) andalso (al_car(al_at(V, I)) =:= lbl)) of
                true -> L = al_car(al_cdr(al_at(V, I))),
                Js = case maps:is_key(L, Jsrc) of
                    true -> maps:get(L, Jsrc, nil);
                    false -> nil
                end,
                case ((Js =:= nil orelse Js =:= []) orelse
                    (not al_null(xa_be_a64_cd_check_jumps(
                        V,
                        Js,
                        N,
                        SegS,
                        al_wrap((I - 1)),
                        al_wrap((I - 1)),
                        Jcnt,
                        Jsrc,
                        LblM,
                        LinM,
                        0,
                        0,
                        0
                    )))) of
                    true -> xa_be_a64_sb_seg_end(V, al_wrap((I + 1)), SegS, N, Jcnt, Jsrc, LblM, LinM);
                    false -> al_wrap((I - 1))
                end;
                false -> xa_be_a64_sb_seg_end(V, al_wrap((I + 1)), SegS, N, Jcnt, Jsrc, LblM, LinM)
            end
        end
    end.

%% Walk all call-free segments of `v[0..n)` (crossing verified cold negative-index diamonds) collecting `(first-m . drop-m)`.
% local
xa_be_a64_sb_walk(V, I, N, Jcnt, Jsrc, LblM, LinM, CallUseM, SingleRetP, RawMvP, FirstM, DropM) ->
    case (I >= N) of
        true -> al_cons(FirstM, DropM);
        false -> case al_truthy(xa_be_a64_sb_barrier_p(al_at(V, I))) of
            true -> xa_be_a64_sb_walk(
                V,
                al_wrap((I + 1)),
                N,
                Jcnt,
                Jsrc,
                LblM,
                LinM,
                CallUseM,
                SingleRetP,
                RawMvP,
                FirstM,
                DropM
            );
            false -> E = xa_be_a64_sb_seg_end(V, I, I, N, Jcnt, Jsrc, LblM, LinM),
            case (al_wrap((E - I)) < 3) of
                true ->
                    xa_be_a64_sb_walk(
                        V,
                        al_wrap((E + 1)),
                        N,
                        Jcnt,
                        Jsrc,
                        LblM,
                        LinM,
                        CallUseM,
                        SingleRetP,
                        RawMvP,
                        FirstM,
                        DropM
                    );
                false ->
                    Runs = xa_be_a64_sb_collect(V, I, E, N, LblM, LinM, CallUseM, SingleRetP, RawMvP, #{}, nil),
                    case (Runs =:= nil orelse Runs =:= []) of
                        true ->
                            xa_be_a64_sb_walk(
                                V,
                                al_wrap((E + 1)),
                                N,
                                Jcnt,
                                Jsrc,
                                LblM,
                                LinM,
                                CallUseM,
                                SingleRetP,
                                RawMvP,
                                FirstM,
                                DropM
                            );
                        false ->
                            As = xa_be_a64_sb_assign(
                                Runs,
                                V,
                                N,
                                I,
                                Jcnt,
                                Jsrc,
                                LblM,
                                LinM,
                                CallUseM,
                                SingleRetP,
                                RawMvP,
                                0,
                                FirstM,
                                DropM
                            ),
                            xa_be_a64_sb_walk(
                                V,
                                al_wrap((E + 1)),
                                N,
                                Jcnt,
                                Jsrc,
                                LblM,
                                LinM,
                                CallUseM,
                                SingleRetP,
                                RawMvP,
                                al_nth(0, As),
                                al_nth(1, As)
                            )
                    end
            end
        end
    end.

%% Emit rewritten IR from `v[0..n)` using `(first-m, drop-m)`.
% local
xa_be_a64_sb_emit(V, I, N, FirstM, DropM, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_at(V, I),
            case (maps:is_key(I, FirstM) andalso (al_wrap((I + 1)) < N)) of
                true -> Xt = maps:get(I, FirstM, nil),
                Nx = al_at(V, al_wrap((I + 1))),
                xa_be_a64_sb_emit(
                    V,
                    al_wrap((I + 2)),
                    N,
                    FirstM,
                    DropM,
                    [[al_car(Nx), al_nth(1, Nx), Xt, al_nth(3, Nx), al_nth(4, Nx)] | al_cons([al_car(Ins), Xt, al_nth(2, Ins), al_nth(3, Ins)], Acc)]
                );
                false -> case (maps:is_key(I, DropM) andalso (al_wrap((I + 1)) < N)) of
                    true -> Xt_1 = maps:get(I, DropM, nil),
                    Nx_1 = al_at(V, al_wrap((I + 1))),
                    xa_be_a64_sb_emit(
                        V,
                        al_wrap((I + 2)),
                        N,
                        FirstM,
                        DropM,
                        al_cons([al_car(Nx_1), al_nth(1, Nx_1), Xt_1, al_nth(3, Nx_1), al_nth(4, Nx_1)], Acc)
                    );
                    false -> xa_be_a64_sb_emit(V, al_wrap((I + 1)), N, FirstM, DropM, al_cons(Ins, Acc))
                end
            end
    end.

%% Intra-segment call-free base-offset hoisting across verified cold negative-index diamonds (100% veneer-safe & GC-safe).
xa_be_a64_pp_hoist_seg_base(Ir, LblM, LinM, CallUseM, SingleRetP, RawMvP) ->
    V = xa_air_list_to_vec(Ir),
    N = al_len(V),
    case (N < 6) of
        true -> Ir;
        false ->
            Ix = xa_be_a64_lh_index_pub(V, 0, N, #{}, #{}),
            Jsrc = xa_be_a64_cd_jsrc(V, 0, N, #{}),
            Rw = xa_be_a64_sb_walk(V, 0, N, al_cdr(Ix), Jsrc, LblM, LinM, CallUseM, SingleRetP, RawMvP, #{}, #{}),
            case (al_len(al_car(Rw)) =:= 0) of
                true -> Ir;
                false -> xa_be_a64_sb_emit(V, 0, N, al_car(Rw), al_cdr(Rw), nil)
            end
    end.

%% Selftest helper: run full `xa-be-a64-post-peep-ex` on synthetic IR with `safe-min = -128` and `fp-only = nil`.
% local
xa_be_a64_w2_pp(Ir) ->
    xa_be_a64_post_peep_ex(Ir, nil, true, nil, -128, nil).

%% Wave-2 Track B unit selftest part 1: left-shift cmp, gap-1 mul/mov/cset-add, tbz, zero-store, gap-1 ldp, rev-mov, prologue fold.
% local
xa_be_a64_wave2_selftest_a() ->
    ScOk = xa_be_a64_w2_pp(
        [
            [ubfm, 3, 1, 60, 59],
            ['cmp-r', 3, 2],
            [bcond, "lt", 10],
            [movz, 0, 1, 0],
            [ret],
            [lbl, 10],
            [movz, 0, 2, 0],
            [ret]
        ]
    ),
    ScMi = xa_be_a64_w2_pp(
        [
            [ubfm, 3, 1, 60, 59],
            ['cmp-r', 3, 2],
            [bcond, "mi", 10],
            [movz, 0, 1, 0],
            [ret],
            [lbl, 10],
            [movz, 0, 2, 0],
            [ret]
        ]
    ),
    ScLv = xa_be_a64_w2_pp(
        [
            [ubfm, 3, 1, 60, 59],
            ['cmp-r', 3, 2],
            [bcond, "lt", 10],
            [movz, 0, 1, 0],
            [ret],
            [lbl, 10],
            ['mov-rr', 0, 3],
            [ret]
        ]
    ),
    ScCs = xa_be_a64_w2_pp([[ubfm, 3, 1, 60, 59], ['cmp-r', 3, 2], [csel, 0, 3, 2, "lt"], [ret]]),
    MgOk = xa_be_a64_w2_pp([[mul, 3, 1, 2], ['ldr-x', 6, 7, 8], ['sub-r', 0, 6, 3], [ret]]),
    MgHz = xa_be_a64_w2_pp([[mul, 3, 1, 2], ['ldr-x', 1, 7, 8], ['sub-r', 0, 6, 3], [ret]]),
    MvOk = xa_be_a64_w2_pp([['mov-rr', 3, 4], [movz, 9, 5, 0], ['str-rx', 9, 3, 5, 0], [movz, 0, 0, 0], [ret]]),
    CaOk = xa_be_a64_w2_pp(
        [
            ['adds-r', 0, 0, 9],
            [cset, 9, "cs"],
            ['add-r', 8, 8, 10],
            ['add-r', 8, 8, 9],
            ['add-r', 0, 0, 8],
            [ret]
        ]
    ),
    TbOk = xa_be_a64_w2_pp([['and-bm', 3, 1, 63, 0], [cbz, 3, 10], [movz, 0, 1, 0], [ret], [lbl, 10], [movz, 0, 2, 0], [ret]]),
    TbLv = xa_be_a64_w2_pp([['and-bm', 3, 1, 63, 0], [cbz, 3, 10], [movz, 0, 1, 0], [ret], [lbl, 10], ['mov-rr', 0, 3], [ret]]),
    ZsOk = xa_be_a64_w2_pp([[movz, 3, 0, 0], ['str-w', 3, 1, 4], [movz, 0, 0, 0], [ret]]),
    ZsHz = xa_be_a64_w2_pp([[movz, 3, 0, 0], ['str-x', 3, 3, 8], [movz, 0, 0, 0], [ret]]),
    GlOk = xa_be_a64_pp_re_pair([['ldr-x', 1, 3, 0], [movz, 5, 7, 0], ['ldr-x', 2, 3, 8], [ret]], nil, -128),
    GlMk = xa_be_a64_pp_re_pair([['ldr-x', 1, 3, 0], [movk, 3, 1, 16], ['ldr-x', 2, 3, 8], [ret]], nil, -128),
    GlEq = xa_be_a64_pp_re_pair([['ldr-x', 1, 3, 0], [movz, 5, 7, 0], ['ldr-x', 1, 3, 8], [ret]], nil, -128),
    GlLr = xa_be_a64_pp_re_pair(
        [['ldr-x', 1, 30, 0], ['add-i', 30, 30, 8], ['ldr-x', 2, 30, 8], [ret]],
        nil,
        -128
    ),
    GsSp = xa_be_a64_pp_re_pair(
        [['str-x', 1, 31, 0], ['ldur-x', 2, 29, -32], ['str-x', 2, 31, 8], [ret]],
        nil,
        -128
    ),
    RmOk = xa_be_a64_pp_clean_rev_mov([['mov-rr', 1, 2], ['mov-rr', 2, 1], ['mov-rr', 3, 3], [ret]]),
    DfOk = xa_be_a64_pp_fold_dead_fp_st(
        [
            ['stp-pre', 29, 30, 31, -2],
            ['mov-rr', 29, 31],
            ['stp-off', 16, 19, 29, -6],
            ['stur-x', 0, 29, -48],
            [ret]
        ],
        -128
    ),
    DfAc = xa_be_a64_pp_fold_dead_fp_st(
        [
            ['stp-pre', 29, 30, 31, -2],
            ['mov-rr', 29, 31],
            [bl, "rt_b_vec_ref"],
            ['stp-off', 16, 2, 29, -4],
            ['stur-x', 3, 29, -32],
            [ret]
        ],
        -128
    ),
    DfUa = xa_be_a64_pp_fold_dead_fp_st(
        [
            ['stp-pre', 29, 30, 31, -2],
            ['mov-rr', 29, 31],
            ['stp-off', 16, 19, 29, -6],
            ['stur-x', 5, 29, -44],
            ['stur-x', 0, 29, -48],
            [ret]
        ],
        -128
    ),
    FpSp = xa_be_a64_pp_fwd_fp_reloads(
        [[lbl, "f"], ['stur-x', 1, 29, -32], ['str-x', 2, 31, 0], ['ldur-x', 3, 29, -32], [ret]],
        -128
    ),
    FpSp2 = xa_be_a64_pp_fwd_fp_reloads(
        [[lbl, "f"], ['stur-x', 1, 29, -32], ['stp-off', 2, 4, 31, 0], ['ldur-x', 3, 29, -32], [ret]],
        -128
    ),
    FpUa = xa_be_a64_pp_fwd_fp_reloads(
        [[lbl, "f"], ['stur-x', 1, 29, -32], ['stur-x', 2, 29, -28], ['ldur-x', 3, 29, -32], [ret]],
        -128
    ),
    case al_truthy(xa_be_a64_ir_has_op_p(ScOk, 'cmp-r-lsl')) of
        true ->
            case (not al_truthy(xa_be_a64_ir_has_op_p(ScMi, 'cmp-r-lsl'))) of
                true ->
                    case (not al_truthy(xa_be_a64_ir_has_op_p(ScLv, 'cmp-r-lsl'))) of
                        true ->
                            case (not al_truthy(xa_be_a64_ir_has_op_p(ScCs, 'cmp-r-lsl'))) of
                                true ->
                                    case al_truthy(xa_be_a64_ir_has_op_p(MgOk, msub)) of
                                        true ->
                                            case (not al_truthy(xa_be_a64_ir_has_op_p(MgHz, msub))) of
                                                true ->
                                                    case al_truthy(xa_be_a64_ir_has_exact_op_p(MvOk, ['str-rx', 9, 4, 5, 0])) of
                                                        true ->
                                                            case al_truthy(xa_be_a64_ir_has_exact_op_p(CaOk, [csinc, 8, 8, 8, "cc"])) of
                                                                true ->
                                                                    case al_truthy(xa_be_a64_ir_has_exact_op_p(TbOk, [tbz, 1, 1, 10])) of
                                                                        true ->
                                                                            case (not al_truthy(xa_be_a64_ir_has_op_p(TbLv, tbz))) of
                                                                                true ->
                                                                                    case al_truthy(xa_be_a64_ir_has_exact_op_p(ZsOk, ['str-w', 31, 1, 4])) of
                                                                                        true ->
                                                                                            case (not al_truthy(xa_be_a64_ir_has_exact_op_p(ZsHz, ['str-x', 31, 3, 8]))) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_be_a64_ir_has_exact_op_p(GlOk, ['ldp-off', 1, 2, 3, 0])) of
                                                                                                        true ->
                                                                                                            case (not al_truthy(xa_be_a64_ir_has_op_p(GlMk, 'ldp-off'))) of
                                                                                                                true ->
                                                                                                                    case (not al_truthy(xa_be_a64_ir_has_op_p(GlEq, 'ldp-off'))) of
                                                                                                                        true ->
                                                                                                                            case (not al_truthy(xa_be_a64_ir_has_op_p(GlLr, 'ldp-off'))) of
                                                                                                                                true ->
                                                                                                                                    case (not al_truthy(xa_be_a64_ir_has_op_p(GsSp, 'stp-off'))) of
                                                                                                                                        true ->
                                                                                                                                            case (RmOk =:= [['mov-rr', 1, 2], [ret]]) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(xa_be_a64_ir_has_exact_op_p(DfOk, ['stp-off', 0, 19, 29, -6])) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(xa_be_a64_ir_has_exact_op_p(DfAc, ['stp-off', 16, 2, 29, -4])) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_truthy(xa_be_a64_ir_has_exact_op_p(DfUa, ['stp-off', 16, 19, 29, -6])) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(xa_be_a64_ir_has_exact_op_p(FpSp, ['ldur-x', 3, 29, -32])) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_truthy(xa_be_a64_ir_has_exact_op_p(FpSp2, ['ldur-x', 3, 29, -32])) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            xa_be_a64_ir_has_exact_op_p(FpUa, ['ldur-x', 3, 29, -32]);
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

%% Wave-2 Track B unit selftest part 2: cold-diamond segment and loop base hoisting (positive + hostile-negative).
% local
xa_be_a64_wave2_selftest_b() ->
    SbOk = xa_be_a64_w2_pp(
        [
            ['add-i', 16, 0, 11],
            ['ldr-rx', 2, 16, 3, 0],
            [cbz, 2, 20],
            [lbl, 10],
            ['add-i', 16, 0, 11],
            ['ldr-rx', 4, 16, 5, 0],
            ['add-r', 0, 2, 4],
            [ret],
            [lbl, 20],
            ['add-r', 2, 2, 6],
            [cbnz, 2, 10],
            [b, 30],
            [lbl, 30],
            [movz, 0, 0, 0],
            [ret]
        ]
    ),
    SbSk = xa_be_a64_w2_pp(
        [
            [cbz, 1, 10],
            ['add-i', 16, 0, 11],
            ['ldr-rx', 2, 16, 3, 0],
            [lbl, 10],
            ['add-i', 16, 0, 11],
            ['ldr-rx', 4, 16, 5, 0],
            ['add-r', 0, 2, 4],
            [ret]
        ]
    ),
    SbWb = xa_be_a64_w2_pp(
        [
            ['add-i', 16, 0, 11],
            ['ldr-rx', 2, 16, 3, 0],
            [cbz, 2, 20],
            [lbl, 10],
            ['add-i', 16, 0, 11],
            ['ldr-rx', 4, 16, 5, 0],
            ['add-r', 0, 2, 4],
            [ret],
            [lbl, 20],
            ['add-i', 0, 0, 8],
            [b, 10]
        ]
    ),
    SbFp = xa_be_a64_w2_pp(
        [
            ['add-i', 16, 0, 11],
            ['ldr-rd', 16, 16, 3, 0],
            ['add-i', 16, 0, 11],
            ['ldr-rd', 17, 16, 5, 0],
            ['mov-rr', 0, 16],
            [ret]
        ]
    ),
    LhCd = xa_be_a64_w2_pp(
        [
            [movz, 9, 0, 0],
            [lbl, 1],
            ['cmp-r', 9, 3],
            [bcond, "cs", 20],
            [lbl, 11],
            ['add-i', 16, 0, 11],
            ['ldr-rx', 2, 16, 9, 0],
            ['add-r', 4, 4, 2],
            ['add-i', 9, 9, 1],
            ['cmp-i', 9, 100],
            [bcond, "lt", 1],
            ['mov-rr', 0, 4],
            [ret],
            [lbl, 20],
            ['add-r', 9, 9, 3],
            ['cmp-r', 9, 3],
            [bcond, "lo", 11],
            [bl, "rt_prim_oob"],
            [brk, 0]
        ]
    ),
    case (not al_truthy(xa_be_a64_ir_has_exact_op_p(SbOk, ['add-i', 16, 0, 11]))) of
        true ->
            case al_truthy(xa_be_a64_ir_has_exact_op_p(SbSk, ['add-i', 16, 0, 11])) of
                true ->
                    case al_truthy(xa_be_a64_ir_has_exact_op_p(SbWb, ['add-i', 16, 0, 11])) of
                        true ->
                            case al_truthy(xa_be_a64_ir_has_exact_op_p(SbFp, ['add-i', 16, 0, 11])) of
                                true ->
                                    (not al_truthy(xa_be_a64_ir_has_exact_op_p(LhCd, ['add-i', 16, 0, 11])));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Run both parts of the Wave-2 Track B AArch64 unit selftest.
xa_be_a64_wave2_selftest() ->
    case al_truthy(xa_be_a64_wave2_selftest_a()) of
        true ->
            xa_be_a64_wave2_selftest_b();
        false -> nil
    end.

%% Emit AArch64 VP8 32-bit big-endian bool refill (`rev w0, w0`) into MSB-aligned (x24=val, x26=bits, x23=src_p, x22=s_lim).
% local
xa_r5a_vp8_refill(Minb, Leof, Lbl, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons(['cmp-i', 26, Minb], _Th1),
    _Th3 = al_cons([bcond, "ge", Lbl], _Th2),
    _Th4 = al_cons(['cmp-r', 23, 22], _Th3),
    _Th5 = al_cons([bcond, "hi", Leof], _Th4),
    _Th6 = al_cons(['ldr-w', 0, 23, 0], _Th5),
    _Th7 = al_cons(['raw-u32', 1522534400], _Th6),
    _Th8 = al_cons([movz, 1, 24, 0], _Th7),
    _Th9 = al_cons(['sub-r', 1, 1, 26], _Th8),
    _Th10 = al_cons([lslv, 0, 0, 1], _Th9),
    _Th11 = al_cons(['orr-r', 24, 24, 0], _Th10),
    _Th12 = al_cons(['add-i', 26, 26, 32], _Th11),
    _Th13 = al_cons(['add-i', 23, 23, 4], _Th12),
    al_cons([lbl, Lbl], _Th13).

%% Emit single-branch ARMv8 VP8 bool bit decode using 1-cycle `clz w1, w25` (zero stack LUTs!).
%% Input: x0=prob (1..255); jumps to lzero on bit=0, falls through on bit=1. Clobbers x0, x1.
% local
xa_r5a_vp8_bit_j0(Lzero, Lone, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([mul, 0, 0, 25], _Th1),
    _Th3 = al_cons([ubfm, 0, 0, 8, 63], _Th2),
    _Th4 = al_cons([ubfm, 1, 24, 56, 63], _Th3),
    _Th5 = al_cons(['cmp-r', 1, 0], _Th4),
    _Th6 = al_cons([bcond, "hi", Lone], _Th5),
    _Th7 = al_cons(['add-i', 25, 0, 1], _Th6),
    _Th8 = al_cons(['raw-u32', 1522537249], _Th7),
    _Th9 = al_cons(['sub-i', 1, 1, 24], _Th8),
    _Th10 = al_cons([lslv, 25, 25, 1], _Th9),
    _Th11 = al_cons(['sub-i', 25, 25, 1], _Th10),
    _Th12 = al_cons([lslv, 24, 24, 1], _Th11),
    _Th13 = al_cons(['sub-r', 26, 26, 1], _Th12),
    _Th14 = al_cons([b, Lzero], _Th13),
    _Th15 = al_cons([lbl, Lone], _Th14),
    _Th16 = al_cons(['sub-r', 25, 25, 0], _Th15),
    _Th17 = al_cons(['add-i', 0, 0, 1], _Th16),
    _Th18 = al_cons([ubfm, 0, 0, 8, 7], _Th17),
    _Th19 = al_cons(['sub-r', 24, 24, 0], _Th18),
    _Th20 = al_cons(['raw-u32', 1522537249], _Th19),
    _Th21 = al_cons(['sub-i', 1, 1, 24], _Th20),
    _Th22 = al_cons([lslv, 25, 25, 1], _Th21),
    _Th23 = al_cons(['sub-i', 25, 25, 1], _Th22),
    _Th24 = al_cons([lslv, 24, 24, 1], _Th23),
    al_cons(['sub-r', 26, 26, 1], _Th24).

%% Emit AArch64 whole-row VP8 Partition 0 intra-mode bool decoder `.Lr5a_vp8_p0` (`rt_r5_vp8_lpf_hw` bits16..19 == 9).
%% Entry: x0=0x90000|(send<<20), x1=v8tab, x2=s_base, x3=p0_off. Writes meta[mb_w*20] into v8tab[1456..], atomic top commit!
xa_r5a_vp8_p0_row_onto(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".Lr5a_vp8_p0"], _Th1),
    _Th3 = al_cons(['sub-i', 31, 31, 144], _Th2),
    _Th4 = al_cons(['str-x', 19, 31, 64], _Th3),
    _Th5 = al_cons(['str-x', 20, 31, 72], _Th4),
    _Th6 = al_cons(['str-x', 21, 31, 80], _Th5),
    _Th7 = al_cons(['str-x', 22, 31, 88], _Th6),
    _Th8 = al_cons(['str-x', 23, 31, 96], _Th7),
    _Th9 = al_cons(['str-x', 24, 31, 104], _Th8),
    _Th10 = al_cons(['str-x', 25, 31, 112], _Th9),
    _Th11 = al_cons(['str-x', 26, 31, 120], _Th10),
    _Th12 = al_cons(['str-x', 27, 31, 128], _Th11),
    _Th13 = al_cons(['mov-rr', 19, 1], _Th12),
    _Th14 = al_cons(['add-r', 20, 1, 3], _Th13),
    _Th15 = al_cons(['str-x', 2, 31, 0], _Th14),
    _Th16 = al_cons([ubfm, 0, 0, 20, 63], _Th15),
    _Th17 = al_cons(['add-r', 22, 2, 0], _Th16),
    _Th18 = al_cons(['sub-i', 22, 22, 4], _Th17),
    _Th19 = al_cons(['ldr-x', 23, 20, 0], _Th18),
    _Th20 = al_cons(['add-r', 23, 23, 2], _Th19),
    _Th21 = al_cons(['ldr-x', 24, 20, 8], _Th20),
    _Th22 = al_cons(['ldr-x', 25, 20, 16], _Th21),
    _Th23 = al_cons(['sub-i', 25, 25, 1], _Th22),
    _Th24 = al_cons(['ldr-x', 26, 20, 24], _Th23),
    _Th25 = al_cons([movn, 1, 6, 0], _Th24),
    _Th26 = al_cons(['cmp-r', 26, 1], _Th25),
    _Th27 = al_cons([bcond, "ge", ".Lr5ap_shi"], _Th26),
    _Th28 = al_cons([movz, 24, 0, 0], _Th27),
    _Th29 = al_cons([b, ".Lr5ap_shd"], _Th28),
    _Th30 = al_cons([lbl, ".Lr5ap_shi"], _Th29),
    _Th31 = al_cons([movz, 1, 56, 0], _Th30),
    _Th32 = al_cons(['sub-r', 1, 1, 26], _Th31),
    _Th33 = al_cons([lslv, 24, 24, 1], _Th32),
    _Th34 = al_cons([lbl, ".Lr5ap_shd"], _Th33),
    _Th35 = al_cons(['str-x', 23, 31, 24], _Th34),
    _Th36 = al_cons(['str-x', 24, 31, 32], _Th35),
    _Th37 = al_cons(['str-x', 25, 31, 40], _Th36),
    _Th38 = al_cons(['str-x', 26, 31, 48], _Th37),
    _Th39 = al_cons(['ldr-x', 27, 20, 32], _Th38),
    _Th40 = al_cons(['ldr-x', 0, 20, 40], _Th39),
    _Th41 = al_cons(['str-x', 0, 31, 8], _Th40),
    _Th42 = al_cons(['str-w', 31, 31, 60], _Th41),
    _Th43 = al_cons(['str-x', 31, 31, 16], _Th42),
    _Th44 = al_cons(['add-i', 21, 19, 1456], _Th43),
    _Th45 = al_cons([lbl, ".Lr5ap_mlp"], _Th44),
    _Th46 = al_cons(['ldr-x', 0, 31, 16], _Th45),
    _Th47 = al_cons(['ldr-x', 1, 31, 8], _Th46),
    _Th48 = al_cons(['cmp-r', 0, 1], _Th47),
    _Th49 = al_cons([bcond, "hs", ".Lr5ap_ok"], _Th48),
    _Th50 = al_cons(['add-i', 6, 20, 984], _Th49),
    _Th51 = al_cons(['ldr-rw', 7, 6, 0, 1], _Th50),
    _Th52 = al_cons(['str-w', 7, 31, 56], _Th51),
    _Th53 = xa_r5a_vp8_refill(21, ".Lr5ap_eof", ".Lr5ap_rfa", _Th52),
    _Th54 = al_cons([movz, 2, 0, 0], _Th53),
    _Th55 = al_cons([ubfm, 0, 27, 0, 0], _Th54),
    _Th56 = al_cons([cbz, 0, ".Lr5ap_segd"], _Th55),
    _Th57 = al_cons([ubfm, 0, 27, 16, 23], _Th56),
    _Th58 = xa_r5a_vp8_bit_j0(".Lr5ap_sega", ".Lr5ap_psg", _Th57),
    _Th59 = al_cons([ubfm, 0, 27, 32, 39], _Th58),
    _Th60 = al_cons([b, ".Lr5ap_segb"], _Th59),
    _Th61 = al_cons([lbl, ".Lr5ap_sega"], _Th60),
    _Th62 = al_cons([ubfm, 0, 27, 24, 31], _Th61),
    _Th63 = xa_r5a_vp8_bit_j0(".Lr5ap_sga", ".Lr5ap_psa", _Th62),
    _Th64 = al_cons([movz, 2, 1, 0], _Th63),
    _Th65 = al_cons([b, ".Lr5ap_segd"], _Th64),
    _Th66 = al_cons([lbl, ".Lr5ap_sga"], _Th65),
    _Th67 = al_cons([movz, 2, 0, 0], _Th66),
    _Th68 = al_cons([b, ".Lr5ap_segd"], _Th67),
    _Th69 = al_cons([lbl, ".Lr5ap_segb"], _Th68),
    _Th70 = xa_r5a_vp8_bit_j0(".Lr5ap_sgb", ".Lr5ap_psb", _Th69),
    _Th71 = al_cons([movz, 2, 3, 0], _Th70),
    _Th72 = al_cons([b, ".Lr5ap_segd"], _Th71),
    _Th73 = al_cons([lbl, ".Lr5ap_sgb"], _Th72),
    _Th74 = al_cons([movz, 2, 2, 0], _Th73),
    _Th75 = al_cons([lbl, ".Lr5ap_segd"], _Th74),
    _Th76 = al_cons(['str-b', 2, 21, 0], _Th75),
    _Th77 = al_cons([movz, 2, 0, 0], _Th76),
    _Th78 = al_cons([ubfm, 0, 27, 1, 1], _Th77),
    _Th79 = al_cons([cbz, 0, ".Lr5ap_skd"], _Th78),
    _Th80 = al_cons([ubfm, 0, 27, 8, 15], _Th79),
    _Th81 = xa_r5a_vp8_bit_j0(".Lr5ap_skz", ".Lr5ap_psk", _Th80),
    _Th82 = al_cons([movz, 2, 1, 0], _Th81),
    _Th83 = al_cons([b, ".Lr5ap_skd"], _Th82),
    _Th84 = al_cons([lbl, ".Lr5ap_skz"], _Th83),
    _Th85 = al_cons([movz, 2, 0, 0], _Th84),
    _Th86 = al_cons([lbl, ".Lr5ap_skd"], _Th85),
    _Th87 = al_cons(['str-b', 2, 21, 1], _Th86),
    _Th88 = xa_r5a_vp8_refill(21, ".Lr5ap_eof", ".Lr5ap_rfy", _Th87),
    _Th89 = al_cons([movz, 0, 145, 0], _Th88),
    _Th90 = xa_r5a_vp8_bit_j0(".Lr5ap_i4", ".Lr5ap_pym", _Th89),
    _Th91 = al_cons(['str-b', 31, 21, 2], _Th90),
    _Th92 = al_cons([movz, 0, 156, 0], _Th91),
    _Th93 = xa_r5a_vp8_bit_j0(".Lr5ap_yma", ".Lr5ap_pya", _Th92),
    _Th94 = al_cons([movz, 0, 128, 0], _Th93),
    _Th95 = al_cons([b, ".Lr5ap_ymb"], _Th94),
    _Th96 = al_cons([lbl, ".Lr5ap_yma"], _Th95),
    _Th97 = al_cons([movz, 0, 163, 0], _Th96),
    _Th98 = xa_r5a_vp8_bit_j0(".Lr5ap_ymz", ".Lr5ap_pyb", _Th97),
    _Th99 = al_cons([movz, 2, 2, 0], _Th98),
    _Th100 = al_cons([b, ".Lr5ap_ymst"], _Th99),
    _Th101 = al_cons([lbl, ".Lr5ap_ymz"], _Th100),
    _Th102 = al_cons([movz, 2, 0, 0], _Th101),
    _Th103 = al_cons([b, ".Lr5ap_ymst"], _Th102),
    _Th104 = al_cons([lbl, ".Lr5ap_ymb"], _Th103),
    _Th105 = xa_r5a_vp8_bit_j0(".Lr5ap_ymc", ".Lr5ap_pyc", _Th104),
    _Th106 = al_cons([movz, 2, 1, 0], _Th105),
    _Th107 = al_cons([b, ".Lr5ap_ymst"], _Th106),
    _Th108 = al_cons([lbl, ".Lr5ap_ymc"], _Th107),
    _Th109 = al_cons([movz, 2, 3, 0], _Th108),
    _Th110 = al_cons([lbl, ".Lr5ap_ymst"], _Th109),
    _Th111 = al_cons(['str-b', 2, 21, 4], _Th110),
    _Th112 = al_cons(['orr-r-lsl', 2, 2, 2, 8], _Th111),
    _Th113 = al_cons(['orr-r-lsl', 2, 2, 2, 16], _Th112),
    _Th114 = al_cons(['str-w', 2, 31, 60], _Th113),
    _Th115 = al_cons([b, ".Lr5ap_uv"], _Th114),
    _Th116 = al_cons([lbl, ".Lr5ap_i4"], _Th115),
    _Th117 = al_cons([movz, 0, 1, 0], _Th116),
    _Th118 = al_cons(['str-b', 0, 21, 2], _Th117),
    _Th119 = al_cons([movz, 8, 0, 0], _Th118),
    _Th120 = al_cons([lbl, ".Lr5ap_blp"], _Th119),
    _Th121 = al_cons(['cmp-i', 8, 16], _Th120),
    _Th122 = al_cons([bcond, "hs", ".Lr5ap_uv"], _Th121),
    _Th123 = al_cons([ubfm, 0, 8, 0, 1], _Th122),
    _Th124 = al_cons(['add-i', 6, 31, 56], _Th123),
    _Th125 = al_cons(['ldr-rb', 7, 6, 0, 0], _Th124),
    _Th126 = al_cons([cbnz, 0, ".Lr5ap_lmok"], _Th125),
    _Th127 = al_cons([ubfm, 1, 8, 2, 3], _Th126),
    _Th128 = al_cons(['add-i', 6, 31, 60], _Th127),
    _Th129 = al_cons(['ldr-rb', 9, 6, 1, 0], _Th128),
    _Th130 = al_cons([lbl, ".Lr5ap_lmok"], _Th129),
    _Th131 = al_cons(['add-r-lsl', 0, 7, 7, 2], _Th130),
    _Th132 = al_cons(['add-r', 0, 0, 0], _Th131),
    _Th133 = al_cons(['add-r', 0, 0, 9], _Th132),
    _Th134 = al_cons(['add-r-lsl', 7, 0, 0, 3], _Th133),
    _Th135 = al_cons(['add-r', 7, 7, 20], _Th134),
    _Th136 = al_cons(['add-i', 7, 7, 64], _Th135),
    _Th137 = xa_r5a_vp8_refill(8, ".Lr5ap_eof", ".Lr5ap_rf0", _Th136),
    _Th138 = al_cons(['ldr-b', 0, 7, 0], _Th137),
    _Th139 = xa_r5a_vp8_bit_j0(".Lr5ap_bmdc", ".Lr5ap_pb0", _Th138),
    _Th140 = al_cons([movz, 10, 1, 0], _Th139),
    _Th141 = al_cons([lbl, ".Lr5ap_tlp"], _Th140),
    _Th142 = xa_r5a_vp8_refill(8, ".Lr5ap_eof", ".Lr5ap_rfb", _Th141),
    _Th143 = al_cons(['ldr-rb', 0, 7, 10, 0], _Th142),
    _Th144 = xa_r5a_vp8_bit_j0(".Lr5ap_bmz", ".Lr5ap_bmo", _Th143),
    _Th145 = al_cons(['add-i', 6, 20, 965], _Th144),
    _Th146 = al_cons(['add-r-lsl', 6, 6, 10, 1], _Th145),
    _Th147 = al_cons(['ldr-b', 10, 6, 0], _Th146),
    _Th148 = al_cons([b, ".Lr5ap_bmg"], _Th147),
    _Th149 = al_cons([lbl, ".Lr5ap_bmz"], _Th148),
    _Th150 = al_cons(['add-i', 6, 20, 964], _Th149),
    _Th151 = al_cons(['add-r-lsl', 6, 6, 10, 1], _Th150),
    _Th152 = al_cons(['ldr-b', 10, 6, 0], _Th151),
    _Th153 = al_cons([lbl, ".Lr5ap_bmg"], _Th152),
    _Th154 = al_cons([sbfm, 10, 10, 0, 7], _Th153),
    _Th155 = al_cons(['cmp-i', 10, 0], _Th154),
    _Th156 = al_cons([bcond, "gt", ".Lr5ap_tlp"], _Th155),
    _Th157 = al_cons(['sub-r', 9, 31, 10], _Th156),
    _Th158 = al_cons([b, ".Lr5ap_bmst"], _Th157),
    _Th159 = al_cons([lbl, ".Lr5ap_bmdc"], _Th158),
    _Th160 = al_cons([movz, 9, 0, 0], _Th159),
    _Th161 = al_cons([lbl, ".Lr5ap_bmst"], _Th160),
    _Th162 = al_cons(['add-i', 6, 21, 4], _Th161),
    _Th163 = al_cons(['str-rb', 9, 6, 8, 0], _Th162),
    _Th164 = al_cons([ubfm, 0, 8, 0, 1], _Th163),
    _Th165 = al_cons(['add-i', 6, 31, 56], _Th164),
    _Th166 = al_cons(['str-rb', 9, 6, 0, 0], _Th165),
    _Th167 = al_cons(['cmp-i', 0, 3], _Th166),
    _Th168 = al_cons([bcond, "ne", ".Lr5ap_bnx"], _Th167),
    _Th169 = al_cons([ubfm, 1, 8, 2, 3], _Th168),
    _Th170 = al_cons(['add-i', 6, 31, 60], _Th169),
    _Th171 = al_cons(['str-rb', 9, 6, 1, 0], _Th170),
    _Th172 = al_cons([lbl, ".Lr5ap_bnx"], _Th171),
    _Th173 = al_cons(['add-i', 8, 8, 1], _Th172),
    _Th174 = al_cons([b, ".Lr5ap_blp"], _Th173),
    _Th175 = al_cons([lbl, ".Lr5ap_uv"], _Th174),
    _Th176 = xa_r5a_vp8_refill(21, ".Lr5ap_eof", ".Lr5ap_rfc", _Th175),
    _Th177 = al_cons([movz, 0, 142, 0], _Th176),
    _Th178 = xa_r5a_vp8_bit_j0(".Lr5ap_uvz", ".Lr5ap_pua", _Th177),
    _Th179 = al_cons([movz, 0, 114, 0], _Th178),
    _Th180 = xa_r5a_vp8_bit_j0(".Lr5ap_uvv", ".Lr5ap_pub", _Th179),
    _Th181 = al_cons([movz, 0, 183, 0], _Th180),
    _Th182 = xa_r5a_vp8_bit_j0(".Lr5ap_uvh", ".Lr5ap_puc", _Th181),
    _Th183 = al_cons([movz, 2, 1, 0], _Th182),
    _Th184 = al_cons([b, ".Lr5ap_uvst"], _Th183),
    _Th185 = al_cons([lbl, ".Lr5ap_uvz"], _Th184),
    _Th186 = al_cons([movz, 2, 0, 0], _Th185),
    _Th187 = al_cons([b, ".Lr5ap_uvst"], _Th186),
    _Th188 = al_cons([lbl, ".Lr5ap_uvv"], _Th187),
    _Th189 = al_cons([movz, 2, 2, 0], _Th188),
    _Th190 = al_cons([b, ".Lr5ap_uvst"], _Th189),
    _Th191 = al_cons([lbl, ".Lr5ap_uvh"], _Th190),
    _Th192 = al_cons([movz, 2, 3, 0], _Th191),
    _Th193 = al_cons([lbl, ".Lr5ap_uvst"], _Th192),
    _Th194 = al_cons(['str-b', 2, 21, 3], _Th193),
    _Th195 = al_cons(['add-i', 21, 21, 20], _Th194),
    _Th196 = al_cons(['ldr-x', 0, 31, 16], _Th195),
    _Th197 = al_cons(['add-i', 0, 0, 1], _Th196),
    _Th198 = al_cons(['str-x', 0, 31, 16], _Th197),
    _Th199 = al_cons([b, ".Lr5ap_mlp"], _Th198),
    _Th200 = al_cons([lbl, ".Lr5ap_eof"], _Th199),
    _Th201 = al_cons(['ldr-x', 23, 31, 24], _Th200),
    _Th202 = al_cons(['ldr-x', 24, 31, 32], _Th201),
    _Th203 = al_cons(['ldr-x', 25, 31, 40], _Th202),
    _Th204 = al_cons(['ldr-x', 26, 31, 48], _Th203),
    _Th205 = al_cons([movz, 7, 2, 0], _Th204),
    _Th206 = al_cons([b, ".Lr5ap_fin"], _Th205),
    _Th207 = al_cons([lbl, ".Lr5ap_ok"], _Th206),
    _Th208 = al_cons([movz, 0, 0, 0], _Th207),
    _Th209 = al_cons(['ldr-x', 1, 31, 8], _Th208),
    _Th210 = al_cons(['add-i', 6, 19, 1456], _Th209),
    _Th211 = al_cons(['add-i', 8, 20, 984], _Th210),
    _Th212 = al_cons([lbl, ".Lr5ap_cmtlp"], _Th211),
    _Th213 = al_cons(['cmp-r', 0, 1], _Th212),
    _Th214 = al_cons([bcond, "hs", ".Lr5ap_cmtdn"], _Th213),
    _Th215 = al_cons(['ldr-b', 2, 6, 2], _Th214),
    _Th216 = al_cons([cbnz, 2, ".Lr5ap_cmti"], _Th215),
    _Th217 = al_cons(['ldr-b', 2, 6, 4], _Th216),
    _Th218 = al_cons(['orr-r-lsl', 2, 2, 2, 8], _Th217),
    _Th219 = al_cons(['orr-r-lsl', 2, 2, 2, 16], _Th218),
    _Th220 = al_cons([b, ".Lr5ap_cmtst"], _Th219),
    _Th221 = al_cons([lbl, ".Lr5ap_cmti"], _Th220),
    _Th222 = al_cons(['ldr-w', 2, 6, 16], _Th221),
    _Th223 = al_cons([lbl, ".Lr5ap_cmtst"], _Th222),
    _Th224 = al_cons(['str-w', 2, 8, 0], _Th223),
    _Th225 = al_cons(['add-i', 6, 6, 20], _Th224),
    _Th226 = al_cons(['add-i', 8, 8, 4], _Th225),
    _Th227 = al_cons(['add-i', 0, 0, 1], _Th226),
    _Th228 = al_cons([b, ".Lr5ap_cmtlp"], _Th227),
    _Th229 = al_cons([lbl, ".Lr5ap_cmtdn"], _Th228),
    _Th230 = al_cons([movz, 7, 1, 0], _Th229),
    _Th231 = al_cons([lbl, ".Lr5ap_fin"], _Th230),
    _Th232 = al_cons([movn, 1, 6, 0], _Th231),
    _Th233 = al_cons(['cmp-r', 26, 1], _Th232),
    _Th234 = al_cons([bcond, "ge", ".Lr5ap_sho"], _Th233),
    _Th235 = al_cons([movz, 24, 0, 0], _Th234),
    _Th236 = al_cons([b, ".Lr5ap_shod"], _Th235),
    _Th237 = al_cons([lbl, ".Lr5ap_sho"], _Th236),
    _Th238 = al_cons([movz, 1, 56, 0], _Th237),
    _Th239 = al_cons(['sub-r', 1, 1, 26], _Th238),
    _Th240 = al_cons([lsrv, 24, 24, 1], _Th239),
    _Th241 = al_cons([lbl, ".Lr5ap_shod"], _Th240),
    _Th242 = al_cons(['ldr-x', 2, 31, 0], _Th241),
    _Th243 = al_cons(['sub-r', 23, 23, 2], _Th242),
    _Th244 = al_cons(['add-i', 25, 25, 1], _Th243),
    _Th245 = al_cons(['str-x', 23, 20, 0], _Th244),
    _Th246 = al_cons(['str-x', 24, 20, 8], _Th245),
    _Th247 = al_cons(['str-x', 25, 20, 16], _Th246),
    _Th248 = al_cons(['str-x', 26, 20, 24], _Th247),
    _Th249 = al_cons(['str-x', 7, 20, 56], _Th248),
    _Th250 = al_cons(['ldr-x', 19, 31, 64], _Th249),
    _Th251 = al_cons(['ldr-x', 20, 31, 72], _Th250),
    _Th252 = al_cons(['ldr-x', 21, 31, 80], _Th251),
    _Th253 = al_cons(['ldr-x', 22, 31, 88], _Th252),
    _Th254 = al_cons(['ldr-x', 23, 31, 96], _Th253),
    _Th255 = al_cons(['ldr-x', 24, 31, 104], _Th254),
    _Th256 = al_cons(['ldr-x', 25, 31, 112], _Th255),
    _Th257 = al_cons(['ldr-x', 26, 31, 120], _Th256),
    _Th258 = al_cons(['ldr-x', 27, 31, 128], _Th257),
    _Th259 = al_cons(['add-i', 31, 31, 144], _Th258),
    _Th260 = al_cons([movz, 0, 1, 0], _Th259),
    al_cons([b, ".Lr5l_exit"], _Th260).

%% Emit AArch64 whole-plane / sliding-window VP8 NEON LPF `.Lr5a_vp8_lpfp` (`rt_r5_vp8_lpf_hw` bits16..19 == 11).
%% Calls `.Lr5l_sub` directly in registers (0 AIR FFI overhead per edge!), supports is_y=0/1 and paired U+V!
%% Entry: x0=0xB0000|(is_y<<20)|(mbw<<21)|(rows<<32)|(ft<<43)|(paired<<44), x1=base_p, x2=stride, x3=mp_b.
xa_r5a_vp8_lpf_plane_onto(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".Lr5a_vp8_lpfp"], _Th1),
    _Th3 = al_cons(['sub-i', 31, 31, 128], _Th2),
    _Th4 = al_cons(['str-x', 19, 31, 32], _Th3),
    _Th5 = al_cons(['str-x', 20, 31, 40], _Th4),
    _Th6 = al_cons(['str-x', 21, 31, 48], _Th5),
    _Th7 = al_cons(['str-x', 22, 31, 56], _Th6),
    _Th8 = al_cons(['str-x', 23, 31, 64], _Th7),
    _Th9 = al_cons(['str-x', 24, 31, 72], _Th8),
    _Th10 = al_cons(['str-x', 25, 31, 80], _Th9),
    _Th11 = al_cons(['str-x', 26, 31, 88], _Th10),
    _Th12 = al_cons(['str-x', 27, 31, 96], _Th11),
    _Th13 = al_cons(['str-x', 30, 31, 104], _Th12),
    _Th14 = al_cons(['mov-rr', 19, 1], _Th13),
    _Th15 = al_cons(['mov-rr', 20, 2], _Th14),
    _Th16 = al_cons(['mov-rr', 21, 3], _Th15),
    _Th17 = al_cons([ubfm, 22, 0, 20, 20], _Th16),
    _Th18 = al_cons(['add-i', 22, 22, 1], _Th17),
    _Th19 = al_cons([ubfm, 22, 22, 61, 60], _Th18),
    _Th20 = al_cons([ubfm, 23, 0, 21, 31], _Th19),
    _Th21 = al_cons([ubfm, 24, 0, 32, 42], _Th20),
    _Th22 = al_cons([ubfm, 25, 0, 43, 43], _Th21),
    _Th23 = al_cons([ubfm, 26, 0, 44, 44], _Th22),
    _Th24 = al_cons(['add-i', 26, 26, 1], _Th23),
    _Th25 = al_cons([movz, 27, 0, 0], _Th24),
    _Th26 = al_cons([lbl, ".Lr5alp_pl"], _Th25),
    _Th27 = al_cons(['cmp-r', 27, 26], _Th26),
    _Th28 = al_cons([bcond, "hs", ".Lr5alp_dn"], _Th27),
    _Th29 = al_cons([mul, 6, 22, 20], _Th28),
    _Th30 = al_cons(['add-r-lsl', 7, 6, 6, 1], _Th29),
    _Th31 = al_cons([mul, 7, 7, 27], _Th30),
    _Th32 = al_cons(['add-r', 7, 19, 7], _Th31),
    _Th33 = al_cons(['str-x', 7, 31, 0], _Th32),
    _Th34 = al_cons(['str-x', 31, 31, 8], _Th33),
    _Th35 = al_cons([lbl, ".Lr5alp_ylp"], _Th34),
    _Th36 = al_cons(['ldr-x', 6, 31, 8], _Th35),
    _Th37 = al_cons(['cmp-r', 6, 24], _Th36),
    _Th38 = al_cons([bcond, "hs", ".Lr5alp_pnx"], _Th37),
    _Th39 = al_cons([mul, 7, 22, 20], _Th38),
    _Th40 = al_cons([mul, 7, 7, 6], _Th39),
    _Th41 = al_cons(['ldr-x', 8, 31, 0], _Th40),
    _Th42 = al_cons(['add-r', 8, 8, 7], _Th41),
    _Th43 = al_cons(['str-x', 8, 31, 16], _Th42),
    _Th44 = al_cons(['str-x', 31, 31, 24], _Th43),
    _Th45 = al_cons([lbl, ".Lr5alp_xlp"], _Th44),
    _Th46 = al_cons(['ldr-x', 6, 31, 24], _Th45),
    _Th47 = al_cons(['cmp-r', 6, 23], _Th46),
    _Th48 = al_cons([bcond, "hs", ".Lr5alp_ynx"], _Th47),
    _Th49 = al_cons(['ldr-x', 7, 31, 8], _Th48),
    _Th50 = al_cons([mul, 7, 7, 23], _Th49),
    _Th51 = al_cons(['add-r', 7, 7, 6], _Th50),
    _Th52 = al_cons([ubfm, 7, 7, 62, 61], _Th51),
    _Th53 = al_cons(['add-r', 7, 21, 7], _Th52),
    _Th54 = al_cons(['ldr-b', 8, 7, 0], _Th53),
    _Th55 = al_cons([cbz, 8, ".Lr5alp_xnx"], _Th54),
    _Th56 = al_cons(['ldr-b', 9, 7, 1], _Th55),
    _Th57 = al_cons(['ldr-b', 10, 7, 2], _Th56),
    _Th58 = al_cons(['ldr-b', 11, 7, 3], _Th57),
    _Th59 = al_cons(['add-r-lsl', 12, 9, 8, 1], _Th58),
    _Th60 = al_cons([ubfm, 13, 12, 48, 47], _Th59),
    _Th61 = al_cons(['orr-r-lsl', 13, 13, 9, 8], _Th60),
    _Th62 = al_cons(['orr-r', 13, 13, 10], _Th61),
    _Th63 = al_cons(['add-i', 12, 12, 4], _Th62),
    _Th64 = al_cons([ubfm, 14, 12, 48, 47], _Th63),
    _Th65 = al_cons(['orr-r-lsl', 14, 14, 9, 8], _Th64),
    _Th66 = al_cons(['orr-r', 14, 14, 10], _Th65),
    _Th67 = al_cons(['ldr-x', 15, 31, 16], _Th66),
    _Th68 = al_cons([mul, 6, 6, 22], _Th67),
    _Th69 = al_cons(['add-r', 15, 15, 6], _Th68),
    _Th70 = al_cons(['str-x', 15, 31, 112], _Th69),
    _Th71 = al_cons(['orr-r-lsl', 13, 13, 14, 24], _Th70),
    _Th72 = al_cons(['orr-r-lsl', 13, 13, 11, 48], _Th71),
    _Th73 = al_cons(['str-x', 13, 31, 120], _Th72),
    _Th74 = al_cons(['ldr-x', 6, 31, 24], _Th73),
    _Th75 = al_cons([cbz, 6, ".Lr5alp_vi"], _Th74),
    _Th76 = al_cons([ubfm, 0, 22, 60, 59], _Th75),
    _Th77 = al_cons(['add-i', 0, 0, 1], _Th76),
    _Th78 = al_cons(['mov-rr', 1, 15], _Th77),
    _Th79 = al_cons(['mov-rr', 2, 20], _Th78),
    _Th80 = al_cons(['mov-rr', 3, 14], _Th79),
    _Th81 = al_cons([bl, ".Lr5l_sub"], _Th80),
    _Th82 = al_cons([lbl, ".Lr5alp_vi"], _Th81),
    _Th83 = al_cons(['ldr-x', 13, 31, 120], _Th82),
    _Th84 = al_cons([ubfm, 11, 13, 48, 55], _Th83),
    _Th85 = al_cons([cbnz, 11, ".Lr5alp_hm"], _Th84),
    _Th86 = al_cons([ubfm, 0, 22, 60, 59], _Th85),
    _Th87 = al_cons(['add-i', 0, 0, 3], _Th86),
    _Th88 = al_cons(['ldr-x', 1, 31, 112], _Th87),
    _Th89 = al_cons(['add-i', 1, 1, 4], _Th88),
    _Th90 = al_cons(['mov-rr', 2, 20], _Th89),
    _Th91 = al_cons([ubfm, 3, 13, 0, 23], _Th90),
    _Th92 = al_cons([bl, ".Lr5l_sub"], _Th91),
    _Th93 = al_cons(['cmp-i', 22, 16], _Th92),
    _Th94 = al_cons([bcond, "ne", ".Lr5alp_hm"], _Th93),
    _Th95 = al_cons([ubfm, 0, 22, 60, 59], _Th94),
    _Th96 = al_cons(['add-i', 0, 0, 3], _Th95),
    _Th97 = al_cons(['ldr-x', 1, 31, 112], _Th96),
    _Th98 = al_cons(['add-i', 1, 1, 8], _Th97),
    _Th99 = al_cons(['mov-rr', 2, 20], _Th98),
    _Th100 = al_cons(['ldr-x', 3, 31, 120], _Th99),
    _Th101 = al_cons([ubfm, 3, 3, 0, 23], _Th100),
    _Th102 = al_cons([bl, ".Lr5l_sub"], _Th101),
    _Th103 = al_cons([ubfm, 0, 22, 60, 59], _Th102),
    _Th104 = al_cons(['add-i', 0, 0, 3], _Th103),
    _Th105 = al_cons(['ldr-x', 1, 31, 112], _Th104),
    _Th106 = al_cons(['add-i', 1, 1, 12], _Th105),
    _Th107 = al_cons(['mov-rr', 2, 20], _Th106),
    _Th108 = al_cons(['ldr-x', 3, 31, 120], _Th107),
    _Th109 = al_cons([ubfm, 3, 3, 0, 23], _Th108),
    _Th110 = al_cons([bl, ".Lr5l_sub"], _Th109),
    _Th111 = al_cons([lbl, ".Lr5alp_hm"], _Th110),
    _Th112 = al_cons(['ldr-x', 6, 31, 8], _Th111),
    _Th113 = al_cons(['orr-r', 6, 6, 25], _Th112),
    _Th114 = al_cons([cbz, 6, ".Lr5alp_hi"], _Th113),
    _Th115 = al_cons([ubfm, 0, 22, 60, 59], _Th114),
    _Th116 = al_cons(['ldr-x', 1, 31, 112], _Th115),
    _Th117 = al_cons(['mov-rr', 2, 20], _Th116),
    _Th118 = al_cons(['ldr-x', 3, 31, 120], _Th117),
    _Th119 = al_cons([ubfm, 3, 3, 24, 47], _Th118),
    _Th120 = al_cons([bl, ".Lr5l_sub"], _Th119),
    _Th121 = al_cons([lbl, ".Lr5alp_hi"], _Th120),
    _Th122 = al_cons(['ldr-x', 13, 31, 120], _Th121),
    _Th123 = al_cons([ubfm, 11, 13, 48, 55], _Th122),
    _Th124 = al_cons([cbnz, 11, ".Lr5alp_xnx"], _Th123),
    _Th125 = al_cons([ubfm, 0, 22, 60, 59], _Th124),
    _Th126 = al_cons(['add-i', 0, 0, 2], _Th125),
    _Th127 = al_cons(['ldr-x', 1, 31, 112], _Th126),
    _Th128 = al_cons(['add-r-lsl', 1, 1, 20, 2], _Th127),
    _Th129 = al_cons(['mov-rr', 2, 20], _Th128),
    _Th130 = al_cons([ubfm, 3, 13, 0, 23], _Th129),
    _Th131 = al_cons([bl, ".Lr5l_sub"], _Th130),
    _Th132 = al_cons(['cmp-i', 22, 16], _Th131),
    _Th133 = al_cons([bcond, "ne", ".Lr5alp_xnx"], _Th132),
    _Th134 = al_cons([ubfm, 0, 22, 60, 59], _Th133),
    _Th135 = al_cons(['add-i', 0, 0, 2], _Th134),
    _Th136 = al_cons(['ldr-x', 1, 31, 112], _Th135),
    _Th137 = al_cons(['add-r-lsl', 1, 1, 20, 3], _Th136),
    _Th138 = al_cons(['mov-rr', 2, 20], _Th137),
    _Th139 = al_cons(['ldr-x', 3, 31, 120], _Th138),
    _Th140 = al_cons([ubfm, 3, 3, 0, 23], _Th139),
    _Th141 = al_cons([bl, ".Lr5l_sub"], _Th140),
    _Th142 = al_cons([ubfm, 0, 22, 60, 59], _Th141),
    _Th143 = al_cons(['add-i', 0, 0, 2], _Th142),
    _Th144 = al_cons(['ldr-x', 1, 31, 112], _Th143),
    _Th145 = al_cons(['add-r-lsl', 1, 1, 20, 3], _Th144),
    _Th146 = al_cons(['add-r-lsl', 1, 1, 20, 2], _Th145),
    _Th147 = al_cons(['mov-rr', 2, 20], _Th146),
    _Th148 = al_cons(['ldr-x', 3, 31, 120], _Th147),
    _Th149 = al_cons([ubfm, 3, 3, 0, 23], _Th148),
    _Th150 = al_cons([bl, ".Lr5l_sub"], _Th149),
    _Th151 = al_cons([lbl, ".Lr5alp_xnx"], _Th150),
    _Th152 = al_cons(['ldr-x', 6, 31, 24], _Th151),
    _Th153 = al_cons(['add-i', 6, 6, 1], _Th152),
    _Th154 = al_cons(['str-x', 6, 31, 24], _Th153),
    _Th155 = al_cons([b, ".Lr5alp_xlp"], _Th154),
    _Th156 = al_cons([lbl, ".Lr5alp_ynx"], _Th155),
    _Th157 = al_cons(['ldr-x', 6, 31, 8], _Th156),
    _Th158 = al_cons(['add-i', 6, 6, 1], _Th157),
    _Th159 = al_cons(['str-x', 6, 31, 8], _Th158),
    _Th160 = al_cons([b, ".Lr5alp_ylp"], _Th159),
    _Th161 = al_cons([lbl, ".Lr5alp_pnx"], _Th160),
    _Th162 = al_cons(['add-i', 27, 27, 1], _Th161),
    _Th163 = al_cons([b, ".Lr5alp_pl"], _Th162),
    _Th164 = al_cons([lbl, ".Lr5alp_dn"], _Th163),
    _Th165 = al_cons(['ldr-x', 19, 31, 32], _Th164),
    _Th166 = al_cons(['ldr-x', 20, 31, 40], _Th165),
    _Th167 = al_cons(['ldr-x', 21, 31, 48], _Th166),
    _Th168 = al_cons(['ldr-x', 22, 31, 56], _Th167),
    _Th169 = al_cons(['ldr-x', 23, 31, 64], _Th168),
    _Th170 = al_cons(['ldr-x', 24, 31, 72], _Th169),
    _Th171 = al_cons(['ldr-x', 25, 31, 80], _Th170),
    _Th172 = al_cons(['ldr-x', 26, 31, 88], _Th171),
    _Th173 = al_cons(['ldr-x', 27, 31, 96], _Th172),
    _Th174 = al_cons(['ldr-x', 30, 31, 104], _Th173),
    _Th175 = al_cons(['add-i', 31, 31, 128], _Th174),
    _Th176 = al_cons([movz, 0, 1, 0], _Th175),
    al_cons([b, ".Lr5l_exit"], _Th176).

%% Emit branchless ARMv8 VP8 bool bit decode returning 0/1 in x2 using 1-cycle `clz w1, w25`. Clobbers x0, x1, x2, x6.
% local
xa_r5a_vp8_bool_val(Pfx, Acc) ->
    Lo = (Pfx ++ "_o"),
    Ld = (Pfx ++ "_d"),
    _Th1 = Acc,
    _Th2 = al_cons([mul, 0, 0, 25], _Th1),
    _Th3 = al_cons([ubfm, 0, 0, 8, 63], _Th2),
    _Th4 = al_cons([ubfm, 1, 24, 56, 63], _Th3),
    _Th5 = al_cons(['cmp-r', 1, 0], _Th4),
    _Th6 = al_cons([bcond, "hi", Lo], _Th5),
    _Th7 = al_cons(['add-i', 25, 0, 1], _Th6),
    _Th8 = al_cons([movz, 2, 0, 0], _Th7),
    _Th9 = al_cons([b, Ld], _Th8),
    _Th10 = al_cons([lbl, Lo], _Th9),
    _Th11 = al_cons(['sub-r', 25, 25, 0], _Th10),
    _Th12 = al_cons(['add-i', 0, 0, 1], _Th11),
    _Th13 = al_cons([ubfm, 0, 0, 8, 7], _Th12),
    _Th14 = al_cons(['sub-r', 24, 24, 0], _Th13),
    _Th15 = al_cons([movz, 2, 1, 0], _Th14),
    _Th16 = al_cons([lbl, Ld], _Th15),
    _Th17 = al_cons(['raw-u32', 1522537249], _Th16),
    _Th18 = al_cons(['sub-i', 1, 1, 24], _Th17),
    _Th19 = al_cons([lslv, 25, 25, 1], _Th18),
    _Th20 = al_cons(['sub-i', 25, 25, 1], _Th19),
    _Th21 = al_cons([lslv, 24, 24, 1], _Th20),
    al_cons(['sub-r', 26, 26, 1], _Th21).

%% Emit exact RFC 6386 single-block VP8 token decoder `.Lr5a_vf_dec` (called by branch from Lr5a_vp8_res).
%% Inputs: x8=first_k(0/1), x9=ctx*11, x10=probs_base, x20=v8tab, x22=s_lim, x23=src_p, x24=val, x25=rng_m1, x26=bits.
%% Stack [sp+120]=cptr, [sp+128]=dq_dc, [sp+136]=dq_ac. Returns eob in x8 via `.Lr5a_vf_bret` (or jumps `.Lr5a_vf_eof`).
% local
xa_r5a_vp8_dec_blk(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".Lr5a_vf_dec"], _Th1),
    _Th3 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rff", _Th2),
    _Th4 = al_cons(['add-i', 7, 20, 1328], _Th3),
    _Th5 = al_cons(['ldr-rb', 7, 7, 8, 0], _Th4),
    _Th6 = al_cons(['add-r', 7, 7, 9], _Th5),
    _Th7 = al_cons(['add-r', 7, 7, 10], _Th6),
    _Th8 = al_cons(['ldr-b', 0, 7, 0], _Th7),
    _Th9 = xa_r5a_vp8_bit_j0(".Lr5a_vf_bret", ".Lr5a_vd_pzf", _Th8),
    _Th10 = al_cons(['ldr-x', 1, 31, 120], _Th9),
    _Th11 = al_cons(['str-x', 31, 1, 0], _Th10),
    _Th12 = al_cons(['str-x', 31, 1, 8], _Th11),
    _Th13 = al_cons(['str-x', 31, 1, 16], _Th12),
    _Th14 = al_cons(['str-x', 31, 1, 24], _Th13),
    _Th15 = al_cons([b, ".Lr5a_vd_cbpa"], _Th14),
    _Th16 = al_cons([lbl, ".Lr5a_vd_cblp"], _Th15),
    _Th17 = al_cons(['cmp-i', 8, 16], _Th16),
    _Th18 = al_cons([bcond, "hs", ".Lr5a_vf_bret"], _Th17),
    _Th19 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfa", _Th18),
    _Th20 = al_cons(['add-i', 7, 20, 1328], _Th19),
    _Th21 = al_cons(['ldr-rb', 7, 7, 8, 0], _Th20),
    _Th22 = al_cons(['add-r', 7, 7, 9], _Th21),
    _Th23 = al_cons(['add-r', 7, 7, 10], _Th22),
    _Th24 = al_cons(['ldr-b', 0, 7, 0], _Th23),
    _Th25 = xa_r5a_vp8_bit_j0(".Lr5a_vf_bret", ".Lr5a_vd_pza", _Th24),
    _Th26 = al_cons([lbl, ".Lr5a_vd_cbpa"], _Th25),
    _Th27 = al_cons(['ldr-b', 0, 7, 1], _Th26),
    _Th28 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbz", ".Lr5a_vd_pzb", _Th27),
    _Th29 = al_cons(['ldr-b', 0, 7, 2], _Th28),
    _Th30 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbone", ".Lr5a_vd_pzc", _Th29),
    _Th31 = al_cons([movz, 9, 22, 0], _Th30),
    _Th32 = al_cons([b, ".Lr5a_vd_cbgea"], _Th31),
    _Th33 = al_cons([lbl, ".Lr5a_vd_cbz"], _Th32),
    _Th34 = al_cons(['add-i', 8, 8, 1], _Th33),
    _Th35 = al_cons(['cmp-i', 8, 16], _Th34),
    _Th36 = al_cons([bcond, "hs", ".Lr5a_vf_bret"], _Th35),
    _Th37 = xa_r5a_vp8_refill(15, ".Lr5a_vf_eof", ".Lr5a_vd_rfe", _Th36),
    _Th38 = al_cons(['add-i', 7, 20, 1328], _Th37),
    _Th39 = al_cons(['ldr-rb', 7, 7, 8, 0], _Th38),
    _Th40 = al_cons(['add-r', 7, 7, 10], _Th39),
    _Th41 = al_cons([b, ".Lr5a_vd_cbpa"], _Th40),
    _Th42 = al_cons([lbl, ".Lr5a_vd_cbone"], _Th41),
    _Th43 = al_cons([movz, 9, 11, 0], _Th42),
    _Th44 = al_cons(['ldr-x', 11, 31, 136], _Th43),
    _Th45 = al_cons([cbnz, 8, ".Lr5a_vd_rfo"], _Th44),
    _Th46 = al_cons(['ldr-x', 11, 31, 128], _Th45),
    _Th47 = al_cons([b, ".Lr5a_vd_rfo"], _Th46),
    _Th48 = al_cons([lbl, ".Lr5a_vd_cbgea"], _Th47),
    _Th49 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfg", _Th48),
    _Th50 = al_cons(['ldr-b', 0, 7, 3], _Th49),
    _Th51 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbtfa", ".Lr5a_vd_pda", _Th50),
    _Th52 = al_cons([b, ".Lr5a_vd_cbgeb"], _Th51),
    _Th53 = al_cons([lbl, ".Lr5a_vd_cbtfa"], _Th52),
    _Th54 = al_cons(['ldr-b', 0, 7, 4], _Th53),
    _Th55 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbtw", ".Lr5a_vd_pdb", _Th54),
    _Th56 = al_cons(['ldr-b', 0, 7, 5], _Th55),
    _Th57 = al_cons([b, ".Lr5a_vd_cbtf"], _Th56),
    _Th58 = al_cons([lbl, ".Lr5a_vd_cbtw"], _Th57),
    _Th59 = al_cons([movz, 11, 2, 0], _Th58),
    _Th60 = al_cons([b, ".Lr5a_vd_sign"], _Th59),
    _Th61 = al_cons([lbl, ".Lr5a_vd_cbtf"], _Th60),
    _Th62 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbth", ".Lr5a_vd_pdc", _Th61),
    _Th63 = al_cons([movz, 11, 4, 0], _Th62),
    _Th64 = al_cons([b, ".Lr5a_vd_sign"], _Th63),
    _Th65 = al_cons([lbl, ".Lr5a_vd_cbth"], _Th64),
    _Th66 = al_cons([movz, 11, 3, 0], _Th65),
    _Th67 = al_cons([b, ".Lr5a_vd_sign"], _Th66),
    _Th68 = al_cons([lbl, ".Lr5a_vd_cbgeb"], _Th67),
    _Th69 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfb", _Th68),
    _Th70 = al_cons(['ldr-b', 0, 7, 6], _Th69),
    _Th71 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbfx", ".Lr5a_vd_pdd", _Th70),
    _Th72 = al_cons([b, ".Lr5a_vd_cbcat"], _Th71),
    _Th73 = al_cons([lbl, ".Lr5a_vd_cbfx"], _Th72),
    _Th74 = al_cons(['ldr-b', 0, 7, 7], _Th73),
    _Th75 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbfs", ".Lr5a_vd_pde", _Th74),
    _Th76 = al_cons([b, ".Lr5a_vd_cbst"], _Th75),
    _Th77 = al_cons([lbl, ".Lr5a_vd_cbfs"], _Th76),
    _Th78 = al_cons([movz, 0, 159, 0], _Th77),
    _Th79 = xa_r5a_vp8_bit_j0(".Lr5a_vd_cbfv", ".Lr5a_vd_pdf", _Th78),
    _Th80 = al_cons([movz, 11, 6, 0], _Th79),
    _Th81 = al_cons([b, ".Lr5a_vd_sign"], _Th80),
    _Th82 = al_cons([lbl, ".Lr5a_vd_cbfv"], _Th81),
    _Th83 = al_cons([movz, 11, 5, 0], _Th82),
    _Th84 = al_cons([b, ".Lr5a_vd_sign"], _Th83),
    _Th85 = al_cons([lbl, ".Lr5a_vd_cbst"], _Th84),
    _Th86 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfh", _Th85),
    _Th87 = al_cons([movz, 0, 165, 0], _Th86),
    _Th88 = xa_r5a_vp8_bool_val(".Lr5a_vd_c2a", _Th87),
    _Th89 = al_cons(['add-r', 11, 2, 2], _Th88),
    _Th90 = al_cons(['add-i', 11, 11, 7], _Th89),
    _Th91 = al_cons([movz, 0, 145, 0], _Th90),
    _Th92 = xa_r5a_vp8_bool_val(".Lr5a_vd_c2b", _Th91),
    _Th93 = al_cons(['add-r', 11, 11, 2], _Th92),
    _Th94 = al_cons([b, ".Lr5a_vd_sign"], _Th93),
    _Th95 = al_cons([lbl, ".Lr5a_vd_cbcat"], _Th94),
    _Th96 = al_cons(['ldr-b', 0, 7, 8], _Th95),
    _Th97 = xa_r5a_vp8_bool_val(".Lr5a_vd_cca", _Th96),
    _Th98 = al_cons(['mov-rr', 12, 2], _Th97),
    _Th99 = al_cons(['add-r', 7, 7, 2], _Th98),
    _Th100 = al_cons(['ldr-b', 0, 7, 9], _Th99),
    _Th101 = xa_r5a_vp8_bool_val(".Lr5a_vd_ccb", _Th100),
    _Th102 = al_cons(['add-r-lsl', 12, 2, 12, 1], _Th101),
    _Th103 = al_cons([cbnz, 12, ".Lr5a_vd_ctb"], _Th102),
    _Th104 = al_cons([movz, 7, 1376, 0], _Th103),
    _Th105 = al_cons([movz, 13, 3, 0], _Th104),
    _Th106 = al_cons([movz, 14, 11, 0], _Th105),
    _Th107 = al_cons([b, ".Lr5a_vd_ctgo"], _Th106),
    _Th108 = al_cons([lbl, ".Lr5a_vd_ctb"], _Th107),
    _Th109 = al_cons(['cmp-i', 12, 1], _Th108),
    _Th110 = al_cons([bcond, "ne", ".Lr5a_vd_ctc"], _Th109),
    _Th111 = al_cons([movz, 7, 1380, 0], _Th110),
    _Th112 = al_cons([movz, 13, 4, 0], _Th111),
    _Th113 = al_cons([movz, 14, 19, 0], _Th112),
    _Th114 = al_cons([b, ".Lr5a_vd_ctgo"], _Th113),
    _Th115 = al_cons([lbl, ".Lr5a_vd_ctc"], _Th114),
    _Th116 = al_cons(['cmp-i', 12, 2], _Th115),
    _Th117 = al_cons([bcond, "ne", ".Lr5a_vd_ctd"], _Th116),
    _Th118 = al_cons([movz, 7, 1384, 0], _Th117),
    _Th119 = al_cons([movz, 13, 5, 0], _Th118),
    _Th120 = al_cons([movz, 14, 35, 0], _Th119),
    _Th121 = al_cons([b, ".Lr5a_vd_ctgo"], _Th120),
    _Th122 = al_cons([lbl, ".Lr5a_vd_ctd"], _Th121),
    _Th123 = al_cons([movz, 7, 1392, 0], _Th122),
    _Th124 = al_cons([movz, 13, 11, 0], _Th123),
    _Th125 = al_cons([movz, 14, 67, 0], _Th124),
    _Th126 = al_cons([lbl, ".Lr5a_vd_ctgo"], _Th125),
    _Th127 = al_cons(['add-r', 7, 7, 20], _Th126),
    _Th128 = al_cons([movz, 11, 0, 0], _Th127),
    _Th129 = al_cons([lbl, ".Lr5a_vd_ctlp"], _Th128),
    _Th130 = al_cons([cbz, 13, ".Lr5a_vd_ctdn"], _Th129),
    _Th131 = al_cons(['sub-i', 13, 13, 1], _Th130),
    _Th132 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfc", _Th131),
    _Th133 = al_cons(['ldr-b', 0, 7, 0], _Th132),
    _Th134 = al_cons(['add-i', 7, 7, 1], _Th133),
    _Th135 = xa_r5a_vp8_bool_val(".Lr5a_vd_ctb1", _Th134),
    _Th136 = al_cons(['add-r-lsl', 11, 2, 11, 1], _Th135),
    _Th137 = al_cons([b, ".Lr5a_vd_ctlp"], _Th136),
    _Th138 = al_cons([lbl, ".Lr5a_vd_ctdn"], _Th137),
    _Th139 = al_cons(['add-r', 11, 11, 14], _Th138),
    _Th140 = al_cons([lbl, ".Lr5a_vd_sign"], _Th139),
    _Th141 = xa_r5a_vp8_refill(22, ".Lr5a_vf_eof", ".Lr5a_vd_rfd", _Th140),
    _Th142 = al_cons(['ldr-x', 0, 31, 136], _Th141),
    _Th143 = al_cons([cbnz, 8, ".Lr5a_vd_dq"], _Th142),
    _Th144 = al_cons(['ldr-x', 0, 31, 128], _Th143),
    _Th145 = al_cons([lbl, ".Lr5a_vd_dq"], _Th144),
    _Th146 = al_cons([mul, 11, 11, 0], _Th145),
    _Th147 = al_cons([lbl, ".Lr5a_vd_rfo"], _Th146),
    _Th148 = al_cons([ubfm, 6, 25, 1, 63], _Th147),
    _Th149 = al_cons(['sub-r', 0, 25, 6], _Th148),
    _Th150 = al_cons(['sub-i', 0, 0, 1], _Th149),
    _Th151 = al_cons(['add-i', 1, 6, 1], _Th150),
    _Th152 = al_cons([ubfm, 1, 1, 8, 7], _Th151),
    _Th153 = al_cons(['cmp-r', 24, 1], _Th152),
    _Th154 = al_cons([bcond, "lo", ".Lr5a_vd_sp"], _Th153),
    _Th155 = al_cons(['sub-r', 24, 24, 1], _Th154),
    _Th156 = al_cons(['mov-rr', 25, 0], _Th155),
    _Th157 = al_cons(['sub-r', 11, 31, 11], _Th156),
    _Th158 = al_cons([b, ".Lr5a_vd_sn"], _Th157),
    _Th159 = al_cons([lbl, ".Lr5a_vd_sp"], _Th158),
    _Th160 = al_cons(['mov-rr', 25, 6], _Th159),
    _Th161 = al_cons([lbl, ".Lr5a_vd_sn"], _Th160),
    _Th162 = al_cons(['add-r', 25, 25, 25], _Th161),
    _Th163 = al_cons(['add-i', 25, 25, 1], _Th162),
    _Th164 = al_cons(['add-r', 24, 24, 24], _Th163),
    _Th165 = al_cons(['sub-i', 26, 26, 1], _Th164),
    _Th166 = al_cons(['add-i', 6, 20, 1312], _Th165),
    _Th167 = al_cons(['ldr-rb', 6, 6, 8, 0], _Th166),
    _Th168 = al_cons(['ldr-x', 2, 31, 120], _Th167),
    _Th169 = al_cons(['add-r-lsl', 2, 2, 6, 1], _Th168),
    _Th170 = al_cons(['str-h', 11, 2, 0], _Th169),
    _Th171 = al_cons(['add-i', 8, 8, 1], _Th170),
    al_cons([b, ".Lr5a_vd_cblp"], _Th171).

%% Emit exact RFC 6386 4x4 VP8 IDCT add `.Lr5a_vi_sub(x0=cptr, x1=dst, x2=stride, x3=eob)`.
%% Frameless DC-only fast path (eob <= 1) + exact overflow-free 32-bit RFC 6386 mul1/mul2 full 4x4 IDCT!
% local
xa_r5a_vp8_idct_one(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".Lr5a_vi_sub"], _Th1),
    _Th3 = al_cons(['ldr-h', 4, 0, 0], _Th2),
    _Th4 = al_cons([sbfm, 4, 4, 0, 15], _Th3),
    _Th5 = al_cons(['cmp-i', 3, 1], _Th4),
    _Th6 = al_cons([bcond, "gt", ".Lr5a_vi_full"], _Th5),
    _Th7 = al_cons(['add-i', 4, 4, 4], _Th6),
    _Th8 = al_cons([sbfm, 4, 4, 3, 63], _Th7),
    _Th9 = al_cons([cbz, 4, ".Lr5a_vi_zret"], _Th8),
    _Th10 = al_cons([movz, 5, 4, 0], _Th9),
    _Th11 = al_cons([lbl, ".Lr5a_vi_dcr"], _Th10),
    _Th12 = al_cons([movz, 6, 0, 0], _Th11),
    _Th13 = al_cons([lbl, ".Lr5a_vi_dcc"], _Th12),
    _Th14 = al_cons(['ldr-rb', 7, 1, 6, 0], _Th13),
    _Th15 = al_cons(['add-r', 7, 7, 4], _Th14),
    _Th16 = al_cons(['cmp-i', 7, 0], _Th15),
    _Th17 = al_cons([bcond, "ge", ".Lr5a_vi_d0"], _Th16),
    _Th18 = al_cons([movz, 7, 0, 0], _Th17),
    _Th19 = al_cons([lbl, ".Lr5a_vi_d0"], _Th18),
    _Th20 = al_cons(['cmp-i', 7, 255], _Th19),
    _Th21 = al_cons([bcond, "le", ".Lr5a_vi_d1"], _Th20),
    _Th22 = al_cons([movz, 7, 255, 0], _Th21),
    _Th23 = al_cons([lbl, ".Lr5a_vi_d1"], _Th22),
    _Th24 = al_cons(['str-rb', 7, 1, 6, 0], _Th23),
    _Th25 = al_cons(['add-i', 6, 6, 1], _Th24),
    _Th26 = al_cons(['cmp-i', 6, 4], _Th25),
    _Th27 = al_cons([bcond, "lo", ".Lr5a_vi_dcc"], _Th26),
    _Th28 = al_cons(['add-r', 1, 1, 2], _Th27),
    _Th29 = al_cons(['sub-i', 5, 5, 1], _Th28),
    _Th30 = al_cons([cbnz, 5, ".Lr5a_vi_dcr"], _Th29),
    _Th31 = al_cons([lbl, ".Lr5a_vi_zret"], _Th30),
    _Th32 = al_cons([ret], _Th31),
    _Th33 = al_cons([lbl, ".Lr5a_vi_full"], _Th32),
    _Th34 = al_cons(['sub-i', 31, 31, 64], _Th33),
    _Th35 = al_cons([movz, 14, 20091, 0], _Th34),
    _Th36 = al_cons([movz, 15, 35468, 0], _Th35),
    _Th37 = al_cons([movz, 5, 0, 0], _Th36),
    _Th38 = al_cons([lbl, ".Lr5a_vi_v"], _Th37),
    _Th39 = al_cons(['add-r-lsl', 6, 0, 5, 1], _Th38),
    _Th40 = al_cons(['ldr-h', 7, 6, 0], _Th39),
    _Th41 = al_cons([sbfm, 7, 7, 0, 15], _Th40),
    _Th42 = al_cons(['ldr-h', 8, 6, 8], _Th41),
    _Th43 = al_cons([sbfm, 8, 8, 0, 15], _Th42),
    _Th44 = al_cons(['ldr-h', 9, 6, 16], _Th43),
    _Th45 = al_cons([sbfm, 9, 9, 0, 15], _Th44),
    _Th46 = al_cons(['ldr-h', 10, 6, 24], _Th45),
    _Th47 = al_cons([sbfm, 10, 10, 0, 15], _Th46),
    _Th48 = al_cons(['add-r', 11, 7, 9], _Th47),
    _Th49 = al_cons(['sub-r', 12, 7, 9], _Th48),
    _Th50 = al_cons([mul, 13, 8, 15], _Th49),
    _Th51 = al_cons([sbfm, 13, 13, 16, 63], _Th50),
    _Th52 = al_cons([mul, 4, 10, 14], _Th51),
    _Th53 = al_cons([sbfm, 4, 4, 16, 63], _Th52),
    _Th54 = al_cons(['add-r', 4, 4, 10], _Th53),
    _Th55 = al_cons(['sub-r', 13, 13, 4], _Th54),
    _Th56 = al_cons([mul, 7, 8, 14], _Th55),
    _Th57 = al_cons([sbfm, 7, 7, 16, 63], _Th56),
    _Th58 = al_cons(['add-r', 7, 7, 8], _Th57),
    _Th59 = al_cons([mul, 4, 10, 15], _Th58),
    _Th60 = al_cons([sbfm, 4, 4, 16, 63], _Th59),
    _Th61 = al_cons(['add-r', 7, 7, 4], _Th60),
    _Th62 = al_cons(['add-i', 6, 31, 0], _Th61),
    _Th63 = al_cons(['add-r-lsl', 6, 6, 5, 2], _Th62),
    _Th64 = al_cons(['add-r', 4, 11, 7], _Th63),
    _Th65 = al_cons(['str-w', 4, 6, 0], _Th64),
    _Th66 = al_cons(['add-r', 4, 12, 13], _Th65),
    _Th67 = al_cons(['str-w', 4, 6, 16], _Th66),
    _Th68 = al_cons(['sub-r', 4, 12, 13], _Th67),
    _Th69 = al_cons(['str-w', 4, 6, 32], _Th68),
    _Th70 = al_cons(['sub-r', 4, 11, 7], _Th69),
    _Th71 = al_cons(['str-w', 4, 6, 48], _Th70),
    _Th72 = al_cons(['add-i', 5, 5, 1], _Th71),
    _Th73 = al_cons(['cmp-i', 5, 4], _Th72),
    _Th74 = al_cons([bcond, "lo", ".Lr5a_vi_v"], _Th73),
    _Th75 = al_cons([movz, 5, 0, 0], _Th74),
    _Th76 = al_cons([lbl, ".Lr5a_vi_h"], _Th75),
    _Th77 = al_cons(['add-i', 6, 31, 0], _Th76),
    _Th78 = al_cons(['add-r-lsl', 6, 6, 5, 4], _Th77),
    _Th79 = al_cons(['ldr-w', 7, 6, 0], _Th78),
    _Th80 = al_cons([sbfm, 7, 7, 0, 31], _Th79),
    _Th81 = al_cons(['add-i', 7, 7, 4], _Th80),
    _Th82 = al_cons(['ldr-w', 8, 6, 4], _Th81),
    _Th83 = al_cons([sbfm, 8, 8, 0, 31], _Th82),
    _Th84 = al_cons(['ldr-w', 9, 6, 8], _Th83),
    _Th85 = al_cons([sbfm, 9, 9, 0, 31], _Th84),
    _Th86 = al_cons(['ldr-w', 10, 6, 12], _Th85),
    _Th87 = al_cons([sbfm, 10, 10, 0, 31], _Th86),
    _Th88 = al_cons(['add-r', 11, 7, 9], _Th87),
    _Th89 = al_cons(['sub-r', 12, 7, 9], _Th88),
    _Th90 = al_cons([mul, 13, 8, 15], _Th89),
    _Th91 = al_cons([sbfm, 13, 13, 16, 63], _Th90),
    _Th92 = al_cons([mul, 4, 10, 14], _Th91),
    _Th93 = al_cons([sbfm, 4, 4, 16, 63], _Th92),
    _Th94 = al_cons(['add-r', 4, 4, 10], _Th93),
    _Th95 = al_cons(['sub-r', 13, 13, 4], _Th94),
    _Th96 = al_cons([mul, 7, 8, 14], _Th95),
    _Th97 = al_cons([sbfm, 7, 7, 16, 63], _Th96),
    _Th98 = al_cons(['add-r', 7, 7, 8], _Th97),
    _Th99 = al_cons([mul, 4, 10, 15], _Th98),
    _Th100 = al_cons([sbfm, 4, 4, 16, 63], _Th99),
    _Th101 = al_cons(['add-r', 7, 7, 4], _Th100),
    _Th102 = al_cons(['add-r', 8, 11, 7], _Th101),
    _Th103 = al_cons([sbfm, 8, 8, 3, 63], _Th102),
    _Th104 = al_cons(['add-r', 9, 12, 13], _Th103),
    _Th105 = al_cons([sbfm, 9, 9, 3, 63], _Th104),
    _Th106 = al_cons(['sub-r', 10, 12, 13], _Th105),
    _Th107 = al_cons([sbfm, 10, 10, 3, 63], _Th106),
    _Th108 = al_cons(['sub-r', 11, 11, 7], _Th107),
    _Th109 = al_cons([sbfm, 11, 11, 3, 63], _Th108),
    _Th110 = al_cons(['ldr-b', 4, 1, 0], _Th109),
    _Th111 = al_cons(['add-r', 4, 4, 8], _Th110),
    _Th112 = al_cons(['cmp-i', 4, 0], _Th111),
    _Th113 = al_cons([bcond, "ge", ".Lr5a_vh0a"], _Th112),
    _Th114 = al_cons([movz, 4, 0, 0], _Th113),
    _Th115 = al_cons([lbl, ".Lr5a_vh0a"], _Th114),
    _Th116 = al_cons(['cmp-i', 4, 255], _Th115),
    _Th117 = al_cons([bcond, "le", ".Lr5a_vh0b"], _Th116),
    _Th118 = al_cons([movz, 4, 255, 0], _Th117),
    _Th119 = al_cons([lbl, ".Lr5a_vh0b"], _Th118),
    _Th120 = al_cons(['str-b', 4, 1, 0], _Th119),
    _Th121 = al_cons(['ldr-b', 4, 1, 1], _Th120),
    _Th122 = al_cons(['add-r', 4, 4, 9], _Th121),
    _Th123 = al_cons(['cmp-i', 4, 0], _Th122),
    _Th124 = al_cons([bcond, "ge", ".Lr5a_vh1a"], _Th123),
    _Th125 = al_cons([movz, 4, 0, 0], _Th124),
    _Th126 = al_cons([lbl, ".Lr5a_vh1a"], _Th125),
    _Th127 = al_cons(['cmp-i', 4, 255], _Th126),
    _Th128 = al_cons([bcond, "le", ".Lr5a_vh1b"], _Th127),
    _Th129 = al_cons([movz, 4, 255, 0], _Th128),
    _Th130 = al_cons([lbl, ".Lr5a_vh1b"], _Th129),
    _Th131 = al_cons(['str-b', 4, 1, 1], _Th130),
    _Th132 = al_cons(['ldr-b', 4, 1, 2], _Th131),
    _Th133 = al_cons(['add-r', 4, 4, 10], _Th132),
    _Th134 = al_cons(['cmp-i', 4, 0], _Th133),
    _Th135 = al_cons([bcond, "ge", ".Lr5a_vh2a"], _Th134),
    _Th136 = al_cons([movz, 4, 0, 0], _Th135),
    _Th137 = al_cons([lbl, ".Lr5a_vh2a"], _Th136),
    _Th138 = al_cons(['cmp-i', 4, 255], _Th137),
    _Th139 = al_cons([bcond, "le", ".Lr5a_vh2b"], _Th138),
    _Th140 = al_cons([movz, 4, 255, 0], _Th139),
    _Th141 = al_cons([lbl, ".Lr5a_vh2b"], _Th140),
    _Th142 = al_cons(['str-b', 4, 1, 2], _Th141),
    _Th143 = al_cons(['ldr-b', 4, 1, 3], _Th142),
    _Th144 = al_cons(['add-r', 4, 4, 11], _Th143),
    _Th145 = al_cons(['cmp-i', 4, 0], _Th144),
    _Th146 = al_cons([bcond, "ge", ".Lr5a_vh3a"], _Th145),
    _Th147 = al_cons([movz, 4, 0, 0], _Th146),
    _Th148 = al_cons([lbl, ".Lr5a_vh3a"], _Th147),
    _Th149 = al_cons(['cmp-i', 4, 255], _Th148),
    _Th150 = al_cons([bcond, "le", ".Lr5a_vh3b"], _Th149),
    _Th151 = al_cons([movz, 4, 255, 0], _Th150),
    _Th152 = al_cons([lbl, ".Lr5a_vh3b"], _Th151),
    _Th153 = al_cons(['str-b', 4, 1, 3], _Th152),
    _Th154 = al_cons(['add-r', 1, 1, 2], _Th153),
    _Th155 = al_cons(['add-i', 5, 5, 1], _Th154),
    _Th156 = al_cons(['cmp-i', 5, 4], _Th155),
    _Th157 = al_cons([bcond, "lo", ".Lr5a_vi_h"], _Th156),
    _Th158 = al_cons(['add-i', 31, 31, 64], _Th157),
    al_cons([ret], _Th158).

%% Emit exact RFC 6386 16x16 & 8x8 VP8 intra predictor `.Lr5a_psq(x0=mode, x1=dst, x2=stride, x3=sz, x4=has_top, x5=has_left)`.
% local
xa_r5a_vp8_pred_sq(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".Lr5a_psq"], _Th1),
    _Th3 = al_cons([cbnz, 0, ".Lr5a_ps_nv"], _Th2),
    _Th4 = al_cons(['orr-r', 6, 4, 5], _Th3),
    _Th5 = al_cons([cbnz, 6, ".Lr5a_ps_dcs"], _Th4),
    _Th6 = al_cons([movz, 0, 128, 0], _Th5),
    _Th7 = al_cons([b, ".Lr5a_ps_fill"], _Th6),
    _Th8 = al_cons([lbl, ".Lr5a_ps_dcs"], _Th7),
    _Th9 = al_cons([movz, 0, 0, 0], _Th8),
    _Th10 = al_cons([cbz, 4, ".Lr5a_ps_dcl"], _Th9),
    _Th11 = al_cons(['sub-r', 6, 1, 2], _Th10),
    _Th12 = al_cons([movz, 7, 0, 0], _Th11),
    _Th13 = al_cons([lbl, ".Lr5a_ps_dct"], _Th12),
    _Th14 = al_cons(['ldr-rb', 8, 6, 7, 0], _Th13),
    _Th15 = al_cons(['add-r', 0, 0, 8], _Th14),
    _Th16 = al_cons(['add-i', 7, 7, 1], _Th15),
    _Th17 = al_cons(['cmp-r', 7, 3], _Th16),
    _Th18 = al_cons([bcond, "lo", ".Lr5a_ps_dct"], _Th17),
    _Th19 = al_cons([lbl, ".Lr5a_ps_dcl"], _Th18),
    _Th20 = al_cons([cbz, 5, ".Lr5a_ps_dcd"], _Th19),
    _Th21 = al_cons(['sub-i', 6, 1, 1], _Th20),
    _Th22 = al_cons([movz, 7, 0, 0], _Th21),
    _Th23 = al_cons([lbl, ".Lr5a_ps_dclp"], _Th22),
    _Th24 = al_cons(['ldr-b', 8, 6, 0], _Th23),
    _Th25 = al_cons(['add-r', 0, 0, 8], _Th24),
    _Th26 = al_cons(['add-r', 6, 6, 2], _Th25),
    _Th27 = al_cons(['add-i', 7, 7, 1], _Th26),
    _Th28 = al_cons(['cmp-r', 7, 3], _Th27),
    _Th29 = al_cons([bcond, "lo", ".Lr5a_ps_dclp"], _Th28),
    _Th30 = al_cons([lbl, ".Lr5a_ps_dcd"], _Th29),
    _Th31 = al_cons(['and-r', 6, 4, 5], _Th30),
    _Th32 = al_cons([cbz, 6, ".Lr5a_ps_dco"], _Th31),
    _Th33 = al_cons(['add-r', 0, 0, 3], _Th32),
    _Th34 = al_cons([movz, 6, 4, 0], _Th33),
    _Th35 = al_cons(['cmp-i', 3, 16], _Th34),
    _Th36 = al_cons([bcond, "ne", ".Lr5a_ps_sh"], _Th35),
    _Th37 = al_cons([movz, 6, 5, 0], _Th36),
    _Th38 = al_cons([b, ".Lr5a_ps_sh"], _Th37),
    _Th39 = al_cons([lbl, ".Lr5a_ps_dco"], _Th38),
    _Th40 = al_cons([ubfm, 7, 3, 1, 63], _Th39),
    _Th41 = al_cons(['add-r', 0, 0, 7], _Th40),
    _Th42 = al_cons([movz, 6, 3, 0], _Th41),
    _Th43 = al_cons(['cmp-i', 3, 16], _Th42),
    _Th44 = al_cons([bcond, "ne", ".Lr5a_ps_sh"], _Th43),
    _Th45 = al_cons([movz, 6, 4, 0], _Th44),
    _Th46 = al_cons([lbl, ".Lr5a_ps_sh"], _Th45),
    _Th47 = al_cons([lsrv, 0, 0, 6], _Th46),
    _Th48 = al_cons([lbl, ".Lr5a_ps_fill"], _Th47),
    _Th49 = al_cons([ubfm, 0, 0, 0, 7], _Th48),
    _Th50 = al_cons(['orr-r-lsl', 0, 0, 0, 8], _Th49),
    _Th51 = al_cons(['orr-r-lsl', 0, 0, 0, 16], _Th50),
    _Th52 = al_cons(['orr-r-lsl', 0, 0, 0, 32], _Th51),
    _Th53 = al_cons(['mov-rr', 6, 1], _Th52),
    _Th54 = al_cons(['mov-rr', 7, 3], _Th53),
    _Th55 = al_cons(['cmp-i', 3, 16], _Th54),
    _Th56 = al_cons([bcond, "ne", ".Lr5a_ps_f8"], _Th55),
    _Th57 = al_cons([lbl, ".Lr5a_ps_f16"], _Th56),
    _Th58 = al_cons(['str-x', 0, 6, 0], _Th57),
    _Th59 = al_cons(['str-x', 0, 6, 8], _Th58),
    _Th60 = al_cons(['add-r', 6, 6, 2], _Th59),
    _Th61 = al_cons(['sub-i', 7, 7, 1], _Th60),
    _Th62 = al_cons([cbnz, 7, ".Lr5a_ps_f16"], _Th61),
    _Th63 = al_cons([ret], _Th62),
    _Th64 = al_cons([lbl, ".Lr5a_ps_f8"], _Th63),
    _Th65 = al_cons(['str-x', 0, 6, 0], _Th64),
    _Th66 = al_cons(['add-r', 6, 6, 2], _Th65),
    _Th67 = al_cons(['sub-i', 7, 7, 1], _Th66),
    _Th68 = al_cons([cbnz, 7, ".Lr5a_ps_f8"], _Th67),
    _Th69 = al_cons([ret], _Th68),
    _Th70 = al_cons([lbl, ".Lr5a_ps_nv"], _Th69),
    _Th71 = al_cons(['cmp-i', 0, 2], _Th70),
    _Th72 = al_cons([bcond, "ne", ".Lr5a_ps_nh"], _Th71),
    _Th73 = al_cons([cbnz, 4, ".Lr5a_ps_vt"], _Th72),
    _Th74 = al_cons([movz, 0, 127, 0], _Th73),
    _Th75 = al_cons([b, ".Lr5a_ps_fill"], _Th74),
    _Th76 = al_cons([lbl, ".Lr5a_ps_vt"], _Th75),
    _Th77 = al_cons(['sub-r', 8, 1, 2], _Th76),
    _Th78 = al_cons(['mov-rr', 6, 1], _Th77),
    _Th79 = al_cons(['mov-rr', 7, 3], _Th78),
    _Th80 = al_cons(['cmp-i', 3, 16], _Th79),
    _Th81 = al_cons([bcond, "ne", ".Lr5a_ps_v8"], _Th80),
    _Th82 = al_cons(['ldr-q', 0, 8, 0], _Th81),
    _Th83 = al_cons([lbl, ".Lr5a_ps_v16"], _Th82),
    _Th84 = al_cons(['str-q', 0, 6, 0], _Th83),
    _Th85 = al_cons(['add-r', 6, 6, 2], _Th84),
    _Th86 = al_cons(['sub-i', 7, 7, 1], _Th85),
    _Th87 = al_cons([cbnz, 7, ".Lr5a_ps_v16"], _Th86),
    _Th88 = al_cons([ret], _Th87),
    _Th89 = al_cons([lbl, ".Lr5a_ps_v8"], _Th88),
    _Th90 = al_cons(['ldr-x', 0, 8, 0], _Th89),
    _Th91 = al_cons([lbl, ".Lr5a_ps_v8l"], _Th90),
    _Th92 = al_cons(['str-x', 0, 6, 0], _Th91),
    _Th93 = al_cons(['add-r', 6, 6, 2], _Th92),
    _Th94 = al_cons(['sub-i', 7, 7, 1], _Th93),
    _Th95 = al_cons([cbnz, 7, ".Lr5a_ps_v8l"], _Th94),
    _Th96 = al_cons([ret], _Th95),
    _Th97 = al_cons([lbl, ".Lr5a_ps_nh"], _Th96),
    _Th98 = al_cons(['cmp-i', 0, 3], _Th97),
    _Th99 = al_cons([bcond, "ne", ".Lr5a_ps_tm"], _Th98),
    _Th100 = al_cons([cbnz, 5, ".Lr5a_ps_hl"], _Th99),
    _Th101 = al_cons([movz, 0, 129, 0], _Th100),
    _Th102 = al_cons([b, ".Lr5a_ps_fill"], _Th101),
    _Th103 = al_cons([lbl, ".Lr5a_ps_hl"], _Th102),
    _Th104 = al_cons(['mov-rr', 6, 1], _Th103),
    _Th105 = al_cons(['mov-rr', 7, 3], _Th104),
    _Th106 = al_cons([lbl, ".Lr5a_ps_hlp"], _Th105),
    _Th107 = al_cons(['sub-i', 8, 6, 1], _Th106),
    _Th108 = al_cons(['ldr-b', 0, 8, 0], _Th107),
    _Th109 = al_cons(['orr-r-lsl', 0, 0, 0, 8], _Th108),
    _Th110 = al_cons(['orr-r-lsl', 0, 0, 0, 16], _Th109),
    _Th111 = al_cons(['orr-r-lsl', 0, 0, 0, 32], _Th110),
    _Th112 = al_cons(['str-x', 0, 6, 0], _Th111),
    _Th113 = al_cons(['cmp-i', 3, 16], _Th112),
    _Th114 = al_cons([bcond, "ne", ".Lr5a_ps_hn"], _Th113),
    _Th115 = al_cons(['str-x', 0, 6, 8], _Th114),
    _Th116 = al_cons([lbl, ".Lr5a_ps_hn"], _Th115),
    _Th117 = al_cons(['add-r', 6, 6, 2], _Th116),
    _Th118 = al_cons(['sub-i', 7, 7, 1], _Th117),
    _Th119 = al_cons([cbnz, 7, ".Lr5a_ps_hlp"], _Th118),
    _Th120 = al_cons([ret], _Th119),
    _Th121 = al_cons([lbl, ".Lr5a_ps_tm"], _Th120),
    _Th122 = al_cons([movz, 9, 127, 0], _Th121),
    _Th123 = al_cons([cbz, 4, ".Lr5a_ps_tlok"], _Th122),
    _Th124 = al_cons([movz, 9, 129, 0], _Th123),
    _Th125 = al_cons([cbz, 5, ".Lr5a_ps_tlok"], _Th124),
    _Th126 = al_cons(['sub-r', 8, 1, 2], _Th125),
    _Th127 = al_cons(['sub-i', 8, 8, 1], _Th126),
    _Th128 = al_cons(['ldr-b', 9, 8, 0], _Th127),
    _Th129 = al_cons([lbl, ".Lr5a_ps_tlok"], _Th128),
    _Th130 = al_cons(['sub-r', 10, 1, 2], _Th129),
    _Th131 = al_cons(['mov-rr', 6, 1], _Th130),
    _Th132 = al_cons([movz, 7, 0, 0], _Th131),
    _Th133 = al_cons([lbl, ".Lr5a_ps_tmr"], _Th132),
    _Th134 = al_cons([movz, 11, 129, 0], _Th133),
    _Th135 = al_cons([cbz, 5, ".Lr5a_ps_tml"], _Th134),
    _Th136 = al_cons(['sub-i', 8, 6, 1], _Th135),
    _Th137 = al_cons(['ldr-b', 11, 8, 0], _Th136),
    _Th138 = al_cons([lbl, ".Lr5a_ps_tml"], _Th137),
    _Th139 = al_cons(['sub-r', 11, 11, 9], _Th138),
    _Th140 = al_cons([movz, 12, 0, 0], _Th139),
    _Th141 = al_cons([lbl, ".Lr5a_ps_tmc"], _Th140),
    _Th142 = al_cons([movz, 13, 127, 0], _Th141),
    _Th143 = al_cons([cbz, 4, ".Lr5a_ps_tmt"], _Th142),
    _Th144 = al_cons(['ldr-rb', 13, 10, 12, 0], _Th143),
    _Th145 = al_cons([lbl, ".Lr5a_ps_tmt"], _Th144),
    _Th146 = al_cons(['add-r', 13, 13, 11], _Th145),
    _Th147 = al_cons(['cmp-i', 13, 0], _Th146),
    _Th148 = al_cons([bcond, "ge", ".Lr5a_ps_tc0"], _Th147),
    _Th149 = al_cons([movz, 13, 0, 0], _Th148),
    _Th150 = al_cons([lbl, ".Lr5a_ps_tc0"], _Th149),
    _Th151 = al_cons(['cmp-i', 13, 255], _Th150),
    _Th152 = al_cons([bcond, "le", ".Lr5a_ps_tc1"], _Th151),
    _Th153 = al_cons([movz, 13, 255, 0], _Th152),
    _Th154 = al_cons([lbl, ".Lr5a_ps_tc1"], _Th153),
    _Th155 = al_cons(['str-rb', 13, 6, 12, 0], _Th154),
    _Th156 = al_cons(['add-i', 12, 12, 1], _Th155),
    _Th157 = al_cons(['cmp-r', 12, 3], _Th156),
    _Th158 = al_cons([bcond, "lo", ".Lr5a_ps_tmc"], _Th157),
    _Th159 = al_cons(['add-r', 6, 6, 2], _Th158),
    _Th160 = al_cons(['add-i', 7, 7, 1], _Th159),
    _Th161 = al_cons(['cmp-r', 7, 3], _Th160),
    _Th162 = al_cons([bcond, "lo", ".Lr5a_ps_tmr"], _Th161),
    al_cons([ret], _Th162).

%% Helper emitting 1-row 4-byte store of `(r0 | r1<<8 | r2<<16 | r3<<24)` to [x1 + row*x2] for AArch64 4x4 VP8 pred.
% local
xa_r5a_p4_strow(R0, R1, R2, R3, Row, Acc) ->
    A1 = begin
        _Th1 = Acc,
        _Th2 = al_cons(['orr-r-lsl', 15, R0, R1, 8], _Th1),
        _Th3 = al_cons(['orr-r-lsl', 15, 15, R2, 16], _Th2),
        al_cons(['orr-r-lsl', 15, 15, R3, 24], _Th3)
    end,
    case (Row == 0) of
        true -> al_cons(['str-w', 15, 1, 0], A1);
        false -> [['str-w', 15, 1, 0] | al_cons(['add-r', 1, 1, 2], A1)]
    end.

%% Helper computing avg2(b[i], b[j]) -> rd from 13-byte border at [sp+0..12] (clobbers x14, x15).
% local
xa_r5a_p4_a2(Rd, I, J, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons(['ldr-b', Rd, 31, I], _Th1),
    _Th3 = al_cons(['ldr-b', 14, 31, J], _Th2),
    _Th4 = al_cons(['add-r', Rd, Rd, 14], _Th3),
    _Th5 = al_cons(['add-i', Rd, Rd, 1], _Th4),
    al_cons([ubfm, Rd, Rd, 1, 63], _Th5).

%% Helper computing avg3(b[i], b[j], b[k]) -> rd from 13-byte border at [sp+0..12] (clobbers x14, x15).
% local
xa_r5a_p4_a3(Rd, I, J, K, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons(['ldr-b', Rd, 31, I], _Th1),
    _Th3 = al_cons(['ldr-b', 14, 31, J], _Th2),
    _Th4 = al_cons(['ldr-b', 15, 31, K], _Th3),
    _Th5 = al_cons(['add-r-lsl', Rd, Rd, 14, 1], _Th4),
    _Th6 = al_cons(['add-r', Rd, Rd, 15], _Th5),
    _Th7 = al_cons(['add-i', Rd, Rd, 2], _Th6),
    al_cons([ubfm, Rd, Rd, 2, 63], _Th7).

%% Emit exact RFC 6386 4x4 VP8 intra predictor `.Lr5a_p4(x0=mode, x1=dst, x2=stride, x3=flags)` part A: border + modes 0..4!
% local
xa_r5a_vp8_pred4x4_a(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".Lr5a_p4"], _Th1),
    _Th3 = al_cons(['sub-i', 31, 31, 32], _Th2),
    _Th4 = al_cons([ubfm, 4, 3, 1, 1], _Th3),
    _Th5 = al_cons([cbnz, 4, ".Lr5a_p4_hl"], _Th4),
    _Th6 = al_cons([movz, 4, 33153, 0], _Th5),
    _Th7 = al_cons(['orr-r-lsl', 4, 4, 4, 16], _Th6),
    _Th8 = al_cons(['str-w', 4, 31, 0], _Th7),
    _Th9 = al_cons([b, ".Lr5a_p4_td"], _Th8),
    _Th10 = al_cons([lbl, ".Lr5a_p4_hl"], _Th9),
    _Th11 = al_cons(['sub-i', 5, 1, 1], _Th10),
    _Th12 = al_cons(['ldr-b', 6, 5, 0], _Th11),
    _Th13 = al_cons(['str-b', 6, 31, 3], _Th12),
    _Th14 = al_cons(['add-r', 5, 5, 2], _Th13),
    _Th15 = al_cons(['ldr-b', 6, 5, 0], _Th14),
    _Th16 = al_cons(['str-b', 6, 31, 2], _Th15),
    _Th17 = al_cons(['add-r', 5, 5, 2], _Th16),
    _Th18 = al_cons(['ldr-b', 6, 5, 0], _Th17),
    _Th19 = al_cons(['str-b', 6, 31, 1], _Th18),
    _Th20 = al_cons(['add-r', 5, 5, 2], _Th19),
    _Th21 = al_cons(['ldr-b', 6, 5, 0], _Th20),
    _Th22 = al_cons(['str-b', 6, 31, 0], _Th21),
    _Th23 = al_cons([lbl, ".Lr5a_p4_td"], _Th22),
    _Th24 = al_cons([ubfm, 4, 3, 0, 0], _Th23),
    _Th25 = al_cons([cbnz, 4, ".Lr5a_p4_ht"], _Th24),
    _Th26 = al_cons([movz, 4, 127, 0], _Th25),
    _Th27 = al_cons(['str-b', 4, 31, 4], _Th26),
    _Th28 = al_cons(['orr-r-lsl', 4, 4, 4, 8], _Th27),
    _Th29 = al_cons(['orr-r-lsl', 4, 4, 4, 16], _Th28),
    _Th30 = al_cons(['stur-w', 4, 31, 5], _Th29),
    _Th31 = al_cons(['stur-w', 4, 31, 9], _Th30),
    _Th32 = al_cons([b, ".Lr5a_p4_go"], _Th31),
    _Th33 = al_cons([lbl, ".Lr5a_p4_ht"], _Th32),
    _Th34 = al_cons(['sub-r', 5, 1, 2], _Th33),
    _Th35 = al_cons(['ldr-w', 6, 5, 0], _Th34),
    _Th36 = al_cons(['stur-w', 6, 31, 5], _Th35),
    _Th37 = al_cons([movz, 6, 129, 0], _Th36),
    _Th38 = al_cons([ubfm, 4, 3, 1, 1], _Th37),
    _Th39 = al_cons([cbz, 4, ".Lr5a_p4_ast"], _Th38),
    _Th40 = al_cons(['sub-i', 7, 5, 1], _Th39),
    _Th41 = al_cons(['ldr-b', 6, 7, 0], _Th40),
    _Th42 = al_cons([lbl, ".Lr5a_p4_ast"], _Th41),
    _Th43 = al_cons(['str-b', 6, 31, 4], _Th42),
    _Th44 = al_cons([ubfm, 4, 3, 2, 2], _Th43),
    _Th45 = al_cons([cbnz, 4, ".Lr5a_p4_tr0"], _Th44),
    _Th46 = al_cons([ubfm, 4, 3, 3, 3], _Th45),
    _Th47 = al_cons([cbnz, 4, ".Lr5a_p4_tr1"], _Th46),
    _Th48 = al_cons([movz, 6, 127, 0], _Th47),
    _Th49 = al_cons(['orr-r-lsl', 6, 6, 6, 8], _Th48),
    _Th50 = al_cons(['orr-r-lsl', 6, 6, 6, 16], _Th49),
    _Th51 = al_cons(['stur-w', 6, 31, 9], _Th50),
    _Th52 = al_cons([b, ".Lr5a_p4_go"], _Th51),
    _Th53 = al_cons([lbl, ".Lr5a_p4_tr1"], _Th52),
    _Th54 = al_cons([ubfm, 6, 3, 5, 6], _Th53),
    _Th55 = al_cons([ubfm, 6, 6, 62, 61], _Th54),
    _Th56 = al_cons([mul, 6, 6, 2], _Th55),
    _Th57 = al_cons(['sub-r', 5, 5, 6], _Th56),
    _Th58 = al_cons([ubfm, 4, 3, 4, 4], _Th57),
    _Th59 = al_cons([cbnz, 4, ".Lr5a_p4_tr0"], _Th58),
    _Th60 = al_cons(['ldr-b', 6, 5, 3], _Th59),
    _Th61 = al_cons(['orr-r-lsl', 6, 6, 6, 8], _Th60),
    _Th62 = al_cons(['orr-r-lsl', 6, 6, 6, 16], _Th61),
    _Th63 = al_cons(['stur-w', 6, 31, 9], _Th62),
    _Th64 = al_cons([b, ".Lr5a_p4_go"], _Th63),
    _Th65 = al_cons([lbl, ".Lr5a_p4_tr0"], _Th64),
    _Th66 = al_cons(['ldr-w', 6, 5, 4], _Th65),
    _Th67 = al_cons(['stur-w', 6, 31, 9], _Th66),
    _Th68 = al_cons([lbl, ".Lr5a_p4_go"], _Th67),
    _Th69 = al_cons([cbnz, 0, ".Lr5a_p4_m1"], _Th68),
    _Th70 = al_cons(['ldr-b', 4, 31, 0], _Th69),
    _Th71 = al_cons(['ldr-b', 5, 31, 1], _Th70),
    _Th72 = al_cons(['add-r', 4, 4, 5], _Th71),
    _Th73 = al_cons(['ldr-b', 5, 31, 2], _Th72),
    _Th74 = al_cons(['add-r', 4, 4, 5], _Th73),
    _Th75 = al_cons(['ldr-b', 5, 31, 3], _Th74),
    _Th76 = al_cons(['add-r', 4, 4, 5], _Th75),
    _Th77 = al_cons(['ldr-b', 5, 31, 5], _Th76),
    _Th78 = al_cons(['add-r', 4, 4, 5], _Th77),
    _Th79 = al_cons(['ldr-b', 5, 31, 6], _Th78),
    _Th80 = al_cons(['add-r', 4, 4, 5], _Th79),
    _Th81 = al_cons(['ldr-b', 5, 31, 7], _Th80),
    _Th82 = al_cons(['add-r', 4, 4, 5], _Th81),
    _Th83 = al_cons(['ldr-b', 5, 31, 8], _Th82),
    _Th84 = al_cons(['add-r', 4, 4, 5], _Th83),
    _Th85 = al_cons(['add-i', 4, 4, 4], _Th84),
    _Th86 = al_cons([ubfm, 4, 4, 3, 63], _Th85),
    _Th87 = al_cons(['orr-r-lsl', 4, 4, 4, 8], _Th86),
    _Th88 = al_cons(['orr-r-lsl', 4, 4, 4, 16], _Th87),
    _Th89 = al_cons(['str-w', 4, 1, 0], _Th88),
    _Th90 = al_cons(['add-r', 1, 1, 2], _Th89),
    _Th91 = al_cons(['str-w', 4, 1, 0], _Th90),
    _Th92 = al_cons(['add-r', 1, 1, 2], _Th91),
    _Th93 = al_cons(['str-w', 4, 1, 0], _Th92),
    _Th94 = al_cons(['add-r', 1, 1, 2], _Th93),
    _Th95 = al_cons(['str-w', 4, 1, 0], _Th94),
    _Th96 = al_cons([b, ".Lr5a_p4_dn"], _Th95),
    _Th97 = al_cons([lbl, ".Lr5a_p4_m1"], _Th96),
    _Th98 = al_cons(['cmp-i', 0, 1], _Th97),
    _Th99 = al_cons([bcond, "ne", ".Lr5a_p4_m2"], _Th98),
    _Th100 = al_cons(['ldr-b', 4, 31, 4], _Th99),
    _Th101 = al_cons([movz, 5, 0, 0], _Th100),
    _Th102 = al_cons([lbl, ".Lr5a_p4_tmr"], _Th101),
    _Th103 = al_cons([movz, 6, 3, 0], _Th102),
    _Th104 = al_cons(['sub-r', 6, 6, 5], _Th103),
    _Th105 = al_cons(['add-i', 7, 31, 0], _Th104),
    _Th106 = al_cons(['ldr-rb', 6, 7, 6, 0], _Th105),
    _Th107 = al_cons(['sub-r', 6, 6, 4], _Th106),
    _Th108 = al_cons([movz, 8, 0, 0], _Th107),
    _Th109 = al_cons([lbl, ".Lr5a_p4_tmc"], _Th108),
    _Th110 = al_cons(['add-i', 7, 31, 5], _Th109),
    _Th111 = al_cons(['ldr-rb', 9, 7, 8, 0], _Th110),
    _Th112 = al_cons(['add-r', 9, 9, 6], _Th111),
    _Th113 = al_cons(['cmp-i', 9, 0], _Th112),
    _Th114 = al_cons([bcond, "ge", ".Lr5a_p4_t0"], _Th113),
    _Th115 = al_cons([movz, 9, 0, 0], _Th114),
    _Th116 = al_cons([lbl, ".Lr5a_p4_t0"], _Th115),
    _Th117 = al_cons(['cmp-i', 9, 255], _Th116),
    _Th118 = al_cons([bcond, "le", ".Lr5a_p4_t1"], _Th117),
    _Th119 = al_cons([movz, 9, 255, 0], _Th118),
    _Th120 = al_cons([lbl, ".Lr5a_p4_t1"], _Th119),
    _Th121 = al_cons(['str-rb', 9, 1, 8, 0], _Th120),
    _Th122 = al_cons(['add-i', 8, 8, 1], _Th121),
    _Th123 = al_cons(['cmp-i', 8, 4], _Th122),
    _Th124 = al_cons([bcond, "lo", ".Lr5a_p4_tmc"], _Th123),
    _Th125 = al_cons(['add-r', 1, 1, 2], _Th124),
    _Th126 = al_cons(['add-i', 5, 5, 1], _Th125),
    _Th127 = al_cons(['cmp-i', 5, 4], _Th126),
    _Th128 = al_cons([bcond, "lo", ".Lr5a_p4_tmr"], _Th127),
    _Th129 = al_cons([b, ".Lr5a_p4_dn"], _Th128),
    _Th130 = al_cons([lbl, ".Lr5a_p4_m2"], _Th129),
    _Th131 = al_cons(['cmp-i', 0, 2], _Th130),
    _Th132 = al_cons([bcond, "ne", ".Lr5a_p4_m3"], _Th131),
    _Th133 = xa_r5a_p4_a3(4, 4, 5, 6, _Th132),
    _Th134 = xa_r5a_p4_a3(5, 5, 6, 7, _Th133),
    _Th135 = xa_r5a_p4_a3(6, 6, 7, 8, _Th134),
    _Th136 = xa_r5a_p4_a3(7, 7, 8, 9, _Th135),
    _Th137 = al_cons(['orr-r-lsl', 4, 4, 5, 8], _Th136),
    _Th138 = al_cons(['orr-r-lsl', 4, 4, 6, 16], _Th137),
    _Th139 = al_cons(['orr-r-lsl', 4, 4, 7, 24], _Th138),
    _Th140 = al_cons(['str-w', 4, 1, 0], _Th139),
    _Th141 = al_cons(['add-r', 1, 1, 2], _Th140),
    _Th142 = al_cons(['str-w', 4, 1, 0], _Th141),
    _Th143 = al_cons(['add-r', 1, 1, 2], _Th142),
    _Th144 = al_cons(['str-w', 4, 1, 0], _Th143),
    _Th145 = al_cons(['add-r', 1, 1, 2], _Th144),
    _Th146 = al_cons(['str-w', 4, 1, 0], _Th145),
    _Th147 = al_cons([b, ".Lr5a_p4_dn"], _Th146),
    _Th148 = al_cons([lbl, ".Lr5a_p4_m3"], _Th147),
    _Th149 = al_cons(['cmp-i', 0, 3], _Th148),
    _Th150 = al_cons([bcond, "ne", ".Lr5a_p4_m4"], _Th149),
    _Th151 = xa_r5a_p4_a3(4, 4, 3, 2, _Th150),
    _Th152 = al_cons(['orr-r-lsl', 4, 4, 4, 8], _Th151),
    _Th153 = al_cons(['orr-r-lsl', 4, 4, 4, 16], _Th152),
    _Th154 = al_cons(['str-w', 4, 1, 0], _Th153),
    _Th155 = xa_r5a_p4_a3(4, 3, 2, 1, _Th154),
    _Th156 = al_cons(['orr-r-lsl', 4, 4, 4, 8], _Th155),
    _Th157 = al_cons(['orr-r-lsl', 4, 4, 4, 16], _Th156),
    _Th158 = al_cons(['add-r', 1, 1, 2], _Th157),
    _Th159 = al_cons(['str-w', 4, 1, 0], _Th158),
    _Th160 = xa_r5a_p4_a3(4, 2, 1, 0, _Th159),
    _Th161 = al_cons(['orr-r-lsl', 4, 4, 4, 8], _Th160),
    _Th162 = al_cons(['orr-r-lsl', 4, 4, 4, 16], _Th161),
    _Th163 = al_cons(['add-r', 1, 1, 2], _Th162),
    _Th164 = al_cons(['str-w', 4, 1, 0], _Th163),
    _Th165 = xa_r5a_p4_a3(4, 1, 0, 0, _Th164),
    _Th166 = al_cons(['orr-r-lsl', 4, 4, 4, 8], _Th165),
    _Th167 = al_cons(['orr-r-lsl', 4, 4, 4, 16], _Th166),
    _Th168 = al_cons(['add-r', 1, 1, 2], _Th167),
    _Th169 = al_cons(['str-w', 4, 1, 0], _Th168),
    _Th170 = al_cons([b, ".Lr5a_p4_dn"], _Th169),
    _Th171 = al_cons([lbl, ".Lr5a_p4_m4"], _Th170),
    _Th172 = al_cons(['cmp-i', 0, 4], _Th171),
    _Th173 = al_cons([bcond, "ne", ".Lr5a_p4_m5"], _Th172),
    _Th174 = xa_r5a_p4_a3(4, 0, 1, 2, _Th173),
    _Th175 = xa_r5a_p4_a3(5, 1, 2, 3, _Th174),
    _Th176 = xa_r5a_p4_a3(6, 2, 3, 4, _Th175),
    _Th177 = xa_r5a_p4_a3(7, 3, 4, 5, _Th176),
    _Th178 = xa_r5a_p4_a3(8, 4, 5, 6, _Th177),
    _Th179 = xa_r5a_p4_a3(9, 5, 6, 7, _Th178),
    _Th180 = xa_r5a_p4_a3(10, 6, 7, 8, _Th179),
    _Th181 = xa_r5a_p4_strow(7, 8, 9, 10, 0, _Th180),
    _Th182 = xa_r5a_p4_strow(6, 7, 8, 9, 1, _Th181),
    _Th183 = xa_r5a_p4_strow(5, 6, 7, 8, 2, _Th182),
    _Th184 = xa_r5a_p4_strow(4, 5, 6, 7, 3, _Th183),
    al_cons([b, ".Lr5a_p4_dn"], _Th184).

%% Emit exact RFC 6386 4x4 VP8 intra predictor `.Lr5a_p4` part B: modes 5..9 (VR, LD, VL, HD, HU) + exit!
% local
xa_r5a_vp8_pred4x4_b(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".Lr5a_p4_m5"], _Th1),
    _Th3 = al_cons(['cmp-i', 0, 5], _Th2),
    _Th4 = al_cons([bcond, "ne", ".Lr5a_p4_m6"], _Th3),
    _Th5 = xa_r5a_p4_a2(4, 4, 5, _Th4),
    _Th6 = xa_r5a_p4_a2(5, 5, 6, _Th5),
    _Th7 = xa_r5a_p4_a2(6, 6, 7, _Th6),
    _Th8 = xa_r5a_p4_a2(7, 7, 8, _Th7),
    _Th9 = xa_r5a_p4_a3(8, 1, 2, 3, _Th8),
    _Th10 = xa_r5a_p4_a3(9, 2, 3, 4, _Th9),
    _Th11 = xa_r5a_p4_a3(10, 3, 4, 5, _Th10),
    _Th12 = xa_r5a_p4_a3(11, 4, 5, 6, _Th11),
    _Th13 = xa_r5a_p4_a3(12, 5, 6, 7, _Th12),
    _Th14 = xa_r5a_p4_a3(13, 6, 7, 8, _Th13),
    _Th15 = xa_r5a_p4_strow(4, 5, 6, 7, 0, _Th14),
    _Th16 = xa_r5a_p4_strow(10, 11, 12, 13, 1, _Th15),
    _Th17 = xa_r5a_p4_strow(9, 4, 5, 6, 2, _Th16),
    _Th18 = xa_r5a_p4_strow(8, 10, 11, 12, 3, _Th17),
    _Th19 = al_cons([b, ".Lr5a_p4_dn"], _Th18),
    _Th20 = al_cons([lbl, ".Lr5a_p4_m6"], _Th19),
    _Th21 = al_cons(['cmp-i', 0, 6], _Th20),
    _Th22 = al_cons([bcond, "ne", ".Lr5a_p4_m7"], _Th21),
    _Th23 = xa_r5a_p4_a3(4, 5, 6, 7, _Th22),
    _Th24 = xa_r5a_p4_a3(5, 6, 7, 8, _Th23),
    _Th25 = xa_r5a_p4_a3(6, 7, 8, 9, _Th24),
    _Th26 = xa_r5a_p4_a3(7, 8, 9, 10, _Th25),
    _Th27 = xa_r5a_p4_a3(8, 9, 10, 11, _Th26),
    _Th28 = xa_r5a_p4_a3(9, 10, 11, 12, _Th27),
    _Th29 = xa_r5a_p4_a3(10, 11, 12, 12, _Th28),
    _Th30 = xa_r5a_p4_strow(4, 5, 6, 7, 0, _Th29),
    _Th31 = xa_r5a_p4_strow(5, 6, 7, 8, 1, _Th30),
    _Th32 = xa_r5a_p4_strow(6, 7, 8, 9, 2, _Th31),
    _Th33 = xa_r5a_p4_strow(7, 8, 9, 10, 3, _Th32),
    _Th34 = al_cons([b, ".Lr5a_p4_dn"], _Th33),
    _Th35 = al_cons([lbl, ".Lr5a_p4_m7"], _Th34),
    _Th36 = al_cons(['cmp-i', 0, 7], _Th35),
    _Th37 = al_cons([bcond, "ne", ".Lr5a_p4_m8"], _Th36),
    _Th38 = xa_r5a_p4_a2(4, 5, 6, _Th37),
    _Th39 = xa_r5a_p4_a2(5, 6, 7, _Th38),
    _Th40 = xa_r5a_p4_a2(6, 7, 8, _Th39),
    _Th41 = xa_r5a_p4_a2(7, 8, 9, _Th40),
    _Th42 = xa_r5a_p4_a3(8, 5, 6, 7, _Th41),
    _Th43 = xa_r5a_p4_a3(9, 6, 7, 8, _Th42),
    _Th44 = xa_r5a_p4_a3(10, 7, 8, 9, _Th43),
    _Th45 = xa_r5a_p4_a3(11, 8, 9, 10, _Th44),
    _Th46 = xa_r5a_p4_a3(12, 9, 10, 11, _Th45),
    _Th47 = xa_r5a_p4_a3(13, 10, 11, 12, _Th46),
    _Th48 = xa_r5a_p4_strow(4, 5, 6, 7, 0, _Th47),
    _Th49 = xa_r5a_p4_strow(8, 9, 10, 11, 1, _Th48),
    _Th50 = xa_r5a_p4_strow(5, 6, 7, 12, 2, _Th49),
    _Th51 = xa_r5a_p4_strow(9, 10, 11, 13, 3, _Th50),
    _Th52 = al_cons([b, ".Lr5a_p4_dn"], _Th51),
    _Th53 = al_cons([lbl, ".Lr5a_p4_m8"], _Th52),
    _Th54 = al_cons(['cmp-i', 0, 8], _Th53),
    _Th55 = al_cons([bcond, "ne", ".Lr5a_p4_m9"], _Th54),
    _Th56 = xa_r5a_p4_a2(4, 3, 4, _Th55),
    _Th57 = xa_r5a_p4_a2(5, 2, 3, _Th56),
    _Th58 = xa_r5a_p4_a2(6, 1, 2, _Th57),
    _Th59 = xa_r5a_p4_a2(7, 0, 1, _Th58),
    _Th60 = xa_r5a_p4_a3(8, 2, 3, 4, _Th59),
    _Th61 = xa_r5a_p4_a3(9, 3, 4, 5, _Th60),
    _Th62 = xa_r5a_p4_a3(10, 4, 5, 6, _Th61),
    _Th63 = xa_r5a_p4_a3(11, 5, 6, 7, _Th62),
    _Th64 = xa_r5a_p4_a3(12, 1, 2, 3, _Th63),
    _Th65 = xa_r5a_p4_a3(13, 0, 1, 2, _Th64),
    _Th66 = xa_r5a_p4_strow(4, 9, 10, 11, 0, _Th65),
    _Th67 = xa_r5a_p4_strow(5, 8, 4, 9, 1, _Th66),
    _Th68 = xa_r5a_p4_strow(6, 12, 5, 8, 2, _Th67),
    _Th69 = xa_r5a_p4_strow(7, 13, 6, 12, 3, _Th68),
    _Th70 = al_cons([b, ".Lr5a_p4_dn"], _Th69),
    _Th71 = al_cons([lbl, ".Lr5a_p4_m9"], _Th70),
    _Th72 = xa_r5a_p4_a2(4, 3, 2, _Th71),
    _Th73 = xa_r5a_p4_a2(5, 2, 1, _Th72),
    _Th74 = xa_r5a_p4_a2(6, 1, 0, _Th73),
    _Th75 = xa_r5a_p4_a3(7, 3, 2, 1, _Th74),
    _Th76 = xa_r5a_p4_a3(8, 2, 1, 0, _Th75),
    _Th77 = xa_r5a_p4_a3(9, 1, 0, 0, _Th76),
    _Th78 = al_cons(['ldr-b', 10, 31, 0], _Th77),
    _Th79 = xa_r5a_p4_strow(4, 7, 5, 8, 0, _Th78),
    _Th80 = xa_r5a_p4_strow(5, 8, 6, 9, 1, _Th79),
    _Th81 = xa_r5a_p4_strow(6, 9, 10, 10, 2, _Th80),
    _Th82 = xa_r5a_p4_strow(10, 10, 10, 10, 3, _Th81),
    _Th83 = al_cons([lbl, ".Lr5a_p4_dn"], _Th82),
    _Th84 = al_cons(['add-i', 31, 31, 32], _Th83),
    al_cons([ret], _Th84).

%% Emit inline 4x4 WHT for Lr5a_vp8_res: [sp+160..191] -> tmp [sp+1024..1087] -> y2_dc [sp+160..191] + nz check!
% local
xa_r5a_vp8_wht(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([movz, 9, 0, 0], _Th1),
    _Th3 = al_cons([lbl, ".Lr5a_vf_wv"], _Th2),
    _Th4 = al_cons(['add-i', 6, 31, 160], _Th3),
    _Th5 = al_cons(['add-r-lsl', 6, 6, 9, 1], _Th4),
    _Th6 = al_cons(['ldr-h', 0, 6, 0], _Th5),
    _Th7 = al_cons([sbfm, 0, 0, 0, 15], _Th6),
    _Th8 = al_cons(['ldr-h', 1, 6, 8], _Th7),
    _Th9 = al_cons([sbfm, 1, 1, 0, 15], _Th8),
    _Th10 = al_cons(['ldr-h', 2, 6, 16], _Th9),
    _Th11 = al_cons([sbfm, 2, 2, 0, 15], _Th10),
    _Th12 = al_cons(['ldr-h', 6, 6, 24], _Th11),
    _Th13 = al_cons([sbfm, 6, 6, 0, 15], _Th12),
    _Th14 = al_cons(['add-r', 7, 0, 6], _Th13),
    _Th15 = al_cons(['sub-r', 0, 0, 6], _Th14),
    _Th16 = al_cons(['add-r', 8, 1, 2], _Th15),
    _Th17 = al_cons(['sub-r', 10, 1, 2], _Th16),
    _Th18 = al_cons(['add-i', 11, 31, 1024], _Th17),
    _Th19 = al_cons(['add-r-lsl', 11, 11, 9, 2], _Th18),
    _Th20 = al_cons(['add-r', 1, 7, 8], _Th19),
    _Th21 = al_cons(['str-w', 1, 11, 0], _Th20),
    _Th22 = al_cons(['add-r', 1, 0, 10], _Th21),
    _Th23 = al_cons(['str-w', 1, 11, 16], _Th22),
    _Th24 = al_cons(['sub-r', 1, 7, 8], _Th23),
    _Th25 = al_cons(['str-w', 1, 11, 32], _Th24),
    _Th26 = al_cons(['sub-r', 1, 0, 10], _Th25),
    _Th27 = al_cons(['str-w', 1, 11, 48], _Th26),
    _Th28 = al_cons(['add-i', 9, 9, 1], _Th27),
    _Th29 = al_cons(['cmp-i', 9, 4], _Th28),
    _Th30 = al_cons([bcond, "lo", ".Lr5a_vf_wv"], _Th29),
    _Th31 = al_cons([movz, 9, 0, 0], _Th30),
    _Th32 = al_cons([lbl, ".Lr5a_vf_wh"], _Th31),
    _Th33 = al_cons(['add-i', 11, 31, 1024], _Th32),
    _Th34 = al_cons(['add-r-lsl', 11, 11, 9, 4], _Th33),
    _Th35 = al_cons(['ldr-w', 0, 11, 0], _Th34),
    _Th36 = al_cons([sbfm, 0, 0, 0, 31], _Th35),
    _Th37 = al_cons(['add-i', 0, 0, 3], _Th36),
    _Th38 = al_cons(['ldr-w', 1, 11, 4], _Th37),
    _Th39 = al_cons([sbfm, 1, 1, 0, 31], _Th38),
    _Th40 = al_cons(['ldr-w', 2, 11, 8], _Th39),
    _Th41 = al_cons([sbfm, 2, 2, 0, 31], _Th40),
    _Th42 = al_cons(['ldr-w', 6, 11, 12], _Th41),
    _Th43 = al_cons([sbfm, 6, 6, 0, 31], _Th42),
    _Th44 = al_cons(['add-r', 7, 0, 6], _Th43),
    _Th45 = al_cons(['sub-r', 0, 0, 6], _Th44),
    _Th46 = al_cons(['add-r', 8, 1, 2], _Th45),
    _Th47 = al_cons(['sub-r', 10, 1, 2], _Th46),
    _Th48 = al_cons(['add-i', 11, 31, 160], _Th47),
    _Th49 = al_cons(['add-r-lsl', 11, 11, 9, 3], _Th48),
    _Th50 = al_cons(['add-r', 1, 7, 8], _Th49),
    _Th51 = al_cons([sbfm, 1, 1, 3, 63], _Th50),
    _Th52 = al_cons(['str-h', 1, 11, 0], _Th51),
    _Th53 = al_cons(['add-r', 1, 0, 10], _Th52),
    _Th54 = al_cons([sbfm, 1, 1, 3, 63], _Th53),
    _Th55 = al_cons(['str-h', 1, 11, 2], _Th54),
    _Th56 = al_cons(['sub-r', 1, 7, 8], _Th55),
    _Th57 = al_cons([sbfm, 1, 1, 3, 63], _Th56),
    _Th58 = al_cons(['str-h', 1, 11, 4], _Th57),
    _Th59 = al_cons(['sub-r', 1, 0, 10], _Th58),
    _Th60 = al_cons([sbfm, 1, 1, 3, 63], _Th59),
    _Th61 = al_cons(['str-h', 1, 11, 6], _Th60),
    _Th62 = al_cons(['add-i', 9, 9, 1], _Th61),
    _Th63 = al_cons(['cmp-i', 9, 4], _Th62),
    _Th64 = al_cons([bcond, "lo", ".Lr5a_vf_wh"], _Th63),
    _Th65 = al_cons(['ldr-x', 0, 31, 160], _Th64),
    _Th66 = al_cons(['ldr-x', 1, 31, 168], _Th65),
    _Th67 = al_cons(['orr-r', 0, 0, 1], _Th66),
    _Th68 = al_cons(['ldr-x', 1, 31, 176], _Th67),
    _Th69 = al_cons(['orr-r', 0, 0, 1], _Th68),
    _Th70 = al_cons(['ldr-x', 1, 31, 184], _Th69),
    _Th71 = al_cons(['orr-r', 0, 0, 1], _Th70),
    _Th72 = al_cons([cbz, 0, ".Lr5a_vf_ystart"], _Th71),
    _Th73 = al_cons(['ldr-x', 1, 31, 104], _Th72),
    _Th74 = al_cons([movz, 2, 2, 0], _Th73),
    _Th75 = al_cons(['orr-r', 1, 1, 2], _Th74),
    al_cons(['str-x', 1, 31, 104], _Th75).

%% Emit per-MB recon phase `.Lr5a_vf_recon` for Lr5a_vp8_res (Y I16x16 or I4x4 + U + V pred & 4x4 IDCT!).
% local
xa_r5a_vp8_recon(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".Lr5a_vf_recon"], _Th1),
    _Th3 = al_cons(['ldr-x', 0, 31, 96], _Th2),
    _Th4 = al_cons([cbnz, 0, ".Lr5a_vf_rif"], _Th3),
    _Th5 = al_cons(['ldr-b', 0, 21, 4], _Th4),
    _Th6 = al_cons(['ldr-x', 1, 31, 64], _Th5),
    _Th7 = al_cons(['ldr-x', 2, 31, 48], _Th6),
    _Th8 = al_cons([movz, 3, 16, 0], _Th7),
    _Th9 = al_cons(['ldr-x', 4, 31, 32], _Th8),
    _Th10 = al_cons(['ldr-x', 5, 31, 56], _Th9),
    _Th11 = al_cons(['cmp-i', 5, 0], _Th10),
    _Th12 = al_cons([cset, 5, "ne"], _Th11),
    _Th13 = al_cons([bl, ".Lr5a_psq"], _Th12),
    _Th14 = al_cons(['ldr-x', 0, 31, 104], _Th13),
    _Th15 = al_cons([ubfm, 0, 0, 1, 1], _Th14),
    _Th16 = al_cons([cbz, 0, ".Lr5a_vf_ruv"], _Th15),
    _Th17 = al_cons([movz, 27, 0, 0], _Th16),
    _Th18 = al_cons([lbl, ".Lr5a_vf_ryl"], _Th17),
    _Th19 = al_cons(['add-i', 6, 31, 192], _Th18),
    _Th20 = al_cons(['ldr-rb', 3, 6, 27, 0], _Th19),
    _Th21 = al_cons(['add-i', 0, 31, 256], _Th20),
    _Th22 = al_cons(['add-r-lsl', 0, 0, 27, 5], _Th21),
    _Th23 = al_cons(['ldr-x', 6, 31, 104], _Th22),
    _Th24 = al_cons([ubfm, 6, 6, 0, 0], _Th23),
    _Th25 = al_cons([cbz, 6, ".Lr5a_vf_ryny"], _Th24),
    _Th26 = al_cons(['add-i', 7, 31, 160], _Th25),
    _Th27 = al_cons(['add-r-lsl', 7, 7, 27, 1], _Th26),
    _Th28 = al_cons(['ldr-h', 8, 7, 0], _Th27),
    _Th29 = al_cons(['str-h', 8, 0, 0], _Th28),
    _Th30 = al_cons(['cmp-i', 3, 1], _Th29),
    _Th31 = al_cons([bcond, "gt", ".Lr5a_vf_rygo"], _Th30),
    _Th32 = al_cons([cbz, 8, ".Lr5a_vf_ryn"], _Th31),
    _Th33 = al_cons([b, ".Lr5a_vf_rygo"], _Th32),
    _Th34 = al_cons([lbl, ".Lr5a_vf_ryny"], _Th33),
    _Th35 = al_cons(['cmp-i', 3, 1], _Th34),
    _Th36 = al_cons([bcond, "le", ".Lr5a_vf_ryn"], _Th35),
    _Th37 = al_cons(['str-h', 31, 0, 0], _Th36),
    _Th38 = al_cons([lbl, ".Lr5a_vf_rygo"], _Th37),
    _Th39 = al_cons(['ldr-x', 2, 31, 48], _Th38),
    _Th40 = al_cons(['ldr-x', 1, 31, 64], _Th39),
    _Th41 = al_cons([ubfm, 6, 27, 2, 3], _Th40),
    _Th42 = al_cons([ubfm, 7, 27, 0, 1], _Th41),
    _Th43 = al_cons([mul, 6, 6, 2], _Th42),
    _Th44 = al_cons(['add-r-lsl', 1, 1, 6, 2], _Th43),
    _Th45 = al_cons(['add-r-lsl', 1, 1, 7, 2], _Th44),
    _Th46 = al_cons([bl, ".Lr5a_vi_sub"], _Th45),
    _Th47 = al_cons([lbl, ".Lr5a_vf_ryn"], _Th46),
    _Th48 = al_cons(['add-i', 27, 27, 1], _Th47),
    _Th49 = al_cons(['cmp-i', 27, 16], _Th48),
    _Th50 = al_cons([bcond, "lo", ".Lr5a_vf_ryl"], _Th49),
    _Th51 = al_cons([b, ".Lr5a_vf_ruv"], _Th50),
    _Th52 = al_cons([lbl, ".Lr5a_vf_rif"], _Th51),
    _Th53 = al_cons([movz, 27, 0, 0], _Th52),
    _Th54 = al_cons([lbl, ".Lr5a_vf_ril"], _Th53),
    _Th55 = al_cons([ubfm, 6, 27, 2, 3], _Th54),
    _Th56 = al_cons([ubfm, 7, 27, 0, 1], _Th55),
    _Th57 = al_cons(['ldr-x', 3, 31, 32], _Th56),
    _Th58 = al_cons([ubfm, 8, 3, 61, 60], _Th57),
    _Th59 = al_cons(['orr-r', 3, 3, 8], _Th58),
    _Th60 = al_cons(['ldr-x', 8, 31, 56], _Th59),
    _Th61 = al_cons([cbz, 8, ".Lr5a_vf_rfl"], _Th60),
    _Th62 = al_cons([movz, 9, 2, 0], _Th61),
    _Th63 = al_cons(['orr-r', 3, 3, 9], _Th62),
    _Th64 = al_cons([lbl, ".Lr5a_vf_rfl"], _Th63),
    _Th65 = al_cons(['add-i', 8, 8, 1], _Th64),
    _Th66 = al_cons(['ldr-x', 9, 31, 40], _Th65),
    _Th67 = al_cons(['cmp-r', 8, 9], _Th66),
    _Th68 = al_cons([bcond, "hs", ".Lr5a_vf_rfr"], _Th67),
    _Th69 = al_cons([movz, 9, 16, 0], _Th68),
    _Th70 = al_cons(['orr-r', 3, 3, 9], _Th69),
    _Th71 = al_cons([lbl, ".Lr5a_vf_rfr"], _Th70),
    _Th72 = al_cons(['orr-r-lsl', 3, 3, 6, 5], _Th71),
    _Th73 = al_cons([cbz, 6, ".Lr5a_vf_rsy"], _Th72),
    _Th74 = al_cons([movz, 9, 1, 0], _Th73),
    _Th75 = al_cons(['orr-r', 3, 3, 9], _Th74),
    _Th76 = al_cons([lbl, ".Lr5a_vf_rsy"], _Th75),
    _Th77 = al_cons([cbz, 7, ".Lr5a_vf_rsx"], _Th76),
    _Th78 = al_cons([movz, 9, 2, 0], _Th77),
    _Th79 = al_cons(['orr-r', 3, 3, 9], _Th78),
    _Th80 = al_cons([lbl, ".Lr5a_vf_rsx"], _Th79),
    _Th81 = al_cons(['cmp-i', 7, 3], _Th80),
    _Th82 = al_cons([bcond, "hs", ".Lr5a_vf_rst"], _Th81),
    _Th83 = al_cons([movz, 9, 4, 0], _Th82),
    _Th84 = al_cons(['orr-r', 3, 3, 9], _Th83),
    _Th85 = al_cons([lbl, ".Lr5a_vf_rst"], _Th84),
    _Th86 = al_cons(['add-i', 8, 21, 4], _Th85),
    _Th87 = al_cons(['ldr-rb', 0, 8, 27, 0], _Th86),
    _Th88 = al_cons(['ldr-x', 2, 31, 48], _Th87),
    _Th89 = al_cons(['ldr-x', 1, 31, 64], _Th88),
    _Th90 = al_cons([mul, 8, 6, 2], _Th89),
    _Th91 = al_cons(['add-r-lsl', 1, 1, 8, 2], _Th90),
    _Th92 = al_cons(['add-r-lsl', 1, 1, 7, 2], _Th91),
    _Th93 = al_cons([bl, ".Lr5a_p4"], _Th92),
    _Th94 = al_cons(['ldr-x', 8, 31, 104], _Th93),
    _Th95 = al_cons([ubfm, 8, 8, 1, 1], _Th94),
    _Th96 = al_cons([cbz, 8, ".Lr5a_vf_rin"], _Th95),
    _Th97 = al_cons(['add-i', 8, 31, 192], _Th96),
    _Th98 = al_cons(['ldr-rb', 3, 8, 27, 0], _Th97),
    _Th99 = al_cons([cbz, 3, ".Lr5a_vf_rin"], _Th98),
    _Th100 = al_cons(['add-i', 0, 31, 256], _Th99),
    _Th101 = al_cons(['add-r-lsl', 0, 0, 27, 5], _Th100),
    _Th102 = al_cons(['ldr-x', 2, 31, 48], _Th101),
    _Th103 = al_cons(['ldr-x', 1, 31, 64], _Th102),
    _Th104 = al_cons([ubfm, 6, 27, 2, 3], _Th103),
    _Th105 = al_cons([ubfm, 7, 27, 0, 1], _Th104),
    _Th106 = al_cons([mul, 8, 6, 2], _Th105),
    _Th107 = al_cons(['add-r-lsl', 1, 1, 8, 2], _Th106),
    _Th108 = al_cons(['add-r-lsl', 1, 1, 7, 2], _Th107),
    _Th109 = al_cons([bl, ".Lr5a_vi_sub"], _Th108),
    _Th110 = al_cons([lbl, ".Lr5a_vf_rin"], _Th109),
    _Th111 = al_cons(['add-i', 27, 27, 1], _Th110),
    _Th112 = al_cons(['cmp-i', 27, 16], _Th111),
    _Th113 = al_cons([bcond, "lo", ".Lr5a_vf_ril"], _Th112),
    _Th114 = al_cons([lbl, ".Lr5a_vf_ruv"], _Th113),
    _Th115 = al_cons(['ldr-b', 0, 21, 3], _Th114),
    _Th116 = al_cons(['ldr-x', 1, 31, 72], _Th115),
    _Th117 = al_cons(['ldr-x', 2, 31, 48], _Th116),
    _Th118 = al_cons([ubfm, 2, 2, 1, 63], _Th117),
    _Th119 = al_cons([movz, 3, 8, 0], _Th118),
    _Th120 = al_cons(['ldr-x', 4, 31, 32], _Th119),
    _Th121 = al_cons(['ldr-x', 5, 31, 56], _Th120),
    _Th122 = al_cons(['cmp-i', 5, 0], _Th121),
    _Th123 = al_cons([cset, 5, "ne"], _Th122),
    _Th124 = al_cons([bl, ".Lr5a_psq"], _Th123),
    _Th125 = al_cons(['ldr-b', 0, 21, 3], _Th124),
    _Th126 = al_cons(['ldr-x', 1, 31, 80], _Th125),
    _Th127 = al_cons(['ldr-x', 2, 31, 48], _Th126),
    _Th128 = al_cons([ubfm, 2, 2, 1, 63], _Th127),
    _Th129 = al_cons([movz, 3, 8, 0], _Th128),
    _Th130 = al_cons(['ldr-x', 4, 31, 32], _Th129),
    _Th131 = al_cons(['ldr-x', 5, 31, 56], _Th130),
    _Th132 = al_cons(['cmp-i', 5, 0], _Th131),
    _Th133 = al_cons([cset, 5, "ne"], _Th132),
    _Th134 = al_cons([bl, ".Lr5a_psq"], _Th133),
    _Th135 = al_cons(['ldr-x', 0, 31, 104], _Th134),
    _Th136 = al_cons([ubfm, 0, 0, 1, 1], _Th135),
    _Th137 = al_cons([cbz, 0, ".Lr5a_vf_mbdn"], _Th136),
    _Th138 = al_cons([movz, 27, 16, 0], _Th137),
    _Th139 = al_cons([lbl, ".Lr5a_vf_ruvl"], _Th138),
    _Th140 = al_cons(['add-i', 6, 31, 192], _Th139),
    _Th141 = al_cons(['ldr-rb', 3, 6, 27, 0], _Th140),
    _Th142 = al_cons([cbz, 3, ".Lr5a_vf_ruvn"], _Th141),
    _Th143 = al_cons(['add-i', 0, 31, 256], _Th142),
    _Th144 = al_cons(['add-r-lsl', 0, 0, 27, 5], _Th143),
    _Th145 = al_cons(['ldr-x', 2, 31, 48], _Th144),
    _Th146 = al_cons([ubfm, 2, 2, 1, 63], _Th145),
    _Th147 = al_cons(['ldr-x', 1, 31, 72], _Th146),
    _Th148 = al_cons(['cmp-i', 27, 20], _Th147),
    _Th149 = al_cons([bcond, "lo", ".Lr5a_vf_ruvp"], _Th148),
    _Th150 = al_cons(['ldr-x', 1, 31, 80], _Th149),
    _Th151 = al_cons([lbl, ".Lr5a_vf_ruvp"], _Th150),
    _Th152 = al_cons([ubfm, 6, 27, 1, 1], _Th151),
    _Th153 = al_cons([ubfm, 7, 27, 0, 0], _Th152),
    _Th154 = al_cons([mul, 6, 6, 2], _Th153),
    _Th155 = al_cons(['add-r-lsl', 1, 1, 6, 2], _Th154),
    _Th156 = al_cons(['add-r-lsl', 1, 1, 7, 2], _Th155),
    _Th157 = al_cons([bl, ".Lr5a_vi_sub"], _Th156),
    _Th158 = al_cons([lbl, ".Lr5a_vf_ruvn"], _Th157),
    _Th159 = al_cons(['add-i', 27, 27, 1], _Th158),
    _Th160 = al_cons(['cmp-i', 27, 24], _Th159),
    _Th161 = al_cons([bcond, "lo", ".Lr5a_vf_ruvl"], _Th160),
    al_cons([b, ".Lr5a_vf_mbdn"], _Th161).

%% Emit AArch64 fused whole-row VP8 decoder `.Lr5a_vp8_res` (`rt_r5_vp8_lpf_hw` bits16..19 == 1, flt=20 mode=0).
%% Enables Alien's 3-slot L1/L2-hot streaming VP8 pipeline natively on Android ARM64 & Apple Silicon!
xa_r5a_vp8_res_onto(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".Lr5a_vp8_res"], _Th1),
    _Th3 = al_cons(['sub-i', 31, 31, 1216], _Th2),
    _Th4 = al_cons(['str-x', 19, 31, 1136], _Th3),
    _Th5 = al_cons(['str-x', 20, 31, 1144], _Th4),
    _Th6 = al_cons(['str-x', 21, 31, 1152], _Th5),
    _Th7 = al_cons(['str-x', 22, 31, 1160], _Th6),
    _Th8 = al_cons(['str-x', 23, 31, 1168], _Th7),
    _Th9 = al_cons(['str-x', 24, 31, 1176], _Th8),
    _Th10 = al_cons(['str-x', 25, 31, 1184], _Th9),
    _Th11 = al_cons(['str-x', 26, 31, 1192], _Th10),
    _Th12 = al_cons(['str-x', 27, 31, 1200], _Th11),
    _Th13 = al_cons(['str-x', 30, 31, 1208], _Th12),
    _Th14 = al_cons(['mov-rr', 19, 1], _Th13),
    _Th15 = al_cons(['mov-rr', 20, 3], _Th14),
    _Th16 = al_cons(['str-x', 2, 31, 0], _Th15),
    _Th17 = al_cons(['str-x', 1, 31, 8], _Th16),
    _Th18 = al_cons([ubfm, 6, 0, 20, 20], _Th17),
    _Th19 = al_cons(['str-x', 6, 31, 32], _Th18),
    _Th20 = al_cons([ubfm, 7, 0, 21, 31], _Th19),
    _Th21 = al_cons(['str-x', 7, 31, 40], _Th20),
    _Th22 = al_cons([ubfm, 0, 0, 32, 63], _Th21),
    _Th23 = al_cons(['add-r', 22, 2, 0], _Th22),
    _Th24 = al_cons(['sub-i', 22, 22, 4], _Th23),
    _Th25 = al_cons([ubfm, 8, 7, 60, 59], _Th24),
    _Th26 = al_cons(['str-x', 8, 31, 48], _Th25),
    _Th27 = al_cons(['add-r-lsl', 9, 8, 8, 3], _Th26),
    _Th28 = al_cons([ubfm, 9, 9, 61, 60], _Th27),
    _Th29 = al_cons(['add-r', 9, 19, 9], _Th28),
    _Th30 = al_cons(['str-x', 9, 31, 16], _Th29),
    _Th31 = al_cons([ubfm, 10, 7, 63, 62], _Th30),
    _Th32 = al_cons(['add-i', 10, 10, 103], _Th31),
    _Th33 = al_cons([ubfm, 10, 10, 3, 63], _Th32),
    _Th34 = al_cons([ubfm, 10, 10, 61, 60], _Th33),
    _Th35 = al_cons(['add-r', 10, 9, 10], _Th34),
    _Th36 = al_cons(['str-x', 10, 31, 24], _Th35),
    _Th37 = al_cons(['ldr-x', 23, 9, 0], _Th36),
    _Th38 = al_cons(['add-r', 23, 23, 2], _Th37),
    _Th39 = al_cons(['ldr-x', 24, 9, 8], _Th38),
    _Th40 = al_cons(['ldr-x', 25, 9, 16], _Th39),
    _Th41 = al_cons(['sub-i', 25, 25, 1], _Th40),
    _Th42 = al_cons(['ldr-x', 26, 9, 24], _Th41),
    _Th43 = al_cons([movn, 1, 6, 0], _Th42),
    _Th44 = al_cons(['cmp-r', 26, 1], _Th43),
    _Th45 = al_cons([bcond, "ge", ".Lr5a_vf_shi"], _Th44),
    _Th46 = al_cons([movz, 24, 0, 0], _Th45),
    _Th47 = al_cons([b, ".Lr5a_vf_shd"], _Th46),
    _Th48 = al_cons([lbl, ".Lr5a_vf_shi"], _Th47),
    _Th49 = al_cons([movz, 1, 56, 0], _Th48),
    _Th50 = al_cons(['sub-r', 1, 1, 26], _Th49),
    _Th51 = al_cons([lslv, 24, 24, 1], _Th50),
    _Th52 = al_cons([lbl, ".Lr5a_vf_shd"], _Th51),
    _Th53 = al_cons(['str-x', 31, 31, 56], _Th52),
    _Th54 = al_cons(['str-x', 31, 31, 232], _Th53),
    _Th55 = al_cons(['str-x', 31, 31, 240], _Th54),
    _Th56 = al_cons([lbl, ".Lr5a_vf_mlp"], _Th55),
    _Th57 = al_cons(['ldr-x', 0, 31, 56], _Th56),
    _Th58 = al_cons(['ldr-x', 1, 31, 40], _Th57),
    _Th59 = al_cons(['cmp-r', 0, 1], _Th58),
    _Th60 = al_cons([bcond, "hs", ".Lr5a_vf_ok"], _Th59),
    _Th61 = al_cons(['str-x', 23, 31, 1088], _Th60),
    _Th62 = al_cons(['str-x', 24, 31, 1096], _Th61),
    _Th63 = al_cons(['str-x', 25, 31, 1104], _Th62),
    _Th64 = al_cons(['str-x', 26, 31, 1112], _Th63),
    _Th65 = al_cons(['ldr-x', 6, 31, 232], _Th64),
    _Th66 = al_cons(['str-x', 6, 31, 1120], _Th65),
    _Th67 = al_cons(['ldr-b', 6, 31, 240], _Th66),
    _Th68 = al_cons(['str-x', 6, 31, 1128], _Th67),
    _Th69 = al_cons(['add-r-lsl', 21, 0, 0, 2], _Th68),
    _Th70 = al_cons(['add-r-lsl', 21, 20, 21, 2], _Th69),
    _Th71 = al_cons(['add-i', 21, 21, 1456], _Th70),
    _Th72 = al_cons(['ldr-x', 7, 31, 48], _Th71),
    _Th73 = al_cons([ubfm, 8, 7, 59, 58], _Th72),
    _Th74 = al_cons(['add-r-lsl', 8, 8, 0, 4], _Th73),
    _Th75 = al_cons(['add-r', 8, 8, 19], _Th74),
    _Th76 = al_cons(['str-x', 8, 31, 64], _Th75),
    _Th77 = al_cons([ubfm, 8, 7, 58, 57], _Th76),
    _Th78 = al_cons([ubfm, 9, 7, 61, 60], _Th77),
    _Th79 = al_cons(['sub-r', 8, 8, 9], _Th78),
    _Th80 = al_cons(['add-r-lsl', 8, 8, 0, 3], _Th79),
    _Th81 = al_cons(['add-r', 8, 8, 19], _Th80),
    _Th82 = al_cons(['str-x', 8, 31, 72], _Th81),
    _Th83 = al_cons([ubfm, 8, 7, 58, 57], _Th82),
    _Th84 = al_cons([ubfm, 9, 7, 62, 61], _Th83),
    _Th85 = al_cons(['add-r', 8, 8, 9], _Th84),
    _Th86 = al_cons(['add-r-lsl', 8, 8, 0, 3], _Th85),
    _Th87 = al_cons(['add-r', 8, 8, 19], _Th86),
    _Th88 = al_cons(['str-x', 8, 31, 80], _Th87),
    _Th89 = al_cons(['ldr-x', 11, 31, 16], _Th88),
    _Th90 = al_cons(['add-i', 11, 11, 96], _Th89),
    _Th91 = al_cons(['add-r-lsl', 11, 11, 0, 1], _Th90),
    _Th92 = al_cons(['ldr-h', 7, 11, 0], _Th91),
    _Th93 = al_cons(['str-x', 31, 31, 216], _Th92),
    _Th94 = al_cons(['str-x', 31, 31, 224], _Th93),
    _Th95 = al_cons([cbz, 7, ".Lr5a_vf_ntdn"], _Th94),
    _Th96 = al_cons([movz, 1, 0, 0], _Th95),
    _Th97 = al_cons([movz, 6, 11, 0], _Th96),
    _Th98 = al_cons([lbl, ".Lr5a_vf_ntu"], _Th97),
    _Th99 = al_cons([ubfm, 8, 7, 0, 0], _Th98),
    _Th100 = al_cons([cbz, 8, ".Lr5a_vf_nt0"], _Th99),
    _Th101 = al_cons(['add-i', 9, 31, 216], _Th100),
    _Th102 = al_cons(['str-rb', 6, 9, 1, 0], _Th101),
    _Th103 = al_cons([lbl, ".Lr5a_vf_nt0"], _Th102),
    _Th104 = al_cons([ubfm, 7, 7, 1, 63], _Th103),
    _Th105 = al_cons(['add-i', 1, 1, 1], _Th104),
    _Th106 = al_cons([cbnz, 7, ".Lr5a_vf_ntu"], _Th105),
    _Th107 = al_cons([lbl, ".Lr5a_vf_ntdn"], _Th106),
    _Th108 = al_cons(['ldr-b', 0, 21, 2], _Th107),
    _Th109 = al_cons(['str-x', 0, 31, 96], _Th108),
    _Th110 = al_cons(['str-x', 31, 31, 104], _Th109),
    _Th111 = al_cons(['str-x', 31, 31, 192], _Th110),
    _Th112 = al_cons(['str-x', 31, 31, 200], _Th111),
    _Th113 = al_cons(['str-x', 31, 31, 208], _Th112),
    _Th114 = al_cons(['ldr-b', 1, 21, 1], _Th113),
    _Th115 = al_cons([cbz, 1, ".Lr5a_vf_nosk"], _Th114),
    _Th116 = al_cons(['str-x', 31, 31, 216], _Th115),
    _Th117 = al_cons(['str-x', 31, 31, 232], _Th116),
    _Th118 = al_cons([cbnz, 0, ".Lr5a_vf_recon"], _Th117),
    _Th119 = al_cons(['str-b', 31, 31, 224], _Th118),
    _Th120 = al_cons(['str-b', 31, 31, 240], _Th119),
    _Th121 = al_cons([b, ".Lr5a_vf_recon"], _Th120),
    _Th122 = al_cons([lbl, ".Lr5a_vf_nosk"], _Th121),
    _Th123 = al_cons(['ldr-b', 0, 21, 0], _Th122),
    _Th124 = al_cons([ubfm, 0, 0, 0, 1], _Th123),
    _Th125 = al_cons(['add-r-lsl', 1, 0, 0, 1], _Th124),
    _Th126 = al_cons([ubfm, 1, 1, 62, 61], _Th125),
    _Th127 = al_cons(['add-r', 1, 20, 1], _Th126),
    _Th128 = al_cons(['add-i', 1, 1, 1408], _Th127),
    _Th129 = al_cons(['str-x', 1, 31, 88], _Th128),
    _Th130 = al_cons(['ldr-x', 0, 31, 96], _Th129),
    _Th131 = al_cons([cbnz, 0, ".Lr5a_vf_ystart"], _Th130),
    _Th132 = al_cons([movz, 0, 24, 0], _Th131),
    _Th133 = al_cons(['str-x', 0, 31, 144], _Th132),
    _Th134 = al_cons([movz, 8, 0, 0], _Th133),
    _Th135 = al_cons(['str-x', 8, 31, 112], _Th134),
    _Th136 = al_cons(['add-i', 10, 20, 264], _Th135),
    _Th137 = al_cons(['add-i', 0, 31, 160], _Th136),
    _Th138 = al_cons(['str-x', 0, 31, 120], _Th137),
    _Th139 = al_cons(['ldr-h', 0, 1, 4], _Th138),
    _Th140 = al_cons(['str-x', 0, 31, 128], _Th139),
    _Th141 = al_cons(['ldr-h', 0, 1, 6], _Th140),
    _Th142 = al_cons(['str-x', 0, 31, 136], _Th141),
    _Th143 = al_cons(['ldr-b', 9, 31, 224], _Th142),
    _Th144 = al_cons(['ldr-b', 2, 31, 240], _Th143),
    _Th145 = al_cons(['add-r', 9, 9, 2], _Th144),
    _Th146 = al_cons([b, ".Lr5a_vf_dec"], _Th145),
    _Th147 = al_cons([lbl, ".Lr5a_vf_bret"], _Th146),
    _Th148 = al_cons(['ldr-x', 0, 31, 144], _Th147),
    _Th149 = al_cons(['cmp-i', 0, 24], _Th148),
    _Th150 = al_cons([bcond, "ne", ".Lr5a_vf_fyuv"], _Th149),
    _Th151 = al_cons([movz, 6, 0, 0], _Th150),
    _Th152 = al_cons([cbz, 8, ".Lr5a_vf_y20"], _Th151),
    _Th153 = al_cons([movz, 6, 11, 0], _Th152),
    _Th154 = al_cons([lbl, ".Lr5a_vf_y20"], _Th153),
    _Th155 = al_cons(['str-b', 6, 31, 224], _Th154),
    _Th156 = al_cons(['str-b', 6, 31, 240], _Th155),
    _Th157 = al_cons([cbz, 8, ".Lr5a_vf_ystart"], _Th156),
    _Th158 = al_cons([movz, 0, 1, 0], _Th157),
    _Th159 = al_cons(['str-x', 0, 31, 104], _Th158),
    _Th160 = xa_r5a_vp8_wht(_Th159),
    _Th161 = al_cons([lbl, ".Lr5a_vf_ystart"], _Th160),
    _Th162 = al_cons(['ldr-x', 6, 31, 88], _Th161),
    _Th163 = al_cons(['ldr-x', 7, 31, 96], _Th162),
    _Th164 = al_cons([movz, 1, 1, 0], _Th163),
    _Th165 = al_cons(['mov-rr', 10, 20], _Th164),
    _Th166 = al_cons([cbz, 7, ".Lr5a_vf_ysa"], _Th165),
    _Th167 = al_cons([movz, 1, 0, 0], _Th166),
    _Th168 = al_cons(['add-i', 10, 20, 792], _Th167),
    _Th169 = al_cons([lbl, ".Lr5a_vf_ysa"], _Th168),
    _Th170 = al_cons(['str-x', 1, 31, 112], _Th169),
    _Th171 = al_cons(['ldr-h', 1, 6, 0], _Th170),
    _Th172 = al_cons(['str-x', 1, 31, 128], _Th171),
    _Th173 = al_cons(['ldr-h', 1, 6, 2], _Th172),
    _Th174 = al_cons(['str-x', 1, 31, 136], _Th173),
    _Th175 = al_cons(['str-x', 31, 31, 144], _Th174),
    _Th176 = al_cons([lbl, ".Lr5a_vf_blp"], _Th175),
    _Th177 = al_cons(['ldr-x', 0, 31, 144], _Th176),
    _Th178 = al_cons(['cmp-i', 0, 24], _Th177),
    _Th179 = al_cons([bcond, "hs", ".Lr5a_vf_recon"], _Th178),
    _Th180 = al_cons(['cmp-i', 0, 16], _Th179),
    _Th181 = al_cons([bcond, "ne", ".Lr5a_vf_bctx"], _Th180),
    _Th182 = al_cons(['ldr-x', 6, 31, 88], _Th181),
    _Th183 = al_cons(['str-x', 31, 31, 112], _Th182),
    _Th184 = al_cons(['add-i', 10, 20, 528], _Th183),
    _Th185 = al_cons(['ldr-h', 1, 6, 8], _Th184),
    _Th186 = al_cons(['str-x', 1, 31, 128], _Th185),
    _Th187 = al_cons(['ldr-h', 1, 6, 10], _Th186),
    _Th188 = al_cons(['str-x', 1, 31, 136], _Th187),
    _Th189 = al_cons([lbl, ".Lr5a_vf_bctx"], _Th188),
    _Th190 = al_cons(['add-i', 6, 31, 256], _Th189),
    _Th191 = al_cons(['add-r-lsl', 6, 6, 0, 5], _Th190),
    _Th192 = al_cons(['str-x', 6, 31, 120], _Th191),
    _Th193 = al_cons(['add-i', 6, 20, 1344], _Th192),
    _Th194 = al_cons(['ldr-rb', 6, 6, 0, 0], _Th193),
    _Th195 = al_cons(['str-x', 6, 31, 152], _Th194),
    _Th196 = al_cons([ubfm, 1, 6, 0, 3], _Th195),
    _Th197 = al_cons(['add-i', 7, 31, 216], _Th196),
    _Th198 = al_cons(['ldr-rb', 9, 7, 1, 0], _Th197),
    _Th199 = al_cons([ubfm, 1, 6, 4, 7], _Th198),
    _Th200 = al_cons(['add-i', 7, 31, 232], _Th199),
    _Th201 = al_cons(['ldr-rb', 7, 7, 1, 0], _Th200),
    _Th202 = al_cons(['add-r', 9, 9, 7], _Th201),
    _Th203 = al_cons(['ldr-x', 8, 31, 112], _Th202),
    _Th204 = al_cons([b, ".Lr5a_vf_dec"], _Th203),
    _Th205 = al_cons([lbl, ".Lr5a_vf_fyuv"], _Th204),
    _Th206 = al_cons(['add-i', 6, 31, 192], _Th205),
    _Th207 = al_cons(['str-rb', 8, 6, 0, 0], _Th206),
    _Th208 = al_cons(['ldr-x', 7, 31, 112], _Th207),
    _Th209 = al_cons([movz, 11, 0, 0], _Th208),
    _Th210 = al_cons(['cmp-r', 8, 7], _Th209),
    _Th211 = al_cons([bcond, "le", ".Lr5a_vf_fn0"], _Th210),
    _Th212 = al_cons([movz, 11, 11, 0], _Th211),
    _Th213 = al_cons(['cmp-i', 8, 1], _Th212),
    _Th214 = al_cons([bcond, "gt", ".Lr5a_vf_fshz"], _Th213),
    _Th215 = al_cons(['ldr-x', 6, 31, 120], _Th214),
    _Th216 = al_cons(['ldr-h', 6, 6, 0], _Th215),
    _Th217 = al_cons([cbz, 6, ".Lr5a_vf_fn0"], _Th216),
    _Th218 = al_cons([lbl, ".Lr5a_vf_fshz"], _Th217),
    _Th219 = al_cons(['ldr-x', 2, 31, 104], _Th218),
    _Th220 = al_cons([movz, 6, 2, 0], _Th219),
    _Th221 = al_cons(['orr-r', 2, 2, 6], _Th220),
    _Th222 = al_cons(['str-x', 2, 31, 104], _Th221),
    _Th223 = al_cons([lbl, ".Lr5a_vf_fn0"], _Th222),
    _Th224 = al_cons(['ldr-x', 6, 31, 152], _Th223),
    _Th225 = al_cons([ubfm, 1, 6, 0, 3], _Th224),
    _Th226 = al_cons(['add-i', 7, 31, 216], _Th225),
    _Th227 = al_cons(['str-rb', 11, 7, 1, 0], _Th226),
    _Th228 = al_cons([ubfm, 1, 6, 4, 7], _Th227),
    _Th229 = al_cons(['add-i', 7, 31, 232], _Th228),
    _Th230 = al_cons(['str-rb', 11, 7, 1, 0], _Th229),
    _Th231 = al_cons(['add-i', 0, 0, 1], _Th230),
    _Th232 = al_cons(['str-x', 0, 31, 144], _Th231),
    _Th233 = al_cons([b, ".Lr5a_vf_blp"], _Th232),
    _Th234 = al_cons([lbl, ".Lr5a_vf_mbdn"], _Th233),
    _Th235 = al_cons([movz, 7, 0, 0], _Th234),
    _Th236 = al_cons([movz, 1, 0, 0], _Th235),
    _Th237 = al_cons(['add-i', 6, 31, 216], _Th236),
    _Th238 = al_cons([lbl, ".Lr5a_vf_pkt"], _Th237),
    _Th239 = al_cons(['ldr-rb', 8, 6, 1, 0], _Th238),
    _Th240 = al_cons([cbz, 8, ".Lr5a_vf_pkt0"], _Th239),
    _Th241 = al_cons([movz, 9, 1, 0], _Th240),
    _Th242 = al_cons([lslv, 9, 9, 1], _Th241),
    _Th243 = al_cons(['orr-r', 7, 7, 9], _Th242),
    _Th244 = al_cons([lbl, ".Lr5a_vf_pkt0"], _Th243),
    _Th245 = al_cons(['add-i', 1, 1, 1], _Th244),
    _Th246 = al_cons(['cmp-i', 1, 9], _Th245),
    _Th247 = al_cons([bcond, "lo", ".Lr5a_vf_pkt"], _Th246),
    _Th248 = al_cons(['ldr-x', 0, 31, 56], _Th247),
    _Th249 = al_cons(['ldr-x', 11, 31, 16], _Th248),
    _Th250 = al_cons(['add-i', 11, 11, 96], _Th249),
    _Th251 = al_cons(['add-r-lsl', 11, 11, 0, 1], _Th250),
    _Th252 = al_cons(['str-h', 7, 11, 0], _Th251),
    _Th253 = al_cons(['ldr-b', 2, 21, 0], _Th252),
    _Th254 = al_cons([ubfm, 2, 2, 0, 1], _Th253),
    _Th255 = al_cons(['ldr-x', 6, 31, 96], _Th254),
    _Th256 = al_cons(['add-r-lsl', 2, 6, 2, 1], _Th255),
    _Th257 = al_cons(['ldr-x', 11, 31, 16], _Th256),
    _Th258 = al_cons(['add-i', 11, 11, 64], _Th257),
    _Th259 = al_cons(['ldr-rw', 2, 11, 2, 1], _Th258),
    _Th260 = al_cons([cbnz, 6, ".Lr5a_vf_lfst"], _Th259),
    _Th261 = al_cons(['ldr-b', 7, 21, 1], _Th260),
    _Th262 = al_cons([cbnz, 7, ".Lr5a_vf_lfsk"], _Th261),
    _Th263 = al_cons(['ldr-x', 7, 31, 104], _Th262),
    _Th264 = al_cons([ubfm, 7, 7, 1, 1], _Th263),
    _Th265 = al_cons([cbnz, 7, ".Lr5a_vf_lfst"], _Th264),
    _Th266 = al_cons([lbl, ".Lr5a_vf_lfsk"], _Th265),
    _Th267 = al_cons([movz, 7, 256, 1], _Th266),
    _Th268 = al_cons(['orr-r', 2, 2, 7], _Th267),
    _Th269 = al_cons([lbl, ".Lr5a_vf_lfst"], _Th268),
    _Th270 = al_cons(['ldr-x', 11, 31, 24], _Th269),
    _Th271 = al_cons(['str-rw', 2, 11, 0, 1], _Th270),
    _Th272 = al_cons(['add-i', 0, 0, 1], _Th271),
    _Th273 = al_cons(['str-x', 0, 31, 56], _Th272),
    _Th274 = al_cons([b, ".Lr5a_vf_mlp"], _Th273),
    _Th275 = al_cons([lbl, ".Lr5a_vf_eof"], _Th274),
    _Th276 = al_cons(['ldr-x', 23, 31, 1088], _Th275),
    _Th277 = al_cons(['ldr-x', 24, 31, 1096], _Th276),
    _Th278 = al_cons(['ldr-x', 25, 31, 1104], _Th277),
    _Th279 = al_cons(['ldr-x', 26, 31, 1112], _Th278),
    _Th280 = al_cons(['ldr-x', 6, 31, 1120], _Th279),
    _Th281 = al_cons(['str-x', 6, 31, 232], _Th280),
    _Th282 = al_cons(['ldr-x', 6, 31, 1128], _Th281),
    _Th283 = al_cons(['str-b', 6, 31, 240], _Th282),
    _Th284 = al_cons([movz, 7, 2, 0], _Th283),
    _Th285 = al_cons([b, ".Lr5a_vf_fin"], _Th284),
    _Th286 = al_cons([lbl, ".Lr5a_vf_ok"], _Th285),
    _Th287 = al_cons([movz, 7, 1, 0], _Th286),
    _Th288 = al_cons([lbl, ".Lr5a_vf_fin"], _Th287),
    _Th289 = al_cons([movn, 1, 6, 0], _Th288),
    _Th290 = al_cons(['cmp-r', 26, 1], _Th289),
    _Th291 = al_cons([bcond, "ge", ".Lr5a_vf_sho"], _Th290),
    _Th292 = al_cons([movz, 24, 0, 0], _Th291),
    _Th293 = al_cons([b, ".Lr5a_vf_shod"], _Th292),
    _Th294 = al_cons([lbl, ".Lr5a_vf_sho"], _Th293),
    _Th295 = al_cons([movz, 1, 56, 0], _Th294),
    _Th296 = al_cons(['sub-r', 1, 1, 26], _Th295),
    _Th297 = al_cons([lsrv, 24, 24, 1], _Th296),
    _Th298 = al_cons([lbl, ".Lr5a_vf_shod"], _Th297),
    _Th299 = al_cons([movz, 6, 0, 0], _Th298),
    _Th300 = al_cons([movz, 1, 0, 0], _Th299),
    _Th301 = al_cons(['add-i', 8, 31, 232], _Th300),
    _Th302 = al_cons([lbl, ".Lr5a_vf_pkl"], _Th301),
    _Th303 = al_cons(['ldr-rb', 9, 8, 1, 0], _Th302),
    _Th304 = al_cons([cbz, 9, ".Lr5a_vf_pkl0"], _Th303),
    _Th305 = al_cons([movz, 10, 1, 0], _Th304),
    _Th306 = al_cons([lslv, 10, 10, 1], _Th305),
    _Th307 = al_cons(['orr-r', 6, 6, 10], _Th306),
    _Th308 = al_cons([lbl, ".Lr5a_vf_pkl0"], _Th307),
    _Th309 = al_cons(['add-i', 1, 1, 1], _Th308),
    _Th310 = al_cons(['cmp-i', 1, 9], _Th309),
    _Th311 = al_cons([bcond, "lo", ".Lr5a_vf_pkl"], _Th310),
    _Th312 = al_cons(['ldr-x', 11, 31, 16], _Th311),
    _Th313 = al_cons(['ldr-x', 2, 31, 0], _Th312),
    _Th314 = al_cons(['sub-r', 23, 23, 2], _Th313),
    _Th315 = al_cons(['add-i', 25, 25, 1], _Th314),
    _Th316 = al_cons(['str-x', 23, 11, 0], _Th315),
    _Th317 = al_cons(['str-x', 24, 11, 8], _Th316),
    _Th318 = al_cons(['str-x', 25, 11, 16], _Th317),
    _Th319 = al_cons(['str-x', 26, 11, 24], _Th318),
    _Th320 = al_cons(['ldr-x', 0, 31, 56], _Th319),
    _Th321 = al_cons(['str-x', 0, 11, 40], _Th320),
    _Th322 = al_cons(['str-x', 6, 11, 48], _Th321),
    _Th323 = al_cons(['str-x', 7, 11, 56], _Th322),
    _Th324 = al_cons(['ldr-x', 19, 31, 1136], _Th323),
    _Th325 = al_cons(['ldr-x', 20, 31, 1144], _Th324),
    _Th326 = al_cons(['ldr-x', 21, 31, 1152], _Th325),
    _Th327 = al_cons(['ldr-x', 22, 31, 1160], _Th326),
    _Th328 = al_cons(['ldr-x', 23, 31, 1168], _Th327),
    _Th329 = al_cons(['ldr-x', 24, 31, 1176], _Th328),
    _Th330 = al_cons(['ldr-x', 25, 31, 1184], _Th329),
    _Th331 = al_cons(['ldr-x', 26, 31, 1192], _Th330),
    _Th332 = al_cons(['ldr-x', 27, 31, 1200], _Th331),
    _Th333 = al_cons(['ldr-x', 30, 31, 1208], _Th332),
    _Th334 = al_cons(['add-i', 31, 31, 1216], _Th333),
    _Th335 = al_cons([movz, 0, 1, 0], _Th334),
    _Th336 = al_cons([b, ".Lr5l_exit"], _Th335),
    _Th337 = xa_r5a_vp8_dec_blk(_Th336),
    _Th338 = xa_r5a_vp8_recon(_Th337),
    _Th339 = xa_r5a_vp8_idct_one(_Th338),
    _Th340 = xa_r5a_vp8_pred_sq(_Th339),
    _Th341 = xa_r5a_vp8_pred4x4_a(_Th340),
    xa_r5a_vp8_pred4x4_b(_Th341).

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

