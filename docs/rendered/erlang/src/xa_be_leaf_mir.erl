% [Alien pure view (erlang) | 97 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_x64_leaf_flags_may_write_p/1, xa_be_a64_leaf_nzcv_may_write_p/1, xa_be_leaf_mir_labels/4, xa_be_leaf_mir_preds/4, xa_be_leaf_mir_br_lbl/2, xa_be_leaf_mir_term_p/2, xa_be_leaf_mir_pad_p/1, xa_be_leaf_mir_fall_pred/3, xa_be_leaf_priv_slot_p/3, xa_be_x64_leaf_pre_ins_ex_p/3, xa_be_x64_leaf_pre_ins_p/1, xa_be_a64_leaf_pre_ins_ex_p/3, xa_be_a64_leaf_pre_ins_p/1, xa_be_leaf_tag_stk_sz/1, xa_be_leaf_stk_entry/2, xa_be_leaf_stk_gpr_ok_p/2, xa_be_leaf_stk_fpr_ok_p/3, xa_be_leaf_stk_overlap_p/3, xa_be_leaf_stk_all_loaded_p/2, xa_be_leaf_mir_has_br_to_p/4, xa_be_leaf_stk_desc_ok_p/5, xa_be_leaf_stk_desc_loop/10, xa_be_leaf_x64_fp_sp_p/1, xa_be_leaf_x64_touches_fp_sp_p/1, xa_be_leaf_a64_fp_p/1, xa_be_leaf_a64_fp_sp_p/1, xa_be_leaf_a64_touches_fp_sp_p/1, xa_be_leaf_x64_rbp_mem/1, xa_be_leaf_a64_fp_mem/1, xa_be_leaf_vec_slice/2, xa_be_leaf_vec_slice_acc/3, xa_be_a64_leaf_reads_gpr_p/2, xa_be_a64_leaf_pure_def_gpr_p/2, xa_be_a64_leaf_reg_dead_p/5, xa_be_a64_leaf_reg_dead_wl/6, xa_be_leaf_stk_gpr_home_ok_p/4, xa_be_leaf_x64_r11_conv_p/1, xa_be_leaf_x64_mem_store_end/4, xa_be_leaf_x64_mem_store_ok_p/4, xa_be_leaf_x64_mem_unit_end/4, xa_be_leaf_a64_x16_conv_p/1, xa_be_leaf_a64_mem_store_end/4, xa_be_leaf_a64_mem_store_ok_p/4, xa_be_leaf_a64_mem_unit_end/5, xa_be_leaf_any_in_map_p/2, xa_be_leaf_x64_stk_at/7, xa_be_leaf_a64_stk_at/7, xa_be_leaf_prefix_ok_ex2_p/8, xa_be_leaf_prefix_ok_ex_p/7, xa_be_leaf_prefix_ok_p/3, xa_be_leaf_prefix_wl_ex/3, xa_be_leaf_entry_fpr_copy_p/3, xa_be_leaf_prefix_blk_ex/7, xa_be_x64_leaf_writes_p/2, xa_be_x64_leaf_zero_test_p/2, xa_be_leaf_wit_of/2, xa_be_leaf_w2_p/1, xa_be_leaf_sar_ok_p/1, xa_be_leaf_w1_word_ok_p/2, xa_be_x64_leaf_inv_cc/1, xa_be_x64_leaf_reach_flag_any/2, xa_be_x64_leaf_rfa_loop/2, xa_be_x64_leaf_no_write_in/4, xa_be_x64_leaf_nz_at_p/5, xa_be_x64_leaf_nz_branch_p/4, xa_be_x64_leaf_wwalk/10, xa_be_x64_leaf_wpreds/11, xa_be_x64_leaf_zwalk/7, xa_be_x64_leaf_zpreds/8, xa_be_x64_leaf_zdef/10, xa_be_x64_leaf_bind_p/6, xa_be_x64_leaf_bwalk/9, xa_be_x64_leaf_bpreds/10, xa_be_x64_leaf_chain_src/3, xa_be_x64_leaf_copy_into_loc_p/3, xa_be_x64_leaf_slot_written_p/2, xa_be_x64_leaf_loc_written_p/2, xa_be_x64_leaf_div_clobber_p/3, xa_be_x64_leaf_ex_at_p/3, xa_be_x64_leaf_rdx_shadow_p/3, xa_be_x64_leaf_in_shadow_p/3, xa_be_x64_leaf_rax_load/2, xa_be_x64_leaf_no_branch_in/3, xa_be_x64_leaf_rdx_zero/2, xa_be_x64_leaf_same_val_p/4, xa_be_x64_leaf_reach_def/3, xa_be_x64_leaf_sdiv_ex/5, xa_be_x64_leaf_guard_pair/4, xa_be_x64_leaf_guard_div_p/3, xa_be_x64_leaf_guard_min/2, xa_be_x64_leaf_guard_min_cc/3, xa_be_x64_leaf_min_reach/4, xa_be_x64_leaf_reach_wl/5, xa_be_x64_leaf_succs/3, xa_be_x64_leaf_rdx_kill_p/1, xa_be_x64_leaf_div_ok_p/3, xa_be_x64_leaf_div_scan/7]).

%% May x86-64 MIR instruction ins write OR leave undefined any EFLAGS bit? An explicit allowlist of non-writers
%% answers nil; every other opcode (every shift and rotate with any count form, ALU, compare, test, multiply,
%% divide, bit scan, ucomisd, call, syscall, and any unknown or future opcode) answers t. Labels are not classified.
xa_be_x64_leaf_flags_may_write_p(Ins) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    (not (is_number(Op) andalso
    al_truthy(xa_be_x64_leaf_in_p(
        Op,
        [
            1,
            2,
            3,
            4,
            14,
            16,
            38,
            39,
            40,
            41,
            42,
            43,
            44,
            45,
            51,
            52,
            56,
            62,
            76,
            79,
            80,
            94,
            95,
            96,
            114,
            115,
            120,
            135,
            136,
            138,
            140,
            141,
            142,
            143,
            144,
            145,
            148,
            187,
            188,
            196,
            197,
            207,
            245,
            246,
            247,
            248
        ]
    )))).

%% May AArch64 MIR instruction ins write OR leave undefined any NZCV bit? Explicit non-writer allowlist (literal
%% opcode names, never a suffix match); `adds-*`, `subs-*`, `cmp-*`, `cmn-*`, `tst-*` (including `tst-bm` and
%% `tst-bm0`), `ccmp-i`, `fcmp-d`, every multiply / divide, every call and every unknown op answer t.
xa_be_a64_leaf_nzcv_may_write_p(Ins) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    (not (is_atom(Op) andalso
    al_truthy(xa_be_x64_leaf_in_p(
        Op,
        [
            nop,
            movz,
            movn,
            movk,
            'mov-rr',
            'neg-r',
            'mvn-r',
            clz,
            rbit,
            rev,
            rev32,
            'add-i',
            'sub-i',
            'add-i12',
            'sub-i12',
            'ror-i32',
            ubfm,
            sbfm,
            'and-bm',
            'orr-bm',
            'eor-bm',
            'and-bm0',
            'orr-bm0',
            'eor-bm0',
            'add-r',
            'sub-r',
            'and-r',
            'bic-r',
            'orr-r',
            'orn-r',
            'eor-r',
            'add-r-lsl',
            'add-r-lsr',
            'add-r-asr',
            'sub-r-lsl',
            'sub-r-lsr',
            'sub-r-asr',
            'and-r-lsl',
            'and-r-lsr',
            'and-r-asr',
            'orr-r-lsl',
            'orr-r-lsr',
            'orr-r-asr',
            'eor-r-lsl',
            'eor-r-lsr',
            'eor-r-asr',
            lslv,
            lsrv,
            asrv,
            rorv,
            rorv32,
            csel,
            csinc,
            csinv,
            csneg,
            cset,
            'ldr-x',
            'str-x',
            'ldr-w',
            'str-w',
            'ldrsw-x',
            'ldr-h',
            'str-h',
            'ldrsh-x',
            'ldr-b',
            'str-b',
            'ldrsb-x',
            'ldr-d',
            'str-d',
            'ldr-s',
            'str-s',
            'ldur-x',
            'stur-x',
            'ldur-w',
            'stur-w',
            'ldursw-x',
            'ldur-h',
            'stur-h',
            'ldursh-x',
            'ldur-b',
            'stur-b',
            'ldursb-x',
            'ldur-d',
            'stur-d',
            'ldur-s',
            'stur-s',
            'ldr-rx',
            'str-rx',
            'ldr-rw',
            'str-rw',
            'ldr-rh',
            'str-rh',
            'ldr-rb',
            'str-rb',
            'ldrsw-rx',
            'ldrsh-rx',
            'ldrsb-rx',
            'ldr-rd',
            'str-rd',
            'ldr-rs',
            'str-rs',
            'ldp-off',
            'stp-off',
            'fcvt-ds',
            'fcvt-sd'
        ]
    )))).

%% Index every label of the code vector: label -> instruction index.
xa_be_leaf_mir_labels(Code, I, LblOp, M) ->
    case (I >= al_len(Code)) of
        true -> M;
        false ->
            Ins = al_at(Code, I),
            xa_be_leaf_mir_labels(
                Code,
                al_wrap((I + 1)),
                LblOp,
                case ((is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= LblOp)) of
                    true -> al_put(M, al_nth(1, Ins), I);
                    false -> M
                end
            )
    end.

