% [Alien pure view (erlang) | 49 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_x64_leaf_flags_may_write_p/1, xa_be_a64_leaf_nzcv_may_write_p/1, xa_be_leaf_mir_labels/4, xa_be_leaf_mir_preds/4, xa_be_leaf_mir_br_lbl/2, xa_be_leaf_mir_term_p/2, xa_be_leaf_mir_pad_p/1, xa_be_leaf_mir_fall_pred/3, xa_be_x64_leaf_pre_ins_p/1, xa_be_a64_leaf_pre_ins_p/1, xa_be_leaf_prefix_ok_p/3, xa_be_leaf_prefix_wl/6, xa_be_leaf_prefix_blk/7, xa_be_x64_leaf_writes_p/2, xa_be_x64_leaf_zero_test_p/2, xa_be_leaf_wit_of/2, xa_be_leaf_w2_p/1, xa_be_leaf_sar_ok_p/1, xa_be_leaf_w1_word_ok_p/2, xa_be_x64_leaf_wwalk/10, xa_be_x64_leaf_wpreds/11, xa_be_x64_leaf_zwalk/7, xa_be_x64_leaf_zpreds/8, xa_be_x64_leaf_zdef/10, xa_be_x64_leaf_bind_p/6, xa_be_x64_leaf_bwalk/9, xa_be_x64_leaf_bpreds/10, xa_be_x64_leaf_chain_src/3, xa_be_x64_leaf_copy_into_loc_p/3, xa_be_x64_leaf_slot_written_p/2, xa_be_x64_leaf_loc_written_p/2, xa_be_x64_leaf_div_clobber_p/3, xa_be_x64_leaf_ex_at_p/2, xa_be_x64_leaf_rdx_shadow_p/3, xa_be_x64_leaf_in_shadow_p/2, xa_be_x64_leaf_no_branch_in/3, xa_be_x64_leaf_rdx_zero/2, xa_be_x64_leaf_same_val_p/4, xa_be_x64_leaf_reach_def/3, xa_be_x64_leaf_sdiv_ex/5, xa_be_x64_leaf_guard_pair/4, xa_be_x64_leaf_guard_div_p/3, xa_be_x64_leaf_guard_min/2, xa_be_x64_leaf_min_reach/4, xa_be_x64_leaf_reach_wl/5, xa_be_x64_leaf_succs/3, xa_be_x64_leaf_rdx_kill_p/1, xa_be_x64_leaf_div_ok_p/3, xa_be_x64_leaf_div_scan/7]).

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

%% True when x86-64 MIR ins is legal in a prefix range: GPR ALU / move / flag / shift, bswap, bsf/bsr, mul/imul,
%% cqo, labels, padding, control flow, and the whitelisted GPR spill / reload of a private rbp slot (the clone body
%% reaches rbp only through descriptor spill slots). Any FPR/SIMD use, other memory access (rt_val_t too), division,
%% feature-gated `popcnt`/`tzcnt`, or unknown opcode is NON_PRE.
xa_be_x64_leaf_pre_ins_p(Ins) ->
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
                    207
                ]
            ) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (((al_car(Ins) =:= 2) andalso (al_nth(2, Ins) =:= 5)) orelse
                        ((al_car(Ins) =:= 3) andalso (al_nth(1, Ins) =:= 5)))
            end;
        false -> nil
    end.

%% True when AArch64 MIR ins is legal in a prefix range: GPR ALU / move / flag ops, rbit, clz, rev, smulh / umulh,
%% mul / madd / msub, labels and control flow. FP, memory, division and every unknown op are NON_PRE.
xa_be_a64_leaf_pre_ins_p(Ins) ->
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            xa_be_x64_leaf_in_p(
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
            );
        false -> nil
    end.

