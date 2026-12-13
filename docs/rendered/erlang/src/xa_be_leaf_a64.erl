% [Alien pure view (erlang) | 58 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_a64_leaf_gmask/1, xa_be_a64_leaf_fmask/0, xa_be_a64_leaf_cc4/1, xa_be_a64_leaf_gread_p/3, xa_be_a64_leaf_greads_p/4, xa_be_a64_leaf_freads_ok_p/3, xa_be_a64_leaf_xfer/10, xa_be_a64_leaf_gw_ok_p/2, xa_be_a64_leaf_base_ok_p/3, xa_be_a64_leaf_u_mins/4, xa_be_a64_leaf_ldst_size/1, xa_be_a64_leaf_u_mem/3, xa_be_a64_leaf_scaled_ok_p/2, xa_be_a64_leaf_simm9_p/1, xa_be_a64_leaf_imm7_p/1, xa_be_a64_leaf_st_eq_p/2, xa_be_a64_leaf_meet/2, xa_be_a64_leaf_u_walk/8, xa_be_a64_leaf_u_emit/7, xa_be_a64_leaf_gw/1, xa_be_a64_leaf_gw_mask/2, xa_be_a64_leaf_or_regs/2, xa_be_a64_leaf_clone_u/9, xa_be_a64_leaf_bail_refs/3, xa_be_a64_leaf_writes_p/2, xa_be_a64_leaf_imm_word/4, xa_be_a64_leaf_hw_ok_p/1, xa_be_a64_leaf_movk_apply/2, xa_be_a64_leaf_bm_word/3, xa_be_a64_leaf_hibit/2, xa_be_a64_leaf_bm_rep/4, xa_be_a64_leaf_gpr_p/1, xa_be_a64_leaf_wwalk/9, xa_be_a64_leaf_wpreds/10, xa_be_a64_leaf_zwalk/7, xa_be_a64_leaf_zpreds/8, xa_be_a64_leaf_zdef/10, xa_be_a64_leaf_bind_p/5, xa_be_a64_leaf_bwalk/8, xa_be_a64_leaf_bpreds/9, xa_be_a64_leaf_div_ok_p/3, xa_be_a64_leaf_div_scan/6, xa_be_a64_leaf_arg_regs/4, xa_be_a64_leaf_cs_pairs/4, xa_be_a64_leaf_slot_moves/3, xa_be_a64_leaf_prologue/1, xa_be_a64_leaf_epilogue/2, xa_be_a64_leaf_bail_stub/2, xa_be_a64_leaf_frame_rets/3, xa_be_a64_leaf_fast_body/5, xa_be_a64_leaf_final_ok_p/4, xa_be_a64_leaf_final_scan/6, xa_be_a64_leaf_ra_tgt_cs/0, xa_be_a64_leaf_u_compile/4, xa_be_a64_leaf_u_clone_checked/10, xa_be_a64_leaf_u_try/3, xa_be_a64_leaf_emit_tramp3/4, xa_be_a64_leaf_tramp3_try/4]).

%% Allowed GPR mask: x0..x17 always, x19..x27 when cs-p; never x18 (platform), x28 (TC), x29/x30, sp.
xa_be_a64_leaf_gmask(CsP) ->
    (262143 bor case al_truthy(CsP) of
    true -> 267911168;
    false -> 0
end).

%% Allowed FPR mask: the AAPCS64 volatile d0..d7 and d16..d31 (d8..d15 strictly forbidden).
xa_be_a64_leaf_fmask() ->
    4294902015.

%% NZCV bits a condition code observes (4-bit form of `xa-be-a64-leaf-cc-mask`), -1 for an unsupported code.
xa_be_a64_leaf_cc4(Cc) ->
    M = xa_be_a64_leaf_cc_mask(Cc),
    case (M < 0) of
        true -> -1;
        false -> (M bsr 20)
    end.

%% True when GPR read r is defined in g (x31 only where zr-p: the encoding field means XZR, never SP).
xa_be_a64_leaf_gread_p(R, G, ZrP) ->
    case case al_truthy(ZrP) of true -> (R =:= 31); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (is_number(R) andalso
                (R >= 0) andalso
                (R =< 30) andalso
                (not ((G band al_wrap((1 bsl (R band 63)))) =:= 0)))
    end.

%% True when every GPR read of ins at positions ps is defined.
xa_be_a64_leaf_greads_p(Ins, Ps, G, ZrP) ->
    case (Ps =:= nil orelse Ps =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_be_a64_leaf_gread_p(al_nth(al_car(Ps), Ins), G, ZrP)) of
                true ->
                    xa_be_a64_leaf_greads_p(Ins, al_cdr(Ps), G, ZrP);
                false -> nil
            end
    end.