%% Map every label to the list of indices of the branches naming it (tpos-fn gives a branch's label position).
xa_be_leaf_mir_preds(Code, I, Isa, M) ->
    case (I >= al_len(Code)) of
        true -> M;
        false ->
            Ins = al_at(Code, I),
            L = xa_be_leaf_mir_br_lbl(Ins, Isa),
            xa_be_leaf_mir_preds(
                Code,
                al_wrap((I + 1)),
                Isa,
                case (L =:= nil orelse L =:= []) of
                    true -> M;
                    false ->
                        al_put(M, L, al_cons(I, case maps:is_key(L, M) of
                    true -> maps:get(L, M, nil);
                    false -> nil
                end))
                end
            )
    end.

%% The label a direct branch names, or nil (x86-64 `jcc`/`jmp`; AArch64 `b`, `bcond`, `cbz`/`cbnz`, `tbz`/`tbnz`).
xa_be_leaf_mir_br_lbl(Ins, Isa) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> nil;
        false -> case (Isa =:= "x86-64") of
            true -> case al_truthy(xa_be_x64_leaf_in_p(al_car(Ins), [5, 6])) of
                true -> al_nth(2, Ins);
                false -> case al_truthy(xa_be_x64_leaf_in_p(al_car(Ins), [7, 8])) of
                    true -> al_nth(1, Ins);
                    false -> nil
                end
            end;
            false -> case (al_car(Ins) =:= b) of
                true -> al_nth(1, Ins);
                false -> case al_truthy(xa_be_x64_leaf_in_p(al_car(Ins), [bcond, cbz, cbnz])) of
                    true -> al_nth(2, Ins);
                    false -> case al_truthy(xa_be_x64_leaf_in_p(al_car(Ins), [tbz, tbnz])) of
                        true -> al_nth(3, Ins);
                        false -> nil
                    end
                end
            end
        end
    end.

%% True when instruction ins ends straight-line flow (no fallthrough): x86-64 `ret`/`jmp`, AArch64 `ret`/`b`.
xa_be_leaf_mir_term_p(Ins, Isa) ->
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            case (Isa =:= "x86-64") of
                true -> xa_be_x64_leaf_in_p(al_car(Ins), [21, 7, 8]);
                false -> xa_be_x64_leaf_in_p(al_car(Ins), [ret, b])
            end;
        false -> nil
    end.

%% True when ins is alignment padding (x86-64 `align16` forms).
xa_be_leaf_mir_pad_p(Ins) ->
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            xa_be_x64_leaf_in_p(al_car(Ins), [51, 191]);
        false -> nil
    end.

%% Index of the instruction before i that can fall through into i (skipping padding), or -1 when none does.
xa_be_leaf_mir_fall_pred(Code, I, Isa) ->
    case (I < 1) of
        true -> -1;
        false -> case al_truthy(xa_be_leaf_mir_pad_p(al_at(Code, al_wrap((I - 1))))) of
            true -> xa_be_leaf_mir_fall_pred(Code, al_wrap((I - 1)), Isa);
            false -> case al_truthy(xa_be_leaf_mir_term_p(al_at(Code, al_wrap((I - 1))), Isa)) of
                true -> -1;
                false -> al_wrap((I - 1))
            end
        end
    end.

%% True when offset off is an 8-byte aligned private frame slot strictly inside [frame-lo, frame-hi) (negative).
xa_be_leaf_priv_slot_p(Off, FrameLo, FrameHi) ->
    (is_number(Off) andalso
        (Off < 0) andalso
        ((Off band 7) =:= 0) andalso
        (Off >= FrameLo) andalso
        (al_wrap((Off + 8)) =< FrameHi)).

%% True when x86-64 MIR ins is legal in a prefix range with private GPR spill bounds [frame-lo, frame-hi): GPR ALU /
%% move / flag / shift, bswap, bsf/bsr, mul/imul, cqo, labels, padding, control flow, and private negative-rbp GPR
%% spills/reloads strictly inside [frame-lo, frame-hi). Positive [rbp + >=0] is NEVER admitted here (handled solely
%% by the Wave 4A-3 caller-stack load verifier). Any FPR/SIMD use, foreign memory access, division, feature-gated
%% `popcnt`/`tzcnt`, or unknown opcode is NON_PRE.
xa_be_x64_leaf_pre_ins_ex_p(Ins, FrameLo, FrameHi) ->
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            case xa_be_x64_leaf_in_p(
                al_car(Ins),
                [
                    0,
                    1,
                    4,
                    5,
                    6,
                    7,
                    8,
                    10,
                    11,
                    12,
                    13,
                    14,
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
                    31,
                    32,
                    33,
                    34,
                    35,
                    36,
                    37,
                    51,
                    52,
                    56,
                    57,
                    58,
                    61,
                    62,
                    63,
                    64,
                    67,
                    76,
                    77,
                    78,
                    137,
                    138,
                    139,
                    140,
                    141,
                    145,
                    148,
                    163,
                    183,
                    191,
                    207,
                    263
                ]
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case (al_car(Ins) =:= 2) of
                        true ->
                            case (al_nth(2, Ins) =:= 5) of
                                true ->
                                    xa_be_leaf_priv_slot_p(al_nth(3, Ins), FrameLo, FrameHi);
                                false -> nil
                            end;
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case al_truthy(xa_be_x64_leaf_in_p(al_car(Ins), [3, 142])) of
                                true ->
                                    case (al_nth(1, Ins) =:= 5) of
                                        true ->
                                            xa_be_leaf_priv_slot_p(al_nth(2, Ins), FrameLo, FrameHi);
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end;
        false -> nil
    end.

%% Legacy 1-arg wrapper for synthetic tests without explicit frame bounds.
xa_be_x64_leaf_pre_ins_p(Ins) ->
    xa_be_x64_leaf_pre_ins_ex_p(Ins, -4096, 0).

%% True when AArch64 MIR ins is legal in a prefix range with private GPR spill bounds [frame-lo, frame-hi): GPR ALU /
%% move / flag ops, rbit, clz, rev, smulh / umulh, mul / madd / msub, labels, control flow, and private negative-x29
%% GPR spills/reloads (`ldur-x`/`stur-x`). Positive [x29 + >=0] is handled solely by the caller-stack verifier.
xa_be_a64_leaf_pre_ins_ex_p(Ins, FrameLo, FrameHi) ->
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            case xa_be_x64_leaf_in_p(
                al_car(Ins),
                [
                    lbl,
                    nop,
                    ret,
                    b,
                    bcond,
                    cbz,
                    cbnz,
                    tbz,
                    tbnz,
                    movz,
                    movn,
                    movk,
                    'mov-rr',
                    'neg-r',
                    'mvn-r',
                    clz,
                    rbit,
                    rev,
                    rev32,
                    'add-i',
                    'sub-i',
                    'add-i12',
                    'sub-i12',
                    'ror-i32',
                    'ror-i64',
                    ubfm,
                    sbfm,
                    'and-bm',
                    'orr-bm',
                    'eor-bm',
                    'and-bm0',
                    'orr-bm0',
                    'eor-bm0',
                    'add-r',
                    'sub-r',
                    'and-r',
                    'bic-r',
                    'orr-r',
                    'orn-r',
                    'eor-r',
                    mul,
                    smulh,
                    umulh,
                    lslv,
                    lsrv,
                    asrv,
                    rorv,
                    rorv32,
                    madd,
                    msub,
                    'add-r-lsl',
                    'add-r-lsr',
                    'add-r-asr',
                    'sub-r-lsl',
                    'sub-r-lsr',
                    'sub-r-asr',
                    'and-r-lsl',
                    'and-r-lsr',
                    'and-r-asr',
                    'orr-r-lsl',
                    'orr-r-lsr',
                    'orr-r-asr',
                    'eor-r-lsl',
                    'eor-r-lsr',
                    'eor-r-asr',
                    'adds-r',
                    'subs-r',
                    'adds-i',
                    'subs-i',
                    'adds-i12',
                    'subs-i12',
                    'cmp-i',
                    'cmn-i',
                    'cmp-i12',
                    'cmn-i12',
                    'tst-bm',
                    'tst-bm0',
                    'cmp-r',
                    'cmp-r-asr63',
                    'tst-r',
                    'cmp-r-lsl',
                    'cmp-r-lsr',
                    'cmp-r-asr',
                    'tst-r-lsl',
                    'tst-r-lsr',
                    'tst-r-asr',
                    'ccmp-i',
                    csel,
                    csinc,
                    csinv,
                    csneg,
                    cset
                ]
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(xa_be_x64_leaf_in_p(al_car(Ins), ['ldur-x', 'stur-x'])) of
                        true ->
                            case (al_nth(2, Ins) =:= 29) of
                                true ->
                                    xa_be_leaf_priv_slot_p(al_nth(3, Ins), FrameLo, FrameHi);
                                false -> nil
                            end;
                        false -> nil
                    end
            end;
        false -> nil
    end.

%% Legacy 1-arg wrapper for synthetic tests.
xa_be_a64_leaf_pre_ins_p(Ins) ->
    xa_be_a64_leaf_pre_ins_ex_p(Ins, -256, 0).

%% Expected byte width of a representation tag on the caller stack (0 for an unknown tag).
xa_be_leaf_tag_stk_sz(Tag) ->
    case (Tag =:= "raw-bool") of
        true -> 1;
        false -> case ((Tag =:= "raw-i32") orelse (Tag =:= "raw-u32")) of
            true -> 4;
            false -> case al_truthy(member(Tag, ["raw-f64", "raw-u64-mod", "tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr"])) of
                true -> 8;
                false -> 0
            end
        end
    end.

%% Lookup a caller-stack descriptor entry `(disp tag sz home)` by exact displacement disp, or nil.
xa_be_leaf_stk_entry(StkDesc, Disp) ->
    case (StkDesc =:= nil orelse StkDesc =:= []) of
        true -> nil;
        false -> case (al_nth(0, al_car(StkDesc)) =:= Disp) of
            true -> al_car(StkDesc);
            false -> xa_be_leaf_stk_entry(al_cdr(StkDesc), Disp)
        end
    end.

%% True when GPR r is an allowed non-frame leaf GPR for isa (`0..15` != 4,5 on x86-64; `0..27` != 18 on AArch64).
xa_be_leaf_stk_gpr_ok_p(R, Isa) ->
    case is_number(R) of
        true ->
            case (Isa =:= "x86-64") of
                true -> ((R >= 0) andalso (R =< 15) andalso (not (R =:= 4)) andalso (not (R =:= 5)));
                false -> ((R >= 0) andalso (R =< 27) andalso (not (R =:= 18)))
            end;
        false -> nil
    end.

%% True when FPR f is an allowed leaf FPR for isa / win64-p (`xmm0..5` Win64, `xmm0..15` SysV, `d0..7`/`d16..31` AArch64).
xa_be_leaf_stk_fpr_ok_p(F, Isa, Win64P) ->
    case is_number(F) of
        true ->
            case (Isa =:= "x86-64") of
                true -> xa_be_x64_leaf_xmm_ok_p(F, Win64P);
                false -> (((F >= 0) andalso (F =< 7)) orelse ((F >= 16) andalso (F =< 31)))
            end;
        false -> nil
    end.

%% True when byte interval `[disp, disp + sz)` overlaps any `(d . s)` in `ranges`.
xa_be_leaf_stk_overlap_p(Disp, Sz, Ranges) ->
    case (Ranges =:= nil orelse Ranges =:= []) of
        true -> nil;
        false -> case ((Disp < al_wrap((al_car(al_car(Ranges)) + al_cdr(al_car(Ranges))))) andalso
            (al_car(al_car(Ranges)) < al_wrap((Disp + Sz)))) of
            true -> true;
            false -> xa_be_leaf_stk_overlap_p(Disp, Sz, al_cdr(Ranges))
        end
    end.

%% True when every non-dead entry of `stk-desc` appears in `loaded`.
xa_be_leaf_stk_all_loaded_p(StkDesc, Loaded) ->
    case (StkDesc =:= nil orelse StkDesc =:= []) of
        true -> true;
        false -> case (al_nth(3, al_car(StkDesc)) =:= dead) of
            true -> xa_be_leaf_stk_all_loaded_p(al_cdr(StkDesc), Loaded);
            false -> case maps:is_key(al_nth(0, al_car(StkDesc)), Loaded) of
                true -> xa_be_leaf_stk_all_loaded_p(al_cdr(StkDesc), Loaded);
                false -> nil
            end
        end
    end.

%% True when any instruction in `code` branches directly to label `lbl`.
xa_be_leaf_mir_has_br_to_p(Code, I, Isa, Lbl) ->
    case (I >= al_len(Code)) of
        true -> nil;
        false -> case (xa_be_leaf_mir_br_lbl(al_at(Code, I), Isa) =:= Lbl) of
            true -> true;
            false -> xa_be_leaf_mir_has_br_to_p(Code, al_wrap((I + 1)), Isa, Lbl)
        end
    end.

%% Validate caller-stack descriptor `stk-desc`: distinct non-overlapping displacements >= 16 within ISA encoding
%% limits (signed 32-bit on x86-64, scaled imm12 on AArch64), exact tag/width/alignment, and pairwise-disjoint exact
%% typed homes (`'dead`, `(gpr . r)`, `(fpr . f)`, or `(mem . off)` inside `[frame-lo, frame-hi)`; no `'reg` or
%% duplicate register/slot homes).
xa_be_leaf_stk_desc_ok_p(StkDesc, Isa, FrameLo, FrameHi, Win64P) ->
    xa_be_leaf_stk_desc_loop(StkDesc, Isa, FrameLo, FrameHi, Win64P, #{}, nil, #{}, #{}, #{}).

xa_be_leaf_stk_desc_loop(Xs, Isa, Flo, Fhi, Win64P, Disps, Ranges, Mems, Gprs, Fprs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            E = al_car(Xs),
            Disp = al_nth(0, E),
            Tag = al_nth(1, E),
            Sz = al_nth(2, E),
            Home = al_nth(3, E),
            Esz = xa_be_leaf_tag_stk_sz(Tag),
            DispOk = case (Isa =:= "x86-64") of
                true ->
                    case al_truthy(xa_be_x64_leaf_i32_p(Disp)) of
                        true ->
                            ((Disp >= 16) andalso ((Disp band 7) =:= 0));
                        false -> nil
                    end;
                false -> case (Disp >= 16) of true -> xa_be_a64_leaf_scaled_ok_p(Disp, Sz); false -> nil end
            end,
            GprP = ((is_list(Home) andalso Home =/= []) andalso (al_car(Home) =:= gpr)),
            FprP = ((is_list(Home) andalso Home =/= []) andalso (al_car(Home) =:= fpr)),
            MemP = ((is_list(Home) andalso Home =/= []) andalso (al_car(Home) =:= mem)),
            HomeOk = case (Home =:= dead) of
                true -> true;
                false -> case al_truthy(GprP) of
                    true -> case (not (Tag =:= "raw-f64")) of
                        true ->
                            case al_truthy(xa_be_leaf_stk_gpr_ok_p(al_cdr(Home), Isa)) of
                                true ->
                                    (not maps:is_key(al_cdr(Home), Gprs));
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case al_truthy(FprP) of
                        true -> case (Tag =:= "raw-f64") of
                            true ->
                                case al_truthy(xa_be_leaf_stk_fpr_ok_p(al_cdr(Home), Isa, Win64P)) of
                                    true ->
                                        (not maps:is_key(al_cdr(Home), Fprs));
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case al_truthy(MemP) of
                            true -> case al_truthy(xa_be_leaf_priv_slot_p(al_cdr(Home), Flo, Fhi)) of
                                true ->
                                    (not maps:is_key(al_cdr(Home), Mems));
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end,
            case (is_list(E) andalso E =/= []) of
                true ->
                    case (xa_list_len(E) =:= 4) of
                        true ->
                            case is_number(Disp) of
                                true ->
                                    case (Esz > 0) of
                                        true ->
                                            case (Sz =:= Esz) of
                                                true ->
                                                    case al_truthy(DispOk) of
                                                        true ->
                                                            case (not maps:is_key(Disp, Disps)) of
                                                                true ->
                                                                    case (not al_truthy(xa_be_leaf_stk_overlap_p(Disp, Sz, Ranges))) of
                                                                        true ->
                                                                            case al_truthy(HomeOk) of
                                                                                true ->
                                                                                    xa_be_leaf_stk_desc_loop(
                                                                                        al_cdr(Xs),
                                                                                        Isa,
                                                                                        Flo,
                                                                                        Fhi,
                                                                                        Win64P,
                                                                                        al_put(Disps, Disp, true),
                                                                                        al_cons(al_cons(Disp, Sz), Ranges),
                                                                                        case al_truthy(MemP) of
                                                                                            true -> al_put(Mems, al_cdr(Home), true);
                                                                                            false -> Mems
                                                                                        end,
                                                                                        case al_truthy(GprP) of
                                                                                            true -> al_put(Gprs, al_cdr(Home), true);
                                                                                            false -> Gprs
                                                                                        end,
                                                                                        case al_truthy(FprP) of
                                                                                            true -> al_put(Fprs, al_cdr(Home), true);
                                                                                            false -> Fprs
                                                                                        end
                                                                                    );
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
            end
    end.

%% True when x86-64 GPR id r is rsp (4) or rbp (5).
xa_be_leaf_x64_fp_sp_p(R) ->
    ((R =:= 4) orelse (R =:= 5)).

%% Fail-closed check: true when x86-64 MIR instruction `ins` implicitly modifies rsp (`call` 9, `push` 18, `pop` 19,
%% `push-i` 20, `call-r` 59, Win64 stack probe 182), names rsp (4) or rbp (5) in any register operand position, or
%% names 4/5 anywhere in `(cdr ins)` for any opcode outside the known leaf MIR catalogue (including RMW atomics
%% `72`/`73`/`74`, SIMD stores `151`, VSIB `210`/`211`).
xa_be_leaf_x64_touches_fp_sp_p(Ins) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    case (not is_number(Op)) of
        true -> true;
        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [9, 18, 19, 20, 59, 182])) of
            true -> true;
            false -> case al_truthy(xa_be_x64_leaf_in_p(
                Op,
                [0, 5, 6, 7, 8, 21, 51, 52, 83, 86, 87, 88, 89, 90, 91, 94, 116, 117, 152, 168, 184, 185, 191, 195]
            )) of
                true -> nil;
                false -> case al_truthy(xa_be_x64_leaf_in_p(
                    Op,
                    [
                        4,
                        10,
                        11,
                        12,
                        13,
                        16,
                        31,
                        32,
                        33,
                        34,
                        35,
                        36,
                        57,
                        58,
                        61,
                        62,
                        63,
                        64,
                        65,
                        66,
                        67,
                        80,
                        96,
                        115,
                        137,
                        138,
                        141,
                        142,
                        183,
                        207
                    ]
                )) of
                    true -> xa_be_leaf_x64_fp_sp_p(al_nth(1, Ins));
                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [79, 92, 95, 114, 140])) of
                        true -> xa_be_leaf_x64_fp_sp_p(al_nth(2, Ins));
                        false -> case al_truthy(xa_be_x64_leaf_in_p(
                            Op,
                            [
                                1,
                                2,
                                14,
                                22,
                                23,
                                24,
                                25,
                                26,
                                27,
                                28,
                                29,
                                30,
                                37,
                                38,
                                56,
                                69,
                                77,
                                78,
                                135,
                                139,
                                143,
                                163,
                                189,
                                245,
                                261,
                                263
                            ]
                        )) of
                            true -> case xa_be_leaf_x64_fp_sp_p(al_nth(1, Ins)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xa_be_leaf_x64_fp_sp_p(al_nth(2, Ins))
                            end;
                            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [3, 39, 136, 144])) of
                                true -> case xa_be_leaf_x64_fp_sp_p(al_nth(1, Ins)) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        xa_be_leaf_x64_fp_sp_p(al_nth(3, Ins))
                                end;
                                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [76, 145, 196, 197])) of
                                    true -> case xa_be_leaf_x64_fp_sp_p(al_nth(2, Ins)) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            xa_be_leaf_x64_fp_sp_p(al_nth(3, Ins))
                                    end;
                                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [40, 41, 42, 43, 44, 45, 120, 148, 187, 188, 246, 247, 248])) of
                                        true -> case xa_be_leaf_x64_fp_sp_p(al_nth(1, Ins)) of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                case xa_be_leaf_x64_fp_sp_p(al_nth(2, Ins)) of
                                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                    _ ->
                                                        xa_be_leaf_x64_fp_sp_p(al_nth(3, Ins))
                                                end
                                        end;
                                        false -> case xa_be_x64_leaf_in_p(4, al_cdr(Ins)) of
                                            AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                            _ ->
                                                xa_be_x64_leaf_in_p(5, al_cdr(Ins))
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

%% True when AArch64 GPR id r is x29 (29) or x30 (30), resp. also sp/xzr (31).
xa_be_leaf_a64_fp_p(R) ->
    ((R =:= 29) orelse (R =:= 30)).

xa_be_leaf_a64_fp_sp_p(R) ->
    ((R =:= 29) orelse (R =:= 30) orelse (R =:= 31)).

%% Fail-closed check: true when AArch64 MIR instruction `ins` implicitly writes x30 (`bl`/`blr`), names x29/x30 (or
%% sp=31 outside valid XZR positions), or names 29/30/31 anywhere in `(cdr ins)` for any opcode outside the known
%% leaf MIR catalogue (including writeback `stp-pre`/`str-pre`/`ldp-post`/`str-post` and atomics).
xa_be_leaf_a64_touches_fp_sp_p(Ins) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    case (not is_atom(Op)) of
        true -> true;
        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [bl, blr])) of
            true -> true;
            false -> case al_truthy(xa_be_x64_leaf_in_p(
                Op,
                [
                    lbl,
                    nop,
                    ret,
                    b,
                    bcond,
                    'fadd-d',
                    'fsub-d',
                    'fmul-d',
                    'fdiv-d',
                    'fsqrt-d',
                    'frintm-d',
                    'frintp-d',
                    'frintz-d',
                    'fmov-dd',
                    'fcvt-ds',
                    'fcvt-sd',
                    'fmadd-d',
                    'fmsub-d',
                    'fcmp-d',
                    'fcsel-d'
                ]
            )) of
                true -> nil;
                false -> case al_truthy(xa_be_x64_leaf_in_p(
                    Op,
                    [
                        cbz,
                        cbnz,
                        tbz,
                        tbnz,
                        'cmp-i',
                        'cmn-i',
                        'cmp-i12',
                        'cmn-i12',
                        'tst-bm',
                        'tst-bm0',
                        movz,
                        movn,
                        movk,
                        cset,
                        'adr-ldr-x',
                        'fmov-xd'
                    ]
                )) of
                    true -> xa_be_leaf_a64_fp_sp_p(al_nth(1, Ins));
                    false -> case (Op =:= 'ccmp-i') of
                        true -> xa_be_leaf_a64_fp_p(al_nth(1, Ins));
                        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['fmov-dx', 'scvtf-dx'])) of
                            true -> xa_be_leaf_a64_fp_p(al_nth(2, Ins));
                            false -> case al_truthy(xa_be_x64_leaf_in_p(
                                Op,
                                [
                                    'mov-rr',
                                    'neg-r',
                                    'mvn-r',
                                    clz,
                                    rbit,
                                    rev,
                                    rev32,
                                    'add-i',
                                    'sub-i',
                                    'add-i12',
                                    'sub-i12',
                                    'ror-i32',
                                    'ror-i64',
                                    ubfm,
                                    sbfm,
                                    'adds-i',
                                    'subs-i',
                                    'adds-i12',
                                    'subs-i12'
                                ]
                            )) of
                                true -> case xa_be_leaf_a64_fp_sp_p(al_nth(1, Ins)) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xa_be_leaf_a64_fp_sp_p(al_nth(2, Ins))
                                end;
                                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['and-bm', 'orr-bm', 'eor-bm', 'and-bm0', 'orr-bm0', 'eor-bm0'])) of
                                    true -> case xa_be_leaf_a64_fp_sp_p(al_nth(1, Ins)) of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            xa_be_leaf_a64_fp_p(al_nth(2, Ins))
                                    end;
                                    false -> case al_truthy(xa_be_x64_leaf_in_p(
                                        Op,
                                        [
                                            'cmp-r',
                                            'cmp-r-asr63',
                                            'tst-r',
                                            'cmp-r-lsl',
                                            'cmp-r-lsr',
                                            'cmp-r-asr',
                                            'tst-r-lsl',
                                            'tst-r-lsr',
                                            'tst-r-asr'
                                        ]
                                    )) of
                                        true -> case xa_be_leaf_a64_fp_p(al_nth(1, Ins)) of
                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                            _ ->
                                                xa_be_leaf_a64_fp_p(al_nth(2, Ins))
                                        end;
                                        false -> case al_truthy(xa_be_x64_leaf_in_p(
                                            Op,
                                            [
                                                'add-r',
                                                'sub-r',
                                                'and-r',
                                                'bic-r',
                                                'orr-r',
                                                'orn-r',
                                                'eor-r',
                                                mul,
                                                smulh,
                                                umulh,
                                                lslv,
                                                lsrv,
                                                asrv,
                                                rorv,
                                                rorv32,
                                                sdiv,
                                                udiv,
                                                'add-r-lsl',
                                                'add-r-lsr',
                                                'add-r-asr',
                                                'sub-r-lsl',
                                                'sub-r-lsr',
                                                'sub-r-asr',
                                                'and-r-lsl',
                                                'and-r-lsr',
                                                'and-r-asr',
                                                'orr-r-lsl',
                                                'orr-r-lsr',
                                                'orr-r-asr',
                                                'eor-r-lsl',
                                                'eor-r-lsr',
                                                'eor-r-asr',
                                                'adds-r',
                                                'subs-r',
                                                csel,
                                                csinc,
                                                csinv,
                                                csneg
                                            ]
                                        )) of
                                            true -> case xa_be_leaf_a64_fp_sp_p(al_nth(1, Ins)) of
                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                _ ->
                                                    case xa_be_leaf_a64_fp_p(al_nth(2, Ins)) of
                                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                        _ ->
                                                            xa_be_leaf_a64_fp_p(al_nth(3, Ins))
                                                    end
                                            end;
                                            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [madd, msub])) of
                                                true -> case xa_be_leaf_a64_fp_sp_p(al_nth(1, Ins)) of
                                                    AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                    _ ->
                                                        case xa_be_leaf_a64_fp_p(al_nth(2, Ins)) of
                                                            AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                            _ ->
                                                                case xa_be_leaf_a64_fp_p(al_nth(3, Ins)) of
                                                                    AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                    _ ->
                                                                        xa_be_leaf_a64_fp_p(al_nth(4, Ins))
                                                                end
                                                        end
                                                end;
                                                false -> case al_truthy(xa_be_x64_leaf_in_p(
                                                    Op,
                                                    [
                                                        'ldr-x',
                                                        'ldr-w',
                                                        'ldrsw-x',
                                                        'ldr-h',
                                                        'ldrsh-x',
                                                        'ldr-b',
                                                        'ldrsb-x',
                                                        'ldur-x',
                                                        'ldur-w',
                                                        'ldursw-x',
                                                        'ldur-h',
                                                        'ldursh-x',
                                                        'ldur-b',
                                                        'ldursb-x'
                                                    ]
                                                )) of
                                                    true -> case xa_be_leaf_a64_fp_sp_p(al_nth(1, Ins)) of
                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                        _ ->
                                                            xa_be_leaf_a64_fp_sp_p(al_nth(2, Ins))
                                                    end;
                                                    false -> case al_truthy(xa_be_x64_leaf_in_p(
                                                        Op,
                                                        ['str-x', 'str-w', 'str-h', 'str-b', 'stur-x', 'stur-w', 'stur-h', 'stur-b']
                                                    )) of
                                                        true -> case xa_be_leaf_a64_fp_p(al_nth(1, Ins)) of
                                                            AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                            _ ->
                                                                xa_be_leaf_a64_fp_sp_p(al_nth(2, Ins))
                                                        end;
                                                        false -> case al_truthy(xa_be_x64_leaf_in_p(
                                                            Op,
                                                            ['ldr-d', 'ldr-s', 'ldur-d', 'ldur-s', 'str-d', 'str-s', 'stur-d', 'stur-s']
                                                        )) of
                                                            true -> xa_be_leaf_a64_fp_sp_p(al_nth(2, Ins));
                                                            false -> case al_truthy(xa_be_x64_leaf_in_p(
                                                                Op,
                                                                ['ldr-rx', 'ldr-rw', 'ldr-rh', 'ldr-rb', 'ldrsw-rx', 'ldrsh-rx', 'ldrsb-rx']
                                                            )) of
                                                                true -> case xa_be_leaf_a64_fp_sp_p(al_nth(1, Ins)) of
                                                                    AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                    _ ->
                                                                        case xa_be_leaf_a64_fp_sp_p(al_nth(2, Ins)) of
                                                                            AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                            _ ->
                                                                                xa_be_leaf_a64_fp_sp_p(al_nth(3, Ins))
                                                                        end
                                                                end;
                                                                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['str-rx', 'str-rw', 'str-rh', 'str-rb'])) of
                                                                    true -> case xa_be_leaf_a64_fp_p(al_nth(1, Ins)) of
                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                        _ ->
                                                                            case xa_be_leaf_a64_fp_sp_p(al_nth(2, Ins)) of
                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                _ ->
                                                                                    xa_be_leaf_a64_fp_sp_p(al_nth(3, Ins))
                                                                            end
                                                                    end;
                                                                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['ldr-rd', 'ldr-rs', 'str-rd', 'str-rs'])) of
                                                                        true -> case xa_be_leaf_a64_fp_sp_p(al_nth(2, Ins)) of
                                                                            AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                            _ ->
                                                                                xa_be_leaf_a64_fp_sp_p(al_nth(3, Ins))
                                                                        end;
                                                                        false -> case (Op =:= 'ldp-off') of
                                                                            true -> case xa_be_leaf_a64_fp_sp_p(al_nth(1, Ins)) of
                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                _ ->
                                                                                    case xa_be_leaf_a64_fp_sp_p(al_nth(2, Ins)) of
                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                        _ ->
                                                                                            xa_be_leaf_a64_fp_sp_p(al_nth(3, Ins))
                                                                                    end
                                                                            end;
                                                                            false -> case (Op =:= 'stp-off') of
                                                                                true -> case xa_be_leaf_a64_fp_p(al_nth(1, Ins)) of
                                                                                    AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                    _ ->
                                                                                        case xa_be_leaf_a64_fp_p(al_nth(2, Ins)) of
                                                                                            AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                            _ ->
                                                                                                xa_be_leaf_a64_fp_sp_p(al_nth(3, Ins))
                                                                                        end
                                                                                end;
                                                                                false -> case xa_be_x64_leaf_in_p(29, al_cdr(Ins)) of
                                                                                    AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                    _ ->
                                                                                        case xa_be_x64_leaf_in_p(30, al_cdr(Ins)) of
                                                                                            AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                            _ ->
                                                                                                xa_be_x64_leaf_in_p(31, al_cdr(Ins))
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

