% [Alien pure view (erlang) | 105 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_a64_r5_media_leaf_ir/2, xa_be_a64_pair_gap1_store/2, xa_be_a64_pp_re_pair/3, xa_be_a64_pp_fold_shift_pub/8, xa_be_a64_pp_ext_rule/8, xa_be_a64_pp_try_cset_gap/8, xa_be_a64_pp_val_cse/1, xa_be_a64_pp_fwd_fp_reloads/2, xa_be_a64_lh_regoff_op_p/1, xa_be_a64_lh_regoff_st_p/1, xa_be_a64_lh_jmp_tgt/1, xa_be_a64_lh_live_at/3, xa_be_a64_lh_index_pub/5, xa_be_a64_lh_vec_tail/4, xa_be_a64_pp_hoist_base_off/6, xa_be_a64_ab_trap_p/1, xa_be_a64_pp_hoist_arg_base/6, xa_be_a64_opt_trackb_selftest/0, xa_be_a64_peep_fold_csel_fuse3/3]).

%% Encode a 3-register ARMv8 instruction word `(base | rm<<16 | rn<<5 | rd)` as `(raw-u32 w)`.
% local
xa_r5a_r3(Base, Rd, Rn, Rm) ->
    ['raw-u32', (Base bor (al_wrap((Rm bsl 16)) bor (al_wrap((Rn bsl 5)) bor Rd)))].

%% Encode a 2-register ARMv8 instruction word `(base | rn<<5 | rd)` as `(raw-u32 w)`.
% local
xa_r5a_r2(Base, Rd, Rn) ->
    ['raw-u32', (Base bor (al_wrap((Rn bsl 5)) bor Rd))].

%% Emit exact 2-byte (bpp==2), 3-byte (bpp==3), or 4-byte (bpp==4) store of w12 to [x1], advance by x5 (bpp).
% local
xa_r5a_png_st_px(L23, Lnext, Lloop, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons(['cmp-i', 5, 4], _Th1),
    _Th3 = al_cons([bcond, "ne", L23], _Th2),
    _Th4 = al_cons(['str-w', 12, 1, 0], _Th3),
    _Th5 = al_cons([b, Lnext], _Th4),
    _Th6 = al_cons([lbl, L23], _Th5),
    _Th7 = al_cons(['str-h', 12, 1, 0], _Th6),
    _Th8 = al_cons(['cmp-i', 5, 2], _Th7),
    _Th9 = al_cons([bcond, "eq", Lnext], _Th8),
    _Th10 = al_cons([ubfm, 13, 12, 16, 23], _Th9),
    _Th11 = al_cons(['str-b', 13, 1, 2], _Th10),
    _Th12 = al_cons([lbl, Lnext], _Th11),
    _Th13 = al_cons(['add-r', 1, 1, 5], _Th12),
    _Th14 = al_cons(['add-r', 2, 2, 5], _Th13),
    _Th15 = al_cons(['add-r', 3, 3, 5], _Th14),
    _Th16 = al_cons(['add-r', 6, 6, 5], _Th15),
    _Th17 = al_cons(['add-i', 7, 6, 4], _Th16),
    _Th18 = al_cons(['cmp-r', 7, 4], _Th17),
    al_cons([bcond, "ls", Lloop], _Th18).

%% Emit PNG bpp=1 tight register loops for Sub/FirstPaeth (1/6), Avg (3), FirstRowAvg (5, never loads pp), Paeth (4).
% local
xa_r5a_png_bpp1_onto(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".Lr5p_b1"], _Th1),
    _Th3 = al_cons([cbz, 4, ".Lr5p_zero"], _Th2),
    _Th4 = al_cons(['cmp-i', 0, 1], _Th3),
    _Th5 = al_cons([bcond, "eq", ".Lr5p_b1sub"], _Th4),
    _Th6 = al_cons(['cmp-i', 0, 6], _Th5),
    _Th7 = al_cons([bcond, "eq", ".Lr5p_b1sub"], _Th6),
    _Th8 = al_cons(['cmp-i', 0, 3], _Th7),
    _Th9 = al_cons([bcond, "eq", ".Lr5p_b1avg"], _Th8),
    _Th10 = al_cons(['cmp-i', 0, 5], _Th9),
    _Th11 = al_cons([bcond, "eq", ".Lr5p_b1favg"], _Th10),
    _Th12 = al_cons(['cmp-i', 0, 4], _Th11),
    _Th13 = al_cons([bcond, "ne", ".Lr5p_zero"], _Th12),
    _Th14 = al_cons([movz, 6, 0, 0], _Th13),
    _Th15 = al_cons([movz, 7, 0, 0], _Th14),
    _Th16 = al_cons(['mov-rr', 8, 4], _Th15),
    _Th17 = al_cons([lbl, ".Lr5p_b1plp"], _Th16),
    _Th18 = al_cons(['ldr-b', 9, 3, 0], _Th17),
    _Th19 = al_cons(['sub-r', 10, 9, 7], _Th18),
    _Th20 = al_cons(['sub-r', 11, 6, 7], _Th19),
    _Th21 = al_cons(['add-r', 12, 10, 11], _Th20),
    _Th22 = al_cons(['cmp-i', 10, 0], _Th21),
    _Th23 = al_cons([bcond, "ge", ".Lr5p_b1pa"], _Th22),
    _Th24 = al_cons(['sub-r', 10, 31, 10], _Th23),
    _Th25 = al_cons([lbl, ".Lr5p_b1pa"], _Th24),
    _Th26 = al_cons(['cmp-i', 11, 0], _Th25),
    _Th27 = al_cons([bcond, "ge", ".Lr5p_b1pb"], _Th26),
    _Th28 = al_cons(['sub-r', 11, 31, 11], _Th27),
    _Th29 = al_cons([lbl, ".Lr5p_b1pb"], _Th28),
    _Th30 = al_cons(['cmp-i', 12, 0], _Th29),
    _Th31 = al_cons([bcond, "ge", ".Lr5p_b1pc"], _Th30),
    _Th32 = al_cons(['sub-r', 12, 31, 12], _Th31),
    _Th33 = al_cons([lbl, ".Lr5p_b1pc"], _Th32),
    _Th34 = al_cons(['mov-rr', 13, 6], _Th33),
    _Th35 = al_cons(['cmp-r', 11, 10], _Th34),
    _Th36 = al_cons([bcond, "ge", ".Lr5p_b1nb"], _Th35),
    _Th37 = al_cons(['mov-rr', 10, 11], _Th36),
    _Th38 = al_cons(['mov-rr', 13, 9], _Th37),
    _Th39 = al_cons([lbl, ".Lr5p_b1nb"], _Th38),
    _Th40 = al_cons(['cmp-r', 12, 10], _Th39),
    _Th41 = al_cons([bcond, "ge", ".Lr5p_b1nc"], _Th40),
    _Th42 = al_cons(['mov-rr', 13, 7], _Th41),
    _Th43 = al_cons([lbl, ".Lr5p_b1nc"], _Th42),
    _Th44 = al_cons(['ldr-b', 14, 2, 0], _Th43),
    _Th45 = al_cons(['add-r', 13, 13, 14], _Th44),
    _Th46 = al_cons([ubfm, 6, 13, 0, 7], _Th45),
    _Th47 = al_cons(['str-b', 6, 1, 0], _Th46),
    _Th48 = al_cons(['mov-rr', 7, 9], _Th47),
    _Th49 = al_cons(['add-i', 1, 1, 1], _Th48),
    _Th50 = al_cons(['add-i', 2, 2, 1], _Th49),
    _Th51 = al_cons(['add-i', 3, 3, 1], _Th50),
    _Th52 = al_cons(['sub-i', 8, 8, 1], _Th51),
    _Th53 = al_cons([cbnz, 8, ".Lr5p_b1plp"], _Th52),
    _Th54 = al_cons(['mov-rr', 0, 4], _Th53),
    _Th55 = al_cons([b, ".Lr5p_ret"], _Th54),
    _Th56 = al_cons([lbl, ".Lr5p_b1sub"], _Th55),
    _Th57 = al_cons([movz, 6, 0, 0], _Th56),
    _Th58 = al_cons(['mov-rr', 7, 4], _Th57),
    _Th59 = al_cons([lbl, ".Lr5p_b1slp"], _Th58),
    _Th60 = al_cons(['ldr-b', 8, 2, 0], _Th59),
    _Th61 = al_cons(['add-r', 6, 6, 8], _Th60),
    _Th62 = al_cons([ubfm, 6, 6, 0, 7], _Th61),
    _Th63 = al_cons(['str-b', 6, 1, 0], _Th62),
    _Th64 = al_cons(['add-i', 1, 1, 1], _Th63),
    _Th65 = al_cons(['add-i', 2, 2, 1], _Th64),
    _Th66 = al_cons(['sub-i', 7, 7, 1], _Th65),
    _Th67 = al_cons([cbnz, 7, ".Lr5p_b1slp"], _Th66),
    _Th68 = al_cons(['mov-rr', 0, 4], _Th67),
    _Th69 = al_cons([b, ".Lr5p_ret"], _Th68),
    _Th70 = al_cons([lbl, ".Lr5p_b1avg"], _Th69),
    _Th71 = al_cons([movz, 6, 0, 0], _Th70),
    _Th72 = al_cons(['mov-rr', 7, 4], _Th71),
    _Th73 = al_cons([lbl, ".Lr5p_b1alp"], _Th72),
    _Th74 = al_cons(['ldr-b', 8, 2, 0], _Th73),
    _Th75 = al_cons(['ldr-b', 9, 3, 0], _Th74),
    _Th76 = al_cons(['add-r', 6, 6, 9], _Th75),
    _Th77 = al_cons([ubfm, 6, 6, 1, 63], _Th76),
    _Th78 = al_cons(['add-r', 6, 6, 8], _Th77),
    _Th79 = al_cons([ubfm, 6, 6, 0, 7], _Th78),
    _Th80 = al_cons(['str-b', 6, 1, 0], _Th79),
    _Th81 = al_cons(['add-i', 1, 1, 1], _Th80),
    _Th82 = al_cons(['add-i', 2, 2, 1], _Th81),
    _Th83 = al_cons(['add-i', 3, 3, 1], _Th82),
    _Th84 = al_cons(['sub-i', 7, 7, 1], _Th83),
    _Th85 = al_cons([cbnz, 7, ".Lr5p_b1alp"], _Th84),
    _Th86 = al_cons(['mov-rr', 0, 4], _Th85),
    _Th87 = al_cons([b, ".Lr5p_ret"], _Th86),
    _Th88 = al_cons([lbl, ".Lr5p_b1favg"], _Th87),
    _Th89 = al_cons([movz, 6, 0, 0], _Th88),
    _Th90 = al_cons(['mov-rr', 7, 4], _Th89),
    _Th91 = al_cons([lbl, ".Lr5p_b1flp"], _Th90),
    _Th92 = al_cons(['ldr-b', 8, 2, 0], _Th91),
    _Th93 = al_cons([ubfm, 6, 6, 1, 63], _Th92),
    _Th94 = al_cons(['add-r', 6, 6, 8], _Th93),
    _Th95 = al_cons([ubfm, 6, 6, 0, 7], _Th94),
    _Th96 = al_cons(['str-b', 6, 1, 0], _Th95),
    _Th97 = al_cons(['add-i', 1, 1, 1], _Th96),
    _Th98 = al_cons(['add-i', 2, 2, 1], _Th97),
    _Th99 = al_cons(['sub-i', 7, 7, 1], _Th98),
    _Th100 = al_cons([cbnz, 7, ".Lr5p_b1flp"], _Th99),
    _Th101 = al_cons(['mov-rr', 0, 4], _Th100),
    al_cons([b, ".Lr5p_ret"], _Th101).

%% Emit AArch64 `flt 7` (pal8 RGB24 single/multi-row, nrows=x15), `flt 8` (pal8 RGBA32), `flt 12` (i32->u8 + bpp=3 2-lit pack).
%% Entry: x1=dp, x2=rp, x3=pp, x4=rb, x5=bpp, x15=nrows (for flt 7). Uses only caller-saved x0..x17 + v0..v1!
% local
xa_r5a_png_ext_onto(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".Lr5a_pal8_rgb"], _Th1),
    _Th3 = al_cons([movz, 10, 0, 0], _Th2),
    _Th4 = al_cons([lbl, ".Lr5a_p8_row"], _Th3),
    _Th5 = al_cons([cbz, 15, ".Lr5a_p8_go"], _Th4),
    _Th6 = al_cons(['ldr-b', 6, 2, 0], _Th5),
    _Th7 = al_cons([cbnz, 6, ".Lr5a_p8_oob"], _Th6),
    _Th8 = al_cons(['add-i', 2, 2, 1], _Th7),
    _Th9 = al_cons([lbl, ".Lr5a_p8_go"], _Th8),
    _Th10 = al_cons(['mov-rr', 9, 4], _Th9),
    _Th11 = al_cons([lbl, ".Lr5a_p8_q"], _Th10),
    _Th12 = al_cons(['cmp-i', 9, 5], _Th11),
    _Th13 = al_cons([bcond, "lo", ".Lr5a_p8_t"], _Th12),
    _Th14 = al_cons(['ldr-b', 11, 2, 0], _Th13),
    _Th15 = al_cons(['ldr-rw', 12, 3, 11, 1], _Th14),
    _Th16 = al_cons(['orr-r', 10, 10, 12], _Th15),
    _Th17 = al_cons(['str-w', 12, 1, 0], _Th16),
    _Th18 = al_cons(['ldr-b', 11, 2, 1], _Th17),
    _Th19 = al_cons(['ldr-rw', 12, 3, 11, 1], _Th18),
    _Th20 = al_cons(['orr-r', 10, 10, 12], _Th19),
    _Th21 = al_cons(['add-i', 6, 1, 3], _Th20),
    _Th22 = al_cons(['str-w', 12, 6, 0], _Th21),
    _Th23 = al_cons(['ldr-b', 11, 2, 2], _Th22),
    _Th24 = al_cons(['ldr-rw', 12, 3, 11, 1], _Th23),
    _Th25 = al_cons(['orr-r', 10, 10, 12], _Th24),
    _Th26 = al_cons(['add-i', 6, 1, 6], _Th25),
    _Th27 = al_cons(['str-w', 12, 6, 0], _Th26),
    _Th28 = al_cons(['ldr-b', 11, 2, 3], _Th27),
    _Th29 = al_cons(['ldr-rw', 12, 3, 11, 1], _Th28),
    _Th30 = al_cons(['orr-r', 10, 10, 12], _Th29),
    _Th31 = al_cons(['add-i', 6, 1, 9], _Th30),
    _Th32 = al_cons(['str-w', 12, 6, 0], _Th31),
    _Th33 = al_cons(['add-i', 2, 2, 4], _Th32),
    _Th34 = al_cons(['add-i', 1, 1, 12], _Th33),
    _Th35 = al_cons(['sub-i', 9, 9, 4], _Th34),
    _Th36 = al_cons([b, ".Lr5a_p8_q"], _Th35),
    _Th37 = al_cons([lbl, ".Lr5a_p8_t"], _Th36),
    _Th38 = al_cons([cbz, 9, ".Lr5a_p8_rdn"], _Th37),
    _Th39 = al_cons(['ldr-b', 11, 2, 0], _Th38),
    _Th40 = al_cons(['ldr-rw', 12, 3, 11, 1], _Th39),
    _Th41 = al_cons(['orr-r', 10, 10, 12], _Th40),
    _Th42 = al_cons(['str-h', 12, 1, 0], _Th41),
    _Th43 = al_cons([ubfm, 13, 12, 16, 23], _Th42),
    _Th44 = al_cons(['str-b', 13, 1, 2], _Th43),
    _Th45 = al_cons(['add-i', 2, 2, 1], _Th44),
    _Th46 = al_cons(['add-i', 1, 1, 3], _Th45),
    _Th47 = al_cons(['sub-i', 9, 9, 1], _Th46),
    _Th48 = al_cons([b, ".Lr5a_p8_t"], _Th47),
    _Th49 = al_cons([lbl, ".Lr5a_p8_rdn"], _Th48),
    _Th50 = al_cons(['cmp-i', 15, 1], _Th49),
    _Th51 = al_cons([bcond, "le", ".Lr5a_p8_end"], _Th50),
    _Th52 = al_cons(['sub-i', 15, 15, 1], _Th51),
    _Th53 = al_cons([b, ".Lr5a_p8_row"], _Th52),
    _Th54 = al_cons([lbl, ".Lr5a_p8_end"], _Th53),
    _Th55 = al_cons([sbfm, 10, 10, 0, 31], _Th54),
    _Th56 = al_cons(['cmp-i', 10, 0], _Th55),
    _Th57 = al_cons([bcond, "lt", ".Lr5a_p8_oob"], _Th56),
    _Th58 = al_cons(['mov-rr', 0, 4], _Th57),
    _Th59 = al_cons([b, ".Lr5a_ext_r"], _Th58),
    _Th60 = al_cons([lbl, ".Lr5a_p8_oob"], _Th59),
    _Th61 = al_cons([movz, 0, 1, 0], _Th60),
    _Th62 = al_cons(['sub-r', 0, 31, 0], _Th61),
    _Th63 = al_cons([b, ".Lr5a_ext_r"], _Th62),
    _Th64 = al_cons([lbl, ".Lr5a_pal8_rgba"], _Th63),
    _Th65 = al_cons(['mov-rr', 9, 4], _Th64),
    _Th66 = al_cons([lbl, ".Lr5a_p8a_q"], _Th65),
    _Th67 = al_cons(['cmp-i', 9, 4], _Th66),
    _Th68 = al_cons([bcond, "lo", ".Lr5a_p8a_t"], _Th67),
    _Th69 = al_cons(['ldr-b', 11, 2, 0], _Th68),
    _Th70 = al_cons(['ldr-rw', 12, 3, 11, 1], _Th69),
    _Th71 = al_cons(['str-w', 12, 1, 0], _Th70),
    _Th72 = al_cons(['ldr-b', 11, 2, 1], _Th71),
    _Th73 = al_cons(['ldr-rw', 12, 3, 11, 1], _Th72),
    _Th74 = al_cons(['str-w', 12, 1, 4], _Th73),
    _Th75 = al_cons(['ldr-b', 11, 2, 2], _Th74),
    _Th76 = al_cons(['ldr-rw', 12, 3, 11, 1], _Th75),
    _Th77 = al_cons(['str-w', 12, 1, 8], _Th76),
    _Th78 = al_cons(['ldr-b', 11, 2, 3], _Th77),
    _Th79 = al_cons(['ldr-rw', 12, 3, 11, 1], _Th78),
    _Th80 = al_cons(['str-w', 12, 1, 12], _Th79),
    _Th81 = al_cons(['add-i', 2, 2, 4], _Th80),
    _Th82 = al_cons(['add-i', 1, 1, 16], _Th81),
    _Th83 = al_cons(['sub-i', 9, 9, 4], _Th82),
    _Th84 = al_cons([b, ".Lr5a_p8a_q"], _Th83),
    _Th85 = al_cons([lbl, ".Lr5a_p8a_t"], _Th84),
    _Th86 = al_cons([cbz, 9, ".Lr5a_p8a_end"], _Th85),
    _Th87 = al_cons(['ldr-b', 11, 2, 0], _Th86),
    _Th88 = al_cons(['ldr-rw', 12, 3, 11, 1], _Th87),
    _Th89 = al_cons(['str-w', 12, 1, 0], _Th88),
    _Th90 = al_cons(['add-i', 2, 2, 1], _Th89),
    _Th91 = al_cons(['add-i', 1, 1, 4], _Th90),
    _Th92 = al_cons(['sub-i', 9, 9, 1], _Th91),
    _Th93 = al_cons([b, ".Lr5a_p8a_t"], _Th92),
    _Th94 = al_cons([lbl, ".Lr5a_p8a_end"], _Th93),
    _Th95 = al_cons(['mov-rr', 0, 4], _Th94),
    _Th96 = al_cons([b, ".Lr5a_ext_r"], _Th95),
    _Th97 = al_cons([lbl, ".Lr5a_i32u8"], _Th96),
    _Th98 = al_cons(['cmp-i', 5, 0], _Th97),
    _Th99 = al_cons([bcond, "eq", ".Lr5a_i32c"], _Th98),
    _Th100 = al_cons(['cmp-i', 5, 3], _Th99),
    _Th101 = al_cons([bcond, "ne", ".Lr5a_i32sw"], _Th100),
    _Th102 = al_cons([lbl, ".Lr5a_i32c"], _Th101),
    _Th103 = al_cons(['mov-rr', 7, 1], _Th102),
    _Th104 = al_cons(['mov-rr', 9, 4], _Th103),
    _Th105 = al_cons([lbl, ".Lr5a_i32q"], _Th104),
    _Th106 = al_cons(['cmp-i', 9, 4], _Th105),
    _Th107 = al_cons([bcond, "lo", ".Lr5a_i32s"], _Th106),
    _Th108 = al_cons(xa_r5a_r2(1019282432, 0, 2), _Th107),
    _Th109 = al_cons(xa_r5a_r2(1015088128, 0, 1), _Th108),
    _Th110 = al_cons(['sub-i', 9, 9, 4], _Th109),
    _Th111 = al_cons([b, ".Lr5a_i32q"], _Th110),
    _Th112 = al_cons([lbl, ".Lr5a_i32s"], _Th111),
    _Th113 = al_cons([cbz, 9, ".Lr5a_i32p2"], _Th112),
    _Th114 = al_cons(['ldr-w', 11, 2, 0], _Th113),
    _Th115 = al_cons(['str-w', 11, 1, 0], _Th114),
    _Th116 = al_cons(['add-i', 2, 2, 4], _Th115),
    _Th117 = al_cons(['add-i', 1, 1, 4], _Th116),
    _Th118 = al_cons(['sub-i', 9, 9, 1], _Th117),
    _Th119 = al_cons([b, ".Lr5a_i32s"], _Th118),
    _Th120 = al_cons([lbl, ".Lr5a_i32p2"], _Th119),
    _Th121 = al_cons(['cmp-i', 5, 3], _Th120),
    _Th122 = al_cons([bcond, "ne", ".Lr5a_i32dn"], _Th121),
    _Th123 = al_cons([movz, 9, 2047, 0], _Th122),
    _Th124 = al_cons([movz, 14, 256, 1], _Th123),
    _Th125 = al_cons([movz, 15, 512, 1], _Th124),
    _Th126 = al_cons([lbl, ".Lr5a_p2lp"], _Th125),
    _Th127 = al_cons(['ldr-rw', 11, 7, 9, 1], _Th126),
    _Th128 = al_cons(['sub-r', 12, 11, 14], _Th127),
    _Th129 = al_cons(['cmp-r', 12, 14], _Th128),
    _Th130 = al_cons([bcond, "hs", ".Lr5a_p2nx"], _Th129),
    _Th131 = al_cons([ubfm, 12, 11, 0, 3], _Th130),
    _Th132 = al_cons(['cmp-i', 12, 10], _Th131),
    _Th133 = al_cons([bcond, "hi", ".Lr5a_p2nx"], _Th132),
    _Th134 = al_cons([lsrv, 13, 9, 12], _Th133),
    _Th135 = al_cons(['ldr-rw', 13, 7, 13, 1], _Th134),
    _Th136 = al_cons(['sub-r', 16, 13, 14], _Th135),
    _Th137 = al_cons(['cmp-r', 16, 14], _Th136),
    _Th138 = al_cons([bcond, "hs", ".Lr5a_p2nx"], _Th137),
    _Th139 = al_cons([ubfm, 16, 13, 0, 3], _Th138),
    _Th140 = al_cons(['add-r', 12, 12, 16], _Th139),
    _Th141 = al_cons(['cmp-i', 12, 11], _Th140),
    _Th142 = al_cons([bcond, "hi", ".Lr5a_p2nx"], _Th141),
    _Th143 = al_cons([ubfm, 11, 11, 8, 15], _Th142),
    _Th144 = al_cons(['orr-r-lsl', 12, 12, 11, 8], _Th143),
    _Th145 = al_cons([ubfm, 13, 13, 8, 15], _Th144),
    _Th146 = al_cons(['orr-r-lsl', 12, 12, 13, 16], _Th145),
    _Th147 = al_cons(['orr-r', 12, 12, 15], _Th146),
    _Th148 = al_cons(['str-rw', 12, 7, 9, 1], _Th147),
    _Th149 = al_cons([lbl, ".Lr5a_p2nx"], _Th148),
    _Th150 = al_cons(['sub-i', 9, 9, 1], _Th149),
    _Th151 = al_cons(['cmp-i', 9, 0], _Th150),
    _Th152 = al_cons([bcond, "ge", ".Lr5a_p2lp"], _Th151),
    _Th153 = al_cons([lbl, ".Lr5a_i32dn"], _Th152),
    _Th154 = al_cons(['mov-rr', 0, 4], _Th153),
    _Th155 = al_cons([b, ".Lr5a_ext_r"], _Th154),
    _Th156 = al_cons([lbl, ".Lr5a_i32sw"], _Th155),
    _Th157 = al_cons(['mov-rr', 9, 4], _Th156),
    _Th158 = al_cons([lbl, ".Lr5a_swlp"], _Th157),
    _Th159 = al_cons([cbz, 9, ".Lr5a_i32dn"], _Th158),
    _Th160 = al_cons(['ldr-w', 11, 2, 0], _Th159),
    _Th161 = al_cons([ubfm, 12, 11, 0, 7], _Th160),
    _Th162 = al_cons([ubfm, 13, 11, 8, 15], _Th161),
    _Th163 = al_cons([ubfm, 14, 11, 16, 23], _Th162),
    _Th164 = al_cons([ubfm, 15, 11, 24, 31], _Th163),
    _Th165 = al_cons(['cmp-i', 5, 2], _Th164),
    _Th166 = al_cons([bcond, "ne", ".Lr5a_swnog"], _Th165),
    _Th167 = al_cons(['add-r', 12, 12, 13], _Th166),
    _Th168 = al_cons([ubfm, 12, 12, 0, 7], _Th167),
    _Th169 = al_cons(['add-r', 14, 14, 13], _Th168),
    _Th170 = al_cons([ubfm, 14, 14, 0, 7], _Th169),
    _Th171 = al_cons([lbl, ".Lr5a_swnog"], _Th170),
    _Th172 = al_cons(['orr-r-lsl', 14, 14, 13, 8], _Th171),
    _Th173 = al_cons(['orr-r-lsl', 14, 14, 12, 16], _Th172),
    _Th174 = al_cons(['orr-r-lsl', 14, 14, 15, 24], _Th173),
    _Th175 = al_cons(['str-w', 14, 1, 0], _Th174),
    _Th176 = al_cons(['add-i', 2, 2, 4], _Th175),
    _Th177 = al_cons(['add-i', 1, 1, 4], _Th176),
    _Th178 = al_cons(['sub-i', 9, 9, 1], _Th177),
    al_cons([b, ".Lr5a_swlp"], _Th178).

%% Emit one unrolled branchless 1-lit/2-lit 11-bit lookup step for AArch64 flt 13 (x9=bb, x10=bc, x3=lt, x7=out).
%% Uses x11=entry, x12/x13 scratch, x17=0x01000000, x16=0x02000000 (hoisted once per call!).
% local
xa_r5a_inf_lit_step(Mlbl, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([ubfm, 11, 9, 0, 10], _Th1),
    _Th3 = al_cons(['ldr-rw', 11, 3, 11, 1], _Th2),
    _Th4 = al_cons(['sub-r', 12, 11, 17], _Th3),
    _Th5 = al_cons(['cmp-r', 12, 16], _Th4),
    _Th6 = al_cons([bcond, "hs", Mlbl], _Th5),
    _Th7 = al_cons([ubfm, 12, 11, 0, 3], _Th6),
    _Th8 = al_cons([lsrv, 9, 9, 12], _Th7),
    _Th9 = al_cons(['sub-r', 10, 10, 12], _Th8),
    _Th10 = al_cons([ubfm, 12, 11, 8, 23], _Th9),
    _Th11 = al_cons(['str-h', 12, 7, 0], _Th10),
    _Th12 = al_cons([ubfm, 12, 11, 24, 31], _Th11),
    al_cons(['add-r', 7, 7, 12], _Th12).

%% Emit AArch64 `flt 13` (R5 DEFLATE fast inflate): zero stack frame (uses x0..x17 + v0), branchless 64b refill,
%% 3x unrolled 1/2-lit 11-bit lt, 2-level sec, 10-bit dt, 16B NEON match copy + dup.16b/8h/4s dist=1/2/3/4 RLE!
%% Entry: x1=dp, x2=rp(s_base), x3=pp(lt 16384B), x4=ocap. State at [x1+x4]: bp, olen, lb, ol.
% local
xa_r5a_inflate_onto(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".Lr5a_inf"], _Th1),
    _Th3 = al_cons(['add-r', 4, 1, 4], _Th2),
    _Th4 = al_cons(['ldr-x', 11, 4, 0], _Th3),
    _Th5 = al_cons(['ldr-x', 7, 4, 8], _Th4),
    _Th6 = al_cons(['ldr-x', 6, 4, 16], _Th5),
    _Th7 = al_cons(['ldr-x', 8, 4, 24], _Th6),
    _Th8 = al_cons(['add-r', 7, 1, 7], _Th7),
    _Th9 = al_cons(['add-r', 8, 1, 8], _Th8),
    _Th10 = al_cons([ubfm, 6, 6, 3, 63], _Th9),
    _Th11 = al_cons(['add-r', 6, 2, 6], _Th10),
    _Th12 = al_cons([ubfm, 5, 11, 3, 63], _Th11),
    _Th13 = al_cons(['add-r', 5, 2, 5], _Th12),
    _Th14 = al_cons([movz, 9, 0, 0], _Th13),
    _Th15 = al_cons([movz, 10, 0, 0], _Th14),
    _Th16 = al_cons([ubfm, 12, 11, 0, 2], _Th15),
    _Th17 = al_cons([cbz, 12, ".Lr5a_inf_go"], _Th16),
    _Th18 = al_cons(['ldr-b', 9, 5, 0], _Th17),
    _Th19 = al_cons([lsrv, 9, 9, 12], _Th18),
    _Th20 = al_cons([movz, 10, 8, 0], _Th19),
    _Th21 = al_cons(['sub-r', 10, 10, 12], _Th20),
    _Th22 = al_cons(['add-i', 5, 5, 1], _Th21),
    _Th23 = al_cons([lbl, ".Lr5a_inf_go"], _Th22),
    _Th24 = al_cons([movz, 17, 256, 1], _Th23),
    _Th25 = al_cons([movz, 16, 512, 1], _Th24),
    _Th26 = al_cons([lbl, ".Lr5a_inf_lp"], _Th25),
    _Th27 = al_cons(['cmp-r', 5, 6], _Th26),
    _Th28 = al_cons([bcond, "hi", ".Lr5a_inf_dn"], _Th27),
    _Th29 = al_cons(['cmp-r', 7, 8], _Th28),
    _Th30 = al_cons([bcond, "hi", ".Lr5a_inf_dn"], _Th29),
    _Th31 = al_cons(['ldr-x', 12, 5, 0], _Th30),
    _Th32 = al_cons([lslv, 12, 12, 10], _Th31),
    _Th33 = al_cons(['orr-r', 9, 9, 12], _Th32),
    _Th34 = al_cons([movz, 12, 63, 0], _Th33),
    _Th35 = al_cons(['sub-r', 12, 12, 10], _Th34),
    _Th36 = al_cons([ubfm, 12, 12, 3, 63], _Th35),
    _Th37 = al_cons(['add-r', 5, 5, 12], _Th36),
    _Th38 = al_cons([movz, 12, 56, 0], _Th37),
    _Th39 = al_cons(['orr-r', 10, 10, 12], _Th38),
    _Th40 = xa_r5a_inf_lit_step(".Lr5a_inf_m0", _Th39),
    _Th41 = xa_r5a_inf_lit_step(".Lr5a_inf_m", _Th40),
    _Th42 = xa_r5a_inf_lit_step(".Lr5a_inf_m", _Th41),
    _Th43 = al_cons([b, ".Lr5a_inf_lp"], _Th42),
    _Th44 = al_cons([lbl, ".Lr5a_inf_m"], _Th43),
    _Th45 = al_cons([movz, 12, 2048, 1], _Th44),
    _Th46 = al_cons(['cmp-r', 11, 12], _Th45),
    _Th47 = al_cons([bcond, "lo", ".Lr5a_inf_dn"], _Th46),
    _Th48 = al_cons(['cmp-i', 10, 44], _Th47),
    _Th49 = al_cons([bcond, "hs", ".Lr5a_inf_mr"], _Th48),
    _Th50 = al_cons(['cmp-r', 5, 6], _Th49),
    _Th51 = al_cons([bcond, "hi", ".Lr5a_inf_dn"], _Th50),
    _Th52 = al_cons(['ldr-x', 12, 5, 0], _Th51),
    _Th53 = al_cons([lslv, 12, 12, 10], _Th52),
    _Th54 = al_cons(['orr-r', 9, 9, 12], _Th53),
    _Th55 = al_cons([movz, 12, 63, 0], _Th54),
    _Th56 = al_cons(['sub-r', 12, 12, 10], _Th55),
    _Th57 = al_cons([ubfm, 12, 12, 3, 63], _Th56),
    _Th58 = al_cons(['add-r', 5, 5, 12], _Th57),
    _Th59 = al_cons([movz, 12, 56, 0], _Th58),
    _Th60 = al_cons(['orr-r', 10, 10, 12], _Th59),
    _Th61 = al_cons([b, ".Lr5a_inf_mr"], _Th60),
    _Th62 = al_cons([lbl, ".Lr5a_inf_m0"], _Th61),
    _Th63 = al_cons([movz, 12, 2048, 1], _Th62),
    _Th64 = al_cons(['cmp-r', 11, 12], _Th63),
    _Th65 = al_cons([bcond, "lo", ".Lr5a_inf_dn"], _Th64),
    _Th66 = al_cons([lbl, ".Lr5a_inf_mr"], _Th65),
    _Th67 = al_cons([movz, 12, 8192, 1], _Th66),
    _Th68 = al_cons(['cmp-r', 11, 12], _Th67),
    _Th69 = al_cons([bcond, "lo", ".Lr5a_inf_mgo"], _Th68),
    _Th70 = al_cons([ubfm, 12, 11, 0, 3], _Th69),
    _Th71 = al_cons(['cmp-i', 12, 1], _Th70),
    _Th72 = al_cons([bcond, "lo", ".Lr5a_inf_dn"], _Th71),
    _Th73 = al_cons(['cmp-i', 12, 4], _Th72),
    _Th74 = al_cons([bcond, "hi", ".Lr5a_inf_dn"], _Th73),
    _Th75 = al_cons([ubfm, 13, 11, 4, 15], _Th74),
    _Th76 = al_cons([movz, 14, 1, 0], _Th75),
    _Th77 = al_cons([lslv, 14, 14, 12], _Th76),
    _Th78 = al_cons(['sub-i', 14, 14, 1], _Th77),
    _Th79 = al_cons([ubfm, 15, 9, 11, 63], _Th78),
    _Th80 = al_cons(['and-r', 15, 15, 14], _Th79),
    _Th81 = al_cons(['add-r', 13, 13, 15], _Th80),
    _Th82 = al_cons(['cmp-i', 13, 3072], _Th81),
    _Th83 = al_cons([bcond, "hs", ".Lr5a_inf_dn"], _Th82),
    _Th84 = al_cons(['ldr-rw', 11, 3, 13, 1], _Th83),
    _Th85 = al_cons([movz, 12, 2048, 1], _Th84),
    _Th86 = al_cons(['cmp-r', 11, 12], _Th85),
    _Th87 = al_cons([bcond, "hs", ".Lr5a_inf_mgo"], _Th86),
    _Th88 = al_cons(['sub-r', 12, 11, 17], _Th87),
    _Th89 = al_cons(['cmp-r', 12, 17], _Th88),
    _Th90 = al_cons([bcond, "hs", ".Lr5a_inf_dn"], _Th89),
    _Th91 = al_cons([ubfm, 12, 11, 0, 3], _Th90),
    _Th92 = al_cons(['cmp-i', 12, 12], _Th91),
    _Th93 = al_cons([bcond, "lo", ".Lr5a_inf_dn"], _Th92),
    _Th94 = al_cons([ubfm, 13, 11, 8, 15], _Th93),
    _Th95 = al_cons(['str-b', 13, 7, 0], _Th94),
    _Th96 = al_cons(['add-i', 7, 7, 1], _Th95),
    _Th97 = al_cons([lsrv, 9, 9, 12], _Th96),
    _Th98 = al_cons(['sub-r', 10, 10, 12], _Th97),
    _Th99 = al_cons([b, ".Lr5a_inf_lp"], _Th98),
    _Th100 = al_cons([lbl, ".Lr5a_inf_mgo"], _Th99),
    _Th101 = al_cons([movz, 12, 4096, 1], _Th100),
    _Th102 = al_cons(['cmp-r', 11, 12], _Th101),
    _Th103 = al_cons([bcond, "hs", ".Lr5a_inf_dn"], _Th102),
    _Th104 = al_cons([ubfm, 12, 11, 0, 3], _Th103),
    _Th105 = al_cons([cbz, 12, ".Lr5a_inf_dn"], _Th104),
    _Th106 = al_cons([ubfm, 13, 11, 22, 24], _Th105),
    _Th107 = al_cons([lsrv, 14, 9, 12], _Th106),
    _Th108 = al_cons(['add-r', 15, 12, 13], _Th107),
    _Th109 = al_cons([movz, 0, 1, 0], _Th108),
    _Th110 = al_cons([lslv, 0, 0, 13], _Th109),
    _Th111 = al_cons(['sub-i', 0, 0, 1], _Th110),
    _Th112 = al_cons(['and-r', 14, 14, 0], _Th111),
    _Th113 = al_cons([ubfm, 11, 11, 13, 21], _Th112),
    _Th114 = al_cons(['add-r', 11, 11, 14], _Th113),
    _Th115 = al_cons(['sub-i', 12, 11, 1], _Th114),
    _Th116 = al_cons(['cmp-i', 12, 257], _Th115),
    _Th117 = al_cons([bcond, "hi", ".Lr5a_inf_dn"], _Th116),
    _Th118 = al_cons([lsrv, 14, 9, 15], _Th117),
    _Th119 = al_cons([ubfm, 12, 14, 0, 9], _Th118),
    _Th120 = al_cons(['add-i12', 13, 3, 3], _Th119),
    _Th121 = al_cons(['ldr-rw', 12, 13, 12, 1], _Th120),
    _Th122 = al_cons(['sub-i', 13, 12, 1], _Th121),
    _Th123 = al_cons([movz, 0, 4096, 1], _Th122),
    _Th124 = al_cons(['sub-i', 0, 0, 1], _Th123),
    _Th125 = al_cons(['cmp-r', 13, 0], _Th124),
    _Th126 = al_cons([bcond, "hs", ".Lr5a_inf_dn"], _Th125),
    _Th127 = al_cons([ubfm, 13, 12, 0, 3], _Th126),
    _Th128 = al_cons([cbz, 13, ".Lr5a_inf_dn"], _Th127),
    _Th129 = al_cons([lsrv, 14, 14, 13], _Th128),
    _Th130 = al_cons([ubfm, 0, 12, 24, 27], _Th129),
    _Th131 = al_cons(['add-r', 15, 15, 13], _Th130),
    _Th132 = al_cons(['add-r', 15, 15, 0], _Th131),
    _Th133 = al_cons(['cmp-r', 15, 10], _Th132),
    _Th134 = al_cons([bcond, "hi", ".Lr5a_inf_dn"], _Th133),
    _Th135 = al_cons([movz, 13, 1, 0], _Th134),
    _Th136 = al_cons([lslv, 13, 13, 0], _Th135),
    _Th137 = al_cons(['sub-i', 13, 13, 1], _Th136),
    _Th138 = al_cons(['and-r', 14, 14, 13], _Th137),
    _Th139 = al_cons([ubfm, 12, 12, 9, 23], _Th138),
    _Th140 = al_cons(['add-r', 12, 12, 14], _Th139),
    _Th141 = al_cons([cbz, 12, ".Lr5a_inf_dn"], _Th140),
    _Th142 = al_cons(['sub-r', 13, 7, 1], _Th141),
    _Th143 = al_cons(['cmp-r', 12, 13], _Th142),
    _Th144 = al_cons([bcond, "hi", ".Lr5a_inf_dn"], _Th143),
    _Th145 = al_cons([lsrv, 9, 9, 15], _Th144),
    _Th146 = al_cons(['sub-r', 10, 10, 15], _Th145),
    _Th147 = al_cons(['mov-rr', 14, 7], _Th146),
    _Th148 = al_cons(['add-r', 7, 7, 11], _Th147),
    _Th149 = al_cons(['sub-r', 13, 14, 12], _Th148),
    _Th150 = al_cons(['cmp-i', 12, 16], _Th149),
    _Th151 = al_cons([bcond, "lo", ".Lr5a_inf_csm"], _Th150),
    _Th152 = al_cons(xa_r5a_r2(1019282432, 0, 13), _Th151),
    _Th153 = al_cons(xa_r5a_r2(1015088128, 0, 14), _Th152),
    _Th154 = al_cons(['cmp-i', 11, 16], _Th153),
    _Th155 = al_cons([bcond, "le", ".Lr5a_inf_lp"], _Th154),
    _Th156 = al_cons([lbl, ".Lr5a_inf_c16"], _Th155),
    _Th157 = al_cons(['sub-i', 11, 11, 16], _Th156),
    _Th158 = al_cons(xa_r5a_r2(1019282432, 0, 13), _Th157),
    _Th159 = al_cons(xa_r5a_r2(1015088128, 0, 14), _Th158),
    _Th160 = al_cons(['cmp-i', 11, 16], _Th159),
    _Th161 = al_cons([bcond, "gt", ".Lr5a_inf_c16"], _Th160),
    _Th162 = al_cons([b, ".Lr5a_inf_lp"], _Th161),
    _Th163 = al_cons([lbl, ".Lr5a_inf_csm"], _Th162),
    _Th164 = al_cons(['cmp-i', 12, 1], _Th163),
    _Th165 = al_cons([bcond, "ne", ".Lr5a_inf_d2"], _Th164),
    _Th166 = al_cons(['ldr-b', 15, 13, 0], _Th165),
    _Th167 = al_cons(xa_r5a_r2(1308691456, 0, 15), _Th166),
    _Th168 = al_cons([b, ".Lr5a_inf_rle"], _Th167),
    _Th169 = al_cons([lbl, ".Lr5a_inf_d2"], _Th168),
    _Th170 = al_cons(['cmp-i', 12, 2], _Th169),
    _Th171 = al_cons([bcond, "ne", ".Lr5a_inf_d4"], _Th170),
    _Th172 = al_cons(['ldr-h', 15, 13, 0], _Th171),
    _Th173 = al_cons(xa_r5a_r2(1308756992, 0, 15), _Th172),
    _Th174 = al_cons([b, ".Lr5a_inf_rle"], _Th173),
    _Th175 = al_cons([lbl, ".Lr5a_inf_d4"], _Th174),
    _Th176 = al_cons(['cmp-i', 12, 4], _Th175),
    _Th177 = al_cons([bcond, "ne", ".Lr5a_inf_d3"], _Th176),
    _Th178 = al_cons(['ldr-w', 15, 13, 0], _Th177),
    _Th179 = al_cons(xa_r5a_r2(1308888064, 0, 15), _Th178),
    _Th180 = al_cons([lbl, ".Lr5a_inf_rle"], _Th179),
    _Th181 = al_cons(xa_r5a_r2(1015088128, 0, 14), _Th180),
    _Th182 = al_cons(['cmp-i', 11, 16], _Th181),
    _Th183 = al_cons([bcond, "le", ".Lr5a_inf_lp"], _Th182),
    _Th184 = al_cons([lbl, ".Lr5a_inf_rlp"], _Th183),
    _Th185 = al_cons(['sub-i', 11, 11, 16], _Th184),
    _Th186 = al_cons(xa_r5a_r2(1015088128, 0, 14), _Th185),
    _Th187 = al_cons(['cmp-i', 11, 16], _Th186),
    _Th188 = al_cons([bcond, "gt", ".Lr5a_inf_rlp"], _Th187),
    _Th189 = al_cons([b, ".Lr5a_inf_lp"], _Th188),
    _Th190 = al_cons([lbl, ".Lr5a_inf_d3"], _Th189),
    _Th191 = al_cons(['cmp-i', 12, 3], _Th190),
    _Th192 = al_cons([bcond, "ne", ".Lr5a_inf_d8"], _Th191),
    _Th193 = al_cons(['ldr-w', 15, 13, 0], _Th192),
    _Th194 = al_cons([ubfm, 15, 15, 0, 23], _Th193),
    _Th195 = al_cons(['orr-r-lsl', 15, 15, 15, 24], _Th194),
    _Th196 = al_cons([lbl, ".Lr5a_inf_r3"], _Th195),
    _Th197 = al_cons(['str-x', 15, 14, 0], _Th196),
    _Th198 = al_cons(['add-i', 14, 14, 6], _Th197),
    _Th199 = al_cons(['sub-i', 11, 11, 6], _Th198),
    _Th200 = al_cons(['cmp-i', 11, 0], _Th199),
    _Th201 = al_cons([bcond, "gt", ".Lr5a_inf_r3"], _Th200),
    _Th202 = al_cons([b, ".Lr5a_inf_lp"], _Th201),
    _Th203 = al_cons([lbl, ".Lr5a_inf_d8"], _Th202),
    _Th204 = al_cons(['cmp-i', 12, 8], _Th203),
    _Th205 = al_cons([bcond, "lo", ".Lr5a_inf_d1"], _Th204),
    _Th206 = al_cons([lbl, ".Lr5a_inf_c8"], _Th205),
    _Th207 = al_cons(['ldr-x', 15, 13, 0], _Th206),
    _Th208 = al_cons(['str-x', 15, 14, 0], _Th207),
    _Th209 = al_cons(['add-i', 13, 13, 8], _Th208),
    _Th210 = al_cons(['add-i', 14, 14, 8], _Th209),
    _Th211 = al_cons(['sub-i', 11, 11, 8], _Th210),
    _Th212 = al_cons(['cmp-i', 11, 0], _Th211),
    _Th213 = al_cons([bcond, "gt", ".Lr5a_inf_c8"], _Th212),
    _Th214 = al_cons([b, ".Lr5a_inf_lp"], _Th213),
    _Th215 = al_cons([lbl, ".Lr5a_inf_d1"], _Th214),
    _Th216 = al_cons(['ldr-b', 15, 13, 0], _Th215),
    _Th217 = al_cons(['str-b', 15, 14, 0], _Th216),
    _Th218 = al_cons(['add-i', 13, 13, 1], _Th217),
    _Th219 = al_cons(['add-i', 14, 14, 1], _Th218),
    _Th220 = al_cons(['sub-i', 11, 11, 1], _Th219),
    _Th221 = al_cons(['cmp-i', 11, 0], _Th220),
    _Th222 = al_cons([bcond, "gt", ".Lr5a_inf_d1"], _Th221),
    _Th223 = al_cons([b, ".Lr5a_inf_lp"], _Th222),
    _Th224 = al_cons([lbl, ".Lr5a_inf_dn"], _Th223),
    _Th225 = al_cons(['sub-r', 5, 5, 2], _Th224),
    _Th226 = al_cons([ubfm, 5, 5, 61, 60], _Th225),
    _Th227 = al_cons(['sub-r', 5, 5, 10], _Th226),
    _Th228 = al_cons(['str-x', 5, 4, 0], _Th227),
    _Th229 = al_cons(['sub-r', 7, 7, 1], _Th228),
    _Th230 = al_cons(['str-x', 7, 4, 8], _Th229),
    _Th231 = al_cons([movz, 0, 1, 0], _Th230),
    al_cons([b, ".Lr5a_inf_r"], _Th231).

%% Broadcast 32-bit signed constant `c` into NEON `vd.4s` using x14 (`movz`/`movk` + `dup.4s`).
% local
xa_r5a_dup_s4_full(Vd, C, Acc) ->
    U = (C band 4294967295),
    Lo = (U band 65535),
    Hi = (U bsr 16),
    A0 = case (Hi == 0) of
        true -> al_cons([movz, 14, Lo, 0], Acc);
        false -> [[movk, 14, Hi, 1] | al_cons([movz, 14, Lo, 0], Acc)]
    end,
    al_cons(xa_r5a_r2(1308888064, Vd, 14), A0).

%% Fancy 4:2:0 chroma upsample (8+2 bytes at [r0] & [r1] -> 16 u16 pixels in v_lo.8h & v_hi.8h; optional -128 if sub128).
%% Clobbers v0, v1, v2, v3, v28, v29, v30, v31; uses hoisted v27 = 8 (8h), v26 = 128 (8h).
% local
xa_r5a_fancy_ch(R0, R1, VLo, VHi, Sub128, Acc) ->
    A0 = begin
        _Th1 = Acc,
        _Th2 = al_cons(['ldr-d', 0, R0, 0], _Th1),
        _Th3 = al_cons(['ldr-d', 1, R1, 0], _Th2),
        _Th4 = al_cons(xa_r5a_r2(789095424, 0, 0), _Th3),
        _Th5 = al_cons(xa_r5a_r2(789095424, 1, 1), _Th4),
        _Th6 = al_cons(['v-add', h8, 28, 0, 0], _Th5),
        _Th7 = al_cons(['v-add', h8, 28, 28, 0], _Th6),
        _Th8 = al_cons(['v-add', h8, 28, 28, 1], _Th7),
        _Th9 = al_cons(['add-i', 14, R0, 1], _Th8),
        _Th10 = al_cons(['add-i', 15, R1, 1], _Th9),
        _Th11 = al_cons(['ldr-d', 0, 14, 0], _Th10),
        _Th12 = al_cons(['ldr-d', 1, 15, 0], _Th11),
        _Th13 = al_cons(xa_r5a_r2(789095424, 0, 0), _Th12),
        _Th14 = al_cons(xa_r5a_r2(789095424, 1, 1), _Th13),
        _Th15 = al_cons(['v-add', h8, 29, 0, 0], _Th14),
        _Th16 = al_cons(['v-add', h8, 29, 29, 0], _Th15),
        _Th17 = al_cons(['v-add', h8, 29, 29, 1], _Th16),
        _Th18 = al_cons(['add-i', 14, R0, 2], _Th17),
        _Th19 = al_cons(['add-i', 15, R1, 2], _Th18),
        _Th20 = al_cons(['ldr-d', 0, 14, 0], _Th19),
        _Th21 = al_cons(['ldr-d', 1, 15, 0], _Th20),
        _Th22 = al_cons(xa_r5a_r2(789095424, 0, 0), _Th21),
        _Th23 = al_cons(xa_r5a_r2(789095424, 1, 1), _Th22),
        _Th24 = al_cons(['v-add', h8, 30, 0, 0], _Th23),
        _Th25 = al_cons(['v-add', h8, 30, 30, 0], _Th24),
        _Th26 = al_cons(['v-add', h8, 30, 30, 1], _Th25),
        _Th27 = al_cons(['v-add', h8, 31, 29, 29], _Th26),
        _Th28 = al_cons(['v-add', h8, 31, 31, 29], _Th27),
        _Th29 = al_cons(['v-add', h8, 31, 31, 27], _Th28),
        _Th30 = al_cons(['v-add', h8, 28, 31, 28], _Th29),
        _Th31 = al_cons(xa_r5a_r2(1864107008, 28, 28), _Th30),
        al_cons(['v-add', h8, 30, 31, 30], _Th31)
    end,
    A1 = case al_truthy(Sub128) of
        true ->
            _Th1_1 = A0,
            _Th2_1 = al_cons([movz, 14, 1, 0], _Th1_1),
            _Th3_1 = al_cons(xa_r5a_r2(1308756992, 31, 14), _Th2_1),
            _Th4_1 = al_cons(['v-sub', h8, 30, 30, 31], _Th3_1),
            al_cons(xa_r5a_r2(1864107008, 30, 30), _Th4_1);
        false -> al_cons(xa_r5a_r2(1864107008, 30, 30), A0)
    end,
    A2 = begin
        _Th1_2 = A1,
        _Th2_2 = al_cons(xa_r5a_r3(1312831488, VLo, 28, 30), _Th1_2),
        al_cons(xa_r5a_r3(1312847872, VHi, 28, 30), _Th2_2)
    end,
    case al_truthy(Sub128) of
        true ->
            _Th1_3 = A2,
            _Th2_3 = al_cons(['v-sub', h8, VLo, VLo, 26], _Th1_3),
            al_cons(['v-sub', h8, VHi, VHi, 26], _Th2_3);
        false -> A2
    end.

%% Convert 8 pixels (vy.8h, vcb.8h signed, vcr.8h signed) -> R/G/B in v28/v29/v30 (8h) using exact 32b JPEG BT.601!
%% Hoisted constants: v20=91881, v21=-22554, v22=-46802, v23=116130, v24=32768.
% local
xa_r5a_jpeg_ycc8(Vy, Vcb, Vcr, Acc) ->
    Half = fun(A, IsHi) -> Wop = case al_truthy(IsHi) of
            true -> 1326490624;
            false -> 252748800
        end,
        Uop = case al_truthy(IsHi) of
            true -> 1863361536;
            false -> 789619712
        end,
        Nop = case al_truthy(IsHi) of
            true -> 1314998272;
            false -> 241256448
        end,
        _Th1 = A,
        _Th2 = al_cons(xa_r5a_r2(Uop, 2, Vy), _Th1),
        _Th3 = al_cons(xa_r5a_r2(Wop, 3, Vcb), _Th2),
        _Th4 = al_cons(xa_r5a_r2(Wop, 31, Vcr), _Th3),
        _Th5 = al_cons(['v-mov', 25, 24], _Th4),
        _Th6 = al_cons(xa_r5a_r3(1319146496, 25, 31, 20), _Th5),
        _Th7 = al_cons(xa_r5a_r2(1328546816, 25, 25), _Th6),
        _Th8 = al_cons(['v-add', s4, 25, 25, 2], _Th7),
        _Th9 = al_cons(xa_r5a_r2(Nop, 28, 25), _Th8),
        _Th10 = al_cons(['v-mov', 25, 24], _Th9),
        _Th11 = al_cons(xa_r5a_r3(1319146496, 25, 3, 21), _Th10),
        _Th12 = al_cons(xa_r5a_r3(1319146496, 25, 31, 22), _Th11),
        _Th13 = al_cons(xa_r5a_r2(1328546816, 25, 25), _Th12),
        _Th14 = al_cons(['v-add', s4, 25, 25, 2], _Th13),
        _Th15 = al_cons(xa_r5a_r2(Nop, 29, 25), _Th14),
        _Th16 = al_cons(['v-mov', 25, 24], _Th15),
        _Th17 = al_cons(xa_r5a_r3(1319146496, 25, 3, 23), _Th16),
        _Th18 = al_cons(xa_r5a_r2(1328546816, 25, 25), _Th17),
        _Th19 = al_cons(['v-add', s4, 25, 25, 2], _Th18),
        al_cons(xa_r5a_r2(Nop, 30, 25), _Th19) end,
    Half(Half(Acc, nil), true).

%% Convert 8 pixels (vy.8h, vu.8h, vv.8h unsigned) -> R/G/B in v28/v29/v30 (8h) using exact 32b VP8 ITU-R BT.601!
%% Hoisted constants: v20=19077, v21=26149, v22=6419, v23=13320, v24=33050, v25=-14234, v26=8708, v19=255(16b).
% local
xa_r5a_vp8_yuv8(Vy, Vu, Vv, Acc) ->
    Half = fun(A, IsHi) -> Uop = case al_truthy(IsHi) of
            true -> 1863361536;
            false -> 789619712
        end,
        Nop = case al_truthy(IsHi) of
            true -> 1314998272;
            false -> 241256448
        end,
        _Th1 = A,
        _Th2 = al_cons(xa_r5a_r2(Uop, 2, Vy), _Th1),
        _Th3 = al_cons(xa_r5a_r3(1319148544, 2, 2, 20), _Th2),
        _Th4 = al_cons(xa_r5a_r2(1329071104, 2, 2), _Th3),
        _Th5 = al_cons(xa_r5a_r2(Uop, 3, Vu), _Th4),
        _Th6 = al_cons(xa_r5a_r2(Uop, 31, Vv), _Th5),
        _Th7 = al_cons(xa_r5a_r3(1319148544, 16, 31, 21), _Th6),
        _Th8 = al_cons(xa_r5a_r2(1329071104, 16, 16), _Th7),
        _Th9 = al_cons(['v-add', s4, 16, 16, 2], _Th8),
        _Th10 = al_cons(['v-add', s4, 16, 16, 25], _Th9),
        _Th11 = al_cons(xa_r5a_r2(1329202176, 16, 16), _Th10),
        _Th12 = al_cons(xa_r5a_r2(Nop, 28, 16), _Th11),
        _Th13 = al_cons(xa_r5a_r3(1319148544, 16, 3, 22), _Th12),
        _Th14 = al_cons(xa_r5a_r2(1329071104, 16, 16), _Th13),
        _Th15 = al_cons(xa_r5a_r3(1319148544, 17, 31, 23), _Th14),
        _Th16 = al_cons(xa_r5a_r2(1329071104, 17, 17), _Th15),
        _Th17 = al_cons(['v-sub', s4, 16, 2, 16], _Th16),
        _Th18 = al_cons(['v-sub', s4, 16, 16, 17], _Th17),
        _Th19 = al_cons(['v-add', s4, 16, 16, 26], _Th18),
        _Th20 = al_cons(xa_r5a_r2(1329202176, 16, 16), _Th19),
        _Th21 = al_cons(xa_r5a_r2(Nop, 29, 16), _Th20),
        _Th22 = al_cons(xa_r5a_r3(1319148544, 16, 3, 24), _Th21),
        _Th23 = al_cons(xa_r5a_r2(1329071104, 16, 16), _Th22),
        _Th24 = al_cons(['v-add', s4, 16, 16, 2], _Th23),
        _Th25 = al_cons(['v-add', s4, 16, 16, 18], _Th24),
        _Th26 = al_cons(xa_r5a_r2(1329202176, 16, 16), _Th25),
        al_cons(xa_r5a_r2(Nop, 30, 16), _Th26) end,
    Half(Half(Acc, nil), true).

%% Emit AArch64 NEON `flt 10` color kernels: bpp=11/12 (JPEG 4:2:0 RGB24 st3.16b) & bpp=14/15 (VP8 fancy RGBA32 st4.16b)!
%% bpp=12/14 accept a 32B pointer descriptor pp={u0p, u1p, v0p, v1p} for direct zero-copy planar I420 conversion!
%% Entry: x1=dp, x2=yp, x3=c0p/pp, x4=rb, x5=bpp, x15=fbm>>12. Uses only x0..x17, v0..v7, v16..v31!
% local
xa_r5a_color_onto(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".Lr5a_color"], _Th1),
    _Th3 = al_cons(['cmp-i', 4, 20], _Th2),
    _Th4 = al_cons([bcond, "lo", ".Lr5a_col_z"], _Th3),
    _Th5 = al_cons(['sub-i', 6, 4, 4], _Th4),
    _Th6 = al_cons([ubfm, 6, 6, 4, 63], _Th5),
    _Th7 = al_cons([ubfm, 6, 6, 60, 59], _Th6),
    _Th8 = al_cons([cbz, 6, ".Lr5a_col_z"], _Th7),
    _Th9 = al_cons([ubfm, 7, 15, 0, 3], _Th8),
    _Th10 = al_cons([ubfm, 8, 15, 4, 27], _Th9),
    _Th11 = al_cons(['cmp-i', 5, 11], _Th10),
    _Th12 = al_cons([bcond, "eq", ".Lr5a_c420"], _Th11),
    _Th13 = al_cons(['cmp-i', 5, 12], _Th12),
    _Th14 = al_cons([bcond, "eq", ".Lr5a_c4pl"], _Th13),
    _Th15 = al_cons(['cmp-i', 5, 15], _Th14),
    _Th16 = al_cons([bcond, "eq", ".Lr5a_vp8f"], _Th15),
    _Th17 = al_cons(['cmp-i', 5, 14], _Th16),
    _Th18 = al_cons([bcond, "eq", ".Lr5a_vfpl"], _Th17),
    _Th19 = al_cons([b, ".Lr5a_col_z"], _Th18),
    _Th20 = al_cons([lbl, ".Lr5a_c4pl"], _Th19),
    _Th21 = al_cons(['ldr-x', 9, 3, 8], _Th20),
    _Th22 = al_cons(['ldr-x', 10, 3, 16], _Th21),
    _Th23 = al_cons(['ldr-x', 11, 3, 24], _Th22),
    _Th24 = al_cons(['ldr-x', 3, 3, 0], _Th23),
    _Th25 = al_cons([b, ".Lr5a_c4pgo"], _Th24),
    _Th26 = al_cons([lbl, ".Lr5a_c420"], _Th25),
    _Th27 = al_cons(['mov-rr', 9, 3], _Th26),
    _Th28 = al_cons(['cmp-i', 7, 1], _Th27),
    _Th29 = al_cons([bcond, "ne", ".Lr5a_c4m2"], _Th28),
    _Th30 = al_cons(['add-r', 9, 3, 8], _Th29),
    _Th31 = al_cons([b, ".Lr5a_c4go"], _Th30),
    _Th32 = al_cons([lbl, ".Lr5a_c4m2"], _Th31),
    _Th33 = al_cons(['cmp-i', 7, 2], _Th32),
    _Th34 = al_cons([bcond, "ne", ".Lr5a_c4go"], _Th33),
    _Th35 = al_cons(['sub-r', 9, 3, 8], _Th34),
    _Th36 = al_cons([lbl, ".Lr5a_c4go"], _Th35),
    _Th37 = al_cons(['add-r-lsl', 10, 3, 8, 3], _Th36),
    _Th38 = al_cons(['add-r-lsl', 11, 9, 8, 3], _Th37),
    _Th39 = al_cons([lbl, ".Lr5a_c4pgo"], _Th38),
    _Th40 = al_cons(['add-i', 1, 1, 6], _Th39),
    _Th41 = al_cons(['add-i', 2, 2, 2], _Th40),
    _Th42 = al_cons(['mov-rr', 12, 6], _Th41),
    _Th43 = xa_r5a_dup_s4_full(20, 91881, _Th42),
    _Th44 = xa_r5a_dup_s4_full(21, -22554, _Th43),
    _Th45 = xa_r5a_dup_s4_full(22, -46802, _Th44),
    _Th46 = xa_r5a_dup_s4_full(23, 116130, _Th45),
    _Th47 = xa_r5a_dup_s4_full(24, 32768, _Th46),
    _Th48 = al_cons([movz, 14, 128, 0], _Th47),
    _Th49 = al_cons(xa_r5a_r2(1308756992, 26, 14), _Th48),
    _Th50 = al_cons([movz, 14, 8, 0], _Th49),
    _Th51 = al_cons(xa_r5a_r2(1308756992, 27, 14), _Th50),
    _Th52 = al_cons([lbl, ".Lr5a_c4lp"], _Th51),
    _Th53 = xa_r5a_fancy_ch(3, 9, 4, 5, true, _Th52),
    _Th54 = xa_r5a_fancy_ch(10, 11, 6, 7, true, _Th53),
    _Th55 = al_cons(xa_r5a_r2(1019282432, 0, 2), _Th54),
    _Th56 = al_cons(xa_r5a_r2(1862837248, 1, 0), _Th55),
    _Th57 = al_cons(xa_r5a_r2(789095424, 0, 0), _Th56),
    _Th58 = xa_r5a_jpeg_ycc8(0, 4, 6, _Th57),
    _Th59 = al_cons(xa_r5a_r2(773924864, 16, 28), _Th58),
    _Th60 = al_cons(xa_r5a_r2(773924864, 17, 29), _Th59),
    _Th61 = al_cons(xa_r5a_r2(773924864, 18, 30), _Th60),
    _Th62 = xa_r5a_jpeg_ycc8(1, 5, 7, _Th61),
    _Th63 = al_cons(xa_r5a_r2(1847666688, 16, 28), _Th62),
    _Th64 = al_cons(xa_r5a_r2(1847666688, 17, 29), _Th63),
    _Th65 = al_cons(xa_r5a_r2(1847666688, 18, 30), _Th64),
    _Th66 = al_cons(['raw-u32', 1285505072], _Th65),
    _Th67 = al_cons(['add-i', 3, 3, 8], _Th66),
    _Th68 = al_cons(['add-i', 9, 9, 8], _Th67),
    _Th69 = al_cons(['add-i', 10, 10, 8], _Th68),
    _Th70 = al_cons(['add-i', 11, 11, 8], _Th69),
    _Th71 = al_cons(['sub-i', 12, 12, 16], _Th70),
    _Th72 = al_cons([cbnz, 12, ".Lr5a_c4lp"], _Th71),
    _Th73 = al_cons(['mov-rr', 0, 6], _Th72),
    _Th74 = al_cons([b, ".Lr5a_col_r"], _Th73),
    _Th75 = al_cons([lbl, ".Lr5a_vfpl"], _Th74),
    _Th76 = al_cons(['ldr-x', 9, 3, 8], _Th75),
    _Th77 = al_cons(['ldr-x', 10, 3, 16], _Th76),
    _Th78 = al_cons(['ldr-x', 11, 3, 24], _Th77),
    _Th79 = al_cons(['ldr-x', 3, 3, 0], _Th78),
    _Th80 = al_cons([b, ".Lr5a_vfpgo"], _Th79),
    _Th81 = al_cons([lbl, ".Lr5a_vp8f"], _Th80),
    _Th82 = al_cons(['mov-rr', 9, 3], _Th81),
    _Th83 = al_cons(['cmp-i', 7, 1], _Th82),
    _Th84 = al_cons([bcond, "ne", ".Lr5a_vfm2"], _Th83),
    _Th85 = al_cons(['add-r', 9, 3, 8], _Th84),
    _Th86 = al_cons([b, ".Lr5a_vfgo"], _Th85),
    _Th87 = al_cons([lbl, ".Lr5a_vfm2"], _Th86),
    _Th88 = al_cons(['cmp-i', 7, 2], _Th87),
    _Th89 = al_cons([bcond, "ne", ".Lr5a_vfgo"], _Th88),
    _Th90 = al_cons(['sub-r', 9, 3, 8], _Th89),
    _Th91 = al_cons([lbl, ".Lr5a_vfgo"], _Th90),
    _Th92 = al_cons(['add-r-lsl', 14, 8, 8, 2], _Th91),
    _Th93 = al_cons(['add-r', 14, 14, 14], _Th92),
    _Th94 = al_cons(['add-r', 10, 3, 14], _Th93),
    _Th95 = al_cons(['add-r', 11, 9, 14], _Th94),
    _Th96 = al_cons([lbl, ".Lr5a_vfpgo"], _Th95),
    _Th97 = al_cons(['add-i', 1, 1, 8], _Th96),
    _Th98 = al_cons(['add-i', 2, 2, 2], _Th97),
    _Th99 = al_cons(['mov-rr', 12, 6], _Th98),
    _Th100 = xa_r5a_dup_s4_full(20, 19077, _Th99),
    _Th101 = xa_r5a_dup_s4_full(21, 26149, _Th100),
    _Th102 = xa_r5a_dup_s4_full(22, 6419, _Th101),
    _Th103 = xa_r5a_dup_s4_full(23, 13320, _Th102),
    _Th104 = xa_r5a_dup_s4_full(24, 33050, _Th103),
    _Th105 = xa_r5a_dup_s4_full(25, -14234, _Th104),
    _Th106 = xa_r5a_dup_s4_full(26, 8708, _Th105),
    _Th107 = al_cons([movz, 14, 8, 0], _Th106),
    _Th108 = al_cons(xa_r5a_r2(1308756992, 27, 14), _Th107),
    _Th109 = al_cons(['raw-u32', 1325918195], _Th108),
    _Th110 = al_cons([lbl, ".Lr5a_vflp"], _Th109),
    _Th111 = al_cons(['cmp-i', 7, 3], _Th110),
    _Th112 = al_cons([bcond, "eq", ".Lr5a_vfnr"], _Th111),
    _Th113 = xa_r5a_fancy_ch(3, 9, 4, 5, nil, _Th112),
    _Th114 = xa_r5a_fancy_ch(10, 11, 6, 7, nil, _Th113),
    _Th115 = al_cons([b, ".Lr5a_vfcv"], _Th114),
    _Th116 = al_cons([lbl, ".Lr5a_vfnr"], _Th115),
    _Th117 = al_cons(['add-i', 14, 3, 1], _Th116),
    _Th118 = al_cons(['ldr-d', 4, 14, 0], _Th117),
    _Th119 = al_cons(['add-i', 15, 10, 1], _Th118),
    _Th120 = al_cons(['ldr-d', 6, 15, 0], _Th119),
    _Th121 = al_cons(['raw-u32', 1308899460], _Th120),
    _Th122 = al_cons(['raw-u32', 1309030598], _Th121),
    _Th123 = al_cons(xa_r5a_r2(1862837248, 5, 4), _Th122),
    _Th124 = al_cons(xa_r5a_r2(789095424, 4, 4), _Th123),
    _Th125 = al_cons(xa_r5a_r2(1862837248, 7, 6), _Th124),
    _Th126 = al_cons(xa_r5a_r2(789095424, 6, 6), _Th125),
    _Th127 = al_cons([lbl, ".Lr5a_vfcv"], _Th126),
    _Th128 = al_cons(xa_r5a_r2(1019282432, 0, 2), _Th127),
    _Th129 = al_cons(xa_r5a_r2(1862837248, 1, 0), _Th128),
    _Th130 = al_cons(xa_r5a_r2(789095424, 0, 0), _Th129),
    _Th131 = xa_r5a_dup_s4_full(18, -17685, _Th130),
    _Th132 = xa_r5a_vp8_yuv8(0, 4, 6, _Th131),
    _Th133 = al_cons(['v-mov', 0, 28], _Th132),
    _Th134 = al_cons(['v-mov', 4, 29], _Th133),
    _Th135 = al_cons(['v-mov', 6, 30], _Th134),
    _Th136 = xa_r5a_vp8_yuv8(1, 5, 7, _Th135),
    _Th137 = al_cons(xa_r5a_r2(773924864, 16, 0), _Th136),
    _Th138 = al_cons(xa_r5a_r2(773924864, 17, 4), _Th137),
    _Th139 = al_cons(xa_r5a_r2(773924864, 18, 6), _Th138),
    _Th140 = al_cons(xa_r5a_r2(1847666688, 16, 28), _Th139),
    _Th141 = al_cons(xa_r5a_r2(1847666688, 17, 29), _Th140),
    _Th142 = al_cons(xa_r5a_r2(1847666688, 18, 30), _Th141),
    _Th143 = al_cons(['raw-u32', 1285488688], _Th142),
    _Th144 = al_cons(['add-i', 3, 3, 8], _Th143),
    _Th145 = al_cons(['add-i', 9, 9, 8], _Th144),
    _Th146 = al_cons(['add-i', 10, 10, 8], _Th145),
    _Th147 = al_cons(['add-i', 11, 11, 8], _Th146),
    _Th148 = al_cons(['sub-i', 12, 12, 16], _Th147),
    _Th149 = al_cons([cbnz, 12, ".Lr5a_vflp"], _Th148),
    _Th150 = al_cons(['mov-rr', 0, 6], _Th149),
    al_cons([b, ".Lr5a_col_r"], _Th150).

%% Emit inline AArch64 MSB-aligned SWAR big-endian 32-bit JPEG refill into (x24=bb_msb, x25=bc) from x22=src (x23=safe_end).
%% Uses x0, x1, x2, x6 scratch; reads send_ptr from [sp+536].
% local
xa_r5a_jdec_refill(Pfx, Acc) ->
    Lok = (Pfx ++ "_ok"),
    Lsl = (Pfx ++ "_sl"),
    Llp = (Pfx ++ "_lp"),
    Lff = (Pfx ++ "_ff"),
    Ldb = (Pfx ++ "_db"),
    Ldn = (Pfx ++ "_dn"),
    _Th1 = Acc,
    _Th2 = al_cons(['cmp-i', 25, 29], _Th1),
    _Th3 = al_cons([bcond, "hs", Lok], _Th2),
    _Th4 = al_cons(['cmp-r', 22, 23], _Th3),
    _Th5 = al_cons([bcond, "hi", Lsl], _Th4),
    _Th6 = al_cons(['ldr-w', 0, 22, 0], _Th5),
    _Th7 = al_cons(['raw-u32', 1522534400], _Th6),
    _Th8 = al_cons([movz, 6, 65535, 0], _Th7),
    _Th9 = al_cons([movk, 6, 65535, 1], _Th8),
    _Th10 = al_cons(['eor-r', 6, 0, 6], _Th9),
    _Th11 = al_cons([movz, 1, 257, 0], _Th10),
    _Th12 = al_cons([movk, 1, 257, 1], _Th11),
    _Th13 = al_cons(['sub-r', 6, 6, 1], _Th12),
    _Th14 = al_cons(['and-r', 6, 6, 0], _Th13),
    _Th15 = al_cons([movz, 1, 32896, 0], _Th14),
    _Th16 = al_cons([movk, 1, 32896, 1], _Th15),
    _Th17 = al_cons(['and-r', 6, 6, 1], _Th16),
    _Th18 = al_cons([cbnz, 6, Lsl], _Th17),
    _Th19 = al_cons([movz, 1, 32, 0], _Th18),
    _Th20 = al_cons(['sub-r', 1, 1, 25], _Th19),
    _Th21 = al_cons([lslv, 0, 0, 1], _Th20),
    _Th22 = al_cons(['orr-r', 24, 24, 0], _Th21),
    _Th23 = al_cons(['add-i', 25, 25, 32], _Th22),
    _Th24 = al_cons(['add-i', 22, 22, 4], _Th23),
    _Th25 = al_cons([b, Lok], _Th24),
    _Th26 = al_cons([lbl, Lsl], _Th25),
    _Th27 = al_cons(['ldr-x', 2, 31, 536], _Th26),
    _Th28 = al_cons([lbl, Llp], _Th27),
    _Th29 = al_cons(['cmp-i', 25, 52], _Th28),
    _Th30 = al_cons([bcond, "hi", Ldn], _Th29),
    _Th31 = al_cons(['cmp-r', 22, 2], _Th30),
    _Th32 = al_cons([bcond, "hs", Ldn], _Th31),
    _Th33 = al_cons(['ldr-b', 0, 22, 0], _Th32),
    _Th34 = al_cons(['add-i', 22, 22, 1], _Th33),
    _Th35 = al_cons(['cmp-i', 0, 255], _Th34),
    _Th36 = al_cons([bcond, "ne", Lff], _Th35),
    _Th37 = al_cons(['cmp-r', 22, 2], _Th36),
    _Th38 = al_cons([bcond, "hs", Ldb], _Th37),
    _Th39 = al_cons(['ldr-b', 6, 22, 0], _Th38),
    _Th40 = al_cons([cbnz, 6, Ldb], _Th39),
    _Th41 = al_cons(['add-i', 22, 22, 1], _Th40),
    _Th42 = al_cons([lbl, Lff], _Th41),
    _Th43 = al_cons([movz, 1, 56, 0], _Th42),
    _Th44 = al_cons(['sub-r', 1, 1, 25], _Th43),
    _Th45 = al_cons([lslv, 0, 0, 1], _Th44),
    _Th46 = al_cons(['orr-r', 24, 24, 0], _Th45),
    _Th47 = al_cons(['add-i', 25, 25, 8], _Th46),
    _Th48 = al_cons([b, Llp], _Th47),
    _Th49 = al_cons([lbl, Ldb], _Th48),
    _Th50 = al_cons(['sub-i', 22, 22, 1], _Th49),
    _Th51 = al_cons([lbl, Ldn], _Th50),
    al_cons([lbl, Lok], _Th51).

%% Emit inline 1..16-bit canonical JPEG Huffman slow decode from MSB-aligned x24 (tbl-off=0 for DC, 512 for AC).
% local
xa_r5a_jdec_slow(TblOff, Pfx, Lgot, Acc) ->
    Llp = (Pfx ++ "_lp"),
    Lnx = (Pfx ++ "_nx"),
    _Th1 = xa_r5a_jdec_refill((Pfx ++ "_r"), Acc),
    _Th2 = al_cons(['ldr-x', 11, 31, 664], _Th1),
    _Th3 = al_cons(['add-i', 11, 11, TblOff], _Th2),
    _Th4 = al_cons([movz, 6, 1, 0], _Th3),
    _Th5 = al_cons([lbl, Llp], _Th4),
    _Th6 = al_cons(['cmp-i', 6, 16], _Th5),
    _Th7 = al_cons([bcond, "hi", ".Lr5a_jd_rb"], _Th6),
    _Th8 = al_cons(['cmp-r', 6, 25], _Th7),
    _Th9 = al_cons([bcond, "hi", ".Lr5a_jd_rb"], _Th8),
    _Th10 = al_cons(['sub-i', 2, 6, 1], _Th9),
    _Th11 = al_cons(['add-r-lsl', 2, 11, 2, 2], _Th10),
    _Th12 = al_cons(['ldr-w', 9, 2, 0], _Th11),
    _Th13 = al_cons([sbfm, 9, 9, 0, 31], _Th12),
    _Th14 = al_cons([movz, 1, 64, 0], _Th13),
    _Th15 = al_cons(['sub-r', 1, 1, 6], _Th14),
    _Th16 = al_cons([lsrv, 0, 24, 1], _Th15),
    _Th17 = al_cons(['cmp-r', 0, 9], _Th16),
    _Th18 = al_cons([bcond, "ge", Lnx], _Th17),
    _Th19 = al_cons([lslv, 24, 24, 6], _Th18),
    _Th20 = al_cons(['sub-r', 25, 25, 6], _Th19),
    _Th21 = al_cons(['ldr-w', 9, 2, 64], _Th20),
    _Th22 = al_cons([sbfm, 9, 9, 0, 31], _Th21),
    _Th23 = al_cons(['add-r', 0, 0, 9], _Th22),
    _Th24 = al_cons(['cmp-i', 0, 0], _Th23),
    _Th25 = al_cons([bcond, "lt", ".Lr5a_jd_rb"], _Th24),
    _Th26 = al_cons(['cmp-i', 0, 255], _Th25),
    _Th27 = al_cons([bcond, "hi", ".Lr5a_jd_rb"], _Th26),
    _Th28 = al_cons(['add-r', 0, 11, 0], _Th27),
    _Th29 = al_cons(['ldr-b', 0, 0, 128], _Th28),
    _Th30 = al_cons([b, Lgot], _Th29),
    _Th31 = al_cons([lbl, Lnx], _Th30),
    _Th32 = al_cons(['add-i', 6, 6, 1], _Th31),
    al_cons([b, Llp], _Th32).

%% Emit AArch64 Baseline JPEG DC + AC Huffman decode into s32[64] at [sp+256..511] (sets x17=has_ac, [sp+672]=dc0).
% local
xa_r5a_jdec_huff(Acc) ->
    Z0 = begin
        _Th1 = Acc,
        _Th2 = al_cons(['v-movi0', 0], _Th1),
        _Th3 = al_cons(['add-i', 6, 31, 256], _Th2),
        _Th4 = al_cons([movz, 7, 16, 0], _Th3),
        _Th5 = al_cons([lbl, ".Lr5a_jd_zlp"], _Th4),
        _Th6 = al_cons(xa_r5a_r2(1015088128, 0, 6), _Th5),
        _Th7 = al_cons(['sub-i', 7, 7, 1], _Th6),
        _Th8 = al_cons([cbnz, 7, ".Lr5a_jd_zlp"], _Th7),
        al_cons([movz, 17, 0, 0], _Th8)
    end,
    A1 = xa_r5a_jdec_refill(".Lr5a_jdr", Z0),
    A2 = begin
        _Th1_1 = A1,
        _Th2_1 = al_cons(['cmp-i', 25, 10], _Th1_1),
        _Th3_1 = al_cons([bcond, "lo", ".Lr5a_jdc_sl"], _Th2_1),
        _Th4_1 = al_cons([ubfm, 0, 24, 54, 63], _Th3_1),
        _Th5_1 = al_cons(['ldr-x', 11, 31, 656], _Th4_1),
        _Th6_1 = al_cons(['ldr-rw', 0, 11, 0, 1], _Th5_1),
        _Th7_1 = al_cons([cbz, 0, ".Lr5a_jdc_sl"], _Th6_1),
        _Th8_1 = al_cons([ubfm, 1, 0, 0, 4], _Th7_1),
        _Th9 = al_cons(['cmp-r', 1, 25], _Th8_1),
        _Th10 = al_cons([bcond, "hi", ".Lr5a_jd_rb"], _Th9),
        _Th11 = al_cons([lslv, 24, 24, 1], _Th10),
        _Th12 = al_cons(['sub-r', 25, 25, 1], _Th11),
        _Th13 = al_cons([ubfm, 6, 0, 5, 5], _Th12),
        _Th14 = al_cons([cbz, 6, ".Lr5a_jdc_unf"], _Th13),
        _Th15 = al_cons([ubfm, 0, 0, 10, 31], _Th14),
        _Th16 = al_cons(['sub-i', 0, 0, 2048], _Th15),
        _Th17 = al_cons([b, ".Lr5a_jdc_hv"], _Th16),
        al_cons([lbl, ".Lr5a_jdc_sl"], _Th17)
    end,
    A2s = xa_r5a_jdec_slow(0, ".Lr5a_jdcs", ".Lr5a_jdc_sym", A2),
    A2u = begin
        _Th1_2 = A2s,
        _Th2_2 = al_cons([lbl, ".Lr5a_jdc_unf"], _Th1_2),
        _Th3_2 = al_cons([ubfm, 0, 0, 6, 31], _Th2_2),
        _Th4_2 = al_cons([lbl, ".Lr5a_jdc_sym"], _Th3_2),
        _Th5_2 = al_cons(['cmp-i', 0, 11], _Th4_2),
        _Th6_2 = al_cons([bcond, "hi", ".Lr5a_jd_rb"], _Th5_2),
        _Th7_2 = al_cons([cbz, 0, ".Lr5a_jdc_hv"], _Th6_2),
        al_cons(['mov-rr', 9, 0], _Th7_2)
    end,
    A3 = xa_r5a_jdec_refill(".Lr5a_jd2", A2u),
    A4 = begin
        _Th1_3 = A3,
        _Th2_3 = al_cons(['cmp-r', 9, 25], _Th1_3),
        _Th3_3 = al_cons([bcond, "hi", ".Lr5a_jd_rb"], _Th2_3),
        _Th4_3 = al_cons([movz, 1, 64, 0], _Th3_3),
        _Th5_3 = al_cons(['sub-r', 1, 1, 9], _Th4_3),
        _Th6_3 = al_cons([lsrv, 0, 24, 1], _Th5_3),
        _Th7_3 = al_cons(['cmp-i', 24, 0], _Th6_3),
        _Th8_2 = al_cons([bcond, "lt", ".Lr5a_jdc_p"], _Th7_3),
        _Th9_1 = al_cons(xa_r5a_r3(2854223872, 2, 31, 24), _Th8_2),
        _Th10_1 = al_cons([lsrv, 2, 2, 1], _Th9_1),
        _Th11_1 = al_cons(['sub-r', 0, 31, 2], _Th10_1),
        _Th12_1 = al_cons([lbl, ".Lr5a_jdc_p"], _Th11_1),
        _Th13_1 = al_cons([lslv, 24, 24, 9], _Th12_1),
        _Th14_1 = al_cons(['sub-r', 25, 25, 9], _Th13_1),
        _Th15_1 = al_cons([lbl, ".Lr5a_jdc_hv"], _Th14_1),
        _Th16_1 = al_cons(['ldr-x', 7, 31, 624], _Th15_1),
        _Th17_1 = al_cons(['add-i', 11, 31, 592], _Th16_1),
        _Th18 = al_cons(['add-r-lsl', 11, 11, 7, 3], _Th17_1),
        _Th19 = al_cons(['ldr-x', 2, 11, 0], _Th18),
        _Th20 = al_cons(['add-r', 0, 0, 2], _Th19),
        _Th21 = al_cons(['str-x', 0, 11, 0], _Th20),
        _Th22 = al_cons(['ldr-x', 15, 31, 648], _Th21),
        _Th23 = al_cons(['ldr-h', 2, 15, 2], _Th22),
        _Th24 = al_cons([sbfm, 2, 2, 0, 15], _Th23),
        _Th25 = al_cons([mul, 0, 0, 2], _Th24),
        _Th26 = al_cons(['add-i', 11, 0, 1024], _Th25),
        _Th27 = al_cons(['cmp-i', 11, 2047], _Th26),
        _Th28 = al_cons([bcond, "hi", ".Lr5a_jd_rb"], _Th27),
        _Th29 = al_cons(['str-x', 0, 31, 672], _Th28),
        _Th30 = al_cons(['str-w', 0, 31, 256], _Th29),
        _Th31 = al_cons([movz, 16, 1, 0], _Th30),
        _Th32 = al_cons(['ldr-x', 10, 31, 656], _Th31),
        _Th33 = al_cons(['add-i12', 10, 10, 1], _Th32),
        _Th34 = al_cons([lbl, ".Lr5a_jda_lp"], _Th33),
        _Th35 = al_cons(['cmp-i', 16, 64], _Th34),
        al_cons([bcond, "hs", ".Lr5a_jda_end"], _Th35)
    end,
    A5 = xa_r5a_jdec_refill(".Lr5a_ja1", A4),
    A6 = begin
        _Th1_4 = A5,
        _Th2_4 = al_cons(['cmp-i', 25, 10], _Th1_4),
        _Th3_4 = al_cons([bcond, "lo", ".Lr5a_jda_sl"], _Th2_4),
        _Th4_4 = al_cons([ubfm, 0, 24, 54, 63], _Th3_4),
        _Th5_4 = al_cons(['ldr-rw', 0, 10, 0, 1], _Th4_4),
        _Th6_4 = al_cons([cbz, 0, ".Lr5a_jda_sl"], _Th5_4),
        _Th7_4 = al_cons([ubfm, 1, 0, 0, 4], _Th6_4),
        _Th8_3 = al_cons(['cmp-r', 1, 25], _Th7_4),
        _Th9_2 = al_cons([bcond, "hi", ".Lr5a_jd_rb"], _Th8_3),
        _Th10_2 = al_cons([lslv, 24, 24, 1], _Th9_2),
        _Th11_2 = al_cons(['sub-r', 25, 25, 1], _Th10_2),
        _Th12_2 = al_cons([ubfm, 6, 0, 5, 5], _Th11_2),
        _Th13_2 = al_cons([cbz, 6, ".Lr5a_jda_unf"], _Th12_2),
        _Th14_2 = al_cons([ubfm, 6, 0, 6, 9], _Th13_2),
        _Th15_2 = al_cons(['add-r', 16, 16, 6], _Th14_2),
        _Th16_2 = al_cons(['cmp-i', 16, 64], _Th15_2),
        _Th17_2 = al_cons([bcond, "hs", ".Lr5a_jd_rb"], _Th16_2),
        _Th18_1 = al_cons([ubfm, 0, 0, 10, 31], _Th17_2),
        _Th19_1 = al_cons(['sub-i', 0, 0, 2048], _Th18_1),
        _Th20_1 = al_cons([b, ".Lr5a_jda_st"], _Th19_1),
        al_cons([lbl, ".Lr5a_jda_sl"], _Th20_1)
    end,
    A6s = xa_r5a_jdec_slow(512, ".Lr5a_jacs", ".Lr5a_jda_sym", A6),
    A6u = begin
        _Th1_5 = A6s,
        _Th2_5 = al_cons([lbl, ".Lr5a_jda_unf"], _Th1_5),
        _Th3_5 = al_cons([ubfm, 0, 0, 6, 31], _Th2_5),
        _Th4_5 = al_cons([lbl, ".Lr5a_jda_sym"], _Th3_5),
        _Th5_5 = al_cons([cbz, 0, ".Lr5a_jda_end"], _Th4_5),
        _Th6_5 = al_cons(['cmp-i', 0, 240], _Th5_5),
        _Th7_5 = al_cons([bcond, "ne", ".Lr5a_jda_rs"], _Th6_5),
        _Th8_4 = al_cons(['add-i', 16, 16, 16], _Th7_5),
        _Th9_3 = al_cons(['cmp-i', 16, 64], _Th8_4),
        _Th10_3 = al_cons([bcond, "hi", ".Lr5a_jd_rb"], _Th9_3),
        _Th11_3 = al_cons([bcond, "eq", ".Lr5a_jda_end"], _Th10_3),
        _Th12_3 = al_cons([b, ".Lr5a_jda_lp"], _Th11_3),
        _Th13_3 = al_cons([lbl, ".Lr5a_jda_rs"], _Th12_3),
        _Th14_3 = al_cons([ubfm, 9, 0, 0, 3], _Th13_3),
        _Th15_3 = al_cons([cbz, 9, ".Lr5a_jd_rb"], _Th14_3),
        _Th16_3 = al_cons(['cmp-i', 9, 11], _Th15_3),
        _Th17_3 = al_cons([bcond, "hi", ".Lr5a_jd_rb"], _Th16_3),
        _Th18_2 = al_cons([ubfm, 6, 0, 4, 7], _Th17_3),
        _Th19_2 = al_cons(['add-r', 16, 16, 6], _Th18_2),
        _Th20_2 = al_cons(['cmp-i', 16, 64], _Th19_2),
        al_cons([bcond, "hs", ".Lr5a_jd_rb"], _Th20_2)
    end,
    A7 = xa_r5a_jdec_refill(".Lr5a_ja2", A6u),
    _Th1_6 = A7,
    _Th2_6 = al_cons(['cmp-r', 9, 25], _Th1_6),
    _Th3_6 = al_cons([bcond, "hi", ".Lr5a_jd_rb"], _Th2_6),
    _Th4_6 = al_cons([movz, 1, 64, 0], _Th3_6),
    _Th5_6 = al_cons(['sub-r', 1, 1, 9], _Th4_6),
    _Th6_6 = al_cons([lsrv, 0, 24, 1], _Th5_6),
    _Th7_6 = al_cons(['cmp-i', 24, 0], _Th6_6),
    _Th8_5 = al_cons([bcond, "lt", ".Lr5a_jda_p"], _Th7_6),
    _Th9_4 = al_cons(xa_r5a_r3(2854223872, 2, 31, 24), _Th8_5),
    _Th10_4 = al_cons([lsrv, 2, 2, 1], _Th9_4),
    _Th11_4 = al_cons(['sub-r', 0, 31, 2], _Th10_4),
    _Th12_4 = al_cons([lbl, ".Lr5a_jda_p"], _Th11_4),
    _Th13_4 = al_cons([lslv, 24, 24, 9], _Th12_4),
    _Th14_4 = al_cons(['sub-r', 25, 25, 9], _Th13_4),
    _Th15_4 = al_cons([lbl, ".Lr5a_jda_st"], _Th14_4),
    _Th16_4 = al_cons(['ldr-rw', 2, 15, 16, 1], _Th15_4),
    _Th17_4 = al_cons([ubfm, 6, 2, 0, 15], _Th16_4),
    _Th18_3 = al_cons([sbfm, 2, 2, 16, 31], _Th17_4),
    _Th19_3 = al_cons([mul, 0, 0, 2], _Th18_3),
    _Th20_3 = al_cons(['add-i', 11, 0, 1024], _Th19_3),
    _Th21_1 = al_cons(['cmp-i', 11, 2047], _Th20_3),
    _Th22_1 = al_cons([bcond, "hi", ".Lr5a_jd_rb"], _Th21_1),
    _Th23_1 = al_cons(['add-i', 11, 31, 256], _Th22_1),
    _Th24_1 = al_cons(['add-r-lsl', 11, 11, 6, 1], _Th23_1),
    _Th25_1 = al_cons(['str-w', 0, 11, 0], _Th24_1),
    _Th26_1 = al_cons([movz, 17, 1, 0], _Th25_1),
    _Th27_1 = al_cons(['add-i', 16, 16, 1], _Th26_1),
    _Th28_1 = al_cons([b, ".Lr5a_jda_lp"], _Th27_1),
    al_cons([lbl, ".Lr5a_jda_end"], _Th28_1).

%% Emit AArch64 NEON `flt 15 bpp=2` (Baseline 4:2:0 JPEG MCU-row decoder: fused Huffman + DC-only + NEON 8x8 IDCT!).
%% Entry: x1=dp, x2=rp, x3=pp(tab 19456B), x4=st_off, x15=fbm>>12 (bits 4..27=pw, bits 28..51=nmcu).
% local
xa_r5a_jdec_row_onto(Acc) ->
    A0 = begin
        _Th1 = Acc,
        _Th2 = al_cons([lbl, ".Lr5a_jdec_row"], _Th1),
        _Th3 = al_cons(['sub-i', 31, 31, 768], _Th2),
        _Th4 = al_cons(['str-x', 19, 31, 680], _Th3),
        _Th5 = al_cons(['str-x', 20, 31, 688], _Th4),
        _Th6 = al_cons(['str-x', 21, 31, 696], _Th5),
        _Th7 = al_cons(['str-x', 22, 31, 704], _Th6),
        _Th8 = al_cons(['str-x', 23, 31, 712], _Th7),
        _Th9 = al_cons(['str-x', 24, 31, 720], _Th8),
        _Th10 = al_cons(['str-x', 25, 31, 728], _Th9),
        _Th11 = al_cons(['str-x', 26, 31, 736], _Th10),
        _Th12 = al_cons(['mov-rr', 19, 1], _Th11),
        _Th13 = al_cons(['mov-rr', 20, 2], _Th12),
        _Th14 = al_cons(['mov-rr', 21, 3], _Th13),
        _Th15 = al_cons([ubfm, 0, 15, 4, 27], _Th14),
        _Th16 = al_cons(['str-x', 0, 31, 512], _Th15),
        _Th17 = al_cons([ubfm, 0, 15, 28, 51], _Th16),
        _Th18 = al_cons(['str-x', 0, 31, 520], _Th17),
        _Th19 = al_cons(['add-r', 8, 19, 4], _Th18),
        _Th20 = al_cons(['str-x', 8, 31, 528], _Th19),
        _Th21 = al_cons(['ldr-x', 22, 8, 0], _Th20),
        _Th22 = al_cons(['add-r', 22, 20, 22], _Th21),
        _Th23 = al_cons(['ldr-x', 24, 8, 8], _Th22),
        _Th24 = al_cons(['ldr-x', 25, 8, 16], _Th23),
        _Th25 = al_cons([cbnz, 25, ".Lr5a_jdi_sh"], _Th24),
        _Th26 = al_cons([movz, 24, 0, 0], _Th25),
        _Th27 = al_cons([b, ".Lr5a_jdi_dn"], _Th26),
        _Th28 = al_cons([lbl, ".Lr5a_jdi_sh"], _Th27),
        _Th29 = al_cons([movz, 1, 64, 0], _Th28),
        _Th30 = al_cons(['sub-r', 1, 1, 25], _Th29),
        _Th31 = al_cons([lslv, 24, 24, 1], _Th30),
        _Th32 = al_cons([lbl, ".Lr5a_jdi_dn"], _Th31),
        _Th33 = al_cons(['ldr-x', 0, 8, 24], _Th32),
        _Th34 = al_cons(['str-x', 0, 31, 592], _Th33),
        _Th35 = al_cons(['ldr-x', 0, 8, 32], _Th34),
        _Th36 = al_cons(['str-x', 0, 31, 600], _Th35),
        _Th37 = al_cons(['ldr-x', 0, 8, 40], _Th36),
        _Th38 = al_cons(['str-x', 0, 31, 608], _Th37),
        _Th39 = al_cons(['ldr-x', 0, 8, 56], _Th38),
        _Th40 = al_cons(['add-r', 0, 20, 0], _Th39),
        _Th41 = al_cons(['str-x', 0, 31, 536], _Th40),
        _Th42 = al_cons(['sub-i', 23, 0, 4], _Th41),
        _Th43 = al_cons([movz, 26, 0, 0], _Th42),
        _Th44 = al_cons([lbl, ".Lr5a_jdm_lp"], _Th43),
        _Th45 = al_cons(['ldr-x', 1, 31, 520], _Th44),
        _Th46 = al_cons(['cmp-r', 26, 1], _Th45),
        _Th47 = al_cons([bcond, "hs", ".Lr5a_jd_ok"], _Th46),
        _Th48 = al_cons(['str-x', 22, 31, 544], _Th47),
        _Th49 = al_cons(['str-x', 24, 31, 552], _Th48),
        _Th50 = al_cons(['str-x', 25, 31, 560], _Th49),
        _Th51 = al_cons(['ldr-x', 0, 31, 592], _Th50),
        _Th52 = al_cons(['str-x', 0, 31, 568], _Th51),
        _Th53 = al_cons(['ldr-x', 0, 31, 600], _Th52),
        _Th54 = al_cons(['str-x', 0, 31, 576], _Th53),
        _Th55 = al_cons(['ldr-x', 0, 31, 608], _Th54),
        _Th56 = al_cons(['str-x', 0, 31, 584], _Th55),
        _Th57 = al_cons([movz, 0, 0, 0], _Th56),
        _Th58 = al_cons(['str-x', 0, 31, 616], _Th57),
        _Th59 = al_cons([lbl, ".Lr5a_jdb_lp"], _Th58),
        _Th60 = al_cons(['ldr-x', 1, 31, 512], _Th59),
        _Th61 = al_cons(['ldr-x', 7, 31, 616], _Th60),
        _Th62 = al_cons(['cmp-i', 7, 4], _Th61),
        _Th63 = al_cons([bcond, "hs", ".Lr5a_jdb_c"], _Th62),
        _Th64 = al_cons(['add-r-lsl', 6, 19, 26, 4], _Th63),
        _Th65 = al_cons([ubfm, 2, 7, 0, 0], _Th64),
        _Th66 = al_cons(['add-r-lsl', 6, 6, 2, 3], _Th65),
        _Th67 = al_cons(['cmp-i', 7, 2], _Th66),
        _Th68 = al_cons([bcond, "lo", ".Lr5a_jdb_y0"], _Th67),
        _Th69 = al_cons(['add-r-lsl', 6, 6, 1, 3], _Th68),
        _Th70 = al_cons([lbl, ".Lr5a_jdb_y0"], _Th69),
        _Th71 = al_cons(['str-x', 6, 31, 632], _Th70),
        _Th72 = al_cons(['str-x', 1, 31, 640], _Th71),
        _Th73 = al_cons([movz, 2, 0, 0], _Th72),
        _Th74 = al_cons(['str-x', 2, 31, 624], _Th73),
        _Th75 = al_cons(['add-i12', 2, 21, 4], _Th74),
        _Th76 = al_cons(['str-x', 2, 31, 648], _Th75),
        _Th77 = al_cons(['str-x', 21, 31, 656], _Th76),
        _Th78 = al_cons(['add-i12', 2, 21, 4], _Th77),
        _Th79 = al_cons(['add-i', 2, 2, 512], _Th78),
        _Th80 = al_cons(['str-x', 2, 31, 664], _Th79),
        _Th81 = al_cons([b, ".Lr5a_jdb_go"], _Th80),
        _Th82 = al_cons([lbl, ".Lr5a_jdb_c"], _Th81),
        _Th83 = al_cons(['add-r-lsl', 6, 19, 26, 3], _Th82),
        _Th84 = al_cons(['add-r-lsl', 6, 6, 1, 4], _Th83),
        _Th85 = al_cons(['cmp-i', 7, 4], _Th84),
        _Th86 = al_cons([bcond, "eq", ".Lr5a_jdb_cb"], _Th85),
        _Th87 = al_cons(['add-r-lsl', 6, 6, 1, 2], _Th86),
        _Th88 = al_cons([lbl, ".Lr5a_jdb_cb"], _Th87),
        _Th89 = al_cons([ubfm, 1, 1, 1, 63], _Th88),
        _Th90 = al_cons(['str-x', 6, 31, 632], _Th89),
        _Th91 = al_cons(['str-x', 1, 31, 640], _Th90),
        _Th92 = al_cons(['sub-i', 7, 7, 3], _Th91),
        _Th93 = al_cons(['str-x', 7, 31, 624], _Th92),
        _Th94 = al_cons(['add-i12', 2, 21, 4], _Th93),
        _Th95 = al_cons(['add-i', 2, 2, 256], _Th94),
        _Th96 = al_cons(['str-x', 2, 31, 648], _Th95),
        _Th97 = al_cons(['add-i12', 2, 21, 2], _Th96),
        _Th98 = al_cons(['str-x', 2, 31, 656], _Th97),
        _Th99 = al_cons(['add-i12', 2, 21, 4], _Th98),
        _Th100 = al_cons(['add-i', 2, 2, 1536], _Th99),
        _Th101 = al_cons(['str-x', 2, 31, 664], _Th100),
        al_cons([lbl, ".Lr5a_jdb_go"], _Th101)
    end,
    A1 = xa_r5a_jdec_huff(A0),
    A2 = begin
        _Th1_1 = A1,
        _Th2_1 = al_cons([cbnz, 17, ".Lr5a_jdi_fl"], _Th1_1),
        _Th3_1 = al_cons(['ldr-x', 0, 31, 672], _Th2_1),
        _Th4_1 = al_cons(['add-i', 0, 0, 4], _Th3_1),
        _Th5_1 = al_cons([sbfm, 0, 0, 3, 63], _Th4_1),
        _Th6_1 = al_cons(['add-i', 0, 0, 128], _Th5_1),
        _Th7_1 = al_cons(['cmp-i', 0, 0], _Th6_1),
        _Th8_1 = al_cons([bcond, "ge", ".Lr5a_jdc_lo"], _Th7_1),
        _Th9_1 = al_cons([movz, 0, 0, 0], _Th8_1),
        _Th10_1 = al_cons([lbl, ".Lr5a_jdc_lo"], _Th9_1),
        _Th11_1 = al_cons(['cmp-i', 0, 255], _Th10_1),
        _Th12_1 = al_cons([bcond, "le", ".Lr5a_jdc_hi"], _Th11_1),
        _Th13_1 = al_cons([movz, 0, 255, 0], _Th12_1),
        _Th14_1 = al_cons([lbl, ".Lr5a_jdc_hi"], _Th13_1),
        _Th15_1 = al_cons(xa_r5a_r2(1308691456, 0, 0), _Th14_1),
        _Th16_1 = al_cons(['ldr-x', 6, 31, 632], _Th15_1),
        _Th17_1 = al_cons(['ldr-x', 1, 31, 640], _Th16_1),
        _Th18_1 = al_cons([movz, 7, 8, 0], _Th17_1),
        _Th19_1 = al_cons([lbl, ".Lr5a_jdc_st"], _Th18_1),
        _Th20_1 = al_cons(['str-d', 0, 6, 0], _Th19_1),
        _Th21_1 = al_cons(['add-r', 6, 6, 1], _Th20_1),
        _Th22_1 = al_cons(['sub-i', 7, 7, 1], _Th21_1),
        _Th23_1 = al_cons([cbnz, 7, ".Lr5a_jdc_st"], _Th22_1),
        _Th24_1 = al_cons([b, ".Lr5a_jdb_nx"], _Th23_1),
        al_cons([lbl, ".Lr5a_jdi_fl"], _Th24_1)
    end,
    A3 = xa_r5a_idct_pass_onto(A2, ".Lr5a_jip1", 256, 0, 1024, 11),
    A4 = begin
        _Th1_2 = A3,
        _Th2_2 = al_cons([movz, 6, 0, 0], _Th1_2),
        _Th3_2 = al_cons([lbl, ".Lr5a_jitr"], _Th2_2),
        _Th4_2 = al_cons([ubfm, 7, 6, 3, 5], _Th3_2),
        _Th5_2 = al_cons([ubfm, 8, 6, 0, 2], _Th4_2),
        _Th6_2 = al_cons(['add-i', 10, 31, 0], _Th5_2),
        _Th7_2 = al_cons(['add-r-lsl', 10, 10, 6, 2], _Th6_2),
        _Th8_2 = al_cons(['ldr-w', 11, 10, 0], _Th7_2),
        _Th9_2 = al_cons(['add-r-lsl', 12, 7, 8, 3], _Th8_2),
        _Th10_2 = al_cons(['add-i', 10, 31, 256], _Th9_2),
        _Th11_2 = al_cons(['add-r-lsl', 10, 10, 12, 2], _Th10_2),
        _Th12_2 = al_cons(['str-w', 11, 10, 0], _Th11_2),
        _Th13_2 = al_cons(['add-i', 6, 6, 1], _Th12_2),
        _Th14_2 = al_cons(['cmp-i', 6, 64], _Th13_2),
        al_cons([bcond, "lo", ".Lr5a_jitr"], _Th14_2)
    end,
    A5 = xa_r5a_idct_pass_onto(A4, ".Lr5a_jip2", 256, 0, 131072, 18),
    _Th1_3 = A5,
    _Th2_3 = al_cons(['ldr-x', 0, 31, 632], _Th1_3),
    _Th3_3 = al_cons(['ldr-x', 1, 31, 640], _Th2_3),
    _Th4_3 = al_cons([movz, 6, 0, 0], _Th3_3),
    _Th5_3 = al_cons([lbl, ".Lr5a_jist"], _Th4_3),
    _Th6_3 = al_cons([movz, 7, 0, 0], _Th5_3),
    _Th7_3 = al_cons([lbl, ".Lr5a_jisc"], _Th6_3),
    _Th8_3 = al_cons(['add-r-lsl', 8, 6, 7, 3], _Th7_3),
    _Th9_3 = al_cons(['add-i', 9, 31, 0], _Th8_3),
    _Th10_3 = al_cons(['add-r-lsl', 9, 9, 8, 2], _Th9_3),
    _Th11_3 = al_cons(['ldr-w', 10, 9, 0], _Th10_3),
    _Th12_3 = al_cons([sbfm, 10, 10, 0, 31], _Th11_3),
    _Th13_3 = al_cons(['add-i', 10, 10, 128], _Th12_3),
    _Th14_3 = al_cons(['cmp-i', 10, 0], _Th13_3),
    _Th15_2 = al_cons([bcond, "ge", ".Lr5a_jihi"], _Th14_3),
    _Th16_2 = al_cons([movz, 10, 0, 0], _Th15_2),
    _Th17_2 = al_cons([lbl, ".Lr5a_jihi"], _Th16_2),
    _Th18_2 = al_cons(['cmp-i', 10, 255], _Th17_2),
    _Th19_2 = al_cons([bcond, "le", ".Lr5a_jiok"], _Th18_2),
    _Th20_2 = al_cons([movz, 10, 255, 0], _Th19_2),
    _Th21_2 = al_cons([lbl, ".Lr5a_jiok"], _Th20_2),
    _Th22_2 = al_cons(['str-rb', 10, 0, 7, 0], _Th21_2),
    _Th23_2 = al_cons(['add-i', 7, 7, 1], _Th22_2),
    _Th24_2 = al_cons(['cmp-i', 7, 8], _Th23_2),
    _Th25_1 = al_cons([bcond, "lo", ".Lr5a_jisc"], _Th24_2),
    _Th26_1 = al_cons(['add-r', 0, 0, 1], _Th25_1),
    _Th27_1 = al_cons(['add-i', 6, 6, 1], _Th26_1),
    _Th28_1 = al_cons(['cmp-i', 6, 8], _Th27_1),
    _Th29_1 = al_cons([bcond, "lo", ".Lr5a_jist"], _Th28_1),
    _Th30_1 = al_cons([lbl, ".Lr5a_jdb_nx"], _Th29_1),
    _Th31_1 = al_cons(['ldr-x', 7, 31, 616], _Th30_1),
    _Th32_1 = al_cons(['add-i', 7, 7, 1], _Th31_1),
    _Th33_1 = al_cons(['str-x', 7, 31, 616], _Th32_1),
    _Th34_1 = al_cons(['cmp-i', 7, 6], _Th33_1),
    _Th35_1 = al_cons([bcond, "lo", ".Lr5a_jdb_lp"], _Th34_1),
    _Th36_1 = al_cons(['add-i', 26, 26, 1], _Th35_1),
    _Th37_1 = al_cons([b, ".Lr5a_jdm_lp"], _Th36_1),
    _Th38_1 = al_cons([lbl, ".Lr5a_jd_rb"], _Th37_1),
    _Th39_1 = al_cons(['ldr-x', 22, 31, 544], _Th38_1),
    _Th40_1 = al_cons(['ldr-x', 24, 31, 552], _Th39_1),
    _Th41_1 = al_cons(['ldr-x', 25, 31, 560], _Th40_1),
    _Th42_1 = al_cons(['ldr-x', 0, 31, 568], _Th41_1),
    _Th43_1 = al_cons(['str-x', 0, 31, 592], _Th42_1),
    _Th44_1 = al_cons(['ldr-x', 0, 31, 576], _Th43_1),
    _Th45_1 = al_cons(['str-x', 0, 31, 600], _Th44_1),
    _Th46_1 = al_cons(['ldr-x', 0, 31, 584], _Th45_1),
    _Th47_1 = al_cons(['str-x', 0, 31, 608], _Th46_1),
    _Th48_1 = al_cons([movz, 7, 1, 0], _Th47_1),
    _Th49_1 = al_cons([b, ".Lr5a_jd_fn"], _Th48_1),
    _Th50_1 = al_cons([lbl, ".Lr5a_jd_ok"], _Th49_1),
    _Th51_1 = al_cons([movz, 7, 0, 0], _Th50_1),
    _Th52_1 = al_cons([lbl, ".Lr5a_jd_fn"], _Th51_1),
    _Th53_1 = al_cons([cbnz, 25, ".Lr5a_jdo_sh"], _Th52_1),
    _Th54_1 = al_cons([movz, 24, 0, 0], _Th53_1),
    _Th55_1 = al_cons([b, ".Lr5a_jdo_dn"], _Th54_1),
    _Th56_1 = al_cons([lbl, ".Lr5a_jdo_sh"], _Th55_1),
    _Th57_1 = al_cons([movz, 1, 64, 0], _Th56_1),
    _Th58_1 = al_cons(['sub-r', 1, 1, 25], _Th57_1),
    _Th59_1 = al_cons([lsrv, 24, 24, 1], _Th58_1),
    _Th60_1 = al_cons([lbl, ".Lr5a_jdo_dn"], _Th59_1),
    _Th61_1 = al_cons(['ldr-x', 8, 31, 528], _Th60_1),
    _Th62_1 = al_cons(['sub-r', 22, 22, 20], _Th61_1),
    _Th63_1 = al_cons(['str-x', 22, 8, 0], _Th62_1),
    _Th64_1 = al_cons(['str-x', 24, 8, 8], _Th63_1),
    _Th65_1 = al_cons(['str-x', 25, 8, 16], _Th64_1),
    _Th66_1 = al_cons(['ldr-x', 0, 31, 592], _Th65_1),
    _Th67_1 = al_cons(['str-x', 0, 8, 24], _Th66_1),
    _Th68_1 = al_cons(['ldr-x', 0, 31, 600], _Th67_1),
    _Th69_1 = al_cons(['str-x', 0, 8, 32], _Th68_1),
    _Th70_1 = al_cons(['ldr-x', 0, 31, 608], _Th69_1),
    _Th71_1 = al_cons(['str-x', 0, 8, 40], _Th70_1),
    _Th72_1 = al_cons(['str-x', 26, 8, 48], _Th71_1),
    _Th73_1 = al_cons(['str-x', 7, 8, 56], _Th72_1),
    _Th74_1 = al_cons(['ldr-x', 19, 31, 680], _Th73_1),
    _Th75_1 = al_cons(['ldr-x', 20, 31, 688], _Th74_1),
    _Th76_1 = al_cons(['ldr-x', 21, 31, 696], _Th75_1),
    _Th77_1 = al_cons(['ldr-x', 22, 31, 704], _Th76_1),
    _Th78_1 = al_cons(['ldr-x', 23, 31, 712], _Th77_1),
    _Th79_1 = al_cons(['ldr-x', 24, 31, 720], _Th78_1),
    _Th80_1 = al_cons(['ldr-x', 25, 31, 728], _Th79_1),
    _Th81_1 = al_cons(['ldr-x', 26, 31, 736], _Th80_1),
    _Th82_1 = al_cons(['add-i', 31, 31, 768], _Th81_1),
    _Th83_1 = al_cons([movz, 0, 1, 0], _Th82_1),
    al_cons([b, ".Lr5a_jd_r"], _Th83_1).

%% Emit AArch64 64-bit JPEG Huffman bit-packer `put64` (x0=bits, x1=nbits 1..27 -> x24=bb, x25=bc, x22=out_ptr).
%% Uses SWAR 8-byte zero-0xFF fast path (`rev x0, x24` + 1x `str-x`), falling back to byte-stuffing on any 0xFF!
% local
xa_r5a_jenc_put64(Pfx, Acc) ->
    Lfl = (Pfx ++ "_fl"),
    Lnf = (Pfx ++ "_nf"),
    Lsl = (Pfx ++ "_sl"),
    Llp = (Pfx ++ "_lp"),
    Lff = (Pfx ++ "_ff"),
    _Th1 = Acc,
    _Th2 = al_cons(['add-r', 2, 25, 1], _Th1),
    _Th3 = al_cons(['cmp-i', 2, 64], _Th2),
    _Th4 = al_cons([bcond, "hs", Lfl], _Th3),
    _Th5 = al_cons([lslv, 24, 24, 1], _Th4),
    _Th6 = al_cons(['orr-r', 24, 24, 0], _Th5),
    _Th7 = al_cons(['mov-rr', 25, 2], _Th6),
    _Th8 = al_cons([b, Lnf], _Th7),
    _Th9 = al_cons([lbl, Lfl], _Th8),
    _Th10 = al_cons(['sub-i', 2, 2, 64], _Th9),
    _Th11 = al_cons([movz, 6, 64, 0], _Th10),
    _Th12 = al_cons(['sub-r', 6, 6, 25], _Th11),
    _Th13 = al_cons([lslv, 24, 24, 6], _Th12),
    _Th14 = al_cons([lsrv, 6, 0, 2], _Th13),
    _Th15 = al_cons(['orr-r', 24, 24, 6], _Th14),
    _Th16 = al_cons(['raw-u32', 3670019840], _Th15),
    _Th17 = al_cons([movz, 6, 65535, 0], _Th16),
    _Th18 = al_cons([movk, 6, 65535, 1], _Th17),
    _Th19 = al_cons([movk, 6, 65535, 2], _Th18),
    _Th20 = al_cons([movk, 6, 65535, 3], _Th19),
    _Th21 = al_cons(['eor-r', 6, 0, 6], _Th20),
    _Th22 = al_cons([movz, 7, 257, 0], _Th21),
    _Th23 = al_cons([movk, 7, 257, 1], _Th22),
    _Th24 = al_cons([movk, 7, 257, 2], _Th23),
    _Th25 = al_cons([movk, 7, 257, 3], _Th24),
    _Th26 = al_cons(['sub-r', 6, 6, 7], _Th25),
    _Th27 = al_cons(['and-r', 6, 6, 0], _Th26),
    _Th28 = al_cons([movz, 7, 32896, 0], _Th27),
    _Th29 = al_cons([movk, 7, 32896, 1], _Th28),
    _Th30 = al_cons([movk, 7, 32896, 2], _Th29),
    _Th31 = al_cons([movk, 7, 32896, 3], _Th30),
    _Th32 = al_cons(['and-r', 6, 6, 7], _Th31),
    _Th33 = al_cons([cbnz, 6, Lsl], _Th32),
    _Th34 = al_cons(['str-x', 0, 22, 0], _Th33),
    _Th35 = al_cons(['add-i', 22, 22, 8], _Th34),
    _Th36 = al_cons([b, Lff], _Th35),
    _Th37 = al_cons([lbl, Lsl], _Th36),
    _Th38 = al_cons([movz, 6, 8, 0], _Th37),
    _Th39 = al_cons([lbl, Llp], _Th38),
    _Th40 = al_cons([ubfm, 7, 0, 0, 7], _Th39),
    _Th41 = al_cons(['str-b', 7, 22, 0], _Th40),
    _Th42 = al_cons(['add-i', 22, 22, 1], _Th41),
    _Th43 = al_cons(['cmp-i', 7, 255], _Th42),
    _Th44 = al_cons([bcond, "ne", (Pfx ++ "_n0")], _Th43),
    _Th45 = al_cons(['str-b', 31, 22, 0], _Th44),
    _Th46 = al_cons(['add-i', 22, 22, 1], _Th45),
    _Th47 = al_cons([lbl, (Pfx ++ "_n0")], _Th46),
    _Th48 = al_cons([ubfm, 0, 0, 8, 63], _Th47),
    _Th49 = al_cons(['sub-i', 6, 6, 1], _Th48),
    _Th50 = al_cons([cbnz, 6, Llp], _Th49),
    _Th51 = al_cons([lbl, Lff], _Th50),
    _Th52 = al_cons(['mov-rr', 25, 2], _Th51),
    _Th53 = al_cons([cbz, 2, (Pfx ++ "_zr")], _Th52),
    _Th54 = al_cons([movz, 6, 64, 0], _Th53),
    _Th55 = al_cons(['sub-r', 6, 6, 2], _Th54),
    _Th56 = al_cons([lslv, 24, 15, 6], _Th55),
    _Th57 = al_cons([lsrv, 24, 24, 6], _Th56),
    _Th58 = al_cons([b, Lnf], _Th57),
    _Th59 = al_cons([lbl, (Pfx ++ "_zr")], _Th58),
    _Th60 = al_cons([movz, 24, 0, 0], _Th59),
    al_cons([lbl, Lnf], _Th60).

%% Emit AArch64 NEON 16x16 RGB24 -> Y420 into [sp+640..1023] (Y 256B + Cb 64B + Cr 64B) using ld3.16b!
%% Reads from [x20 + x26*48], row stride [sp+1032]. Exact BT.601 + alternating +1/+2 2x2 chroma bias!
% local
xa_r5a_jenc_rgb16(Acc) ->
    Ycc4 = fun(A, IsHi) -> Uop = case al_truthy(IsHi) of
            true -> 1863361536;
            false -> 789619712
        end,
        Nop = case al_truthy(IsHi) of
            true -> 1314998272;
            false -> 241256448
        end,
        _Th1 = A,
        _Th2 = al_cons(xa_r5a_r2(Uop, 16, 3), _Th1),
        _Th3 = al_cons(xa_r5a_r2(Uop, 17, 4), _Th2),
        _Th4 = al_cons(xa_r5a_r2(Uop, 18, 5), _Th3),
        _Th5 = al_cons(['v-mov', 19, 24], _Th4),
        _Th6 = al_cons(xa_r5a_r3(1319146496, 19, 16, 20), _Th5),
        _Th7 = al_cons(xa_r5a_r3(1319146496, 19, 17, 21), _Th6),
        _Th8 = al_cons(xa_r5a_r3(1319146496, 19, 18, 22), _Th7),
        _Th9 = al_cons(xa_r5a_r2(1328546816, 19, 19), _Th8),
        _Th10 = al_cons(xa_r5a_r2(Nop, 28, 19), _Th9),
        _Th11 = al_cons(['v-mov', 19, 25], _Th10),
        _Th12 = al_cons(xa_r5a_r3(1319146496, 19, 16, 26), _Th11),
        _Th13 = al_cons(xa_r5a_r3(1319146496, 19, 17, 27), _Th12),
        _Th14 = al_cons(xa_r5a_r3(1319146496, 19, 18, 24), _Th13),
        _Th15 = al_cons(xa_r5a_r2(1328546816, 19, 19), _Th14),
        _Th16 = al_cons(xa_r5a_r2(Nop, 29, 19), _Th15),
        _Th17 = al_cons(['v-mov', 19, 25], _Th16),
        _Th18 = al_cons(xa_r5a_r3(1319146496, 19, 16, 24), _Th17),
        _Th19 = al_cons(xa_r5a_r3(1319146496, 19, 17, 23), _Th18),
        _Th20 = al_cons(xa_r5a_r3(1319146496, 19, 18, 31), _Th19),
        _Th21 = al_cons(xa_r5a_r2(1328546816, 19, 19), _Th20),
        al_cons(xa_r5a_r2(Nop, 30, 19), _Th21) end,
    Row8 = fun(IsHi_1, CrOff, A_1) -> Uop_1 = case al_truthy(IsHi_1) of
            true -> 1862837248;
            false -> 789095424
        end,
        Qop = case al_truthy(IsHi_1) of
            true -> 1847666688;
            false -> 773924864
        end,
        _Th1_2 = Ycc4(Ycc4(begin
    _Th1_1 = A_1,
    _Th2_1 = al_cons(xa_r5a_r2(Uop_1, 3, 0), _Th1_1),
    _Th3_1 = al_cons(xa_r5a_r2(Uop_1, 4, 1), _Th2_1),
    al_cons(xa_r5a_r2(Uop_1, 5, 2), _Th3_1)
end, nil), true),
        _Th2_2 = al_cons(xa_r5a_r2(Qop, 6, 28), _Th1_2),
        _Th3_2 = al_cons(xa_r5a_r2(Qop, 7, 29), _Th2_2),
        _Th4_1 = al_cons(xa_r5a_r2(773924864, 3, 30), _Th3_2),
        al_cons([
    'str-d',
    3,
    31,
    case al_truthy(IsHi_1) of
        true -> (CrOff + 8);
        false -> CrOff
    end
], _Th4_1) end,
    _Th1_3 = Acc,
    _Th2_3 = xa_r5a_dup_s4_full(20, 19595, _Th1_3),
    _Th3_3 = xa_r5a_dup_s4_full(21, 38470, _Th2_3),
    _Th4_2 = xa_r5a_dup_s4_full(22, 7471, _Th3_3),
    _Th5_1 = xa_r5a_dup_s4_full(23, -27439, _Th4_2),
    _Th6_1 = xa_r5a_dup_s4_full(24, 32768, _Th5_1),
    _Th7_1 = xa_r5a_dup_s4_full(25, 8421375, _Th6_1),
    _Th8_1 = xa_r5a_dup_s4_full(26, -11059, _Th7_1),
    _Th9_1 = xa_r5a_dup_s4_full(27, -21709, _Th8_1),
    _Th10_1 = xa_r5a_dup_s4_full(31, -5329, _Th9_1),
    _Th11_1 = al_cons(['add-r-lsl', 6, 26, 26, 1], _Th10_1),
    _Th12_1 = al_cons(['add-r-lsl', 6, 20, 6, 4], _Th11_1),
    _Th13_1 = al_cons(['ldr-x', 8, 31, 1032], _Th12_1),
    _Th14_1 = al_cons(['add-i', 9, 31, 640], _Th13_1),
    _Th15_1 = al_cons(['add-i', 10, 31, 896], _Th14_1),
    _Th16_1 = al_cons(['add-i', 11, 31, 960], _Th15_1),
    _Th17_1 = al_cons([movz, 12, 8, 0], _Th16_1),
    _Th18_1 = al_cons([lbl, ".Lr5a_r16lp"], _Th17_1),
    _Th19_1 = al_cons(['raw-u32', 1279279296], _Th18_1),
    _Th20_1 = Row8(nil, 16, _Th19_1),
    _Th21_1 = Row8(true, 16, _Th20_1),
    _Th22 = al_cons(['str-q', 6, 9, 0], _Th21_1),
    _Th23 = al_cons(['str-q', 7, 31, 0], _Th22),
    _Th24 = al_cons(['add-r', 6, 6, 8], _Th23),
    _Th25 = al_cons(['raw-u32', 1279279296], _Th24),
    _Th26 = Row8(nil, 48, _Th25),
    _Th27 = Row8(true, 48, _Th26),
    _Th28 = al_cons(['str-q', 6, 9, 16], _Th27),
    _Th29 = al_cons(['str-q', 7, 31, 32], _Th28),
    _Th30 = al_cons(['add-r', 6, 6, 8], _Th29),
    _Th31 = al_cons(['add-i', 9, 9, 32], _Th30),
    _Th32 = al_cons([movz, 13, 0, 0], _Th31),
    _Th33 = al_cons([lbl, ".Lr5a_r16c"], _Th32),
    _Th34 = al_cons(['add-i', 14, 31, 0], _Th33),
    _Th35 = al_cons(['add-r-lsl', 14, 14, 13, 1], _Th34),
    _Th36 = al_cons(['ldr-b', 0, 14, 0], _Th35),
    _Th37 = al_cons(['ldr-b', 1, 14, 1], _Th36),
    _Th38 = al_cons(['add-r', 0, 0, 1], _Th37),
    _Th39 = al_cons(['ldr-b', 1, 14, 32], _Th38),
    _Th40 = al_cons(['add-r', 0, 0, 1], _Th39),
    _Th41 = al_cons(['ldr-b', 1, 14, 33], _Th40),
    _Th42 = al_cons(['add-r', 0, 0, 1], _Th41),
    _Th43 = al_cons([ubfm, 1, 13, 0, 0], _Th42),
    _Th44 = al_cons(['add-i', 1, 1, 1], _Th43),
    _Th45 = al_cons(['add-r', 0, 0, 1], _Th44),
    _Th46 = al_cons([ubfm, 0, 0, 2, 63], _Th45),
    _Th47 = al_cons(['str-rb', 0, 10, 13, 0], _Th46),
    _Th48 = al_cons(['ldr-b', 0, 14, 16], _Th47),
    _Th49 = al_cons(['ldr-b', 1, 14, 17], _Th48),
    _Th50 = al_cons(['add-r', 0, 0, 1], _Th49),
    _Th51 = al_cons(['ldr-b', 1, 14, 48], _Th50),
    _Th52 = al_cons(['add-r', 0, 0, 1], _Th51),
    _Th53 = al_cons(['ldr-b', 1, 14, 49], _Th52),
    _Th54 = al_cons(['add-r', 0, 0, 1], _Th53),
    _Th55 = al_cons([ubfm, 1, 13, 0, 0], _Th54),
    _Th56 = al_cons(['add-i', 1, 1, 1], _Th55),
    _Th57 = al_cons(['add-r', 0, 0, 1], _Th56),
    _Th58 = al_cons([ubfm, 0, 0, 2, 63], _Th57),
    _Th59 = al_cons(['str-rb', 0, 11, 13, 0], _Th58),
    _Th60 = al_cons(['add-i', 13, 13, 1], _Th59),
    _Th61 = al_cons(['cmp-i', 13, 8], _Th60),
    _Th62 = al_cons([bcond, "lo", ".Lr5a_r16c"], _Th61),
    _Th63 = al_cons(['add-i', 10, 10, 8], _Th62),
    _Th64 = al_cons(['add-i', 11, 11, 8], _Th63),
    _Th65 = al_cons(['sub-i', 12, 12, 1], _Th64),
    al_cons([cbnz, 12, ".Lr5a_r16lp"], _Th65).

%% Emit direct DC+AC Huffman encoding from zigzag s16[64] at [sp+512..639] + 64-bit nz_mask in x27.
% local
xa_r5a_jenc_huff(Acc) ->
    A0 = begin
        _Th1 = Acc,
        _Th2 = al_cons([movz, 0, 0, 0], _Th1),
        _Th3 = al_cons([ubfm, 11, 27, 0, 0], _Th2),
        _Th4 = al_cons([cbz, 11, ".Lr5a_je_dcz"], _Th3),
        _Th5 = al_cons(['ldr-h', 0, 31, 512], _Th4),
        _Th6 = al_cons([sbfm, 0, 0, 0, 15], _Th5),
        _Th7 = al_cons([lbl, ".Lr5a_je_dcz"], _Th6),
        _Th8 = al_cons(['ldr-x', 7, 31, 1064], _Th7),
        _Th9 = al_cons(['add-i', 11, 31, 1072], _Th8),
        _Th10 = al_cons(['add-r-lsl', 11, 11, 7, 3], _Th9),
        _Th11 = al_cons(['ldr-x', 2, 11, 0], _Th10),
        _Th12 = al_cons(['str-x', 0, 11, 0], _Th11),
        _Th13 = al_cons(['sub-r', 0, 0, 2], _Th12),
        _Th14 = al_cons(['add-i', 6, 0, 1023], _Th13),
        _Th15 = al_cons(['cmp-i', 6, 2046], _Th14),
        _Th16 = al_cons([bcond, "hi", ".Lr5a_je_dbig"], _Th15),
        _Th17 = al_cons(['add-i12', 11, 21, 1], _Th16),
        _Th18 = al_cons(['add-i', 11, 11, 2052], _Th17),
        _Th19 = al_cons(['ldr-rw', 2, 11, 6, 1], _Th18),
        _Th20 = al_cons([ubfm, 1, 2, 16, 31], _Th19),
        _Th21 = al_cons([ubfm, 2, 2, 0, 15], _Th20),
        _Th22 = al_cons([b, ".Lr5a_je_dem"], _Th21),
        _Th23 = al_cons([lbl, ".Lr5a_je_dbig"], _Th22),
        _Th24 = al_cons(['add-i', 6, 0, 2047], _Th23),
        _Th25 = al_cons(['cmp-i', 6, 4094], _Th24),
        _Th26 = al_cons([bcond, "hi", ".Lr5a_je_err"], _Th25),
        _Th27 = al_cons([movz, 1, 11, 0], _Th26),
        _Th28 = al_cons([sbfm, 6, 0, 63, 63], _Th27),
        _Th29 = al_cons(['add-r', 2, 0, 6], _Th28),
        _Th30 = al_cons([ubfm, 2, 2, 0, 10], _Th29),
        _Th31 = al_cons([lbl, ".Lr5a_je_dem"], _Th30),
        _Th32 = al_cons([movz, 11, 0, 0], _Th31),
        _Th33 = al_cons([cbz, 7, ".Lr5a_je_db0"], _Th32),
        _Th34 = al_cons([movz, 11, 16, 0], _Th33),
        _Th35 = al_cons([lbl, ".Lr5a_je_db0"], _Th34),
        _Th36 = al_cons(['add-r', 11, 11, 1], _Th35),
        _Th37 = al_cons(['add-i', 6, 21, 1792], _Th36),
        _Th38 = al_cons(['add-r-lsl', 6, 6, 11, 3], _Th37),
        _Th39 = al_cons(['ldr-w', 0, 6, 0], _Th38),
        _Th40 = al_cons(['ldr-w', 1, 6, 4], _Th39),
        _Th41 = al_cons(['orr-r', 0, 0, 2], _Th40),
        al_cons(['mov-rr', 15, 0], _Th41)
    end,
    A1 = xa_r5a_jenc_put64(".Lr5a_jedc", A0),
    A2 = begin
        _Th1_1 = A1,
        _Th2_1 = al_cons(['ldr-x', 7, 31, 1064], _Th1_1),
        _Th3_1 = al_cons(['add-i12', 10, 21, 3], _Th2_1),
        _Th4_1 = al_cons(['add-i', 10, 10, 2048], _Th3_1),
        _Th5_1 = al_cons([cbz, 7, ".Lr5a_je_ab0"], _Th4_1),
        _Th6_1 = al_cons(['add-i', 10, 10, 2048], _Th5_1),
        _Th7_1 = al_cons([lbl, ".Lr5a_je_ab0"], _Th6_1),
        _Th8_1 = al_cons(['add-i12', 12, 21, 2], _Th7_1),
        _Th9_1 = al_cons(['add-i', 12, 12, 2048], _Th8_1),
        _Th10_1 = al_cons([ubfm, 27, 27, 1, 63], _Th9_1),
        _Th11_1 = al_cons([movz, 13, 0, 0], _Th10_1),
        _Th12_1 = al_cons([cbz, 27, ".Lr5a_je_aend"], _Th11_1),
        _Th13_1 = al_cons([lbl, ".Lr5a_je_alp"], _Th12_1),
        _Th14_1 = al_cons(['raw-u32', 3670016872], _Th13_1),
        _Th15_1 = al_cons(['raw-u32', 3670020360], _Th14_1),
        _Th16_1 = al_cons(['sub-i', 11, 27, 1], _Th15_1),
        _Th17_1 = al_cons(['and-r', 27, 27, 11], _Th16_1),
        _Th18_1 = al_cons(['sub-r', 9, 8, 13], _Th17_1),
        _Th19_1 = al_cons(['add-i', 13, 8, 1], _Th18_1),
        _Th20_1 = al_cons(['add-i', 11, 31, 514], _Th19_1),
        _Th21_1 = al_cons(['add-r-lsl', 11, 11, 8, 1], _Th20_1),
        _Th22_1 = al_cons(['ldr-h', 14, 11, 0], _Th21_1),
        _Th23_1 = al_cons([sbfm, 14, 14, 0, 15], _Th22_1),
        _Th24_1 = al_cons([lbl, ".Lr5a_je_zrl"], _Th23_1),
        _Th25_1 = al_cons(['cmp-i', 9, 16], _Th24_1),
        _Th26_1 = al_cons([bcond, "lo", ".Lr5a_je_asym"], _Th25_1),
        _Th27_1 = al_cons(['sub-i', 9, 9, 16], _Th26_1),
        _Th28_1 = al_cons(['ldr-w', 0, 10, 1920], _Th27_1),
        _Th29_1 = al_cons(['ldr-w', 1, 10, 1924], _Th28_1),
        al_cons(['mov-rr', 15, 0], _Th29_1)
    end,
    A3 = xa_r5a_jenc_put64(".Lr5a_jezr", A2),
    A4 = begin
        _Th1_2 = A3,
        _Th2_2 = al_cons([b, ".Lr5a_je_zrl"], _Th1_2),
        _Th3_2 = al_cons([lbl, ".Lr5a_je_asym"], _Th2_2),
        _Th4_2 = al_cons(['add-i', 6, 14, 1023], _Th3_2),
        _Th5_2 = al_cons(['cmp-i', 6, 2046], _Th4_2),
        _Th6_2 = al_cons([bcond, "hi", ".Lr5a_je_err"], _Th5_2),
        _Th7_2 = al_cons(['add-r-lsl', 11, 12, 14, 2], _Th6_2),
        _Th8_2 = al_cons(['ldr-w', 2, 11, 0], _Th7_2),
        _Th9_2 = al_cons([ubfm, 1, 2, 16, 31], _Th8_2),
        _Th10_2 = al_cons([ubfm, 2, 2, 0, 15], _Th9_2),
        _Th11_2 = al_cons(['orr-r-lsl', 11, 1, 9, 4], _Th10_2),
        _Th12_2 = al_cons(['add-r-lsl', 11, 10, 11, 3], _Th11_2),
        _Th13_2 = al_cons(['ldr-w', 0, 11, 0], _Th12_2),
        _Th14_2 = al_cons(['ldr-w', 1, 11, 4], _Th13_2),
        _Th15_2 = al_cons(['orr-r', 0, 0, 2], _Th14_2),
        al_cons(['mov-rr', 15, 0], _Th15_2)
    end,
    A5 = xa_r5a_jenc_put64(".Lr5a_jeac", A4),
    A6 = begin
        _Th1_3 = A5,
        _Th2_3 = al_cons([cbnz, 27, ".Lr5a_je_alp"], _Th1_3),
        _Th3_3 = al_cons([lbl, ".Lr5a_je_aend"], _Th2_3),
        _Th4_3 = al_cons(['cmp-i', 13, 63], _Th3_3),
        _Th5_3 = al_cons([bcond, "ge", ".Lr5a_je_bdn"], _Th4_3),
        _Th6_3 = al_cons(['ldr-w', 0, 10, 0], _Th5_3),
        _Th7_3 = al_cons(['ldr-w', 1, 10, 4], _Th6_3),
        al_cons(['mov-rr', 15, 0], _Th7_3)
    end,
    xa_r5a_jenc_put64(".Lr5a_jeeb", A6).

%% Emit AArch64 NEON `flt 15 mode=0/1/11` fused JPEG fast encoder (RGB24->Y420 + NEON FDCT + Quant + Direct Huffman!).
%% Entry: x1=dp(out), x2=rp(raw), x3=pp(etab 18432B), x4=nmcu, x5=mode(0/1/11), x15=fbm>>12 (bits 4..27=stride).
% local
xa_r5a_jenc_row_onto(Acc) ->
    A0 = begin
        _Th1 = Acc,
        _Th2 = al_cons([lbl, ".Lr5a_jenc_row"], _Th1),
        _Th3 = al_cons(['sub-i', 31, 31, 1216], _Th2),
        _Th4 = al_cons(['str-x', 19, 31, 1120], _Th3),
        _Th5 = al_cons(['str-x', 20, 31, 1128], _Th4),
        _Th6 = al_cons(['str-x', 21, 31, 1136], _Th5),
        _Th7 = al_cons(['str-x', 22, 31, 1144], _Th6),
        _Th8 = al_cons(['str-x', 23, 31, 1152], _Th7),
        _Th9 = al_cons(['str-x', 24, 31, 1160], _Th8),
        _Th10 = al_cons(['str-x', 25, 31, 1168], _Th9),
        _Th11 = al_cons(['str-x', 26, 31, 1176], _Th10),
        _Th12 = al_cons(['str-x', 27, 31, 1184], _Th11),
        _Th13 = al_cons(['mov-rr', 19, 1], _Th12),
        _Th14 = al_cons(['mov-rr', 20, 2], _Th13),
        _Th15 = al_cons(['mov-rr', 21, 3], _Th14),
        _Th16 = al_cons(['str-x', 5, 31, 1024], _Th15),
        _Th17 = al_cons([ubfm, 0, 15, 4, 27], _Th16),
        _Th18 = al_cons(['str-x', 0, 31, 1032], _Th17),
        _Th19 = al_cons(['str-x', 4, 31, 1040], _Th18),
        _Th20 = al_cons(['ldr-w', 22, 19, 0], _Th19),
        _Th21 = al_cons(['add-r', 22, 19, 22], _Th20),
        _Th22 = al_cons(['ldr-w', 23, 19, 4], _Th21),
        _Th23 = al_cons(['add-r', 23, 19, 23], _Th22),
        _Th24 = al_cons(['sub-i', 23, 23, 3072], _Th23),
        _Th25 = al_cons(['ldur-x', 24, 19, 12], _Th24),
        _Th26 = al_cons(['ldr-w', 25, 19, 20], _Th25),
        _Th27 = al_cons(['ldr-w', 0, 19, 28], _Th26),
        _Th28 = al_cons(['sub-i', 0, 0, 2048], _Th27),
        _Th29 = al_cons(['str-x', 0, 31, 1072], _Th28),
        _Th30 = al_cons(['ldr-w', 0, 19, 32], _Th29),
        _Th31 = al_cons(['sub-i', 0, 0, 2048], _Th30),
        _Th32 = al_cons(['str-x', 0, 31, 1080], _Th31),
        _Th33 = al_cons(['ldr-w', 0, 19, 36], _Th32),
        _Th34 = al_cons(['sub-i', 0, 0, 2048], _Th33),
        _Th35 = al_cons(['str-x', 0, 31, 1088], _Th34),
        _Th36 = al_cons([movz, 26, 0, 0], _Th35),
        _Th37 = al_cons([lbl, ".Lr5a_jem_lp"], _Th36),
        _Th38 = al_cons(['ldr-x', 0, 31, 1040], _Th37),
        _Th39 = al_cons(['cmp-r', 26, 0], _Th38),
        _Th40 = al_cons([bcond, "hs", ".Lr5a_je_dn"], _Th39),
        _Th41 = al_cons(['cmp-r', 22, 23], _Th40),
        _Th42 = al_cons([bcond, "hi", ".Lr5a_je_dn"], _Th41),
        _Th43 = al_cons(['ldr-x', 0, 31, 1024], _Th42),
        _Th44 = al_cons(['cmp-i', 0, 11], _Th43),
        al_cons([bcond, "ne", ".Lr5a_je_nrgb"], _Th44)
    end,
    A1 = begin
        _Th1_1 = xa_r5a_jenc_rgb16(A0),
        _Th2_1 = al_cons([lbl, ".Lr5a_je_nrgb"], _Th1_1),
        _Th3_1 = al_cons([movz, 0, 0, 0], _Th2_1),
        _Th4_1 = al_cons(['str-x', 0, 31, 1056], _Th3_1),
        _Th5_1 = al_cons([lbl, ".Lr5a_jeb_lp"], _Th4_1),
        _Th6_1 = al_cons(['ldr-x', 5, 31, 1024], _Th5_1),
        _Th7_1 = al_cons(['ldr-x', 7, 31, 1056], _Th6_1),
        _Th8_1 = al_cons([cbnz, 5, ".Lr5a_jeb_y4"], _Th7_1),
        _Th9_1 = al_cons(['add-r-lsl', 6, 20, 26, 3], _Th8_1),
        _Th10_1 = al_cons(['ldr-x', 8, 31, 1032], _Th9_1),
        _Th11_1 = al_cons([movz, 0, 0, 0], _Th10_1),
        _Th12_1 = al_cons(['str-x', 0, 31, 1064], _Th11_1),
        _Th13_1 = al_cons([b, ".Lr5a_jeb_ld"], _Th12_1),
        _Th14_1 = al_cons([lbl, ".Lr5a_jeb_y4"], _Th13_1),
        _Th15_1 = al_cons(['cmp-i', 5, 11], _Th14_1),
        _Th16_1 = al_cons([bcond, "eq", ".Lr5a_jeb_r16"], _Th15_1),
        _Th17_1 = al_cons(['ldr-x', 8, 31, 1032], _Th16_1),
        _Th18_1 = al_cons(['cmp-i', 7, 4], _Th17_1),
        _Th19_1 = al_cons([bcond, "hs", ".Lr5a_jeb_s1c"], _Th18_1),
        _Th20_1 = al_cons(['add-r-lsl', 6, 20, 26, 4], _Th19_1),
        _Th21_1 = al_cons([ubfm, 0, 7, 0, 0], _Th20_1),
        _Th22_1 = al_cons(['add-r-lsl', 6, 6, 0, 3], _Th21_1),
        _Th23_1 = al_cons(['cmp-i', 7, 2], _Th22_1),
        _Th24_1 = al_cons([bcond, "lo", ".Lr5a_jeb_s1y"], _Th23_1),
        _Th25_1 = al_cons(['add-r-lsl', 6, 6, 8, 3], _Th24_1),
        _Th26_1 = al_cons([lbl, ".Lr5a_jeb_s1y"], _Th25_1),
        _Th27_1 = al_cons([movz, 0, 0, 0], _Th26_1),
        _Th28_1 = al_cons(['str-x', 0, 31, 1064], _Th27_1),
        _Th29_1 = al_cons([b, ".Lr5a_jeb_ld"], _Th28_1),
        _Th30_1 = al_cons([lbl, ".Lr5a_jeb_s1c"], _Th29_1),
        _Th31_1 = al_cons(['add-r-lsl', 6, 20, 26, 3], _Th30_1),
        _Th32_1 = al_cons(['add-r-lsl', 6, 6, 8, 4], _Th31_1),
        _Th33_1 = al_cons(['cmp-i', 7, 4], _Th32_1),
        _Th34_1 = al_cons([bcond, "eq", ".Lr5a_jeb_s1cb"], _Th33_1),
        _Th35_1 = al_cons(['add-r-lsl', 6, 6, 8, 2], _Th34_1),
        _Th36_1 = al_cons([lbl, ".Lr5a_jeb_s1cb"], _Th35_1),
        _Th37_1 = al_cons([ubfm, 8, 8, 1, 63], _Th36_1),
        _Th38_1 = al_cons(['sub-i', 0, 7, 3], _Th37_1),
        _Th39_1 = al_cons(['str-x', 0, 31, 1064], _Th38_1),
        _Th40_1 = al_cons([b, ".Lr5a_jeb_ld"], _Th39_1),
        _Th41_1 = al_cons([lbl, ".Lr5a_jeb_r16"], _Th40_1),
        _Th42_1 = al_cons(['cmp-i', 7, 4], _Th41_1),
        _Th43_1 = al_cons([bcond, "hs", ".Lr5a_jeb_r16c"], _Th42_1),
        _Th44_1 = al_cons(['add-i', 6, 31, 640], _Th43_1),
        _Th45 = al_cons([ubfm, 0, 7, 0, 0], _Th44_1),
        _Th46 = al_cons(['add-r-lsl', 6, 6, 0, 3], _Th45),
        _Th47 = al_cons(['cmp-i', 7, 2], _Th46),
        _Th48 = al_cons([bcond, "lo", ".Lr5a_jeb_r16y"], _Th47),
        _Th49 = al_cons(['add-i', 6, 6, 128], _Th48),
        _Th50 = al_cons([lbl, ".Lr5a_jeb_r16y"], _Th49),
        _Th51 = al_cons([movz, 8, 16, 0], _Th50),
        _Th52 = al_cons([movz, 0, 0, 0], _Th51),
        _Th53 = al_cons(['str-x', 0, 31, 1064], _Th52),
        _Th54 = al_cons([b, ".Lr5a_jeb_ld"], _Th53),
        _Th55 = al_cons([lbl, ".Lr5a_jeb_r16c"], _Th54),
        _Th56 = al_cons(['add-i', 6, 31, 896], _Th55),
        _Th57 = al_cons(['cmp-i', 7, 4], _Th56),
        _Th58 = al_cons([bcond, "eq", ".Lr5a_jeb_r16cb"], _Th57),
        _Th59 = al_cons(['add-i', 6, 6, 64], _Th58),
        _Th60 = al_cons([lbl, ".Lr5a_jeb_r16cb"], _Th59),
        _Th61 = al_cons([movz, 8, 8, 0], _Th60),
        _Th62 = al_cons(['sub-i', 0, 7, 3], _Th61),
        _Th63 = al_cons(['str-x', 0, 31, 1064], _Th62),
        _Th64 = al_cons([lbl, ".Lr5a_jeb_ld"], _Th63),
        _Th65 = al_cons([movz, 10, 0, 0], _Th64),
        _Th66 = al_cons([lbl, ".Lr5a_jeld_r"], _Th65),
        _Th67 = al_cons([movz, 11, 0, 0], _Th66),
        _Th68 = al_cons([lbl, ".Lr5a_jeld_c"], _Th67),
        _Th69 = al_cons(['ldr-rb', 0, 6, 11, 0], _Th68),
        _Th70 = al_cons(['sub-i', 0, 0, 128], _Th69),
        _Th71 = al_cons(['add-r-lsl', 9, 10, 11, 3], _Th70),
        _Th72 = al_cons(['add-i', 12, 31, 256], _Th71),
        _Th73 = al_cons(['add-r-lsl', 12, 12, 9, 2], _Th72),
        _Th74 = al_cons(['str-w', 0, 12, 0], _Th73),
        _Th75 = al_cons(['add-i', 11, 11, 1], _Th74),
        _Th76 = al_cons(['cmp-i', 11, 8], _Th75),
        _Th77 = al_cons([bcond, "lo", ".Lr5a_jeld_c"], _Th76),
        _Th78 = al_cons(['add-r', 6, 6, 8], _Th77),
        _Th79 = al_cons(['add-i', 10, 10, 1], _Th78),
        _Th80 = al_cons(['cmp-i', 10, 8], _Th79),
        al_cons([bcond, "lo", ".Lr5a_jeld_r"], _Th80)
    end,
    A2 = xa_r5a_fdct_pass_onto(A1, ".Lr5a_jfp1", 256, 0, nil),
    A3 = begin
        _Th1_2 = A2,
        _Th2_2 = al_cons([movz, 6, 0, 0], _Th1_2),
        _Th3_2 = al_cons([lbl, ".Lr5a_jftr"], _Th2_2),
        _Th4_2 = al_cons([ubfm, 7, 6, 3, 5], _Th3_2),
        _Th5_2 = al_cons([ubfm, 8, 6, 0, 2], _Th4_2),
        _Th6_2 = al_cons(['add-i', 10, 31, 0], _Th5_2),
        _Th7_2 = al_cons(['add-r-lsl', 10, 10, 6, 2], _Th6_2),
        _Th8_2 = al_cons(['ldr-w', 11, 10, 0], _Th7_2),
        _Th9_2 = al_cons(['add-r-lsl', 12, 7, 8, 3], _Th8_2),
        _Th10_2 = al_cons(['add-i', 10, 31, 256], _Th9_2),
        _Th11_2 = al_cons(['add-r-lsl', 10, 10, 12, 2], _Th10_2),
        _Th12_2 = al_cons(['str-w', 11, 10, 0], _Th11_2),
        _Th13_2 = al_cons(['add-i', 6, 6, 1], _Th12_2),
        _Th14_2 = al_cons(['cmp-i', 6, 64], _Th13_2),
        al_cons([bcond, "lo", ".Lr5a_jftr"], _Th14_2)
    end,
    A4 = xa_r5a_fdct_pass_onto(A3, ".Lr5a_jfp2", 256, 0, true),
    A5 = begin
        _Th1_3 = A4,
        _Th2_3 = al_cons(['ldr-x', 0, 31, 1064], _Th1_3),
        _Th3_3 = al_cons(['mov-rr', 10, 21], _Th2_3),
        _Th4_3 = al_cons([cbz, 0, ".Lr5a_jeq_y"], _Th3_3),
        _Th5_3 = al_cons(['add-i', 10, 10, 384], _Th4_3),
        _Th6_3 = al_cons([lbl, ".Lr5a_jeq_y"], _Th5_3),
        _Th7_3 = al_cons([movz, 27, 0, 0], _Th6_3),
        _Th8_3 = al_cons([movz, 6, 0, 0], _Th7_3),
        _Th9_3 = al_cons([lbl, ".Lr5a_jeq_lp"], _Th8_3),
        _Th10_3 = al_cons(['add-i', 11, 31, 0], _Th9_3),
        _Th11_3 = al_cons(['add-r-lsl', 11, 11, 6, 2], _Th10_3),
        _Th12_3 = al_cons(['ldr-w', 0, 11, 0], _Th11_3),
        _Th13_3 = al_cons([sbfm, 0, 0, 0, 31], _Th12_3),
        _Th14_3 = al_cons([movz, 12, 0, 0], _Th13_3),
        _Th15_2 = al_cons(['cmp-i', 0, 0], _Th14_3),
        _Th16_2 = al_cons([bcond, "ge", ".Lr5a_jeq_p"], _Th15_2),
        _Th17_2 = al_cons(['sub-r', 0, 31, 0], _Th16_2),
        _Th18_2 = al_cons([movz, 12, 1, 0], _Th17_2),
        _Th19_2 = al_cons([lbl, ".Lr5a_jeq_p"], _Th18_2),
        _Th20_2 = al_cons(['add-r-lsl', 11, 10, 6, 1], _Th19_2),
        _Th21_2 = al_cons(['ldr-h', 1, 11, 0], _Th20_2),
        _Th22_2 = al_cons(['ldr-h', 2, 11, 128], _Th21_2),
        _Th23_2 = al_cons(['ldr-h', 13, 11, 256], _Th22_2),
        _Th24_2 = al_cons(['add-r', 0, 0, 1], _Th23_2),
        _Th25_2 = al_cons([ubfm, 0, 0, 1, 63], _Th24_2),
        _Th26_2 = al_cons([mul, 0, 0, 2], _Th25_2),
        _Th27_2 = al_cons([ubfm, 0, 0, 16, 63], _Th26_2),
        _Th28_2 = al_cons([mul, 0, 0, 13], _Th27_2),
        _Th29_2 = al_cons([ubfm, 0, 0, 16, 63], _Th28_2),
        _Th30_2 = al_cons([cbz, 0, ".Lr5a_jeq_nx"], _Th29_2),
        _Th31_2 = al_cons([cbz, 12, ".Lr5a_jeq_st"], _Th30_2),
        _Th32_2 = al_cons(['sub-r', 0, 31, 0], _Th31_2),
        _Th33_2 = al_cons([lbl, ".Lr5a_jeq_st"], _Th32_2),
        _Th34_2 = al_cons(['add-i', 11, 21, 1600], _Th33_2),
        _Th35_2 = al_cons(['ldr-rb', 14, 11, 6, 0], _Th34_2),
        _Th36_2 = al_cons(['add-i', 11, 31, 512], _Th35_2),
        _Th37_2 = al_cons(['add-r-lsl', 11, 11, 14, 1], _Th36_2),
        _Th38_2 = al_cons(['str-h', 0, 11, 0], _Th37_2),
        _Th39_2 = al_cons([movz, 15, 1, 0], _Th38_2),
        _Th40_2 = al_cons([lslv, 15, 15, 14], _Th39_2),
        _Th41_2 = al_cons(['orr-r', 27, 27, 15], _Th40_2),
        _Th42_2 = al_cons([lbl, ".Lr5a_jeq_nx"], _Th41_2),
        _Th43_2 = al_cons(['add-i', 6, 6, 1], _Th42_2),
        _Th44_2 = al_cons(['cmp-i', 6, 64], _Th43_2),
        al_cons([bcond, "lo", ".Lr5a_jeq_lp"], _Th44_2)
    end,
    A6 = xa_r5a_jenc_huff(A5),
    _Th1_4 = A6,
    _Th2_4 = al_cons([lbl, ".Lr5a_je_bdn"], _Th1_4),
    _Th3_4 = al_cons(['ldr-x', 5, 31, 1024], _Th2_4),
    _Th4_4 = al_cons([cbz, 5, ".Lr5a_jem_nx"], _Th3_4),
    _Th5_4 = al_cons(['ldr-x', 7, 31, 1056], _Th4_4),
    _Th6_4 = al_cons(['add-i', 7, 7, 1], _Th5_4),
    _Th7_4 = al_cons(['str-x', 7, 31, 1056], _Th6_4),
    _Th8_4 = al_cons(['cmp-i', 7, 6], _Th7_4),
    _Th9_4 = al_cons([bcond, "lo", ".Lr5a_jeb_lp"], _Th8_4),
    _Th10_4 = al_cons([lbl, ".Lr5a_jem_nx"], _Th9_4),
    _Th11_4 = al_cons(['add-i', 26, 26, 1], _Th10_4),
    _Th12_4 = al_cons([b, ".Lr5a_jem_lp"], _Th11_4),
    _Th13_4 = al_cons([lbl, ".Lr5a_je_err"], _Th12_4),
    _Th14_4 = al_cons([movz, 0, 2, 0], _Th13_4),
    _Th15_3 = al_cons(['str-w', 0, 19, 24], _Th14_4),
    _Th16_3 = al_cons([lbl, ".Lr5a_je_dn"], _Th15_3),
    _Th17_3 = al_cons(['cmp-i', 25, 8], _Th16_3),
    _Th18_3 = al_cons([bcond, "lo", ".Lr5a_je_st"], _Th17_3),
    _Th19_3 = al_cons(['sub-i', 25, 25, 8], _Th18_3),
    _Th20_3 = al_cons([lsrv, 0, 24, 25], _Th19_3),
    _Th21_3 = al_cons([ubfm, 0, 0, 0, 7], _Th20_3),
    _Th22_3 = al_cons(['str-b', 0, 22, 0], _Th21_3),
    _Th23_3 = al_cons(['add-i', 22, 22, 1], _Th22_3),
    _Th24_3 = al_cons(['cmp-i', 0, 255], _Th23_3),
    _Th25_3 = al_cons([bcond, "ne", ".Lr5a_je_dn"], _Th24_3),
    _Th26_3 = al_cons(['str-b', 31, 22, 0], _Th25_3),
    _Th27_3 = al_cons(['add-i', 22, 22, 1], _Th26_3),
    _Th28_3 = al_cons([b, ".Lr5a_je_dn"], _Th27_3),
    _Th29_3 = al_cons([lbl, ".Lr5a_je_st"], _Th28_3),
    _Th30_3 = al_cons([movz, 0, 1, 0], _Th29_3),
    _Th31_3 = al_cons([lslv, 0, 0, 25], _Th30_3),
    _Th32_3 = al_cons(['sub-i', 0, 0, 1], _Th31_3),
    _Th33_3 = al_cons(['and-r', 24, 24, 0], _Th32_3),
    _Th34_3 = al_cons(['sub-r', 22, 22, 19], _Th33_3),
    _Th35_3 = al_cons(['str-w', 22, 19, 0], _Th34_3),
    _Th36_3 = al_cons(['stur-x', 24, 19, 12], _Th35_3),
    _Th37_3 = al_cons(['str-w', 25, 19, 20], _Th36_3),
    _Th38_3 = al_cons(['ldr-x', 0, 31, 1072], _Th37_3),
    _Th39_3 = al_cons(['add-i', 0, 0, 2048], _Th38_3),
    _Th40_3 = al_cons(['str-w', 0, 19, 28], _Th39_3),
    _Th41_3 = al_cons(['ldr-x', 0, 31, 1080], _Th40_3),
    _Th42_3 = al_cons(['add-i', 0, 0, 2048], _Th41_3),
    _Th43_3 = al_cons(['str-w', 0, 19, 32], _Th42_3),
    _Th44_3 = al_cons(['ldr-x', 0, 31, 1088], _Th43_3),
    _Th45_1 = al_cons(['add-i', 0, 0, 2048], _Th44_3),
    _Th46_1 = al_cons(['str-w', 0, 19, 36], _Th45_1),
    _Th47_1 = al_cons(['str-w', 26, 19, 56], _Th46_1),
    _Th48_1 = al_cons(['ldr-x', 19, 31, 1120], _Th47_1),
    _Th49_1 = al_cons(['ldr-x', 20, 31, 1128], _Th48_1),
    _Th50_1 = al_cons(['ldr-x', 21, 31, 1136], _Th49_1),
    _Th51_1 = al_cons(['ldr-x', 22, 31, 1144], _Th50_1),
    _Th52_1 = al_cons(['ldr-x', 23, 31, 1152], _Th51_1),
    _Th53_1 = al_cons(['ldr-x', 24, 31, 1160], _Th52_1),
    _Th54_1 = al_cons(['ldr-x', 25, 31, 1168], _Th53_1),
    _Th55_1 = al_cons(['ldr-x', 26, 31, 1176], _Th54_1),
    _Th56_1 = al_cons(['ldr-x', 27, 31, 1184], _Th55_1),
    _Th57_1 = al_cons(['add-i', 31, 31, 1216], _Th56_1),
    _Th58_1 = al_cons([movz, 0, 1, 0], _Th57_1),
    al_cons([b, ".Lr5a_je_r"], _Th58_1).

%% NEON Up (16B/iter), bpp=1 tight loops, bpp in {2,3,4} Sub/Avg/FirstAvg/Paeth, plus flt 7/8/10/12/13/15 ARM64 kernels!
% local
xa_r5a_png_unfilter_ir(Lbl) ->
    lists:reverse(begin
    _Th1 = [[lbl, Lbl]],
    _Th2 = al_cons([ubfm, 15, 0, 12, 63], _Th1),
    _Th3 = al_cons([ubfm, 5, 0, 4, 7], _Th2),
    _Th4 = al_cons([ubfm, 0, 0, 0, 3], _Th3),
    _Th5 = al_cons(['cmp-i', 0, 2], _Th4),
    _Th6 = al_cons([bcond, "eq", ".Lr5p_up"], _Th5),
    _Th7 = al_cons(['cmp-i', 5, 1], _Th6),
    _Th8 = al_cons([bcond, "eq", ".Lr5p_b1"], _Th7),
    _Th9 = al_cons(['cmp-i', 4, 4], _Th8),
    _Th10 = al_cons([bcond, "lo", ".Lr5p_zero"], _Th9),
    _Th11 = al_cons(['cmp-i', 5, 2], _Th10),
    _Th12 = al_cons([bcond, "eq", ".Lr5p_ok"], _Th11),
    _Th13 = al_cons(['cmp-i', 5, 3], _Th12),
    _Th14 = al_cons([bcond, "eq", ".Lr5p_ok"], _Th13),
    _Th15 = al_cons(['cmp-i', 5, 4], _Th14),
    _Th16 = al_cons([bcond, "ne", ".Lr5p_zero"], _Th15),
    _Th17 = al_cons([lbl, ".Lr5p_ok"], _Th16),
    _Th18 = al_cons(['cmp-i', 0, 4], _Th17),
    _Th19 = al_cons([bcond, "eq", ".Lr5p_paeth"], _Th18),
    _Th20 = al_cons(['cmp-i', 0, 1], _Th19),
    _Th21 = al_cons([bcond, "eq", ".Lr5p_sub"], _Th20),
    _Th22 = al_cons(['cmp-i', 0, 6], _Th21),
    _Th23 = al_cons([bcond, "eq", ".Lr5p_sub"], _Th22),
    _Th24 = al_cons(['cmp-i', 0, 3], _Th23),
    _Th25 = al_cons([bcond, "eq", ".Lr5p_avg"], _Th24),
    _Th26 = al_cons(['cmp-i', 0, 5], _Th25),
    _Th27 = al_cons([bcond, "eq", ".Lr5p_favg"], _Th26),
    _Th28 = al_cons([b, ".Lr5p_zero"], _Th27),
    _Th29 = al_cons([lbl, ".Lr5p_up"], _Th28),
    _Th30 = al_cons(['cmp-i', 4, 16], _Th29),
    _Th31 = al_cons([bcond, "lo", ".Lr5p_zero"], _Th30),
    _Th32 = al_cons([ubfm, 6, 4, 4, 63], _Th31),
    _Th33 = al_cons([ubfm, 6, 6, 60, 59], _Th32),
    _Th34 = al_cons(['mov-rr', 0, 6], _Th33),
    _Th35 = al_cons([lbl, ".Lr5p_uplp"], _Th34),
    _Th36 = al_cons(xa_r5a_r2(1019282432, 0, 2), _Th35),
    _Th37 = al_cons(xa_r5a_r2(1019282432, 1, 3), _Th36),
    _Th38 = al_cons(['v-add', b16, 0, 0, 1], _Th37),
    _Th39 = al_cons(xa_r5a_r2(1015088128, 0, 1), _Th38),
    _Th40 = al_cons(['sub-i', 6, 6, 16], _Th39),
    _Th41 = al_cons([cbnz, 6, ".Lr5p_uplp"], _Th40),
    _Th42 = al_cons([b, ".Lr5p_ret"], _Th41),
    _Th43 = al_cons([lbl, ".Lr5p_sub"], _Th42),
    _Th44 = al_cons(['v-movi0', 0], _Th43),
    _Th45 = al_cons([movz, 6, 0, 0], _Th44),
    _Th46 = al_cons([lbl, ".Lr5p_sublp"], _Th45),
    _Th47 = al_cons(xa_r5a_r2(3175088128, 1, 2), _Th46),
    _Th48 = al_cons(['v-add', b16, 0, 0, 1], _Th47),
    _Th49 = al_cons(['v-umov-s', 12, 0, 0], _Th48),
    _Th50 = xa_r5a_png_st_px(".Lr5p_sub4", ".Lr5p_subn", ".Lr5p_sublp", _Th49),
    _Th51 = al_cons(['mov-rr', 0, 6], _Th50),
    _Th52 = al_cons([b, ".Lr5p_ret"], _Th51),
    _Th53 = al_cons([lbl, ".Lr5p_avg"], _Th52),
    _Th54 = al_cons(['v-movi0', 0], _Th53),
    _Th55 = al_cons([movz, 6, 0, 0], _Th54),
    _Th56 = al_cons([lbl, ".Lr5p_avglp"], _Th55),
    _Th57 = al_cons(xa_r5a_r2(3175088128, 1, 2), _Th56),
    _Th58 = al_cons(xa_r5a_r2(3175088128, 2, 3), _Th57),
    _Th59 = al_cons(xa_r5a_r3(1847591936, 0, 0, 2), _Th58),
    _Th60 = al_cons(['v-add', b16, 0, 0, 1], _Th59),
    _Th61 = al_cons(['v-umov-s', 12, 0, 0], _Th60),
    _Th62 = xa_r5a_png_st_px(".Lr5p_avg4", ".Lr5p_avgn", ".Lr5p_avglp", _Th61),
    _Th63 = al_cons(['mov-rr', 0, 6], _Th62),
    _Th64 = al_cons([b, ".Lr5p_ret"], _Th63),
    _Th65 = al_cons([lbl, ".Lr5p_favg"], _Th64),
    _Th66 = al_cons(['v-movi0', 0], _Th65),
    _Th67 = al_cons(['v-movi0', 2], _Th66),
    _Th68 = al_cons([movz, 6, 0, 0], _Th67),
    _Th69 = al_cons([lbl, ".Lr5p_favglp"], _Th68),
    _Th70 = al_cons(xa_r5a_r2(3175088128, 1, 2), _Th69),
    _Th71 = al_cons(xa_r5a_r3(1847591936, 0, 0, 2), _Th70),
    _Th72 = al_cons(['v-add', b16, 0, 0, 1], _Th71),
    _Th73 = al_cons(['v-umov-s', 12, 0, 0], _Th72),
    _Th74 = xa_r5a_png_st_px(".Lr5p_favg4", ".Lr5p_favgn", ".Lr5p_favglp", _Th73),
    _Th75 = al_cons(['mov-rr', 0, 6], _Th74),
    _Th76 = al_cons([b, ".Lr5p_ret"], _Th75),
    _Th77 = al_cons([lbl, ".Lr5p_paeth"], _Th76),
    _Th78 = al_cons(['v-movi0', 0], _Th77),
    _Th79 = al_cons(['v-movi0', 1], _Th78),
    _Th80 = al_cons([movz, 6, 0, 0], _Th79),
    _Th81 = al_cons([lbl, ".Lr5p_plp"], _Th80),
    _Th82 = al_cons(xa_r5a_r2(3175088128, 2, 2), _Th81),
    _Th83 = al_cons(xa_r5a_r2(3175088128, 3, 3), _Th82),
    _Th84 = al_cons(xa_r5a_r2(789095424, 16, 2), _Th83),
    _Th85 = al_cons(xa_r5a_r2(789095424, 17, 3), _Th84),
    _Th86 = al_cons(['v-sub', h8, 4, 17, 1], _Th85),
    _Th87 = al_cons(['v-sub', h8, 5, 0, 1], _Th86),
    _Th88 = al_cons(['v-add', h8, 6, 4, 5], _Th87),
    _Th89 = al_cons(xa_r5a_r2(1314961408, 4, 4), _Th88),
    _Th90 = al_cons(xa_r5a_r2(1314961408, 5, 5), _Th89),
    _Th91 = al_cons(xa_r5a_r2(1314961408, 6, 6), _Th90),
    _Th92 = al_cons(['v-smin', h8, 7, 4, 5], _Th91),
    _Th93 = al_cons(['v-smin', h8, 7, 7, 6], _Th92),
    _Th94 = al_cons(['v-cmeq', h8, 18, 4, 7], _Th93),
    _Th95 = al_cons(['v-cmeq', h8, 19, 5, 7], _Th94),
    _Th96 = al_cons(['v-bsl', b16, 19, 17, 1], _Th95),
    _Th97 = al_cons(['v-bsl', b16, 18, 0, 19], _Th96),
    _Th98 = al_cons(['v-add', h8, 18, 16, 18], _Th97),
    _Th99 = al_cons(xa_r5a_r2(237053952, 20, 18), _Th98),
    _Th100 = al_cons(xa_r5a_r2(789095424, 0, 20), _Th99),
    _Th101 = al_cons(['v-mov', 1, 17], _Th100),
    _Th102 = al_cons(['v-umov-s', 12, 20, 0], _Th101),
    _Th103 = xa_r5a_png_st_px(".Lr5p_p4", ".Lr5p_pn", ".Lr5p_plp", _Th102),
    _Th104 = al_cons(['mov-rr', 0, 6], _Th103),
    _Th105 = al_cons([b, ".Lr5p_ret"], _Th104),
    _Th106 = xa_r5a_png_bpp1_onto(_Th105),
    _Th107 = al_cons([lbl, ".Lr5p_zero"], _Th106),
    _Th108 = al_cons([movz, 0, 0, 0], _Th107),
    _Th109 = al_cons([lbl, ".Lr5p_ret"], _Th108),
    _Th110 = al_cons(['str-x', 31, 28, 224], _Th109),
    al_cons([ret], _Th110)
end).

%% Split per-codec AArch64 NEON R5 leaves so single-codec mobile `.so`/`.dylib` builds only link their own NEON kernels.
% local
xa_r5a_media_ext_ir(Lbl) ->
    lists:reverse(begin
    _Th1 = [[lbl, Lbl]],
    _Th2 = al_cons([ubfm, 15, 0, 12, 63], _Th1),
    _Th3 = al_cons([ubfm, 5, 0, 4, 7], _Th2),
    _Th4 = al_cons([ubfm, 0, 0, 0, 3], _Th3),
    _Th5 = al_cons(['cmp-i', 0, 12], _Th4),
    _Th6 = al_cons([bcond, "eq", ".Lr5a_i32u8"], _Th5),
    _Th7 = al_cons(['cmp-i', 0, 7], _Th6),
    _Th8 = al_cons([bcond, "eq", ".Lr5a_pal8_rgb"], _Th7),
    _Th9 = al_cons(['cmp-i', 0, 8], _Th8),
    _Th10 = al_cons([bcond, "eq", ".Lr5a_pal8_rgba"], _Th9),
    _Th11 = al_cons([b, ".Lr5a_ext_z"], _Th10),
    _Th12 = xa_r5a_png_ext_onto(_Th11),
    _Th13 = al_cons([lbl, ".Lr5a_ext_z"], _Th12),
    _Th14 = al_cons([movz, 0, 0, 0], _Th13),
    _Th15 = al_cons([lbl, ".Lr5a_ext_r"], _Th14),
    _Th16 = al_cons(['str-x', 31, 28, 224], _Th15),
    al_cons([ret], _Th16)
end).

% local
xa_r5a_inflate_ir(Lbl) ->
    lists:reverse(begin
    _Th1 = [[lbl, Lbl]],
    _Th2 = al_cons([ubfm, 15, 0, 12, 63], _Th1),
    _Th3 = al_cons([ubfm, 5, 0, 4, 7], _Th2),
    _Th4 = al_cons([ubfm, 0, 0, 0, 3], _Th3),
    _Th5 = xa_r5a_inflate_onto(_Th4),
    _Th6 = al_cons([lbl, ".Lr5a_inf_r"], _Th5),
    _Th7 = al_cons(['str-x', 31, 28, 224], _Th6),
    al_cons([ret], _Th7)
end).

% local
xa_r5a_color_ir(Lbl) ->
    lists:reverse(begin
    _Th1 = [[lbl, Lbl]],
    _Th2 = al_cons([ubfm, 15, 0, 12, 63], _Th1),
    _Th3 = al_cons([ubfm, 5, 0, 4, 7], _Th2),
    _Th4 = al_cons([ubfm, 0, 0, 0, 3], _Th3),
    _Th5 = xa_r5a_color_onto(_Th4),
    _Th6 = al_cons([lbl, ".Lr5a_col_z"], _Th5),
    _Th7 = al_cons([movz, 0, 0, 0], _Th6),
    _Th8 = al_cons([lbl, ".Lr5a_col_r"], _Th7),
    _Th9 = al_cons(['str-x', 31, 28, 224], _Th8),
    al_cons([ret], _Th9)
end).

% local
xa_r5a_jdec_ir(Lbl) ->
    lists:reverse(begin
    _Th1 = [[lbl, Lbl]],
    _Th2 = al_cons([ubfm, 15, 0, 12, 63], _Th1),
    _Th3 = al_cons([ubfm, 5, 0, 4, 7], _Th2),
    _Th4 = al_cons([ubfm, 0, 0, 0, 3], _Th3),
    _Th5 = al_cons(['cmp-i', 5, 2], _Th4),
    _Th6 = al_cons([bcond, "ne", ".Lr5a_jd_z"], _Th5),
    _Th7 = xa_r5a_jdec_row_onto(_Th6),
    _Th8 = al_cons([lbl, ".Lr5a_jd_z"], _Th7),
    _Th9 = al_cons([movz, 0, 0, 0], _Th8),
    _Th10 = al_cons([lbl, ".Lr5a_jd_r"], _Th9),
    _Th11 = al_cons(['str-x', 31, 28, 224], _Th10),
    al_cons([ret], _Th11)
end).

% local
xa_r5a_jenc_ir(Lbl) ->
    lists:reverse(begin
    _Th1 = [[lbl, Lbl]],
    _Th2 = al_cons([ubfm, 15, 0, 12, 63], _Th1),
    _Th3 = al_cons([ubfm, 5, 0, 4, 7], _Th2),
    _Th4 = al_cons([ubfm, 0, 0, 0, 3], _Th3),
    _Th5 = al_cons(['cmp-i', 5, 0], _Th4),
    _Th6 = al_cons([bcond, "eq", ".Lr5a_jenc_row"], _Th5),
    _Th7 = al_cons(['cmp-i', 5, 1], _Th6),
    _Th8 = al_cons([bcond, "eq", ".Lr5a_jenc_row"], _Th7),
    _Th9 = al_cons(['cmp-i', 5, 11], _Th8),
    _Th10 = al_cons([bcond, "ne", ".Lr5a_je_z"], _Th9),
    _Th11 = xa_r5a_jenc_row_onto(_Th10),
    _Th12 = al_cons([lbl, ".Lr5a_je_z"], _Th11),
    _Th13 = al_cons([movz, 0, 0, 0], _Th12),
    _Th14 = al_cons([lbl, ".Lr5a_je_r"], _Th13),
    _Th15 = al_cons(['str-x', 31, 28, 224], _Th14),
    al_cons([ret], _Th15)
end).

%% Emit NEON VP8L remaining serial modes 5, 6, 10 (uhadd) and 12, 13 (uxtl + sqxtun exact clamp).
% local
xa_r5a_vp8l_ext_onto(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([lbl, ".Lr5v_m5"], _Th1),
    _Th3 = al_cons(['mov-rr', 0, 3], _Th2),
    _Th4 = al_cons(['sub-i', 8, 1, 4], _Th3),
    _Th5 = al_cons(xa_r5a_r2(3175088128, 0, 8), _Th4),
    _Th6 = al_cons([lbl, ".Lr5v_m5lp"], _Th5),
    _Th7 = al_cons(['add-i', 8, 2, 8], _Th6),
    _Th8 = al_cons(xa_r5a_r2(3175088128, 1, 8), _Th7),
    _Th9 = al_cons(['add-i', 8, 2, 4], _Th8),
    _Th10 = al_cons(xa_r5a_r2(3175088128, 2, 8), _Th9),
    _Th11 = al_cons(xa_r5a_r2(3175088128, 3, 1), _Th10),
    _Th12 = al_cons(xa_r5a_r3(1847591936, 0, 0, 1), _Th11),
    _Th13 = al_cons(xa_r5a_r3(1847591936, 0, 0, 2), _Th12),
    _Th14 = al_cons(['v-add', b16, 0, 0, 3], _Th13),
    _Th15 = al_cons(xa_r5a_r2(3170893824, 0, 1), _Th14),
    _Th16 = al_cons(['add-i', 1, 1, 4], _Th15),
    _Th17 = al_cons(['add-i', 2, 2, 4], _Th16),
    _Th18 = al_cons(['sub-i', 3, 3, 1], _Th17),
    _Th19 = al_cons([cbnz, 3, ".Lr5v_m5lp"], _Th18),
    _Th20 = al_cons([b, ".Lr5v_ret"], _Th19),
    _Th21 = al_cons([lbl, ".Lr5v_m6"], _Th20),
    _Th22 = al_cons(['mov-rr', 0, 3], _Th21),
    _Th23 = al_cons(['sub-i', 8, 1, 4], _Th22),
    _Th24 = al_cons(xa_r5a_r2(3175088128, 0, 8), _Th23),
    _Th25 = al_cons([lbl, ".Lr5v_m6lp"], _Th24),
    _Th26 = al_cons(xa_r5a_r2(3175088128, 1, 2), _Th25),
    _Th27 = al_cons(xa_r5a_r2(3175088128, 3, 1), _Th26),
    _Th28 = al_cons(xa_r5a_r3(1847591936, 0, 0, 1), _Th27),
    _Th29 = al_cons(['v-add', b16, 0, 0, 3], _Th28),
    _Th30 = al_cons(xa_r5a_r2(3170893824, 0, 1), _Th29),
    _Th31 = al_cons(['add-i', 1, 1, 4], _Th30),
    _Th32 = al_cons(['add-i', 2, 2, 4], _Th31),
    _Th33 = al_cons(['sub-i', 3, 3, 1], _Th32),
    _Th34 = al_cons([cbnz, 3, ".Lr5v_m6lp"], _Th33),
    _Th35 = al_cons([b, ".Lr5v_ret"], _Th34),
    _Th36 = al_cons([lbl, ".Lr5v_m10"], _Th35),
    _Th37 = al_cons(['mov-rr', 0, 3], _Th36),
    _Th38 = al_cons(['sub-i', 8, 1, 4], _Th37),
    _Th39 = al_cons(xa_r5a_r2(3175088128, 0, 8), _Th38),
    _Th40 = al_cons([lbl, ".Lr5v_m10lp"], _Th39),
    _Th41 = al_cons(xa_r5a_r2(3175088128, 1, 2), _Th40),
    _Th42 = al_cons(['add-i', 8, 2, 4], _Th41),
    _Th43 = al_cons(xa_r5a_r2(3175088128, 2, 8), _Th42),
    _Th44 = al_cons(['add-i', 8, 2, 8], _Th43),
    _Th45 = al_cons(xa_r5a_r2(3175088128, 4, 8), _Th44),
    _Th46 = al_cons(xa_r5a_r2(3175088128, 3, 1), _Th45),
    _Th47 = al_cons(xa_r5a_r3(1847591936, 0, 0, 1), _Th46),
    _Th48 = al_cons(xa_r5a_r3(1847591936, 2, 2, 4), _Th47),
    _Th49 = al_cons(xa_r5a_r3(1847591936, 0, 0, 2), _Th48),
    _Th50 = al_cons(['v-add', b16, 0, 0, 3], _Th49),
    _Th51 = al_cons(xa_r5a_r2(3170893824, 0, 1), _Th50),
    _Th52 = al_cons(['add-i', 1, 1, 4], _Th51),
    _Th53 = al_cons(['add-i', 2, 2, 4], _Th52),
    _Th54 = al_cons(['sub-i', 3, 3, 1], _Th53),
    _Th55 = al_cons([cbnz, 3, ".Lr5v_m10lp"], _Th54),
    _Th56 = al_cons([b, ".Lr5v_ret"], _Th55),
    _Th57 = al_cons([lbl, ".Lr5v_m12"], _Th56),
    _Th58 = al_cons(['mov-rr', 0, 3], _Th57),
    _Th59 = al_cons(['sub-i', 8, 1, 4], _Th58),
    _Th60 = al_cons(xa_r5a_r2(3175088128, 0, 8), _Th59),
    _Th61 = al_cons([lbl, ".Lr5v_m12lp"], _Th60),
    _Th62 = al_cons(xa_r5a_r2(3175088128, 1, 2), _Th61),
    _Th63 = al_cons(['add-i', 8, 2, 4], _Th62),
    _Th64 = al_cons(xa_r5a_r2(3175088128, 2, 8), _Th63),
    _Th65 = al_cons(xa_r5a_r2(3175088128, 3, 1), _Th64),
    _Th66 = al_cons(xa_r5a_r2(789095424, 0, 0), _Th65),
    _Th67 = al_cons(xa_r5a_r2(789095424, 1, 1), _Th66),
    _Th68 = al_cons(xa_r5a_r2(789095424, 2, 2), _Th67),
    _Th69 = al_cons(['v-add', h8, 0, 0, 2], _Th68),
    _Th70 = al_cons(['v-sub', h8, 0, 0, 1], _Th69),
    _Th71 = al_cons(xa_r5a_r2(773924864, 0, 0), _Th70),
    _Th72 = al_cons(['v-add', b16, 0, 0, 3], _Th71),
    _Th73 = al_cons(xa_r5a_r2(3170893824, 0, 1), _Th72),
    _Th74 = al_cons(['add-i', 1, 1, 4], _Th73),
    _Th75 = al_cons(['add-i', 2, 2, 4], _Th74),
    _Th76 = al_cons(['sub-i', 3, 3, 1], _Th75),
    _Th77 = al_cons([cbnz, 3, ".Lr5v_m12lp"], _Th76),
    _Th78 = al_cons([b, ".Lr5v_ret"], _Th77),
    _Th79 = al_cons([lbl, ".Lr5v_m13"], _Th78),
    _Th80 = al_cons(['mov-rr', 0, 3], _Th79),
    _Th81 = al_cons(['sub-i', 8, 1, 4], _Th80),
    _Th82 = al_cons(xa_r5a_r2(3175088128, 0, 8), _Th81),
    _Th83 = al_cons([lbl, ".Lr5v_m13lp"], _Th82),
    _Th84 = al_cons(xa_r5a_r2(3175088128, 1, 2), _Th83),
    _Th85 = al_cons(['add-i', 8, 2, 4], _Th84),
    _Th86 = al_cons(xa_r5a_r2(3175088128, 2, 8), _Th85),
    _Th87 = al_cons(xa_r5a_r2(3175088128, 3, 1), _Th86),
    _Th88 = al_cons(xa_r5a_r3(1847591936, 0, 0, 2), _Th87),
    _Th89 = al_cons(xa_r5a_r2(789095424, 0, 0), _Th88),
    _Th90 = al_cons(xa_r5a_r2(789095424, 1, 1), _Th89),
    _Th91 = al_cons(['v-sub', h8, 4, 0, 1], _Th90),
    _Th92 = al_cons(['v-ushr', h8, 5, 4, 15], _Th91),
    _Th93 = al_cons(['v-add', h8, 4, 4, 5], _Th92),
    _Th94 = al_cons(['v-sshr', h8, 4, 4, 1], _Th93),
    _Th95 = al_cons(['v-add', h8, 0, 0, 4], _Th94),
    _Th96 = al_cons(xa_r5a_r2(773924864, 0, 0), _Th95),
    _Th97 = al_cons(['v-add', b16, 0, 0, 3], _Th96),
    _Th98 = al_cons(xa_r5a_r2(3170893824, 0, 1), _Th97),
    _Th99 = al_cons(['add-i', 1, 1, 4], _Th98),
    _Th100 = al_cons(['add-i', 2, 2, 4], _Th99),
    _Th101 = al_cons(['sub-i', 3, 3, 1], _Th100),
    _Th102 = al_cons([cbnz, 3, ".Lr5v_m13lp"], _Th101),
    al_cons([b, ".Lr5v_ret"], _Th102).

%% Emit `rt_r5_vp8l_xform_hw(x0=opm, x1=dp, x2=pp, x3=px) -> x0=done`.
%% NEON op 0 (SubtractGreen), parallel ops 2/3/4/8/9 (4px/iter), and ALL serial ops 1,5,6,7,10,11,12,13.
% local
xa_r5a_vp8l_xform_ir(Lbl) ->
    A0 = begin
        _Th1 = [[lbl, Lbl]],
        al_cons(['sub-i', 31, 31, 16], _Th1)
    end,
    lists:reverse(begin
    _Th1_1 = A0,
    _Th2 = al_cons([ubfm, 0, 0, 0, 7], _Th1_1),
    _Th3 = al_cons(['cmp-i', 0, 0], _Th2),
    _Th4 = al_cons([bcond, "eq", ".Lr5v_g"], _Th3),
    _Th5 = al_cons(['cmp-i', 0, 14], _Th4),
    _Th6 = al_cons([bcond, "eq", ".Lr5v_cc"], _Th5),
    _Th7 = al_cons(['cmp-i', 0, 11], _Th6),
    _Th8 = al_cons([bcond, "eq", ".Lr5v_m11"], _Th7),
    _Th9 = al_cons(['cmp-i', 0, 1], _Th8),
    _Th10 = al_cons([bcond, "eq", ".Lr5v_m1"], _Th9),
    _Th11 = al_cons(['cmp-i', 0, 7], _Th10),
    _Th12 = al_cons([bcond, "eq", ".Lr5v_m7"], _Th11),
    _Th13 = al_cons(['cmp-i', 0, 5], _Th12),
    _Th14 = al_cons([bcond, "eq", ".Lr5v_m5"], _Th13),
    _Th15 = al_cons(['cmp-i', 0, 6], _Th14),
    _Th16 = al_cons([bcond, "eq", ".Lr5v_m6"], _Th15),
    _Th17 = al_cons(['cmp-i', 0, 10], _Th16),
    _Th18 = al_cons([bcond, "eq", ".Lr5v_m10"], _Th17),
    _Th19 = al_cons(['cmp-i', 0, 12], _Th18),
    _Th20 = al_cons([bcond, "eq", ".Lr5v_m12"], _Th19),
    _Th21 = al_cons(['cmp-i', 0, 13], _Th20),
    _Th22 = al_cons([bcond, "eq", ".Lr5v_m13"], _Th21),
    _Th23 = al_cons(['cmp-i', 0, 2], _Th22),
    _Th24 = al_cons([bcond, "eq", ".Lr5v_m2"], _Th23),
    _Th25 = al_cons(['cmp-i', 0, 3], _Th24),
    _Th26 = al_cons([bcond, "eq", ".Lr5v_m3"], _Th25),
    _Th27 = al_cons(['cmp-i', 0, 4], _Th26),
    _Th28 = al_cons([bcond, "eq", ".Lr5v_vec"], _Th27),
    _Th29 = al_cons(['cmp-i', 0, 8], _Th28),
    _Th30 = al_cons([bcond, "eq", ".Lr5v_avg"], _Th29),
    _Th31 = al_cons(['cmp-i', 0, 9], _Th30),
    _Th32 = al_cons([bcond, "eq", ".Lr5v_m9"], _Th31),
    _Th33 = al_cons([b, ".Lr5v_zero"], _Th32),
    _Th34 = al_cons([lbl, ".Lr5v_m2"], _Th33),
    _Th35 = al_cons(['add-i', 2, 2, 4], _Th34),
    _Th36 = al_cons([b, ".Lr5v_vec"], _Th35),
    _Th37 = al_cons([lbl, ".Lr5v_m3"], _Th36),
    _Th38 = al_cons(['add-i', 2, 2, 8], _Th37),
    _Th39 = al_cons([b, ".Lr5v_vec"], _Th38),
    _Th40 = al_cons([lbl, ".Lr5v_m9"], _Th39),
    _Th41 = al_cons(['add-i', 2, 2, 4], _Th40),
    _Th42 = al_cons([b, ".Lr5v_avg"], _Th41),
    _Th43 = al_cons([lbl, ".Lr5v_g"], _Th42),
    _Th44 = al_cons(['cmp-i', 3, 4], _Th43),
    _Th45 = al_cons([bcond, "lo", ".Lr5v_zero"], _Th44),
    _Th46 = al_cons([movz, 5, 65281, 0], _Th45),
    _Th47 = al_cons([movk, 5, 65281, 1], _Th46),
    _Th48 = al_cons([movk, 5, 65285, 2], _Th47),
    _Th49 = al_cons([movk, 5, 65285, 3], _Th48),
    _Th50 = al_cons([movz, 6, 65289, 0], _Th49),
    _Th51 = al_cons([movk, 6, 65289, 1], _Th50),
    _Th52 = al_cons([movk, 6, 65293, 2], _Th51),
    _Th53 = al_cons([movk, 6, 65293, 3], _Th52),
    _Th54 = al_cons(['str-x', 5, 31, 0], _Th53),
    _Th55 = al_cons(['str-x', 6, 31, 8], _Th54),
    _Th56 = al_cons(['ldr-q', 2, 31, 0], _Th55),
    _Th57 = al_cons([ubfm, 7, 3, 2, 63], _Th56),
    _Th58 = al_cons([ubfm, 7, 7, 62, 61], _Th57),
    _Th59 = al_cons(['mov-rr', 0, 7], _Th58),
    _Th60 = al_cons([lbl, ".Lr5v_glp"], _Th59),
    _Th61 = al_cons(['ldr-q', 0, 1, 0], _Th60),
    _Th62 = al_cons(xa_r5a_r3(1308622848, 1, 0, 2), _Th61),
    _Th63 = al_cons(['v-add', b16, 0, 0, 1], _Th62),
    _Th64 = al_cons(xa_r5a_r2(1015088128, 0, 1), _Th63),
    _Th65 = al_cons(['sub-i', 7, 7, 4], _Th64),
    _Th66 = al_cons([cbnz, 7, ".Lr5v_glp"], _Th65),
    _Th67 = al_cons([b, ".Lr5v_ret"], _Th66),
    _Th68 = al_cons([lbl, ".Lr5v_cc"], _Th67),
    _Th69 = al_cons(['cmp-i', 3, 4], _Th68),
    _Th70 = al_cons([bcond, "lo", ".Lr5v_zero"], _Th69),
    _Th71 = al_cons(['ldr-b', 5, 2, 0], _Th70),
    _Th72 = al_cons([sbfm, 5, 5, 0, 7], _Th71),
    _Th73 = al_cons([ubfm, 5, 5, 0, 15], _Th72),
    _Th74 = al_cons(xa_r5a_r2(1308888064, 3, 5), _Th73),
    _Th75 = al_cons(['ldr-b', 5, 2, 1], _Th74),
    _Th76 = al_cons([sbfm, 5, 5, 0, 7], _Th75),
    _Th77 = al_cons([ubfm, 5, 5, 0, 15], _Th76),
    _Th78 = al_cons(xa_r5a_r2(1308888064, 4, 5), _Th77),
    _Th79 = al_cons(['ldr-b', 5, 2, 2], _Th78),
    _Th80 = al_cons([sbfm, 5, 5, 0, 7], _Th79),
    _Th81 = al_cons([ubfm, 5, 5, 0, 15], _Th80),
    _Th82 = al_cons(xa_r5a_r2(1308888064, 5, 5), _Th81),
    _Th83 = al_cons([movz, 5, 255, 1], _Th82),
    _Th84 = al_cons(xa_r5a_r2(1308888064, 6, 5), _Th83),
    _Th85 = al_cons([movz, 5, 255, 0], _Th84),
    _Th86 = al_cons(xa_r5a_r2(1308888064, 7, 5), _Th85),
    _Th87 = al_cons([ubfm, 7, 3, 2, 63], _Th86),
    _Th88 = al_cons([ubfm, 7, 7, 62, 61], _Th87),
    _Th89 = al_cons(['mov-rr', 0, 7], _Th88),
    _Th90 = al_cons([lbl, ".Lr5v_cclp"], _Th89),
    _Th91 = al_cons(['ldr-q', 0, 1, 0], _Th90),
    _Th92 = al_cons(xa_r5a_r2(1326973952, 1, 0), _Th91),
    _Th93 = al_cons(xa_r5a_r3(1314954240, 2, 1, 3), _Th92),
    _Th94 = al_cons(xa_r5a_r2(1327170560, 2, 2), _Th93),
    _Th95 = al_cons(xa_r5a_r2(1328567296, 2, 2), _Th94),
    _Th96 = al_cons(xa_r5a_r3(1310727168, 2, 2, 6), _Th95),
    _Th97 = al_cons(['v-add', b16, 0, 0, 2], _Th96),
    _Th98 = al_cons(xa_r5a_r3(1314954240, 1, 1, 4), _Th97),
    _Th99 = al_cons(xa_r5a_r2(1327170560, 1, 1), _Th98),
    _Th100 = al_cons(xa_r5a_r2(1326994432, 2, 0), _Th99),
    _Th101 = al_cons(xa_r5a_r2(1326973952, 2, 2), _Th100),
    _Th102 = al_cons(xa_r5a_r2(1865417728, 2, 2), _Th101),
    _Th103 = al_cons(xa_r5a_r3(1314954240, 2, 2, 5), _Th102),
    _Th104 = al_cons(xa_r5a_r2(1327170560, 2, 2), _Th103),
    _Th105 = al_cons(xa_r5a_r3(1314948096, 1, 1, 2), _Th104),
    _Th106 = al_cons(xa_r5a_r3(1310727168, 1, 1, 7), _Th105),
    _Th107 = al_cons(['v-add', b16, 0, 0, 1], _Th106),
    _Th108 = al_cons(xa_r5a_r2(1015088128, 0, 1), _Th107),
    _Th109 = al_cons(['sub-i', 7, 7, 4], _Th108),
    _Th110 = al_cons([cbnz, 7, ".Lr5v_cclp"], _Th109),
    _Th111 = al_cons([b, ".Lr5v_ret"], _Th110),
    _Th112 = al_cons([lbl, ".Lr5v_vec"], _Th111),
    _Th113 = al_cons(['cmp-i', 3, 4], _Th112),
    _Th114 = al_cons([bcond, "lo", ".Lr5v_zero"], _Th113),
    _Th115 = al_cons([ubfm, 7, 3, 2, 63], _Th114),
    _Th116 = al_cons([ubfm, 7, 7, 62, 61], _Th115),
    _Th117 = al_cons(['mov-rr', 0, 7], _Th116),
    _Th118 = al_cons([lbl, ".Lr5v_veclp"], _Th117),
    _Th119 = al_cons(['ldr-q', 0, 1, 0], _Th118),
    _Th120 = al_cons(xa_r5a_r2(1019282432, 1, 2), _Th119),
    _Th121 = al_cons(['v-add', b16, 0, 0, 1], _Th120),
    _Th122 = al_cons(xa_r5a_r2(1015088128, 0, 1), _Th121),
    _Th123 = al_cons(['sub-i', 7, 7, 4], _Th122),
    _Th124 = al_cons([cbnz, 7, ".Lr5v_veclp"], _Th123),
    _Th125 = al_cons([b, ".Lr5v_ret"], _Th124),
    _Th126 = al_cons([lbl, ".Lr5v_avg"], _Th125),
    _Th127 = al_cons(['cmp-i', 3, 4], _Th126),
    _Th128 = al_cons([bcond, "lo", ".Lr5v_zero"], _Th127),
    _Th129 = al_cons([ubfm, 7, 3, 2, 63], _Th128),
    _Th130 = al_cons([ubfm, 7, 7, 62, 61], _Th129),
    _Th131 = al_cons(['mov-rr', 0, 7], _Th130),
    _Th132 = al_cons([lbl, ".Lr5v_avglp"], _Th131),
    _Th133 = al_cons(['ldr-q', 0, 1, 0], _Th132),
    _Th134 = al_cons(['ldr-q', 1, 2, 0], _Th133),
    _Th135 = al_cons(['ldur-q', 2, 2, 4], _Th134),
    _Th136 = al_cons(xa_r5a_r3(1847591936, 1, 1, 2), _Th135),
    _Th137 = al_cons(['v-add', b16, 0, 0, 1], _Th136),
    _Th138 = al_cons(xa_r5a_r2(1015088128, 0, 1), _Th137),
    _Th139 = al_cons(['add-i', 2, 2, 16], _Th138),
    _Th140 = al_cons(['sub-i', 7, 7, 4], _Th139),
    _Th141 = al_cons([cbnz, 7, ".Lr5v_avglp"], _Th140),
    _Th142 = al_cons([b, ".Lr5v_ret"], _Th141),
    _Th143 = al_cons([lbl, ".Lr5v_m11"], _Th142),
    _Th144 = al_cons(['mov-rr', 0, 3], _Th143),
    _Th145 = al_cons(['sub-i', 8, 1, 4], _Th144),
    _Th146 = al_cons(xa_r5a_r2(3175088128, 0, 8), _Th145),
    _Th147 = al_cons([lbl, ".Lr5v_m11lp"], _Th146),
    _Th148 = al_cons(xa_r5a_r2(3175088128, 1, 2), _Th147),
    _Th149 = al_cons(['add-i', 8, 2, 4], _Th148),
    _Th150 = al_cons(xa_r5a_r2(3175088128, 2, 8), _Th149),
    _Th151 = al_cons(xa_r5a_r2(3175088128, 3, 1), _Th150),
    _Th152 = al_cons(xa_r5a_r3(1847620608, 4, 2, 1), _Th151),
    _Th153 = al_cons(xa_r5a_r2(774912000, 4, 4), _Th152),
    _Th154 = al_cons(['v-umov-s', 9, 4, 0], _Th153),
    _Th155 = al_cons(xa_r5a_r3(1847620608, 5, 0, 1), _Th154),
    _Th156 = al_cons(xa_r5a_r2(774912000, 5, 5), _Th155),
    _Th157 = al_cons(['v-umov-s', 10, 5, 0], _Th156),
    _Th158 = al_cons(['cmp-r', 9, 10], _Th157),
    _Th159 = al_cons([bcond, "lo", ".Lr5v_m11l"], _Th158),
    _Th160 = al_cons(['v-mov', 0, 2], _Th159),
    _Th161 = al_cons([lbl, ".Lr5v_m11l"], _Th160),
    _Th162 = al_cons(['v-add', b16, 0, 0, 3], _Th161),
    _Th163 = al_cons(xa_r5a_r2(3170893824, 0, 1), _Th162),
    _Th164 = al_cons(['add-i', 1, 1, 4], _Th163),
    _Th165 = al_cons(['add-i', 2, 2, 4], _Th164),
    _Th166 = al_cons(['sub-i', 3, 3, 1], _Th165),
    _Th167 = al_cons([cbnz, 3, ".Lr5v_m11lp"], _Th166),
    _Th168 = al_cons([b, ".Lr5v_ret"], _Th167),
    _Th169 = al_cons([lbl, ".Lr5v_m1"], _Th168),
    _Th170 = al_cons(['mov-rr', 0, 3], _Th169),
    _Th171 = al_cons(['sub-i', 8, 1, 4], _Th170),
    _Th172 = al_cons(xa_r5a_r2(3175088128, 0, 8), _Th171),
    _Th173 = al_cons([lbl, ".Lr5v_m1lp"], _Th172),
    _Th174 = al_cons(xa_r5a_r2(3175088128, 1, 1), _Th173),
    _Th175 = al_cons(['v-add', b16, 0, 0, 1], _Th174),
    _Th176 = al_cons(xa_r5a_r2(3170893824, 0, 1), _Th175),
    _Th177 = al_cons(['add-i', 1, 1, 4], _Th176),
    _Th178 = al_cons(['sub-i', 3, 3, 1], _Th177),
    _Th179 = al_cons([cbnz, 3, ".Lr5v_m1lp"], _Th178),
    _Th180 = al_cons([b, ".Lr5v_ret"], _Th179),
    _Th181 = al_cons([lbl, ".Lr5v_m7"], _Th180),
    _Th182 = al_cons(['mov-rr', 0, 3], _Th181),
    _Th183 = al_cons(['sub-i', 8, 1, 4], _Th182),
    _Th184 = al_cons(xa_r5a_r2(3175088128, 0, 8), _Th183),
    _Th185 = al_cons([lbl, ".Lr5v_m7lp"], _Th184),
    _Th186 = al_cons(['add-i', 8, 2, 4], _Th185),
    _Th187 = al_cons(xa_r5a_r2(3175088128, 1, 8), _Th186),
    _Th188 = al_cons(xa_r5a_r2(3175088128, 2, 1), _Th187),
    _Th189 = al_cons(xa_r5a_r3(1847591936, 0, 0, 1), _Th188),
    _Th190 = al_cons(['v-add', b16, 0, 0, 2], _Th189),
    _Th191 = al_cons(xa_r5a_r2(3170893824, 0, 1), _Th190),
    _Th192 = al_cons(['add-i', 1, 1, 4], _Th191),
    _Th193 = al_cons(['add-i', 2, 2, 4], _Th192),
    _Th194 = al_cons(['sub-i', 3, 3, 1], _Th193),
    _Th195 = al_cons([cbnz, 3, ".Lr5v_m7lp"], _Th194),
    _Th196 = al_cons([b, ".Lr5v_ret"], _Th195),
    _Th197 = xa_r5a_vp8l_ext_onto(_Th196),
    _Th198 = al_cons([lbl, ".Lr5v_zero"], _Th197),
    _Th199 = al_cons([movz, 0, 0, 0], _Th198),
    _Th200 = al_cons([lbl, ".Lr5v_ret"], _Th199),
    _Th201 = al_cons(['add-i', 31, 31, 16], _Th200),
    _Th202 = al_cons(['str-x', 31, 28, 224], _Th201),
    al_cons([ret], _Th202)
end).

%% Emit `rt_r5_idct8x8_hw(x0=dp, x1=stride4, x2=cp, x3=mode) -> x0=1` (or `x0=0` if any |c| > 1023).
%% Uses 4-col NEON v-mul/v-mla in s4 (zero 16-bit pre-adds!) with exact Loeffler dot-product matrix.
% local
xa_r5a_idct8x8_ir(Lbl) ->
    A0 = begin
        _Th1 = [[lbl, Lbl]],
        _Th2 = al_cons(['sub-i', 31, 31, 512], _Th1),
        _Th3 = al_cons(['add-i', 4, 31, 256], _Th2),
        _Th4 = al_cons(['mov-rr', 5, 2], _Th3),
        _Th5 = al_cons([movz, 6, 64, 0], _Th4),
        _Th6 = al_cons([movz, 8, 0, 0], _Th5),
        _Th7 = al_cons([lbl, ".Lr5i_ld"], _Th6),
        _Th8 = al_cons(['ldr-x', 7, 5, 0], _Th7),
        _Th9 = al_cons(['add-i', 9, 7, 1024], _Th8),
        _Th10 = al_cons(['orr-r', 8, 8, 9], _Th9),
        _Th11 = al_cons(['str-w', 7, 4, 0], _Th10),
        _Th12 = al_cons(['add-i', 5, 5, 8], _Th11),
        _Th13 = al_cons(['add-i', 4, 4, 4], _Th12),
        _Th14 = al_cons(['sub-i', 6, 6, 1], _Th13),
        _Th15 = al_cons([cbnz, 6, ".Lr5i_ld"], _Th14),
        _Th16 = al_cons([ubfm, 8, 8, 11, 63], _Th15),
        al_cons([cbnz, 8, ".Lr5i_fail"], _Th16)
    end,
    A1 = xa_r5a_idct_pass_onto(A0, ".Lr5i_p1", 256, 0, 1024, 11),
    A2 = begin
        _Th1_1 = A1,
        _Th2_1 = al_cons([movz, 6, 0, 0], _Th1_1),
        _Th3_1 = al_cons([lbl, ".Lr5i_tr"], _Th2_1),
        _Th4_1 = al_cons([ubfm, 7, 6, 3, 5], _Th3_1),
        _Th5_1 = al_cons([ubfm, 8, 6, 0, 2], _Th4_1),
        _Th6_1 = al_cons([ubfm, 9, 6, 62, 61], _Th5_1),
        _Th7_1 = al_cons(['add-i', 10, 31, 0], _Th6_1),
        _Th8_1 = al_cons(['add-r', 10, 10, 9], _Th7_1),
        _Th9_1 = al_cons(['ldr-w', 11, 10, 0], _Th8_1),
        _Th10_1 = al_cons([ubfm, 12, 8, 61, 60], _Th9_1),
        _Th11_1 = al_cons(['add-r', 12, 12, 7], _Th10_1),
        _Th12_1 = al_cons([ubfm, 12, 12, 62, 61], _Th11_1),
        _Th13_1 = al_cons(['add-i', 10, 31, 256], _Th12_1),
        _Th14_1 = al_cons(['add-r', 10, 10, 12], _Th13_1),
        _Th15_1 = al_cons(['str-w', 11, 10, 0], _Th14_1),
        _Th16_1 = al_cons(['add-i', 6, 6, 1], _Th15_1),
        _Th17 = al_cons(['cmp-i', 6, 64], _Th16_1),
        al_cons([bcond, "lo", ".Lr5i_tr"], _Th17)
    end,
    A3 = xa_r5a_idct_pass_onto(A2, ".Lr5i_p2", 256, 0, 131072, 18),
    lists:reverse(begin
    _Th1_2 = A3,
    _Th2_2 = al_cons([ubfm, 1, 1, 62, 61], _Th1_2),
    _Th3_2 = al_cons([movz, 6, 0, 0], _Th2_2),
    _Th4_2 = al_cons([lbl, ".Lr5i_st"], _Th3_2),
    _Th5_2 = al_cons([movz, 7, 0, 0], _Th4_2),
    _Th6_2 = al_cons([lbl, ".Lr5i_stc"], _Th5_2),
    _Th7_2 = al_cons([ubfm, 8, 7, 61, 60], _Th6_2),
    _Th8_2 = al_cons(['add-r', 8, 8, 6], _Th7_2),
    _Th9_2 = al_cons([ubfm, 8, 8, 62, 61], _Th8_2),
    _Th10_2 = al_cons(['add-i', 9, 31, 0], _Th9_2),
    _Th11_2 = al_cons(['add-r', 9, 9, 8], _Th10_2),
    _Th12_2 = al_cons(['ldr-w', 10, 9, 0], _Th11_2),
    _Th13_2 = al_cons([sbfm, 10, 10, 0, 31], _Th12_2),
    _Th14_2 = al_cons(['add-i', 10, 10, 128], _Th13_2),
    _Th15_2 = al_cons(['cmp-i', 10, 0], _Th14_2),
    _Th16_2 = al_cons([bcond, "ge", ".Lr5i_hi"], _Th15_2),
    _Th17_1 = al_cons([movz, 10, 0, 0], _Th16_2),
    _Th18 = al_cons([lbl, ".Lr5i_hi"], _Th17_1),
    _Th19 = al_cons(['cmp-i', 10, 255], _Th18),
    _Th20 = al_cons([bcond, "le", ".Lr5i_ok"], _Th19),
    _Th21 = al_cons([movz, 10, 255, 0], _Th20),
    _Th22 = al_cons([lbl, ".Lr5i_ok"], _Th21),
    _Th23 = al_cons(['add-r', 11, 0, 7], _Th22),
    _Th24 = al_cons(['str-b', 10, 11, 0], _Th23),
    _Th25 = al_cons(['add-i', 7, 7, 1], _Th24),
    _Th26 = al_cons(['cmp-i', 7, 8], _Th25),
    _Th27 = al_cons([bcond, "lo", ".Lr5i_stc"], _Th26),
    _Th28 = al_cons(['add-r', 0, 0, 1], _Th27),
    _Th29 = al_cons(['add-i', 6, 6, 1], _Th28),
    _Th30 = al_cons(['cmp-i', 6, 8], _Th29),
    _Th31 = al_cons([bcond, "lo", ".Lr5i_st"], _Th30),
    _Th32 = al_cons([movz, 0, 1, 0], _Th31),
    _Th33 = al_cons([b, ".Lr5i_ret"], _Th32),
    _Th34 = al_cons([lbl, ".Lr5i_fail"], _Th33),
    _Th35 = al_cons([movz, 0, 0, 0], _Th34),
    _Th36 = al_cons([lbl, ".Lr5i_ret"], _Th35),
    _Th37 = al_cons(['add-i', 31, 31, 512], _Th36),
    _Th38 = al_cons(['str-x', 31, 28, 224], _Th37),
    al_cons([ret], _Th38)
end).

%% Helper: load signed 16-bit immediate c into GPR x14 and broadcast to NEON v28.4s.
% local
xa_r5a_dup_s4(Vreg, C, Acc) ->
    A0 = case (C >= 0) of
        true -> al_cons([movz, 14, C, 0], Acc);
        false -> al_cons([movn, 14, ((0 - C) - 1), 0], Acc)
    end,
    al_cons(xa_r5a_r2(1308888064, Vreg, 14), A0).

%% Helper: compute 4-term s4 dot product dst = c0*r0 + c1*r1 + c2*r2 + c3*r3 (uses v28, x14).
% local
xa_r5a_s4_dot4(Acc, Dst, R0, C0, R1, C1, R2, C2, R3, C3) ->
    _Th1 = Acc,
    _Th2 = xa_r5a_dup_s4(28, C0, _Th1),
    _Th3 = al_cons(['v-mul', s4, Dst, R0, 28], _Th2),
    _Th4 = xa_r5a_dup_s4(28, C1, _Th3),
    _Th5 = al_cons(['v-mla', s4, Dst, R1, 28], _Th4),
    _Th6 = xa_r5a_dup_s4(28, C2, _Th5),
    _Th7 = al_cons(['v-mla', s4, Dst, R2, 28], _Th6),
    _Th8 = xa_r5a_dup_s4(28, C3, _Th7),
    al_cons(['v-mla', s4, Dst, R3, 28], _Th8).

%% Emit one NEON 8-col (2 x 4-col) exact s4 IDCT pass from [sp+in-off] to [sp+out-off] with (bias, shift).
%% Uses ARMv8 sshr.4s (0x4F200400 | (32-shift)<<16) for exact arithmetic right shift!
% local
xa_r5a_idct_pass_onto(Acc, Pfx, InOff, OutOff, Bias, Shift) ->
    SshrBase = (1327498240 bor al_wrap((al_wrap((32 - Shift)) bsl 16))),
    Lhead = (Pfx ++ "_h"),
    A0 = begin
        _Th1 = Acc,
        _Th2 = al_cons([movz, 6, 0, 0], _Th1),
        _Th3 = al_cons([lbl, Lhead], _Th2),
        _Th4 = al_cons(['add-i', 7, 31, InOff], _Th3),
        _Th5 = al_cons(['add-r', 7, 7, 6], _Th4),
        _Th6 = al_cons(['ldr-q', 0, 7, 0], _Th5),
        _Th7 = al_cons(['ldr-q', 1, 7, 32], _Th6),
        _Th8 = al_cons(['ldr-q', 2, 7, 64], _Th7),
        _Th9 = al_cons(['ldr-q', 3, 7, 96], _Th8),
        _Th10 = al_cons(['ldr-q', 4, 7, 128], _Th9),
        _Th11 = al_cons(['ldr-q', 5, 7, 160], _Th10),
        _Th12 = al_cons(['ldr-q', 6, 7, 192], _Th11),
        _Th13 = al_cons(['ldr-q', 7, 7, 224], _Th12),
        _Th14 = al_cons(['v-add', s4, 16, 0, 4], _Th13),
        _Th15 = al_cons(['v-sub', s4, 17, 0, 4], _Th14),
        _Th16 = xa_r5a_dup_s4(28, 8192, _Th15),
        _Th17 = al_cons(['v-mul', s4, 16, 16, 28], _Th16),
        _Th18 = al_cons(['v-mul', s4, 17, 17, 28], _Th17),
        _Th19 = xa_r5a_dup_s4(28, 4433, _Th18),
        _Th20 = al_cons(['v-mul', s4, 18, 2, 28], _Th19),
        _Th21 = al_cons(['v-mul', s4, 19, 6, 28], _Th20),
        _Th22 = xa_r5a_dup_s4(28, -10704, _Th21),
        _Th23 = al_cons(['v-mla', s4, 18, 6, 28], _Th22),
        _Th24 = xa_r5a_dup_s4(28, 10703, _Th23),
        _Th25 = al_cons(['v-mla', s4, 19, 2, 28], _Th24),
        _Th26 = al_cons(['v-add', s4, 20, 16, 19], _Th25),
        _Th27 = al_cons(['v-sub', s4, 21, 16, 19], _Th26),
        _Th28 = al_cons(['v-add', s4, 22, 17, 18], _Th27),
        al_cons(['v-sub', s4, 23, 17, 18], _Th28)
    end,
    A1 = xa_r5a_s4_dot4(A0, 24, 7, -11363, 5, 9633, 3, -6436, 1, 2260),
    A2 = xa_r5a_s4_dot4(A1, 25, 7, 9633, 5, 2261, 3, -11362, 1, 6437),
    A3 = xa_r5a_s4_dot4(A2, 26, 7, -6436, 5, -11362, 3, -2259, 1, 9633),
    A4 = xa_r5a_s4_dot4(A3, 27, 7, 2260, 5, 6437, 3, 9633, 1, 11363),
    A5 = begin
        B0 = case (Bias =< 65535) of
            true -> al_cons([movz, 14, Bias, 0], A4);
            false -> al_cons([movz, 14, (Bias bsr 16), 1], A4)
        end,
        _Th1_1 = B0,
        _Th2_1 = al_cons(xa_r5a_r2(1308888064, 28, 14), _Th1_1),
        _Th3_1 = al_cons(['v-add', s4, 20, 20, 28], _Th2_1),
        _Th4_1 = al_cons(['v-add', s4, 21, 21, 28], _Th3_1),
        _Th5_1 = al_cons(['v-add', s4, 22, 22, 28], _Th4_1),
        al_cons(['v-add', s4, 23, 23, 28], _Th5_1)
    end,
    _Th1_2 = A5,
    _Th2_2 = al_cons(['add-i', 7, 31, OutOff], _Th1_2),
    _Th3_2 = al_cons(['add-r', 7, 7, 6], _Th2_2),
    _Th4_2 = al_cons(['v-add', s4, 0, 20, 27], _Th3_2),
    _Th5_2 = al_cons(xa_r5a_r2(SshrBase, 0, 0), _Th4_2),
    _Th6_1 = al_cons(['str-q', 0, 7, 0], _Th5_2),
    _Th7_1 = al_cons(['v-sub', s4, 0, 20, 27], _Th6_1),
    _Th8_1 = al_cons(xa_r5a_r2(SshrBase, 0, 0), _Th7_1),
    _Th9_1 = al_cons(['str-q', 0, 7, 224], _Th8_1),
    _Th10_1 = al_cons(['v-add', s4, 0, 22, 26], _Th9_1),
    _Th11_1 = al_cons(xa_r5a_r2(SshrBase, 0, 0), _Th10_1),
    _Th12_1 = al_cons(['str-q', 0, 7, 32], _Th11_1),
    _Th13_1 = al_cons(['v-sub', s4, 0, 22, 26], _Th12_1),
    _Th14_1 = al_cons(xa_r5a_r2(SshrBase, 0, 0), _Th13_1),
    _Th15_1 = al_cons(['str-q', 0, 7, 192], _Th14_1),
    _Th16_1 = al_cons(['v-add', s4, 0, 23, 25], _Th15_1),
    _Th17_1 = al_cons(xa_r5a_r2(SshrBase, 0, 0), _Th16_1),
    _Th18_1 = al_cons(['str-q', 0, 7, 64], _Th17_1),
    _Th19_1 = al_cons(['v-sub', s4, 0, 23, 25], _Th18_1),
    _Th20_1 = al_cons(xa_r5a_r2(SshrBase, 0, 0), _Th19_1),
    _Th21_1 = al_cons(['str-q', 0, 7, 160], _Th20_1),
    _Th22_1 = al_cons(['v-add', s4, 0, 21, 24], _Th21_1),
    _Th23_1 = al_cons(xa_r5a_r2(SshrBase, 0, 0), _Th22_1),
    _Th24_1 = al_cons(['str-q', 0, 7, 96], _Th23_1),
    _Th25_1 = al_cons(['v-sub', s4, 0, 21, 24], _Th24_1),
    _Th26_1 = al_cons(xa_r5a_r2(SshrBase, 0, 0), _Th25_1),
    _Th27_1 = al_cons(['str-q', 0, 7, 128], _Th26_1),
    _Th28_1 = al_cons(['add-i', 6, 6, 16], _Th27_1),
    _Th29 = al_cons(['cmp-i', 6, 32], _Th28_1),
    al_cons([bcond, "lo", Lhead], _Th29).

%% Emit one NEON 8-col (2 x 4-col) exact s4 FDCT pass from [sp+in-off] to [sp+out-off] (Pass 1 when p2=nil, Pass 2 when p2=t).
% local
xa_r5a_fdct_pass_onto(Acc, Pfx, InOff, OutOff, P2) ->
    Bias = case al_truthy(P2) of
        true -> 16384;
        false -> 1024
    end,
    Sh = case al_truthy(P2) of
        true -> 15;
        false -> 11
    end,
    SshrAc = (1327498240 bor al_wrap((al_wrap((32 - Sh)) bsl 16))),
    Sshr2 = (1327498240 bor al_wrap((30 bsl 16))),
    Shl2 = (1327518720 bor al_wrap((2 bsl 16))),
    Lhead = (Pfx ++ "_h"),
    A0 = begin
        _Th1 = Acc,
        _Th2 = al_cons([movz, 6, 0, 0], _Th1),
        _Th3 = al_cons([lbl, Lhead], _Th2),
        _Th4 = al_cons(['add-i', 7, 31, InOff], _Th3),
        _Th5 = al_cons(['add-r', 7, 7, 6], _Th4),
        _Th6 = al_cons(['ldr-q', 0, 7, 0], _Th5),
        _Th7 = al_cons(['ldr-q', 1, 7, 32], _Th6),
        _Th8 = al_cons(['ldr-q', 2, 7, 64], _Th7),
        _Th9 = al_cons(['ldr-q', 3, 7, 96], _Th8),
        _Th10 = al_cons(['ldr-q', 4, 7, 128], _Th9),
        _Th11 = al_cons(['ldr-q', 5, 7, 160], _Th10),
        _Th12 = al_cons(['ldr-q', 6, 7, 192], _Th11),
        _Th13 = al_cons(['ldr-q', 7, 7, 224], _Th12),
        _Th14 = al_cons(['v-add', s4, 16, 0, 7], _Th13),
        _Th15 = al_cons(['v-sub', s4, 20, 0, 7], _Th14),
        _Th16 = al_cons(['v-add', s4, 17, 1, 6], _Th15),
        _Th17 = al_cons(['v-sub', s4, 21, 1, 6], _Th16),
        _Th18 = al_cons(['v-add', s4, 18, 2, 5], _Th17),
        _Th19 = al_cons(['v-sub', s4, 22, 2, 5], _Th18),
        _Th20 = al_cons(['v-add', s4, 19, 3, 4], _Th19),
        _Th21 = al_cons(['v-sub', s4, 23, 3, 4], _Th20),
        _Th22 = al_cons(['v-add', s4, 0, 16, 19], _Th21),
        _Th23 = al_cons(['v-sub', s4, 1, 16, 19], _Th22),
        _Th24 = al_cons(['v-add', s4, 2, 17, 18], _Th23),
        _Th25 = al_cons(['v-sub', s4, 3, 17, 18], _Th24),
        _Th26 = al_cons(['add-i', 7, 31, OutOff], _Th25),
        _Th27 = al_cons(['add-r', 7, 7, 6], _Th26),
        _Th28 = al_cons(['v-add', s4, 4, 0, 2], _Th27),
        al_cons(['v-sub', s4, 5, 0, 2], _Th28)
    end,
    A1 = case al_truthy(P2) of
        true ->
            _Th1_1 = A0,
            _Th2_1 = xa_r5a_dup_s4(28, 2, _Th1_1),
            _Th3_1 = al_cons(['v-add', s4, 4, 4, 28], _Th2_1),
            _Th4_1 = al_cons(['v-add', s4, 5, 5, 28], _Th3_1),
            _Th5_1 = al_cons(xa_r5a_r2(Sshr2, 4, 4), _Th4_1),
            al_cons(xa_r5a_r2(Sshr2, 5, 5), _Th5_1);
        false ->
            _Th1_2 = A0,
            _Th2_2 = al_cons(xa_r5a_r2(Shl2, 4, 4), _Th1_2),
            al_cons(xa_r5a_r2(Shl2, 5, 5), _Th2_2)
    end,
    A2 = begin
        _Th1_3 = A1,
        _Th2_3 = al_cons(['str-q', 4, 7, 0], _Th1_3),
        _Th3_2 = al_cons(['str-q', 5, 7, 128], _Th2_3),
        _Th4_2 = xa_r5a_dup_s4(28, 4433, _Th3_2),
        _Th5_2 = al_cons(['v-mul', s4, 4, 3, 28], _Th4_2),
        _Th6_1 = al_cons(['v-mul', s4, 5, 1, 28], _Th5_2),
        _Th7_1 = xa_r5a_dup_s4(28, 10703, _Th6_1),
        _Th8_1 = al_cons(['v-mla', s4, 4, 1, 28], _Th7_1),
        _Th9_1 = xa_r5a_dup_s4(28, -10704, _Th8_1),
        _Th10_1 = al_cons(['v-mla', s4, 5, 3, 28], _Th9_1),
        _Th11_1 = xa_r5a_dup_s4(28, Bias, _Th10_1),
        _Th12_1 = al_cons(['v-add', s4, 4, 4, 28], _Th11_1),
        _Th13_1 = al_cons(['v-add', s4, 5, 5, 28], _Th12_1),
        _Th14_1 = al_cons(xa_r5a_r2(SshrAc, 4, 4), _Th13_1),
        _Th15_1 = al_cons(xa_r5a_r2(SshrAc, 5, 5), _Th14_1),
        _Th16_1 = al_cons(['str-q', 4, 7, 64], _Th15_1),
        al_cons(['str-q', 5, 7, 192], _Th16_1)
    end,
    A3 = xa_r5a_s4_dot4(A2, 24, 23, -11363, 22, 9633, 21, -6436, 20, 2260),
    A4 = xa_r5a_s4_dot4(A3, 25, 23, 9633, 22, 2261, 21, -11362, 20, 6437),
    A5 = xa_r5a_s4_dot4(A4, 26, 23, -6436, 22, -11362, 21, -2259, 20, 9633),
    A6 = xa_r5a_s4_dot4(A5, 27, 23, 2260, 22, 6437, 21, 9633, 20, 11363),
    _Th1_4 = A6,
    _Th2_4 = xa_r5a_dup_s4(28, Bias, _Th1_4),
    _Th3_3 = al_cons(['v-add', s4, 24, 24, 28], _Th2_4),
    _Th4_3 = al_cons(xa_r5a_r2(SshrAc, 24, 24), _Th3_3),
    _Th5_3 = al_cons(['str-q', 24, 7, 224], _Th4_3),
    _Th6_2 = al_cons(['v-add', s4, 25, 25, 28], _Th5_3),
    _Th7_2 = al_cons(xa_r5a_r2(SshrAc, 25, 25), _Th6_2),
    _Th8_2 = al_cons(['str-q', 25, 7, 160], _Th7_2),
    _Th9_2 = al_cons(['v-add', s4, 26, 26, 28], _Th8_2),
    _Th10_2 = al_cons(xa_r5a_r2(SshrAc, 26, 26), _Th9_2),
    _Th11_2 = al_cons(['str-q', 26, 7, 96], _Th10_2),
    _Th12_2 = al_cons(['v-add', s4, 27, 27, 28], _Th11_2),
    _Th13_2 = al_cons(xa_r5a_r2(SshrAc, 27, 27), _Th12_2),
    _Th14_2 = al_cons(['str-q', 27, 7, 32], _Th13_2),
    _Th15_2 = al_cons(['add-i', 6, 6, 16], _Th14_2),
    _Th16_2 = al_cons(['cmp-i', 6, 32], _Th15_2),
    al_cons([bcond, "lo", Lhead], _Th16_2).

%% Emit `rt_r5_fdct8x8_hw(x0=wsp, x1=coff, x2=sp, x3=stride, x4=qp, x5=rtab) -> x0=1` (zero divides, zero x16).
% local
xa_r5a_fdct8x8_ir(Lbl) ->
    A0 = begin
        _Th1 = [[lbl, Lbl]],
        _Th2 = al_cons(['sub-i', 31, 31, 512], _Th1),
        _Th3 = al_cons([movz, 6, 0, 0], _Th2),
        _Th4 = al_cons([lbl, ".Lr5f_ldr"], _Th3),
        _Th5 = al_cons([movz, 7, 0, 0], _Th4),
        _Th6 = al_cons([lbl, ".Lr5f_ldc"], _Th5),
        _Th7 = al_cons(['add-r', 8, 2, 7], _Th6),
        _Th8 = al_cons(['ldr-b', 9, 8, 0], _Th7),
        _Th9 = al_cons(['sub-i', 9, 9, 128], _Th8),
        _Th10 = al_cons([ubfm, 10, 7, 61, 60], _Th9),
        _Th11 = al_cons(['add-r', 10, 10, 6], _Th10),
        _Th12 = al_cons([ubfm, 10, 10, 62, 61], _Th11),
        _Th13 = al_cons(['add-i', 11, 31, 256], _Th12),
        _Th14 = al_cons(['add-r', 11, 11, 10], _Th13),
        _Th15 = al_cons(['str-w', 9, 11, 0], _Th14),
        _Th16 = al_cons(['add-i', 7, 7, 1], _Th15),
        _Th17 = al_cons(['cmp-i', 7, 8], _Th16),
        _Th18 = al_cons([bcond, "lo", ".Lr5f_ldc"], _Th17),
        _Th19 = al_cons(['add-r', 2, 2, 3], _Th18),
        _Th20 = al_cons(['add-i', 6, 6, 1], _Th19),
        _Th21 = al_cons(['cmp-i', 6, 8], _Th20),
        al_cons([bcond, "lo", ".Lr5f_ldr"], _Th21)
    end,
    A1 = xa_r5a_fdct_pass_onto(A0, ".Lr5f_p1", 256, 0, nil),
    A2 = begin
        _Th1_1 = A1,
        _Th2_1 = al_cons([movz, 6, 0, 0], _Th1_1),
        _Th3_1 = al_cons([lbl, ".Lr5f_tr"], _Th2_1),
        _Th4_1 = al_cons([ubfm, 7, 6, 3, 5], _Th3_1),
        _Th5_1 = al_cons([ubfm, 8, 6, 0, 2], _Th4_1),
        _Th6_1 = al_cons([ubfm, 9, 6, 62, 61], _Th5_1),
        _Th7_1 = al_cons(['add-i', 10, 31, 0], _Th6_1),
        _Th8_1 = al_cons(['add-r', 10, 10, 9], _Th7_1),
        _Th9_1 = al_cons(['ldr-w', 11, 10, 0], _Th8_1),
        _Th10_1 = al_cons([ubfm, 12, 8, 61, 60], _Th9_1),
        _Th11_1 = al_cons(['add-r', 12, 12, 7], _Th10_1),
        _Th12_1 = al_cons([ubfm, 12, 12, 62, 61], _Th11_1),
        _Th13_1 = al_cons(['add-i', 10, 31, 256], _Th12_1),
        _Th14_1 = al_cons(['add-r', 10, 10, 12], _Th13_1),
        _Th15_1 = al_cons(['str-w', 11, 10, 0], _Th14_1),
        _Th16_1 = al_cons(['add-i', 6, 6, 1], _Th15_1),
        _Th17_1 = al_cons(['cmp-i', 6, 64], _Th16_1),
        al_cons([bcond, "lo", ".Lr5f_tr"], _Th17_1)
    end,
    A3 = xa_r5a_fdct_pass_onto(A2, ".Lr5f_p2", 256, 0, true),
    lists:reverse(begin
    _Th1_2 = A3,
    _Th2_2 = al_cons([ubfm, 1, 1, 61, 60], _Th1_2),
    _Th3_2 = al_cons(['add-r', 1, 0, 1], _Th2_2),
    _Th4_2 = al_cons([movz, 6, 0, 0], _Th3_2),
    _Th5_2 = al_cons([movz, 15, 0, 0], _Th4_2),
    _Th6_2 = al_cons([lbl, ".Lr5f_q"], _Th5_2),
    _Th7_2 = al_cons([ubfm, 7, 6, 62, 61], _Th6_2),
    _Th8_2 = al_cons(['add-i', 8, 31, 0], _Th7_2),
    _Th9_2 = al_cons(['add-r', 8, 8, 7], _Th8_2),
    _Th10_2 = al_cons(['ldr-w', 9, 8, 0], _Th9_2),
    _Th11_2 = al_cons([sbfm, 9, 9, 0, 31], _Th10_2),
    _Th12_2 = al_cons([ubfm, 7, 6, 61, 60], _Th11_2),
    _Th13_2 = al_cons(['add-r', 8, 4, 7], _Th12_2),
    _Th14_2 = al_cons(['ldr-x', 10, 8, 0], _Th13_2),
    _Th15_2 = al_cons([movz, 11, 0, 0], _Th14_2),
    _Th16_2 = al_cons(['cmp-i', 9, 0], _Th15_2),
    _Th17_2 = al_cons([bcond, "ge", ".Lr5f_pos"], _Th16_2),
    _Th18_1 = al_cons(['sub-r', 9, 31, 9], _Th17_2),
    _Th19_1 = al_cons([movz, 11, 1, 0], _Th18_1),
    _Th20_1 = al_cons([lbl, ".Lr5f_pos"], _Th19_1),
    _Th21_1 = al_cons([ubfm, 12, 10, 62, 61], _Th20_1),
    _Th22 = al_cons(['add-r', 9, 9, 12], _Th21_1),
    _Th23 = al_cons([ubfm, 9, 9, 3, 63], _Th22),
    _Th24 = al_cons(['add-r', 12, 5, 12], _Th23),
    _Th25 = al_cons(['ldr-w', 12, 12, 0], _Th24),
    _Th26 = al_cons([mul, 9, 9, 12], _Th25),
    _Th27 = al_cons([ubfm, 9, 9, 24, 63], _Th26),
    _Th28 = al_cons([cbz, 11, ".Lr5f_sgn"], _Th27),
    _Th29 = al_cons(['sub-r', 9, 31, 9], _Th28),
    _Th30 = al_cons([lbl, ".Lr5f_sgn"], _Th29),
    _Th31 = al_cons([ubfm, 12, 6, 3, 5], _Th30),
    _Th32 = al_cons([ubfm, 13, 6, 0, 2], _Th31),
    _Th33 = al_cons(['add-r', 14, 12, 13], _Th32),
    _Th34 = al_cons(['cmp-i', 14, 7], _Th33),
    _Th35 = al_cons([bcond, "gt", ".Lr5f_hi"], _Th34),
    _Th36 = al_cons(['add-i', 7, 14, 1], _Th35),
    _Th37 = al_cons([mul, 7, 14, 7], _Th36),
    _Th38 = al_cons([ubfm, 7, 7, 1, 63], _Th37),
    _Th39 = al_cons([ubfm, 10, 14, 0, 0], _Th38),
    _Th40 = al_cons([cbnz, 10, ".Lr5f_lo1"], _Th39),
    _Th41 = al_cons(['add-r', 7, 7, 13], _Th40),
    _Th42 = al_cons([b, ".Lr5f_zok"], _Th41),
    _Th43 = al_cons([lbl, ".Lr5f_lo1"], _Th42),
    _Th44 = al_cons(['add-r', 7, 7, 12], _Th43),
    _Th45 = al_cons([b, ".Lr5f_zok"], _Th44),
    _Th46 = al_cons([lbl, ".Lr5f_hi"], _Th45),
    _Th47 = al_cons([movz, 7, 14, 0], _Th46),
    _Th48 = al_cons(['sub-r', 7, 7, 14], _Th47),
    _Th49 = al_cons(['add-i', 8, 7, 1], _Th48),
    _Th50 = al_cons(['add-i', 10, 7, 2], _Th49),
    _Th51 = al_cons([mul, 8, 8, 10], _Th50),
    _Th52 = al_cons([ubfm, 8, 8, 1, 63], _Th51),
    _Th53 = al_cons([movz, 7, 64, 0], _Th52),
    _Th54 = al_cons(['sub-r', 7, 7, 8], _Th53),
    _Th55 = al_cons(['sub-i', 10, 14, 7], _Th54),
    _Th56 = al_cons([ubfm, 8, 14, 0, 0], _Th55),
    _Th57 = al_cons([cbnz, 8, ".Lr5f_hi1"], _Th56),
    _Th58 = al_cons(['sub-r', 13, 13, 10], _Th57),
    _Th59 = al_cons(['add-r', 7, 7, 13], _Th58),
    _Th60 = al_cons([b, ".Lr5f_zok"], _Th59),
    _Th61 = al_cons([lbl, ".Lr5f_hi1"], _Th60),
    _Th62 = al_cons(['sub-r', 12, 12, 10], _Th61),
    _Th63 = al_cons(['add-r', 7, 7, 12], _Th62),
    _Th64 = al_cons([lbl, ".Lr5f_zok"], _Th63),
    _Th65 = al_cons([ubfm, 8, 7, 61, 60], _Th64),
    _Th66 = al_cons(['add-r', 8, 1, 8], _Th65),
    _Th67 = al_cons(['str-x', 9, 8, 0], _Th66),
    _Th68 = al_cons([cbz, 9, ".Lr5f_nq"], _Th67),
    _Th69 = al_cons(['cmp-r', 7, 15], _Th68),
    _Th70 = al_cons([bcond, "le", ".Lr5f_nq"], _Th69),
    _Th71 = al_cons(['mov-rr', 15, 7], _Th70),
    _Th72 = al_cons([lbl, ".Lr5f_nq"], _Th71),
    _Th73 = al_cons(['add-i', 6, 6, 1], _Th72),
    _Th74 = al_cons(['cmp-i', 6, 64], _Th73),
    _Th75 = al_cons([bcond, "lo", ".Lr5f_q"], _Th74),
    _Th76 = al_cons(['str-x', 15, 0, 0], _Th75),
    _Th77 = al_cons(['add-i', 31, 31, 512], _Th76),
    _Th78 = al_cons([movz, 0, 1, 0], _Th77),
    _Th79 = al_cons(['str-x', 31, 28, 224], _Th78),
    al_cons([ret], _Th79)
end).

%% Helper: apply signed saturating delta d (v20) to u8 vector reg r (via XOR 0x80 with v29): add when add-p, else sub.
% local
xa_r5a_lpf_apply(R, D, AddP, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons(['v-eor', b16, R, R, 29], _Th1),
    _Th3 = al_cons(xa_r5a_r3(
    case al_truthy(AddP) of
        true -> 1310723072;
        false -> 1310731264
    end,
    R,
    R,
    D
), _Th2),
    al_cons(['v-eor', b16, R, R, 29], _Th3).

%% Helper: compute MB filter delta v20 = sqxtn/2(sshr.8h(a_nh_lo/hi (v18/v19) * fac + 63 (v21), 7)).
% local
xa_r5a_lpf_mb_delta(Fac, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons([movz, 14, Fac, 0], _Th1),
    _Th3 = al_cons(xa_r5a_r2(1308756992, 28, 14), _Th2),
    _Th4 = al_cons(xa_r5a_r3(1314954240, 20, 18, 28), _Th3),
    _Th5 = al_cons(xa_r5a_r3(1314954240, 28, 19, 28), _Th4),
    _Th6 = al_cons(['v-add', h8, 20, 20, 21], _Th5),
    _Th7 = al_cons(['v-add', h8, 28, 28, 21], _Th6),
    _Th8 = al_cons(xa_r5a_r2(1327039488, 20, 20), _Th7),
    _Th9 = al_cons(xa_r5a_r2(1327039488, 28, 28), _Th8),
    _Th10 = al_cons(xa_r5a_r2(237062144, 20, 20), _Th9),
    al_cons(xa_r5a_r2(1310803968, 20, 28), _Th10).

%% Helper: transpose 8x8 u8 in v0..v7 in-place (uses v16..v23; leaves rows 0..7 in v0..v7 low 64 bits).
% local
xa_r5a_lpf_tr8x8(Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons(xa_r5a_r3(1308633088, 16, 0, 1), _Th1),
    _Th3 = al_cons(xa_r5a_r3(1308649472, 17, 0, 1), _Th2),
    _Th4 = al_cons(xa_r5a_r3(1308633088, 18, 2, 3), _Th3),
    _Th5 = al_cons(xa_r5a_r3(1308649472, 19, 2, 3), _Th4),
    _Th6 = al_cons(xa_r5a_r3(1308633088, 20, 4, 5), _Th5),
    _Th7 = al_cons(xa_r5a_r3(1308649472, 21, 4, 5), _Th6),
    _Th8 = al_cons(xa_r5a_r3(1308633088, 22, 6, 7), _Th7),
    _Th9 = al_cons(xa_r5a_r3(1308649472, 23, 6, 7), _Th8),
    _Th10 = al_cons(xa_r5a_r3(1312827392, 0, 16, 18), _Th9),
    _Th11 = al_cons(xa_r5a_r3(1312843776, 2, 16, 18), _Th10),
    _Th12 = al_cons(xa_r5a_r3(1312827392, 1, 17, 19), _Th11),
    _Th13 = al_cons(xa_r5a_r3(1312843776, 3, 17, 19), _Th12),
    _Th14 = al_cons(xa_r5a_r3(1312827392, 4, 20, 22), _Th13),
    _Th15 = al_cons(xa_r5a_r3(1312843776, 6, 20, 22), _Th14),
    _Th16 = al_cons(xa_r5a_r3(1312827392, 5, 21, 23), _Th15),
    _Th17 = al_cons(xa_r5a_r3(1312843776, 7, 21, 23), _Th16),
    _Th18 = al_cons(xa_r5a_r3(1317021696, 16, 0, 4), _Th17),
    _Th19 = al_cons(xa_r5a_r3(1317038080, 20, 0, 4), _Th18),
    _Th20 = al_cons(xa_r5a_r3(1317021696, 17, 1, 5), _Th19),
    _Th21 = al_cons(xa_r5a_r3(1317038080, 21, 1, 5), _Th20),
    _Th22 = al_cons(xa_r5a_r3(1317021696, 18, 2, 6), _Th21),
    _Th23 = al_cons(xa_r5a_r3(1317038080, 22, 2, 6), _Th22),
    _Th24 = al_cons(xa_r5a_r3(1317021696, 19, 3, 7), _Th23),
    _Th25 = al_cons(xa_r5a_r3(1317038080, 23, 3, 7), _Th24),
    _Th26 = al_cons(['v-mov', 0, 16], _Th25),
    _Th27 = al_cons(['v-mov', 1, 17], _Th26),
    _Th28 = al_cons(['v-mov', 2, 18], _Th27),
    _Th29 = al_cons(['v-mov', 3, 19], _Th28),
    _Th30 = al_cons(['v-mov', 4, 20], _Th29),
    _Th31 = al_cons(['v-mov', 5, 21], _Th30),
    _Th32 = al_cons(['v-mov', 6, 22], _Th31),
    al_cons(['v-mov', 7, 23], _Th32).

%% Helper: zero upper 8 bytes of v25 (fmask) unconditionally when eight-only, else when x4 != 16.
% local
xa_r5a_lpf_mask8(EightOnly, L8, Acc) ->
    case al_truthy(EightOnly) of
        true -> al_cons(xa_r5a_r3(1321216000, 25, 25, 30), Acc);
        false ->
            _Th1 = Acc,
            _Th2 = al_cons(['cmp-i', 4, 16], _Th1),
            _Th3 = al_cons([bcond, "eq", L8], _Th2),
            _Th4 = al_cons(xa_r5a_r3(1321216000, 25, 25, 30), _Th3),
            al_cons([lbl, L8], _Th4)
    end.

%% Core NEON RFC 6386 VP8 normal filter on 16 (or 8) parallel lanes in v0..v7 (p3..q3).
%% Inputs: x5=lim, x6=thresh2, x8=hev, x10=is_mb, x4=cnt. Sets x12=nonhev_any; jumps to lskip if fmask==0.
% local
xa_r5a_lpf_core(Pfx, Lskip, EightOnly, Acc) ->
    L8 = (Pfx ++ "_8"),
    Lin = (Pfx ++ "_in"),
    Ldone = (Pfx ++ "_dn"),
    _Th1 = Acc,
    _Th2 = al_cons(['v-movi0', 30], _Th1),
    _Th3 = al_cons([movz, 14, 128, 0], _Th2),
    _Th4 = al_cons(xa_r5a_r2(1308691456, 29, 14), _Th3),
    _Th5 = al_cons(xa_r5a_r3(1847620608, 16, 2, 3), _Th4),
    _Th6 = al_cons(xa_r5a_r3(1847620608, 17, 4, 5), _Th5),
    _Th7 = al_cons(xa_r5a_r3(1847616512, 18, 16, 17), _Th6),
    _Th8 = al_cons(xa_r5a_r2(1308691456, 28, 8), _Th7),
    _Th9 = al_cons(xa_r5a_r3(1847602176, 24, 18, 28), _Th8),
    _Th10 = al_cons(['v-cmeq', b16, 24, 24, 30], _Th9),
    _Th11 = al_cons(['v-cmeq', b16, 28, 30, 30], _Th10),
    _Th12 = al_cons(['v-eor', b16, 24, 24, 28], _Th11),
    _Th13 = al_cons(xa_r5a_r3(1847620608, 16, 1, 2), _Th12),
    _Th14 = al_cons(xa_r5a_r3(1847616512, 18, 18, 16), _Th13),
    _Th15 = al_cons(xa_r5a_r3(1847620608, 16, 5, 6), _Th14),
    _Th16 = al_cons(xa_r5a_r3(1847616512, 18, 18, 16), _Th15),
    _Th17 = al_cons(xa_r5a_r3(1847620608, 16, 0, 1), _Th16),
    _Th18 = al_cons(xa_r5a_r3(1847616512, 18, 18, 16), _Th17),
    _Th19 = al_cons(xa_r5a_r3(1847620608, 16, 6, 7), _Th18),
    _Th20 = al_cons(xa_r5a_r3(1847616512, 18, 18, 16), _Th19),
    _Th21 = al_cons(xa_r5a_r2(1308691456, 28, 5), _Th20),
    _Th22 = al_cons(xa_r5a_r3(1847602176, 25, 18, 28), _Th21),
    _Th23 = al_cons(['v-cmeq', b16, 25, 25, 30], _Th22),
    _Th24 = al_cons(xa_r5a_r3(1847620608, 16, 3, 4), _Th23),
    _Th25 = al_cons(xa_r5a_r3(1847620608, 17, 2, 5), _Th24),
    _Th26 = al_cons(['add-i', 14, 6, 1], _Th25),
    _Th27 = al_cons(xa_r5a_r2(1308756992, 28, 14), _Th26),
    _Th28 = al_cons(xa_r5a_r2(789095424, 18, 16), _Th27),
    _Th29 = al_cons(xa_r5a_r2(789095424, 19, 17), _Th28),
    _Th30 = al_cons(xa_r5a_r2(1326601216, 18, 18), _Th29),
    _Th31 = al_cons(['v-add', h8, 18, 18, 19], _Th30),
    _Th32 = al_cons(xa_r5a_r3(1314927616, 20, 28, 18), _Th31),
    _Th33 = al_cons(xa_r5a_r2(1862837248, 18, 16), _Th32),
    _Th34 = al_cons(xa_r5a_r2(1862837248, 19, 17), _Th33),
    _Th35 = al_cons(xa_r5a_r2(1326601216, 18, 18), _Th34),
    _Th36 = al_cons(['v-add', h8, 18, 18, 19], _Th35),
    _Th37 = al_cons(xa_r5a_r3(1314927616, 21, 28, 18), _Th36),
    _Th38 = al_cons(xa_r5a_r2(237062144, 26, 20), _Th37),
    _Th39 = al_cons(xa_r5a_r2(1310803968, 26, 21), _Th38),
    _Th40 = al_cons(['v-and', b16, 25, 25, 26], _Th39),
    _Th41 = xa_r5a_lpf_mask8(EightOnly, L8, _Th40),
    _Th42 = al_cons(xa_r5a_r2(1848682496, 28, 25), _Th41),
    _Th43 = al_cons(['v-umov-s', 14, 28, 0], _Th42),
    _Th44 = al_cons([cbz, 14, Lskip], _Th43),
    _Th45 = al_cons(xa_r5a_r3(1314921472, 26, 25, 24), _Th44),
    _Th46 = al_cons(xa_r5a_r2(1848682496, 28, 26), _Th45),
    _Th47 = al_cons(['v-umov-s', 12, 28, 0], _Th46),
    _Th48 = al_cons(['v-eor', b16, 18, 2, 29], _Th47),
    _Th49 = al_cons(['v-eor', b16, 19, 5, 29], _Th48),
    _Th50 = al_cons(xa_r5a_r3(1310731264, 20, 18, 19), _Th49),
    _Th51 = al_cons(xa_r5a_r2(252224512, 18, 20), _Th50),
    _Th52 = al_cons(xa_r5a_r2(1325966336, 19, 20), _Th51),
    _Th53 = al_cons([movz, 14, 3, 0], _Th52),
    _Th54 = al_cons(xa_r5a_r2(1308756992, 28, 14), _Th53),
    _Th55 = al_cons(xa_r5a_r2(789095424, 16, 4), _Th54),
    _Th56 = al_cons(xa_r5a_r2(789095424, 20, 3), _Th55),
    _Th57 = al_cons(['v-sub', h8, 16, 16, 20], _Th56),
    _Th58 = al_cons(xa_r5a_r3(1314954240, 16, 16, 28), _Th57),
    _Th59 = al_cons(xa_r5a_r2(1862837248, 17, 4), _Th58),
    _Th60 = al_cons(xa_r5a_r2(1862837248, 20, 3), _Th59),
    _Th61 = al_cons(['v-sub', h8, 17, 17, 20], _Th60),
    _Th62 = al_cons(xa_r5a_r3(1314954240, 17, 17, 28), _Th61),
    _Th63 = al_cons(['v-add', h8, 18, 18, 16], _Th62),
    _Th64 = al_cons(['v-add', h8, 19, 19, 17], _Th63),
    _Th65 = al_cons(xa_r5a_r2(237062144, 27, 18), _Th64),
    _Th66 = al_cons(xa_r5a_r2(1310803968, 27, 19), _Th65),
    _Th67 = al_cons(['v-and', b16, 27, 27, 25], _Th66),
    _Th68 = al_cons([movz, 14, 4, 0], _Th67),
    _Th69 = al_cons(xa_r5a_r2(1308691456, 28, 14), _Th68),
    _Th70 = al_cons(xa_r5a_r3(1310723072, 22, 27, 28), _Th69),
    _Th71 = al_cons(xa_r5a_r2(1326253056, 22, 22), _Th70),
    _Th72 = al_cons([movz, 14, 3, 0], _Th71),
    _Th73 = al_cons(xa_r5a_r2(1308691456, 28, 14), _Th72),
    _Th74 = al_cons(xa_r5a_r3(1310723072, 23, 27, 28), _Th73),
    _Th75 = al_cons(xa_r5a_r2(1326253056, 23, 23), _Th74),
    _Th76 = al_cons([cbz, 10, Lin], _Th75),
    _Th77 = al_cons(xa_r5a_r3(1314921472, 26, 27, 24), _Th76),
    _Th78 = al_cons(xa_r5a_r2(252224512, 18, 26), _Th77),
    _Th79 = al_cons(xa_r5a_r2(1325966336, 19, 26), _Th78),
    _Th80 = al_cons([movz, 14, 63, 0], _Th79),
    _Th81 = al_cons(xa_r5a_r2(1308756992, 21, 14), _Th80),
    _Th82 = xa_r5a_lpf_mb_delta(27, _Th81),
    _Th83 = al_cons(['v-mov', 28, 24], _Th82),
    _Th84 = al_cons(['v-bsl', b16, 28, 23, 20], _Th83),
    _Th85 = xa_r5a_lpf_apply(3, 28, true, _Th84),
    _Th86 = al_cons(['v-mov', 28, 24], _Th85),
    _Th87 = al_cons(['v-bsl', b16, 28, 22, 20], _Th86),
    _Th88 = xa_r5a_lpf_apply(4, 28, nil, _Th87),
    _Th89 = al_cons([cbz, 12, Ldone], _Th88),
    _Th90 = xa_r5a_lpf_mb_delta(18, _Th89),
    _Th91 = xa_r5a_lpf_apply(2, 20, true, _Th90),
    _Th92 = xa_r5a_lpf_apply(5, 20, nil, _Th91),
    _Th93 = xa_r5a_lpf_mb_delta(9, _Th92),
    _Th94 = xa_r5a_lpf_apply(1, 20, true, _Th93),
    _Th95 = xa_r5a_lpf_apply(6, 20, nil, _Th94),
    _Th96 = al_cons([b, Ldone], _Th95),
    _Th97 = al_cons([lbl, Lin], _Th96),
    _Th98 = al_cons(xa_r5a_r2(237062144, 27, 16), _Th97),
    _Th99 = al_cons(xa_r5a_r2(1310803968, 27, 17), _Th98),
    _Th100 = al_cons(['v-and', b16, 27, 27, 26], _Th99),
    _Th101 = al_cons([movz, 14, 4, 0], _Th100),
    _Th102 = al_cons(xa_r5a_r2(1308691456, 28, 14), _Th101),
    _Th103 = al_cons(xa_r5a_r3(1310723072, 20, 27, 28), _Th102),
    _Th104 = al_cons(xa_r5a_r2(1326253056, 20, 20), _Th103),
    _Th105 = al_cons([movz, 14, 3, 0], _Th104),
    _Th106 = al_cons(xa_r5a_r2(1308691456, 28, 14), _Th105),
    _Th107 = al_cons(xa_r5a_r3(1310723072, 21, 27, 28), _Th106),
    _Th108 = al_cons(xa_r5a_r2(1326253056, 21, 21), _Th107),
    _Th109 = al_cons(['v-mov', 28, 24], _Th108),
    _Th110 = al_cons(['v-bsl', b16, 28, 23, 21], _Th109),
    _Th111 = xa_r5a_lpf_apply(3, 28, true, _Th110),
    _Th112 = al_cons(['v-mov', 28, 24], _Th111),
    _Th113 = al_cons(['v-bsl', b16, 28, 22, 20], _Th112),
    _Th114 = xa_r5a_lpf_apply(4, 28, nil, _Th113),
    _Th115 = al_cons([cbz, 12, Ldone], _Th114),
    _Th116 = al_cons([movz, 14, 1, 0], _Th115),
    _Th117 = al_cons(xa_r5a_r2(1308756992, 28, 14), _Th116),
    _Th118 = al_cons(xa_r5a_r2(252224512, 18, 20), _Th117),
    _Th119 = al_cons(xa_r5a_r2(1325966336, 19, 20), _Th118),
    _Th120 = al_cons(['v-add', h8, 18, 18, 28], _Th119),
    _Th121 = al_cons(['v-add', h8, 19, 19, 28], _Th120),
    _Th122 = al_cons(xa_r5a_r2(1327432704, 18, 18), _Th121),
    _Th123 = al_cons(xa_r5a_r2(1327432704, 19, 19), _Th122),
    _Th124 = al_cons(xa_r5a_r2(237062144, 20, 18), _Th123),
    _Th125 = al_cons(xa_r5a_r2(1310803968, 20, 19), _Th124),
    _Th126 = xa_r5a_lpf_apply(2, 20, true, _Th125),
    _Th127 = xa_r5a_lpf_apply(5, 20, nil, _Th126),
    al_cons([lbl, Ldone], _Th127).

%% Store 8 transposed V-chunk rows from v0..v7 into [x7 + r*x2]: kind 0=all-HEV (2B), 1=Inner (4B), 2=MB (6B).
% local
xa_r5a_lpf_vst_loop(R, Kind, Acc) ->
    case (R >= 8) of
        true -> Acc;
        false ->
            A0 = al_cons(xa_r5a_r2(1309162496, 14, R), Acc),
            xa_r5a_lpf_vst_loop(
                (R + 1),
                Kind,
                case (Kind == 0) of
                    true -> _Th1 = A0,
                    _Th2 = al_cons([ubfm, 14, 14, 24, 63], _Th1),
                    _Th3 = al_cons(['sub-i', 13, 7, 1], _Th2),
                    _Th4 = al_cons(['str-h', 14, 13, 0], _Th3),
                    al_cons(['add-r', 7, 7, 2], _Th4);
                    false -> case (Kind == 1) of
                        true -> _Th1_1 = A0,
                        _Th2_1 = al_cons([ubfm, 14, 14, 16, 63], _Th1_1),
                        _Th3_1 = al_cons(['sub-i', 13, 7, 2], _Th2_1),
                        _Th4_1 = al_cons(['str-w', 14, 13, 0], _Th3_1),
                        al_cons(['add-r', 7, 7, 2], _Th4_1);
                        false -> _Th1_2 = A0,
                        _Th2_2 = al_cons([ubfm, 14, 14, 8, 63], _Th1_2),
                        _Th3_2 = al_cons(['sub-i', 13, 7, 3], _Th2_2),
                        _Th4_2 = al_cons(['str-w', 14, 13, 0], _Th3_2),
                        _Th5 = al_cons([ubfm, 14, 14, 32, 63], _Th4_2),
                        _Th6 = al_cons(['add-i', 13, 7, 1], _Th5),
                        _Th7 = al_cons(['str-h', 14, 13, 0], _Th6),
                        al_cons(['add-r', 7, 7, 2], _Th7)
                    end
                end
            )
    end.

%% Emit `rt_r5_vp8_lpf_hw(x0=mcm, x1=dp, x2=stride, x3=blh) -> x0=cnt` (VP8-only leaf: single-MB LPF + LPF-plane + P0!).
% local
xa_r5a_vp8_lpf_ir(Lbl) ->
    lists:reverse(begin
    _Th1 = [[lbl, Lbl]],
    _Th2 = al_cons([ubfm, 15, 0, 16, 19], _Th1),
    _Th3 = al_cons([cbnz, 15, ".Lr5l_ext"], _Th2),
    _Th4 = al_cons([lbl, ".Lr5l_sub"], _Th3),
    _Th5 = al_cons([ubfm, 4, 0, 4, 11], _Th4),
    _Th6 = al_cons([ubfm, 5, 3, 8, 15], _Th5),
    _Th7 = al_cons([ubfm, 6, 3, 16, 23], _Th6),
    _Th8 = al_cons([ubfm, 6, 6, 63, 62], _Th7),
    _Th9 = al_cons(['add-i', 6, 6, 1], _Th8),
    _Th10 = al_cons([ubfm, 8, 3, 0, 7], _Th9),
    _Th11 = al_cons([ubfm, 0, 0, 0, 3], _Th10),
    _Th12 = al_cons([movz, 10, 0, 0], _Th11),
    _Th13 = al_cons(['cmp-i', 0, 2], _Th12),
    _Th14 = al_cons([bcond, "hs", ".Lr5l_m0"], _Th13),
    _Th15 = al_cons([movz, 10, 1, 0], _Th14),
    _Th16 = al_cons([lbl, ".Lr5l_m0"], _Th15),
    _Th17 = al_cons([ubfm, 9, 0, 0, 0], _Th16),
    _Th18 = al_cons([cbnz, 9, ".Lr5l_v"], _Th17),
    _Th19 = al_cons(['sub-r', 7, 1, 2], _Th18),
    _Th20 = al_cons(['sub-r', 7, 7, 2], _Th19),
    _Th21 = al_cons(['sub-r', 7, 7, 2], _Th20),
    _Th22 = al_cons(['sub-r', 7, 7, 2], _Th21),
    _Th23 = al_cons(['cmp-i', 4, 16], _Th22),
    _Th24 = al_cons([bcond, "ne", ".Lr5l_h8ld"], _Th23),
    _Th25 = al_cons(['ldr-q', 0, 7, 0], _Th24),
    _Th26 = al_cons(['add-r', 7, 7, 2], _Th25),
    _Th27 = al_cons(['ldr-q', 1, 7, 0], _Th26),
    _Th28 = al_cons(['add-r', 7, 7, 2], _Th27),
    _Th29 = al_cons(['ldr-q', 2, 7, 0], _Th28),
    _Th30 = al_cons(['add-r', 7, 7, 2], _Th29),
    _Th31 = al_cons(['ldr-q', 3, 7, 0], _Th30),
    _Th32 = al_cons(['add-r', 7, 7, 2], _Th31),
    _Th33 = al_cons(['ldr-q', 4, 7, 0], _Th32),
    _Th34 = al_cons(['add-r', 7, 7, 2], _Th33),
    _Th35 = al_cons(['ldr-q', 5, 7, 0], _Th34),
    _Th36 = al_cons(['add-r', 7, 7, 2], _Th35),
    _Th37 = al_cons(['ldr-q', 6, 7, 0], _Th36),
    _Th38 = al_cons(['add-r', 7, 7, 2], _Th37),
    _Th39 = al_cons(['ldr-q', 7, 7, 0], _Th38),
    _Th40 = al_cons([b, ".Lr5l_hcore"], _Th39),
    _Th41 = al_cons([lbl, ".Lr5l_h8ld"], _Th40),
    _Th42 = al_cons(xa_r5a_r2(4248829952, 0, 7), _Th41),
    _Th43 = al_cons(['add-r', 7, 7, 2], _Th42),
    _Th44 = al_cons(xa_r5a_r2(4248829952, 1, 7), _Th43),
    _Th45 = al_cons(['add-r', 7, 7, 2], _Th44),
    _Th46 = al_cons(xa_r5a_r2(4248829952, 2, 7), _Th45),
    _Th47 = al_cons(['add-r', 7, 7, 2], _Th46),
    _Th48 = al_cons(xa_r5a_r2(4248829952, 3, 7), _Th47),
    _Th49 = al_cons(['add-r', 7, 7, 2], _Th48),
    _Th50 = al_cons(xa_r5a_r2(4248829952, 4, 7), _Th49),
    _Th51 = al_cons(['add-r', 7, 7, 2], _Th50),
    _Th52 = al_cons(xa_r5a_r2(4248829952, 5, 7), _Th51),
    _Th53 = al_cons(['add-r', 7, 7, 2], _Th52),
    _Th54 = al_cons(xa_r5a_r2(4248829952, 6, 7), _Th53),
    _Th55 = al_cons(['add-r', 7, 7, 2], _Th54),
    _Th56 = al_cons(xa_r5a_r2(4248829952, 7, 7), _Th55),
    _Th57 = al_cons([lbl, ".Lr5l_hcore"], _Th56),
    _Th58 = xa_r5a_lpf_core(".Lr5l_h", ".Lr5l_ret", nil, _Th57),
    _Th59 = al_cons(['sub-r', 7, 1, 2], _Th58),
    _Th60 = al_cons(['sub-r', 7, 7, 2], _Th59),
    _Th61 = al_cons(['sub-r', 7, 7, 2], _Th60),
    _Th62 = al_cons(['cmp-i', 4, 16], _Th61),
    _Th63 = al_cons([bcond, "ne", ".Lr5l_h8st"], _Th62),
    _Th64 = al_cons([cbz, 12, ".Lr5l_h16hev"], _Th63),
    _Th65 = al_cons([cbz, 10, ".Lr5l_h16in"], _Th64),
    _Th66 = al_cons(['str-q', 1, 7, 0], _Th65),
    _Th67 = al_cons([lbl, ".Lr5l_h16in"], _Th66),
    _Th68 = al_cons(['add-r', 7, 7, 2], _Th67),
    _Th69 = al_cons(['str-q', 2, 7, 0], _Th68),
    _Th70 = al_cons(['add-r', 7, 7, 2], _Th69),
    _Th71 = al_cons(['str-q', 3, 7, 0], _Th70),
    _Th72 = al_cons(['add-r', 7, 7, 2], _Th71),
    _Th73 = al_cons(['str-q', 4, 7, 0], _Th72),
    _Th74 = al_cons(['add-r', 7, 7, 2], _Th73),
    _Th75 = al_cons(['str-q', 5, 7, 0], _Th74),
    _Th76 = al_cons([cbz, 10, ".Lr5l_ret"], _Th75),
    _Th77 = al_cons(['add-r', 7, 7, 2], _Th76),
    _Th78 = al_cons(['str-q', 6, 7, 0], _Th77),
    _Th79 = al_cons([b, ".Lr5l_ret"], _Th78),
    _Th80 = al_cons([lbl, ".Lr5l_h16hev"], _Th79),
    _Th81 = al_cons(['add-r', 7, 7, 2], _Th80),
    _Th82 = al_cons(['add-r', 7, 7, 2], _Th81),
    _Th83 = al_cons(['str-q', 3, 7, 0], _Th82),
    _Th84 = al_cons(['add-r', 7, 7, 2], _Th83),
    _Th85 = al_cons(['str-q', 4, 7, 0], _Th84),
    _Th86 = al_cons([b, ".Lr5l_ret"], _Th85),
    _Th87 = al_cons([lbl, ".Lr5l_h8st"], _Th86),
    _Th88 = al_cons([cbz, 12, ".Lr5l_h8hev"], _Th87),
    _Th89 = al_cons([cbz, 10, ".Lr5l_h8in"], _Th88),
    _Th90 = al_cons(xa_r5a_r2(4244635648, 1, 7), _Th89),
    _Th91 = al_cons([lbl, ".Lr5l_h8in"], _Th90),
    _Th92 = al_cons(['add-r', 7, 7, 2], _Th91),
    _Th93 = al_cons(xa_r5a_r2(4244635648, 2, 7), _Th92),
    _Th94 = al_cons(['add-r', 7, 7, 2], _Th93),
    _Th95 = al_cons(xa_r5a_r2(4244635648, 3, 7), _Th94),
    _Th96 = al_cons(['add-r', 7, 7, 2], _Th95),
    _Th97 = al_cons(xa_r5a_r2(4244635648, 4, 7), _Th96),
    _Th98 = al_cons(['add-r', 7, 7, 2], _Th97),
    _Th99 = al_cons(xa_r5a_r2(4244635648, 5, 7), _Th98),
    _Th100 = al_cons([cbz, 10, ".Lr5l_ret"], _Th99),
    _Th101 = al_cons(['add-r', 7, 7, 2], _Th100),
    _Th102 = al_cons(xa_r5a_r2(4244635648, 6, 7), _Th101),
    _Th103 = al_cons([b, ".Lr5l_ret"], _Th102),
    _Th104 = al_cons([lbl, ".Lr5l_h8hev"], _Th103),
    _Th105 = al_cons(['add-r', 7, 7, 2], _Th104),
    _Th106 = al_cons(['add-r', 7, 7, 2], _Th105),
    _Th107 = al_cons(xa_r5a_r2(4244635648, 3, 7), _Th106),
    _Th108 = al_cons(['add-r', 7, 7, 2], _Th107),
    _Th109 = al_cons(xa_r5a_r2(4244635648, 4, 7), _Th108),
    _Th110 = al_cons([b, ".Lr5l_ret"], _Th109),
    _Th111 = al_cons([lbl, ".Lr5l_v"], _Th110),
    _Th112 = al_cons([ubfm, 11, 4, 3, 63], _Th111),
    _Th113 = al_cons([lbl, ".Lr5l_vlp"], _Th112),
    _Th114 = al_cons(['sub-i', 7, 1, 4], _Th113),
    _Th115 = al_cons(xa_r5a_r2(4248829952, 0, 7), _Th114),
    _Th116 = al_cons(['add-r', 7, 7, 2], _Th115),
    _Th117 = al_cons(xa_r5a_r2(4248829952, 1, 7), _Th116),
    _Th118 = al_cons(['add-r', 7, 7, 2], _Th117),
    _Th119 = al_cons(xa_r5a_r2(4248829952, 2, 7), _Th118),
    _Th120 = al_cons(['add-r', 7, 7, 2], _Th119),
    _Th121 = al_cons(xa_r5a_r2(4248829952, 3, 7), _Th120),
    _Th122 = al_cons(['add-r', 7, 7, 2], _Th121),
    _Th123 = al_cons(xa_r5a_r2(4248829952, 4, 7), _Th122),
    _Th124 = al_cons(['add-r', 7, 7, 2], _Th123),
    _Th125 = al_cons(xa_r5a_r2(4248829952, 5, 7), _Th124),
    _Th126 = al_cons(['add-r', 7, 7, 2], _Th125),
    _Th127 = al_cons(xa_r5a_r2(4248829952, 6, 7), _Th126),
    _Th128 = al_cons(['add-r', 7, 7, 2], _Th127),
    _Th129 = al_cons(xa_r5a_r2(4248829952, 7, 7), _Th128),
    _Th130 = xa_r5a_lpf_tr8x8(_Th129),
    _Th131 = xa_r5a_lpf_core(".Lr5l_v", ".Lr5l_vnxt", true, _Th130),
    _Th132 = xa_r5a_lpf_tr8x8(_Th131),
    _Th133 = al_cons(['mov-rr', 7, 1], _Th132),
    _Th134 = al_cons([cbz, 12, ".Lr5l_vhev"], _Th133),
    _Th135 = al_cons([cbz, 10, ".Lr5l_vin"], _Th134),
    _Th136 = xa_r5a_lpf_vst_loop(0, 2, _Th135),
    _Th137 = al_cons([b, ".Lr5l_vnxt"], _Th136),
    _Th138 = al_cons([lbl, ".Lr5l_vin"], _Th137),
    _Th139 = xa_r5a_lpf_vst_loop(0, 1, _Th138),
    _Th140 = al_cons([b, ".Lr5l_vnxt"], _Th139),
    _Th141 = al_cons([lbl, ".Lr5l_vhev"], _Th140),
    _Th142 = xa_r5a_lpf_vst_loop(0, 0, _Th141),
    _Th143 = al_cons([lbl, ".Lr5l_vnxt"], _Th142),
    _Th144 = al_cons(['sub-i', 11, 11, 1], _Th143),
    _Th145 = al_cons([cbz, 11, ".Lr5l_ret"], _Th144),
    _Th146 = al_cons([ubfm, 14, 2, 61, 60], _Th145),
    _Th147 = al_cons(['add-r', 1, 1, 14], _Th146),
    _Th148 = al_cons([b, ".Lr5l_vlp"], _Th147),
    _Th149 = al_cons([lbl, ".Lr5l_ret"], _Th148),
    _Th150 = al_cons(['mov-rr', 0, 4], _Th149),
    _Th151 = al_cons(['str-x', 31, 28, 224], _Th150),
    _Th152 = al_cons([ret], _Th151),
    _Th153 = al_cons([lbl, ".Lr5l_ext"], _Th152),
    _Th154 = al_cons(['cmp-i', 15, 1], _Th153),
    _Th155 = al_cons([bcond, "eq", ".Lr5a_vp8_res"], _Th154),
    _Th156 = al_cons(['cmp-i', 15, 9], _Th155),
    _Th157 = al_cons([bcond, "eq", ".Lr5a_vp8_p0"], _Th156),
    _Th158 = al_cons(['cmp-i', 15, 11], _Th157),
    _Th159 = al_cons([bcond, "eq", ".Lr5a_vp8_lpfp"], _Th158),
    _Th160 = al_cons([movz, 0, 0, 0], _Th159),
    _Th161 = al_cons([b, ".Lr5l_exit"], _Th160),
    _Th162 = xa_r5a_vp8_res_onto(_Th161),
    _Th163 = xa_r5a_vp8_p0_row_onto(_Th162),
    _Th164 = xa_r5a_vp8_lpf_plane_onto(_Th163),
    _Th165 = al_cons([lbl, ".Lr5l_exit"], _Th164),
    _Th166 = al_cons(['str-x', 31, 28, 224], _Th165),
    al_cons([ret], _Th166)
end).

%% Dispatch R5 hand-assembled AArch64 NEON `a64-media-hw` routines by name (returns nil if not an R5 leaf).
xa_a64_r5_media_leaf_ir(Fname, Lbl) ->
    case (Fname =:= "rt_r5_png_unfilter_hw") of
        true -> xa_r5a_png_unfilter_ir(Lbl);
        false -> case (Fname =:= "rt_r5_media_ext_hw") of
            true -> xa_r5a_media_ext_ir(Lbl);
            false -> case (Fname =:= "rt_r5_inflate_hw") of
                true -> xa_r5a_inflate_ir(Lbl);
                false -> case (Fname =:= "rt_r5_color_hw") of
                    true -> xa_r5a_color_ir(Lbl);
                    false -> case (Fname =:= "rt_r5_jdec_hw") of
                        true -> xa_r5a_jdec_ir(Lbl);
                        false -> case (Fname =:= "rt_r5_jenc_hw") of
                            true -> xa_r5a_jenc_ir(Lbl);
                            false -> case (Fname =:= "rt_r5_vp8l_xform_hw") of
                                true -> xa_r5a_vp8l_xform_ir(Lbl);
                                false -> case (Fname =:= "rt_r5_idct8x8_hw") of
                                    true -> xa_r5a_idct8x8_ir(Lbl);
                                    false -> case (Fname =:= "rt_r5_fdct8x8_hw") of
                                        true -> xa_r5a_fdct8x8_ir(Lbl);
                                        false -> case (Fname =:= "rt_r5_vp8_lpf_hw") of
                                            true -> xa_r5a_vp8_lpf_ir(Lbl);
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

%% Load access width in bytes for simple GPR loads usable as gap-1 `x16 -> x17` middle ops, or 0.
% local
xa_be_a64_g1_load_sz(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-x' -> 8;
        AlCase_2 when AlCase_2 =:= 'ldr-w'; AlCase_2 =:= 'ldur-w'; AlCase_2 =:= 'ldrsw-x'; AlCase_2 =:= 'ldursw-x' -> 4;
        AlCase_3 when AlCase_3 =:= 'ldr-h'; AlCase_3 =:= 'ldur-h'; AlCase_3 =:= 'ldrsh-x'; AlCase_3 =:= 'ldursh-x' -> 2;
        AlCase_4 when AlCase_4 =:= 'ldr-b'; AlCase_4 =:= 'ldur-b'; AlCase_4 =:= 'ldrsb-x'; AlCase_4 =:= 'ldursb-x' -> 1;
        _ -> 0
    end.

%% True when `ins` is a safe middle op writing `x16` that can be retargeted to `x17` and hoisted across `(str/stur 16 B o0)`.
% local
xa_be_a64_g1_x16_mid_ok_p(Ins, B, O0) ->
    Op = al_car(Ins),
    case (not (al_nth(1, Ins) =:= 16)) of
        true -> nil;
        false ->
            Ud = xa_be_a64_peep_live_ud(Ins, 0, 0, nil),
            Use = (Ud band 536870911),
            case (not ((Use band 131072) =:= 0)) of
                true -> nil;
                false ->
                    Lsz = xa_be_a64_g1_load_sz(Op),
                    case (Lsz > 0) of
                        true -> Lb = al_nth(2, Ins),
                        Lo = al_nth(3, Ins),
                        (((Lb =:= 29) andalso (B =:= 28)) orelse
                            ((Lb =:= 28) andalso (B =:= 29)) orelse
                            ((Lb =:= B) andalso ((al_wrap((Lo + Lsz)) =< O0) orelse (al_wrap((O0 + 8)) =< Lo))));
                        false -> case al_truthy(case Op of
                            AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'add-r'; AlCase_1 =:= 'sub-r'; AlCase_1 =:= 'and-r'; AlCase_1 =:= 'bic-r'; AlCase_1 =:= 'orr-r'; AlCase_1 =:= 'eor-r'; AlCase_1 =:= 'orn-r'; AlCase_1 =:= 'and-bm'; AlCase_1 =:= 'and-bm0'; AlCase_1 =:= 'orr-bm'; AlCase_1 =:= 'orr-bm0'; AlCase_1 =:= 'eor-bm'; AlCase_1 =:= 'eor-bm0'; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm; AlCase_1 =:= 'neg-r'; AlCase_1 =:= 'mvn-r'; AlCase_1 =:= mul; AlCase_1 =:= madd; AlCase_1 =:= msub; AlCase_1 =:= lslv; AlCase_1 =:= lsrv; AlCase_1 =:= asrv; AlCase_1 =:= 'ror-i32'; AlCase_1 =:= 'ror-i64'; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add'; AlCase_1 =:= 'adr-ldr-x' -> true;
                            _ -> nil
                        end) of
                            true -> true;
                            false -> nil
                        end
                    end
            end
    end.

%% Pair `(str/stur r0 B o0); mid; (str/stur r2 B o2)` via either gap-1 `x16 -> x17` rename or pure-op hoist, or nil.
xa_be_a64_pair_gap1_store(Xs, X17Ok) ->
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
                (not al_truthy(al_nth(1, M0))) andalso
                (not al_truthy(al_nth(1, M2))) andalso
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
                    OkAlign = case (al_truthy(Fwd) orelse al_truthy(Rev)) of true -> ((Lo band 7) =:= 0); false -> nil end,
                    Q = case al_truthy(OkAlign) of
                        true -> al_div(Lo, 8);
                        false -> 999
                    end,
                    OkBase = case al_truthy(OkAlign) of
                        true ->
                            ((Q >= -64) andalso
                                (Q =< 63) andalso
                                (not (B =:= 16)) andalso
                                (not (B =:= 17)) andalso
                                ((not (B =:= 28)) orelse (Lo >= 232)) andalso
                                (not ((B =:= 29) andalso (Lo >= -16) andalso (Lo =< 8))));
                        false -> nil
                    end,
                    case (not al_truthy(OkBase)) of
                        true -> nil;
                        false -> case ((R0 =:= 16) andalso
                            (R2 =:= 16) andalso
                            al_truthy(xa_be_a64_g1_x16_mid_ok_p(I1, B, O0)) andalso
                            ((al_truthy(X17Ok) andalso al_truthy(xa_be_a64_peep_gpr_dead_in_p(Tail, 17, 24))) orelse
                                ((is_list(Tail) andalso Tail =/= []) andalso
                                    al_truthy(xa_be_a64_peep_gpr_dead_in_p(Tail, 17, 24)))) andalso
                            al_truthy(xa_be_a64_peep_gpr_dead_in_p(Tail, 16, 24))) of
                            true -> I1n = [al_car(I1) | al_cons(17, al_cdr(al_cdr(I1)))],
                            Rlo = case al_truthy(Fwd) of
                                true -> 16;
                                false -> 17
                            end,
                            Rhi = case al_truthy(Fwd) of
                                true -> 17;
                                false -> 16
                            end,
                            [Tail | [I1n, ['stp-off', Rlo, Rhi, B, Q]]];
                            false -> case ((not (R0 =:= R2)) andalso
                                (R2 < 29) andalso
                                (not (R2 =:= B)) andalso
                                (al_nth(1, I1) =:= R2) andalso
                                (al_truthy(xa_be_a64_peep_pure_reg_mid_p(I1)) orelse
                                    al_truthy(begin
                                        Lsz = xa_be_a64_g1_load_sz(al_car(I1)),
                                        case (Lsz > 0) of
                                            true ->
                                                begin
                                                    Lb = al_nth(2, I1),
                                                    Lo1 = al_nth(3, I1),
                                                    (((Lb =:= 29) andalso (B =:= 28)) orelse
                                                        ((Lb =:= 28) andalso (B =:= 29)) orelse
                                                        ((Lb =:= B) andalso ((al_wrap((Lo1 + Lsz)) =< O0) orelse (al_wrap((O0 + 8)) =< Lo1))))
                                                end;
                                            false -> nil
                                        end
                                    end))) of
                                true -> Rlo_1 = case al_truthy(Fwd) of
                                    true -> R0;
                                    false -> R2
                                end,
                                Rhi_1 = case al_truthy(Fwd) of
                                    true -> R2;
                                    false -> R0
                                end,
                                [Tail | [I1, ['stp-off', Rlo_1, Rhi_1, B, Q]]];
                                false -> case ((B =:= 29) andalso
                                    (al_car(I1) =:= 'ldp-off') andalso
                                    (al_nth(3, I1) =:= 29) andalso
                                    al_truthy(begin
                                        Ra = al_nth(1, I1),
                                        Rb = al_nth(2, I1),
                                        Lo1_1 = al_wrap((al_nth(4, I1) * 8)),
                                        ((not (Ra =:= 29)) andalso
                                            (not (Rb =:= 29)) andalso
                                            (not (Ra =:= R2)) andalso
                                            (not (Rb =:= R2)) andalso
                                            ((al_wrap((Lo1_1 + 16)) =< Lo) orelse (al_wrap((Lo + 16)) =< Lo1_1)))
                                    end)) of
                                    true -> Rlo_2 = case al_truthy(Fwd) of
                                        true -> R0;
                                        false -> R2
                                    end,
                                    Rhi_2 = case al_truthy(Fwd) of
                                        true -> R2;
                                        false -> R0
                                    end,
                                    [Tail | [['stp-off', Rlo_2, Rhi_2, 29, Q], I1]];
                                    false -> nil
                                end
                            end
                        end
                    end
            end
    end.

%% Adjacent + safe-slot gap-1 `ldp`/`stp` pairing pass run after `post-peep` to fuse newly exposed `xzr`, spill-reload, and CSE-cleared pairs.
% local
xa_be_a64_pp_re_pair_loop(Xs, FpOnly, SafeMin, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Xs)) of
            true -> lists:reverse(al_cons(al_car(Xs), Acc));
            false -> I0 = al_car(Xs),
            I1 = al_car(al_cdr(Xs)),
            M0 = case al_truthy(FpOnly) of
                true -> xa_be_a64_peep_mem_info(I0);
                false -> nil
            end,
            P = case (al_truthy(FpOnly) andalso ((M0 =:= nil orelse M0 =:= []) orelse (not (al_nth(3, M0) =:= 29)))) of
                true -> nil;
                false -> xa_be_a64_peep_try_pair_ldst(I0, I1)
            end,
            case (not (P =:= nil orelse P =:= [])) of
                true -> xa_be_a64_pp_re_pair_loop(al_cdr(al_cdr(Xs)), FpOnly, SafeMin, al_cons(P, Acc));
                false ->
                    G1 = case al_null(al_cdr(al_cdr(Xs))) of
                        true -> nil;
                        false ->
                            case case al_truthy(FpOnly) of
                                true -> nil;
                                false -> xa_be_a64_pp_gap1_safe(Xs, SafeMin)
                            end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_be_a64_pp_gap1_load(Xs, FpOnly, SafeMin)
                            end
                    end,
                    case (not (G1 =:= nil orelse G1 =:= [])) of
                        true -> xa_be_a64_pp_re_pair_loop(al_car(G1), FpOnly, SafeMin, xa_rev_prepend(al_cdr(G1), Acc));
                        false -> xa_be_a64_pp_re_pair_loop(al_cdr(Xs), FpOnly, SafeMin, al_cons(I0, Acc))
                    end
            end
        end
    end.

%% Safe gap-1 store pairing after `post-peep`: either middle op loads a private `[x29, safe-min..-16]` slot while
%% storing to heap `b != 29`, OR stores target private `[x29, safe-min..-16]` slots while middle op loads heap `lb < 29`.
% local
xa_be_a64_pp_gap1_safe(Xs, SafeMin) ->
    I0 = al_nth(0, Xs),
    I1 = al_nth(1, Xs),
    I2 = al_nth(2, Xs),
    Tail = al_cdr(al_cdr(al_cdr(Xs))),
    M0 = xa_be_a64_peep_mem_info(I0),
    M2 = xa_be_a64_peep_mem_info(I2),
    Lsz = xa_be_a64_g1_load_sz(al_car(I1)),
    case (not ((not (M0 =:= nil orelse M0 =:= [])) andalso
        (not (M2 =:= nil orelse M2 =:= [])) andalso
        (Lsz > 0) andalso
        (al_nth(0, M0) =:= x) andalso
        (al_nth(0, M2) =:= x) andalso
        (not al_truthy(al_nth(1, M0))) andalso
        (not al_truthy(al_nth(1, M2))) andalso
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
            OkAlign = case (al_truthy(Fwd) orelse al_truthy(Rev)) of true -> ((Lo band 7) =:= 0); false -> nil end,
            Q = case al_truthy(OkAlign) of
                true -> al_div(Lo, 8);
                false -> 999
            end,
            Lb = al_nth(2, I1),
            Lo1 = al_nth(3, I1),
            DisjA = ((B < 29) andalso
                (Lb =:= 29) andalso
                (Lo1 >= SafeMin) andalso
                (Lo1 < -8) andalso
                ((not (B =:= 28)) orelse (Lo >= 232))),
            DisjB = ((B =:= 29) andalso
                (Lo >= SafeMin) andalso
                (Lo < -16) andalso
                (Lb < 29) andalso
                (not (Lb =:= 16)) andalso
                (not (Lb =:= 17))),
            OkBase = case al_truthy(OkAlign) of
                true ->
                    case (Q >= -64) of
                        true ->
                            case (Q =< 63) of
                                true ->
                                    case (not (B =:= 16)) of
                                        true ->
                                            case (not (B =:= 17)) of
                                                true ->
                                                    case DisjA of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> DisjB end;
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
            case (not al_truthy(OkBase)) of
                true -> nil;
                false -> case ((R0 =:= 16) andalso
                    (R2 =:= 16) andalso
                    (al_nth(1, I1) =:= 16) andalso
                    (not (Lb =:= 17)) andalso
                    (is_list(Tail) andalso Tail =/= []) andalso
                    al_truthy(xa_be_a64_peep_gpr_dead_in_p(Tail, 17, 24)) andalso
                    al_truthy(xa_be_a64_peep_gpr_dead_in_p(Tail, 16, 24))) of
                    true -> I1n = [al_car(I1) | al_cons(17, al_cdr(al_cdr(I1)))],
                    Rlo = case al_truthy(Fwd) of
                        true -> 16;
                        false -> 17
                    end,
                    Rhi = case al_truthy(Fwd) of
                        true -> 17;
                        false -> 16
                    end,
                    [Tail | [I1n, ['stp-off', Rlo, Rhi, B, Q]]];
                    false -> case ((not (R0 =:= R2)) andalso (R2 < 29) andalso (not (R2 =:= B)) andalso (al_nth(1, I1) =:= R2)) of
                        true -> Rlo_1 = case al_truthy(Fwd) of
                            true -> R0;
                            false -> R2
                        end,
                        Rhi_1 = case al_truthy(Fwd) of
                            true -> R2;
                            false -> R0
                        end,
                        [Tail | [I1, ['stp-off', Rlo_1, Rhi_1, B, Q]]];
                        false -> nil
                    end
                end
            end
    end.

%% Run lightweight adjacent + safe-slot gap-1 `ldp`/`stp` pairing after `post-peep` rules.
xa_be_a64_pp_re_pair(Xs, FpOnly, SafeMin) ->
    xa_be_a64_pp_re_pair_loop(Xs, FpOnly, SafeMin, nil).

%% True when opcode `op` is a pure single-GPR-def whose operand 1 can be retargeted to an immediately following `mov-rr`.
% local
xa_be_a64_pp_retgt_ok_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'add-r'; AlCase_1 =:= 'sub-r'; AlCase_1 =:= 'add-r-lsl'; AlCase_1 =:= 'add-r-lsr'; AlCase_1 =:= 'add-r-asr'; AlCase_1 =:= 'sub-r-lsl'; AlCase_1 =:= 'sub-r-lsr'; AlCase_1 =:= 'sub-r-asr'; AlCase_1 =:= 'and-r'; AlCase_1 =:= 'bic-r'; AlCase_1 =:= 'orr-r'; AlCase_1 =:= 'eor-r'; AlCase_1 =:= 'orn-r'; AlCase_1 =:= 'and-r-lsl'; AlCase_1 =:= 'and-r-lsr'; AlCase_1 =:= 'and-r-asr'; AlCase_1 =:= 'orr-r-lsl'; AlCase_1 =:= 'orr-r-lsr'; AlCase_1 =:= 'orr-r-asr'; AlCase_1 =:= 'eor-r-lsl'; AlCase_1 =:= 'eor-r-lsr'; AlCase_1 =:= 'eor-r-asr'; AlCase_1 =:= mul; AlCase_1 =:= smulh; AlCase_1 =:= umulh; AlCase_1 =:= sdiv; AlCase_1 =:= udiv; AlCase_1 =:= udiv32; AlCase_1 =:= madd; AlCase_1 =:= msub; AlCase_1 =:= 'and-bm'; AlCase_1 =:= 'and-bm0'; AlCase_1 =:= 'orr-bm'; AlCase_1 =:= 'orr-bm0'; AlCase_1 =:= 'eor-bm'; AlCase_1 =:= 'eor-bm0'; AlCase_1 =:= lslv; AlCase_1 =:= lsrv; AlCase_1 =:= asrv; AlCase_1 =:= rorv; AlCase_1 =:= rorv32; AlCase_1 =:= 'ror-i32'; AlCase_1 =:= 'ror-i64'; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm; AlCase_1 =:= rbit; AlCase_1 =:= clz; AlCase_1 =:= rev; AlCase_1 =:= rev32; AlCase_1 =:= 'neg-r'; AlCase_1 =:= 'mvn-r'; AlCase_1 =:= cset; AlCase_1 =:= csel; AlCase_1 =:= csinc; AlCase_1 =:= csinv; AlCase_1 =:= csneg; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add'; AlCase_1 =:= 'fmov-xd'; AlCase_1 =:= 'fmov-xs'; AlCase_1 =:= 'fcvtzs-xd'; AlCase_1 =:= 'v-umov-b'; AlCase_1 =:= 'v-umov-h'; AlCase_1 =:= 'v-umov-s'; AlCase_1 =:= 'v-umov-d'; AlCase_1 =:= 'v-smov-b'; AlCase_1 =:= 'v-smov-h'; AlCase_1 =:= 'v-smov-s'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldrsw-x'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'ldrsh-x'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldrsb-x'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'ldr-rh'; AlCase_1 =:= 'ldrsh-rx'; AlCase_1 =:= 'ldr-rb'; AlCase_1 =:= 'ldrsb-rx' -> true;
        _ -> nil
    end.

%% Fold `(orr-bm/orr-bm0 r 31 immr imms)` + `(and-r/orr-r/eor-r/tst-r ...)` using `r` into 1-insn `*-bm`/`*-bm0`.
% local
xa_be_a64_pp_fold_bm(Ins, I1, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP) ->
    Op = al_car(Ins),
    R = al_nth(1, Ins),
    Immr = al_nth(3, Ins),
    Imms = al_nth(4, Ins),
    Bm0 = (Op =:= 'orr-bm0'),
    Op1 = al_car(I1),
    case (((Op1 =:= 'and-r') orelse (Op1 =:= 'orr-r') orelse (Op1 =:= 'eor-r')) andalso
        (al_nth(1, I1) < 31) andalso
        (al_nth(2, I1) < 31) andalso
        (al_nth(3, I1) < 31)) of
        true -> D = al_nth(1, I1),
        A = al_nth(2, I1),
        B = al_nth(3, I1),
        Other = case ((B =:= R) andalso (not (A =:= R))) of
            true -> A;
            false -> case ((A =:= R) andalso (not (B =:= R))) of
                true -> B;
                false -> -1
            end
        end,
        case ((Other >= 0) andalso
            ((D =:= R) orelse
                al_truthy(xa_be_a64_pp_dead_after_p(R, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32)))) of
            true ->
                Nop = case Op1 of
                    'and-r' -> case al_truthy(Bm0) of
                        true -> 'and-bm0';
                        false -> 'and-bm'
                    end;
                    'orr-r' -> case al_truthy(Bm0) of
                        true -> 'orr-bm0';
                        false -> 'orr-bm'
                    end;
                    _ -> case al_truthy(Bm0) of
                        true -> 'eor-bm0';
                        false -> 'eor-bm'
                    end
                end,
                al_cons([Nop, D, Other, Immr, Imms], Tail);
            false -> nil
        end;
        false -> case ((Op1 =:= 'tst-r') andalso (al_nth(1, I1) < 31) andalso (al_nth(2, I1) < 31)) of
            true -> A_1 = al_nth(1, I1),
            B_1 = al_nth(2, I1),
            Other_1 = case ((B_1 =:= R) andalso (not (A_1 =:= R))) of
                true -> A_1;
                false -> case ((A_1 =:= R) andalso (not (B_1 =:= R))) of
                    true -> B_1;
                    false -> -1
                end
            end,
            case ((Other_1 >= 0) andalso
                al_truthy(xa_be_a64_pp_dead_after_p(R, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32))) of
                true ->
                    al_cons([
    case al_truthy(Bm0) of
        true -> 'tst-bm0';
        false -> 'tst-bm'
    end,
    Other_1,
    Immr,
    Imms
], Tail);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Fold CFG-dead `ubfm`/`sbfm` shift + ALU/cmp/tst/`and-bm`/`sbfm` or 3-insn `lsr+lsl+orr` -> `ror-i64`.
% local
xa_be_a64_pp_fold_shift(Ins, I1, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP) ->
    D = al_nth(1, Ins),
    Rn = al_nth(2, Ins),
    Op1 = al_car(I1),
    Sk = xa_be_a64_peep_shift_kind(Ins),
    case ((Sk =:= nil orelse Sk =:= []) orelse (not (Rn < 31)) orelse (not (D < 31))) of
        true -> nil;
        false -> case ((al_car(Ins) =:= ubfm) andalso
            (Op1 =:= ubfm) andalso
            (is_list(Tail) andalso Tail =/= []) andalso
            (al_car(al_car(Tail)) =:= 'orr-r') andalso
            (al_nth(2, I1) =:= Rn) andalso
            (not (D =:= Rn)) andalso
            (not (al_nth(1, I1) =:= Rn)) andalso
            (not (D =:= al_nth(1, I1)))) of
            true -> T2 = al_nth(1, I1),
            I2 = al_car(Tail),
            Tail2 = al_cdr(Tail),
            Dst = al_nth(1, I2),
            A = al_nth(2, I2),
            B = al_nth(3, I2),
            S = case ((al_nth(4, Ins) =:= 63) andalso
                (al_nth(3, Ins) > 0) andalso
                (al_nth(3, I1) =:= al_nth(3, Ins)) andalso
                (al_nth(4, I1) =:= al_wrap((al_nth(3, Ins) - 1)))) of
                true -> al_nth(3, Ins);
                false -> case ((al_nth(4, I1) =:= 63) andalso
                    (al_nth(3, I1) > 0) andalso
                    (al_nth(3, Ins) =:= al_nth(3, I1)) andalso
                    (al_nth(4, Ins) =:= al_wrap((al_nth(3, I1) - 1)))) of
                    true -> al_nth(3, I1);
                    false -> 0
                end
            end,
            case ((S > 0) andalso
                (Dst < 31) andalso
                (((A =:= D) andalso (B =:= T2)) orelse ((A =:= T2) andalso (B =:= D))) andalso
                ((Dst =:= D) orelse
                    al_truthy(xa_be_a64_pp_dead_after_p(D, Tail2, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32))) andalso
                ((Dst =:= T2) orelse
                    al_truthy(xa_be_a64_pp_dead_after_p(T2, Tail2, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32)))) of
                true -> al_cons(['ror-i64', Dst, Rn, S], Tail2);
                false -> nil
            end;
            false -> case (((al_car(Sk) =:= lsr) orelse (al_car(Sk) =:= asr)) andalso
                (Op1 =:= 'and-bm') andalso
                (al_nth(2, I1) =:= D) andalso
                (al_nth(3, I1) =:= 0) andalso
                (al_wrap((al_cdr(Sk) + al_nth(4, I1))) =< 63) andalso
                (al_nth(1, I1) < 31) andalso
                ((al_nth(1, I1) =:= D) orelse
                    al_truthy(xa_be_a64_pp_dead_after_p(D, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32)))) of
                true -> al_cons([ubfm, al_nth(1, I1), Rn, al_cdr(Sk), al_wrap((al_cdr(Sk) + al_nth(4, I1)))], Tail);
                false -> case ((al_car(Sk) =:= asr) andalso
                    (Op1 =:= sbfm) andalso
                    (al_nth(2, I1) =:= D) andalso
                    (al_nth(3, I1) =:= 0) andalso
                    (al_wrap((al_cdr(Sk) + al_nth(4, I1))) =< 63) andalso
                    (al_nth(1, I1) < 31) andalso
                    ((al_nth(1, I1) =:= D) orelse
                        al_truthy(xa_be_a64_pp_dead_after_p(D, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32)))) of
                    true -> al_cons([sbfm, al_nth(1, I1), Rn, al_cdr(Sk), al_wrap((al_cdr(Sk) + al_nth(4, I1)))], Tail);
                    false -> case ((Op1 =:= 'cmp-r') andalso
                        (al_nth(2, I1) =:= D) andalso
                        (not (al_nth(1, I1) =:= D)) andalso
                        (al_nth(1, I1) < 31) andalso
                        al_truthy(xa_be_a64_pp_dead_after_p(D, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32))) of
                        true -> al_cons([
    case al_car(Sk) of
        lsl -> 'cmp-r-lsl';
        lsr -> 'cmp-r-lsr';
        _ -> 'cmp-r-asr'
    end,
    al_nth(1, I1),
    Rn,
    al_cdr(Sk)
], Tail);
                        false -> case ((Op1 =:= 'tst-r') andalso
                            al_truthy(xa_be_a64_pp_dead_after_p(D, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32))) of
                            true -> A_1 = al_nth(1, I1),
                            B_1 = al_nth(2, I1),
                            Top = case al_car(Sk) of
                                lsl -> 'tst-r-lsl';
                                lsr -> 'tst-r-lsr';
                                _ -> 'tst-r-asr'
                            end,
                            case ((B_1 =:= D) andalso (not (A_1 =:= D)) andalso (A_1 < 31)) of
                                true -> al_cons([Top, A_1, Rn, al_cdr(Sk)], Tail);
                                false -> case ((A_1 =:= D) andalso (not (B_1 =:= D)) andalso (B_1 < 31)) of
                                    true -> al_cons([Top, B_1, Rn, al_cdr(Sk)], Tail);
                                    false -> nil
                                end
                            end;
                            false -> Mop = xa_be_a64_peep_sh_op(Op1, al_car(Sk)),
                            case ((Mop =:= nil orelse Mop =:= []) orelse
                                (not (al_nth(1, I1) < 31)) orelse
                                (not ((al_nth(1, I1) =:= D) orelse
                                    al_truthy(xa_be_a64_pp_dead_after_p(D, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32))))) of
                                true -> nil;
                                false ->
                                    Dst_1 = al_nth(1, I1),
                                    A_2 = al_nth(2, I1),
                                    B_2 = al_nth(3, I1),
                                    case ((B_2 =:= D) andalso (not (A_2 =:= D)) andalso (A_2 < 31)) of
                                        true -> al_cons([Mop, Dst_1, A_2, Rn, al_cdr(Sk)], Tail);
                                        false -> case ((not (Op1 =:= 'sub-r')) andalso (A_2 =:= D) andalso (not (B_2 =:= D)) andalso (B_2 < 31)) of
                                            true -> al_cons([Mop, Dst_1, B_2, Rn, al_cdr(Sk)], Tail);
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

%% True when `ins` is a pure non-flag-touching op safe to cross for `cset r cc; <1..3 ops>; cmp-i r 0; csel`.
% local
xa_be_a64_pp_noflag_mid_p(Ins, R) ->
    Op = al_car(Ins),
    case al_truthy(case Op of
        AlCase_1 when AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldrsw-x'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'ldrsh-x'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldrsb-x'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'ldr-s'; AlCase_1 =:= 'ldur-s'; AlCase_1 =:= 'ldr-q'; AlCase_1 =:= 'ldur-q'; AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= movk; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= 'orr-bm'; AlCase_1 =:= 'orr-bm0'; AlCase_1 =:= 'and-bm'; AlCase_1 =:= 'and-bm0'; AlCase_1 =:= 'eor-bm'; AlCase_1 =:= 'eor-bm0'; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'add-r'; AlCase_1 =:= 'sub-r'; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm; AlCase_1 =:= 'neg-r'; AlCase_1 =:= 'mvn-r' -> true;
        _ -> nil
    end) of
        true ->
            begin
                Ud = xa_be_a64_peep_live_ud(Ins, 0, 0, nil),
                Rb = al_wrap((1 bsl (R band 63))),
                (((Ud band Rb) =:= 0) andalso
                    (((Ud bsr 29) band Rb) =:= 0) andalso
                    (not ((Op =:= movk) andalso (al_nth(1, Ins) =:= R))))
            end;
        false -> nil
    end.

%% Scan across 1..3 flag-preserving ops after `(cset r cc)` for `(cmp-i r 0); (csel dst a b ne/eq)`, returning `(out-xs . tail)` or nil.
% local
% -spec xa_be_a64_pp_fold_cset_gap(any(), any(), any(), any(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_be_a64_pp_fold_cset_gap(R, Cc, Xs, Mids, Rem, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> nil;
        false ->
            I0 = al_car(Xs),
            I1 = al_car(al_cdr(Xs)),
            Tail = al_cdr(al_cdr(Xs)),
            case ((is_list(Mids) andalso Mids =/= []) andalso
                (al_car(I0) =:= 'cmp-i') andalso
                (al_nth(1, I0) =:= R) andalso
                (al_nth(2, I0) =:= 0) andalso
                (al_car(I1) =:= csel) andalso
                (not (al_nth(2, I1) =:= R)) andalso
                (not (al_nth(3, I1) =:= R)) andalso
                ((al_nth(4, I1) =:= "ne") orelse (al_nth(4, I1) =:= "eq") orelse (al_nth(4, I1) =:= "e")) andalso
                ((al_nth(1, I1) =:= R) orelse
                    al_truthy(xa_be_a64_pp_dead_after_p(R, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32))) andalso
                (not (FlagM =:= nil orelse FlagM =:= [])) andalso
                al_truthy(xa_be_a64_peep_flags_dead_next_p(Tail, FlagM, 16))) of
                true -> Eff = case (al_nth(4, I1) =:= "ne") of
                    true -> Cc;
                    false -> xa_be_a64_invert_cc(Cc)
                end,
                al_cons(xa_append_fast(lists:reverse(Mids), [[csel, al_nth(1, I1), al_nth(2, I1), al_nth(3, I1), Eff]]), Tail);
                false -> case ((Rem > 0) andalso al_truthy(xa_be_a64_pp_noflag_mid_p(I0, R))) of
                    true -> xa_be_a64_pp_fold_cset_gap(
                        R,
                        Cc,
                        al_cdr(Xs),
                        al_cons(I0, Mids),
                        al_wrap((Rem - 1)),
                        LblM,
                        LinM,
                        FlagM,
                        CallUseM,
                        SingleRetP,
                        RawMvP
                    );
                    false -> nil
                end
            end
    end.

%% Public entry to `xa-be-a64-pp-fold-shift` for gap-1 shift fusion in `xa_be_a64_media_leaf.aln`.
xa_be_a64_pp_fold_shift_pub(Ins, I1, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP) ->
    xa_be_a64_pp_fold_shift(Ins, I1, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP).

%% Fold `(mov-rr r s)` into immediately following register-offset load/store `(ldr/str-r* rt rn rm sbit)`.
% local
xa_be_a64_pp_fold_mov_ldrx(R, S, I1, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP) ->
    xa_be_a64_pp_fold_mov_memrx(R, S, I1, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP).

%% CFG-liveness post-peephole extension: bitmask fold, shift-ALU/ubfx/sbfx/ror, mul->madd/msub, tst->tbz/tbnz, mov retarget/ldrx.
xa_be_a64_pp_ext_rule(Ins, R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP) ->
    case (R1 =:= nil orelse R1 =:= []) of
        true -> nil;
        false ->
            Op = al_car(Ins),
            I1 = al_car(R1),
            Tail = al_cdr(R1),
            case (((Op =:= 'orr-bm') orelse (Op =:= 'orr-bm0')) andalso
                (al_nth(2, Ins) =:= 31) andalso
                (al_nth(1, Ins) < 31) andalso
                (not al_null(xa_be_a64_pp_fold_bm(Ins, I1, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP)))) of
                true -> xa_be_a64_pp_fold_bm(Ins, I1, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP);
                false -> case (((Op =:= ubfm) orelse (Op =:= sbfm)) andalso
                    (not al_null(xa_be_a64_pp_fold_shift(Ins, I1, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP)))) of
                    true -> xa_be_a64_pp_fold_shift(Ins, I1, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP);
                    false -> case ((Op =:= mul) andalso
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
                            )))) of
                        true -> D = al_nth(1, Ins),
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
                        end;
                        false -> case ((Op =:= 'tst-bm') andalso
                            (al_nth(3, Ins) =:= 0) andalso
                            (al_nth(1, Ins) < 31) andalso
                            (al_car(I1) =:= bcond) andalso
                            ((al_nth(1, I1) =:= "eq") orelse (al_nth(1, I1) =:= "e") orelse (al_nth(1, I1) =:= "ne")) andalso
                            (not (FlagM =:= nil orelse FlagM =:= [])) andalso
                            al_truthy(xa_be_a64_peep_flags_dead_both_p(Tail, al_nth(2, I1), FlagM))) of
                            true -> Bit = (al_wrap((64 - al_nth(2, Ins))) band 63),
                            al_cons([
    case (al_nth(1, I1) =:= "ne") of
        true -> tbnz;
        false -> tbz
    end,
    al_nth(1, Ins),
    Bit,
    al_nth(2, I1)
], Tail);
                            false -> case ((al_car(I1) =:= 'mov-rr') andalso
                                al_truthy(xa_be_a64_pp_retgt_ok_op_p(Op)) andalso
                                (al_nth(1, Ins) < 29) andalso
                                (al_nth(1, I1) < 29) andalso
                                (al_nth(2, I1) =:= al_nth(1, Ins)) andalso
                                (not (al_nth(1, I1) =:= al_nth(1, Ins))) andalso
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
                                true -> al_cons([Op | al_cons(al_nth(1, I1), al_cdr(al_cdr(Ins)))], Tail);
                                false -> case ((Op =:= 'mov-rr') andalso
                                    (al_nth(1, Ins) < 29) andalso
                                    (al_nth(2, Ins) < 29) andalso
                                    (not (al_nth(1, Ins) =:= al_nth(2, Ins))) andalso
                                    (not al_null(xa_be_a64_pp_fold_mov_ldrx(
                                        al_nth(1, Ins),
                                        al_nth(2, Ins),
                                        I1,
                                        Tail,
                                        LblM,
                                        LinM,
                                        CallUseM,
                                        SingleRetP,
                                        RawMvP
                                    )))) of
                                    true -> xa_be_a64_pp_fold_mov_ldrx(
                                        al_nth(1, Ins),
                                        al_nth(2, Ins),
                                        I1,
                                        Tail,
                                        LblM,
                                        LinM,
                                        CallUseM,
                                        SingleRetP,
                                        RawMvP
                                    );
                                    false -> xa_be_a64_pp_ext_rule_w2(Ins, I1, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Try non-adjacent `cset r cc; <1..3 non-flag ops>; cmp-i r 0; csel` fold, returning `(out-xs . tail)` or nil.
xa_be_a64_pp_try_cset_gap(Ins, R1, LblM, LinM, FlagM, CallUseM, SingleRetP, RawMvP) ->
    case ((al_car(Ins) =:= cset) andalso
        (al_nth(1, Ins) < 29) andalso
        (xa_be_a64_cc_code(al_nth(2, Ins)) < 14)) of
        true ->
            xa_be_a64_pp_fold_cset_gap(
                al_nth(1, Ins),
                al_nth(2, Ins),
                R1,
                nil,
                3,
                LblM,
                LinM,
                FlagM,
                CallUseM,
                SingleRetP,
                RawMvP
            );
        false -> nil
    end.

%% Remove every entry `(k -> expr)` in `vm` where `k` or `expr`'s source reg is overwritten by bitmask `dm`.
% local
xa_be_a64_vcse_kill(Ks, Dm, Vm) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Vm;
        false ->
            K = al_car(Ks),
            E = maps:get(K, Vm, nil),
            Hit = case (not ((Dm band al_wrap((1 bsl (K band 63)))) =:= 0)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (is_list(E) andalso E =/= []) of
                        true ->
                            begin
                                T0 = al_car(E),
                                (((T0 =:= 'add-i') orelse (T0 =:= 'sub-i') orelse (T0 =:= sbfm) orelse (T0 =:= ubfm)) andalso
                                    (not ((Dm band al_wrap((1 bsl (al_nth(1, E) band 63)))) =:= 0)))
                            end;
                        false -> nil
                    end
            end,
            xa_be_a64_vcse_kill(
                al_cdr(Ks),
                Dm,
                case al_truthy(Hit) of
                    true -> maps:remove(K, Vm);
                    false -> Vm
                end
            )
    end.

%% Extract trackable pure value-number expression `(tag ...)` for GPR def `ins`, or nil.
% local
xa_be_a64_vcse_expr(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i' -> case ((al_nth(1, Ins) < 29) andalso
            (al_nth(2, Ins) < 29) andalso
            (not (al_nth(1, Ins) =:= al_nth(2, Ins)))) of
            true -> [Op, al_nth(2, Ins), al_nth(3, Ins)];
            false -> nil
        end;
        AlCase_2 when AlCase_2 =:= movz; AlCase_2 =:= movn -> case (al_nth(1, Ins) < 29) of
            true -> [Op, al_nth(2, Ins), al_nth(3, Ins)];
            false -> nil
        end;
        AlCase_3 when AlCase_3 =:= 'orr-bm'; AlCase_3 =:= 'orr-bm0' -> case ((al_nth(1, Ins) < 29) andalso (al_nth(2, Ins) =:= 31)) of
            true -> [Op, al_nth(3, Ins), al_nth(4, Ins)];
            false -> nil
        end;
        AlCase_4 when AlCase_4 =:= sbfm; AlCase_4 =:= ubfm -> case ((al_nth(1, Ins) < 29) andalso
            (al_nth(2, Ins) < 29) andalso
            (not (al_nth(1, Ins) =:= al_nth(2, Ins)))) of
            true -> [Op, al_nth(2, Ins), al_nth(3, Ins), al_nth(4, Ins)];
            false -> nil
        end;
        _ -> nil
    end.

%% Fold `and-r`/`orr-r`/`eor-r`/`tst-r` when one operand is tracked in `vm` as an `orr-bm`/`orr-bm0` bitmask constant.
% local
xa_be_a64_vcse_bm_fold(Ins, Vm) ->
    Op = al_car(Ins),
    case (((Op =:= 'and-r') orelse (Op =:= 'orr-r') orelse (Op =:= 'eor-r')) andalso
        (al_nth(1, Ins) < 31) andalso
        (al_nth(2, Ins) < 31) andalso
        (al_nth(3, Ins) < 31)) of
        true -> D = al_nth(1, Ins),
        A = al_nth(2, Ins),
        B = al_nth(3, Ins),
        Eb = case maps:is_key(B, Vm) of
            true -> maps:get(B, Vm, nil);
            false -> nil
        end,
        Ea = case (((Eb =:= nil orelse Eb =:= []) orelse
                (not ((al_car(Eb) =:= 'orr-bm') orelse (al_car(Eb) =:= 'orr-bm0')))) andalso
            maps:is_key(A, Vm)) of
            true -> maps:get(A, Vm, nil);
            false -> nil
        end,
        UseB = ((is_list(Eb) andalso Eb =/= []) andalso
            ((al_car(Eb) =:= 'orr-bm') orelse (al_car(Eb) =:= 'orr-bm0')) andalso
            (not (A =:= B))),
        UseA = ((not al_truthy(UseB)) andalso
            (is_list(Ea) andalso Ea =/= []) andalso
            ((al_car(Ea) =:= 'orr-bm') orelse (al_car(Ea) =:= 'orr-bm0')) andalso
            (not (A =:= B))),
        case al_truthy(UseB) of
            true -> Bm0 = (al_car(Eb) =:= 'orr-bm0'),
            [
                case Op of
                    'and-r' -> case al_truthy(Bm0) of
                        true -> 'and-bm0';
                        false -> 'and-bm'
                    end;
                    'orr-r' -> case al_truthy(Bm0) of
                        true -> 'orr-bm0';
                        false -> 'orr-bm'
                    end;
                    _ -> case al_truthy(Bm0) of
                        true -> 'eor-bm0';
                        false -> 'eor-bm'
                    end
                end,
                D,
                A,
                al_nth(1, Eb),
                al_nth(2, Eb)
            ];
            false -> case al_truthy(UseA) of
                true -> Bm0_1 = (al_car(Ea) =:= 'orr-bm0'),
                [
                    case Op of
                        'and-r' -> case al_truthy(Bm0_1) of
                            true -> 'and-bm0';
                            false -> 'and-bm'
                        end;
                        'orr-r' -> case al_truthy(Bm0_1) of
                            true -> 'orr-bm0';
                            false -> 'orr-bm'
                        end;
                        _ -> case al_truthy(Bm0_1) of
                            true -> 'eor-bm0';
                            false -> 'eor-bm'
                        end
                    end,
                    D,
                    B,
                    al_nth(1, Ea),
                    al_nth(2, Ea)
                ];
                false -> nil
            end
        end;
        false -> case ((Op =:= 'tst-r') andalso (al_nth(1, Ins) < 31) andalso (al_nth(2, Ins) < 31)) of
            true -> A_1 = al_nth(1, Ins),
            B_1 = al_nth(2, Ins),
            Eb_1 = case maps:is_key(B_1, Vm) of
                true -> maps:get(B_1, Vm, nil);
                false -> nil
            end,
            Ea_1 = case (((Eb_1 =:= nil orelse Eb_1 =:= []) orelse
                    (not ((al_car(Eb_1) =:= 'orr-bm') orelse (al_car(Eb_1) =:= 'orr-bm0')))) andalso
                maps:is_key(A_1, Vm)) of
                true -> maps:get(A_1, Vm, nil);
                false -> nil
            end,
            case ((is_list(Eb_1) andalso Eb_1 =/= []) andalso
                ((al_car(Eb_1) =:= 'orr-bm') orelse (al_car(Eb_1) =:= 'orr-bm0')) andalso
                (not (A_1 =:= B_1))) of
                true -> [
                    case (al_car(Eb_1) =:= 'orr-bm0') of
                        true -> 'tst-bm0';
                        false -> 'tst-bm'
                    end,
                    A_1,
                    al_nth(1, Eb_1),
                    al_nth(2, Eb_1)
                ];
                false -> case ((is_list(Ea_1) andalso Ea_1 =/= []) andalso
                    ((al_car(Ea_1) =:= 'orr-bm') orelse (al_car(Ea_1) =:= 'orr-bm0')) andalso
                    (not (A_1 =:= B_1))) of
                    true -> [
                        case (al_car(Ea_1) =:= 'orr-bm0') of
                            true -> 'tst-bm0';
                            false -> 'tst-bm'
                        end,
                        B_1,
                        al_nth(1, Ea_1),
                        al_nth(2, Ea_1)
                    ];
                    false -> nil
                end
            end;
            false -> nil
        end
    end.

%% Intersect two available-expression maps (`'top` is the lattice identity element).
% local
xa_be_a64_acse_meet_keys(Ks, M1, M2, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            V = maps:get(K, M1, nil),
            xa_be_a64_acse_meet_keys(
                al_cdr(Ks),
                M1,
                M2,
                case (maps:is_key(K, M2) andalso (maps:get(K, M2, nil) =:= V)) of
                    true -> al_put(Acc, K, V);
                    false -> Acc
                end
            )
    end.

%% Lattice meet `m1 ^ m2` for forward available-expression dataflow.
% local
xa_be_a64_acse_meet(M1, M2) ->
    case (M1 =:= top) of
        true -> M2;
        false -> case (M2 =:= top) of
            true -> M1;
            false -> case ((al_len(M1) =:= 0) orelse (al_len(M2) =:= 0)) of
                true -> #{};
                false -> xa_be_a64_acse_meet_keys(maps:keys(M1), M1, M2, #{})
            end
        end
    end.

%% True when two available-expression maps have identical key/value bindings.
% local
xa_be_a64_acse_eq_keys(Ks, M1, M2) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (maps:is_key(al_car(Ks), M2) andalso
            (maps:get(al_car(Ks), M1, nil) =:= maps:get(al_car(Ks), M2, nil))) of
            true -> xa_be_a64_acse_eq_keys(al_cdr(Ks), M1, M2);
            false -> nil
        end
    end.

%% Compare two available-expression states (`'top` or map) for fixpoint convergence.
% local
xa_be_a64_acse_state_eq_p(A, B) ->
    case (A =:= B) of
        true -> true;
        false -> case ((A =:= top) orelse (B =:= top)) of
            true -> nil;
            false -> case (not (al_len(A) =:= al_len(B))) of
                true -> nil;
                false -> xa_be_a64_acse_eq_keys(maps:keys(A), A, B)
            end
        end
    end.

%% Split AArch64 IR list `xs` into basic blocks `(vec-of (list insns-list succ-lbls ft-p))` + `lbl -> bid` map, or nil if `br`.
% local
% -spec xa_be_a64_acse_split(any(), integer(), any(), any(), any()) -> any().
xa_be_a64_acse_split(Xs, Bid, CurRev, LblM, BlksRev) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            All = case (is_list(CurRev) andalso CurRev =/= []) of
                true -> al_cons([lists:reverse(CurRev), nil, nil], BlksRev);
                false -> BlksRev
            end,
            al_cons(xa_air_list_to_vec(lists:reverse(All)), LblM);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (Op =:= br) of
                true -> nil;
                false -> case (Op =:= lbl) of
                    true -> case (CurRev =:= nil orelse CurRev =:= []) of
                        true -> xa_be_a64_acse_split(R1, Bid, [Ins], al_put(LblM, al_car(al_cdr(Ins)), Bid), BlksRev);
                        false ->
                            Nb = al_wrap((Bid + 1)),
                            xa_be_a64_acse_split(
                                R1,
                                Nb,
                                [Ins],
                                al_put(LblM, al_car(al_cdr(Ins)), Nb),
                                al_cons([lists:reverse(CurRev), nil, true], BlksRev)
                            )
                    end;
                    false -> case ((Op =:= b) orelse (Op =:= 'b-far')) of
                        true -> xa_be_a64_acse_split(
                            R1,
                            al_wrap((Bid + 1)),
                            nil,
                            LblM,
                            al_cons([lists:reverse(al_cons(Ins, CurRev)), [al_car(al_cdr(Ins))], nil], BlksRev)
                        );
                        false -> case ((Op =:= ret) orelse (Op =:= brk)) of
                            true -> xa_be_a64_acse_split(
                                R1,
                                al_wrap((Bid + 1)),
                                nil,
                                LblM,
                                al_cons([lists:reverse(al_cons(Ins, CurRev)), nil, nil], BlksRev)
                            );
                            false -> case al_truthy(begin
                                Tgt = xa_be_a64_lh_jmp_tgt(Ins),
                                (not (Tgt =:= nil orelse Tgt =:= []))
                            end) of
                                true -> xa_be_a64_acse_split(
                                    R1,
                                    al_wrap((Bid + 1)),
                                    nil,
                                    LblM,
                                    al_cons([lists:reverse(al_cons(Ins, CurRev)), [xa_be_a64_lh_jmp_tgt(Ins)], true], BlksRev)
                                );
                                false -> xa_be_a64_acse_split(R1, Bid, al_cons(Ins, CurRev), LblM, BlksRev)
                            end
                        end
                    end
                end
            end
    end.

%% Transfer one basic block's instruction list `insns` through available-expression map `vm`, returning `out-vm`.
% local
xa_be_a64_acse_xfer(Insns, Vm) ->
    case (Insns =:= nil orelse Insns =:= []) of
        true -> Vm;
        false ->
            Ins = al_car(Insns),
            Op = al_car(Ins),
            R1 = al_cdr(Insns),
            case ((Op =:= bl) orelse (Op =:= blr) orelse (Op =:= svc)) of
                true -> xa_be_a64_acse_xfer(R1, #{});
                false -> case al_truthy(begin
                    E = xa_be_a64_vcse_expr(Ins),
                    (not (E =:= nil orelse E =:= []))
                end) of
                    true -> E_1 = xa_be_a64_vcse_expr(Ins),
                    D = al_nth(1, Ins),
                    case (maps:is_key(D, Vm) andalso (maps:get(D, Vm, nil) =:= E_1)) of
                        true -> xa_be_a64_acse_xfer(R1, Vm);
                        false ->
                            xa_be_a64_acse_xfer(
                                R1,
                                al_put(xa_be_a64_vcse_kill(maps:keys(Vm), al_wrap((1 bsl (D band 63))), Vm), D, E_1)
                            )
                    end;
                    false -> Ud = xa_be_a64_peep_live_ud(Ins, 0, 0, nil),
                    Dm0 = (Ud bsr 29),
                    Dm = case ((Op =:= movk) andalso (al_nth(1, Ins) < 29)) of
                        true -> (Dm0 bor al_wrap((1 bsl (al_nth(1, Ins) band 63))));
                        false -> Dm0
                    end,
                    Vm1 = case (Ud =:= 536870911) of
                        true -> #{};
                        false -> case (Dm =:= 0) of
                            true -> Vm;
                            false -> xa_be_a64_vcse_kill(maps:keys(Vm), Dm, Vm)
                        end
                    end,
                    xa_be_a64_acse_xfer(R1, Vm1)
                end
            end
    end.

%% Propagate `out-vm` across a basic-block boundary into `tbid`, stripping `x16`/`x17` (AArch64 veneer/A-CSP discipline).
% local
% -spec xa_be_a64_acse_prop_edge(integer(), integer(), any(), any(), any()) -> any().
xa_be_a64_acse_prop_edge(Tbid, Nb, OutVm, InM, Chg) ->
    case ((Tbid < 0) orelse (Tbid >= Nb)) of
        true -> al_cons(Chg, InM);
        false ->
            SafeVm = case (al_len(OutVm) =:= 0) of
                true -> OutVm;
                false -> xa_be_a64_vcse_kill(maps:keys(OutVm), 196608, OutVm)
            end,
            Old = case maps:is_key(Tbid, InM) of
                true -> maps:get(Tbid, InM, nil);
                false -> top
            end,
            Nw = xa_be_a64_acse_meet(Old, SafeVm),
            case al_truthy(xa_be_a64_acse_state_eq_p(Old, Nw)) of
                true -> al_cons(Chg, InM);
                false -> al_cons(true, al_put(InM, Tbid, Nw))
            end
    end.

%% One forward sweep of Kildall available-expression dataflow over `bvec[0..nb)`.
% local
% -spec xa_be_a64_acse_sweep(any(), integer(), integer(), any(), any(), any()) -> any().
xa_be_a64_acse_sweep(Bvec, I, Nb, LblM, InM, Chg) ->
    case (I >= Nb) of
        true -> al_cons(Chg, InM);
        false ->
            St = case maps:is_key(I, InM) of
                true -> maps:get(I, InM, nil);
                false -> top
            end,
            case (St =:= top) of
                true -> xa_be_a64_acse_sweep(Bvec, al_wrap((I + 1)), Nb, LblM, InM, Chg);
                false ->
                    Blk = al_at(Bvec, I),
                    OutVm = xa_be_a64_acse_xfer(al_nth(0, Blk), St),
                    Succs = al_nth(1, Blk),
                    FtP = al_nth(2, Blk),
                    R1 = case ((is_list(Succs) andalso Succs =/= []) andalso maps:is_key(al_car(Succs), LblM)) of
                        true -> xa_be_a64_acse_prop_edge(maps:get(al_car(Succs), LblM, nil), Nb, OutVm, InM, Chg);
                        false -> al_cons(Chg, InM)
                    end,
                    R2 = case al_truthy(FtP) of
                        true -> xa_be_a64_acse_prop_edge(al_wrap((I + 1)), Nb, OutVm, al_cdr(R1), al_car(R1));
                        false -> R1
                    end,
                    xa_be_a64_acse_sweep(Bvec, al_wrap((I + 1)), Nb, LblM, al_cdr(R2), al_car(R2))
            end
    end.

%% Iterate available-expression dataflow to exact fixpoint (`<= rem` sweeps), returning `in-m` or nil if unconverged.
% local
% -spec xa_be_a64_acse_solve(any(), integer(), any(), any(), integer()) -> any().
xa_be_a64_acse_solve(Bvec, Nb, LblM, InM, Rem) ->
    case (Rem =< 0) of
        true -> nil;
        false ->
            R = xa_be_a64_acse_sweep(Bvec, 0, Nb, LblM, InM, nil),
            case (not al_truthy(al_car(R))) of
                true -> al_cdr(R);
                false -> xa_be_a64_acse_solve(Bvec, Nb, LblM, al_cdr(R), al_wrap((Rem - 1)))
            end
    end.

%% Rewrite one basic block using converged entry available-expression map `vm`, appending reversed output onto `acc`.
% local
xa_be_a64_acse_rw_blk(Insns, Vm, Acc) ->
    case (Insns =:= nil orelse Insns =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Insns),
            Op = al_car(Ins),
            R1 = al_cdr(Insns),
            case ((Op =:= bl) orelse (Op =:= blr) orelse (Op =:= svc)) of
                true -> xa_be_a64_acse_rw_blk(R1, #{}, al_cons(Ins, Acc));
                false -> case al_truthy(begin
                    E = xa_be_a64_vcse_expr(Ins),
                    (not (E =:= nil orelse E =:= []))
                end) of
                    true -> E_1 = xa_be_a64_vcse_expr(Ins),
                    D = al_nth(1, Ins),
                    case (maps:is_key(D, Vm) andalso (maps:get(D, Vm, nil) =:= E_1)) of
                        true -> xa_be_a64_acse_rw_blk(R1, Vm, Acc);
                        false ->
                            xa_be_a64_acse_rw_blk(
                                R1,
                                al_put(xa_be_a64_vcse_kill(maps:keys(Vm), al_wrap((1 bsl (D band 63))), Vm), D, E_1),
                                al_cons(Ins, Acc)
                            )
                    end;
                    false -> case al_truthy(begin
                        Bf = xa_be_a64_vcse_bm_fold(Ins, Vm),
                        (not (Bf =:= nil orelse Bf =:= []))
                    end) of
                        true -> Bf_1 = xa_be_a64_vcse_bm_fold(Ins, Vm),
                        Dm = (xa_be_a64_peep_live_ud(Bf_1, 0, 0, nil) bsr 29),
                        Vm1 = case (Dm =:= 0) of
                            true -> Vm;
                            false -> xa_be_a64_vcse_kill(maps:keys(Vm), Dm, Vm)
                        end,
                        xa_be_a64_acse_rw_blk(R1, Vm1, al_cons(Bf_1, Acc));
                        false -> Ud = xa_be_a64_peep_live_ud(Ins, 0, 0, nil),
                        Dm0 = (Ud bsr 29),
                        Dm_1 = case ((Op =:= movk) andalso (al_nth(1, Ins) < 29)) of
                            true -> (Dm0 bor al_wrap((1 bsl (al_nth(1, Ins) band 63))));
                            false -> Dm0
                        end,
                        Vm1_1 = case (Ud =:= 536870911) of
                            true -> #{};
                            false -> case (Dm_1 =:= 0) of
                                true -> Vm;
                                false -> xa_be_a64_vcse_kill(maps:keys(Vm), Dm_1, Vm)
                            end
                        end,
                        xa_be_a64_acse_rw_blk(R1, Vm1_1, al_cons(Ins, Acc))
                    end
                end
            end
    end.

%% Emit rewritten IR across all blocks `bvec[0..nb)` using converged `in-m`.
% local
% -spec xa_be_a64_acse_rw_all(any(), integer(), integer(), any(), any()) -> any().
xa_be_a64_acse_rw_all(Bvec, I, Nb, InM, Acc) ->
    case (I >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_at(Bvec, I),
            St = case maps:is_key(I, InM) of
                true -> maps:get(I, InM, nil);
                false -> top
            end,
            Vm = case (St =:= top) of
                true -> #{};
                false -> St
            end,
            xa_be_a64_acse_rw_all(
                Bvec,
                al_wrap((I + 1)),
                Nb,
                InM,
                xa_be_a64_acse_rw_blk(al_nth(0, Blk), Vm, Acc)
            )
    end.

%% Seed `in-m` with empty `(map)` for every local label whose address is taken via `adr-lbl`/`adr-lbl-add` (e.g. catch handlers).
% local
xa_be_a64_acse_seed_adr(Xs, LblM, InM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> InM;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            In1 = case (((Op =:= 'adr-lbl') orelse (Op =:= 'adr-lbl-add')) andalso maps:is_key(al_nth(2, Ins), LblM)) of
                true -> al_put(InM, maps:get(al_nth(2, Ins), LblM, nil), #{});
                false -> InM
            end,
            xa_be_a64_acse_seed_adr(al_cdr(Xs), LblM, In1)
    end.

%% CFG-wide Kildall available-expression CSE (`add-i`/`sub-i`/`movz`/`orr-bm`/`sbfm`/`ubfm`) + bitmask immediate folding.
%% Eliminates redundant `add x16, base, #disp` across negative-index cold diamonds and loops, failing closed if unconverged.
xa_be_a64_pp_val_cse(Xs) ->
    Sp = xa_be_a64_acse_split(Xs, 0, nil, #{}, nil),
    case (Sp =:= nil orelse Sp =:= []) of
        true -> Xs;
        false ->
            Bvec = al_car(Sp),
            LblM = al_cdr(Sp),
            Nb = al_len(Bvec),
            case ((Nb =:= 0) orelse (Nb > 800)) of
                true -> Xs;
                false ->
                    In0 = xa_be_a64_acse_seed_adr(Xs, LblM, al_put(#{}, 0, #{})),
                    InM = xa_be_a64_acse_solve(Bvec, Nb, LblM, In0, 8),
                    case (InM =:= nil orelse InM =:= []) of
                        true -> Xs;
                        false -> xa_be_a64_acse_rw_all(Bvec, 0, Nb, InM, nil)
                    end
            end
    end.

%% Collect referenced branch/address-target labels into a map, or return `nil` if indirect `br` exists.
% local
xa_be_a64_pp_ref_lbls(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= br) of
                true -> nil;
                false ->
                    Tgt = case Op of
                        AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far' -> al_car(al_cdr(Ins));
                        AlCase_2 when AlCase_2 =:= 'adr-lbl'; AlCase_2 =:= 'adr-lbl-add'; AlCase_2 =:= 'adr-ldr-x' -> al_nth(2, Ins);
                        'adr-str-x' -> al_nth(3, Ins);
                        _ -> xa_be_a64_lh_jmp_tgt(Ins)
                    end,
                    xa_be_a64_pp_ref_lbls(
                        al_cdr(Xs),
                        case (Tgt =:= nil orelse Tgt =:= []) of
                            true -> M;
                            false -> al_put(M, Tgt, true)
                        end
                    )
            end
    end.

%% Remove all `[x29, off] -> reg` entries whose mapped reg is in bitmask `def-m`.
% local
xa_be_a64_fp_kill_mask(Ks, DefM, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> case al_truthy(begin
            R = maps:get(al_car(Ks), M, nil),
            (is_number(R) andalso (not ((DefM band al_wrap((1 bsl (R band 63)))) =:= 0)))
        end) of
            true -> xa_be_a64_fp_kill_mask(al_cdr(Ks), DefM, maps:remove(al_car(Ks), M));
            false -> xa_be_a64_fp_kill_mask(al_cdr(Ks), DefM, M)
        end
    end.

%% Intra-block `[x29, off]` spill/root slot reload forwarding across conditional branches and unreferenced labels (`safe-min <= off < -8`).
% local
xa_be_a64_pp_fwd_fp_loop(Xs, Refl, SafeMin, Fm, Acc, Chg) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case al_truthy(Chg) of
                true -> lists:reverse(Acc);
                false -> nil
            end;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= lbl) andalso
                (not (Refl =:= nil orelse Refl =:= [])) andalso
                (not maps:is_key(al_car(al_cdr(Ins)), Refl))) of
                true -> xa_be_a64_pp_fwd_fp_loop(R1, Refl, SafeMin, Fm, al_cons(Ins, Acc), Chg);
                false -> case ((Op =:= lbl) orelse
                    (Op =:= bl) orelse
                    (Op =:= blr) orelse
                    (Op =:= svc) orelse
                    (Op =:= b) orelse
                    (Op =:= 'b-far') orelse
                    (Op =:= ret) orelse
                    (Op =:= br) orelse
                    (Op =:= brk)) of
                    true -> xa_be_a64_pp_fwd_fp_loop(R1, Refl, SafeMin, #{}, al_cons(Ins, Acc), Chg);
                    false -> case (((Op =:= 'ldur-x') orelse (Op =:= 'ldr-x')) andalso
                        (al_nth(2, Ins) =:= 29) andalso
                        (al_nth(3, Ins) >= SafeMin) andalso
                        (al_nth(3, Ins) < -8) andalso
                        (al_nth(1, Ins) < 29)) of
                        true -> Rd = al_nth(1, Ins),
                        Off = al_nth(3, Ins),
                        Hit = case maps:is_key(Off, Fm) of
                            true -> maps:get(Off, Fm, nil);
                            false -> -1
                        end,
                        case (Hit =:= Rd) of
                            true -> xa_be_a64_pp_fwd_fp_loop(R1, Refl, SafeMin, Fm, Acc, true);
                            false -> case (Hit >= 0) of
                                true -> Fm1 = xa_be_a64_fp_kill_mask(maps:keys(Fm), al_wrap((1 bsl (Rd band 63))), Fm),
                                xa_be_a64_pp_fwd_fp_loop(
                                    R1,
                                    Refl,
                                    SafeMin,
                                    al_put(Fm1, Off, Hit),
                                    al_cons(['mov-rr', Rd, Hit], Acc),
                                    true
                                );
                                false -> Fm1_1 = xa_be_a64_fp_kill_mask(maps:keys(Fm), al_wrap((1 bsl (Rd band 63))), Fm),
                                xa_be_a64_pp_fwd_fp_loop(
                                    R1,
                                    Refl,
                                    SafeMin,
                                    case ((Rd =:= 16) orelse (Rd =:= 17)) of
                                        true -> Fm1_1;
                                        false -> al_put(Fm1_1, Off, Rd)
                                    end,
                                    al_cons(Ins, Acc),
                                    Chg
                                )
                            end
                        end;
                        false -> case (((Op =:= 'stur-x') orelse (Op =:= 'str-x')) andalso (al_nth(2, Ins) =:= 29)) of
                            true -> Rv = al_nth(1, Ins),
                            Off_1 = al_nth(3, Ins),
                            Fm1_2 = case (not ((Off_1 band 7) =:= 0)) of
                                true -> #{};
                                false -> maps:remove(Off_1, Fm)
                            end,
                            Fm2 = case (((Off_1 band 7) =:= 0) andalso
                                (Off_1 >= SafeMin) andalso
                                (Off_1 < -8) andalso
                                (Rv < 29) andalso
                                (not (Rv =:= 16)) andalso
                                (not (Rv =:= 17))) of
                                true -> al_put(Fm1_2, Off_1, Rv);
                                false -> Fm1_2
                            end,
                            xa_be_a64_pp_fwd_fp_loop(R1, Refl, SafeMin, Fm2, al_cons(Ins, Acc), Chg);
                            false -> case ((Op =:= 'stp-off') andalso (al_nth(3, Ins) =:= 29)) of
                                true -> Rt1 = al_nth(1, Ins),
                                Rt2 = al_nth(2, Ins),
                                O1 = al_wrap((al_nth(4, Ins) * 8)),
                                O2 = al_wrap((O1 + 8)),
                                Fm1_3 = maps:remove(O2, maps:remove(O1, Fm)),
                                Fm2_1 = case ((O1 >= SafeMin) andalso
                                    (O1 < -8) andalso
                                    (Rt1 < 29) andalso
                                    (not (Rt1 =:= 16)) andalso
                                    (not (Rt1 =:= 17))) of
                                    true -> al_put(Fm1_3, O1, Rt1);
                                    false -> Fm1_3
                                end,
                                Fm3 = case ((O2 >= SafeMin) andalso
                                    (O2 < -8) andalso
                                    (Rt2 < 29) andalso
                                    (not (Rt2 =:= 16)) andalso
                                    (not (Rt2 =:= 17))) of
                                    true -> al_put(Fm2_1, O2, Rt2);
                                    false -> Fm2_1
                                end,
                                xa_be_a64_pp_fwd_fp_loop(R1, Refl, SafeMin, Fm3, al_cons(Ins, Acc), Chg);
                                false -> case ((Op =:= 'ldp-off') andalso (al_nth(3, Ins) =:= 29)) of
                                    true -> Rt1_1 = al_nth(1, Ins),
                                    Rt2_1 = al_nth(2, Ins),
                                    O1_1 = al_wrap((al_nth(4, Ins) * 8)),
                                    O2_1 = al_wrap((O1_1 + 8)),
                                    Dm = (case (Rt1_1 < 29) of
    true -> al_wrap((1 bsl (Rt1_1 band 63)));
    false -> 0
end bor case (Rt2_1 < 29) of
    true -> al_wrap((1 bsl (Rt2_1 band 63)));
    false -> 0
end),
                                    Fm1_4 = case ((Rt1_1 =:= 29) orelse (Rt2_1 =:= 29)) of
                                        true -> #{};
                                        false -> xa_be_a64_fp_kill_mask(maps:keys(Fm), Dm, Fm)
                                    end,
                                    Fm2_2 = case ((O1_1 >= SafeMin) andalso
                                        (O1_1 < -8) andalso
                                        (Rt1_1 < 29) andalso
                                        (not (Rt1_1 =:= 16)) andalso
                                        (not (Rt1_1 =:= 17))) of
                                        true -> al_put(Fm1_4, O1_1, Rt1_1);
                                        false -> Fm1_4
                                    end,
                                    Fm3_1 = case ((O2_1 >= SafeMin) andalso
                                        (O2_1 < -8) andalso
                                        (Rt2_1 < 29) andalso
                                        (not (Rt2_1 =:= 16)) andalso
                                        (not (Rt2_1 =:= 17))) of
                                        true -> al_put(Fm2_2, O2_1, Rt2_1);
                                        false -> Fm2_2
                                    end,
                                    xa_be_a64_pp_fwd_fp_loop(R1, Refl, SafeMin, Fm3_1, al_cons(Ins, Acc), Chg);
                                    false -> case ((al_truthy(case Op of
                                                AlCase_1 when AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'str-rh'; AlCase_1 =:= 'str-rb'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'str-rs'; AlCase_1 =:= 'str-rq'; AlCase_1 =:= 'stlr-x'; AlCase_1 =:= 'stlr-w'; AlCase_1 =:= 'stlr-h'; AlCase_1 =:= 'stlr-b' -> true;
                                                _ -> nil
                                            end) andalso
                                            ((al_nth(2, Ins) =:= 29) orelse (al_nth(2, Ins) =:= 31))) orelse
                                        (al_truthy(case Op of
                                                AlCase_2 when AlCase_2 =:= 'stp-off'; AlCase_2 =:= 'stp-d-off'; AlCase_2 =:= 'stp-q-off'; AlCase_2 =:= 'stp-pre'; AlCase_2 =:= 'ldp-post' -> true;
                                                _ -> nil
                                            end) andalso
                                            ((al_nth(3, Ins) =:= 29) orelse (al_nth(3, Ins) =:= 31))) orelse
                                        al_truthy(case Op of
                                            AlCase_3 when AlCase_3 =:= 'stlxr-x'; AlCase_3 =:= 'stlxr-w'; AlCase_3 =:= 'stlxr-h'; AlCase_3 =:= 'stlxr-b'; AlCase_3 =:= 'casal-x'; AlCase_3 =:= 'casal-w'; AlCase_3 =:= 'casal-h'; AlCase_3 =:= 'casal-b'; AlCase_3 =:= 'ldaddal-x'; AlCase_3 =:= 'ldaddal-w'; AlCase_3 =:= 'ldaddal-h'; AlCase_3 =:= 'ldaddal-b'; AlCase_3 =:= 'swpal-x'; AlCase_3 =:= 'swpal-w'; AlCase_3 =:= 'swpal-h'; AlCase_3 =:= 'swpal-b'; AlCase_3 =:= 'ldsetal-x'; AlCase_3 =:= 'ldsetal-w'; AlCase_3 =:= 'ldclral-x'; AlCase_3 =:= 'ldclral-w'; AlCase_3 =:= 'adr-str-x' -> true;
                                            _ -> nil
                                        end)) of
                                        true -> xa_be_a64_pp_fwd_fp_loop(R1, Refl, SafeMin, #{}, al_cons(Ins, Acc), Chg);
                                        false -> Ud = xa_be_a64_peep_live_ud(Ins, 0, 0, nil),
                                        Dm0 = (Ud bsr 29),
                                        Dm_1 = case ((Op =:= movk) andalso (al_nth(1, Ins) < 29)) of
                                            true -> (Dm0 bor al_wrap((1 bsl (al_nth(1, Ins) band 63))));
                                            false -> Dm0
                                        end,
                                        Fm1_5 = case (Ud =:= 536870911) of
                                            true -> #{};
                                            false -> case (((Op =:= movk) orelse al_truthy(xa_be_a64_peep_single_gpr_def_p(Op))) andalso
                                                (al_nth(1, Ins) =:= 29)) of
                                                true -> #{};
                                                false -> case (Dm_1 =:= 0) of
                                                    true -> Fm;
                                                    false -> xa_be_a64_fp_kill_mask(maps:keys(Fm), Dm_1, Fm)
                                                end
                                            end
                                        end,
                                        xa_be_a64_pp_fwd_fp_loop(R1, Refl, SafeMin, Fm1_5, al_cons(Ins, Acc), Chg)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Run intra-block `[x29, off]` frame reload forwarding when `safe-min < -8` (returns `xs` eq-identical if unchanged).
xa_be_a64_pp_fwd_fp_reloads(Xs, SafeMin) ->
    case (SafeMin >= -8) of
        true -> Xs;
        false ->
            R = xa_be_a64_pp_fwd_fp_loop(Xs, xa_be_a64_pp_ref_lbls(Xs, #{}), SafeMin, #{}, nil, nil),
            case (R =:= nil orelse R =:= []) of
                true -> Xs;
                false -> R
            end
    end.

%% True when `op` is an AArch64 register-offset load or store `(op rt rn rm sbit)`.
xa_be_a64_lh_regoff_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'ldr-rh'; AlCase_1 =:= 'ldrsh-rx'; AlCase_1 =:= 'ldr-rb'; AlCase_1 =:= 'ldrsb-rx'; AlCase_1 =:= 'ldr-rd'; AlCase_1 =:= 'ldr-rs'; AlCase_1 =:= 'ldr-rq'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'str-rh'; AlCase_1 =:= 'str-rb'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'str-rs'; AlCase_1 =:= 'str-rq' -> true;
        _ -> nil
    end.

%% True when `op` is a register-offset store (reads `rt` as well as `rn` and `rm`).
xa_be_a64_lh_regoff_st_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'str-rh'; AlCase_1 =:= 'str-rb'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'str-rs'; AlCase_1 =:= 'str-rq' -> true;
        _ -> nil
    end.

%% Local jump target of any direct branch (`b`/`b-far` and every conditional or `-far` form), or nil.
%% Unlike `xa-be-a64-peep-br-tgt`, unconditional jumps count, so a cold path re-entering a loop is seen.
xa_be_a64_lh_jmp_tgt(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far' -> al_car(al_cdr(Ins));
        AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= 'cbnz-far' -> al_nth(2, Ins);
        AlCase_3 when AlCase_3 =:= tbz; AlCase_3 =:= tbnz; AlCase_3 =:= 'tbz-far'; AlCase_3 =:= 'tbnz-far' -> al_nth(3, Ins);
        _ -> nil
    end.

%% Index labels (`lbl -> idx`) and jump target counts (`lbl -> count`) across IR vector `v`.
% local
% -spec xa_be_a64_lh_index(any(), integer(), integer(), any(), any()) -> any().
xa_be_a64_lh_index(V, I, N, Lpos, Jcnt) ->
    case (I >= N) of
        true -> al_cons(Lpos, Jcnt);
        false ->
            Ins = al_at(V, I),
            Op = al_car(Ins),
            case (Op =:= lbl) of
                true -> xa_be_a64_lh_index(V, al_wrap((I + 1)), N, al_put(Lpos, al_car(al_cdr(Ins)), I), Jcnt);
                false -> Tgt = xa_be_a64_lh_jmp_tgt(Ins),
                case (not (Tgt =:= nil orelse Tgt =:= [])) of
                    true ->
                        xa_be_a64_lh_index(
                            V,
                            al_wrap((I + 1)),
                            N,
                            Lpos,
                            al_put(Jcnt, Tgt, al_wrap((case maps:is_key(Tgt, Jcnt) of
                                true -> maps:get(Tgt, Jcnt, nil);
                                false -> 0
                            end + 1)))
                        );
                    false -> xa_be_a64_lh_index(V, al_wrap((I + 1)), N, Lpos, Jcnt)
                end
            end
    end.

%% Find the last backedge index `j > h` targeting `lbl`, or -1.
% local
% -spec xa_be_a64_lh_last_be(any(), integer(), integer(), any(), integer()) -> any().
xa_be_a64_lh_last_be(V, I, N, Lbl, Best) ->
    case (I >= N) of
        true -> Best;
        false ->
            Tgt = xa_be_a64_lh_jmp_tgt(al_at(V, I)),
            xa_be_a64_lh_last_be(
                V,
                al_wrap((I + 1)),
                N,
                Lbl,
                case (Tgt =:= Lbl) of
                    true -> I;
                    false -> Best
                end
            )
    end.

%% Return live-in GPR bitmask at label `lbl` using `lbl-m` and `lin-m` (dense `i64-vec` or map), failing closed to all-live.
xa_be_a64_lh_live_at(Lbl, LblM, LinM) ->
    case (not maps:is_key(Lbl, LblM)) of
        true -> 536870911;
        false ->
            Bid = maps:get(Lbl, LblM, nil),
            case (not is_map(LinM)) of
                true -> case ((Bid >= 0) andalso (Bid < al_len(LinM))) of
                    true -> al_at(LinM, Bid);
                    false -> 536870911
                end;
                false -> case maps:is_key(Bid, LinM) of
                    true -> maps:get(Bid, LinM, nil);
                    false -> 536870911
                end
            end
    end.

%% Public entry to `xa-be-a64-lh-index` for cold-diamond segment base hoisting.
xa_be_a64_lh_index_pub(V, I, N, Lpos, Jcnt) ->
    xa_be_a64_lh_index(V, I, N, Lpos, Jcnt).

%% Scan natural loop slice `v[h..be]`: verify call-free, single-entry (or pure cold diamonds), collect `(def-m touch-m exit-live cands)`.
% local
% -spec xa_be_a64_lh_scan_loop(any(), integer(), integer(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), integer(), integer(), any(), any(), any()) -> any().
xa_be_a64_lh_scan_loop(V, I, H, Be, N, Lpos, Jcnt, Jsrc, LblM, LinM, CallUseM, SingleRetP, RawMvP, DefM, TchM, ExM, InJcnt, Llist, Cands) ->
    case (I > Be) of
        true ->
            case (not (is_list(Cands) andalso Cands =/= [])) of
                true -> nil;
                false -> case al_truthy(xa_be_a64_lh_single_entry_p(Llist, Jcnt, InJcnt)) of
                    true -> [DefM, TchM, ExM, Cands];
                    false -> Cd = xa_be_a64_lh_check_entries(V, Llist, N, H, Be, Jcnt, Jsrc, LblM, LinM, 0, 0, 0),
                    case (Cd =:= nil orelse Cd =:= []) of
                        true -> nil;
                        false ->
                            [
                                (DefM bor al_nth(1, Cd)),
                                (TchM bor (al_nth(0, Cd) bor al_nth(1, Cd))),
                                (ExM bor al_nth(2, Cd)),
                                Cands
                            ]
                    end
                end
            end;
        false ->
            Ins = al_at(V, I),
            Op = al_car(Ins),
            case al_truthy(case Op of
                AlCase_1 when AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= svc; AlCase_1 =:= brk; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-lbl-add'; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= 'adr-str-x'; AlCase_1 =:= 'b-far' -> true;
                _ -> nil
            end) of
                true -> nil;
                false ->
                    Ud = xa_be_a64_peep_live_ud(Ins, 0, 0, nil),
                    U = (Ud band 536870911),
                    D0 = (Ud bsr 29),
                    D = case ((Op =:= movk) andalso (al_nth(1, Ins) < 29)) of
                        true -> (D0 bor al_wrap((1 bsl (al_nth(1, Ins) band 63))));
                        false -> D0
                    end,
                    case (Ud =:= 536870911) of
                        true -> nil;
                        false ->
                            Dm1 = (DefM bor D),
                            Tm1 = (TchM bor (U bor D)),
                            Ll1 = case (Op =:= lbl) of
                                true -> al_cons(al_car(al_cdr(Ins)), Llist);
                                false -> Llist
                            end,
                            Tgt = xa_be_a64_lh_jmp_tgt(Ins),
                            Tpos = case ((not (Tgt =:= nil orelse Tgt =:= [])) andalso maps:is_key(Tgt, Lpos)) of
                                true -> maps:get(Tgt, Lpos, nil);
                                false -> -1
                            end,
                            InTgt = ((Tpos >= H) andalso (Tpos =< Be)),
                            Ij1 = case al_truthy(InTgt) of
                                true ->
                                    al_put(InJcnt, Tgt, al_wrap((case maps:is_key(Tgt, InJcnt) of
    true -> maps:get(Tgt, InJcnt, nil);
    false -> 0
end + 1)));
                                false -> InJcnt
                            end,
                            Ex1 = case ((not (Tgt =:= nil orelse Tgt =:= [])) andalso (not al_truthy(InTgt))) of
                                true -> (ExM bor xa_be_a64_lh_live_at(Tgt, LblM, LinM));
                                false -> ExM
                            end,
                            C1 = case (((Op =:= 'add-i') orelse (Op =:= 'sub-i')) andalso
                                (al_nth(1, Ins) =:= 16) andalso
                                (al_nth(2, Ins) < 29) andalso
                                (not (al_nth(2, Ins) =:= 16)) andalso
                                (not (al_nth(2, Ins) =:= 17)) andalso
                                (I < Be) andalso
                                al_truthy(begin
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
                                                                        AlCase_2 when AlCase_2 =:= 'ldr-rx'; AlCase_2 =:= 'ldr-rw'; AlCase_2 =:= 'ldrsw-rx'; AlCase_2 =:= 'ldr-rh'; AlCase_2 =:= 'ldrsh-rx'; AlCase_2 =:= 'ldr-rb'; AlCase_2 =:= 'ldrsb-rx' -> true;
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
                                                                                T16 = xa_be_a64_lh_vec_tail(V, P2, E2, nil),
                                                                                xa_be_a64_pp_dead_after_p(16, T16, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 128)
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
                                true -> al_cons([I, Op, al_nth(2, Ins), al_nth(3, Ins)], Cands);
                                false -> Cands
                            end,
                            xa_be_a64_lh_scan_loop(
                                V,
                                al_wrap((I + 1)),
                                H,
                                Be,
                                N,
                                Lpos,
                                Jcnt,
                                Jsrc,
                                LblM,
                                LinM,
                                CallUseM,
                                SingleRetP,
                                RawMvP,
                                Dm1,
                                Tm1,
                                Ex1,
                                Ij1,
                                Ll1,
                                C1
                            )
                    end
            end
    end.

%% True when every label inside `[h..be]` receives 100% of its incoming jumps from inside `[h..be]` (single-entry loop).
% local
xa_be_a64_lh_single_entry_p(Llist, Jcnt, InJcnt) ->
    case (Llist =:= nil orelse Llist =:= []) of
        true -> true;
        false -> case al_truthy(begin
            L = al_car(Llist),
            (case maps:is_key(L, Jcnt) of
            true -> maps:get(L, Jcnt, nil);
            false -> 0
        end =:= case maps:is_key(L, InJcnt) of
            true -> maps:get(L, InJcnt, nil);
            false -> 0
        end)
        end) of
            true -> xa_be_a64_lh_single_entry_p(al_cdr(Llist), Jcnt, InJcnt);
            false -> nil
        end
    end.

%% Build `(key -> reg)` and preheader insns for loop-invariant `(op base disp)` pairs using dead caller-saved GPRs.
% local
% -spec xa_be_a64_lh_assign(any(), any(), any(), any(), any(), any(), any(), any(), any(), any(), integer(), integer(), any(), any()) -> any().
xa_be_a64_lh_assign(Cands, DefM, HLin, BusyM, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP, R, Lim, Km, Pins) ->
    case ((Cands =:= nil orelse Cands =:= []) orelse (Lim =< 0) orelse (R >= 16)) of
        true -> al_cons(Km, lists:reverse(Pins));
        false -> C = al_car(Cands),
        Op = al_nth(1, C),
        Base = al_nth(2, C),
        Disp = al_nth(3, C),
        K = (case (Op =:= 'add-i') of
    true -> "+";
    false -> "-"
end ++ (al_str(Base) ++ (":" ++ al_str(Disp)))),
        case ((not ((DefM band al_wrap((1 bsl (Base band 63)))) =:= 0)) orelse
            ((HLin band al_wrap((1 bsl (Base band 63)))) =:= 0) orelse
            maps:is_key(K, Km)) of
            true -> xa_be_a64_lh_assign(
                al_cdr(Cands),
                DefM,
                HLin,
                BusyM,
                Tail,
                LblM,
                LinM,
                CallUseM,
                SingleRetP,
                RawMvP,
                R,
                Lim,
                Km,
                Pins
            );
            false -> Fr = xa_be_a64_lh_find_free(R, BusyM, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP),
            case (Fr < 0) of
                true -> al_cons(Km, lists:reverse(Pins));
                false ->
                    xa_be_a64_lh_assign(
                        al_cdr(Cands),
                        DefM,
                        HLin,
                        (BusyM bor al_wrap((1 bsl (Fr band 63)))),
                        Tail,
                        LblM,
                        LinM,
                        CallUseM,
                        SingleRetP,
                        RawMvP,
                        al_wrap((Fr + 1)),
                        al_wrap((Lim - 1)),
                        al_put(Km, K, Fr),
                        al_cons([Op, Fr, Base, Disp], Pins)
                    )
            end
        end
    end.

%% Find next free caller-saved GPR `r in [r0..15]` not in `busy-m` and proven dead at loop fallthrough `tail`.
% local
% -spec xa_be_a64_lh_find_free(integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_be_a64_lh_find_free(R, BusyM, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP) ->
    case (R >= 16) of
        true -> -1;
        false -> case (((BusyM band al_wrap((1 bsl (R band 63)))) =:= 0) andalso
            ((Tail =:= nil orelse Tail =:= []) orelse
                al_truthy(xa_be_a64_pp_dead_after_p(R, Tail, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 32)))) of
            true -> R;
            false -> xa_be_a64_lh_find_free(al_wrap((R + 1)), BusyM, Tail, LblM, LinM, CallUseM, SingleRetP, RawMvP)
        end
    end.

%% Rewrite loop slice `v[i..be]` replacing hoisted `(add-i/sub-i 16 base disp); (ldr/str-r* rt 16 rm sbit)` in `pos-m` with `xT`.
% local
% -spec xa_be_a64_lh_rw_slice(any(), integer(), integer(), any(), any(), any()) -> any().
xa_be_a64_lh_rw_slice(V, I, Be, Km, PosM, Acc) ->
    case (I > Be) of
        true -> Acc;
        false ->
            Ins = al_at(V, I),
            Op = al_car(Ins),
            case (maps:is_key(I, PosM) andalso (I < Be)) of
                true ->
                    K = (case (Op =:= 'add-i') of
    true -> "+";
    false -> "-"
end ++ (al_str(al_nth(2, Ins)) ++ (":" ++ al_str(al_nth(3, Ins))))),
                    Nx = al_at(V, al_wrap((I + 1))),
                    case maps:is_key(K, Km) of
                        true ->
                            xa_be_a64_lh_rw_slice(
                                V,
                                al_wrap((I + 2)),
                                Be,
                                Km,
                                PosM,
                                al_cons([al_car(Nx), al_nth(1, Nx), maps:get(K, Km, nil), al_nth(3, Nx), al_nth(4, Nx)], Acc)
                            );
                        false -> xa_be_a64_lh_rw_slice(V, al_wrap((I + 1)), Be, Km, PosM, al_cons(Ins, Acc))
                    end;
                false -> xa_be_a64_lh_rw_slice(V, al_wrap((I + 1)), Be, Km, PosM, al_cons(Ins, Acc))
            end
    end.

%% Record verified candidate instruction indices into a fast lookup map.
% local
xa_be_a64_lh_pos_map(Cands, M) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> M;
        false -> xa_be_a64_lh_pos_map(al_cdr(Cands), al_put(M, al_nth(0, al_car(Cands)), true))
    end.

%% Build tail instruction list `v[i..e)` for exact fallthrough liveness checks (`e - i >= 34` when not at end of function).
% -spec xa_be_a64_lh_vec_tail(any(), integer(), integer(), any()) -> any().
xa_be_a64_lh_vec_tail(V, I, E, Acc) ->
    case (I >= E) of
        true -> lists:reverse(Acc);
        false -> xa_be_a64_lh_vec_tail(V, al_wrap((I + 1)), E, al_cons(al_at(V, I), Acc))
    end.

%% Walk AArch64 IR vector `v`, hoisting loop-invariant `add/sub x16, base, #disp` out of call-free single-entry loops.
% local
% -spec xa_be_a64_lh_walk(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_be_a64_lh_walk(V, I, N, Lpos, Jcnt, Jsrc, LblM, LinM, CallUseM, SingleRetP, RawMvP, Acc, Chg) ->
    case (I >= N) of
        true ->
            case al_truthy(Chg) of
                true -> lists:reverse(Acc);
                false -> nil
            end;
        false ->
            Ins = al_at(V, I),
            Op = al_car(Ins),
            case ((Op =:= lbl) andalso
                (I > 0) andalso
                maps:is_key(al_car(al_cdr(Ins)), Jcnt) andalso
                (not al_truthy(case al_car(al_at(V, al_wrap((I - 1)))) of
                    AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= ret; AlCase_1 =:= br; AlCase_1 =:= brk -> true;
                    _ -> nil
                end))) of
                true ->
                    Lbl = al_car(al_cdr(Ins)),
                    Be = xa_be_a64_lh_last_be(V, al_wrap((I + 1)), N, Lbl, -1),
                    Sc = case (Be > I) of
                        true ->
                            xa_be_a64_lh_scan_loop(
                                V,
                                I,
                                I,
                                Be,
                                N,
                                Lpos,
                                Jcnt,
                                Jsrc,
                                LblM,
                                LinM,
                                CallUseM,
                                SingleRetP,
                                RawMvP,
                                0,
                                0,
                                0,
                                #{},
                                nil,
                                nil
                            );
                        false -> nil
                    end,
                    case (Sc =:= nil orelse Sc =:= []) of
                        true ->
                            xa_be_a64_lh_walk(
                                V,
                                al_wrap((I + 1)),
                                N,
                                Lpos,
                                Jcnt,
                                Jsrc,
                                LblM,
                                LinM,
                                CallUseM,
                                SingleRetP,
                                RawMvP,
                                al_cons(Ins, Acc),
                                Chg
                            );
                        false ->
                            DefM = al_nth(0, Sc),
                            TchM = al_nth(1, Sc),
                            ExM = al_nth(2, Sc),
                            Cands = al_nth(3, Sc),
                            HLin = xa_be_a64_lh_live_at(Lbl, LblM, LinM),
                            BusyM = (HLin bor (TchM bor ExM)),
                            FtP = (not (al_car(al_at(V, Be)) =:= b)),
                            Tail = case (al_truthy(FtP) andalso (al_wrap((Be + 1)) < N)) of
                                true ->
                                    xa_be_a64_lh_vec_tail(
                                        V,
                                        al_wrap((Be + 1)),
                                        case (al_wrap((Be + 36)) < N) of
                                            true -> al_wrap((Be + 36));
                                            false -> N
                                        end,
                                        nil
                                    );
                                false -> nil
                            end,
                            As = xa_be_a64_lh_assign(
                                lists:reverse(Cands),
                                DefM,
                                HLin,
                                BusyM,
                                Tail,
                                LblM,
                                LinM,
                                CallUseM,
                                SingleRetP,
                                RawMvP,
                                0,
                                4,
                                #{},
                                nil
                            ),
                            Km = al_car(As),
                            Pins = al_cdr(As),
                            case (Pins =:= nil orelse Pins =:= []) of
                                true ->
                                    xa_be_a64_lh_walk(
                                        V,
                                        al_wrap((I + 1)),
                                        N,
                                        Lpos,
                                        Jcnt,
                                        Jsrc,
                                        LblM,
                                        LinM,
                                        CallUseM,
                                        SingleRetP,
                                        RawMvP,
                                        al_cons(Ins, Acc),
                                        Chg
                                    );
                                false ->
                                    Acc1 = xa_rev_prepend(Pins, Acc),
                                    Acc2 = xa_be_a64_lh_rw_slice(V, I, Be, Km, xa_be_a64_lh_pos_map(Cands, #{}), Acc1),
                                    xa_be_a64_lh_walk(
                                        V,
                                        al_wrap((Be + 1)),
                                        N,
                                        Lpos,
                                        Jcnt,
                                        Jsrc,
                                        LblM,
                                        LinM,
                                        CallUseM,
                                        SingleRetP,
                                        RawMvP,
                                        Acc2,
                                        true
                                    )
                            end
                    end;
                false ->
                    xa_be_a64_lh_walk(
                        V,
                        al_wrap((I + 1)),
                        N,
                        Lpos,
                        Jcnt,
                        Jsrc,
                        LblM,
                        LinM,
                        CallUseM,
                        SingleRetP,
                        RawMvP,
                        al_cons(Ins, Acc),
                        Chg
                    )
            end
    end.

%% Hoist loop-invariant `(add-i/sub-i 16 base disp)` out of call-free single-entry AArch64 loops into dead caller-saved GPRs.
xa_be_a64_pp_hoist_base_off(Ir, LblM, LinM, CallUseM, SingleRetP, RawMvP) ->
    V = xa_air_list_to_vec(Ir),
    N = al_len(V),
    case (N < 6) of
        true -> Ir;
        false ->
            Ix = xa_be_a64_lh_index(V, 0, N, #{}, #{}),
            Jsrc = xa_be_a64_cd_jsrc(V, 0, N, #{}),
            Rw = xa_be_a64_lh_walk(
                V,
                0,
                N,
                al_car(Ix),
                al_cdr(Ix),
                Jsrc,
                LblM,
                LinM,
                CallUseM,
                SingleRetP,
                RawMvP,
                nil,
                nil
            ),
            case (Rw =:= nil orelse Rw =:= []) of
                true -> Ir;
                false -> Rw
            end
    end.

%% True when `tgt` is a fatal non-returning exit trap (never returns or triggers GC recovery in caller).
xa_be_a64_ab_trap_p(Tgt) ->
    (is_list(Tgt) andalso
        ((Tgt =:= "rt_prim_oob") orelse
            (Tgt =:= "rt_prim_oob_val") orelse
            (Tgt =:= "rt_div_zero") orelse
            (Tgt =:= "rt_fx_ovf") orelse
            (Tgt =:= "rt_err_i64raw_ovf") orelse
            (Tgt =:= "rt_err_type") orelse
            (Tgt =:= "rt_err_pair") orelse
            (Tgt =:= "rt_err_not_num") orelse
            (Tgt =:= "rt_err_i64_val") orelse
            (Tgt =:= "rt_err_arity") orelse
            (Tgt =:= "rt_sb_stack_err") orelse
            (Tgt =:= "rt_sb_cap_err") orelse
            (Tgt =:= "rt_sandbox_fuel_err") orelse
            (Tgt =:= "rt_gc_oom"))).

%% Scan call-free function `v[0..n)` for `(add-i/sub-i 16 base disp); (ldr/str-r* ... 16 ...)` on incoming arg `base < 8`.
%% Returns `(list tch-m first-def-m last-use-m cnt-m pos-m cands)` or nil if any non-trap call/indirect-branch exists.
% local
% -spec xa_be_a64_ab_scan(any(), integer(), integer(), any(), any(), any(), any(), any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_be_a64_ab_scan(V, I, N, LblM, LinM, CallUseM, SingleRetP, RawMvP, TchM, Fdef, Luse, CntM, PosM, Cands) ->
    case (I >= N) of
        true ->
            case (is_list(Cands) andalso Cands =/= []) of
                true -> [TchM, Fdef, Luse, CntM, PosM, Cands];
                false -> nil
            end;
        false ->
            Ins = al_at(V, I),
            Op = al_car(Ins),
            case ((Op =:= blr) orelse
                (Op =:= svc) orelse
                (Op =:= br) orelse
                ((Op =:= bl) andalso (not al_truthy(xa_be_a64_ab_trap_p(al_car(al_cdr(Ins))))))) of
                true -> nil;
                false -> Ud = xa_be_a64_peep_live_ud(Ins, 0, 0, nil),
                U = (Ud band 536870911),
                D0 = (Ud bsr 29),
                D = case ((Op =:= movk) andalso (al_nth(1, Ins) < 29)) of
                    true -> (D0 bor al_wrap((1 bsl (al_nth(1, Ins) band 63))));
                    false -> D0
                end,
                case (Ud =:= 536870911) of
                    true -> nil;
                    false ->
                        Tm1 = (TchM bor (U bor D)),
                        Fd1 = xa_be_a64_ab_rec_fdef(0, D, I, Fdef),
                        Hit = case ((Op =:= 'add-i') orelse (Op =:= 'sub-i')) of
                            true ->
                                case (al_nth(1, Ins) =:= 16) of
                                    true ->
                                        case (al_nth(2, Ins) >= 0) of
                                            true ->
                                                case (al_nth(2, Ins) < 8) of
                                                    true ->
                                                        case (al_wrap((I + 1)) < N) of
                                                            true ->
                                                                case al_truthy(begin
                                                                    Nx = al_at(V, al_wrap((I + 1))),
                                                                    case al_truthy(xa_be_a64_lh_regoff_op_p(al_car(Nx))) of
                                                                        true ->
                                                                            ((al_nth(2, Nx) =:= 16) andalso
                                                                                (not (al_nth(3, Nx) =:= 16)) andalso
                                                                                ((not al_truthy(xa_be_a64_lh_regoff_st_p(al_car(Nx)))) orelse (not (al_nth(1, Nx) =:= 16))));
                                                                        false -> nil
                                                                    end
                                                                end) of
                                                                    true ->
                                                                        begin
                                                                            P2 = al_wrap((I + 2)),
                                                                            E2 = case (al_wrap((P2 + 130)) < N) of
                                                                                true -> al_wrap((P2 + 130));
                                                                                false -> N
                                                                            end,
                                                                            T16 = xa_be_a64_lh_vec_tail(V, P2, E2, nil),
                                                                            xa_be_a64_pp_dead_after_p(16, T16, LblM, LinM, CallUseM, SingleRetP, SingleRetP, RawMvP, 128)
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
                        K = case al_truthy(Hit) of
                            true ->
                                (case (Op =:= 'add-i') of
    true -> "+";
    false -> "-"
end ++ (al_str(al_nth(2, Ins)) ++ (":" ++ al_str(al_nth(3, Ins)))));
                            false -> nil
                        end,
                        Lu1 = case al_truthy(Hit) of
                            true -> al_put(Luse, al_nth(2, Ins), I);
                            false -> Luse
                        end,
                        Cm1 = case al_truthy(Hit) of
                            true ->
                                al_put(CntM, K, al_wrap((case maps:is_key(K, CntM) of
    true -> maps:get(K, CntM, nil);
    false -> 0
end + 1)));
                            false -> CntM
                        end,
                        Pm1 = case al_truthy(Hit) of
                            true -> al_put(PosM, I, K);
                            false -> PosM
                        end,
                        C1 = case (al_truthy(Hit) andalso (maps:get(K, Cm1, nil) =:= 2)) of
                            true -> al_cons([K, Op, al_nth(2, Ins), al_nth(3, Ins)], Cands);
                            false -> Cands
                        end,
                        xa_be_a64_ab_scan(
                            V,
                            al_wrap((I + 1)),
                            N,
                            LblM,
                            LinM,
                            CallUseM,
                            SingleRetP,
                            RawMvP,
                            Tm1,
                            Fd1,
                            Lu1,
                            Cm1,
                            Pm1,
                            C1
                        )
                end
            end
    end.

%% Record first write index `i` for every arg register `0..7` present in def-mask `d`.
% local
% -spec xa_be_a64_ab_rec_fdef(integer(), integer(), integer(), any()) -> any().
xa_be_a64_ab_rec_fdef(R, D, I, Fdef) ->
    case (R >= 8) of
        true -> Fdef;
        false -> case ((not ((D band al_wrap((1 bsl (R band 63)))) =:= 0)) andalso (not maps:is_key(R, Fdef))) of
            true -> xa_be_a64_ab_rec_fdef(al_wrap((R + 1)), D, I, al_put(Fdef, R, I));
            false -> xa_be_a64_ab_rec_fdef(al_wrap((R + 1)), D, I, Fdef)
        end
    end.

%% True when no branch at index `>= cut` in `v[cut..n)` targets any label at index `< cut`.
% local
% -spec xa_be_a64_ab_no_backedge_p(any(), integer(), integer(), integer(), any()) -> any().
xa_be_a64_ab_no_backedge_p(V, I, N, Cut, Lpos) ->
    case (I >= N) of
        true -> true;
        false ->
            Tgt = xa_be_a64_lh_jmp_tgt(al_at(V, I)),
            case ((not (Tgt =:= nil orelse Tgt =:= [])) andalso
                maps:is_key(Tgt, Lpos) andalso
                (maps:get(Tgt, Lpos, nil) < Cut)) of
                true -> nil;
                false -> xa_be_a64_ab_no_backedge_p(V, al_wrap((I + 1)), N, Cut, Lpos)
            end
    end.

%% Insertion index right after entry label (and optional 3-insn stack-check prologue), only for frameless entries.
% local
% -spec xa_be_a64_ab_ins_pos(any(), integer()) -> any().
xa_be_a64_ab_ins_pos(V, N) ->
    P = case ((N >= 5) andalso
        (al_car(al_at(V, 0)) =:= lbl) andalso
        (al_car(al_at(V, 1)) =:= 'ldr-x') andalso
        (al_nth(1, al_at(V, 1)) =:= 16) andalso
        (al_nth(2, al_at(V, 1)) =:= 28) andalso
        (al_car(al_at(V, 2)) =:= 'cmp-sp') andalso
        (al_car(al_at(V, 3)) =:= bcond)) of
        true -> 4;
        false -> case ((N >= 2) andalso (al_car(al_at(V, 0)) =:= lbl)) of
            true -> 1;
            false -> -1
        end
    end,
    case ((P >= 0) andalso
        (not (al_car(al_at(V, P)) =:= 'stp-pre')) andalso
        (not (al_car(al_at(V, P)) =:= 'sub-i'))) of
        true -> P;
        false -> -1
    end.

%% Assign free AAPCS64 temporary GPRs `x9..x15` to repeated unmodified arg-base pairs `(op base disp)`.
% local
% -spec xa_be_a64_ab_assign(any(), integer(), any(), any(), any(), integer(), any(), integer(), any(), any()) -> any().
xa_be_a64_ab_assign(Cands, TchM, Fdef, Luse, V, N, Lpos, R, Km, Pins) ->
    case ((Cands =:= nil orelse Cands =:= []) orelse (R >= 16)) of
        true -> al_cons(Km, lists:reverse(Pins));
        false -> case (not ((TchM band al_wrap((1 bsl (R band 63)))) =:= 0)) of
            true -> xa_be_a64_ab_assign(Cands, TchM, Fdef, Luse, V, N, Lpos, al_wrap((R + 1)), Km, Pins);
            false -> C = al_car(Cands),
            K = al_nth(0, C),
            Op = al_nth(1, C),
            Base = al_nth(2, C),
            Disp = al_nth(3, C),
            Fd = case maps:is_key(Base, Fdef) of
                true -> maps:get(Base, Fdef, nil);
                false -> N
            end,
            Lu = case maps:is_key(Base, Luse) of
                true -> maps:get(Base, Luse, nil);
                false -> -1
            end,
            Ok = case (Fd > Lu) of
                true ->
                    case (Fd >= N) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_be_a64_ab_no_backedge_p(V, Fd, N, Fd, Lpos)
                    end;
                false -> nil
            end,
            case (not al_truthy(Ok)) of
                true -> xa_be_a64_ab_assign(al_cdr(Cands), TchM, Fdef, Luse, V, N, Lpos, R, Km, Pins);
                false ->
                    xa_be_a64_ab_assign(
                        al_cdr(Cands),
                        (TchM bor al_wrap((1 bsl (R band 63)))),
                        Fdef,
                        Luse,
                        V,
                        N,
                        Lpos,
                        al_wrap((R + 1)),
                        al_put(Km, K, R),
                        al_cons([Op, R, Base, Disp], Pins)
                    )
            end
        end
    end.

%% Emit rewritten call-free function `v[0..n)` inserting hoisted `pins` at `ins-pos` and replacing `pos-m` uses.
% local
% -spec xa_be_a64_ab_emit(any(), integer(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_be_a64_ab_emit(V, I, N, InsPos, Pins, Km, PosM, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            A0 = case (I =:= InsPos) of
                true -> xa_rev_prepend(Pins, Acc);
                false -> Acc
            end,
            case (maps:is_key(I, PosM) andalso
                maps:is_key(maps:get(I, PosM, nil), Km) andalso
                (al_wrap((I + 1)) < N)) of
                true ->
                    Nx = al_at(V, al_wrap((I + 1))),
                    Rt = maps:get(maps:get(I, PosM, nil), Km, nil),
                    xa_be_a64_ab_emit(
                        V,
                        al_wrap((I + 2)),
                        N,
                        InsPos,
                        Pins,
                        Km,
                        PosM,
                        al_cons([al_car(Nx), al_nth(1, Nx), Rt, al_nth(3, Nx), al_nth(4, Nx)], A0)
                    );
                false -> xa_be_a64_ab_emit(V, al_wrap((I + 1)), N, InsPos, Pins, Km, PosM, al_cons(al_at(V, I), A0))
            end
    end.

%% Hoist repeated `add/sub x16, arg, #disp` in frameless call-free functions into unused caller-saved `x9..x15` (100% veneer-safe).
xa_be_a64_pp_hoist_arg_base(Ir, LblM, LinM, CallUseM, SingleRetP, RawMvP) ->
    V = xa_air_list_to_vec(Ir),
    N = al_len(V),
    Ipos = xa_be_a64_ab_ins_pos(V, N),
    case ((N < 8) orelse (Ipos < 0)) of
        true -> Ir;
        false ->
            Sc = xa_be_a64_ab_scan(V, 0, N, LblM, LinM, CallUseM, SingleRetP, RawMvP, 0, #{}, #{}, #{}, #{}, nil),
            case (Sc =:= nil orelse Sc =:= []) of
                true -> Ir;
                false ->
                    Ix = xa_be_a64_lh_index(V, 0, N, #{}, #{}),
                    As = xa_be_a64_ab_assign(
                        lists:reverse(al_nth(5, Sc)),
                        al_nth(0, Sc),
                        al_nth(1, Sc),
                        al_nth(2, Sc),
                        V,
                        N,
                        al_car(Ix),
                        9,
                        #{},
                        nil
                    ),
                    Km = al_car(As),
                    Pins = al_cdr(As),
                    case (Pins =:= nil orelse Pins =:= []) of
                        true -> Ir;
                        false -> xa_be_a64_ab_emit(V, 0, N, Ipos, Pins, Km, al_nth(4, Sc), nil)
                    end
            end
    end.

%% Unit selftest covering positive and hostile-negative IR cases for gap-1 pairing, CFG avail-CSE, FP reload forwarding,
%% the cset-gap fold (never drops a `cset` a `csel` still reads), `br` liveness (unknown jump-table successors), and
%% loop base hoisting (never across a cold call path that re-enters the loop through an unconditional `b`).
xa_be_a64_opt_trackb_selftest() ->
    G1Ok = xa_be_a64_pair_gap1_store(
        [['stur-x', 16, 0, 8], [movz, 16, 9, 0], ['stur-x', 16, 0, 16], [ret]],
        true
    ),
    G1Live16 = xa_be_a64_pair_gap1_store(
        [['stur-x', 16, 0, 8], [movz, 16, 9, 0], ['stur-x', 16, 0, 16], ['add-r', 0, 0, 16], [ret]],
        true
    ),
    G1Live17 = xa_be_a64_pair_gap1_store(
        [['stur-x', 16, 0, 8], [movz, 16, 9, 0], ['stur-x', 16, 0, 16], ['add-r', 0, 0, 17], [ret]],
        nil
    ),
    G1Tls = xa_be_a64_pair_gap1_store(
        [['str-x', 16, 28, 216], ['ldr-x', 16, 29, 0], ['str-x', 16, 28, 224], [ret]],
        true
    ),
    G1Ldp = xa_be_a64_pair_gap1_store(
        [['stur-x', 24, 29, -72], ['ldp-off', 24, 25, 29, -14], ['stur-x', 23, 29, -80], [ret]],
        true
    ),
    G1LdpHaz = xa_be_a64_pair_gap1_store(
        [['stur-x', 24, 29, -72], ['ldp-off', 23, 25, 29, -14], ['stur-x', 23, 29, -80], [ret]],
        true
    ),
    CseDiam = xa_be_a64_pp_val_cse(
        [
            [lbl, "f"],
            ['add-i', 8, 0, 11],
            ['ldrsw-rx', 3, 8, 1, 1],
            ['cmp-r', 2, 4],
            [bcond, "hs", ".Lc"],
            [lbl, ".Lj"],
            ['add-i', 8, 0, 11],
            ['ldrsw-rx', 5, 8, 2, 1],
            ['mov-rr', 0, 5],
            [ret],
            [lbl, ".Lc"],
            ['add-r', 2, 2, 4],
            ['cmp-r', 2, 4],
            [bcond, "lo", ".Lj"],
            [brk, 0]
        ]
    ),
    CseX16Lbl = xa_be_a64_pp_val_cse(
        [
            [lbl, "f"],
            ['add-i', 16, 0, 11],
            ['ldrsw-rx', 3, 16, 1, 1],
            ['cmp-r', 2, 4],
            [bcond, "hs", ".Lc"],
            [lbl, ".Lj"],
            ['add-i', 16, 0, 11],
            ['ldrsw-rx', 5, 16, 2, 1],
            ['mov-rr', 0, 5],
            [ret],
            [lbl, ".Lc"],
            ['add-r', 2, 2, 4],
            ['cmp-r', 2, 4],
            [bcond, "lo", ".Lj"],
            [brk, 0]
        ]
    ),
    CseLoop = xa_be_a64_pp_val_cse(
        [
            [lbl, "f"],
            [sbfm, 4, 3, 0, 31],
            ['cmn-i', 4, 1],
            [bcond, "ne", ".Le"],
            [lbl, ".Lh"],
            [sbfm, 4, 3, 0, 31],
            ['cmn-i', 4, 1],
            [bcond, "ne", ".Le"],
            ['ldur-x', 3, 0, 3],
            [b, ".Lh"],
            [lbl, ".Le"],
            ['mov-rr', 0, 4],
            [ret]
        ]
    ),
    CseBm = xa_be_a64_pp_val_cse(
        [
            [lbl, "f"],
            ['orr-bm', 4, 31, 61, 31],
            ['and-r', 5, 2, 4],
            ['and-r', 6, 3, 4],
            ['add-r', 0, 5, 6],
            [ret]
        ]
    ),
    CseBr = xa_be_a64_pp_val_cse([[lbl, "f"], ['add-i', 16, 0, 11], [br, 1], [lbl, ".Lj"], ['add-i', 16, 0, 11], [ret]]),
    CseAdr = xa_be_a64_pp_val_cse(
        [
            [lbl, "f"],
            ['adr-lbl', 16, 10],
            [movz, 19, 42, 0],
            [bl, "rt_b_error"],
            [movz, 19, 7, 0],
            [b, 10],
            [lbl, 10],
            [movz, 19, 7, 0],
            ['mov-rr', 0, 19],
            [ret]
        ]
    ),
    FpOk = xa_be_a64_pp_fwd_fp_reloads(
        [
            [lbl, "f"],
            ['stur-x', 1, 29, -24],
            ['cmp-i', 2, 0],
            [bcond, "eq", ".Le"],
            ['ldur-x', 1, 29, -24],
            [lbl, ".Le"],
            [ret]
        ],
        -64
    ),
    FpAlloca = xa_be_a64_pp_fwd_fp_reloads(
        [[lbl, "f"], ['stur-x', 1, 29, -80], ['str-x', 2, 0, 0], ['ldur-x', 1, 29, -80], [ret]],
        -64
    ),
    FpCall = xa_be_a64_pp_fwd_fp_reloads(
        [[lbl, "f"], ['stur-x', 1, 29, -24], [bl, "rt_gc_run"], ['ldur-x', 1, 29, -24], [ret]],
        -64
    ),
    FpMovk = xa_be_a64_pp_fwd_fp_reloads(
        [[lbl, "f"], ['stur-x', 1, 29, -24], [movk, 1, 4660, 16], ['ldur-x', 1, 29, -24], [ret]],
        -64
    ),
    FpStrrx = xa_be_a64_pp_fwd_fp_reloads(
        [[lbl, "f"], ['stur-x', 1, 29, -24], ['str-rx', 2, 29, 3, 0], ['ldur-x', 1, 29, -24], [ret]],
        -64
    ),
    CseUnk = xa_be_a64_pp_val_cse([[lbl, "f"], [movz, 4, 7, 0], ['unknown-a64-op', 4, 5], [movz, 4, 7, 0], [ret]]),
    CgOk = xa_be_a64_pp_try_cset_gap(
        [cset, 2, "lt"],
        [[movz, 3, 5, 0], ['cmp-i', 2, 0], [csel, 0, 4, 3, "ne"], [ret]],
        #{},
        #{},
        #{},
        nil,
        true,
        nil
    ),
    CgReadsR = xa_be_a64_pp_try_cset_gap(
        [cset, 2, "lt"],
        [[movz, 3, 5, 0], ['cmp-i', 2, 0], [csel, 0, 2, 3, "ne"], [ret]],
        #{},
        #{},
        #{},
        nil,
        true,
        nil
    ),
    DeadBr = xa_be_a64_pp_dead_after_p(
        3,
        [[br, 16], [lbl, 1], [movz, 3, 0, 0], [ret]],
        #{},
        #{},
        nil,
        true,
        true,
        nil,
        16
    ),
    HbReent = xa_be_a64_lh_selftest_run(
        [
            [lbl, "f"],
            ['ldur-x', 5, 0, 3],
            ['cmp-r', 1, 2],
            [bcond, "ge", 92],
            [lbl, 91],
            ['cmp-r', 1, 5],
            [bcond, "cs", 96],
            ['add-i', 16, 0, 11],
            ['ldr-rx', 6, 16, 1, 0],
            ['tst-bm', 6, 0, 2],
            [bcond, "ne", 96],
            [lbl, 97],
            ['add-r', 3, 3, 6],
            ['add-i', 1, 1, 8],
            ['cmp-r', 1, 2],
            [bcond, "lt", 91],
            [b, 92],
            [lbl, 92],
            ['mov-rr', 0, 3],
            [ret],
            [lbl, 96],
            ['stp-pre', 29, 30, 31, -2],
            ['mov-rr', 29, 31],
            [bl, "rt_b_at"],
            ['mov-rr', 6, 0],
            ['ldp-post', 29, 30, 31, 2],
            [b, 97]
        ]
    ),
    HbMovk = xa_be_a64_lh_selftest_run(
        [
            [lbl, "f"],
            ['cmp-r', 2, 3],
            [bcond, "ge", 92],
            [lbl, 91],
            ['add-i', 16, 1, 11],
            ['ldr-rx', 6, 16, 2, 0],
            ['add-r', 4, 4, 6],
            [movk, 1, 4660, 16],
            ['add-i', 2, 2, 8],
            ['cmp-r', 2, 3],
            [bcond, "lt", 91],
            [b, 92],
            [lbl, 92],
            ['mov-rr', 0, 4],
            [ret]
        ]
    ),
    HbTrap = xa_be_a64_lh_selftest_run(
        [
            [lbl, "f"],
            ['ldur-x', 5, 0, 3],
            ['cmp-r', 1, 2],
            [bcond, "ge", 92],
            [lbl, 91],
            ['cmp-r', 1, 5],
            [bcond, "cs", 96],
            ['add-i', 16, 0, 11],
            ['ldr-rx', 6, 16, 1, 0],
            ['add-r', 3, 3, 6],
            ['add-i', 1, 1, 8],
            ['cmp-r', 1, 2],
            [bcond, "lt", 91],
            [b, 92],
            [lbl, 92],
            ['mov-rr', 0, 3],
            [ret],
            [lbl, 96],
            ['stp-pre', 29, 30, 31, -2],
            ['mov-rr', 29, 31],
            [bl, "rt_prim_oob"],
            [brk, 0]
        ]
    ),
    case (al_cdr(G1Ok) =:= [[movz, 17, 9, 0], ['stp-off', 16, 17, 0, 1]]) of
        true ->
            case (G1Live16 =:= nil orelse G1Live16 =:= []) of
                true ->
                    case (G1Live17 =:= nil orelse G1Live17 =:= []) of
                        true ->
                            case (G1Tls =:= nil orelse G1Tls =:= []) of
                                true ->
                                    case (al_cdr(G1Ldp) =:= [['stp-off', 23, 24, 29, -10], ['ldp-off', 24, 25, 29, -14]]) of
                                        true ->
                                            case (G1LdpHaz =:= nil orelse G1LdpHaz =:= []) of
                                                true ->
                                                    case (xa_list_len(CseDiam) =:= 14) of
                                                        true ->
                                                            case (xa_list_len(CseX16Lbl) =:= 15) of
                                                                true ->
                                                                    case (xa_list_len(CseLoop) =:= 13) of
                                                                        true ->
                                                                            case (CseBm =:= [
                                                                                [lbl, "f"],
                                                                                ['orr-bm', 4, 31, 61, 31],
                                                                                ['and-bm', 5, 2, 61, 31],
                                                                                ['and-bm', 6, 3, 61, 31],
                                                                                ['add-r', 0, 5, 6],
                                                                                [ret]
                                                                            ]) of
                                                                                true ->
                                                                                    case (xa_list_len(CseBr) =:= 6) of
                                                                                        true ->
                                                                                            case (xa_list_len(CseAdr) =:= 10) of
                                                                                                true ->
                                                                                                    case (FpOk =:= [[lbl, "f"], ['stur-x', 1, 29, -24], ['cmp-i', 2, 0], [bcond, "eq", ".Le"], [lbl, ".Le"], [ret]]) of
                                                                                                        true ->
                                                                                                            case (xa_list_len(FpAlloca) =:= 5) of
                                                                                                                true ->
                                                                                                                    case (xa_list_len(FpCall) =:= 5) of
                                                                                                                        true ->
                                                                                                                            case (xa_list_len(FpMovk) =:= 5) of
                                                                                                                                true ->
                                                                                                                                    case (xa_list_len(FpStrrx) =:= 5) of
                                                                                                                                        true ->
                                                                                                                                            case (xa_list_len(CseUnk) =:= 5) of
                                                                                                                                                true ->
                                                                                                                                                    case (not (CgOk =:= nil orelse CgOk =:= [])) of
                                                                                                                                                        true ->
                                                                                                                                                            case (CgReadsR =:= nil orelse CgReadsR =:= []) of
                                                                                                                                                                true ->
                                                                                                                                                                    case (DeadBr =:= nil orelse DeadBr =:= []) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case (HbReent =:= nil orelse HbReent =:= []) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case (HbMovk =:= nil orelse HbMovk =:= []) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case (not (HbTrap =:= nil orelse HbTrap =:= [])) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    xa_be_a64_wave2_selftest();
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

%% Selftest helper: run `xa-be-a64-pp-hoist-base-off` on `ir` with fresh liveness, returning the rewrite or nil if unchanged.
% local
xa_be_a64_lh_selftest_run(Ir) ->
    Sp = xa_be_a64_peep_split_blks_ex(
        Ir,
        0,
        nil,
        nil,
        nil,
        0,
        0,
        477630463,
        477626369,
        nil,
        nil,
        nil,
        #{},
        nil
    ),
    Lin = xa_be_a64_peep_live_solve(al_nth(0, Sp), al_nth(1, Sp), #{}, 477626369, nil, 8),
    Rw = xa_be_a64_pp_hoist_base_off(Ir, al_nth(1, Sp), Lin, nil, nil, nil),
    case (Rw =:= Ir) of
        true -> nil;
        false -> Rw
    end.

%% Fold paired `movz`/`movn` constants (`a`, `b` differing by `-a`, `~a`, or `a+1`) + `csel` into `csneg`/`csinv`/`csinc`, or nil.
% local
xa_be_a64_peep_fold_csel_imm_op(Ins, O0, Csel) ->
    Op0 = al_car(Ins),
    Op1 = al_car(O0),
    A = al_nth(1, Ins),
    V = al_nth(2, Ins),
    Sh0 = al_nth(3, Ins),
    B = al_nth(1, O0),
    V2 = al_nth(2, O0),
    Sh1 = al_nth(3, O0),
    Dst = al_nth(1, Csel),
    R1 = al_nth(2, Csel),
    R2 = al_nth(3, Csel),
    Cc = al_nth(4, Csel),
    case (not ((A >= 0) andalso
        (A =< 25) andalso
        (B >= 0) andalso
        (B =< 25) andalso
        (not (A =:= B)) andalso
        (Sh0 =:= 0) andalso
        (Sh1 =:= 0) andalso
        (xa_be_a64_cc_code(Cc) < 14))) of
        true -> nil;
        false ->
            Cop = case ((Op0 =:= movz) andalso (Op1 =:= movn) andalso (V > 0) andalso (V2 =:= al_wrap((V - 1)))) of
                true -> csneg;
                false -> case ((Op0 =:= movz) andalso (Op1 =:= movn) andalso (V2 =:= V)) of
                    true -> csinv;
                    false -> case ((Op0 =:= movz) andalso (Op1 =:= movz) andalso (V2 =:= al_wrap((V + 1)))) of
                        true -> csinc;
                        false -> case ((Op0 =:= movn) andalso (Op1 =:= movz) andalso (V2 =:= al_wrap((V + 1)))) of
                            true -> csneg;
                            false -> case ((Op0 =:= movn) andalso (Op1 =:= movz) andalso (V2 =:= V)) of
                                true -> csinv;
                                false -> case ((Op0 =:= movn) andalso (Op1 =:= movn) andalso (V > 0) andalso (V2 =:= al_wrap((V - 1)))) of
                                    true -> csinc;
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end,
            case (Cop =:= nil orelse Cop =:= []) of
                true -> nil;
                false -> case ((R1 =:= A) andalso (R2 =:= B)) of
                    true -> [Cop, Dst, A, A, Cc];
                    false -> case ((R1 =:= B) andalso (R2 =:= A)) of
                        true -> [Cop, Dst, A, A, xa_be_a64_invert_cc(Cc)];
                        false -> nil
                    end
                end
            end
    end.

%% Fold 3/4-insn `neg-r`/`mvn-r`/`add-i 1` + pure `cmp` + `csel` and paired `movz`/`movn` + `[pure cmp]` + `csel` into `csneg`/`csinv`/`csinc`.
xa_be_a64_peep_fold_csel_fuse3(Ins, Out, Lout) ->
    Op = al_car(Ins),
    O0 = al_car(Out),
    O1 = al_car(al_cdr(Out)),
    TailOut = al_cdr(al_cdr(Out)),
    TailLout = al_cdr(al_cdr(Lout)),
    Laft = al_car(al_cdr(Lout)),
    case ((Op =:= 'neg-r') orelse (Op =:= 'mvn-r') orelse (Op =:= 'add-i')) of
        true -> D = al_nth(1, Ins),
        case ((D >= 0) andalso
            (D =< 25) andalso
            al_truthy(xa_be_a64_peep_pure_cmp_p(al_car(O0))) andalso
            (al_car(O1) =:= csel) andalso
            ((xa_be_a64_peep_live_ud(O0, 0, 0, nil) band xa_be_a64_peep_gbit(D)) =:= 0) andalso
            ((al_nth(1, O1) =:= D) orelse ((Laft band xa_be_a64_peep_gbit(D)) =:= 0))) of
            true ->
                Fused = xa_be_a64_peep_fold_csel_op(Ins, O1),
                case (Fused =:= nil orelse Fused =:= []) of
                    true -> nil;
                    false -> [cselcmp, O0, Fused, TailOut, TailLout, Laft]
                end;
            false -> nil
        end;
        false -> case (((Op =:= movz) orelse (Op =:= movn)) andalso
            ((al_car(O0) =:= movz) orelse (al_car(O0) =:= movn))) of
            true -> B = al_nth(1, O0),
            case ((B >= 0) andalso
                (B =< 25) andalso
                (al_car(O1) =:= csel) andalso
                ((al_nth(1, O1) =:= B) orelse ((Laft band xa_be_a64_peep_gbit(B)) =:= 0))) of
                true -> Fused_1 = xa_be_a64_peep_fold_csel_imm_op(Ins, O0, O1),
                case (Fused_1 =:= nil orelse Fused_1 =:= []) of
                    true -> nil;
                    false -> [cselimm, Ins, Fused_1, TailOut, TailLout, Laft]
                end;
                false -> case ((B >= 0) andalso
                    (B =< 25) andalso
                    al_truthy(xa_be_a64_peep_pure_cmp_p(al_car(O1))) andalso
                    (is_list(TailOut) andalso TailOut =/= []) andalso
                    (al_car(al_car(TailOut)) =:= csel) andalso
                    ((xa_be_a64_peep_live_ud(O1, 0, 0, nil) band xa_be_a64_peep_gbit(B)) =:= 0) andalso
                    al_truthy(begin
                        O2 = al_car(TailOut),
                        LAft2 = al_car(TailLout),
                        ((al_nth(1, O2) =:= B) orelse ((LAft2 band xa_be_a64_peep_gbit(B)) =:= 0))
                    end)) of
                    true -> O2_1 = al_car(TailOut),
                    Fused_2 = xa_be_a64_peep_fold_csel_imm_op(Ins, O0, O2_1),
                    case (Fused_2 =:= nil orelse Fused_2 =:= []) of
                        true -> nil;
                        false ->
                            LAft2_1 = al_car(TailLout),
                            Ud2 = xa_be_a64_peep_live_ud(Fused_2, 0, 0, nil),
                            LBef2 = ((LAft2_1 band (536870911 bxor (Ud2 bsr 29))) bor (Ud2 band 536870911)),
                            [cselimm4, Ins, O1, al_cons(Fused_2, al_cdr(TailOut)), TailLout, LBef2]
                    end;
                    false -> nil
                end
            end;
            false -> nil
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