%% True when every FPR read of ins at positions ps is an allowed, defined register.
xa_be_a64_leaf_freads_ok_p(Ins, Ps, F) ->
    case (Ps =:= nil orelse Ps =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                R = al_nth(al_car(Ps), Ins),
                case is_number(R) of
                    true ->
                        case (R >= 0) of
                            true ->
                                case (R =< 31) of
                                    true ->
                                        case (not ((F band al_wrap((1 bsl (R band 63)))) =:= 0)) of
                                            true ->
                                                case (not ((xa_be_a64_leaf_fmask() band al_wrap((1 bsl (R band 63)))) =:= 0)) of
                                                    true ->
                                                        xa_be_a64_leaf_freads_ok_p(Ins, al_cdr(Ps), F);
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
            end
    end.

%% One checked transfer: exact arity, reads defined (gr GPR positions, fr FPR positions), condition code at cc-pos
%% reading only defined NZCV bits, then the writes: wk 'g (GPR at position 1, allowed by amask), 'f (FPR at 1),
%% 'gg (GPRs at 1 and 2, distinct), or nil; flags-def sets NZCV bits. Returns the new state or 'fail.
xa_be_a64_leaf_xfer(Ins, S, Arity, Gr, Fr, ZrP, Wk, CcPos, FlagsDef, Amask) ->
    G = al_at(S, 0),
    F = al_at(S, 1),
    N = al_at(S, 2),
    Cc = case al_truthy(CcPos) of
        true -> xa_be_a64_leaf_cc4(al_nth(CcPos, Ins));
        false -> 0
    end,
    D1 = al_nth(1, Ins),
    D2 = al_nth(2, Ins),
    Gok = xa_be_a64_leaf_gw_ok_p(D1, Amask),
    case ((xa_list_len(Ins) =:= Arity) andalso
        (Cc >= 0) andalso
        ((Cc band N) =:= Cc) andalso
        al_truthy(xa_be_a64_leaf_greads_p(Ins, Gr, G, ZrP)) andalso
        al_truthy(xa_be_a64_leaf_freads_ok_p(Ins, Fr, F)) andalso
        al_truthy(case (Wk =:= nil orelse Wk =:= []) of
            true -> true;
            false -> case (Wk =:= g) of
                true -> Gok;
                false -> case (Wk =:= f) of
                    true -> (is_number(D1) andalso
                        (D1 >= 0) andalso
                        (D1 =< 31) andalso
                        (not ((xa_be_a64_leaf_fmask() band al_wrap((1 bsl (D1 band 63)))) =:= 0)));
                    false -> case al_truthy(Gok) of
                        true ->
                            case al_truthy(xa_be_a64_leaf_gw_ok_p(D2, Amask)) of true -> (not (D1 =:= D2)); false -> nil end;
                        false -> nil
                    end
                end
            end
        end)) of
        true ->
            al_vec([
                case (Wk =:= g) of
                    true -> (G bor al_wrap((1 bsl (D1 band 63))));
                    false -> case (Wk =:= gg) of
                        true -> ((G bor al_wrap((1 bsl (D1 band 63)))) bor al_wrap((1 bsl (D2 band 63))));
                        false -> G
                    end
                end,
                case (Wk =:= f) of
                    true -> (F bor al_wrap((1 bsl (D1 band 63))));
                    false -> F
                end,
                (N bor FlagsDef)
            ]);
        false -> fail
    end.

%% True when r is an allowed GPR destination under amask.
xa_be_a64_leaf_gw_ok_p(R, Amask) ->
    (is_number(R) andalso
        (R >= 0) andalso
        (R =< 30) andalso
        (not ((Amask band al_wrap((1 bsl (R band 63)))) =:= 0))).

%% True when base register r of a memory form is an allowed, defined GPR (never sp / x29 / xzr).
xa_be_a64_leaf_base_ok_p(R, S, Amask) ->
    case al_truthy(xa_be_a64_leaf_gw_ok_p(R, Amask)) of
        true ->
            xa_be_a64_leaf_gread_p(R, al_at(S, 0), nil);
        false -> nil
    end.

%% Transfer of ins under the leaf allowlist (register-only integer / scalar FP forms of `xa-be-a64-leaf-mins`, plus
%% sdiv/udiv, plus with mem-p the Section 3.3 foreign load/store catalogue); 'fail closes.
xa_be_a64_leaf_u_mins(Ins, S, Amask, MemP) ->
    case al_car(Ins) of
        lbl -> S;
        AlCase_1 when AlCase_1 =:= nop; AlCase_1 =:= ret -> xa_be_a64_leaf_xfer(Ins, S, 1, nil, nil, nil, nil, nil, 0, Amask);
        b -> xa_be_a64_leaf_xfer(Ins, S, 2, nil, nil, nil, nil, nil, 0, Amask);
        AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far' -> xa_be_a64_leaf_xfer(Ins, S, 3, nil, nil, nil, nil, 1, 0, Amask);
        AlCase_3 when AlCase_3 =:= cbz; AlCase_3 =:= cbnz; AlCase_3 =:= 'cbz-far'; AlCase_3 =:= 'cbnz-far' -> xa_be_a64_leaf_xfer(Ins, S, 3, [1], nil, nil, nil, nil, 0, Amask);
        AlCase_4 when AlCase_4 =:= tbz; AlCase_4 =:= tbnz; AlCase_4 =:= 'tbz-far'; AlCase_4 =:= 'tbnz-far' -> xa_be_a64_leaf_xfer(Ins, S, 4, [1], nil, nil, nil, nil, 0, Amask);
        AlCase_5 when AlCase_5 =:= movz; AlCase_5 =:= movn -> xa_be_a64_leaf_xfer(Ins, S, 4, nil, nil, nil, g, nil, 0, Amask);
        movk -> xa_be_a64_leaf_xfer(Ins, S, 4, [1], nil, nil, g, nil, 0, Amask);
        AlCase_6 when AlCase_6 =:= 'mov-rr'; AlCase_6 =:= 'neg-r'; AlCase_6 =:= 'mvn-r'; AlCase_6 =:= clz; AlCase_6 =:= rbit; AlCase_6 =:= rev; AlCase_6 =:= rev32 -> xa_be_a64_leaf_xfer(Ins, S, 3, [2], nil, nil, g, nil, 0, Amask);
        AlCase_7 when AlCase_7 =:= 'add-i'; AlCase_7 =:= 'sub-i'; AlCase_7 =:= 'add-i12'; AlCase_7 =:= 'sub-i12'; AlCase_7 =:= 'ror-i32'; AlCase_7 =:= 'ror-i64' -> xa_be_a64_leaf_xfer(Ins, S, 4, [2], nil, nil, g, nil, 0, Amask);
        AlCase_8 when AlCase_8 =:= ubfm; AlCase_8 =:= sbfm -> xa_be_a64_leaf_xfer(Ins, S, 5, [2], nil, nil, g, nil, 0, Amask);
        AlCase_9 when AlCase_9 =:= 'and-bm'; AlCase_9 =:= 'orr-bm'; AlCase_9 =:= 'eor-bm'; AlCase_9 =:= 'and-bm0'; AlCase_9 =:= 'orr-bm0'; AlCase_9 =:= 'eor-bm0' -> xa_be_a64_leaf_xfer(Ins, S, 5, [2], nil, true, g, nil, 0, Amask);
        AlCase_10 when AlCase_10 =:= 'add-r'; AlCase_10 =:= 'sub-r'; AlCase_10 =:= 'and-r'; AlCase_10 =:= 'bic-r'; AlCase_10 =:= 'orr-r'; AlCase_10 =:= 'orn-r'; AlCase_10 =:= 'eor-r'; AlCase_10 =:= mul; AlCase_10 =:= smulh; AlCase_10 =:= umulh; AlCase_10 =:= lslv; AlCase_10 =:= lsrv; AlCase_10 =:= asrv; AlCase_10 =:= rorv; AlCase_10 =:= rorv32 -> xa_be_a64_leaf_xfer(Ins, S, 4, [2, 3], nil, true, g, nil, 0, Amask);
        AlCase_11 when AlCase_11 =:= sdiv; AlCase_11 =:= udiv -> xa_be_a64_leaf_xfer(
            Ins,
            S,
            case al_truthy(xa_be_leaf_div_tag_p(al_nth(4, Ins))) of
                true -> 5;
                false -> 4
            end,
            [2, 3],
            nil,
            true,
            g,
            nil,
            0,
            Amask
        );
        AlCase_12 when AlCase_12 =:= madd; AlCase_12 =:= msub -> xa_be_a64_leaf_xfer(Ins, S, 5, [2, 3, 4], nil, true, g, nil, 0, Amask);
        AlCase_13 when AlCase_13 =:= 'add-r-lsl'; AlCase_13 =:= 'add-r-lsr'; AlCase_13 =:= 'add-r-asr'; AlCase_13 =:= 'sub-r-lsl'; AlCase_13 =:= 'sub-r-lsr'; AlCase_13 =:= 'sub-r-asr'; AlCase_13 =:= 'and-r-lsl'; AlCase_13 =:= 'and-r-lsr'; AlCase_13 =:= 'and-r-asr'; AlCase_13 =:= 'orr-r-lsl'; AlCase_13 =:= 'orr-r-lsr'; AlCase_13 =:= 'orr-r-asr'; AlCase_13 =:= 'eor-r-lsl'; AlCase_13 =:= 'eor-r-lsr'; AlCase_13 =:= 'eor-r-asr' -> xa_be_a64_leaf_xfer(Ins, S, 5, [2, 3], nil, true, g, nil, 0, Amask);
        AlCase_14 when AlCase_14 =:= 'adds-r'; AlCase_14 =:= 'subs-r' -> xa_be_a64_leaf_xfer(Ins, S, 4, [2, 3], nil, true, g, nil, 15, Amask);
        AlCase_15 when AlCase_15 =:= 'adds-i'; AlCase_15 =:= 'subs-i'; AlCase_15 =:= 'adds-i12'; AlCase_15 =:= 'subs-i12' -> xa_be_a64_leaf_xfer(Ins, S, 4, [2], nil, nil, g, nil, 15, Amask);
        AlCase_16 when AlCase_16 =:= 'cmp-i'; AlCase_16 =:= 'cmn-i'; AlCase_16 =:= 'cmp-i12'; AlCase_16 =:= 'cmn-i12' -> xa_be_a64_leaf_xfer(Ins, S, 3, [1], nil, nil, nil, nil, 15, Amask);
        AlCase_17 when AlCase_17 =:= 'tst-bm'; AlCase_17 =:= 'tst-bm0' -> xa_be_a64_leaf_xfer(Ins, S, 4, [1], nil, nil, nil, nil, 15, Amask);
        AlCase_18 when AlCase_18 =:= 'cmp-r'; AlCase_18 =:= 'cmp-r-asr63'; AlCase_18 =:= 'tst-r' -> xa_be_a64_leaf_xfer(Ins, S, 3, [1, 2], nil, true, nil, nil, 15, Amask);
        AlCase_19 when AlCase_19 =:= 'cmp-r-lsl'; AlCase_19 =:= 'cmp-r-lsr'; AlCase_19 =:= 'cmp-r-asr'; AlCase_19 =:= 'tst-r-lsl'; AlCase_19 =:= 'tst-r-lsr'; AlCase_19 =:= 'tst-r-asr' -> xa_be_a64_leaf_xfer(Ins, S, 4, [1, 2], nil, true, nil, nil, 15, Amask);
        'ccmp-i' -> xa_be_a64_leaf_xfer(Ins, S, 5, [1], nil, true, nil, 4, 15, Amask);
        AlCase_20 when AlCase_20 =:= csel; AlCase_20 =:= csinc; AlCase_20 =:= csinv; AlCase_20 =:= csneg -> xa_be_a64_leaf_xfer(Ins, S, 5, [2, 3], nil, true, g, 4, 0, Amask);
        cset -> xa_be_a64_leaf_xfer(Ins, S, 3, nil, nil, nil, g, 2, 0, Amask);
        'adr-ldr-x' -> case (al_nth(2, Ins) =:= "rt_val_t") of
            true -> xa_be_a64_leaf_xfer(Ins, S, 3, nil, nil, nil, g, nil, 0, Amask);
            false -> fail
        end;
        AlCase_21 when AlCase_21 =:= 'fadd-d'; AlCase_21 =:= 'fsub-d'; AlCase_21 =:= 'fmul-d'; AlCase_21 =:= 'fdiv-d' -> xa_be_a64_leaf_xfer(Ins, S, 4, nil, [2, 3], nil, f, nil, 0, Amask);
        AlCase_22 when AlCase_22 =:= 'fsqrt-d'; AlCase_22 =:= 'fmov-dd'; AlCase_22 =:= 'fcvt-ds'; AlCase_22 =:= 'fcvt-sd' -> xa_be_a64_leaf_xfer(Ins, S, 3, nil, [2], nil, f, nil, 0, Amask);
        AlCase_23 when AlCase_23 =:= 'fmadd-d'; AlCase_23 =:= 'fmsub-d' -> xa_be_a64_leaf_xfer(Ins, S, 5, nil, [2, 3, 4], nil, f, nil, 0, Amask);
        AlCase_24 when AlCase_24 =:= 'fmov-dx'; AlCase_24 =:= 'scvtf-dx' -> xa_be_a64_leaf_xfer(Ins, S, 3, [2], nil, true, f, nil, 0, Amask);
        'fmov-xd' -> xa_be_a64_leaf_xfer(Ins, S, 3, nil, [2], nil, g, nil, 0, Amask);
        'fcmp-d' -> xa_be_a64_leaf_xfer(Ins, S, 3, nil, [1, 2], nil, nil, nil, 15, Amask);
        'fcsel-d' -> xa_be_a64_leaf_xfer(Ins, S, 5, nil, [2, 3], nil, f, 4, 0, Amask);
        _ -> case al_truthy(MemP) of
            true -> xa_be_a64_leaf_u_mem(Ins, S, Amask);
            false -> fail
        end
    end.

%% Byte width of a scaled / unscaled load or store opcode, or 0.
xa_be_a64_leaf_ldst_size(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'ldr-rd'; AlCase_1 =:= 'str-rd' -> 8;
        AlCase_2 when AlCase_2 =:= 'ldr-w'; AlCase_2 =:= 'str-w'; AlCase_2 =:= 'ldrsw-x'; AlCase_2 =:= 'ldur-w'; AlCase_2 =:= 'stur-w'; AlCase_2 =:= 'ldursw-x'; AlCase_2 =:= 'ldr-s'; AlCase_2 =:= 'str-s'; AlCase_2 =:= 'ldur-s'; AlCase_2 =:= 'stur-s'; AlCase_2 =:= 'ldr-rw'; AlCase_2 =:= 'str-rw'; AlCase_2 =:= 'ldrsw-rx'; AlCase_2 =:= 'ldr-rs'; AlCase_2 =:= 'str-rs' -> 4;
        AlCase_3 when AlCase_3 =:= 'ldr-h'; AlCase_3 =:= 'str-h'; AlCase_3 =:= 'ldrsh-x'; AlCase_3 =:= 'ldur-h'; AlCase_3 =:= 'stur-h'; AlCase_3 =:= 'ldursh-x'; AlCase_3 =:= 'ldr-rh'; AlCase_3 =:= 'str-rh'; AlCase_3 =:= 'ldrsh-rx' -> 2;
        AlCase_4 when AlCase_4 =:= 'ldr-b'; AlCase_4 =:= 'str-b'; AlCase_4 =:= 'ldrsb-x'; AlCase_4 =:= 'ldur-b'; AlCase_4 =:= 'stur-b'; AlCase_4 =:= 'ldursb-x'; AlCase_4 =:= 'ldr-rb'; AlCase_4 =:= 'str-rb'; AlCase_4 =:= 'ldrsb-rx' -> 1;
        _ -> 0
    end.

%% Foreign-memory half of the catalogue: scaled unsigned-offset, unscaled simm9 and register-offset GPR / D / S loads
%% and stores, ldp-off / stp-off pair copies, with the base an allowed defined GPR (never sp / x29 / xzr).
xa_be_a64_leaf_u_mem(Ins, S, Amask) ->
    Op = al_car(Ins),
    Sz = xa_be_a64_leaf_ldst_size(Op),
    Off = al_nth(3, Ins),
    case al_truthy(xa_be_x64_leaf_in_p(Op, ['ldr-x', 'ldr-w', 'ldrsw-x', 'ldr-h', 'ldrsh-x', 'ldr-b', 'ldrsb-x'])) of
        true -> case (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(2, Ins), S, Amask)) andalso
            al_truthy(xa_be_a64_leaf_scaled_ok_p(Off, Sz))) of
            true -> xa_be_a64_leaf_xfer(Ins, S, 4, nil, nil, nil, g, nil, 0, Amask);
            false -> fail
        end;
        false -> case al_truthy(xa_be_x64_leaf_in_p(
            Op,
            ['ldur-x', 'ldur-w', 'ldursw-x', 'ldur-h', 'ldursh-x', 'ldur-b', 'ldursb-x']
        )) of
            true -> case (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(2, Ins), S, Amask)) andalso
                al_truthy(xa_be_a64_leaf_simm9_p(Off))) of
                true -> xa_be_a64_leaf_xfer(Ins, S, 4, nil, nil, nil, g, nil, 0, Amask);
                false -> fail
            end;
            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['str-x', 'str-w', 'str-h', 'str-b'])) of
                true -> case (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(2, Ins), S, Amask)) andalso
                    al_truthy(xa_be_a64_leaf_scaled_ok_p(Off, Sz))) of
                    true -> xa_be_a64_leaf_xfer(Ins, S, 4, [1], nil, true, nil, nil, 0, Amask);
                    false -> fail
                end;
                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['stur-x', 'stur-w', 'stur-h', 'stur-b'])) of
                    true -> case (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(2, Ins), S, Amask)) andalso
                        al_truthy(xa_be_a64_leaf_simm9_p(Off))) of
                        true -> xa_be_a64_leaf_xfer(Ins, S, 4, [1], nil, true, nil, nil, 0, Amask);
                        false -> fail
                    end;
                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['ldr-d', 'ldr-s', 'ldur-d', 'ldur-s'])) of
                        true -> case (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(2, Ins), S, Amask)) andalso
                            al_truthy(case al_truthy(xa_be_x64_leaf_in_p(Op, ['ldr-d', 'ldr-s'])) of
                                true -> xa_be_a64_leaf_scaled_ok_p(Off, Sz);
                                false -> xa_be_a64_leaf_simm9_p(Off)
                            end)) of
                            true -> xa_be_a64_leaf_xfer(Ins, S, 4, nil, nil, nil, f, nil, 0, Amask);
                            false -> fail
                        end;
                        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['str-d', 'str-s', 'stur-d', 'stur-s'])) of
                            true -> case (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(2, Ins), S, Amask)) andalso
                                al_truthy(case al_truthy(xa_be_x64_leaf_in_p(Op, ['str-d', 'str-s'])) of
                                    true -> xa_be_a64_leaf_scaled_ok_p(Off, Sz);
                                    false -> xa_be_a64_leaf_simm9_p(Off)
                                end)) of
                                true -> xa_be_a64_leaf_xfer(Ins, S, 4, nil, [1], nil, nil, nil, 0, Amask);
                                false -> fail
                            end;
                            false -> case al_truthy(xa_be_x64_leaf_in_p(
                                Op,
                                ['ldr-rx', 'ldr-rw', 'ldr-rh', 'ldr-rb', 'ldrsw-rx', 'ldrsh-rx', 'ldrsb-rx']
                            )) of
                                true -> case (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(2, Ins), S, Amask)) andalso
                                    al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(3, Ins), S, Amask)) andalso
                                    al_truthy(xa_be_x64_leaf_in_p(al_nth(4, Ins), [0, 1]))) of
                                    true -> xa_be_a64_leaf_xfer(Ins, S, 5, nil, nil, nil, g, nil, 0, Amask);
                                    false -> fail
                                end;
                                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['str-rx', 'str-rw', 'str-rh', 'str-rb'])) of
                                    true -> case (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(2, Ins), S, Amask)) andalso
                                        al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(3, Ins), S, Amask)) andalso
                                        al_truthy(xa_be_x64_leaf_in_p(al_nth(4, Ins), [0, 1]))) of
                                        true -> xa_be_a64_leaf_xfer(Ins, S, 5, [1], nil, true, nil, nil, 0, Amask);
                                        false -> fail
                                    end;
                                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['ldr-rd', 'ldr-rs'])) of
                                        true -> case (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(2, Ins), S, Amask)) andalso
                                            al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(3, Ins), S, Amask)) andalso
                                            al_truthy(xa_be_x64_leaf_in_p(al_nth(4, Ins), [0, 1]))) of
                                            true -> xa_be_a64_leaf_xfer(Ins, S, 5, nil, nil, nil, f, nil, 0, Amask);
                                            false -> fail
                                        end;
                                        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['str-rd', 'str-rs'])) of
                                            true -> case (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(2, Ins), S, Amask)) andalso
                                                al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(3, Ins), S, Amask)) andalso
                                                al_truthy(xa_be_x64_leaf_in_p(al_nth(4, Ins), [0, 1]))) of
                                                true -> xa_be_a64_leaf_xfer(Ins, S, 5, nil, [1], nil, nil, nil, 0, Amask);
                                                false -> fail
                                            end;
                                            false -> case (Op =:= 'ldp-off') of
                                                true -> case (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(3, Ins), S, Amask)) andalso
                                                    al_truthy(xa_be_a64_leaf_imm7_p(al_nth(4, Ins)))) of
                                                    true -> xa_be_a64_leaf_xfer(Ins, S, 5, nil, nil, nil, gg, nil, 0, Amask);
                                                    false -> fail
                                                end;
                                                false -> case (Op =:= 'stp-off') of
                                                    true -> case (al_truthy(xa_be_a64_leaf_base_ok_p(al_nth(3, Ins), S, Amask)) andalso
                                                        al_truthy(xa_be_a64_leaf_imm7_p(al_nth(4, Ins)))) of
                                                        true -> xa_be_a64_leaf_xfer(Ins, S, 5, [1, 2], nil, true, nil, nil, 0, Amask);
                                                        false -> fail
                                                    end;
                                                    false -> fail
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