%% Classify an x86-64 instruction touching rbp (5) as a memory base or index: `('load . disp)`, `('store . disp)`,
%% `('bad . 0)` (indexed/lea rbp), or nil when it does not address via rbp.
xa_be_leaf_x64_rbp_mem(Ins) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    case (not is_number(Op)) of
        true -> nil;
        false -> case (al_truthy(xa_be_x64_leaf_in_p(Op, [2, 38, 95, 114, 135, 143, 245])) andalso
            (al_nth(2, Ins) =:= 5)) of
            true -> al_cons(load, al_nth(3, Ins));
            false -> case (al_truthy(xa_be_x64_leaf_in_p(Op, [3, 39, 96, 115, 136, 142, 144])) andalso
                (al_nth(1, Ins) =:= 5)) of
                true -> al_cons(store, al_nth(2, Ins));
                false -> case (al_truthy(xa_be_x64_leaf_in_p(Op, [14, 40, 42, 44, 120, 148, 187, 196, 197, 246, 247])) andalso
                    ((al_nth(2, Ins) =:= 5) orelse
                        ((xa_list_len(Ins) > 3) andalso (not (Op =:= 14)) andalso (al_nth(3, Ins) =:= 5)))) of
                    true -> al_cons(bad, 0);
                    false -> case (al_truthy(xa_be_x64_leaf_in_p(Op, [41, 43, 45, 188, 248])) andalso
                        ((al_nth(1, Ins) =:= 5) orelse (al_nth(2, Ins) =:= 5))) of
                        true -> al_cons(bad, 0);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Classify an AArch64 instruction touching x29 (29) as a memory base: `('load . disp)`, `('store . disp)`,
%% `('bad . 0)` (pair/register-offset x29), or nil when it does not address via x29.
xa_be_leaf_a64_fp_mem(Ins) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    case (not is_atom(Op)) of
        true -> nil;
        false -> case (al_truthy(xa_be_x64_leaf_in_p(
                Op,
                [
                    'ldr-x',
                    'ldr-w',
                    'ldrsw-x',
                    'ldr-h',
                    'ldrsh-x',
                    'ldr-b',
                    'ldrsb-x',
                    'ldr-d',
                    'ldr-s',
                    'ldur-x',
                    'ldur-w',
                    'ldursw-x',
                    'ldur-h',
                    'ldursh-x',
                    'ldur-b',
                    'ldursb-x',
                    'ldur-d',
                    'ldur-s'
                ]
            )) andalso
            (al_nth(2, Ins) =:= 29)) of
            true -> al_cons(load, al_nth(3, Ins));
            false -> case (al_truthy(xa_be_x64_leaf_in_p(
                    Op,
                    [
                        'str-x',
                        'str-w',
                        'str-h',
                        'str-b',
                        'str-d',
                        'str-s',
                        'stur-x',
                        'stur-w',
                        'stur-h',
                        'stur-b',
                        'stur-d',
                        'stur-s'
                    ]
                )) andalso
                (al_nth(2, Ins) =:= 29)) of
                true -> al_cons(store, al_nth(3, Ins));
                false -> case (al_truthy(xa_be_x64_leaf_in_p(Op, ['ldp-off', 'stp-off', 'ldp-d-off', 'stp-d-off'])) andalso
                    (al_nth(3, Ins) =:= 29)) of
                    true -> al_cons(bad, 0);
                    false -> case (al_truthy(xa_be_x64_leaf_in_p(
                            Op,
                            [
                                'ldr-rx',
                                'str-rx',
                                'ldr-rw',
                                'str-rw',
                                'ldr-rh',
                                'str-rh',
                                'ldr-rb',
                                'str-rb',
                                'ldrsw-rx',
                                'ldrsh-rx',
                                'ldrsb-rx',
                                'ldr-rd',
                                'str-rd',
                                'ldr-rs',
                                'str-rs'
                            ]
                        )) andalso
                        ((al_nth(2, Ins) =:= 29) orelse (al_nth(3, Ins) =:= 29))) of
                        true -> al_cons(bad, 0);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Slice elements [i, vec-len(v)) of vector v as a list.
xa_be_leaf_vec_slice(V, I) ->
    xa_be_leaf_vec_slice_acc(V, I, nil).

xa_be_leaf_vec_slice_acc(V, I, Acc) ->
    case (I >= al_len(V)) of
        true -> lists:reverse(Acc);
        false -> xa_be_leaf_vec_slice_acc(V, al_wrap((I + 1)), al_cons(al_at(V, I), Acc))
    end.

%% Fail-closed AArch64 GPR read classifier for scratch-liveness verification (`ret` implicitly reads x0..x7 and
%% x19..x30; `cbz`/`cbnz`/`tbz`/`tbnz` read pos 1; unknown opcodes answer t).
xa_be_a64_leaf_reads_gpr_p(Ins, R) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    case (not is_atom(Op)) of
        true -> true;
        false -> case al_truthy(xa_be_x64_leaf_in_p(
            Op,
            [
                lbl,
                nop,
                b,
                bcond,
                'fadd-d',
                'fsub-d',
                'fmul-d',
                'fdiv-d',
                'fsqrt-d',
                'frintm-d',
                'frintp-d',
                'frintz-d',
                'fmov-dd',
                'fcvt-ds',
                'fcvt-sd',
                'fmadd-d',
                'fmsub-d',
                'fcmp-d',
                'fcsel-d',
                movz,
                movn,
                cset,
                'adr-ldr-x',
                'fmov-xd'
            ]
        )) of
            true -> nil;
            false -> case (Op =:= ret) of
                true -> (((R >= 0) andalso (R =< 7)) orelse ((R >= 19) andalso (R =< 30)));
                false -> case al_truthy(xa_be_x64_leaf_in_p(
                    Op,
                    [movk, cbz, cbnz, tbz, tbnz, 'cmp-i', 'cmn-i', 'cmp-i12', 'cmn-i12', 'tst-bm', 'tst-bm0', 'ccmp-i']
                )) of
                    true -> (al_nth(1, Ins) =:= R);
                    false -> case al_truthy(xa_be_x64_leaf_in_p(
                        Op,
                        [
                            'mov-rr',
                            'neg-r',
                            'mvn-r',
                            clz,
                            rbit,
                            rev,
                            rev32,
                            'add-i',
                            'sub-i',
                            'add-i12',
                            'sub-i12',
                            'ror-i32',
                            'ror-i64',
                            ubfm,
                            sbfm,
                            'and-bm',
                            'orr-bm',
                            'eor-bm',
                            'and-bm0',
                            'orr-bm0',
                            'eor-bm0',
                            'adds-i',
                            'subs-i',
                            'adds-i12',
                            'subs-i12',
                            'fmov-dx',
                            'scvtf-dx',
                            'ldr-x',
                            'ldr-w',
                            'ldrsw-x',
                            'ldr-h',
                            'ldrsh-x',
                            'ldr-b',
                            'ldrsb-x',
                            'ldur-x',
                            'ldur-w',
                            'ldursw-x',
                            'ldur-h',
                            'ldursh-x',
                            'ldur-b',
                            'ldursb-x',
                            'ldr-d',
                            'ldr-s',
                            'ldur-d',
                            'ldur-s',
                            'str-d',
                            'str-s',
                            'stur-d',
                            'stur-s'
                        ]
                    )) of
                        true -> (al_nth(2, Ins) =:= R);
                        false -> case al_truthy(xa_be_x64_leaf_in_p(
                            Op,
                            [
                                'cmp-r',
                                'cmp-r-asr63',
                                'tst-r',
                                'cmp-r-lsl',
                                'cmp-r-lsr',
                                'cmp-r-asr',
                                'tst-r-lsl',
                                'tst-r-lsr',
                                'tst-r-asr',
                                'str-x',
                                'str-w',
                                'str-h',
                                'str-b',
                                'stur-x',
                                'stur-w',
                                'stur-h',
                                'stur-b'
                            ]
                        )) of
                            true -> ((al_nth(1, Ins) =:= R) orelse (al_nth(2, Ins) =:= R));
                            false -> case al_truthy(xa_be_x64_leaf_in_p(
                                Op,
                                [
                                    'add-r',
                                    'sub-r',
                                    'and-r',
                                    'bic-r',
                                    'orr-r',
                                    'orn-r',
                                    'eor-r',
                                    mul,
                                    smulh,
                                    umulh,
                                    lslv,
                                    lsrv,
                                    asrv,
                                    rorv,
                                    rorv32,
                                    sdiv,
                                    udiv,
                                    'add-r-lsl',
                                    'add-r-lsr',
                                    'add-r-asr',
                                    'sub-r-lsl',
                                    'sub-r-lsr',
                                    'sub-r-asr',
                                    'and-r-lsl',
                                    'and-r-lsr',
                                    'and-r-asr',
                                    'orr-r-lsl',
                                    'orr-r-lsr',
                                    'orr-r-asr',
                                    'eor-r-lsl',
                                    'eor-r-lsr',
                                    'eor-r-asr',
                                    'adds-r',
                                    'subs-r',
                                    csel,
                                    csinc,
                                    csinv,
                                    csneg,
                                    'ldr-rx',
                                    'ldr-rw',
                                    'ldr-rh',
                                    'ldr-rb',
                                    'ldrsw-rx',
                                    'ldrsh-rx',
                                    'ldrsb-rx',
                                    'ldr-rd',
                                    'ldr-rs',
                                    'str-rd',
                                    'str-rs'
                                ]
                            )) of
                                true -> ((al_nth(2, Ins) =:= R) orelse (al_nth(3, Ins) =:= R));
                                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['str-rx', 'str-rw', 'str-rh', 'str-rb'])) of
                                    true -> ((al_nth(1, Ins) =:= R) orelse (al_nth(2, Ins) =:= R) orelse (al_nth(3, Ins) =:= R));
                                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [madd, msub])) of
                                        true -> ((al_nth(2, Ins) =:= R) orelse (al_nth(3, Ins) =:= R) orelse (al_nth(4, Ins) =:= R));
                                        false -> case (Op =:= 'ldp-off') of
                                            true -> (al_nth(3, Ins) =:= R);
                                            false -> case (Op =:= 'stp-off') of
                                                true -> ((al_nth(1, Ins) =:= R) orelse (al_nth(2, Ins) =:= R) orelse (al_nth(3, Ins) =:= R));
                                                false -> true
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