%% Forward OR fixpoint of `touched` (a NON_PRE instruction executed) over the clone CFG from the entry (index 0,
%% synthetic incoming `false`). Fails ('fail) when a branch to the bailout label is reachable with touched = t, so
%% no NON_PRE instruction is ever hoisted across a cut; returns t otherwise.
xa_be_leaf_prefix_ok_p(Code, Isa, Bail) ->
    Lbls = xa_be_leaf_mir_labels(
        Code,
        0,
        case (Isa =:= "x86-64") of
            true -> 0;
            false -> lbl
        end,
        #{}
    ),
    xa_be_leaf_prefix_wl(Code, Isa, Bail, Lbls, [[0]], #{}).

%% Worklist over (index . touched) entry states; st maps a block-start index to the joined touched state seen.
xa_be_leaf_prefix_wl(Code, Isa, Bail, Lbls, Wl, St) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false -> I = al_car(al_car(Wl)),
        Tin = al_cdr(al_car(Wl)),
        Old = case maps:is_key(I, St) of
            true -> maps:get(I, St, nil);
            false -> none
        end,
        case ((Old =:= true) orelse ((Old =:= nil) andalso (Tin =:= nil orelse Tin =:= []))) of
            true -> xa_be_leaf_prefix_wl(Code, Isa, Bail, Lbls, al_cdr(Wl), St);
            false ->
                R = xa_be_leaf_prefix_blk(
                    Code,
                    Isa,
                    Bail,
                    Lbls,
                    al_wrap((I + 1)),
                    case Tin of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (Old =:= true) end,
                    al_cdr(Wl)
                ),
                case (R =:= fail) of
                    true -> nil;
                    false ->
                        xa_be_leaf_prefix_wl(
                            Code,
                            Isa,
                            Bail,
                            Lbls,
                            R,
                            al_put(St, I, case Tin of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> (Old =:= true) end)
                        )
                end
        end
    end.

%% Walk straight-line code from i with touched state tin, pushing successor states; 'fail at a touched bailout.
xa_be_leaf_prefix_blk(Code, Isa, Bail, Lbls, I, Tin, Wl) ->
    case (I >= al_len(Code)) of
        true -> Wl;
        false ->
            Ins = al_at(Code, I),
            L = xa_be_leaf_mir_br_lbl(Ins, Isa),
            LblP = ((is_list(Ins) andalso Ins =/= []) andalso
                (al_car(Ins) =:= case (Isa =:= "x86-64") of
                    true -> 0;
                    false -> lbl
                end)),
            T1 = case Tin of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not al_truthy(case (Isa =:= "x86-64") of
    true -> xa_be_x64_leaf_pre_ins_p(Ins);
    false -> xa_be_a64_leaf_pre_ins_p(Ins)
end))
            end,
            case (al_truthy(LblP) andalso (I > 0)) of
                true -> al_cons(al_cons(I, Tin), Wl);
                false -> case ((L =:= Bail) andalso al_truthy(Tin)) of
                    true -> fail;
                    false -> case al_truthy(xa_be_leaf_mir_term_p(Ins, Isa)) of
                        true -> case ((L =:= nil orelse L =:= []) orelse (L =:= Bail)) of
                            true -> Wl;
                            false -> case maps:is_key(L, Lbls) of
                                true -> al_cons(al_cons(maps:get(L, Lbls, nil), Tin), Wl);
                                false -> fail
                            end
                        end;
                        false -> case ((not (L =:= nil orelse L =:= [])) andalso (not (L =:= Bail))) of
                            true -> case maps:is_key(L, Lbls) of
                                true ->
                                    xa_be_leaf_prefix_blk(
                                        Code,
                                        Isa,
                                        Bail,
                                        Lbls,
                                        al_wrap((I + 1)),
                                        T1,
                                        al_cons(al_cons(maps:get(L, Lbls, nil), Tin), Wl)
                                    );
                                false -> fail
                            end;
                            false -> xa_be_leaf_prefix_blk(Code, Isa, Bail, Lbls, al_wrap((I + 1)), T1, Wl)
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

%% W1/W2 backward walk for the divisor of ONE MIR division under that division's own witness w (Section 3.4 (a)/(d)):
%% starting just before index p with the divisor value in register cur, EVERY path must reach the proof w names and no
%% other. W1 `('w1 . u)`: only a nonzero immediate materialization whose normalized word is u (copy links only); a zero
%% test never satisfies W1 (Sol R2-H1). W2: only a zero test of the chain register whose nonzero edge leads to the
%% division with zero intervening writes (the not-taken edge of an adjacent `test/cmp; je`, or the taken edge of an
%% adjacent `test/cmp; jne`), never a constant. Copy links are `mov cur, src` and, ONLY under `('w2 . t)`, at most one
%% `sar cur, 3` whose input carries a MIR low3-zero proof on every path (`xa-be-x64-leaf-zwalk` from the tagged entry
%% registers zin): `test r, r; je bail; sar r, 3; div r` divides by zero for an unconstrained r = 1..7 (Neon R1 HIGH-1,
%% Sol R2-H1). A path reaching the clone entry, the synthetic C-call edge, fails; seen guards revisited labels.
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
            case (maps:is_key(L, Seen) orelse
                (P =:= 0) orelse
                ((not maps:is_key(L, Preds)) andalso (xa_be_leaf_mir_fall_pred(Code, P, "x86-64") < 0))) of
                true -> nil;
                false ->
                    xa_be_x64_leaf_wpreds(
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
                        al_put(Seen, L, true),
                        al_wrap((Fuel - 1))
                    )
            end;
            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [5, 6])) of
                true -> case (al_truthy(xa_be_leaf_w2_p(W)) andalso
                    (al_nth(1, Ins) =:= "e") andalso
                    (P > 0) andalso
                    al_truthy(xa_be_x64_leaf_zero_test_p(al_at(Code, al_wrap((P - 1))), Cur))) of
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
    end.