%% True when off is an aligned scaled unsigned imm12 byte offset for an access of sz bytes.
xa_be_a64_leaf_scaled_ok_p(Off, Sz) ->
    (is_number(Off) andalso
        (Sz > 0) andalso
        (Off >= 0) andalso
        (al_mod(Off, Sz) =:= 0) andalso
        (Off =< al_wrap((4095 * Sz)))).

%% True when off fits the unscaled simm9 range [-256, 255].
xa_be_a64_leaf_simm9_p(Off) ->
    (is_number(Off) andalso (Off >= -256) andalso (Off =< 255)).

%% True when k fits a pair simm7 (scaled by 8): [-64, 63].
xa_be_a64_leaf_imm7_p(K) ->
    (is_number(K) andalso (K >= -64) andalso (K =< 63)).

%% True when two split states are equal component by component.
xa_be_a64_leaf_st_eq_p(A, B) ->
    ((al_at(A, 0) =:= al_at(B, 0)) andalso
        (al_at(A, 1) =:= al_at(B, 1)) andalso
        (al_at(A, 2) =:= al_at(B, 2))).

%% Join two states by intersection (a value or flag is defined only when defined on every incoming path).
xa_be_a64_leaf_meet(A, B) ->
    al_vec([
        (al_at(A, 0) band al_at(B, 0)),
        (al_at(A, 1) band al_at(B, 1)),
        (al_at(A, 2) band al_at(B, 2))
    ]).

%% Prove every reachable instruction (worklist of (pc . state), seen: pc -> joined state). A branch to bail is an
%% exit; any other branch must name a clone label; `ret` needs the return register defined (d0 for an `f64`
%% clone, x0 otherwise); a reachable fall-off fails. Returns seen or 'fail.
xa_be_a64_leaf_u_walk(Code, Labels, Wl, Seen, RetTy, Bail, Amask, MemP) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false ->
            Pc = al_car(al_car(Wl)),
            Incoming = al_cdr(al_car(Wl)),
            Old = maps:get(Pc, Seen, nil),
            S = case (Old =:= nil orelse Old =:= []) of
                true -> Incoming;
                false -> xa_be_a64_leaf_meet(Old, Incoming)
            end,
            case ((Pc =:= nil orelse Pc =:= []) orelse (Pc >= al_len(Code))) of
                true -> fail;
                false -> case ((not (Old =:= nil orelse Old =:= [])) andalso al_truthy(xa_be_a64_leaf_st_eq_p(S, Old))) of
                    true -> xa_be_a64_leaf_u_walk(Code, Labels, al_cdr(Wl), Seen, RetTy, Bail, Amask, MemP);
                    false -> Ins = al_at(Code, Pc),
                    Op = al_car(Ins),
                    Bp = xa_be_a64_leaf_branch_pos(Op),
                    Lbl = case al_truthy(Bp) of
                        true -> al_nth(Bp, Ins);
                        false -> nil
                    end,
                    BailP = case al_truthy(Bp) of true -> (Lbl =:= Bail); false -> nil end,
                    Next = xa_be_a64_leaf_u_mins(Ins, S, Amask, MemP),
                    Target = case (al_truthy(Bp) andalso (not al_truthy(BailP))) of
                        true -> maps:get(Lbl, Labels, nil);
                        false -> nil
                    end,
                    Seen1 = al_put(Seen, Pc, S),
                    case ((Next =:= fail) orelse
                        (al_truthy(Bp) andalso (not al_truthy(BailP)) andalso (Target =:= nil orelse Target =:= []))) of
                        true -> fail;
                        false -> case (Op =:= ret) of
                            true -> case al_truthy(case (RetTy =:= "f64") of
                                true -> xa_be_a64_leaf_freads_ok_p([ret, 0], [1], al_at(S, 1));
                                false -> xa_be_a64_leaf_gread_p(0, al_at(S, 0), nil)
                            end) of
                                true -> xa_be_a64_leaf_u_walk(Code, Labels, al_cdr(Wl), Seen1, RetTy, Bail, Amask, MemP);
                                false -> fail
                            end;
                            false -> xa_be_a64_leaf_u_walk(
                                Code,
                                Labels,
                                begin
                                    Fall = case (Op =:= b) of
                                        true -> al_cdr(Wl);
                                        false -> al_cons(al_cons(al_wrap((Pc + 1)), Next), al_cdr(Wl))
                                    end,
                                    case (al_truthy(Bp) andalso (not al_truthy(BailP))) of
                                        true -> al_cons(al_cons(Target, Next), Fall);
                                        false -> Fall
                                    end
                                end,
                                Seen1,
                                RetTy,
                                Bail,
                                Amask,
                                MemP
                            )
                        end
                    end
                end
            end
    end.