%% True when AArch64 MIR instruction `ins` unconditionally overwrites all of GPR `r` without reading `r`.
xa_be_a64_leaf_pure_def_gpr_p(Ins, R) ->
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            case (not al_truthy(xa_be_a64_leaf_reads_gpr_p(Ins, R))) of
                true ->
                    begin
                        Op = al_car(Ins),
                        case ((Op =:= 'ldp-off') andalso ((al_nth(1, Ins) =:= R) orelse (al_nth(2, Ins) =:= R))) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case al_truthy(xa_be_x64_leaf_in_p(
                                    Op,
                                    [
                                        movz,
                                        movn,
                                        'mov-rr',
                                        'neg-r',
                                        'mvn-r',
                                        clz,
                                        rbit,
                                        rev,
                                        rev32,
                                        'add-i',
                                        'sub-i',
                                        'add-i12',
                                        'sub-i12',
                                        'ror-i32',
                                        'ror-i64',
                                        ubfm,
                                        sbfm,
                                        'and-bm',
                                        'orr-bm',
                                        'eor-bm',
                                        'and-bm0',
                                        'orr-bm0',
                                        'eor-bm0',
                                        'add-r',
                                        'sub-r',
                                        'and-r',
                                        'bic-r',
                                        'orr-r',
                                        'orn-r',
                                        'eor-r',
                                        mul,
                                        smulh,
                                        umulh,
                                        lslv,
                                        lsrv,
                                        asrv,
                                        rorv,
                                        rorv32,
                                        sdiv,
                                        udiv,
                                        madd,
                                        msub,
                                        'add-r-lsl',
                                        'add-r-lsr',
                                        'add-r-asr',
                                        'sub-r-lsl',
                                        'sub-r-lsr',
                                        'sub-r-asr',
                                        'and-r-lsl',
                                        'and-r-lsr',
                                        'and-r-asr',
                                        'orr-r-lsl',
                                        'orr-r-lsr',
                                        'orr-r-asr',
                                        'eor-r-lsl',
                                        'eor-r-lsr',
                                        'eor-r-asr',
                                        'adds-r',
                                        'subs-r',
                                        'adds-i',
                                        'subs-i',
                                        'adds-i12',
                                        'subs-i12',
                                        csel,
                                        csinc,
                                        csinv,
                                        csneg,
                                        cset,
                                        'adr-ldr-x',
                                        'fmov-xd',
                                        'ldr-x',
                                        'ldr-w',
                                        'ldrsw-x',
                                        'ldr-h',
                                        'ldrsh-x',
                                        'ldr-b',
                                        'ldrsb-x',
                                        'ldur-x',
                                        'ldur-w',
                                        'ldursw-x',
                                        'ldur-h',
                                        'ldursh-x',
                                        'ldur-b',
                                        'ldursb-x',
                                        'ldr-rx',
                                        'ldr-rw',
                                        'ldr-rh',
                                        'ldr-rb',
                                        'ldrsw-rx',
                                        'ldrsh-rx',
                                        'ldrsb-rx'
                                    ]
                                )) of
                                    true ->
                                        (al_nth(1, Ins) =:= R);
                                    false -> nil
                                end
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Prove AArch64 GPR `r` (specifically `x16` after a spilled `raw-f64` copy pair) is never read before being
%% defined on any reachable path from index `start` (catches `ret`, branch, ALU, move, store, and unknown-op reads).
xa_be_a64_leaf_reg_dead_p(Code, Start, R, Lbls, Bail) ->
    xa_be_a64_leaf_reg_dead_wl(Code, [Start], R, Lbls, Bail, #{}).

xa_be_a64_leaf_reg_dead_wl(Code, Wl, R, Lbls, Bail, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false ->
            I = al_car(Wl),
            Rest = al_cdr(Wl),
            case maps:is_key(I, Seen) of
                true -> xa_be_a64_leaf_reg_dead_wl(Code, Rest, R, Lbls, Bail, Seen);
                false -> case ((I < 0) orelse (I >= al_len(Code))) of
                    true -> nil;
                    false -> Ins = al_at(Code, I),
                    Op = case (is_list(Ins) andalso Ins =/= []) of
                        true -> al_car(Ins);
                        false -> nil
                    end,
                    S1 = al_put(Seen, I, true),
                    L = xa_be_leaf_mir_br_lbl(Ins, "aarch64"),
                    BailP = ((not (Bail =:= nil orelse Bail =:= [])) andalso (L =:= Bail)),
                    case (not is_atom(Op)) of
                        true -> nil;
                        false -> case (Op =:= lbl) of
                            true -> xa_be_a64_leaf_reg_dead_wl(Code, al_cons(al_wrap((I + 1)), Rest), R, Lbls, Bail, S1);
                            false -> case al_truthy(xa_be_a64_leaf_reads_gpr_p(Ins, R)) of
                                true -> nil;
                                false -> case (Op =:= ret) of
                                    true -> xa_be_a64_leaf_reg_dead_wl(Code, Rest, R, Lbls, Bail, S1);
                                    false -> case (Op =:= b) of
                                        true -> case al_truthy(BailP) of
                                            true -> case (R =:= 16) of
                                                true -> xa_be_a64_leaf_reg_dead_wl(Code, Rest, R, Lbls, Bail, S1);
                                                false -> nil
                                            end;
                                            false -> case maps:is_key(L, Lbls) of
                                                true -> xa_be_a64_leaf_reg_dead_wl(Code, al_cons(maps:get(L, Lbls, nil), Rest), R, Lbls, Bail, S1);
                                                false -> nil
                                            end
                                        end;
                                        false -> case (not (L =:= nil orelse L =:= [])) of
                                            true -> case al_truthy(BailP) of
                                                true -> case (R =:= 16) of
                                                    true -> xa_be_a64_leaf_reg_dead_wl(Code, al_cons(al_wrap((I + 1)), Rest), R, Lbls, Bail, S1);
                                                    false -> nil
                                                end;
                                                false -> case maps:is_key(L, Lbls) of
                                                    true -> xa_be_a64_leaf_reg_dead_wl(
                                                        Code,
                                                        [al_wrap((I + 1)) | al_cons(maps:get(L, Lbls, nil), Rest)],
                                                        R,
                                                        Lbls,
                                                        Bail,
                                                        S1
                                                    );
                                                    false -> nil
                                                end
                                            end;
                                            false -> case al_truthy(xa_be_a64_leaf_pure_def_gpr_p(Ins, R)) of
                                                true -> xa_be_a64_leaf_reg_dead_wl(Code, Rest, R, Lbls, Bail, S1);
                                                false -> xa_be_a64_leaf_reg_dead_wl(Code, al_cons(al_wrap((I + 1)), Rest), R, Lbls, Bail, S1)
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

%% True when GPR dst satisfies the exact descriptor home for an integer/bool/ptr stack load (`scratch` for spilled homes;
%% `'reg` wildcard is never admitted).
xa_be_leaf_stk_gpr_home_ok_p(Dst, Home, Isa, Scratch) ->
    case al_truthy(xa_be_leaf_stk_gpr_ok_p(Dst, Isa)) of
        true ->
            case ((is_list(Home) andalso Home =/= []) andalso (al_car(Home) =:= gpr)) of
                true -> (Dst =:= al_cdr(Home));
                false -> case ((is_list(Home) andalso Home =/= []) andalso (al_car(Home) =:= mem)) of
                    true -> (Dst =:= Scratch);
                    false -> nil
                end
            end;
        false -> nil
    end.

%% True when x86-64 MIR instruction `ins` is one straight-line in-place `r11` tag-conversion op.
xa_be_leaf_x64_r11_conv_p(Ins) ->
    ((Ins =:= [34, 11, 3]) orelse
        (Ins =:= [28, 11, 11]) orelse
        (Ins =:= [10, 11, 0]) orelse
        (Ins =:= [140, "ne", 11]) orelse
        (Ins =:= [141, 11]) orelse
        (Ins =:= [56, 11, 11])).

%% Index immediately after `(3 5 off 11)` following 0..fuel straight-line r11 tag-conversion ops, or -1 on mismatch.
xa_be_leaf_x64_mem_store_end(Code, J, Off, Fuel) ->
    case ((J >= al_len(Code)) orelse (Fuel < 0)) of
        true -> -1;
        false -> case (al_at(Code, J) =:= [3, 5, Off, 11]) of
            true -> al_wrap((J + 1));
            false -> case al_truthy(xa_be_leaf_x64_r11_conv_p(al_at(Code, J))) of
                true -> xa_be_leaf_x64_mem_store_end(Code, al_wrap((J + 1)), Off, al_wrap((Fuel - 1)));
                false -> -1
            end
        end
    end.

%% Legacy boolean wrapper for spilled non-f64 x86-64 store verification.
xa_be_leaf_x64_mem_store_ok_p(Code, J, Off, Fuel) ->
    (xa_be_leaf_x64_mem_store_end(Code, J, Off, Fuel) > 0).

%% Verify a spilled non-f64 x86-64 caller-stack unit from conversion start j0: exact store `(3 5 off 11)` after 0..4
%% straight-line r11 conversions AND `r11` provably dead on every path after that store; returns end index or -1.
xa_be_leaf_x64_mem_unit_end(Code, J0, Off, Tails) ->
    End = xa_be_leaf_x64_mem_store_end(Code, J0, Off, 4),
    case ((End > 0) andalso
        al_truthy(xa_be_x64_leaf_r11_dead_p(xa_be_leaf_vec_slice(Code, End), 11, Tails, #{}))) of
        true -> End;
        false -> -1
    end.

%% True when AArch64 MIR instruction `ins` is one straight-line in-place `x16` tag-conversion op.
xa_be_leaf_a64_x16_conv_p(Ins) ->
    case case (is_list(Ins) andalso Ins =/= []) of
        true ->
            case al_truthy(xa_be_x64_leaf_in_p(al_car(Ins), [ubfm, sbfm])) of
                true ->
                    ((al_nth(1, Ins) =:= 16) andalso (al_nth(2, Ins) =:= 16));
                false -> nil
            end;
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Ins =:= ['tst-bm', 16, 0, 7]) orelse
                (Ins =:= ['cmp-i', 16, 0]) orelse
                (Ins =:= [cset, 16, "ne"]))
    end.

%% Index immediately after `(stur-x 16 29 off)` following 0..fuel straight-line x16 tag-conversion ops, or -1.
xa_be_leaf_a64_mem_store_end(Code, J, Off, Fuel) ->
    case ((J >= al_len(Code)) orelse (Fuel < 0)) of
        true -> -1;
        false -> case (al_at(Code, J) =:= ['stur-x', 16, 29, Off]) of
            true -> al_wrap((J + 1));
            false -> case al_truthy(xa_be_leaf_a64_x16_conv_p(al_at(Code, J))) of
                true -> xa_be_leaf_a64_mem_store_end(Code, al_wrap((J + 1)), Off, al_wrap((Fuel - 1)));
                false -> -1
            end
        end
    end.

%% Legacy boolean wrapper for spilled non-f64 AArch64 store verification.
xa_be_leaf_a64_mem_store_ok_p(Code, J, Off, Fuel) ->
    (xa_be_leaf_a64_mem_store_end(Code, J, Off, Fuel) > 0).

%% Verify a spilled non-f64 AArch64 caller-stack unit from conversion start j0: exact store `(stur-x 16 29 off)`
%% after 0..3 straight-line x16 conversions AND `x16` provably dead on every path after that store; returns end or -1.
xa_be_leaf_a64_mem_unit_end(Code, J0, Off, Lbls, Bail) ->
    End = xa_be_leaf_a64_mem_store_end(Code, J0, Off, 3),
    case ((End > 0) andalso al_truthy(xa_be_a64_leaf_reg_dead_p(Code, End, 16, Lbls, Bail))) of
        true -> End;
        false -> -1
    end.

%% True when any register id in list `rs` is already present in map `m`.
xa_be_leaf_any_in_map_p(Rs, M) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Rs), M) of
            true -> true;
            false -> xa_be_leaf_any_in_map_p(al_cdr(Rs), M)
        end
    end.

%% Verify an x86-64 caller-stack access at index i (Section 3.5): returns 0 when code[i] does not touch [rbp + >=0]
%% (and does not illegally touch rsp/rbp), `(list unit-len disp written-gprs home-gpr)` when it is a verified read-only
%% caller-stack load unit (`raw-i32` mov-rm32+movsx-rr pair, spilled `raw-f64` r11 pair, spilled non-f64 unit with
%% scratch-dead walk after its store, or exact-width load into its exact descriptor home), or 'bad on any violation.
xa_be_leaf_x64_stk_at(Code, I, StkDesc, Flo, Fhi, Win64P, Tails) ->
    Ins = al_at(Code, I),
    Rm = xa_be_leaf_x64_rbp_mem(Ins),
    case (Rm =:= nil orelse Rm =:= []) of
        true -> case al_truthy(xa_be_leaf_x64_touches_fp_sp_p(Ins)) of
            true -> bad;
            false -> 0
        end;
        false -> case (al_car(Rm) =:= bad) of
            true -> bad;
            false -> case ((not is_number(al_cdr(Rm))) orelse (al_cdr(Rm) < 0)) of
                true -> Op = al_car(Ins),
                case (is_number(al_cdr(Rm)) andalso
                    al_truthy(xa_be_leaf_priv_slot_p(al_cdr(Rm), Flo, Fhi)) andalso
                    (((Op =:= 2) andalso (not al_truthy(xa_be_leaf_x64_fp_sp_p(al_nth(1, Ins))))) orelse
                        ((Op =:= 3) andalso (not al_truthy(xa_be_leaf_x64_fp_sp_p(al_nth(3, Ins))))) orelse
                        (Op =:= 95) orelse
                        (Op =:= 96) orelse
                        (Op =:= 142))) of
                    true -> 0;
                    false -> bad
                end;
                false -> case (al_car(Rm) =:= store) of
                    true -> bad;
                    false -> Op_1 = al_car(Ins),
                    Disp = al_cdr(Rm),
                    E = xa_be_leaf_stk_entry(StkDesc, Disp),
                    case ((E =:= nil orelse E =:= []) orelse (al_nth(3, E) =:= dead)) of
                        true -> bad;
                        false ->
                            Tag = al_nth(1, E),
                            Home = al_nth(3, E),
                            Nx = case (al_wrap((I + 1)) < al_len(Code)) of
                                true -> al_at(Code, al_wrap((I + 1)));
                                false -> nil
                            end,
                            case (Tag =:= "raw-i32") of
                                true -> case ((Op_1 =:= 135) andalso
                                    al_truthy(xa_be_leaf_stk_gpr_ok_p(al_nth(1, Ins), "x86-64")) andalso
                                    (is_list(Nx) andalso Nx =/= []) andalso
                                    (al_car(Nx) =:= 145) andalso
                                    (al_nth(1, Nx) =:= 32) andalso
                                    (al_nth(3, Nx) =:= al_nth(1, Ins)) andalso
                                    al_truthy(xa_be_leaf_stk_gpr_home_ok_p(al_nth(2, Nx), Home, "x86-64", 11))) of
                                    true ->
                                        Treg = al_nth(1, Ins),
                                        Dreg = al_nth(2, Nx),
                                        case ((is_list(Home) andalso Home =/= []) andalso (al_car(Home) =:= mem)) of
                                            true -> End = xa_be_leaf_x64_mem_unit_end(Code, al_wrap((I + 2)), al_cdr(Home), Tails),
                                            case ((End > 0) andalso
                                                ((Treg =:= 11) orelse
                                                    al_truthy(xa_be_x64_leaf_r11_dead_p(xa_be_leaf_vec_slice(Code, al_wrap((I + 2))), Treg, Tails, #{})))) of
                                                true ->
                                                    [
                                                        al_wrap((End - I)),
                                                        Disp,
                                                        case (Treg =:= 11) of
                                                            true -> [11];
                                                            false -> [Treg, 11]
                                                        end,
                                                        nil
                                                    ];
                                                false -> bad
                                            end;
                                            false -> case ((Treg =:= Dreg) orelse
                                                al_truthy(xa_be_x64_leaf_r11_dead_p(xa_be_leaf_vec_slice(Code, al_wrap((I + 2))), Treg, Tails, #{}))) of
                                                true -> [
                                                    2,
                                                    Disp,
                                                    case (Treg =:= Dreg) of
                                                        true -> [Dreg];
                                                        false -> [Treg, Dreg]
                                                    end,
                                                    Dreg
                                                ];
                                                false -> bad
                                            end
                                        end;
                                    false -> bad
                                end;
                                false -> case (Tag =:= "raw-f64") of
                                    true -> case ((is_list(Home) andalso Home =/= []) andalso (al_car(Home) =:= mem)) of
                                        true -> case ((Ins =:= [2, 11, 5, Disp]) andalso
                                            (Nx =:= [3, 5, al_cdr(Home), 11]) andalso
                                            al_truthy(xa_be_leaf_priv_slot_p(al_cdr(Home), Flo, Fhi)) andalso
                                            al_truthy(xa_be_x64_leaf_r11_dead_p(xa_be_leaf_vec_slice(Code, al_wrap((I + 2))), 11, Tails, #{}))) of
                                            true -> [2, Disp, [11], nil];
                                            false -> bad
                                        end;
                                        false -> case ((Op_1 =:= 95) andalso
                                            al_truthy(xa_be_x64_leaf_xmm_ok_p(al_nth(1, Ins), Win64P)) andalso
                                            (Home =:= al_cons(fpr, al_nth(1, Ins)))) of
                                            true -> [1, Disp, nil, nil];
                                            false -> bad
                                        end
                                    end;
                                    false -> case (((Tag =:= "raw-u32") andalso (Op_1 =:= 135)) orelse
                                        ((Tag =:= "raw-bool") andalso (Op_1 =:= 38)) orelse
                                        ((not (Tag =:= "raw-u32")) andalso (not (Tag =:= "raw-bool")) andalso (Op_1 =:= 2))) of
                                        true -> case al_truthy(xa_be_leaf_stk_gpr_home_ok_p(al_nth(1, Ins), Home, "x86-64", 11)) of
                                            true ->
                                                case ((is_list(Home) andalso Home =/= []) andalso (al_car(Home) =:= mem)) of
                                                    true ->
                                                        End_1 = xa_be_leaf_x64_mem_unit_end(Code, al_wrap((I + 1)), al_cdr(Home), Tails),
                                                        case (End_1 > 0) of
                                                            true -> [al_wrap((End_1 - I)), Disp, [11], nil];
                                                            false -> bad
                                                        end;
                                                    false -> [1, Disp, [al_nth(1, Ins)], al_nth(1, Ins)]
                                                end;
                                            false -> bad
                                        end;
                                        false -> bad
                                    end
                                end
                            end
                    end
                end
            end
        end
    end.

%% Verify an AArch64 caller-stack access at index i (Section 3.5): returns 0, `(list unit-len disp written-gprs home-gpr)`, or 'bad.
xa_be_leaf_a64_stk_at(Code, I, StkDesc, Flo, Fhi, Lbls, Bail) ->
    Ins = al_at(Code, I),
    Rm = xa_be_leaf_a64_fp_mem(Ins),
    case (Rm =:= nil orelse Rm =:= []) of
        true -> case al_truthy(xa_be_leaf_a64_touches_fp_sp_p(Ins)) of
            true -> bad;
            false -> 0
        end;
        false -> case (al_car(Rm) =:= bad) of
            true -> bad;
            false -> case ((not is_number(al_cdr(Rm))) orelse (al_cdr(Rm) < 0)) of
                true -> Op = al_car(Ins),
                case (is_number(al_cdr(Rm)) andalso
                    al_truthy(xa_be_leaf_priv_slot_p(al_cdr(Rm), Flo, Fhi)) andalso
                    (((Op =:= 'ldur-x') andalso (not al_truthy(xa_be_leaf_a64_fp_sp_p(al_nth(1, Ins))))) orelse
                        ((Op =:= 'stur-x') andalso (not al_truthy(xa_be_leaf_a64_fp_p(al_nth(1, Ins))))) orelse
                        (Op =:= 'ldur-d') orelse
                        (Op =:= 'stur-d'))) of
                    true -> 0;
                    false -> bad
                end;
                false -> case (al_car(Rm) =:= store) of
                    true -> bad;
                    false -> Op_1 = al_car(Ins),
                    Disp = al_cdr(Rm),
                    E = xa_be_leaf_stk_entry(StkDesc, Disp),
                    case ((E =:= nil orelse E =:= []) orelse (al_nth(3, E) =:= dead)) of
                        true -> bad;
                        false ->
                            Tag = al_nth(1, E),
                            Home = al_nth(3, E),
                            Nx = case (al_wrap((I + 1)) < al_len(Code)) of
                                true -> al_at(Code, al_wrap((I + 1)));
                                false -> nil
                            end,
                            case (Tag =:= "raw-f64") of
                                true -> case ((is_list(Home) andalso Home =/= []) andalso (al_car(Home) =:= mem)) of
                                    true -> case ((Ins =:= ['ldr-x', 16, 29, Disp]) andalso
                                        (Nx =:= ['stur-x', 16, 29, al_cdr(Home)]) andalso
                                        al_truthy(xa_be_leaf_priv_slot_p(al_cdr(Home), Flo, Fhi)) andalso
                                        al_truthy(xa_be_a64_leaf_reg_dead_p(Code, al_wrap((I + 2)), 16, Lbls, Bail))) of
                                        true -> [2, Disp, [16], nil];
                                        false -> bad
                                    end;
                                    false -> case ((Op_1 =:= 'ldr-d') andalso
                                        al_truthy(xa_be_leaf_stk_fpr_ok_p(al_nth(1, Ins), "aarch64", nil)) andalso
                                        (Home =:= al_cons(fpr, al_nth(1, Ins)))) of
                                        true -> [1, Disp, nil, nil];
                                        false -> bad
                                    end
                                end;
                                false -> case (((Tag =:= "raw-i32") andalso (Op_1 =:= 'ldrsw-x')) orelse
                                    ((Tag =:= "raw-u32") andalso (Op_1 =:= 'ldr-w')) orelse
                                    ((Tag =:= "raw-bool") andalso (Op_1 =:= 'ldr-b')) orelse
                                    ((not (Tag =:= "raw-i32")) andalso
                                        (not (Tag =:= "raw-u32")) andalso
                                        (not (Tag =:= "raw-bool")) andalso
                                        (Op_1 =:= 'ldr-x'))) of
                                    true -> case al_truthy(xa_be_leaf_stk_gpr_home_ok_p(al_nth(1, Ins), Home, "aarch64", 16)) of
                                        true ->
                                            case ((is_list(Home) andalso Home =/= []) andalso (al_car(Home) =:= mem)) of
                                                true ->
                                                    End = xa_be_leaf_a64_mem_unit_end(Code, al_wrap((I + 1)), al_cdr(Home), Lbls, Bail),
                                                    case (End > 0) of
                                                        true -> [al_wrap((End - I)), Disp, [16], nil];
                                                        false -> bad
                                                    end;
                                                false -> [1, Disp, [al_nth(1, Ins)], al_nth(1, Ins)]
                                            end;
                                        false -> bad
                                    end;
                                    false -> bad
                                end
                            end
                    end
                end
            end
        end
    end.

%% Forward OR fixpoint of `touched` (a NON_PRE instruction executed) AND caller-stack load verification (Section 3.5)
%% over the clone CFG from entry (index 0, synthetic incoming `false`). When `div-pre-ok-p` is `t` (passed ONLY after
%% `xa-be-x64-leaf-div-ok-p` / `xa-be-a64-leaf-div-ok-p` proved every division in `code` non-trapping and witness-bound),
%% verified non-trapping `div`/`idiv`/`sdiv`/`udiv` stay replayable in `PRE` (zero memory, zero FP, zero `#DE`).
xa_be_leaf_prefix_ok_ex2_p(Code, Isa, Bail, StkDesc, Flo, Fhi, Win64P, DivPreOkP) ->
    case (not al_truthy(xa_be_leaf_stk_desc_ok_p(StkDesc, Isa, Flo, Fhi, Win64P))) of
        true -> nil;
        false ->
            X64P = (Isa =:= "x86-64"),
            LblOp = case al_truthy(X64P) of
                true -> 0;
                false -> lbl
            end,
            Lbls = xa_be_leaf_mir_labels(Code, 0, LblOp, #{}),
            Tails0 = case al_truthy(X64P) of
                true -> xa_be_x64_leaf_label_tails(xa_be_leaf_vec_slice(Code, 0), #{});
                false -> nil
            end,
            Tails = case (al_truthy(X64P) andalso (not (Bail =:= nil orelse Bail =:= []))) of
                true -> al_put(Tails0, Bail, [[21]]);
                false -> Tails0
            end,
            Ctx = al_vec([Code, Isa, Bail, Lbls, StkDesc, Flo, Fhi, Win64P, Tails, DivPreOkP]),
            Lbl0P = ((al_len(Code) > 0) andalso al_pairp(al_at(Code, 0)) andalso (al_car(al_at(Code, 0)) =:= LblOp)),
            Loop0P = case al_truthy(Lbl0P) of
                true ->
                    case (is_list(StkDesc) andalso StkDesc =/= []) of
                        true ->
                            xa_be_leaf_mir_has_br_to_p(Code, 0, Isa, al_nth(1, al_at(Code, 0)));
                        false -> nil
                    end;
                false -> nil
            end,
            R0 = case al_truthy(Loop0P) of
                true -> fail;
                false ->
                    xa_be_leaf_prefix_blk_ex(
                        Ctx,
                        case al_truthy(Lbl0P) of
                            true -> 1;
                            false -> 0
                        end,
                        nil,
                        true,
                        #{},
                        #{},
                        nil
                    )
            end,
            case (R0 =:= fail) of
                true -> nil;
                false -> xa_be_leaf_prefix_wl_ex(Ctx, R0, al_put(#{}, 0, nil))
            end
    end.

%% Legacy 7-arg entry (unwitnessed divisions remain NON_PRE).
xa_be_leaf_prefix_ok_ex_p(Code, Isa, Bail, StkDesc, Flo, Fhi, Win64P) ->
    xa_be_leaf_prefix_ok_ex2_p(Code, Isa, Bail, StkDesc, Flo, Fhi, Win64P, nil).

%% Legacy 3-arg entry for existing callers/selftests (zero caller-stack slots allowed, divisions NON_PRE).
xa_be_leaf_prefix_ok_p(Code, Isa, Bail) ->
    xa_be_leaf_prefix_ok_ex2_p(Code, Isa, Bail, nil, -4096, 0, nil, nil).

%% Worklist over `(index . touched)` block-start states (every queued block after index 0 runs with in-entry-p = nil).
xa_be_leaf_prefix_wl_ex(Ctx, Wl, St) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false -> I = al_car(al_car(Wl)),
        Tin = al_cdr(al_car(Wl)),
        Old = case maps:is_key(I, St) of
            true -> maps:get(I, St, nil);
            false -> none
        end,
        case ((Old =:= true) orelse ((Old =:= nil) andalso (Tin =:= nil orelse Tin =:= []))) of
            true -> xa_be_leaf_prefix_wl_ex(Ctx, al_cdr(Wl), St);
            false ->
                Nt = case Tin of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (Old =:= true) end,
                R = xa_be_leaf_prefix_blk_ex(Ctx, al_wrap((I + 1)), Nt, nil, nil, nil, al_cdr(Wl)),
                case (R =:= fail) of
                    true -> nil;
                    false -> xa_be_leaf_prefix_wl_ex(Ctx, R, al_put(St, I, Nt))
                end
        end
    end.

%% True when ins is a pure bit-exact entry-parcopy FPR register move (`movsd-xx` / `movdqa` on x86-64, `fmov-dd` on
%% AArch64) touching only allowed volatile FPRs (changes zero MXCSR/FPSR flags and zero memory; Section 3.5 entry
%% parallel copies, admitted strictly while in the entry unpacking prefix `ie-p` before any NON_PRE op).
xa_be_leaf_entry_fpr_copy_p(Ins, Isa, Win64P) ->
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            case (Isa =:= "x86-64") of
                true ->
                    case al_truthy(xa_be_x64_leaf_in_p(al_car(Ins), [94, 152])) of
                        true ->
                            case al_truthy(xa_be_leaf_stk_fpr_ok_p(al_nth(1, Ins), Isa, Win64P)) of
                                true ->
                                    xa_be_leaf_stk_fpr_ok_p(al_nth(2, Ins), Isa, Win64P);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false ->
                    case (al_car(Ins) =:= 'fmov-dd') of
                        true ->
                            case al_truthy(xa_be_leaf_stk_fpr_ok_p(al_nth(1, Ins), Isa, nil)) of
                                true ->
                                    xa_be_leaf_stk_fpr_ok_p(al_nth(2, Ins), Isa, nil);
                                false -> nil
                            end;
                        false -> nil
                    end
            end;
        false -> nil
    end.

%% Walk straight-line code from i with touched state tin, entry-prefix flag ie-p, loaded-displacement map loaded,
%% and loaded-GPR-home map lgprs; returns updated worklist or 'fail on any violation.
xa_be_leaf_prefix_blk_ex(Ctx, I, Tin, IeP, Loaded, Lgprs, Wl) ->
    Code = al_at(Ctx, 0),
    Isa = al_at(Ctx, 1),
    Bail = al_at(Ctx, 2),
    Lbls = al_at(Ctx, 3),
    StkDesc = al_at(Ctx, 4),
    Flo = al_at(Ctx, 5),
    Fhi = al_at(Ctx, 6),
    Win64P = al_at(Ctx, 7),
    Tails = al_at(Ctx, 8),
    DivPreP = al_at(Ctx, 9),
    case (I >= al_len(Code)) of
        true ->
            case (al_truthy(IeP) andalso (not al_truthy(xa_be_leaf_stk_all_loaded_p(StkDesc, Loaded)))) of
                true -> fail;
                false -> Wl
            end;
        false ->
            Ins = al_at(Code, I),
            X64P = (Isa =:= "x86-64"),
            LblP = ((is_list(Ins) andalso Ins =/= []) andalso
                (al_car(Ins) =:= case al_truthy(X64P) of
                    true -> 0;
                    false -> lbl
                end)),
            L = xa_be_leaf_mir_br_lbl(Ins, Isa),
            BailP = ((not (Bail =:= nil orelse Bail =:= [])) andalso (L =:= Bail)),
            case (al_truthy(LblP) andalso (I > 0)) of
                true -> case (al_truthy(IeP) andalso (not al_truthy(xa_be_leaf_stk_all_loaded_p(StkDesc, Loaded)))) of
                    true -> fail;
                    false -> al_cons(al_cons(I, Tin), Wl)
                end;
                false -> case (al_truthy(BailP) andalso al_truthy(Tin)) of
                    true -> fail;
                    false -> Stk = case al_truthy(X64P) of
                        true -> xa_be_leaf_x64_stk_at(Code, I, StkDesc, Flo, Fhi, Win64P, Tails);
                        false -> xa_be_leaf_a64_stk_at(Code, I, StkDesc, Flo, Fhi, Lbls, Bail)
                    end,
                    case (Stk =:= bad) of
                        true -> fail;
                        false -> case (is_list(Stk) andalso Stk =/= []) of
                            true -> Ulen = al_nth(0, Stk),
                            Disp = al_nth(1, Stk),
                            Wgprs = al_nth(2, Stk),
                            Hgpr = al_nth(3, Stk),
                            case (al_truthy(Tin) orelse
                                (not al_truthy(IeP)) orelse
                                maps:is_key(Disp, Loaded) orelse
                                al_truthy(xa_be_leaf_any_in_map_p(Wgprs, Lgprs))) of
                                true -> fail;
                                false ->
                                    xa_be_leaf_prefix_blk_ex(
                                        Ctx,
                                        al_wrap((I + Ulen)),
                                        nil,
                                        IeP,
                                        al_put(Loaded, Disp, true),
                                        case (Hgpr =:= nil orelse Hgpr =:= []) of
                                            true -> Lgprs;
                                            false -> al_put(Lgprs, Hgpr, true)
                                        end,
                                        Wl
                                    )
                            end;
                            false -> PreOk = case case al_truthy(X64P) of
                                true -> xa_be_x64_leaf_pre_ins_ex_p(Ins, Flo, Fhi);
                                false -> xa_be_a64_leaf_pre_ins_ex_p(Ins, Flo, Fhi)
                            end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case case al_truthy(DivPreP) of
                                        true ->
                                            case (is_list(Ins) andalso Ins =/= []) of
                                                true ->
                                                    case al_truthy(X64P) of
                                                        true -> xa_be_x64_leaf_in_p(al_car(Ins), [65, 66]);
                                                        false -> xa_be_x64_leaf_in_p(al_car(Ins), [sdiv, udiv])
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            case al_truthy(IeP) of
                                                true ->
                                                    case (not al_truthy(Tin)) of
                                                        true ->
                                                            xa_be_leaf_entry_fpr_copy_p(Ins, Isa, Win64P);
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end
                                    end
                            end,
                            T1 = case Tin of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    (not al_truthy(PreOk))
                            end,
                            Ie1 = case al_truthy(IeP) of
                                true ->
                                    ((L =:= nil orelse L =:= []) andalso (not al_truthy(LblP)) andalso (not al_truthy(T1)));
                                false -> nil
                            end,
                            ExitingIe = case al_truthy(IeP) of
                                true ->
                                    case (not al_truthy(Ie1)) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            xa_be_leaf_mir_term_p(Ins, Isa)
                                    end;
                                false -> nil
                            end,
                            case (al_truthy(ExitingIe) andalso (not al_truthy(xa_be_leaf_stk_all_loaded_p(StkDesc, Loaded)))) of
                                true -> fail;
                                false -> case al_truthy(xa_be_leaf_mir_term_p(Ins, Isa)) of
                                    true -> case ((L =:= nil orelse L =:= []) orelse al_truthy(BailP)) of
                                        true -> Wl;
                                        false -> case maps:is_key(L, Lbls) of
                                            true -> al_cons(al_cons(maps:get(L, Lbls, nil), Tin), Wl);
                                            false -> fail
                                        end
                                    end;
                                    false -> case ((not (L =:= nil orelse L =:= [])) andalso (not al_truthy(BailP))) of
                                        true -> case maps:is_key(L, Lbls) of
                                            true ->
                                                xa_be_leaf_prefix_blk_ex(
                                                    Ctx,
                                                    al_wrap((I + 1)),
                                                    T1,
                                                    nil,
                                                    nil,
                                                    nil,
                                                    al_cons(al_cons(maps:get(L, Lbls, nil), Tin), Wl)
                                                );
                                            false -> fail
                                        end;
                                        false -> xa_be_leaf_prefix_blk_ex(
                                            Ctx,
                                            al_wrap((I + 1)),
                                            T1,
                                            Ie1,
                                            case al_truthy(Ie1) of
                                                true -> Loaded;
                                                false -> nil
                                            end,
                                            case al_truthy(Ie1) of
                                                true -> Lgprs;
                                                false -> nil
                                            end,
                                            Wl
                                        )
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when x86-64 MIR ins may write GPR r (unknown opcodes write every register).
xa_be_x64_leaf_writes_p(Ins, R) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    case (not is_number(Op)) of
        true -> true;
        false -> case al_truthy(xa_be_x64_leaf_in_p(
            Op,
            [
                0,
                5,
                6,
                7,
                8,
                21,
                51,
                191,
                10,
                13,
                22,
                28,
                91,
                3,
                39,
                136,
                144,
                142,
                41,
                43,
                45,
                188,
                248,
                96,
                115
            ]
        )) of
            true -> nil;
            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [63, 64, 65, 66])) of
                true -> ((R =:= 0) orelse (R =:= 2));
                false -> case (Op =:= 52) of
                    true -> (R =:= 2);
                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [76, 140, 145])) of
                        true -> (al_nth(2, Ins) =:= R);
                        false -> case al_truthy(xa_be_x64_leaf_in_p(
                            Op,
                            [83, 86, 87, 88, 89, 90, 94, 95, 114, 116, 117, 152, 168, 184, 185, 195, 196, 197, 79, 92]
                        )) of
                            true -> nil;
                            false -> case al_truthy(xa_be_x64_leaf_in_p(
                                Op,
                                [
                                    1,
                                    2,
                                    4,
                                    11,
                                    12,
                                    14,
                                    16,
                                    23,
                                    24,
                                    25,
                                    26,
                                    27,
                                    29,
                                    30,
                                    31,
                                    32,
                                    33,
                                    34,
                                    35,
                                    36,
                                    37,
                                    38,
                                    40,
                                    42,
                                    44,
                                    56,
                                    57,
                                    58,
                                    61,
                                    62,
                                    67,
                                    69,
                                    77,
                                    78,
                                    80,
                                    120,
                                    135,
                                    137,
                                    138,
                                    139,
                                    141,
                                    143,
                                    148,
                                    163,
                                    183,
                                    187,
                                    189,
                                    207,
                                    245,
                                    246,
                                    247
                                ]
                            )) of
                                true -> (al_nth(1, Ins) =:= R);
                                false -> true
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when x86-64 ins tests 64-bit register r for zero and leaves ZF = (r == 0): `test r, r`, `cmp r, 0`, or a
%% ZF producer P writing r (64-bit add/sub/and/or/xor/neg register forms, the immediate forms with a nonzero
%% immediate, or an immediate shl/shr/sar whose count is nonzero mod 64), so ZF tests the value left in r.
xa_be_x64_leaf_zero_test_p(Ins, R) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    case (not (is_number(Op) andalso (al_nth(1, Ins) =:= R))) of
        true -> nil;
        false -> case (Op =:= 28) of
            true -> (al_nth(2, Ins) =:= R);
            false -> case (Op =:= 10) of
                true -> (al_nth(2, Ins) =:= 0);
                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [23, 24, 25, 26])) of
                    true -> true;
                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [11, 12, 31, 32, 33])) of
                        true -> (is_number(al_nth(2, Ins)) andalso (not (al_nth(2, Ins) =:= 0)));
                        false -> case (Op =:= 61) of
                            true -> true;
                            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [34, 35, 36])) of
                                true -> (is_number(al_nth(2, Ins)) andalso (not ((al_nth(2, Ins) band 63) =:= 0)));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% The witness `(kind . val)` of AIR division name in the validator's per-division table wits (records
%% `(name kind . val)`), or nil. Only a W1 record `('w1 . u)` with a nonzero normalized word u or a W2 record
%% `('w2 . sar-p)` authorizes a MIR division; `('none . nil)`, a missing name and any other shape authorize nothing.
xa_be_leaf_wit_of(Wits, Name) ->
    case ((Wits =:= nil orelse Wits =:= []) orelse (Name =:= nil orelse Name =:= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Wits)) andalso
            (al_car(al_car(Wits)) =:= Name) andalso
            al_pairp(al_cdr(al_car(Wits)))) of
            true -> W = al_cdr(al_car(Wits)),
            case (((al_car(W) =:= w1) andalso is_number(al_cdr(W)) andalso (not (al_cdr(W) == 0))) orelse
                (al_car(W) =:= w2)) of
                true -> W;
                false -> nil
            end;
            false -> xa_be_leaf_wit_of(al_cdr(Wits), Name)
        end
    end.

%% True when witness w is a W2 record (only a surviving zero test proves its division), resp. a W2 record naming the
%% one `sar 3` link of the copy chain.
xa_be_leaf_w2_p(W) ->
    ((is_list(W) andalso W =/= []) andalso (al_car(W) =:= w2)).

xa_be_leaf_sar_ok_p(W) ->
    case al_truthy(xa_be_leaf_w2_p(W)) of true -> (not al_null(al_cdr(W))); false -> nil end.

%% True when the normalized 64-bit word u0 of a MIR constant divisor is the nonzero AIR word of W1 witness w (a W2 or
%% missing witness never accepts a constant).
xa_be_leaf_w1_word_ok_p(U0, W) ->
    ((is_list(W) andalso W =/= []) andalso
        (al_car(W) =:= w1) andalso
        is_number(U0) andalso
        is_number(al_cdr(W)) andalso
        (not (U0 == 0)) andalso
        (U0 == al_cdr(W))).

%% Inverse x86-64 condition code ("" for unknown).
xa_be_x64_leaf_inv_cc(Cc) ->
    case (Cc =:= "e") of
        true -> "ne";
        false -> case (Cc =:= "ne") of
            true -> "e";
            false -> case (Cc =:= "g") of
                true -> "le";
                false -> case (Cc =:= "le") of
                    true -> "g";
                    false -> case (Cc =:= "ge") of
                        true -> "l";
                        false -> case (Cc =:= "l") of
                            true -> "ge";
                            false -> case (Cc =:= "a") of
                                true -> "be";
                                false -> case (Cc =:= "be") of
                                    true -> "a";
                                    false -> case (Cc =:= "ae") of
                                        true -> "b";
                                        false -> case (Cc =:= "b") of
                                            true -> "ae";
                                            false -> case (Cc =:= "s") of
                                                true -> "ns";
                                                false -> case (Cc =:= "ns") of
                                                    true -> "s";
                                                    false -> ""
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

%% Reaching straight-line flag-defining instruction `(q . ins)` strictly before index p with ZERO intervening labels,
%% branches, or flag-writers (Section 3.4 (d)), or nil.
xa_be_x64_leaf_reach_flag_any(Code, P) ->
    xa_be_x64_leaf_rfa_loop(Code, al_wrap((P - 1))).

xa_be_x64_leaf_rfa_loop(Code, Q) ->
    case (Q < 0) of
        true -> nil;
        false ->
            Ins = al_at(Code, Q),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case ((not is_number(Op)) orelse
                (Op =:= 0) orelse
                al_truthy(xa_be_x64_leaf_in_p(Op, [5, 6, 7, 8, 21]))) of
                true -> nil;
                false -> case al_truthy(xa_be_x64_leaf_flags_may_write_p(Ins)) of
                    true -> al_cons(Q, Ins);
                    false -> xa_be_x64_leaf_rfa_loop(Code, al_wrap((Q - 1)))
                end
            end
    end.

%% True when no instruction in index range [lo, hi) writes GPR r.
xa_be_x64_leaf_no_write_in(Code, Lo, Hi, R) ->
    case (Lo >= Hi) of
        true -> true;
        false -> case al_truthy(xa_be_x64_leaf_writes_p(al_at(Code, Lo), R)) of
            true -> nil;
            false -> xa_be_x64_leaf_no_write_in(Code, al_wrap((Lo + 1)), Hi, R)
        end
    end.

%% True when branch at index p with condition cc (taken when `taken-p`, else fallthrough) proves 64-bit `cur != 0`
%% via its reaching flag-defining instruction `(q . ti)`: `ti` tests register `tr`, `tr` is untouched in `(q, p)`,
%% `ti` + `cc` prove `tr != 0`, AND `same-val-p` proves `tr == cur` at `p - 1` (handling peephole copy-propagation
%% of `mov cur, tr; test tr, tr; jcc` with zero intervening labels or writes to `cur`/`tr`).
xa_be_x64_leaf_nz_at_p(Code, P, Cc, TakenP, Cur) ->
    Rf = xa_be_x64_leaf_reach_flag_any(Code, P),
    Q = case al_truthy(Rf) of
        true -> al_car(Rf);
        false -> -1
    end,
    Ti = case al_truthy(Rf) of
        true -> al_cdr(Rf);
        false -> nil
    end,
    Tr = case (al_truthy(Ti) andalso al_pairp(al_cdr(Ti)) andalso is_number(al_nth(1, Ti))) of
        true -> al_nth(1, Ti);
        false -> nil
    end,
    case al_truthy(Tr) of
        true ->
            case al_truthy(xa_be_x64_leaf_no_write_in(Code, al_wrap((Q + 1)), P, Tr)) of
                true ->
                    case al_truthy(xa_be_x64_leaf_nz_branch_p(Ti, Cc, TakenP, Tr)) of
                        true ->
                            xa_be_x64_leaf_same_val_p(Code, al_wrap((P - 1)), Tr, Cur);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `test-ins` immediately feeding branch condition `cc` (taken when `taken-p`, else fallthrough) proves
%% full-width 64-bit `cur != 0`: ZF-producing zero tests for `ne`, `test r, r` / `cmp r, 0` for `s`, and `test r, r` /
%% `cmp r, i32` for ordered nonzero bounds (`g` with c>=0, `ge` with c>=1, `l` with c<=0, `le` with c<=-1, `a`, `ae` with c!=0).
xa_be_x64_leaf_nz_branch_p(TestIns, Cc, TakenP, Cur) ->
    case (TestIns =:= nil orelse TestIns =:= []) of
        true -> nil;
        false ->
            Ecc = case al_truthy(TakenP) of
                true -> Cc;
                false -> xa_be_x64_leaf_inv_cc(Cc)
            end,
            case (Ecc =:= "ne") of
                true -> xa_be_x64_leaf_zero_test_p(TestIns, Cur);
                false -> case (Ecc =:= "s") of
                    true -> ((TestIns =:= [28, Cur, Cur]) orelse (TestIns =:= [10, Cur, 0]));
                    false -> case al_truthy(xa_be_x64_leaf_in_p(Ecc, ["g", "ge", "l", "le", "a", "ae"])) of
                        true -> C = case (TestIns =:= [28, Cur, Cur]) of
                            true -> 0;
                            false -> case ((is_list(TestIns) andalso TestIns =/= []) andalso
                                (al_car(TestIns) =:= 10) andalso
                                (al_nth(1, TestIns) =:= Cur) andalso
                                al_truthy(xa_be_x64_leaf_i32_p(al_nth(2, TestIns)))) of
                                true -> al_nth(2, TestIns);
                                false -> nil
                            end
                        end,
                        case (C =:= nil orelse C =:= []) of
                            true -> nil;
                            false -> case (Ecc =:= "g") of
                                true -> (C >= 0);
                                false -> case (Ecc =:= "ge") of
                                    true -> (C >= 1);
                                    false -> case (Ecc =:= "l") of
                                        true -> (C =< 0);
                                        false -> case (Ecc =:= "le") of
                                            true -> (C =< -1);
                                            false -> case (Ecc =:= "a") of
                                                true -> true;
                                                false -> case (Ecc =:= "ae") of
                                                    true -> (not (C =:= 0));
                                                    false -> nil
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% W1/W2 backward walk for the divisor of ONE MIR division under that division's own witness w (Section 3.4 (a)/(d)):
%% starting just before index p with the divisor value in register cur, EVERY path must reach the proof w names and no
%% other. W1 `('w1 . u)`: only a nonzero immediate materialization whose normalized word is u (copy links only); a zero
%% test never satisfies W1 (Sol R2-H1). W2: only a zero or ordered nonzero test of the chain register (or a straight-line
%% copy alias proved equal by `same-val-p`) whose nonzero edge leads to the division, never a constant. Copy links are
%% `mov cur, src` and, ONLY under `('w2 . t)`, at most one `sar cur, 3` whose input carries a MIR low3-zero proof.
xa_be_x64_leaf_wwalk(Code, Lbls, Preds, P, Cur, SarP, W, Zin, Seen, Fuel) ->
    case ((P < 0) orelse (Fuel =< 0)) of
        true -> nil;
        false -> Ins = al_at(Code, P),
        Op = case (is_list(Ins) andalso Ins =/= []) of
            true -> al_car(Ins);
            false -> nil
        end,
        case (Op =:= 0) of
            true -> L = al_nth(1, Ins),
            Prev = case maps:is_key(L, Seen) of
                true -> maps:get(L, Seen, nil);
                false -> nil
            end,
            St = al_cons(Cur, SarP),
            case al_truthy(member(St, Prev)) of
                true -> true;
                false -> case ((P =:= 0) orelse
                    ((not maps:is_key(L, Preds)) andalso (xa_be_leaf_mir_fall_pred(Code, P, "x86-64") < 0))) of
                    true -> nil;
                    false -> xa_be_x64_leaf_wpreds(
                        Code,
                        Lbls,
                        Preds,
                        case maps:is_key(L, Preds) of
                            true -> maps:get(L, Preds, nil);
                            false -> nil
                        end,
                        xa_be_leaf_mir_fall_pred(Code, P, "x86-64"),
                        Cur,
                        SarP,
                        W,
                        Zin,
                        al_put(Seen, L, al_cons(St, Prev)),
                        al_wrap((Fuel - 1))
                    )
                end
            end;
            false -> case (Cur < 0) of
                true -> case ((Op =:= 3) andalso
                    (al_nth(1, Ins) =:= 5) andalso
                    (al_nth(2, Ins) =:= Cur) andalso
                    is_number(al_nth(3, Ins)) andalso
                    (al_nth(3, Ins) >= 0)) of
                    true -> xa_be_x64_leaf_wwalk(
                        Code,
                        Lbls,
                        Preds,
                        al_wrap((P - 1)),
                        al_nth(3, Ins),
                        SarP,
                        W,
                        Zin,
                        Seen,
                        al_wrap((Fuel - 1))
                    );
                    false -> case al_truthy(xa_be_x64_leaf_slot_written_p(Ins, Cur)) of
                        true -> nil;
                        false -> xa_be_x64_leaf_wwalk(
                            Code,
                            Lbls,
                            Preds,
                            al_wrap((P - 1)),
                            Cur,
                            SarP,
                            W,
                            Zin,
                            Seen,
                            al_wrap((Fuel - 1))
                        )
                    end
                end;
                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [5, 6])) of
                    true -> case (al_truthy(xa_be_leaf_w2_p(W)) andalso
                        al_truthy(xa_be_x64_leaf_nz_at_p(Code, P, al_nth(1, Ins), nil, Cur))) of
                        true -> true;
                        false ->
                            xa_be_x64_leaf_wwalk(
                                Code,
                                Lbls,
                                Preds,
                                al_wrap((P - 1)),
                                Cur,
                                SarP,
                                W,
                                Zin,
                                Seen,
                                al_wrap((Fuel - 1))
                            )
                    end;
                    false -> case (not al_truthy(xa_be_x64_leaf_writes_p(Ins, Cur))) of
                        true -> xa_be_x64_leaf_wwalk(
                            Code,
                            Lbls,
                            Preds,
                            al_wrap((P - 1)),
                            Cur,
                            SarP,
                            W,
                            Zin,
                            Seen,
                            al_wrap((Fuel - 1))
                        );
                        false -> case ((Op =:= 1) andalso is_number(al_nth(2, Ins))) of
                            true -> xa_be_x64_leaf_wwalk(
                                Code,
                                Lbls,
                                Preds,
                                al_wrap((P - 1)),
                                al_nth(2, Ins),
                                SarP,
                                W,
                                Zin,
                                Seen,
                                al_wrap((Fuel - 1))
                            );
                            false -> case ((Op =:= 2) andalso
                                (al_nth(2, Ins) =:= 5) andalso
                                is_number(al_nth(3, Ins)) andalso
                                (al_nth(3, Ins) < 0)) of
                                true -> xa_be_x64_leaf_wwalk(
                                    Code,
                                    Lbls,
                                    Preds,
                                    al_wrap((P - 1)),
                                    al_nth(3, Ins),
                                    SarP,
                                    W,
                                    Zin,
                                    Seen,
                                    al_wrap((Fuel - 1))
                                );
                                false -> case ((Op =:= 36) andalso
                                    (al_nth(2, Ins) =:= 3) andalso
                                    (not al_truthy(SarP)) andalso
                                    al_truthy(xa_be_leaf_sar_ok_p(W)) andalso
                                    al_truthy(xa_be_x64_leaf_zwalk(Code, Preds, al_wrap((P - 1)), Cur, Zin, #{}, 256))) of
                                    true -> xa_be_x64_leaf_wwalk(
                                        Code,
                                        Lbls,
                                        Preds,
                                        al_wrap((P - 1)),
                                        Cur,
                                        true,
                                        W,
                                        Zin,
                                        Seen,
                                        al_wrap((Fuel - 1))
                                    );
                                    false -> case ((Op =:= 4) andalso (not al_truthy(SarP))) of
                                        true -> case is_number(al_nth(2, Ins)) of
                                            true ->
                                                xa_be_leaf_w1_word_ok_p(al_cdr(xa_be_leaf_iv_word(al_nth(2, Ins))), W);
                                            false -> nil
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
    end.

%% Every predecessor of a label (branches js, plus the fallthrough index fp when >= 0) must reach a witness: under W2 the
%% taken edge of a reaching nonzero test of cur (or straight-line copy alias) is one; a `je` edge testing `cur == 0` is
%% rejected; every other edge (and, under W1, every zero-test edge) continues the walk.
xa_be_x64_leaf_wpreds(Code, Lbls, Preds, Js, Fp, Cur, SarP, W, Zin, Seen, Fuel) ->
    case (Js =:= nil orelse Js =:= []) of
        true -> case (Fp >= 0) of
            true -> xa_be_x64_leaf_wwalk(Code, Lbls, Preds, Fp, Cur, SarP, W, Zin, Seen, Fuel);
            false -> true
        end;
        false -> J = al_car(Js),
        B = al_at(Code, J),
        Rf = case ((Cur >= 0) andalso al_truthy(xa_be_x64_leaf_in_p(al_car(B), [5, 6]))) of
            true -> xa_be_x64_leaf_reach_flag_any(Code, J);
            false -> nil
        end,
        Ti = case al_truthy(Rf) of
            true -> al_cdr(Rf);
            false -> nil
        end,
        case al_truthy(case ((Cur >= 0) andalso
            al_truthy(xa_be_leaf_w2_p(W)) andalso
            al_truthy(xa_be_x64_leaf_in_p(al_car(B), [5, 6])) andalso
            al_truthy(xa_be_x64_leaf_nz_at_p(Code, J, al_nth(1, B), true, Cur))) of
            true -> true;
            false ->
                case (not ((Cur >= 0) andalso
                    al_truthy(xa_be_x64_leaf_in_p(al_car(B), [5, 6])) andalso
                    (al_nth(1, B) =:= "e") andalso
                    ((Ti =:= nil orelse Ti =:= []) orelse al_truthy(xa_be_x64_leaf_zero_test_p(Ti, Cur))))) of
                    true ->
                        xa_be_x64_leaf_wwalk(Code, Lbls, Preds, al_wrap((J - 1)), Cur, SarP, W, Zin, Seen, Fuel);
                    false -> nil
                end
        end) of
            true ->
                xa_be_x64_leaf_wpreds(Code, Lbls, Preds, al_cdr(Js), Fp, Cur, SarP, W, Zin, Seen, Fuel);
            false -> nil
        end
    end.

%% MIR low3-zero proof for the `sar 3` link (Sol R2-H1): true when GPR r holds a word whose low 3 bits are zero just
%% after index p on EVERY path, independently of the selector. Seeds: the clone entry (index 0, never a branch target)
%% holds a tagged word in exactly the entry registers zin (each `tagged-*` representation tag of the validator enters
%% packed by `shl 3`), `shl r, k` with k mod 64 >= 3, a constant word divisible by 8, and `xor r, r`. Transfers: copies,
%% `shl` by a smaller count, `neg`, `and` with a Z operand or an immediate divisible by 8, `add`/`sub`/`or`/`xor` and
%% `lea r, [b + d]` of Z operands, `imul` with a Z factor. Anything else, a label revisited on one path, the clone entry
%% outside zin, or exhausted fuel fails closed (a decline, never an admission).
xa_be_x64_leaf_zwalk(Code, Preds, P, R, Zin, Seen, Fuel) ->
    case ((P < 0) orelse (Fuel =< 0) orelse (not is_number(R))) of
        true -> nil;
        false -> Ins = al_at(Code, P),
        Op = case (is_list(Ins) andalso Ins =/= []) of
            true -> al_car(Ins);
            false -> nil
        end,
        case (Op =:= 0) of
            true -> L = al_nth(1, Ins),
            Prev = case maps:is_key(L, Seen) of
                true -> maps:get(L, Seen, nil);
                false -> nil
            end,
            Fp = xa_be_leaf_mir_fall_pred(Code, P, "x86-64"),
            case al_truthy(member(R, Prev)) of
                true -> true;
                false -> case (P =:= 0) of
                    true -> case (not maps:is_key(L, Preds)) of true -> xa_be_x64_leaf_in_p(R, Zin); false -> nil end;
                    false -> case ((not maps:is_key(L, Preds)) andalso (Fp < 0)) of
                        true -> nil;
                        false -> xa_be_x64_leaf_zpreds(
                            Code,
                            Preds,
                            case maps:is_key(L, Preds) of
                                true -> maps:get(L, Preds, nil);
                                false -> nil
                            end,
                            Fp,
                            R,
                            Zin,
                            al_put(Seen, L, al_cons(R, Prev)),
                            al_wrap((Fuel - 1))
                        )
                    end
                end
            end;
            false -> case (R < 0) of
                true -> case ((Op =:= 3) andalso
                    (al_nth(1, Ins) =:= 5) andalso
                    (al_nth(2, Ins) =:= R) andalso
                    is_number(al_nth(3, Ins))) of
                    true -> xa_be_x64_leaf_zwalk(Code, Preds, al_wrap((P - 1)), al_nth(3, Ins), Zin, Seen, al_wrap((Fuel - 1)));
                    false -> case ((Op =:= 142) andalso
                        (al_nth(1, Ins) =:= 5) andalso
                        (al_nth(2, Ins) =:= R) andalso
                        is_number(al_nth(3, Ins))) of
                        true -> (al_mod(al_cdr(xa_be_leaf_iv_word(al_nth(3, Ins))), 8) == 0);
                        false -> case al_truthy(xa_be_x64_leaf_slot_written_p(Ins, R)) of
                            true -> nil;
                            false -> xa_be_x64_leaf_zwalk(Code, Preds, al_wrap((P - 1)), R, Zin, Seen, al_wrap((Fuel - 1)))
                        end
                    end
                end;
                false -> case (not al_truthy(xa_be_x64_leaf_writes_p(Ins, R))) of
                    true -> xa_be_x64_leaf_zwalk(Code, Preds, al_wrap((P - 1)), R, Zin, Seen, al_wrap((Fuel - 1)));
                    false -> case ((Op =:= 76) andalso (al_nth(2, Ins) =:= R)) of
                        true -> xa_be_x64_leaf_zdef(
                            Code,
                            Preds,
                            al_wrap((P - 1)),
                            Ins,
                            Op,
                            R,
                            Zin,
                            Seen,
                            al_wrap((Fuel - 1)),
                            (Fuel bsr 1)
                        );
                        false -> case (not (al_nth(1, Ins) =:= R)) of
                            true -> nil;
                            false -> xa_be_x64_leaf_zdef(
                                Code,
                                Preds,
                                al_wrap((P - 1)),
                                Ins,
                                Op,
                                R,
                                Zin,
                                Seen,
                                al_wrap((Fuel - 1)),
                                (Fuel bsr 1)
                            )
                        end
                    end
                end
            end
        end
    end.

%% Every predecessor of a label (branches js, then the fallthrough index fp when >= 0) proves r low3-zero.
xa_be_x64_leaf_zpreds(Code, Preds, Js, Fp, R, Zin, Seen, Fuel) ->
    case (Js =:= nil orelse Js =:= []) of
        true -> case (Fp < 0) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xa_be_x64_leaf_zwalk(Code, Preds, Fp, R, Zin, Seen, Fuel)
        end;
        false -> case al_truthy(xa_be_x64_leaf_zwalk(Code, Preds, al_car(Js), R, Zin, Seen, Fuel)) of
            true ->
                xa_be_x64_leaf_zpreds(Code, Preds, al_cdr(Js), Fp, R, Zin, Seen, Fuel);
            false -> nil
        end
    end.

%% Low3-zero transfer of the instruction ins writing r (its destination), with q its predecessor index; a binary
%% operation splits the fuel h between its two operand walks.
xa_be_x64_leaf_zdef(Code, Preds, Q, Ins, Op, R, Zin, Seen, F1, H) ->
    A = al_nth(2, Ins),
    case (Op =:= 1) of
        true -> xa_be_x64_leaf_zwalk(Code, Preds, Q, A, Zin, Seen, F1);
        false -> case ((Op =:= 2) andalso (A =:= 5) andalso is_number(al_nth(3, Ins)) andalso (al_nth(3, Ins) < 0)) of
            true -> xa_be_x64_leaf_zwalk(Code, Preds, Q, al_nth(3, Ins), Zin, Seen, F1);
            false -> case (Op =:= 4) of
                true -> (is_number(A) andalso (al_mod(al_cdr(xa_be_leaf_iv_word(A)), 8) == 0));
                false -> case (al_truthy(xa_be_x64_leaf_in_p(Op, [27, 163])) andalso (A =:= R)) of
                    true -> true;
                    false -> case (Op =:= 34) of
                        true -> case is_number(A) of
                            true ->
                                case ((A band 63) >= 3) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xa_be_x64_leaf_zwalk(Code, Preds, Q, R, Zin, Seen, F1)
                                end;
                            false -> nil
                        end;
                        false -> case (Op =:= 61) of
                            true -> xa_be_x64_leaf_zwalk(Code, Preds, Q, R, Zin, Seen, F1);
                            false -> case (Op =:= 31) of
                                true -> case is_number(A) of
                                    true ->
                                        case (al_mod(A, 8) == 0) of
                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                            _ ->
                                                xa_be_x64_leaf_zwalk(Code, Preds, Q, R, Zin, Seen, F1)
                                        end;
                                    false -> nil
                                end;
                                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [11, 12, 32, 33])) of
                                    true -> case is_number(A) of
                                        true ->
                                            case (al_mod(A, 8) == 0) of
                                                true ->
                                                    xa_be_x64_leaf_zwalk(Code, Preds, Q, R, Zin, Seen, F1);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [26, 37])) of
                                        true -> case xa_be_x64_leaf_zwalk(Code, Preds, Q, R, Zin, Seen, H) of
                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                            _ ->
                                                xa_be_x64_leaf_zwalk(Code, Preds, Q, A, Zin, Seen, H)
                                        end;
                                        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [23, 24, 25, 27])) of
                                            true -> case al_truthy(xa_be_x64_leaf_zwalk(Code, Preds, Q, R, Zin, Seen, H)) of
                                                true ->
                                                    xa_be_x64_leaf_zwalk(Code, Preds, Q, A, Zin, Seen, H);
                                                false -> nil
                                            end;
                                            false -> case (Op =:= 76) of
                                                true -> case al_truthy(xa_be_x64_leaf_zwalk(Code, Preds, Q, R, Zin, Seen, H)) of
                                                    true ->
                                                        xa_be_x64_leaf_zwalk(Code, Preds, Q, al_nth(3, Ins), Zin, Seen, H);
                                                    false -> nil
                                                end;
                                                false -> case (Op =:= 14) of
                                                    true -> case is_number(al_nth(3, Ins)) of
                                                        true ->
                                                            case (al_mod(al_nth(3, Ins), 8) == 0) of
                                                                true ->
                                                                    xa_be_x64_leaf_zwalk(Code, Preds, Q, A, Zin, Seen, F1);
                                                                false -> nil
                                                            end;
                                                        false -> nil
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
        end
    end.