%% Every predecessor of a label (branches js, plus the fallthrough index fp when >= 0) must reach a witness: under W2 the
%% taken edge of an adjacent zero test of cur and `jne` is one; a `je` edge into the label is rejected; every other edge
%% (and, under W1, every zero-test edge) continues the walk.
xa_be_x64_leaf_wpreds(Code, Lbls, Preds, Js, Fp, Cur, SarP, W, Zin, Seen, Fuel) ->
    case (Js =:= nil orelse Js =:= []) of
        true -> case (Fp >= 0) of
            true -> xa_be_x64_leaf_wwalk(Code, Lbls, Preds, Fp, Cur, SarP, W, Zin, Seen, Fuel);
            false -> true
        end;
        false -> J = al_car(Js),
        B = al_at(Code, J),
        case al_truthy(case (al_truthy(xa_be_leaf_w2_p(W)) andalso
            al_truthy(xa_be_x64_leaf_in_p(al_car(B), [5, 6])) andalso
            (al_nth(1, B) =:= "ne") andalso
            (J > 0) andalso
            al_truthy(xa_be_x64_leaf_zero_test_p(al_at(Code, al_wrap((J - 1))), Cur))) of
            true -> true;
            false ->
                case (not (al_truthy(xa_be_x64_leaf_in_p(al_car(B), [5, 6])) andalso (al_nth(1, B) =:= "e"))) of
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
            Fp = xa_be_leaf_mir_fall_pred(Code, P, "x86-64"),
            case maps:is_key(L, Seen) of
                true -> nil;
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
                            al_put(Seen, L, true),
                            al_wrap((Fuel - 1))
                        )
                    end
                end
            end;
            false -> case (not al_truthy(xa_be_x64_leaf_writes_p(Ins, R))) of
                true -> xa_be_x64_leaf_zwalk(Code, Preds, al_wrap((P - 1)), R, Zin, Seen, al_wrap((Fuel - 1)));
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

%% True when loc is rdx and index p is one of THIS division's own rdx clobbers ex (`(s . e)` records): a write with the
%% same shape at any other index (another division's, or an unrelated `mov rdx, INT64_MIN`) is never exempt.
xa_be_x64_leaf_div_clobber_p(P, Loc, Ex) ->
    case (Loc =:= al_cons(gpr, 2)) of true -> xa_be_x64_leaf_ex_at_p(Ex, P); false -> nil end.

xa_be_x64_leaf_ex_at_p(Ex, P) ->
    case (Ex =:= nil orelse Ex =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Ex)) =:= P) of
            true -> true;
            false -> xa_be_x64_leaf_ex_at_p(al_cdr(Ex), P)
        end
    end.

%% True when loc is rdx and the point just after index p lies in the shadow of one of the division's own rdx clobbers ex
%% (the range [s, e], or the index map e), where rdx may hold the clobber's output rather than the AIR operand.
xa_be_x64_leaf_rdx_shadow_p(P, Loc, Ex) ->
    case (Loc =:= al_cons(gpr, 2)) of true -> xa_be_x64_leaf_in_shadow_p(Ex, P); false -> nil end.

xa_be_x64_leaf_in_shadow_p(Ex, P) ->
    E = case (Ex =:= nil orelse Ex =:= []) of
        true -> nil;
        false -> al_cdr(al_car(Ex))
    end,
    case (Ex =:= nil orelse Ex =:= []) of
        true -> nil;
        false -> case al_truthy(case is_number(E) of
            true -> ((P >= al_car(al_car(Ex))) andalso (P =< E));
            false -> maps:is_key(P, E)
        end) of
            true -> true;
            false -> xa_be_x64_leaf_in_shadow_p(al_cdr(Ex), P)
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
            G = case ((xa_list_len(Js) =:= 2) andalso (xa_be_leaf_mir_fall_pred(Code, K, "x86-64") < 0)) of
                true -> xa_be_x64_leaf_guard_pair(Code, al_car(Js), al_nth(1, Js), Rd);
                false -> nil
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

%% The adjacent pair `cmp r_num, r_min; jne ok` at j - 1, j where r_num holds rax and r_min's reaching definition
%% is `mov r_min, INT64_MIN` at d with zero intervening writes (and so no label): d when r_min is rdx and no branch lies
%% between d and the `cmp`, t for another r_min, nil otherwise.
xa_be_x64_leaf_guard_min(Code, J) ->
    B = al_at(Code, J),
    C = case (J > 0) of
        true -> al_at(Code, al_wrap((J - 1)));
        false -> nil
    end,
    case ((al_car(B) =:= 5) andalso
        (al_nth(1, B) =:= "ne") andalso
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
                    case (is_list(Ex) andalso Ex =/= []) of
                        true ->
                            case al_truthy(xa_be_x64_leaf_bind_p(Code, Preds, al_wrap((I - 1)), 0, al_nth(2, Tag), Ex)) of
                                true ->
                                    case al_truthy(xa_be_x64_leaf_bind_p(Code, Preds, al_wrap((I - 1)), Rd, al_nth(3, Tag), Ex)) of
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