%% Copy the swept (reachable) instructions with private index labels; far branch forms become near (the clone is
%% capped at 2048 instructions), a branch to the bailout label keeps it.
xa_be_a64_leaf_u_emit(Code, I, Labels, Seen, Pfx, Bail, Acc) ->
    case (I >= al_len(Code)) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_at(Code, I),
            Op = al_car(Ins),
            Pos = xa_be_a64_leaf_branch_pos(Op),
            Raw = case al_truthy(Pos) of
                true -> al_nth(Pos, Ins);
                false -> nil
            end,
            L = case (Pos =:= nil orelse Pos =:= []) of
                true -> nil;
                false -> case (Raw =:= Bail) of
                    true -> Bail;
                    false -> xa_be_a64_leaf_label(Pfx, maps:get(Raw, Labels, nil))
                end
            end,
            A = case (not maps:is_key(I, Seen)) of
                true -> Acc;
                false -> case (Op =:= lbl) of
                    true -> al_cons([lbl, xa_be_a64_leaf_label(Pfx, I)], Acc);
                    false -> case (Op =:= b) of
                        true -> al_cons([b, L], Acc);
                        false -> case al_truthy(xa_be_a64_in_list_p(Op, [bcond, 'bcond-far', cbz, cbnz, 'cbz-far', 'cbnz-far'])) of
                            true -> al_cons([
    case Op of
        'bcond-far' -> bcond;
        'cbz-far' -> cbz;
        'cbnz-far' -> cbnz;
        _ -> Op
    end,
    al_nth(1, Ins),
    L
], Acc);
                            false -> case (not (Pos =:= nil orelse Pos =:= [])) of
                                true -> al_cons([
    case al_truthy(xa_be_a64_in_list_p(Op, [tbz, 'tbz-far'])) of
        true -> tbz;
        false -> tbnz
    end,
    al_nth(1, Ins),
    al_nth(2, Ins),
    L
], Acc);
                                false -> al_cons(Ins, Acc)
                            end
                        end
                    end
                end
            end,
            xa_be_a64_leaf_u_emit(Code, al_wrap((I + 1)), Labels, Seen, Pfx, Bail, A)
    end.