%% Operand binding (Section 3.4 (b)/(c); Sol R2-H1, Sol R3-H1, Neon R4-H1): true when register r holds, just after index
%% p on EVERY path, the value of the AIR operand location loc the selector recorded in the division's identity tag.
%% `(imm . u)`: a materialization of the normalized word u reached through copy links (`xor r, r` for u = 0). `(gpr . g)` or
%% `(mem . off)`: a copy chain (register moves, private-slot spills and reloads) that reads loc, or copies its value into
%% loc, at a point after which loc is never rewritten on the way to the division. The one exemption is for loc = rdx and
%% names exact instruction indices: ex lists THIS division's own rdx clobbers `(s . e)` as its sequence proof found them
%% (the reaching `xor edx, edx` / `mov rdx, 0` of an unsigned `div`; the adjacent `cqo` of an `idiv` and the
%% `mov rdx, INT64_MIN` of its proved INT64_MIN / -1 guard), e giving the shadow where rdx may hold that clobber's
%% output: the label-free, branch-free straight-line range [s, e] for the `xor` and the `cqo`, and for the guard's
%% INT64_MIN the map of every index its value may reach in the clone CFG (`xa-be-x64-leaf-min-reach`, Neon R4-H1). A
%% binding of rdx inside a shadow is refused, so rdx is never bound where it may still hold a clobber's output; any other
%% rdx write, whatever its shape, a revisited label, or the clone entry fails closed.
xa_be_x64_leaf_bind_p(Code, Preds, P, R, Loc, Ex) ->
    case (is_list(Loc) andalso Loc =/= []) of
        true ->
            case al_truthy(xa_be_x64_leaf_in_p(al_car(Loc), [imm, gpr, mem])) of
                true ->
                    case is_number(al_cdr(Loc)) of
                        true ->
                            case is_number(R) of
                                true ->
                                    xa_be_x64_leaf_bwalk(Code, Preds, P, al_cons(gpr, R), Loc, Ex, nil, #{}, 512);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

xa_be_x64_leaf_bwalk(Code, Preds, P, Cur, Loc, Ex, Dirty, Seen, Fuel) ->
    case ((Cur =:= Loc) andalso
        (not al_truthy(Dirty)) andalso
        (not al_truthy(xa_be_x64_leaf_rdx_shadow_p(P, Loc, Ex)))) of
        true -> true;
        false -> case ((P < 0) orelse (Fuel =< 0)) of
            true -> nil;
            false -> Ins = al_at(Code, P),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case (Op =:= 0) of
                true ->
                    L = al_nth(1, Ins),
                    Fp = xa_be_leaf_mir_fall_pred(Code, P, "x86-64"),
                    case (maps:is_key(L, Seen) orelse (P =:= 0) orelse ((not maps:is_key(L, Preds)) andalso (Fp < 0))) of
                        true -> nil;
                        false ->
                            xa_be_x64_leaf_bpreds(
                                Code,
                                Preds,
                                case maps:is_key(L, Preds) of
                                    true -> maps:get(L, Preds, nil);
                                    false -> nil
                                end,
                                Fp,
                                Cur,
                                Loc,
                                Ex,
                                Dirty,
                                al_put(Seen, L, true),
                                al_wrap((Fuel - 1))
                            )
                    end;
                false ->
                    C1 = xa_be_x64_leaf_chain_src(Ins, Cur, Loc),
                    case ((not al_truthy(Dirty)) andalso
                        (not al_truthy(xa_be_x64_leaf_rdx_shadow_p(P, Loc, Ex))) andalso
                        al_truthy(xa_be_x64_leaf_copy_into_loc_p(Ins, Cur, Loc))) of
                        true -> true;
                        false -> case (C1 =:= done) of
                            true -> true;
                            false -> case (C1 =:= fail) of
                                true -> nil;
                                false -> xa_be_x64_leaf_bwalk(
                                    Code,
                                    Preds,
                                    al_wrap((P - 1)),
                                    C1,
                                    Loc,
                                    Ex,
                                    case Dirty of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case (not (al_car(Loc) =:= imm)) of
                                                true ->
                                                    case al_truthy(xa_be_x64_leaf_loc_written_p(Ins, Loc)) of
                                                        true ->
                                                            (not al_truthy(xa_be_x64_leaf_div_clobber_p(P, Loc, Ex)));
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end
                                    end,
                                    Seen,
                                    al_wrap((Fuel - 1))
                                )
                            end
                        end
                    end
            end
        end
    end.

xa_be_x64_leaf_bpreds(Code, Preds, Js, Fp, Cur, Loc, Ex, Dirty, Seen, Fuel) ->
    case (Js =:= nil orelse Js =:= []) of
        true -> case (Fp < 0) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xa_be_x64_leaf_bwalk(Code, Preds, Fp, Cur, Loc, Ex, Dirty, Seen, Fuel)
        end;
        false -> case al_truthy(xa_be_x64_leaf_bwalk(Code, Preds, al_car(Js), Cur, Loc, Ex, Dirty, Seen, Fuel)) of
            true ->
                xa_be_x64_leaf_bpreds(Code, Preds, al_cdr(Js), Fp, Cur, Loc, Ex, Dirty, Seen, Fuel);
            false -> nil
        end
    end.

%% The chain location just before x86-64 ins for chain location cur (`(gpr . r)` or `(mem . off)`): cur when ins writes
%% neither it nor anything it names, the source of a copy into cur (`mov r, s`, a private-slot reload `mov r, [rbp+off]`,
%% a spill `mov [rbp+off], s`), 'done for the materialization of the bound immediate `(imm . u)`, else 'fail.
xa_be_x64_leaf_chain_src(Ins, Cur, Loc) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    A = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_nth(2, Ins);
        false -> nil
    end,
    case (al_car(Cur) =:= gpr) of
        true -> R = al_cdr(Cur),
        case (not al_truthy(xa_be_x64_leaf_writes_p(Ins, R))) of
            true -> Cur;
            false -> case (not (al_nth(1, Ins) =:= R)) of
                true -> fail;
                false -> case ((Op =:= 1) andalso is_number(A)) of
                    true -> al_cons(gpr, A);
                    false -> case ((Op =:= 2) andalso (A =:= 5) andalso is_number(al_nth(3, Ins))) of
                        true -> al_cons(mem, al_nth(3, Ins));
                        false -> case ((al_car(Loc) =:= imm) andalso (Op =:= 4) andalso is_number(A)) of
                            true -> case (al_cdr(xa_be_leaf_iv_word(A)) == al_cdr(Loc)) of
                                true -> done;
                                false -> fail
                            end;
                            false -> case ((al_car(Loc) =:= imm) andalso al_truthy(xa_be_x64_leaf_in_p(Op, [27, 163])) andalso (A =:= R)) of
                                true -> case (al_cdr(Loc) == 0) of
                                    true -> done;
                                    false -> fail
                                end;
                                false -> fail
                            end
                        end
                    end
                end
            end
        end;
        false -> case ((Op =:= 3) andalso
            (al_nth(1, Ins) =:= 5) andalso
            (A =:= al_cdr(Cur)) andalso
            is_number(al_nth(3, Ins))) of
            true -> al_cons(gpr, al_nth(3, Ins));
            false -> case al_truthy(xa_be_x64_leaf_slot_written_p(Ins, al_cdr(Cur))) of
                true -> fail;
                false -> Cur
            end
        end
    end.

%% True when ins copies the chain location cur into the bound location loc (`mov g, c`, a spill `mov [rbp+off], c`, or a
%% reload `mov g, [rbp+off]` of the chain's slot): with loc never rewritten afterwards, both hold the chain value.
xa_be_x64_leaf_copy_into_loc_p(Ins, Cur, Loc) ->
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            case ((al_car(Loc) =:= gpr) andalso (al_car(Cur) =:= gpr)) of
                true -> (Ins =:= [1, al_cdr(Loc), al_cdr(Cur)]);
                false -> case ((al_car(Loc) =:= mem) andalso (al_car(Cur) =:= gpr)) of
                    true -> (Ins =:= [3, 5, al_cdr(Loc), al_cdr(Cur)]);
                    false -> case ((al_car(Loc) =:= gpr) andalso (al_car(Cur) =:= mem)) of
                        true -> (Ins =:= [2, al_cdr(Loc), 5, al_cdr(Cur)]);
                        false -> nil
                    end
                end
            end;
        false -> nil
    end.

%% True when ins may write the 8-byte private slot [rbp + off] (any rbp-based store overlapping it).
xa_be_x64_leaf_slot_written_p(Ins, Off) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    case (not is_number(Op)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_be_x64_leaf_in_p(Op, [3, 39, 96, 115, 136, 142, 144])) of
                true ->
                    ((al_nth(1, Ins) =:= 5) andalso
                        ((not is_number(al_nth(2, Ins))) orelse
                            ((al_nth(2, Ins) < al_wrap((Off + 8))) andalso (al_wrap((al_nth(2, Ins) + 8)) > Off))));
                false -> nil
            end
    end.

%% True when ins may write the bound location loc.
xa_be_x64_leaf_loc_written_p(Ins, Loc) ->
    case (al_car(Loc) =:= gpr) of
        true -> xa_be_x64_leaf_writes_p(Ins, al_cdr(Loc));
        false -> xa_be_x64_leaf_slot_written_p(Ins, al_cdr(Loc))
    end.

%% True when loc is rdx (or rax for a `'rax` entry) and index p is one of THIS division's own clobbers ex:
%% `(s . e)` exempts rdx; `('rax s . e)` exempts ONLY this division's straight-line rax dividend load during divisor binding.
xa_be_x64_leaf_div_clobber_p(P, Loc, Ex) ->
    case (Loc =:= al_cons(gpr, 2)) of
        true -> xa_be_x64_leaf_ex_at_p(Ex, P, nil);
        false -> case (Loc =:= al_cons(gpr, 0)) of
            true -> xa_be_x64_leaf_ex_at_p(Ex, P, true);
            false -> nil
        end
    end.

xa_be_x64_leaf_ex_at_p(Ex, P, RaxP) ->
    case (Ex =:= nil orelse Ex =:= []) of
        true -> nil;
        false ->
            It = al_car(Ex),
            case al_truthy(case al_truthy(RaxP) of
                true -> ((al_car(It) =:= rax) andalso (al_car(al_cdr(It)) =:= P));
                false -> (is_number(al_car(It)) andalso (al_car(It) =:= P))
            end) of
                true -> true;
                false -> xa_be_x64_leaf_ex_at_p(al_cdr(Ex), P, RaxP)
            end
    end.

%% True when loc is rdx (or rax for a `'rax` entry) and the point just after index p lies in the shadow of one of the
%% division's own clobbers ex, where that register may hold the clobber's output rather than the AIR operand.
xa_be_x64_leaf_rdx_shadow_p(P, Loc, Ex) ->
    case (Loc =:= al_cons(gpr, 2)) of
        true -> xa_be_x64_leaf_in_shadow_p(Ex, P, nil);
        false -> case (Loc =:= al_cons(gpr, 0)) of
            true -> xa_be_x64_leaf_in_shadow_p(Ex, P, true);
            false -> nil
        end
    end.

xa_be_x64_leaf_in_shadow_p(Ex, P, RaxP) ->
    case (Ex =:= nil orelse Ex =:= []) of
        true -> nil;
        false ->
            It = al_car(Ex),
            Hit = case al_truthy(RaxP) of
                true -> ((al_car(It) =:= rax) andalso (P >= al_car(al_cdr(It))) andalso (P =< al_cdr(al_cdr(It))));
                false -> case (not is_number(al_car(It))) of
                    true -> nil;
                    false -> case is_number(al_cdr(It)) of
                        true -> ((P >= al_car(It)) andalso (P =< al_cdr(It)));
                        false -> maps:is_key(P, al_cdr(It))
                    end
                end
            end,
            case al_truthy(Hit) of
                true -> true;
                false -> xa_be_x64_leaf_in_shadow_p(al_cdr(Ex), P, RaxP)
            end
    end.

%% Index of the nearest straight-line instruction before p loading rax (dividend setup immediately before `div`/`idiv`)
%% with zero intervening labels, branches, or other writes to rax, or -1.
xa_be_x64_leaf_rax_load(Code, P) ->
    case (P < 0) of
        true -> -1;
        false -> case al_truthy(xa_be_x64_leaf_in_p(al_car(al_at(Code, P)), [0, 5, 6, 7, 8])) of
            true -> -1;
            false -> case al_truthy(xa_be_x64_leaf_writes_p(al_at(Code, P), 0)) of
                true -> Ins = al_at(Code, P),
                case ((al_car(Ins) =:= 4) orelse
                    (al_car(Ins) =:= 1) orelse
                    (al_car(Ins) =:= 2) orelse
                    al_truthy(member(Ins, [[163, 0, 0], [27, 0, 0]]))) of
                    true -> P;
                    false -> -1
                end;
                false -> xa_be_x64_leaf_rax_load(Code, al_wrap((P - 1)))
            end
        end
    end.

%% True when no branch lies in the index range [lo, hi).
xa_be_x64_leaf_no_branch_in(Code, Lo, Hi) ->
    case (Lo >= Hi) of
        true -> true;
        false -> case al_truthy(xa_be_x64_leaf_in_p(al_car(al_at(Code, Lo)), [5, 6, 7, 8])) of
            true -> nil;
            false -> xa_be_x64_leaf_no_branch_in(Code, al_wrap((Lo + 1)), Hi)
        end
    end.

%% Index of the nearest straight-line instruction before p zeroing rdx (`xor edx, edx`, `xor rdx, rdx`, `mov rdx, 0`)
%% with zero intervening labels, branches or writes to rdx, or -1: the unsigned `div`'s own high-half initialization,
%% whose shadow up to the division is therefore label-free and branch-free.
xa_be_x64_leaf_rdx_zero(Code, P) ->
    case (P < 0) of
        true -> -1;
        false -> case al_truthy(member(al_at(Code, P), [[163, 2, 2], [27, 2, 2], [4, 2, 0]])) of
            true -> P;
            false -> case al_truthy(xa_be_x64_leaf_in_p(al_car(al_at(Code, P)), [0, 5, 6, 7, 8])) of
                true -> -1;
                false -> case al_truthy(xa_be_x64_leaf_writes_p(al_at(Code, P), 2)) of
                    true -> -1;
                    false -> xa_be_x64_leaf_rdx_zero(Code, al_wrap((P - 1)))
                end
            end
        end
    end.

%% True when registers a and b hold the same value just after index p: equal, or a straight-line `mov a, b` /
%% `mov b, a` reached with zero intervening writes to either.
xa_be_x64_leaf_same_val_p(Code, P, A, B) ->
    case (A =:= B) of
        true -> true;
        false -> case (P < 0) of
            true -> nil;
            false -> Ins = al_at(Code, P),
            case (al_car(Ins) =:= 0) of
                true -> nil;
                false -> case ((Ins =:= [1, A, B]) orelse (Ins =:= [1, B, A])) of
                    true -> true;
                    false -> case (al_truthy(xa_be_x64_leaf_writes_p(Ins, A)) orelse al_truthy(xa_be_x64_leaf_writes_p(Ins, B))) of
                        true -> nil;
                        false -> xa_be_x64_leaf_same_val_p(Code, al_wrap((P - 1)), A, B)
                    end
                end
            end
        end
    end.

%% Index of the reaching straight-line definition of r before p (no other write in between), or -1.
xa_be_x64_leaf_reach_def(Code, P, R) ->
    case (P < 0) of
        true -> -1;
        false -> case (al_car(al_at(Code, P)) =:= 0) of
            true -> -1;
            false -> case al_truthy(xa_be_x64_leaf_writes_p(al_at(Code, P), R)) of
                true -> P;
                false -> xa_be_x64_leaf_reach_def(Code, al_wrap((P - 1)), R)
            end
        end
    end.

%% Signed overflow proof for the `idiv` at index i (`cqo` at i - 1): the selector's guard
%% `cmp r_div, -1; jne ok; mov r_min, INT64_MIN; cmp r_num, r_min; jne ok; ...; ok: cqo; idiv r_div` with `ok`
%% entered ONLY through the two adjacent `jne` edges (no fallthrough, no other branch), r_div holding the divisor
%% and r_num the dividend `rax`; or a dividend whose reaching definition is `mov rax, s` (s != INT64_MIN) or
%% `xor eax, eax` / `xor rax, rax`. Returns the division's own rdx clobbers for the operand bindings, the `cqo` with
%% shadow [i - 1, i - 1] and, when the proved guard materializes INT64_MIN in rdx at d, that instruction (Sol R3-H1)
%% with its exact CFG shadow (Neon R4-H1: a `jne ok` falls through with rdx still INT64_MIN); nil when the proof fails.
xa_be_x64_leaf_sdiv_ex(Code, Lbls, Preds, I, Rd) ->
    K = al_wrap((I - 2)),
    Lab = case (K >= 0) of
        true -> al_at(Code, K);
        false -> nil
    end,
    Cq = al_cons(al_wrap((I - 1)), al_wrap((I - 1))),
    case ((is_list(Lab) andalso Lab =/= []) andalso (al_car(Lab) =:= 0)) of
        true ->
            Js = case maps:is_key(al_nth(1, Lab), Preds) of
                true -> maps:get(al_nth(1, Lab), Preds, nil);
                false -> nil
            end,
            Fp = xa_be_leaf_mir_fall_pred(Code, K, "x86-64"),
            G = case ((xa_list_len(Js) =:= 2) andalso (Fp < 0)) of
                true -> xa_be_x64_leaf_guard_pair(Code, al_car(Js), al_nth(1, Js), Rd);
                false -> case ((xa_list_len(Js) =:= 1) andalso
                    (Fp =:= al_wrap((K - 1))) andalso
                    al_truthy(xa_be_x64_leaf_guard_div_p(Code, al_car(Js), Rd))) of
                    true -> xa_be_x64_leaf_guard_min_cc(Code, Fp, "e");
                    false -> nil
                end
            end,
            case (G =:= nil orelse G =:= []) of
                true -> nil;
                false -> case is_number(G) of
                    true -> [Cq, al_cons(G, xa_be_x64_leaf_min_reach(Code, Lbls, G, I))];
                    false -> [Cq]
                end
            end;
        false ->
            D = xa_be_x64_leaf_reach_def(Code, al_wrap((I - 2)), 0),
            case ((D >= 0) andalso
                al_truthy(begin
                    Ins = al_at(Code, D),
                    ((Ins =:= [163, 0, 0]) orelse
                        (Ins =:= [27, 0, 0]) orelse
                        ((al_car(Ins) =:= 4) andalso
                            (al_nth(1, Ins) =:= 0) andalso
                            is_number(al_nth(2, Ins)) andalso
                            (not (xa_air_opt_kb_wrap(al_nth(2, Ins)) == -9223372036854775808))))
                end)) of
                true -> [Cq];
                false -> nil
            end
    end.

%% One `jne` must be the `cmp r_div, -1` edge and the other the `cmp r_num, r_min` edge (either order in code): the
%% guard's result of `xa-be-x64-leaf-guard-min`, or nil.
xa_be_x64_leaf_guard_pair(Code, J1, J2, Rd) ->
    A = case al_truthy(xa_be_x64_leaf_guard_div_p(Code, J1, Rd)) of
        true -> xa_be_x64_leaf_guard_min(Code, J2);
        false -> nil
    end,
    case (not (A =:= nil orelse A =:= [])) of
        true -> A;
        false -> case al_truthy(xa_be_x64_leaf_guard_div_p(Code, J2, Rd)) of
            true -> xa_be_x64_leaf_guard_min(Code, J1);
            false -> nil
        end
    end.

%% The adjacent pair `cmp r, -1; jne ok` at j - 1, j where r holds the divisor rd.
xa_be_x64_leaf_guard_div_p(Code, J, Rd) ->
    B = al_at(Code, J),
    C = case (J > 0) of
        true -> al_at(Code, al_wrap((J - 1)));
        false -> nil
    end,
    case (al_car(B) =:= 5) of
        true ->
            case (al_nth(1, B) =:= "ne") of
                true ->
                    case (is_list(C) andalso C =/= []) of
                        true ->
                            case (al_car(C) =:= 10) of
                                true ->
                                    case (al_nth(2, C) =:= -1) of
                                        true ->
                                            xa_be_x64_leaf_same_val_p(Code, al_wrap((J - 2)), al_nth(1, C), Rd);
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

%% The adjacent pair `cmp r_num, r_min; jcc` at j - 1, j (`cc` = `"ne"` for taken edge into `ok`, `"e"` for fallthrough
%% into `ok`) where r_num holds rax and r_min's reaching definition is `mov r_min, INT64_MIN` at d with zero intervening
%% writes (and so no label): d when r_min is rdx and no branch lies between d and the `cmp`, t for another r_min, nil else.
xa_be_x64_leaf_guard_min(Code, J) ->
    xa_be_x64_leaf_guard_min_cc(Code, J, "ne").

xa_be_x64_leaf_guard_min_cc(Code, J, Cc) ->
    B = al_at(Code, J),
    C = case (J > 0) of
        true -> al_at(Code, al_wrap((J - 1)));
        false -> nil
    end,
    case ((al_car(B) =:= 5) andalso
        (al_nth(1, B) =:= Cc) andalso
        (is_list(C) andalso C =/= []) andalso
        (al_car(C) =:= 22) andalso
        al_truthy(xa_be_x64_leaf_same_val_p(Code, al_wrap((J - 2)), al_nth(1, C), 0))) of
        true ->
            D = xa_be_x64_leaf_reach_def(Code, al_wrap((J - 2)), al_nth(2, C)),
            case (not ((D >= 0) andalso (al_at(Code, D) =:= [4, al_nth(2, C), -9223372036854775808]))) of
                true -> nil;
                false -> case (not (al_nth(2, C) =:= 2)) of
                    true -> true;
                    false -> case al_truthy(xa_be_x64_leaf_no_branch_in(Code, al_wrap((D + 1)), al_wrap((J - 1)))) of
                        true -> D;
                        false -> nil
                    end
                end
            end;
        false -> nil
    end.

%% Exact shadow of the guard's `mov rdx, INT64_MIN` at index d (Neon R4-H1): d and every index the value may reach in the
%% clone CFG, following every successor of every instruction (both edges of each conditional branch, so the fallthrough
%% of the guard's own `jne ok`, where rdx still holds INT64_MIN), up to the division at i or an instruction that
%% overwrites all of rdx without reading it (the `cqo` at i - 1 is one); a map index -> t.
xa_be_x64_leaf_min_reach(Code, Lbls, D, I) ->
    xa_be_x64_leaf_reach_wl(Code, Lbls, I, xa_be_x64_leaf_succs(Code, Lbls, D), al_put(#{}, D, true)).

xa_be_x64_leaf_reach_wl(Code, Lbls, I, Wl, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false -> case (maps:is_key(al_car(Wl), Seen) orelse
            (al_car(Wl) =:= I) orelse
            al_truthy(xa_be_x64_leaf_rdx_kill_p(al_at(Code, al_car(Wl))))) of
            true -> xa_be_x64_leaf_reach_wl(Code, Lbls, I, al_cdr(Wl), Seen);
            false -> xa_be_x64_leaf_reach_wl(
                Code,
                Lbls,
                I,
                xa_rev_prepend(xa_be_x64_leaf_succs(Code, Lbls, al_car(Wl)), al_cdr(Wl)),
                al_put(Seen, al_car(Wl), true)
            )
        end
    end.

%% Successor indices of index q in the clone CFG: the next index unless ins ends straight-line flow (`ret`, `jmp`), plus
%% the label a branch names when it is a clone label (a branch to the bailout label leaves the clone).
xa_be_x64_leaf_succs(Code, Lbls, Q) ->
    Ins = al_at(Code, Q),
    L = xa_be_leaf_mir_br_lbl(Ins, "x86-64"),
    Ft = case (al_truthy(xa_be_leaf_mir_term_p(Ins, "x86-64")) orelse (al_wrap((Q + 1)) >= al_len(Code))) of
        true -> nil;
        false -> [al_wrap((Q + 1))]
    end,
    case ((not (L =:= nil orelse L =:= [])) andalso maps:is_key(L, Lbls)) of
        true -> al_cons(maps:get(L, Lbls, nil), Ft);
        false -> Ft
    end.

%% True when x86-64 MIR ins overwrites all of rdx without reading it, so no earlier rdx value survives it: `mov rdx, imm`,
%% a full-width copy, load, `lea`, `movq`, `popcnt`, `imul r, s, imm` or sign / zero extension into rdx from other
%% registers, the zero idioms `xor edx, edx` / `xor rdx, rdx` / `sub rdx, rdx`, `cqo`, and `mul` / `imul` of another
%% register. A read-modify-write, conditional or partial write of rdx (`bsf` / `bsr` and `tzcnt`, which a CPU without
%% BMI1 runs as `bsf`, keep it for a zero source), and every other opcode, is no kill.
xa_be_x64_leaf_rdx_kill_p(Ins) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    case (not is_number(Op)) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [4, 16, 80])) of
            true -> (al_nth(1, Ins) =:= 2);
            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [24, 27, 163])) of
                true -> ((al_nth(1, Ins) =:= 2) andalso (al_nth(2, Ins) =:= 2));
                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [1, 2, 14, 38, 56, 69, 77, 135, 143, 245])) of
                    true -> ((al_nth(1, Ins) =:= 2) andalso (not (al_nth(2, Ins) =:= 2)));
                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [40, 42, 44, 120, 148, 187, 246, 247])) of
                        true -> ((al_nth(1, Ins) =:= 2) andalso
                            (not (al_nth(2, Ins) =:= 2)) andalso
                            (not (al_nth(3, Ins) =:= 2)));
                        false -> case (Op =:= 145) of
                            true -> ((al_nth(2, Ins) =:= 2) andalso (not (al_nth(3, Ins) =:= 2)));
                            false -> case (Op =:= 52) of
                                true -> true;
                                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [63, 64])) of
                                    true -> (not (al_nth(1, Ins) =:= 2));
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Check every `div`/`idiv` of the swept x86-64 clone (Section 3.4 (a)-(d); Sol R2-H1) against the validator's
%% per-division witness table wits (`(name kind . val)` records), with zin the tagged entry registers. Every MIR division
%% must carry the identity tag `(xa-div name aloc bloc)` the selector attaches in a clone context and name a distinct AIR
%% division (an untagged, unknown or repeated name fails) whose own record is W1 or W2 (never `'none`); rax and the
%% divisor register must be bound to that division's AIR dividend and divisor locations; and the divisor must satisfy
%% exactly that witness. `div r32` (238) never passes.
xa_be_x64_leaf_div_ok_p(Body, Wits, Zin) ->
    Code = xa_air_list_to_vec(Body),
    xa_be_x64_leaf_div_scan(
        Code,
        xa_be_leaf_mir_labels(Code, 0, 0, #{}),
        xa_be_leaf_mir_preds(Code, 0, "x86-64", #{}),
        0,
        Wits,
        Zin,
        #{}
    ).

%% Scan for divisions from index i (done: the AIR division names already matched): an unsigned `div` needs the reaching
%% `xor edx, edx` (zero high half of the dividend), a signed `idiv` the adjacent `cqo` and the INT64_MIN / -1 guard bound to
%% the dividend `rax` and the divisor. Those proofs yield ex, the indices of exactly this division's own rdx clobbers and
%% their shadows (Sol R3-H1, Neon R4-H1), the only rdx writes either operand binding exempts; then the divisor proof runs
%% under the division's own witness.
xa_be_x64_leaf_div_scan(Code, Lbls, Preds, I, Wits, Zin, Done) ->
    case (I >= al_len(Code)) of
        true -> true;
        false ->
            Ins = al_at(Code, I),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case (Op =:= 238) of
                true -> nil;
                false -> case (not al_truthy(xa_be_x64_leaf_in_p(Op, [65, 66]))) of
                    true -> xa_be_x64_leaf_div_scan(Code, Lbls, Preds, al_wrap((I + 1)), Wits, Zin, Done);
                    false -> Tag = case (xa_list_len(Ins) =:= 3) of
                        true -> al_nth(2, Ins);
                        false -> nil
                    end,
                    Nm = case al_truthy(xa_be_leaf_div_tag_p(Tag)) of
                        true -> al_nth(1, Tag);
                        false -> nil
                    end,
                    W = case (al_truthy(Nm) andalso (not maps:is_key(Nm, Done))) of
                        true -> xa_be_leaf_wit_of(Wits, Nm);
                        false -> nil
                    end,
                    Rd = al_nth(1, Ins),
                    Ex = case ((W =:= nil orelse W =:= []) orelse (not is_number(Rd)) orelse (Rd =:= 0) orelse (Rd =:= 2)) of
                        true -> nil;
                        false -> case (Op =:= 65) of
                            true -> Z = xa_be_x64_leaf_rdx_zero(Code, al_wrap((I - 1))),
                            case (Z >= 0) of
                                true -> [al_cons(Z, al_wrap((I - 1)))];
                                false -> nil
                            end;
                            false -> case ((I > 0) andalso (al_at(Code, al_wrap((I - 1))) =:= [52])) of
                                true -> xa_be_x64_leaf_sdiv_ex(Code, Lbls, Preds, I, Rd);
                                false -> nil
                            end
                        end
                    end,
                    Rk = case ((is_list(Ex) andalso Ex =/= []) andalso (al_nth(3, Tag) =:= al_cons(gpr, 0))) of
                        true -> xa_be_x64_leaf_rax_load(Code, al_wrap((I - 1)));
                        false -> -1
                    end,
                    Ex1 = case (Rk >= 0) of
                        true -> al_cons([rax | al_cons(Rk, al_wrap((I - 1)))], Ex);
                        false -> Ex
                    end,
                    case (is_list(Ex) andalso Ex =/= []) of
                        true ->
                            case al_truthy(xa_be_x64_leaf_bind_p(Code, Preds, al_wrap((I - 1)), 0, al_nth(2, Tag), Ex)) of
                                true ->
                                    case al_truthy(xa_be_x64_leaf_bind_p(Code, Preds, al_wrap((I - 1)), Rd, al_nth(3, Tag), Ex1)) of
                                        true ->
                                            case al_truthy(xa_be_x64_leaf_wwalk(Code, Lbls, Preds, al_wrap((I - 1)), Rd, nil, W, Zin, #{}, 512)) of
                                                true ->
                                                    xa_be_x64_leaf_div_scan(Code, Lbls, Preds, al_wrap((I + 1)), Wits, Zin, al_put(Done, Nm, true));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
                end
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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