%% GPRs instruction ins writes (position 1 for every GPR-writing catalogue form, positions 1 and 2 for ldp-off).
xa_be_a64_leaf_gw(Ins) ->
    Op = al_car(Ins),
    case (Op =:= 'ldp-off') of
        true -> [al_nth(1, Ins), al_nth(2, Ins)];
        false -> case al_truthy(xa_be_x64_leaf_in_p(
            Op,
            [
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
            true -> [al_nth(1, Ins)];
            false -> nil
        end
    end.

%% Union mask of the GPRs written by xs.
xa_be_a64_leaf_gw_mask(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_be_a64_leaf_gw_mask(al_cdr(Xs), xa_be_a64_leaf_or_regs(xa_be_a64_leaf_gw(al_car(Xs)), Acc))
    end.

xa_be_a64_leaf_or_regs(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false ->
            xa_be_a64_leaf_or_regs(
                al_cdr(Rs),
                case is_number(al_car(Rs)) of
                    true -> (Acc bor al_wrap((1 bsl (al_car(Rs) band 63))));
                    false -> Acc
                end
            )
    end.

%% AArch64 MIR clone of a unified leaf body: strip the canonical stack guard, the single-value bookkeeping and the
%% entry tag checks of packed registers fixr, check the swept stream (bailout jumps are exits), and take the tier from
%% it. Returns `#(body tier used-cs)` (body starts at `.Lleaf_a64_<c-sym>`) or nil.
xa_be_a64_leaf_clone_u(Ir, Flbl, CSym, Fixr, Ngpr, Nfpr, RetTy, CsP, MemP) ->
    Bail = xa_be_leaf_bail_lbl(CSym),
    Rest = case ((is_list(Ir) andalso Ir =/= []) andalso (al_car(Ir) =:= [lbl, Flbl])) of
        true -> xa_be_a64_leaf_strip_dbg(al_cdr(Ir), nil);
        false -> fail
    end,
    case ((Rest =:= fail) orelse (xa_list_len(Rest) > 2048)) of
        true -> nil;
        false ->
            Body = xa_be_a64_leaf_strip_head(xa_be_a64_leaf_strip_mv(xa_be_a64_leaf_stack_tail(Rest), nil), Fixr, nil),
            Labels = xa_be_a64_leaf_labels(Body, 0, #{}, al_put(al_put(#{}, al_str(Flbl), true), Bail, true)),
            Code = xa_air_list_to_vec(Body),
            Amask = xa_be_a64_leaf_gmask(CsP),
            Init = al_vec([
                al_wrap((al_wrap((1 bsl (Ngpr band 63))) - 1)),
                al_wrap((al_wrap((1 bsl (Nfpr band 63))) - 1)),
                0
            ]),
            Seen = case (Labels =:= fail) of
                true -> fail;
                false -> xa_be_a64_leaf_u_walk(Code, Labels, [al_cons(0, Init)], #{}, RetTy, Bail, Amask, MemP)
            end,
            case (Seen =:= fail) of
                true -> nil;
                false ->
                    Out = xa_be_a64_leaf_u_emit(
                        Code,
                        0,
                        Labels,
                        Seen,
                        (".Llf_a64_" ++ al_str(al_len(CSym)) ++ "_" ++ CSym ++ "_"),
                        Bail,
                        [[lbl, (".Lleaf_a64_" ++ CSym)]]
                    ),
                    al_vec([
                        Out,
                        case (xa_be_a64_leaf_bail_refs(Out, Bail, 0) > 0) of
                            true -> 2;
                            false -> 1
                        end,
                        xa_be_leaf_used_cs([19, 20, 21, 22, 23, 24, 25, 26, 27], xa_be_a64_leaf_gw_mask(Out, 0), nil)
                    ])
            end
    end.

%% Number of branches to the bailout label left in an AArch64 swept stream.
xa_be_a64_leaf_bail_refs(Xs, Bail, N) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> N;
        false -> case (xa_be_leaf_mir_br_lbl(al_car(Xs), "aarch64") =:= Bail) of
            true -> xa_be_a64_leaf_bail_refs(al_cdr(Xs), Bail, al_wrap((N + 1)));
            false -> xa_be_a64_leaf_bail_refs(al_cdr(Xs), Bail, N)
        end
    end.

%% True when AArch64 MIR ins may write GPR r (unknown opcodes write everything).
xa_be_a64_leaf_writes_p(Ins, R) ->
    Op = al_car(Ins),
    case al_truthy(xa_be_x64_leaf_in_p(
        Op,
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
            'fcmp-d',
            'str-x',
            'str-w',
            'str-h',
            'str-b',
            'stur-x',
            'stur-w',
            'stur-h',
            'stur-b',
            'str-d',
            'str-s',
            'stur-d',
            'stur-s',
            'str-rx',
            'str-rw',
            'str-rh',
            'str-rb',
            'str-rd',
            'str-rs',
            'stp-off',
            'fadd-d',
            'fsub-d',
            'fmul-d',
            'fdiv-d',
            'fsqrt-d',
            'fmov-dd',
            'fcvt-ds',
            'fcvt-sd',
            'fmadd-d',
            'fmsub-d',
            'fmov-dx',
            'scvtf-dx',
            'fcsel-d',
            'ldr-d',
            'ldr-s',
            'ldur-d',
            'ldur-s',
            'ldr-rd',
            'ldr-rs'
        ]
    )) of
        true -> nil;
        false -> case al_pairp(xa_be_a64_leaf_gw(Ins)) of
            true -> xa_be_x64_leaf_in_p(R, xa_be_a64_leaf_gw(Ins));
            false -> true
        end
    end.

%% The 64-bit word the materialization chain ending at index p leaves in cur: a `movz` / `movn` followed by `movk`
%% writes evaluated exactly in program order (each `movk` replaces its whole halfword, so `movz x2, #1; movk x2, #0`
%% is 0; Sol R1 B1), or the decoded logical immediate of `orr cur, xzr, #bitmask`. nil when the chain is broken by any
%% other write to cur, a label, or the clone entry.
xa_be_a64_leaf_imm_word(Code, P, Cur, Ks) ->
    case (P < 0) of
        true -> nil;
        false ->
            Ins = al_at(Code, P),
            Op = al_car(Ins),
            case (Op =:= lbl) of
                true -> nil;
                false -> case (not al_truthy(xa_be_a64_leaf_writes_p(Ins, Cur))) of
                    true -> xa_be_a64_leaf_imm_word(Code, al_wrap((P - 1)), Cur, Ks);
                    false -> case ((Op =:= movk) andalso (al_nth(1, Ins) =:= Cur) andalso al_truthy(xa_be_a64_leaf_hw_ok_p(Ins))) of
                        true -> xa_be_a64_leaf_imm_word(Code, al_wrap((P - 1)), Cur, al_cons(Ins, Ks));
                        false -> case (al_truthy(xa_be_x64_leaf_in_p(Op, [movz, movn])) andalso
                            (al_nth(1, Ins) =:= Cur) andalso
                            al_truthy(xa_be_a64_leaf_hw_ok_p(Ins))) of
                            true -> xa_be_a64_leaf_movk_apply(
                                Ks,
                                begin
                                    V = (al_nth(2, Ins) * xa_be_leaf_iv_pow2(al_wrap((16 * al_nth(3, Ins))))),
                                    case (Op =:= movz) of
                                        true -> V;
                                        false -> (xa_be_leaf_iv_umax() - V)
                                    end
                                end
                            );
                            false -> case ((Ks =:= nil orelse Ks =:= []) andalso
                                al_truthy(xa_be_x64_leaf_in_p(Op, ['orr-bm', 'orr-bm0'])) andalso
                                (al_nth(1, Ins) =:= Cur) andalso
                                (al_nth(2, Ins) =:= 31)) of
                                true -> xa_be_a64_leaf_bm_word(
                                    case (Op =:= 'orr-bm') of
                                        true -> 1;
                                        false -> 0
                                    end,
                                    al_nth(3, Ins),
                                    al_nth(4, Ins)
                                );
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

xa_be_a64_leaf_hw_ok_p(Ins) ->
    ((xa_list_len(Ins) =:= 4) andalso
        is_number(al_nth(2, Ins)) andalso
        (al_nth(2, Ins) >= 0) andalso
        (al_nth(2, Ins) =< 65535) andalso
        is_number(al_nth(3, Ins)) andalso
        (al_nth(3, Ins) >= 0) andalso
        (al_nth(3, Ins) =< 3)).

xa_be_a64_leaf_movk_apply(Ks, V) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> V;
        false ->
            Sc = xa_be_leaf_iv_pow2(al_wrap((16 * al_nth(3, al_car(Ks))))),
            Old = al_mod(xa_be_leaf_iv_fdiv(V, Sc), 65536),
            xa_be_a64_leaf_movk_apply(al_cdr(Ks), ((V - (Old * Sc)) + (al_nth(2, al_car(Ks)) * Sc)))
    end.

%% Decoded 64-bit AArch64 logical immediate (DecodeBitMasks with sf = 1) of fields n, immr, imms, or nil when reserved.
xa_be_a64_leaf_bm_word(N, Immr, Imms) ->
    case (not (is_number(Immr) andalso
        is_number(Imms) andalso
        (Immr >= 0) andalso
        (Immr =< 63) andalso
        (Imms >= 0) andalso
        (Imms =< 63))) of
        true -> nil;
        false ->
            Len = xa_be_a64_leaf_hibit((al_wrap((N bsl 6)) bor (Imms bxor 63)), 6),
            case (Len < 1) of
                true -> nil;
                false ->
                    Es = al_wrap((1 bsl (Len band 63))),
                    Lv = al_wrap((Es - 1)),
                    Sv = (Imms band Lv),
                    R = (Immr band Lv),
                    case (Sv =:= Lv) of
                        true -> nil;
                        false ->
                            W = (xa_be_leaf_iv_pow2(al_wrap((Sv + 1))) - 1),
                            M = (xa_be_leaf_iv_pow2(Es) - 1),
                            E = al_mod((xa_be_leaf_iv_fdiv(W, xa_be_leaf_iv_pow2(R)) + (W * xa_be_leaf_iv_pow2(al_wrap((Es - R))))), (M + 1)),
                            xa_be_a64_leaf_bm_rep(E, Es, 0, 0)
                    end
            end
    end.

xa_be_a64_leaf_hibit(V, K) ->
    case (K < 0) of
        true -> -1;
        false -> case (not ((V band al_wrap((1 bsl (K band 63)))) =:= 0)) of
            true -> K;
            false -> xa_be_a64_leaf_hibit(V, al_wrap((K - 1)))
        end
    end.

xa_be_a64_leaf_bm_rep(E, Es, Sh, Acc) ->
    case (Sh >= 64) of
        true -> Acc;
        false -> xa_be_a64_leaf_bm_rep(E, Es, al_wrap((Sh + Es)), (Acc + (E * xa_be_leaf_iv_pow2(Sh))))
    end.

%% True when x names an ordinary AArch64 GPR x0..x30 (register 31 is SP or XZR by encoding: never a chain link).
xa_be_a64_leaf_gpr_p(X) ->
    (is_number(X) andalso (X >= 0) andalso (X =< 30)).

%% W1/W2 backward walk for the divisor of ONE AArch64 MIR division under that division's own witness w (Section 3.4
%% (a)/(d); Sol R2-H1). W1 `('w1 . u)`: every path must reach a materialization whose exact 64-bit word is u (a
%% `movz`/`movn` + `movk` chain or an `orr` bitmask with xzr; copy links only), never a zero test. W2: every path must
%% reach a zero test whose nonzero edge leads to the division (the not-taken edge of `cbz cur` / adjacent
%% `cmp cur, #0; b.eq`, the taken edge of `cbnz cur` / adjacent `cmp cur, #0; b.ne`), never a constant. Copy links are
%% `mov-rr` and, ONLY under `('w2 . t)`, at most one `asr #3` = `sbfm cur, s, 3, 63` whose input s carries a MIR
%% low3-zero proof on every path (`xa-be-a64-leaf-zwalk` from the tagged entry registers zin): `cbz x1, bail;
%% asr x2, x1, #3; udiv x0, x0, x2` silently divides by zero for an unconstrained x1 = 1..7.
xa_be_a64_leaf_wwalk(Code, Preds, P, Cur, SarP, W, Zin, Seen, Fuel) ->
    case ((P < 0) orelse (Fuel =< 0)) of
        true -> nil;
        false -> Ins = al_at(Code, P),
        Op = al_car(Ins),
        case (Op =:= lbl) of
            true -> L = al_nth(1, Ins),
            case (maps:is_key(L, Seen) orelse
                (P =:= 0) orelse
                ((not maps:is_key(L, Preds)) andalso (xa_be_leaf_mir_fall_pred(Code, P, "aarch64") < 0))) of
                true -> nil;
                false ->
                    xa_be_a64_leaf_wpreds(
                        Code,
                        Preds,
                        case maps:is_key(L, Preds) of
                            true -> maps:get(L, Preds, nil);
                            false -> nil
                        end,
                        xa_be_leaf_mir_fall_pred(Code, P, "aarch64"),
                        Cur,
                        SarP,
                        W,
                        Zin,
                        al_put(Seen, L, true),
                        al_wrap((Fuel - 1))
                    )
            end;
            false -> case (al_truthy(xa_be_leaf_w2_p(W)) andalso (Op =:= cbz) andalso (al_nth(1, Ins) =:= Cur)) of
                true -> true;
                false -> case (al_truthy(xa_be_leaf_w2_p(W)) andalso
                    (Op =:= bcond) andalso
                    (al_nth(1, Ins) =:= "eq") andalso
                    (P > 0) andalso
                    (al_at(Code, al_wrap((P - 1))) =:= ['cmp-i', Cur, 0])) of
                    true -> true;
                    false -> case ((Op =:= cbnz) andalso (al_nth(1, Ins) =:= Cur)) of
                        true -> nil;
                        false -> case (not al_truthy(xa_be_a64_leaf_writes_p(Ins, Cur))) of
                            true -> xa_be_a64_leaf_wwalk(Code, Preds, al_wrap((P - 1)), Cur, SarP, W, Zin, Seen, al_wrap((Fuel - 1)));
                            false -> case ((Op =:= 'mov-rr') andalso al_truthy(xa_be_a64_leaf_gpr_p(al_nth(2, Ins)))) of
                                true -> xa_be_a64_leaf_wwalk(
                                    Code,
                                    Preds,
                                    al_wrap((P - 1)),
                                    al_nth(2, Ins),
                                    SarP,
                                    W,
                                    Zin,
                                    Seen,
                                    al_wrap((Fuel - 1))
                                );
                                false -> case ((Op =:= sbfm) andalso
                                    (al_nth(3, Ins) =:= 3) andalso
                                    (al_nth(4, Ins) =:= 63) andalso
                                    (not al_truthy(SarP)) andalso
                                    al_truthy(xa_be_leaf_sar_ok_p(W)) andalso
                                    al_truthy(xa_be_a64_leaf_gpr_p(al_nth(2, Ins))) andalso
                                    al_truthy(xa_be_a64_leaf_zwalk(Code, Preds, al_wrap((P - 1)), al_nth(2, Ins), Zin, #{}, 256))) of
                                    true -> xa_be_a64_leaf_wwalk(
                                        Code,
                                        Preds,
                                        al_wrap((P - 1)),
                                        al_nth(2, Ins),
                                        true,
                                        W,
                                        Zin,
                                        Seen,
                                        al_wrap((Fuel - 1))
                                    );
                                    false -> case al_truthy(SarP) of
                                        true -> nil;
                                        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [movz, movn, movk, 'orr-bm', 'orr-bm0'])) of
                                            true -> xa_be_leaf_w1_word_ok_p(xa_be_a64_leaf_imm_word(Code, P, Cur, nil), W);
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

%% Every predecessor of a label must reach a witness: under W2 a `cbnz cur` or adjacent `cmp cur, #0; b.ne` edge is one;
%% a `cbz cur` or `b.eq` edge into the label is rejected; other branches (and, under W1, every zero-test edge) and the
%% fallthrough continue the walk.
xa_be_a64_leaf_wpreds(Code, Preds, Js, Fp, Cur, SarP, W, Zin, Seen, Fuel) ->
    case (Js =:= nil orelse Js =:= []) of
        true -> case (Fp >= 0) of
            true -> xa_be_a64_leaf_wwalk(Code, Preds, Fp, Cur, SarP, W, Zin, Seen, Fuel);
            false -> true
        end;
        false -> J = al_car(Js),
        B = al_at(Code, J),
        case al_truthy(case (al_truthy(xa_be_leaf_w2_p(W)) andalso (al_car(B) =:= cbnz) andalso (al_nth(1, B) =:= Cur)) of
            true -> true;
            false -> case (al_truthy(xa_be_leaf_w2_p(W)) andalso
                (al_car(B) =:= bcond) andalso
                (al_nth(1, B) =:= "ne") andalso
                (J > 0) andalso
                (al_at(Code, al_wrap((J - 1))) =:= ['cmp-i', Cur, 0])) of
                true -> true;
                false -> case ((al_car(B) =:= cbz) andalso (al_nth(1, B) =:= Cur)) of
                    true -> nil;
                    false -> case ((al_car(B) =:= bcond) andalso (al_nth(1, B) =:= "eq")) of
                        true -> nil;
                        false -> xa_be_a64_leaf_wwalk(Code, Preds, al_wrap((J - 1)), Cur, SarP, W, Zin, Seen, Fuel)
                    end
                end
            end
        end) of
            true ->
                xa_be_a64_leaf_wpreds(Code, Preds, al_cdr(Js), Fp, Cur, SarP, W, Zin, Seen, Fuel);
            false -> nil
        end
    end.

%% MIR low3-zero proof for the AArch64 `asr #3` link (Sol R2-H1): true when GPR r holds a word whose low 3 bits are zero
%% just after index p on EVERY path. Seeds: the clone entry (index 0, never a branch target) holds a tagged word in exactly
%% the entry registers zin (packed by `lsl #3`), `lsl #sh` (`ubfm d, s, (imms + 1) mod 64, imms`) with sh = 63 - imms >= 3,
%% and a materialized word divisible by 8. Transfers: `mov-rr`, `lsl` by a smaller count, `neg`, `and` with a Z operand or a
%% bitmask divisible by 8, `add`/`sub` of an immediate divisible by 8 (any `add-i12`/`sub-i12`), `add`/`sub`/`orr`/`eor` of Z
%% operands (a shifted second operand counts as Z for a shift >= 3), `mul` with a Z factor. Anything else fails closed.
xa_be_a64_leaf_zwalk(Code, Preds, P, R, Zin, Seen, Fuel) ->
    case ((P < 0) orelse (Fuel =< 0) orelse (not al_truthy(xa_be_a64_leaf_gpr_p(R)))) of
        true -> nil;
        false -> Ins = al_at(Code, P),
        Op = al_car(Ins),
        case (Op =:= lbl) of
            true -> L = al_nth(1, Ins),
            Fp = xa_be_leaf_mir_fall_pred(Code, P, "aarch64"),
            case maps:is_key(L, Seen) of
                true -> nil;
                false -> case (P =:= 0) of
                    true -> case (not maps:is_key(L, Preds)) of true -> xa_be_x64_leaf_in_p(R, Zin); false -> nil end;
                    false -> case ((not maps:is_key(L, Preds)) andalso (Fp < 0)) of
                        true -> nil;
                        false -> xa_be_a64_leaf_zpreds(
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
            false -> case (not al_truthy(xa_be_a64_leaf_writes_p(Ins, R))) of
                true -> xa_be_a64_leaf_zwalk(Code, Preds, al_wrap((P - 1)), R, Zin, Seen, al_wrap((Fuel - 1)));
                false -> case (not (al_nth(1, Ins) =:= R)) of
                    true -> nil;
                    false -> xa_be_a64_leaf_zdef(Code, Preds, P, Ins, Op, R, Zin, Seen, al_wrap((Fuel - 1)), (Fuel bsr 1))
                end
            end
        end
    end.

xa_be_a64_leaf_zpreds(Code, Preds, Js, Fp, R, Zin, Seen, Fuel) ->
    case (Js =:= nil orelse Js =:= []) of
        true -> case (Fp < 0) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xa_be_a64_leaf_zwalk(Code, Preds, Fp, R, Zin, Seen, Fuel)
        end;
        false -> case al_truthy(xa_be_a64_leaf_zwalk(Code, Preds, al_car(Js), R, Zin, Seen, Fuel)) of
            true ->
                xa_be_a64_leaf_zpreds(Code, Preds, al_cdr(Js), Fp, R, Zin, Seen, Fuel);
            false -> nil
        end
    end.

%% Low3-zero transfer of the AArch64 instruction ins at index p writing r (its destination); a binary operation splits
%% the fuel h between its two operand walks.
xa_be_a64_leaf_zdef(Code, Preds, P, Ins, Op, R, Zin, Seen, F1, H) ->
    A = al_nth(2, Ins),
    B = al_nth(3, Ins),
    Q = al_wrap((P - 1)),
    case (Op =:= 'mov-rr') of
        true -> xa_be_a64_leaf_zwalk(Code, Preds, Q, A, Zin, Seen, F1);
        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [movz, movn, movk, 'orr-bm', 'orr-bm0'])) of
            true -> V = xa_be_a64_leaf_imm_word(Code, P, R, nil),
            (is_number(V) andalso (al_mod(V, 8) == 0));
            false -> case (Op =:= ubfm) of
                true -> case is_number(B) of
                    true ->
                        case is_number(al_nth(4, Ins)) of
                            true ->
                                case (B =:= (al_wrap((al_nth(4, Ins) + 1)) band 63)) of
                                    true ->
                                        case (al_wrap((63 - al_nth(4, Ins))) >= 3) of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                xa_be_a64_leaf_zwalk(Code, Preds, Q, A, Zin, Seen, F1)
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case (Op =:= 'neg-r') of
                    true -> xa_be_a64_leaf_zwalk(Code, Preds, Q, A, Zin, Seen, F1);
                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['and-bm', 'and-bm0'])) of
                        true -> V_1 = xa_be_a64_leaf_bm_word(
                            case (Op =:= 'and-bm') of
                                true -> 1;
                                false -> 0
                            end,
                            B,
                            al_nth(4, Ins)
                        ),
                        case (is_number(V_1) andalso (al_mod(V_1, 8) == 0)) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                xa_be_a64_leaf_zwalk(Code, Preds, Q, A, Zin, Seen, F1)
                        end;
                        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['add-i', 'sub-i'])) of
                            true -> case is_number(B) of
                                true ->
                                    case (al_mod(B, 8) == 0) of
                                        true ->
                                            xa_be_a64_leaf_zwalk(Code, Preds, Q, A, Zin, Seen, F1);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['add-i12', 'sub-i12'])) of
                                true -> xa_be_a64_leaf_zwalk(Code, Preds, Q, A, Zin, Seen, F1);
                                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['and-r', mul])) of
                                    true -> case xa_be_a64_leaf_zwalk(Code, Preds, Q, A, Zin, Seen, H) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            xa_be_a64_leaf_zwalk(Code, Preds, Q, B, Zin, Seen, H)
                                    end;
                                    false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['add-r', 'sub-r', 'orr-r', 'eor-r'])) of
                                        true -> case al_truthy(xa_be_a64_leaf_zwalk(Code, Preds, Q, A, Zin, Seen, H)) of
                                            true ->
                                                xa_be_a64_leaf_zwalk(Code, Preds, Q, B, Zin, Seen, H);
                                            false -> nil
                                        end;
                                        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['add-r-lsl', 'sub-r-lsl', 'orr-r-lsl', 'eor-r-lsl'])) of
                                            true -> case is_number(al_nth(4, Ins)) of
                                                true ->
                                                    case al_truthy(xa_be_a64_leaf_zwalk(Code, Preds, Q, A, Zin, Seen, H)) of
                                                        true ->
                                                            case (al_nth(4, Ins) >= 3) of
                                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                                _ ->
                                                                    xa_be_a64_leaf_zwalk(Code, Preds, Q, B, Zin, Seen, H)
                                                            end;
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

%% Operand binding (Section 3.4 (a); Sol R2-H1): true when register r holds, just after index p on EVERY path, the value
%% of the AIR operand location loc recorded in the division's identity tag: `(imm . u)` a materialization of the exact
%% word u reached through `mov-rr` copies; `(gpr . g)` a `mov-rr` copy chain that reads g, or copies its value into g, at a
%% point after which g is never rewritten on the way to the division. Any other write of the chain, a revisited label, or
%% the entry fails.
xa_be_a64_leaf_bind_p(Code, Preds, P, R, Loc) ->
    case (is_list(Loc) andalso Loc =/= []) of
        true ->
            case al_truthy(xa_be_x64_leaf_in_p(al_car(Loc), [imm, gpr])) of
                true ->
                    case is_number(al_cdr(Loc)) of
                        true ->
                            case al_truthy(xa_be_a64_leaf_gpr_p(R)) of
                                true ->
                                    xa_be_a64_leaf_bwalk(Code, Preds, P, R, Loc, nil, #{}, 512);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

xa_be_a64_leaf_bwalk(Code, Preds, P, Cur, Loc, Dirty, Seen, Fuel) ->
    case ((al_car(Loc) =:= gpr) andalso (Cur =:= al_cdr(Loc)) andalso (not al_truthy(Dirty))) of
        true -> true;
        false -> case ((P < 0) orelse (Fuel =< 0)) of
            true -> nil;
            false -> Ins = al_at(Code, P),
            Op = al_car(Ins),
            case (Op =:= lbl) of
                true -> L = al_nth(1, Ins),
                Fp = xa_be_leaf_mir_fall_pred(Code, P, "aarch64"),
                case (maps:is_key(L, Seen) orelse (P =:= 0) orelse ((not maps:is_key(L, Preds)) andalso (Fp < 0))) of
                    true -> nil;
                    false ->
                        xa_be_a64_leaf_bpreds(
                            Code,
                            Preds,
                            case maps:is_key(L, Preds) of
                                true -> maps:get(L, Preds, nil);
                                false -> nil
                            end,
                            Fp,
                            Cur,
                            Loc,
                            Dirty,
                            al_put(Seen, L, true),
                            al_wrap((Fuel - 1))
                        )
                end;
                false -> case ((not al_truthy(Dirty)) andalso
                    (al_car(Loc) =:= gpr) andalso
                    (Ins =:= ['mov-rr', al_cdr(Loc), Cur])) of
                    true -> true;
                    false -> case (not al_truthy(xa_be_a64_leaf_writes_p(Ins, Cur))) of
                        true -> xa_be_a64_leaf_bwalk(
                            Code,
                            Preds,
                            al_wrap((P - 1)),
                            Cur,
                            Loc,
                            case Dirty of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (al_car(Loc) =:= gpr) of
                                        true ->
                                            xa_be_a64_leaf_writes_p(Ins, al_cdr(Loc));
                                        false -> nil
                                    end
                            end,
                            Seen,
                            al_wrap((Fuel - 1))
                        );
                        false -> case ((Op =:= 'mov-rr') andalso al_truthy(xa_be_a64_leaf_gpr_p(al_nth(2, Ins)))) of
                            true -> xa_be_a64_leaf_bwalk(
                                Code,
                                Preds,
                                al_wrap((P - 1)),
                                al_nth(2, Ins),
                                Loc,
                                Dirty,
                                Seen,
                                al_wrap((Fuel - 1))
                            );
                            false -> case ((al_car(Loc) =:= imm) andalso
                                al_truthy(xa_be_x64_leaf_in_p(Op, [movz, movn, movk, 'orr-bm', 'orr-bm0']))) of
                                true -> V = xa_be_a64_leaf_imm_word(Code, P, Cur, nil),
                                (is_number(V) andalso (V == al_cdr(Loc)));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

xa_be_a64_leaf_bpreds(Code, Preds, Js, Fp, Cur, Loc, Dirty, Seen, Fuel) ->
    case (Js =:= nil orelse Js =:= []) of
        true -> case (Fp < 0) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xa_be_a64_leaf_bwalk(Code, Preds, Fp, Cur, Loc, Dirty, Seen, Fuel)
        end;
        false -> case al_truthy(xa_be_a64_leaf_bwalk(Code, Preds, al_car(Js), Cur, Loc, Dirty, Seen, Fuel)) of
            true ->
                xa_be_a64_leaf_bpreds(Code, Preds, al_cdr(Js), Fp, Cur, Loc, Dirty, Seen, Fuel);
            false -> nil
        end
    end.

%% Check every sdiv/udiv of the swept AArch64 clone (Sol R2-H1) against the validator's per-division witness table wits
%% (`(name kind . val)` records), with zin the tagged entry registers: every division must carry the identity tag
%% `(xa-div name aloc bloc)` and name a distinct AIR division whose own record is W1 or W2 (never `'none`); its dividend
%% and divisor registers must be bound to that division's AIR operand locations; and the divisor must satisfy exactly
%% that witness. `udiv32` and `bl rt_div_zero` never pass the allowlist.
xa_be_a64_leaf_div_ok_p(Body, Wits, Zin) ->
    Code = xa_air_list_to_vec(Body),
    xa_be_a64_leaf_div_scan(Code, xa_be_leaf_mir_preds(Code, 0, "aarch64", #{}), 0, Wits, Zin, #{}).

xa_be_a64_leaf_div_scan(Code, Preds, I, Wits, Zin, Done) ->
    case (I >= al_len(Code)) of
        true -> true;
        false ->
            Ins = al_at(Code, I),
            case (al_car(Ins) =:= udiv32) of
                true -> nil;
                false -> case al_truthy(xa_be_x64_leaf_in_p(al_car(Ins), [sdiv, udiv])) of
                    true -> Tag = case (xa_list_len(Ins) =:= 5) of
                        true -> al_nth(4, Ins);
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
                    case al_truthy(W) of
                        true ->
                            case al_truthy(xa_be_a64_leaf_gpr_p(al_nth(2, Ins))) of
                                true ->
                                    case al_truthy(xa_be_a64_leaf_gpr_p(al_nth(3, Ins))) of
                                        true ->
                                            case al_truthy(xa_be_a64_leaf_bind_p(Code, Preds, al_wrap((I - 1)), al_nth(2, Ins), al_nth(2, Tag))) of
                                                true ->
                                                    case al_truthy(xa_be_a64_leaf_bind_p(Code, Preds, al_wrap((I - 1)), al_nth(3, Ins), al_nth(3, Tag))) of
                                                        true ->
                                                            case al_truthy(xa_be_a64_leaf_wwalk(Code, Preds, al_wrap((I - 1)), al_nth(3, Ins), nil, W, Zin, #{}, 512)) of
                                                                true ->
                                                                    xa_be_a64_leaf_div_scan(Code, Preds, al_wrap((I + 1)), Wits, Zin, al_put(Done, Nm, true));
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
                    false -> xa_be_a64_leaf_div_scan(Code, Preds, al_wrap((I + 1)), Wits, Zin, Done)
                end
            end
    end.

%% Raw-argument registers `(kind . reg)` of params on AArch64: x0..x7 and d0..d7 in classification order.
xa_be_a64_leaf_arg_regs(Params, Gi, Fi, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false -> case (xa_be_x64_param_fty(al_car(Params)) =:= "f64") of
            true -> xa_be_a64_leaf_arg_regs(al_cdr(Params), Gi, al_wrap((Fi + 1)), al_cons(al_cons(f, Fi), Acc));
            false -> xa_be_a64_leaf_arg_regs(al_cdr(Params), al_wrap((Gi + 1)), Fi, al_cons(al_cons(g, Gi), Acc))
        end
    end.

%% Callee-saved pair stores (store-p) or loads via [x29, #-16*(i+1)]: `stp/ldp <cs_2i>, <cs_2i+1>`, the trailing odd
%% register paired with xzr (MIR register 31).
xa_be_a64_leaf_cs_pairs(Cs, StoreP, Off, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R2 = case al_pairp(al_cdr(Cs)) of
                true -> al_car(al_cdr(Cs));
                false -> 31
            end,
            xa_be_a64_leaf_cs_pairs(
                case al_pairp(al_cdr(Cs)) of
                    true -> al_cdr(al_cdr(Cs));
                    false -> nil
                end,
                StoreP,
                al_wrap((Off - 16)),
                al_cons([
                    case al_truthy(StoreP) of
                        true -> 'stp-off';
                        false -> 'ldp-off'
                    end,
                    al_car(Cs),
                    R2,
                    29,
                    al_div(al_wrap((Off - 16)), 8)
                ], Acc)
            )
    end.

%% Raw-argument slot stores (`stur-x`/`stur-d`) or reloads (`ldur-x`/`ldur-d`) via [x29, #off].
xa_be_a64_leaf_slot_moves(Saves, StoreP, Acc) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Saves),
            GP = (al_nth(0, S) =:= g),
            xa_be_a64_leaf_slot_moves(
                al_cdr(Saves),
                StoreP,
                al_cons([
                    case (al_truthy(StoreP) andalso al_truthy(GP)) of
                        true -> 'stur-x';
                        false -> case al_truthy(StoreP) of
                            true -> 'stur-d';
                            false -> case al_truthy(GP) of
                                true -> 'ldur-x';
                                false -> 'ldur-d'
                            end
                        end
                    end,
                    al_nth(1, S),
                    29,
                    al_nth(2, S)
                ], Acc)
            )
    end.

%% Framed prologue: allocate first, then save every callee-saved pair and the Tier-2 raw arguments above the new sp.
xa_be_a64_leaf_prologue(D) ->
    xa_append_fast(
        [['stp-pre', 29, 30, 31, -2], ['mov-rr', 29, 31], ['sub-i', 31, 31, xa_be_leaf_desc_n(D)]],
        xa_append_fast(
            xa_be_a64_leaf_cs_pairs(xa_be_leaf_desc_cs(D), true, 0, nil),
            case al_truthy(xa_be_leaf_desc_raw_p(D)) of
                true -> xa_be_a64_leaf_slot_moves(xa_be_leaf_desc_saves(D), true, nil);
                false -> nil
            end
        )
    ).

%% Framed epilogue ending in tail: `ldp <cs>` pairs, `mov sp, x29; ldp x29, x30, [sp], #16; tail`.
xa_be_a64_leaf_epilogue(D, Tail) ->
    xa_append_fast(
        xa_be_a64_leaf_cs_pairs(xa_be_leaf_desc_cs(D), nil, 0, nil),
        [['mov-rr', 31, 29], ['ldp-post', 29, 30, 31, 2], Tail]
    ).

%% Tier-2 bailout stub: restore the raw arguments (all above sp), the epilogue, `b xa_lf_slow_<c-sym>`.
xa_be_a64_leaf_bail_stub(D, CSym) ->
    al_cons([lbl, xa_be_leaf_bail_lbl(CSym)], xa_append_fast(
    xa_be_a64_leaf_slot_moves(xa_be_leaf_desc_saves(D), nil, nil),
    xa_be_a64_leaf_epilogue(D, [b, xa_be_leaf_slow_lbl(CSym)])
)).

%% Replace every `ret` of a framed clone body with the epilogue.
xa_be_a64_leaf_frame_rets(Body, D, Acc) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_truthy(xa_be_leaf_desc_framed_p(D)) andalso (al_car(Body) =:= [ret])) of
            true -> xa_be_a64_leaf_frame_rets(al_cdr(Body), D, xa_rev_prepend(xa_be_a64_leaf_epilogue(D, [ret]), Acc));
            false -> xa_be_a64_leaf_frame_rets(al_cdr(Body), D, al_cons(al_car(Body), Acc))
        end
    end.

%% The complete `xa_lf_fast_<c-sym>` body (label, prologue, raw-entry packing, clone, Tier-2 stub).
xa_be_a64_leaf_fast_body(CSym, Body, D, Tier, Pack) ->
    al_cons([lbl, xa_be_leaf_fast_lbl(CSym)], xa_append_fast(
    case al_truthy(xa_be_leaf_desc_framed_p(D)) of
        true -> xa_be_a64_leaf_prologue(D);
        false -> nil
    end,
    xa_append_fast(
        Pack,
        xa_append_fast(
            xa_be_a64_leaf_frame_rets(Body, D, nil),
            case (Tier =:= 2) of
                true -> xa_be_a64_leaf_bail_stub(D, CSym);
                false -> nil
            end
        )
    )
)).

%% Final-stream structural check: exact prologue; every `ret` / `b xa_lf_slow_<c-sym>` right after the exact
%% epilogue; bailout label defined iff Tier 2; branches resolve; every restore reads above sp (all [x29, #-off]).
xa_be_a64_leaf_final_ok_p(Fast, D, Tier, CSym) ->
    Code = xa_air_list_to_vec(Fast),
    Lbls = xa_be_leaf_mir_labels(Code, 0, lbl, #{}),
    Slow = xa_be_leaf_slow_lbl(CSym),
    EpiN = al_wrap(((al_wrap((xa_list_len(xa_be_leaf_desc_cs(D)) + 1)) bsr 1) + 2)),
    case (al_at(Code, 0) =:= [lbl, xa_be_leaf_fast_lbl(CSym)]) of
        true ->
            case al_truthy(xa_be_leaf_mir_cap_ok_p(Fast, 0)) of
                true ->
                    case al_truthy(xa_be_leaf_prefix_eq_p(
                        Code,
                        1,
                        case al_truthy(xa_be_leaf_desc_framed_p(D)) of
                            true -> xa_be_a64_leaf_prologue(D);
                            false -> nil
                        end
                    )) of
                        true ->
                            case al_truthy(case (Tier =:= 2) of
                                true -> maps:is_key(xa_be_leaf_bail_lbl(CSym), Lbls);
                                false -> (not maps:is_key(xa_be_leaf_bail_lbl(CSym), Lbls))
                            end) of
                                true ->
                                    xa_be_a64_leaf_final_scan(Code, 0, Lbls, D, EpiN, Slow);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

xa_be_a64_leaf_final_scan(Code, I, Lbls, D, EpiN, Slow) ->
    case (I >= al_len(Code)) of
        true -> true;
        false ->
            Ins = al_at(Code, I),
            L = xa_be_leaf_mir_br_lbl(Ins, "aarch64"),
            TailP = ((al_car(Ins) =:= ret) orelse ((al_car(Ins) =:= b) andalso (L =:= Slow))),
            case ((L =:= nil orelse L =:= []) orelse
                maps:is_key(L, Lbls) orelse
                ((L =:= Slow) andalso (al_car(Ins) =:= b))) of
                true ->
                    case al_truthy(case (al_truthy(xa_be_leaf_desc_framed_p(D)) andalso al_truthy(TailP)) of
                        true ->
                            case (I >= EpiN) of
                                true ->
                                    xa_be_leaf_prefix_eq_p(Code, al_wrap((I - EpiN)), xa_be_a64_leaf_epilogue(D, Ins));
                                false -> nil
                            end;
                        false -> (not ((al_car(Ins) =:= b) andalso (L =:= Slow)))
                    end) of
                        true ->
                            xa_be_a64_leaf_final_scan(Code, al_wrap((I + 1)), Lbls, D, EpiN, Slow);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Framed AArch64 RA target: x0..x15 first, then x19..x27 as allocatable scratch (the template saves the ones used).
xa_be_a64_leaf_ra_tgt_cs() ->
    xa_air_ra_mk_target(
        "aarch64",
        nil,
        nil,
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
            "x19",
            "x20",
            "x21",
            "x22",
            "x23",
            "x24",
            "x25",
            "x26",
            "x27"
        ],
        [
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
        ],
        nil,
        ["x18", "x28", "x29", "x30", "sp", "d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15"],
        ["x16", "x17"],
        16,
        ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"],
        ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"]
    ).

%% Compile lfn for AArch64 under the explicit clone context of c-sym; the MIR list or nil.
xa_be_a64_leaf_u_compile(Lfn, Flbl, CSym, RaTgt) ->
    Fm = al_put(#{}, xa_air_fn_name(Lfn), [Flbl, ""]),
    Cr = xa_be_a64_compile_fn_with_tgt_sv_nhr(
        Lfn,
        Fm,
        xa_be_leaf_ctx_data_map(CSym, nil),
        xa_cmod_new(),
        nil,
        true,
        RaTgt,
        #{},
        nil
    ),
    case (al_truthy(xa_air_err_p(Cr)) orelse (not al_null(xa_cmod_xcmdata(al_nth(1, al_cdr(Cr)))))) of
        true -> nil;
        false -> al_nth(0, al_cdr(Cr))
    end.

%% Clone + independent MIR checks (prefix classification for Tier 2, each division matched by its identity tag to the
%% validator's per-division witness record in wits, with the tagged entry registers fixr seeding the low3-zero proof):
%% `#(body tier used-cs)` with every division identity tag stripped for encoding.
xa_be_a64_leaf_u_clone_checked(Ir, Flbl, CSym, Fixr, Ngpr, Nfpr, RetTy, CsP, MemP, Wits) ->
    R = case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> xa_be_a64_leaf_clone_u(Ir, Flbl, CSym, Fixr, Ngpr, Nfpr, RetTy, CsP, MemP)
    end,
    case ((not (R =:= nil orelse R =:= [])) andalso
        ((al_at(R, 1) =:= 1) orelse
            al_truthy(xa_be_leaf_prefix_ok_p(xa_air_list_to_vec(al_at(R, 0)), "aarch64", xa_be_leaf_bail_lbl(CSym)))) andalso
        al_truthy(xa_be_a64_leaf_div_ok_p(al_at(R, 0), Wits, Fixr))) of
        true -> al_vec([xa_be_leaf_strip_div_tags(al_at(R, 0), nil), al_at(R, 1), al_at(R, 2)]);
        false -> nil
    end.

%% Unified AArch64 leaf of export d: `#(leaf-clone fast desc tier tags)` or nil.
xa_be_a64_leaf_u_try(D, Flbl, Idx) ->
    Hit = case (Idx =:= nil orelse Idx =:= []) of
        true -> nil;
        false -> maps:get(Flbl, Idx, nil)
    end,
    CSym = xa_ffi_exp_c_sym(D),
    Ps = xa_ffi_exp_params(D),
    Rt = al_str(xa_ffi_exp_ret(D)),
    Ok = case (is_list(Hit) andalso Hit =/= []) of
        true ->
            case al_truthy(xa_be_x64_leaf_in_p(Rt, ["i64", "int", "u64", "i32", "u32", "bool", "void", "f64"])) of
                true ->
                    case al_truthy(xa_be_a64_leaf_sig_ok_2(Ps, "i64", 0, 0)) of
                        true ->
                            (string:lowercase(al_str(xa_air_fn_name(al_car(Hit)))) =:= string:lowercase(al_str(xa_ffi_exp_alien_fn(D))));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    U = case al_truthy(Ok) of
        true ->
            xa_be_leaf_unbox_air_wits_mod(
                al_car(Hit),
                case al_truthy(xa_be_leaf_fn_has_calls_p(al_car(Hit))) of
                    true -> xa_be_leaf_idx_fn_map(Idx);
                    false -> nil
                end,
                Ps,
                Rt
            );
        false -> nil
    end,
    case (U =:= nil orelse U =:= []) of
        true -> nil;
        false ->
            Lfn = al_nth(0, U),
            Tags = al_nth(1, U),
            Wits = al_nth(2, U),
            Eps = xa_be_leaf_entry_params(Ps, Tags),
            Fixr = xa_be_a64_leaf_fix_regs(Eps, 0, nil),
            Rc = xa_be_leaf_count_regs(Ps, 0, 0),
            Rty = xa_be_leaf_clone_ret_ty(Lfn),
            MemP = xa_be_leaf_mem_ok_p(Lfn, Tags),
            R0 = xa_be_a64_leaf_u_clone_checked(
                xa_be_a64_leaf_u_compile(Lfn, Flbl, CSym, xa_be_a64_leaf_ra_tgt()),
                Flbl,
                CSym,
                Fixr,
                al_car(Rc),
                al_cdr(Rc),
                Rty,
                nil,
                MemP,
                Wits
            ),
            R = case (R0 =:= nil orelse R0 =:= []) of
                true ->
                    xa_be_a64_leaf_u_clone_checked(
                        xa_be_a64_leaf_u_compile(Lfn, Flbl, CSym, xa_be_a64_leaf_ra_tgt_cs()),
                        Flbl,
                        CSym,
                        Fixr,
                        al_car(Rc),
                        al_cdr(Rc),
                        Rty,
                        true,
                        MemP,
                        Wits
                    );
                false -> R0
            end,
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    Tier = al_at(R, 1),
                    RawP = (Tier =:= 2),
                    Desc = xa_be_a64_leaf_mk_desc(al_at(R, 2), RawP, xa_be_a64_leaf_arg_regs(Ps, 0, 0, nil)),
                    Pack = case al_truthy(RawP) of
                        true -> lists:reverse(xa_be_a64_leaf_tag_args(Eps, 0, nil));
                        false -> nil
                    end,
                    Fast = xa_be_a64_leaf_fast_body(CSym, al_at(R, 0), Desc, Tier, Pack),
                    case (al_truthy(xa_be_leaf_desc_ok_p(Desc, Tier)) andalso
                        al_truthy(xa_be_a64_leaf_final_ok_p(Fast, Desc, Tier, CSym)) andalso
                        (al_wrap((0 - xa_be_leaf_desc_n(Desc))) >= -256)) of
                        true -> al_vec(['leaf-clone', Fast, Desc, Tier, Tags]);
                        false -> nil
                    end
            end
    end.

%% Three-symbol AArch64 leaf (Section 3.6): `c-sym` (acquire loads of the lifecycle globals and the per-tag entry
%% checks branching to `xa_lf_slow_<c-sym>` before touching any argument register; Tier 1 then packs), the fast body,
%% and the general trampoline relabelled `xa_lf_slow_<c-sym>`.
xa_be_a64_leaf_emit_tramp3(CSym, Params0, Cl, General) ->
    Tags = al_at(Cl, 4),
    Params = xa_be_leaf_entry_params(Params0, Tags),
    Slow = xa_be_leaf_slow_lbl(CSym),
    Guards = begin
        _Th1 = [[lbl, CSym]],
        _Th2 = al_cons(['adr-lbl', 9, "rt_lib_init_state"], _Th1),
        _Th3 = al_cons(['ldar-x', 9, 9], _Th2),
        _Th4 = al_cons(['cmp-i', 9, 1], _Th3),
        _Th5 = al_cons([bcond, "ne", Slow], _Th4),
        _Th6 = al_cons(['adr-lbl', 9, "rt_lib_err_active"], _Th5),
        _Th7 = al_cons(['ldar-x', 9, 9], _Th6),
        _Th8 = al_cons([cbnz, 9, Slow], _Th7),
        _Th9 = al_cons(['adr-lbl', 9, "rt_lib_init_errbuf"], _Th8),
        _Th10 = al_cons(['ldar-b', 9, 9], _Th9),
        al_cons([cbnz, 9, Slow], _Th10)
    end,
    Chk = xa_be_a64_leaf_check_args(Params, 0, Slow, Guards),
    Entry = case al_truthy(xa_be_leaf_desc_raw_p(al_at(Cl, 2))) of
        true -> Chk;
        false -> xa_be_a64_leaf_tag_args(Params, 0, Chk)
    end,
    xa_rev_prepend(Entry, xa_append_fast(al_at(Cl, 1), al_cons([lbl, Slow], al_cdr(General)))).

%% AArch64 leaf dispatcher for export d with general trampoline `general` (which must start at `c-sym`): every eligible
%% export goes through the unified pipeline and the three-symbol layout (no separate int-only path); a decline keeps
%% the unchanged general trampoline.
xa_be_a64_leaf_tramp3_try(D, Flbl, Idx, General) ->
    U = case ((is_list(General) andalso General =/= []) andalso
        (al_car(General) =:= [lbl, xa_ffi_exp_c_sym(D)])) of
        true -> xa_be_a64_leaf_u_try(D, Flbl, Idx);
        false -> nil
    end,
    case (U =:= nil orelse U =:= []) of
        true -> General;
        false -> xa_be_a64_leaf_emit_tramp3(xa_ffi_exp_c_sym(D), xa_ffi_exp_params(D), U, General)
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

