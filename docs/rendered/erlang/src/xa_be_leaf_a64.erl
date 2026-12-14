% [Alien pure view (erlang) | 88 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_a64_leaf_gmask/1, xa_be_a64_leaf_fmask/0, xa_be_a64_leaf_cc4/1, xa_be_a64_leaf_gread_p/3, xa_be_a64_leaf_greads_p/4, xa_be_a64_leaf_freads_ok_p/3, xa_be_a64_leaf_xfer/10, xa_be_a64_leaf_gw_ok_p/2, xa_be_a64_leaf_base_ok_p/3, xa_be_a64_leaf_u_mins/4, xa_be_a64_leaf_fp_xfer/4, xa_be_a64_leaf_ldst_size/1, xa_be_a64_leaf_u_mem/3, xa_be_a64_leaf_scaled_ok_p/2, xa_be_a64_leaf_simm9_p/1, xa_be_a64_leaf_imm7_p/1, xa_be_a64_leaf_st_eq_p/2, xa_be_a64_leaf_meet/2, xa_be_a64_leaf_u_walk/8, xa_be_a64_leaf_u_emit/7, xa_be_a64_leaf_gw/1, xa_be_a64_leaf_gw_mask/2, xa_be_a64_leaf_or_regs/2, xa_be_a64_leaf_ra_unframe/1, xa_be_a64_leaf_unframe_exits/2, xa_be_a64_leaf_min_neg_fp/2, xa_be_a64_leaf_remap_spills/3, xa_be_a64_leaf_uses_fp_off_p/2, xa_be_a64_leaf_clone_u_ex/11, xa_be_a64_leaf_bail_refs/3, xa_be_a64_leaf_writes_p/2, xa_be_a64_leaf_imm_word/4, xa_be_a64_leaf_hw_ok_p/1, xa_be_a64_leaf_movk_apply/2, xa_be_a64_leaf_bm_word/3, xa_be_a64_leaf_hibit/2, xa_be_a64_leaf_bm_rep/4, xa_be_a64_leaf_gpr_p/1, xa_be_a64_leaf_inv_cc/1, xa_be_a64_leaf_same_val_p/4, xa_be_a64_leaf_no_write_in/4, xa_be_a64_leaf_reach_nzcv_any/2, xa_be_a64_leaf_rna_loop/2, xa_be_a64_leaf_nzcv_sat_p/2, xa_be_a64_leaf_cmp_reg/1, xa_be_a64_leaf_nz_at_p/6, xa_be_a64_leaf_nz_bcond_p/4, xa_be_a64_leaf_slot_written_p/2, xa_be_a64_leaf_wwalk/9, xa_be_a64_leaf_wpreds/10, xa_be_a64_leaf_zwalk/7, xa_be_a64_leaf_zpreds/8, xa_be_a64_leaf_zdef/10, xa_be_a64_leaf_bind_p/5, xa_be_a64_leaf_bwalk/8, xa_be_a64_leaf_bpreds/9, xa_be_a64_leaf_div_ok_p/3, xa_be_a64_leaf_div_scan/6, xa_be_a64_leaf_arg_regs/4, xa_be_a64_leaf_cs_pairs/4, xa_be_a64_leaf_slot_moves/3, xa_be_a64_leaf_prologue/1, xa_be_a64_leaf_epilogue/2, xa_be_a64_leaf_bail_stub/2, xa_be_a64_leaf_frame_rets/3, xa_be_a64_leaf_fast_body/5, xa_be_a64_leaf_final_ok_p/4, xa_be_a64_leaf_final_scan/6, xa_be_a64_leaf_cabi_split/8, xa_be_a64_leaf_cabi_load_stk/3, xa_be_a64_emit_entry_params_leaf_c_abi/9, xa_be_a64_leaf_param_homes/5, xa_be_a64_leaf_param_homes_loop/8, xa_be_a64_leaf_arg_regs_cls/2, xa_be_a64_leaf_fix_regs_cls/3, xa_be_a64_leaf_check_cls/4, xa_be_a64_leaf_tag_cls/3, xa_be_a64_leaf_ra_tgt_cs/0, xa_be_a64_leaf_u_compile_plan/5, xa_be_a64_leaf_u_clone_checked_ex/11, xa_be_a64_leaf_u_sig_p/2, xa_be_a64_leaf_u_try_td/4, xa_be_a64_leaf_u_try_td_opt/5, xa_be_a64_leaf_u_assemble/5, xa_be_a64_leaf_emit_tramp3/4, xa_be_a64_leaf_tramp3_try_td/5]).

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
%% sdiv/udiv, plus private negative `[x29, #off]` RA spills and Wave 4A-3 read-only `[x29, #16+slot]` caller-stack
%% loads when carried in mode mo `#(mem-p spill-lo spill-hi stk-desc)`, plus foreign memory when mem-p); 'fail closes.
xa_be_a64_leaf_u_mins(Ins, S, Amask, Mo) ->
    MemP = case (is_tuple(Mo) andalso element(1, Mo) =:= al_vec) of
        true -> al_at(Mo, 0);
        false -> Mo
    end,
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
        AlCase_22 when AlCase_22 =:= 'fsqrt-d'; AlCase_22 =:= 'frintm-d'; AlCase_22 =:= 'frintp-d'; AlCase_22 =:= 'frintz-d'; AlCase_22 =:= 'fmov-dd'; AlCase_22 =:= 'fcvt-ds'; AlCase_22 =:= 'fcvt-sd' -> xa_be_a64_leaf_xfer(Ins, S, 3, nil, [2], nil, f, nil, 0, Amask);
        AlCase_23 when AlCase_23 =:= 'fmadd-d'; AlCase_23 =:= 'fmsub-d' -> xa_be_a64_leaf_xfer(Ins, S, 5, nil, [2, 3, 4], nil, f, nil, 0, Amask);
        AlCase_24 when AlCase_24 =:= 'fmov-dx'; AlCase_24 =:= 'scvtf-dx' -> xa_be_a64_leaf_xfer(Ins, S, 3, [2], nil, true, f, nil, 0, Amask);
        'fmov-xd' -> xa_be_a64_leaf_xfer(Ins, S, 3, nil, [2], nil, g, nil, 0, Amask);
        'fcmp-d' -> xa_be_a64_leaf_xfer(Ins, S, 3, nil, [1, 2], nil, nil, nil, 15, Amask);
        'fcsel-d' -> xa_be_a64_leaf_xfer(Ins, S, 5, nil, [2, 3], nil, f, 4, 0, Amask);
        _ -> Fpx = xa_be_a64_leaf_fp_xfer(Ins, S, Amask, Mo),
        case (not (Fpx =:= none)) of
            true -> Fpx;
            false -> case al_truthy(MemP) of
                true -> xa_be_a64_leaf_u_mem(Ins, S, Amask);
                false -> fail
            end
        end
    end.

%% Handle `[x29, #off]` private RA spill slots (negative, inside `[lo, hi)`) and Wave 4A-3 read-only caller-stack loads
%% `[x29, #16 + slot]` (positive, declared in `stk-desc`); returns `'none` when ins does not use base x29.
xa_be_a64_leaf_fp_xfer(Ins, S, Amask, Mo) ->
    Op = al_car(Ins),
    case (not ((is_tuple(Mo) andalso element(1, Mo) =:= al_vec) andalso
        (xa_list_len(Ins) =:= 4) andalso
        (al_nth(2, Ins) =:= 29) andalso
        is_number(al_nth(3, Ins)))) of
        true -> none;
        false ->
            Off = al_nth(3, Ins),
            case (Off < 0) of
                true -> case (((Off band 7) =:= 0) andalso
                    (Off >= al_at(Mo, 1)) andalso
                    (al_wrap((Off + 8)) =< al_at(Mo, 2))) of
                    true ->
                        case Op of
                            'ldur-x' -> xa_be_a64_leaf_xfer(Ins, S, 4, nil, nil, nil, g, nil, 0, Amask);
                            'stur-x' -> xa_be_a64_leaf_xfer(Ins, S, 4, [1], nil, true, nil, nil, 0, Amask);
                            'ldur-d' -> xa_be_a64_leaf_xfer(Ins, S, 4, nil, nil, nil, f, nil, 0, Amask);
                            'stur-d' -> xa_be_a64_leaf_xfer(Ins, S, 4, nil, [1], nil, nil, nil, 0, Amask);
                            _ -> fail
                        end;
                    false -> fail
                end;
                false -> case ((Off >= 16) andalso (al_len(Mo) > 3) andalso al_pairp(al_at(Mo, 3))) of
                    true -> E = xa_be_leaf_stk_entry(al_at(Mo, 3), Off),
                    case ((E =:= nil orelse E =:= []) orelse
                        (al_nth(3, E) =:= dead) orelse
                        (not al_truthy(xa_be_a64_leaf_scaled_ok_p(Off, al_nth(2, E))))) of
                        true -> fail;
                        false ->
                            Tg = al_nth(1, E),
                            H = al_nth(3, E),
                            case (Tg =:= "raw-f64") of
                                true -> case ((is_list(H) andalso H =/= []) andalso (al_car(H) =:= mem)) of
                                    true -> case ((Op =:= 'ldr-x') andalso (al_nth(1, Ins) =:= 16)) of
                                        true -> xa_be_a64_leaf_xfer(Ins, S, 4, nil, nil, nil, g, nil, 0, Amask);
                                        false -> fail
                                    end;
                                    false -> case (Op =:= 'ldr-d') of
                                        true -> xa_be_a64_leaf_xfer(Ins, S, 4, nil, nil, nil, f, nil, 0, Amask);
                                        false -> fail
                                    end
                                end;
                                false -> case ((Tg =:= "raw-i32") andalso (Op =:= 'ldrsw-x')) of
                                    true -> xa_be_a64_leaf_xfer(Ins, S, 4, nil, nil, nil, g, nil, 0, Amask);
                                    false -> case ((Tg =:= "raw-u32") andalso (Op =:= 'ldr-w')) of
                                        true -> xa_be_a64_leaf_xfer(Ins, S, 4, nil, nil, nil, g, nil, 0, Amask);
                                        false -> case ((Tg =:= "raw-bool") andalso (Op =:= 'ldr-b')) of
                                            true -> xa_be_a64_leaf_xfer(Ins, S, 4, nil, nil, nil, g, nil, 0, Amask);
                                            false -> case (al_truthy(member(Tg, ["raw-u64-mod", "tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-ptr56"])) andalso
                                                (Op =:= 'ldr-x')) of
                                                true -> xa_be_a64_leaf_xfer(Ins, S, 4, nil, nil, nil, g, nil, 0, Amask);
                                                false -> fail
                                            end
                                        end
                                    end
                                end
                            end
                    end;
                    false -> fail
                end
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

%% Strip the RA-emitted frame of a framed AArch64 clone body: `stp-pre 29 30 31 -2; mov-rr 29 31; [sub-i 31 31 S];
%% [stur-x 31 29 -8]` at entry and `mov-rr 31 29; ldp-post 29 30 31 2; ret` -> `ret` at every exit. Scans actual
%% negative `[x29, #off]` spill accesses to compute `#(body h spill-bytes)` (`h = 8`, `spill-bytes = -8 - min-neg`
%% when negative slots exist, else `h = 0, spill-bytes = 0`), or `'fail`.
xa_be_a64_leaf_ra_unframe(Xs) ->
    case (not ((is_list(Xs) andalso Xs =/= []) andalso (al_car(Xs) =:= ['stp-pre', 29, 30, 31, -2]))) of
        true -> al_vec([Xs, 0, 0]);
        false -> case (not (al_pairp(al_cdr(Xs)) andalso (al_nth(1, Xs) =:= ['mov-rr', 29, 31]))) of
            true -> fail;
            false -> R1 = al_cdr(al_cdr(Xs)),
            S = case ((is_list(R1) andalso R1 =/= []) andalso
                al_pairp(al_car(R1)) andalso
                (al_car(al_car(R1)) =:= 'sub-i') andalso
                (al_nth(1, al_car(R1)) =:= 31) andalso
                (al_nth(2, al_car(R1)) =:= 31) andalso
                is_number(al_nth(3, al_car(R1)))) of
                true -> al_nth(3, al_car(R1));
                false -> 0
            end,
            R2 = case (S > 0) of
                true -> al_cdr(R1);
                false -> R1
            end,
            R3 = case ((is_list(R2) andalso R2 =/= []) andalso (al_car(R2) =:= ['stur-x', 31, 29, -8])) of
                true -> al_cdr(R2);
                false -> R2
            end,
            Body = xa_be_a64_leaf_unframe_exits(R3, nil),
            Mneg = xa_be_a64_leaf_min_neg_fp(Body, 0),
            case ((not ((S band 15) =:= 0)) orelse (S > 2048) orelse (Mneg =:= bad)) of
                true -> fail;
                false -> case (Mneg < 0) of
                    true -> al_vec([Body, 8, al_wrap((-8 - Mneg))]);
                    false -> al_vec([Body, 0, 0])
                end
            end
        end
    end.

%% Replace every `mov-rr 31 29; ldp-post 29 30 31 2; ret` exit with plain `(ret)`.
xa_be_a64_leaf_unframe_exits(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((al_car(Xs) =:= ['mov-rr', 31, 29]) andalso
            al_pairp(al_cdr(Xs)) andalso
            (al_nth(1, Xs) =:= ['ldp-post', 29, 30, 31, 2]) andalso
            al_pairp(al_cdr(al_cdr(Xs))) andalso
            (al_nth(2, Xs) =:= [ret])) of
            true -> xa_be_a64_leaf_unframe_exits(al_cdr(al_cdr(al_cdr(Xs))), al_cons([ret], Acc));
            false -> xa_be_a64_leaf_unframe_exits(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Minimum negative `[x29, #off]` offset used in xs (0 if none, `'bad` on misaligned or header slot `-8`).
xa_be_a64_leaf_min_neg_fp(Xs, Mn) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Mn;
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case (al_truthy(xa_be_x64_leaf_in_p(Op, ['ldur-x', 'stur-x', 'ldur-d', 'stur-d'])) andalso
                (al_nth(2, Ins) =:= 29) andalso
                is_number(al_nth(3, Ins)) andalso
                (al_nth(3, Ins) < 0)) of
                true ->
                    Off = al_nth(3, Ins),
                    case ((not ((Off band 7) =:= 0)) orelse (Off > -16) orelse (Off < -256)) of
                        true -> bad;
                        false ->
                            xa_be_a64_leaf_min_neg_fp(
                                al_cdr(Xs),
                                case (Off < Mn) of
                                    true -> Off;
                                    false -> Mn
                                end
                            )
                    end;
                false -> xa_be_a64_leaf_min_neg_fp(al_cdr(Xs), Mn)
            end
    end.

%% Remap ONLY negative private `[x29, #off]` RA spill slots by `delta`; positive `[x29, #16+slot]` loads stay intact.
xa_be_a64_leaf_remap_spills(Xs, Delta, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            xa_be_a64_leaf_remap_spills(
                al_cdr(Xs),
                Delta,
                al_cons(case (al_truthy(xa_be_x64_leaf_in_p(Op, ['ldur-x', 'stur-x', 'ldur-d', 'stur-d'])) andalso
                    (al_nth(2, Ins) =:= 29) andalso
                    is_number(al_nth(3, Ins)) andalso
                    (al_nth(3, Ins) < 0)) of
                    true -> [Op, al_nth(1, Ins), 29, al_wrap((al_nth(3, Ins) + Delta))];
                    false -> Ins
                end, Acc)
            )
    end.

%% True when AArch64 MIR list xs references private slot `[x29, #off]`.
xa_be_a64_leaf_uses_fp_off_p(Xs, Off) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case al_truthy(xa_be_x64_leaf_in_p(Op, ['ldur-x', 'stur-x', 'ldur-d', 'stur-d'])) of
                true ->
                    ((al_nth(2, Ins) =:= 29) andalso (al_nth(3, Ins) =:= Off));
                false -> nil
            end
        end) of
            true -> true;
            false -> xa_be_a64_leaf_uses_fp_off_p(al_cdr(Xs), Off)
        end
    end.

%% AArch64 MIR clone of a unified leaf body with optional RA spill unframing and Wave 4A-3 `stk-desc`:
%% returns `#(body tier used-cs spill h)` or nil.
xa_be_a64_leaf_clone_u_ex(Ir, Flbl, CSym, Fixr, Ngpr, Nfpr, RetTy, CsP, MemP, SpillP, StkDesc) ->
    Bail = xa_be_leaf_bail_lbl(CSym),
    StkP = (is_list(StkDesc) andalso StkDesc =/= []),
    Rest0 = case ((is_list(Ir) andalso Ir =/= []) andalso (al_car(Ir) =:= [lbl, Flbl])) of
        true -> xa_be_a64_leaf_strip_dbg(al_cdr(Ir), nil);
        false -> fail
    end,
    BodyRaw = case ((Rest0 =:= fail) orelse (xa_list_len(Rest0) > 2048)) of
        true -> fail;
        false -> xa_be_a64_leaf_strip_mv(xa_be_a64_leaf_stack_tail(Rest0), nil)
    end,
    Uf = case (BodyRaw =:= fail) of
        true -> fail;
        false -> case (al_truthy(SpillP) orelse al_truthy(StkP)) of
            true -> xa_be_a64_leaf_ra_unframe(BodyRaw);
            false -> al_vec([BodyRaw, 0, 0])
        end
    end,
    Rest = case (Uf =:= fail) of
        true -> fail;
        false -> al_at(Uf, 0)
    end,
    case (Rest =:= fail) of
        true -> nil;
        false ->
            Body = xa_be_a64_leaf_strip_head(Rest, Fixr, nil),
            Labels = xa_be_a64_leaf_labels(Body, 0, #{}, al_put(al_put(#{}, al_str(Flbl), true), Bail, true)),
            Code = xa_air_list_to_vec(Body),
            Amask = xa_be_a64_leaf_gmask(CsP),
            Mo = case ((al_at(Uf, 2) > 0) orelse al_truthy(StkP)) of
                true ->
                    al_vec([
                        MemP,
                        al_wrap((0 - al_wrap((al_at(Uf, 1) + al_at(Uf, 2))))),
                        al_wrap((0 - al_at(Uf, 1))),
                        StkDesc
                    ]);
                false -> MemP
            end,
            Init = al_vec([
                al_wrap((al_wrap((1 bsl (Ngpr band 63))) - 1)),
                al_wrap((al_wrap((1 bsl (Nfpr band 63))) - 1)),
                0
            ]),
            Seen = case (Labels =:= fail) of
                true -> fail;
                false -> xa_be_a64_leaf_u_walk(Code, Labels, [al_cons(0, Init)], #{}, RetTy, Bail, Amask, Mo)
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
                    Mneg = case al_truthy(StkP) of
                        true -> xa_be_a64_leaf_min_neg_fp(Out, 0);
                        false -> 0
                    end,
                    Spill1 = case (not al_truthy(StkP)) of
                        true -> al_at(Uf, 2);
                        false -> case (is_number(Mneg) andalso (Mneg < 0)) of
                            true -> al_wrap((-8 - Mneg));
                            false -> 0
                        end
                    end,
                    H1 = case (not al_truthy(StkP)) of
                        true -> al_at(Uf, 1);
                        false -> case (is_number(Mneg) andalso (Mneg < 0)) of
                            true -> 8;
                            false -> 0
                        end
                    end,
                    case ((Mneg =:= bad) orelse ((not al_truthy(SpillP)) andalso (Spill1 > 0))) of
                        true -> nil;
                        false ->
                            al_vec([
                                Out,
                                case (xa_be_a64_leaf_bail_refs(Out, Bail, 0) > 0) of
                                    true -> 2;
                                    false -> 1
                                end,
                                xa_be_leaf_used_cs([19, 20, 21, 22, 23, 24, 25, 26, 27], xa_be_a64_leaf_gw_mask(Out, 0), nil),
                                Spill1,
                                H1
                            ])
                    end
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
            'frintm-d',
            'frintp-d',
            'frintz-d',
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

%% Inverse AArch64 condition code ("" for unknown).
xa_be_a64_leaf_inv_cc(Cc) ->
    case (Cc =:= "eq") of
        true -> "ne";
        false -> case (Cc =:= "ne") of
            true -> "eq";
            false -> case (Cc =:= "gt") of
                true -> "le";
                false -> case (Cc =:= "le") of
                    true -> "gt";
                    false -> case (Cc =:= "ge") of
                        true -> "lt";
                        false -> case (Cc =:= "lt") of
                            true -> "ge";
                            false -> case (Cc =:= "hi") of
                                true -> "ls";
                                false -> case (Cc =:= "ls") of
                                    true -> "hi";
                                    false -> case (Cc =:= "hs") of
                                        true -> "lo";
                                        false -> case (Cc =:= "lo") of
                                            true -> "hs";
                                            false -> case (Cc =:= "cs") of
                                                true -> "cc";
                                                false -> case (Cc =:= "cc") of
                                                    true -> "cs";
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

%% True when AArch64 ordinary GPRs a and b (x0..x30, never reg 31 SP/XZR) hold the same value just after index p:
%% equal, or a straight-line `mov-rr a b` / `mov-rr b a` reached with zero intervening labels or writes to either.
xa_be_a64_leaf_same_val_p(Code, P, A, B) ->
    case (not (al_truthy(xa_be_a64_leaf_gpr_p(A)) andalso al_truthy(xa_be_a64_leaf_gpr_p(B)))) of
        true -> nil;
        false -> case (A =:= B) of
            true -> true;
            false -> case (P < 0) of
                true -> nil;
                false -> Ins = al_at(Code, P),
                case (al_car(Ins) =:= lbl) of
                    true -> nil;
                    false -> case ((Ins =:= ['mov-rr', A, B]) orelse (Ins =:= ['mov-rr', B, A])) of
                        true -> true;
                        false -> case (al_truthy(xa_be_a64_leaf_writes_p(Ins, A)) orelse al_truthy(xa_be_a64_leaf_writes_p(Ins, B))) of
                            true -> nil;
                            false -> xa_be_a64_leaf_same_val_p(Code, al_wrap((P - 1)), A, B)
                        end
                    end
                end
            end
        end
    end.

%% True when no instruction in index range [lo, hi) writes AArch64 GPR r.
xa_be_a64_leaf_no_write_in(Code, Lo, Hi, R) ->
    case (Lo >= Hi) of
        true -> true;
        false -> case al_truthy(xa_be_a64_leaf_writes_p(al_at(Code, Lo), R)) of
            true -> nil;
            false -> xa_be_a64_leaf_no_write_in(Code, al_wrap((Lo + 1)), Hi, R)
        end
    end.

%% Reaching straight-line NZCV-defining instruction `(q . ins)` strictly before index p with ZERO intervening labels,
%% branches, or NZCV writers, or nil.
xa_be_a64_leaf_reach_nzcv_any(Code, P) ->
    xa_be_a64_leaf_rna_loop(Code, al_wrap((P - 1))).

xa_be_a64_leaf_rna_loop(Code, Q) ->
    case (Q < 0) of
        true -> nil;
        false ->
            Ins = al_at(Code, Q),
            Op = al_car(Ins),
            case ((Op =:= lbl) orelse (Op =:= ret) orelse (not al_null(xa_be_leaf_mir_br_lbl(Ins, "aarch64")))) of
                true -> nil;
                false -> case al_truthy(xa_be_a64_leaf_nzcv_may_write_p(Ins)) of
                    true -> al_cons(Q, Ins);
                    false -> xa_be_a64_leaf_rna_loop(Code, al_wrap((Q - 1)))
                end
            end
    end.

%% True when 4-bit NZCV immediate `nzcv` (N=8, Z=4, C=2, V=1) satisfies AArch64 condition code `cc`.
xa_be_a64_leaf_nzcv_sat_p(Nzcv, Cc) ->
    N = (not ((Nzcv band 8) =:= 0)),
    Z = (not ((Nzcv band 4) =:= 0)),
    C = (not ((Nzcv band 2) =:= 0)),
    V = (not ((Nzcv band 1) =:= 0)),
    case (Cc =:= "eq") of
        true -> Z;
        false -> case (Cc =:= "ne") of
            true -> (not al_truthy(Z));
            false -> case (Cc =:= "le") of
                true -> case Z of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (N =:= V)) end;
                false -> case (Cc =:= "gt") of
                    true -> ((not al_truthy(Z)) andalso (N =:= V));
                    false -> case (Cc =:= "lt") of
                        true -> (not (N =:= V));
                        false -> case (Cc =:= "ge") of
                            true -> (N =:= V);
                            false -> case (Cc =:= "ls") of
                                true -> case (not al_truthy(C)) of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Z end;
                                false -> case (Cc =:= "hi") of
                                    true -> case al_truthy(C) of true -> (not al_truthy(Z)); false -> nil end;
                                    false -> case ((Cc =:= "lo") orelse (Cc =:= "cc")) of
                                        true -> (not al_truthy(C));
                                        false -> case ((Cc =:= "hs") orelse (Cc =:= "cs")) of
                                            true -> C;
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

%% Extract the tested ordinary GPR (x0..x30, never reg 31 SP/XZR) of an AArch64 compare instruction `ti` (or nil).
xa_be_a64_leaf_cmp_reg(Ti) ->
    Op = case (is_list(Ti) andalso Ti =/= []) of
        true -> al_car(Ti);
        false -> nil
    end,
    R = case al_truthy(xa_be_x64_leaf_in_p(Op, ['cmp-i', 'cmp-i12', 'cmn-i', 'cmn-i12', 'ccmp-i'])) of
        true -> al_nth(1, Ti);
        false -> case ((Op =:= 'cmp-r') andalso (al_nth(2, Ti) =:= 31)) of
            true -> al_nth(1, Ti);
            false -> case ((Op =:= 'cmp-r') andalso (al_nth(1, Ti) =:= 31)) of
                true -> al_nth(2, Ti);
                false -> nil
            end
        end
    end,
    case al_truthy(xa_be_a64_leaf_gpr_p(R)) of
        true -> R;
        false -> nil
    end.

%% True when reaching NZCV chain ending before `p` under condition `cc` (satisfied when `taken-p`, else falsified)
%% proves 64-bit `cur != 0` at `p`: handles direct `cmp-i`/`cmn-i`/`cmp-r xzr` (with straight-line copy alias via
%% `same-val-p`) AND peephole-fused `ccmp-i` chains (`cmp x0, #0; ccmp x1, #0, #4, gt; b.le exit` -> on fallthrough,
%% `nzcv=4` satisfies `"le"`, proving BOTH `x1 > 0` AND `gt` held on `cmp x0, #0` -> `x0 > 0`).
xa_be_a64_leaf_nz_at_p(Code, P, Cc, TakenP, Cur, Fuel) ->
    case (Fuel =< 0) of
        true -> nil;
        false ->
            Rf = xa_be_a64_leaf_reach_nzcv_any(Code, P),
            Q = case al_truthy(Rf) of
                true -> al_car(Rf);
                false -> -1
            end,
            Ti = case al_truthy(Rf) of
                true -> al_cdr(Rf);
                false -> nil
            end,
            Op = case al_truthy(Ti) of
                true -> al_car(Ti);
                false -> nil
            end,
            case (Ti =:= nil orelse Ti =:= []) of
                true -> nil;
                false -> case ((Op =:= 'ccmp-i') andalso
                    (xa_list_len(Ti) =:= 5) andalso
                    al_truthy(xa_be_a64_leaf_gpr_p(al_nth(1, Ti))) andalso
                    is_number(al_nth(2, Ti)) andalso
                    (al_nth(2, Ti) >= 0) andalso
                    (al_nth(2, Ti) =< 31) andalso
                    is_number(al_nth(3, Ti)) andalso
                    (al_nth(3, Ti) >= 0) andalso
                    (al_nth(3, Ti) =< 15) andalso
                    is_list(al_nth(4, Ti))) of
                    true -> R2 = al_nth(1, Ti),
                    Imm2 = al_nth(2, Ti),
                    Nzcv = al_nth(3, Ti),
                    Cc1 = al_nth(4, Ti),
                    Sat = xa_be_a64_leaf_nzcv_sat_p(Nzcv, Cc),
                    case (al_truthy(xa_be_x64_leaf_in_p(Cc, ["eq", "ne", "le", "gt", "lt", "ge", "ls", "hi", "lo", "cc", "hs", "cs"])) andalso
                        (Sat =:= (not al_truthy(TakenP)))) of
                        true ->
                            case case al_truthy(xa_be_a64_leaf_no_write_in(Code, al_wrap((Q + 1)), P, R2)) of
                                true ->
                                    case al_truthy(xa_be_a64_leaf_nz_bcond_p(['cmp-i', R2, Imm2], Cc, TakenP, R2)) of
                                        true ->
                                            xa_be_a64_leaf_same_val_p(Code, al_wrap((P - 1)), R2, Cur);
                                        false -> nil
                                    end;
                                false -> nil
                            end of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(xa_be_a64_leaf_no_write_in(Code, al_wrap((Q + 1)), P, Cur)) of
                                        true ->
                                            xa_be_a64_leaf_nz_at_p(Code, Q, Cc1, true, Cur, al_wrap((Fuel - 1)));
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end;
                    false -> Tr = xa_be_a64_leaf_cmp_reg(Ti),
                    case al_truthy(Tr) of
                        true ->
                            case al_truthy(xa_be_a64_leaf_no_write_in(Code, al_wrap((Q + 1)), P, Tr)) of
                                true ->
                                    case al_truthy(xa_be_a64_leaf_nz_bcond_p(Ti, Cc, TakenP, Tr)) of
                                        true ->
                                            xa_be_a64_leaf_same_val_p(Code, al_wrap((P - 1)), Tr, Cur);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
                end
            end
    end.

%% True when AArch64 `test-ins` feeding `bcond cc` (taken when `taken-p`, else fallthrough) proves 64-bit `cur != 0`:
%% `cmp-i`/`cmp-i12`/`cmp-r cur xzr`, `cmn-i`/`cmn-i12` (comparing against negative immediate), or `cmp-r xzr cur`.
xa_be_a64_leaf_nz_bcond_p(TestIns, Cc, TakenP, Cur) ->
    case (TestIns =:= nil orelse TestIns =:= []) of
        true -> nil;
        false ->
            Ecc = case al_truthy(TakenP) of
                true -> Cc;
                false -> xa_be_a64_leaf_inv_cc(Cc)
            end,
            Op = al_car(TestIns),
            case (((Op =:= 'cmp-i') andalso
                    (al_nth(1, TestIns) =:= Cur) andalso
                    is_number(al_nth(2, TestIns)) andalso
                    (al_nth(2, TestIns) >= 0) andalso
                    (al_nth(2, TestIns) =< 4095)) orelse
                ((Op =:= 'cmp-i12') andalso
                    (al_nth(1, TestIns) =:= Cur) andalso
                    is_number(al_nth(2, TestIns)) andalso
                    (al_nth(2, TestIns) >= 1) andalso
                    (al_nth(2, TestIns) =< 4095)) orelse
                ((Op =:= 'cmp-r') andalso (al_nth(1, TestIns) =:= Cur) andalso (al_nth(2, TestIns) =:= 31))) of
                true -> C = case (Op =:= 'cmp-r') of
                    true -> 0;
                    false -> case (Op =:= 'cmp-i12') of
                        true -> al_wrap((al_nth(2, TestIns) * 4096));
                        false -> al_nth(2, TestIns)
                    end
                end,
                case (Ecc =:= "ne") of
                    true -> (C =:= 0);
                    false -> case ((Ecc =:= "gt") orelse (Ecc =:= "hi")) of
                        true -> (C >= 0);
                        false -> case ((Ecc =:= "ge") orelse (Ecc =:= "hs") orelse (Ecc =:= "cs")) of
                            true -> (C >= 1);
                            false -> case (Ecc =:= "lt") of
                                true -> (C =:= 0);
                                false -> nil
                            end
                        end
                    end
                end;
                false -> case (al_truthy(xa_be_x64_leaf_in_p(Op, ['cmn-i', 'cmn-i12'])) andalso
                    (al_nth(1, TestIns) =:= Cur) andalso
                    is_number(al_nth(2, TestIns)) andalso
                    (al_nth(2, TestIns) >= 1) andalso
                    (al_nth(2, TestIns) =< 4095)) of
                    true -> ((Ecc =:= "le") orelse (Ecc =:= "lt"));
                    false -> case ((Op =:= 'cmp-r') andalso (al_nth(1, TestIns) =:= 31) andalso (al_nth(2, TestIns) =:= Cur)) of
                        true -> xa_be_x64_leaf_in_p(Ecc, ["ne", "gt", "lt", "lo", "cc"]);
                        false -> nil
                    end
                end
            end
    end.

%% W1/W2 backward walk for the divisor of ONE AArch64 MIR division under that division's own witness w (Section 3.4
%% (a)/(d); Sol R2-H1). W1 `('w1 . u)`: every path must reach a materialization whose exact 64-bit word is u (a
%% `movz`/`movn` + `movk` chain or an `orr` bitmask with xzr; copy links only), never a zero test. W2: every path must
%% reach a zero or ordered nonzero test whose nonzero edge leads to the division (`cbz`/`cbnz`, `tbz`/`tbnz` bit 63,
%% or reaching `cmp-i`/`cmn-i`/`cmp-r xzr`/`ccmp-i` chain + `bcond`, with straight-line copy alias), never a constant.
%% True when AArch64 instruction ins writes private frame slot `[x29 + off]` (or an unknown x29/sp store).
xa_be_a64_leaf_slot_written_p(Ins, Off) ->
    Op = al_car(Ins),
    case al_truthy(xa_be_x64_leaf_in_p(
        Op,
        [
            'stur-x',
            'stur-w',
            'stur-h',
            'stur-b',
            'stur-d',
            'stur-s',
            'str-x',
            'str-w',
            'str-h',
            'str-b',
            'str-d',
            'str-s',
            'stp-off'
        ]
    )) of
        true ->
            (((al_nth(2, Ins) =:= 29) andalso
                    is_number(al_nth(3, Ins)) andalso
                    (al_nth(3, Ins) < al_wrap((Off + 8))) andalso
                    (Off < al_wrap((al_nth(3, Ins) + 8)))) orelse
                (not al_truthy(xa_be_x64_leaf_in_p(Op, ['stur-x', 'stur-d']))));
        false -> nil
    end.

xa_be_a64_leaf_wwalk(Code, Preds, P, Cur, SarP, W, Zin, Seen, Fuel) ->
    case ((P < 0) orelse (Fuel =< 0)) of
        true -> nil;
        false -> Ins = al_at(Code, P),
        Op = al_car(Ins),
        case (Op =:= lbl) of
            true -> L = al_nth(1, Ins),
            Prev = case maps:is_key(L, Seen) of
                true -> maps:get(L, Seen, nil);
                false -> nil
            end,
            St = al_cons(Cur, SarP),
            case al_truthy(member(St, Prev)) of
                true -> true;
                false -> case ((P =:= 0) orelse
                    ((not maps:is_key(L, Preds)) andalso (xa_be_leaf_mir_fall_pred(Code, P, "aarch64") < 0))) of
                    true -> nil;
                    false -> xa_be_a64_leaf_wpreds(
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
                        al_put(Seen, L, al_cons(St, Prev)),
                        al_wrap((Fuel - 1))
                    )
                end
            end;
            false -> case (Cur < 0) of
                true -> case ((Op =:= 'stur-x') andalso
                    (al_nth(2, Ins) =:= 29) andalso
                    (al_nth(3, Ins) =:= Cur) andalso
                    al_truthy(xa_be_a64_leaf_gpr_p(al_nth(1, Ins)))) of
                    true -> xa_be_a64_leaf_wwalk(
                        Code,
                        Preds,
                        al_wrap((P - 1)),
                        al_nth(1, Ins),
                        SarP,
                        W,
                        Zin,
                        Seen,
                        al_wrap((Fuel - 1))
                    );
                    false -> case al_truthy(xa_be_a64_leaf_slot_written_p(Ins, Cur)) of
                        true -> nil;
                        false -> xa_be_a64_leaf_wwalk(Code, Preds, al_wrap((P - 1)), Cur, SarP, W, Zin, Seen, al_wrap((Fuel - 1)))
                    end
                end;
                false -> case (al_truthy(xa_be_leaf_w2_p(W)) andalso
                    (Op =:= cbz) andalso
                    al_truthy(xa_be_a64_leaf_same_val_p(Code, al_wrap((P - 1)), al_nth(1, Ins), Cur))) of
                    true -> true;
                    false -> case (al_truthy(xa_be_leaf_w2_p(W)) andalso
                        (Op =:= tbz) andalso
                        (al_nth(2, Ins) =:= 63) andalso
                        al_truthy(xa_be_a64_leaf_same_val_p(Code, al_wrap((P - 1)), al_nth(1, Ins), Cur))) of
                        true -> true;
                        false -> case (al_truthy(xa_be_leaf_w2_p(W)) andalso
                            (Op =:= bcond) andalso
                            al_truthy(xa_be_a64_leaf_nz_at_p(Code, P, al_nth(1, Ins), nil, Cur, 8))) of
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
                                        false -> case ((Op =:= 'ldur-x') andalso
                                            (al_nth(2, Ins) =:= 29) andalso
                                            is_number(al_nth(3, Ins)) andalso
                                            (al_nth(3, Ins) < 0)) of
                                            true -> xa_be_a64_leaf_wwalk(
                                                Code,
                                                Preds,
                                                al_wrap((P - 1)),
                                                al_nth(3, Ins),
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
                end
            end
        end
    end.

%% Every predecessor of a label must reach a witness: under W2 a `cbnz cur`, `tbnz cur #63`, or reaching nonzero
%% `bcond` / `ccmp-i` chain edge is one; a `cbz cur` or zero-test `b.eq` edge into the label is rejected; other
%% branches (and, under W1, every zero-test edge) and the fallthrough continue the walk.
xa_be_a64_leaf_wpreds(Code, Preds, Js, Fp, Cur, SarP, W, Zin, Seen, Fuel) ->
    case (Js =:= nil orelse Js =:= []) of
        true -> case (Fp >= 0) of
            true -> xa_be_a64_leaf_wwalk(Code, Preds, Fp, Cur, SarP, W, Zin, Seen, Fuel);
            false -> true
        end;
        false -> J = al_car(Js),
        B = al_at(Code, J),
        Rf = case ((Cur >= 0) andalso (al_car(B) =:= bcond)) of
            true -> xa_be_a64_leaf_reach_nzcv_any(Code, J);
            false -> nil
        end,
        Ti = case al_truthy(Rf) of
            true -> al_cdr(Rf);
            false -> nil
        end,
        case al_truthy(case ((Cur >= 0) andalso
            al_truthy(xa_be_leaf_w2_p(W)) andalso
            (al_car(B) =:= cbnz) andalso
            al_truthy(xa_be_a64_leaf_same_val_p(Code, al_wrap((J - 1)), al_nth(1, B), Cur))) of
            true -> true;
            false -> case ((Cur >= 0) andalso
                al_truthy(xa_be_leaf_w2_p(W)) andalso
                (al_car(B) =:= tbnz) andalso
                (al_nth(2, B) =:= 63) andalso
                al_truthy(xa_be_a64_leaf_same_val_p(Code, al_wrap((J - 1)), al_nth(1, B), Cur))) of
                true -> true;
                false -> case ((Cur >= 0) andalso
                    al_truthy(xa_be_leaf_w2_p(W)) andalso
                    (al_car(B) =:= bcond) andalso
                    al_truthy(xa_be_a64_leaf_nz_at_p(Code, J, al_nth(1, B), true, Cur, 8))) of
                    true -> true;
                    false -> case ((Cur >= 0) andalso (al_car(B) =:= cbz) andalso (al_nth(1, B) =:= Cur)) of
                        true -> nil;
                        false -> case ((Cur >= 0) andalso
                            (al_car(B) =:= bcond) andalso
                            (al_nth(1, B) =:= "eq") andalso
                            ((Ti =:= nil orelse Ti =:= []) orelse
                                (al_car(Ti) =:= 'ccmp-i') orelse
                                (Ti =:= ['cmp-i', Cur, 0]) orelse
                                (Ti =:= ['cmp-r', Cur, 31]) orelse
                                (Ti =:= ['cmp-r', 31, Cur]))) of
                            true -> nil;
                            false -> xa_be_a64_leaf_wwalk(Code, Preds, al_wrap((J - 1)), Cur, SarP, W, Zin, Seen, Fuel)
                        end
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
            Prev = case maps:is_key(L, Seen) of
                true -> maps:get(L, Seen, nil);
                false -> nil
            end,
            Fp = xa_be_leaf_mir_fall_pred(Code, P, "aarch64"),
            case al_truthy(member(R, Prev)) of
                true -> true;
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
                            al_put(Seen, L, al_cons(R, Prev)),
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
                                        false -> case (Op =:= csel) of
                                            true -> case ((A =:= 31) orelse al_truthy(xa_be_a64_leaf_zwalk(Code, Preds, Q, A, Zin, Seen, H))) of
                                                true ->
                                                    case (B =:= 31) of
                                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                        _ ->
                                                            xa_be_a64_leaf_zwalk(Code, Preds, Q, B, Zin, Seen, H)
                                                    end;
                                                false -> nil
                                            end;
                                            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ['add-r-lsl', 'sub-r-lsl', 'orr-r-lsl', 'eor-r-lsl'])) of
                                                true -> case is_number(al_nth(4, Ins)) of
                                                    true ->
                                                        case al_truthy(xa_be_a64_leaf_zwalk(Code, Preds, Q, A, Zin, Seen, H)) of
                                                            true ->
                                                                case (al_nth(4, Ins) >= 3) of
                                                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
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

%% Framed prologue: allocate first when N > 0 (omit redundant `sub sp, sp, #0`), then save every callee-saved pair
%% and the Tier-2 raw arguments above the new sp.
xa_be_a64_leaf_prologue(D) ->
    N = xa_be_leaf_desc_n(D),
    xa_append_fast(
        case (N > 0) of
            true -> [['stp-pre', 29, 30, 31, -2], ['mov-rr', 29, 31], ['sub-i', 31, 31, N]];
            false -> [['stp-pre', 29, 30, 31, -2], ['mov-rr', 29, 31]]
        end,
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

%% Wave 4A-3 `"leaf-c-abi"` entry parameter split on AArch64 driven by `xa-be-a64-classify-args`:
%% returns `(list reg-pairs stk-loads)` where each `stk-loads` item is `(list slot sz tag loc)`.
xa_be_a64_leaf_cabi_split(Params, ClsList, Tags, LocMap, Vmap, LiveM, RegPairs, StkLoads) ->
    case ((Params =:= nil orelse Params =:= []) orelse
        (ClsList =:= nil orelse ClsList =:= []) orelse
        (Tags =:= nil orelse Tags =:= [])) of
        true -> [lists:reverse(RegPairs), lists:reverse(StkLoads)];
        false ->
            P = al_car(Params),
            E = al_car(ClsList),
            Tg = al_car(Tags),
            Cls = al_nth(1, E),
            Slot = al_nth(2, E),
            Sz = al_nth(3, E),
            Vh = xa_air_ra_vmap_get(Vmap, xa_air_v_param_name(P)),
            Vid = case (Vh =:= nil orelse Vh =:= []) of
                true -> -1;
                false -> Vh
            end,
            Loc = case ((Vid >= 0) andalso maps:is_key(Vid, LiveM)) of
                true -> xa_be_a64_ra_loc(LocMap, Vid);
                false -> nil
            end,
            case (Cls =:= "gpr") of
                true -> xa_be_a64_leaf_cabi_split(
                    al_cdr(Params),
                    al_cdr(ClsList),
                    al_cdr(Tags),
                    LocMap,
                    Vmap,
                    LiveM,
                    case (Loc =:= nil orelse Loc =:= []) of
                        true -> RegPairs;
                        false -> al_cons(al_cons(Loc, al_nth(Slot, ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"])), RegPairs)
                    end,
                    StkLoads
                );
                false -> case (Cls =:= "fpr") of
                    true -> xa_be_a64_leaf_cabi_split(
                        al_cdr(Params),
                        al_cdr(ClsList),
                        al_cdr(Tags),
                        LocMap,
                        Vmap,
                        LiveM,
                        case (Loc =:= nil orelse Loc =:= []) of
                            true -> RegPairs;
                            false -> al_cons(al_cons(Loc, al_nth(Slot, ["d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"])), RegPairs)
                        end,
                        StkLoads
                    );
                    false -> case (Cls =:= "stack") of
                        true -> xa_be_a64_leaf_cabi_split(
                            al_cdr(Params),
                            al_cdr(ClsList),
                            al_cdr(Tags),
                            LocMap,
                            Vmap,
                            LiveM,
                            RegPairs,
                            case (Loc =:= nil orelse Loc =:= []) of
                                true -> StkLoads;
                                false -> al_cons([Slot, Sz, Tg, Loc], StkLoads)
                            end
                        );
                        false -> error(("A64 leaf-c-abi: unexpected arg class: " ++ al_str(Cls)))
                    end
                end
            end
    end.

%% Emit read-only per-tag caller-stack loads `[x29, #16 + slot]` for Wave 4A-3 `"leaf-c-abi"` (Sections 3.4, 3.8).
xa_be_a64_leaf_cabi_load_stk(StkLoads, Fr, St) ->
    case (StkLoads =:= nil orelse StkLoads =:= []) of
        true -> St;
        false ->
            It = al_car(StkLoads),
            Slot = al_nth(0, It),
            Tg = al_nth(2, It),
            Xloc = xa_be_a64_resolve_loc(al_nth(3, It), Fr),
            Disp = al_wrap((16 + Slot)),
            GprP = (al_car(Xloc) =:= gpr),
            FprP = (al_car(Xloc) =:= fpr),
            R = case al_truthy(GprP) of
                true -> al_cdr(Xloc);
                false -> 16
            end,
            St1 = case (Tg =:= "raw-f64") of
                true -> case al_truthy(FprP) of
                    true -> xa_be_a64_emit(['ldr-d', al_cdr(Xloc), 29, Disp], St);
                    false ->
                        _Th1 = St,
                        _Th2 = xa_be_a64_emit(['ldr-x', 16, 29, Disp], _Th1),
                        xa_be_a64_store_gpr(Xloc, 16, _Th2)
                end;
                false -> case (Tg =:= "raw-i32") of
                    true -> S0 = begin
                        _Th1_1 = St,
                        _Th2_1 = xa_be_a64_emit(['ldrsw-x', R, 29, Disp], _Th1_1),
                        xa_be_a64_emit([ubfm, R, R, 61, 60], _Th2_1)
                    end,
                    case al_truthy(GprP) of
                        true -> S0;
                        false -> xa_be_a64_store_gpr(Xloc, 16, S0)
                    end;
                    false -> case (Tg =:= "raw-u32") of
                        true -> S0_1 = begin
                            _Th1_2 = St,
                            _Th2_2 = xa_be_a64_emit(['ldr-w', R, 29, Disp], _Th1_2),
                            xa_be_a64_emit([ubfm, R, R, 61, 60], _Th2_2)
                        end,
                        case al_truthy(GprP) of
                            true -> S0_1;
                            false -> xa_be_a64_store_gpr(Xloc, 16, S0_1)
                        end;
                        false -> case (Tg =:= "raw-bool") of
                            true -> S0_2 = begin
                                _Th1_3 = St,
                                _Th2_3 = xa_be_a64_emit(['ldr-b', R, 29, Disp], _Th1_3),
                                _Th3 = xa_be_a64_emit(['tst-bm', R, 0, 7], _Th2_3),
                                xa_be_a64_emit([cset, R, "ne"], _Th3)
                            end,
                            case al_truthy(GprP) of
                                true -> S0_2;
                                false -> xa_be_a64_store_gpr(Xloc, 16, S0_2)
                            end;
                            false -> case ((Tg =:= "raw-u64-mod") orelse (Tg =:= "raw-ptr56")) of
                                true -> S0_3 = xa_be_a64_emit(['ldr-x', R, 29, Disp], St),
                                case al_truthy(GprP) of
                                    true -> S0_3;
                                    false -> xa_be_a64_store_gpr(Xloc, 16, S0_3)
                                end;
                                false -> S0_4 = begin
                                    _Th1_4 = St,
                                    _Th2_4 = xa_be_a64_emit(['ldr-x', R, 29, Disp], _Th1_4),
                                    xa_be_a64_emit([ubfm, R, R, 61, 60], _Th2_4)
                                end,
                                case al_truthy(GprP) of
                                    true -> S0_4;
                                    false -> xa_be_a64_store_gpr(Xloc, 16, S0_4)
                                end
                            end
                        end
                    end
                end
            end,
            xa_be_a64_leaf_cabi_load_stk(al_cdr(StkLoads), Fr, St1)
    end.

%% Emit AArch64 `"leaf-c-abi"` entry parameter copies: register parcopy first, then read-only `[x29, #16 + slot]` loads.
xa_be_a64_emit_entry_params_leaf_c_abi(AirFn, RaRes, LocMap, Vmap, Fr, Target, CloSelfVids, Plan, St) ->
    Params = xa_air_fn_params(AirFn),
    LiveM = xa_be_a64_fr_live_m(Fr),
    Sp = xa_be_a64_leaf_cabi_split(Params, al_at(Plan, 1), al_at(Plan, 2), LocMap, Vmap, LiveM, nil, nil),
    RegPairs = xa_append_fast(al_nth(0, Sp), xa_be_a64_clo_self_pairs(CloSelfVids, LocMap, LiveM, nil)),
    Movs = xa_be_a64_resolve_parcopy_fast(RegPairs),
    case ((is_list(Movs) andalso Movs =/= []) andalso (al_car(Movs) =:= err)) of
        true -> error(("A64 leaf-c-abi parcopy error: " ++ al_nth(1, Movs)));
        false ->
            _Th1 = St,
            _Th2 = xa_be_a64_emit_parcopy_movs(Movs, Fr, _Th1),
            xa_be_a64_leaf_cabi_load_stk(al_nth(1, Sp), Fr, _Th2)
    end.

%% Build the initial AArch64 caller-stack descriptor `(disp tag sz home)` from exact RA locations
%% (`'dead`, `(gpr . id)`, `(fpr . id)`, or `(mem . ra-off)`; never erased to `'reg`).
xa_be_a64_leaf_param_homes(AirFn, Plan, LocMap, Vmap, Fr) ->
    xa_be_a64_leaf_param_homes_loop(
        xa_air_fn_params(AirFn),
        al_at(Plan, 1),
        al_at(Plan, 2),
        LocMap,
        Vmap,
        xa_be_a64_fr_live_m(Fr),
        Fr,
        nil
    ).

xa_be_a64_leaf_param_homes_loop(Params, ClsList, Tags, LocMap, Vmap, LiveM, Fr, Acc) ->
    case ((Params =:= nil orelse Params =:= []) orelse
        (ClsList =:= nil orelse ClsList =:= []) orelse
        (Tags =:= nil orelse Tags =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(ClsList),
            Tg = al_car(Tags),
            case (not (al_nth(1, E) =:= "stack")) of
                true ->
                    xa_be_a64_leaf_param_homes_loop(
                        al_cdr(Params),
                        al_cdr(ClsList),
                        al_cdr(Tags),
                        LocMap,
                        Vmap,
                        LiveM,
                        Fr,
                        Acc
                    );
                false ->
                    Vh = xa_air_ra_vmap_get(Vmap, xa_air_v_param_name(al_car(Params))),
                    Vid = case (Vh =:= nil orelse Vh =:= []) of
                        true -> -1;
                        false -> Vh
                    end,
                    Loc = case ((Vid >= 0) andalso maps:is_key(Vid, LiveM)) of
                        true -> xa_be_a64_ra_loc(LocMap, Vid);
                        false -> nil
                    end,
                    Xloc = case (Loc =:= nil orelse Loc =:= []) of
                        true -> nil;
                        false -> xa_be_a64_resolve_loc(Loc, Fr)
                    end,
                    Home = case (Xloc =:= nil orelse Xloc =:= []) of
                        true -> dead;
                        false -> case (al_car(Xloc) =:= mem) of
                            true -> al_cons(mem, al_cdr(Xloc));
                            false -> case (al_car(Xloc) =:= gpr) of
                                true -> al_cons(gpr, al_cdr(Xloc));
                                false -> case (al_car(Xloc) =:= fpr) of
                                    true -> al_cons(fpr, al_cdr(Xloc));
                                    false -> bad
                                end
                            end
                        end
                    end,
                    xa_be_a64_leaf_param_homes_loop(
                        al_cdr(Params),
                        al_cdr(ClsList),
                        al_cdr(Tags),
                        LocMap,
                        Vmap,
                        LiveM,
                        Fr,
                        al_cons([al_wrap((16 + al_nth(2, E))), Tg, al_nth(3, E), Home], Acc)
                    )
            end
    end.

%% Raw-argument register list `(kind . reg)` for AArch64 Tier-2 `arg_save`, driven by `cls-list` (skips `"stack"`).
xa_be_a64_leaf_arg_regs_cls(ClsList, Acc) ->
    case (ClsList =:= nil orelse ClsList =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(ClsList),
            Cls = al_nth(1, E),
            Slot = al_nth(2, E),
            xa_be_a64_leaf_arg_regs_cls(
                al_cdr(ClsList),
                case (Cls =:= "gpr") of
                    true -> al_cons(al_cons(g, Slot), Acc);
                    false -> case (Cls =:= "fpr") of
                        true -> al_cons(al_cons(f, Slot), Acc);
                        false -> Acc
                    end
                end
            )
    end.

%% Register-passed tagged fixnum GPRs from `cls-list` and `tags` on AArch64 (skips `"fpr"` and `"stack"`).
xa_be_a64_leaf_fix_regs_cls(ClsList, Tags, Acc) ->
    case ((ClsList =:= nil orelse ClsList =:= []) orelse (Tags =:= nil orelse Tags =:= [])) of
        true -> Acc;
        false ->
            E = al_car(ClsList),
            Tg = al_car(Tags),
            xa_be_a64_leaf_fix_regs_cls(
                al_cdr(ClsList),
                al_cdr(Tags),
                case ((al_nth(1, E) =:= "gpr") andalso
                    al_truthy(member(Tg, ["tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32"]))) of
                    true -> al_cons(al_nth(2, E), Acc);
                    false -> Acc
                end
            )
    end.

%% Classifier-driven AArch64 `c-sym` entry checks (register GPRs and read-only `[sp, #slot]` stack args) onto
%% reversed `acc`, branching to `slow` before touching any C argument register or `sp`.
xa_be_a64_leaf_check_cls(ClsList, Tags, Slow, Acc) ->
    case ((ClsList =:= nil orelse ClsList =:= []) orelse (Tags =:= nil orelse Tags =:= [])) of
        true -> Acc;
        false ->
            E = al_car(ClsList),
            Cls = al_nth(1, E),
            Slot = al_nth(2, E),
            Tg = al_car(Tags),
            A1 = case (Cls =:= "gpr") of
                true -> case (Tg =:= "tagged-61-signed") of
                    true -> _Th1 = Acc,
                    _Th2 = al_cons([sbfm, 9, Slot, 0, 60], _Th1),
                    _Th3 = al_cons(['cmp-r', Slot, 9], _Th2),
                    al_cons([bcond, "ne", Slow], _Th3);
                    false -> case ((Tg =:= "tagged-60-unsigned") orelse (Tg =:= "tagged-56-ptr") orelse (Tg =:= "raw-ptr56")) of
                        true -> _Th1_1 = Acc,
                        _Th2_1 = al_cons([
    ubfm,
    9,
    Slot,
    case (Tg =:= "tagged-60-unsigned") of
        true -> 60;
        false -> 56
    end,
    63
], _Th1_1),
                        al_cons([cbnz, 9, Slow], _Th2_1);
                        false -> Acc
                    end
                end;
                false -> case (Cls =:= "stack") of
                    true -> case (Tg =:= "tagged-61-signed") of
                        true -> _Th1_2 = Acc,
                        _Th2_2 = al_cons(['ldr-x', 9, 31, Slot], _Th1_2),
                        _Th3_1 = al_cons([sbfm, 10, 9, 0, 60], _Th2_2),
                        _Th4 = al_cons(['cmp-r', 9, 10], _Th3_1),
                        al_cons([bcond, "ne", Slow], _Th4);
                        false -> case ((Tg =:= "tagged-60-unsigned") orelse (Tg =:= "tagged-56-ptr") orelse (Tg =:= "raw-ptr56")) of
                            true -> _Th1_3 = Acc,
                            _Th2_3 = al_cons(['ldr-x', 9, 31, Slot], _Th1_3),
                            _Th3_2 = al_cons([
    ubfm,
    9,
    9,
    case (Tg =:= "tagged-60-unsigned") of
        true -> 60;
        false -> 56
    end,
    63
], _Th2_3),
                            al_cons([cbnz, 9, Slow], _Th3_2);
                            false -> Acc
                        end
                    end;
                    false -> Acc
                end
            end,
            xa_be_a64_leaf_check_cls(al_cdr(ClsList), al_cdr(Tags), Slow, A1)
    end.

%% Classifier-driven in-place register tagging on AArch64 (tags `"gpr"` regs in place; `"fpr"` and `"stack"` untouched).
xa_be_a64_leaf_tag_cls(ClsList, Tags, Acc) ->
    case ((ClsList =:= nil orelse ClsList =:= []) orelse (Tags =:= nil orelse Tags =:= [])) of
        true -> Acc;
        false ->
            E = al_car(ClsList),
            Tg = al_car(Tags),
            A1 = case (not (al_nth(1, E) =:= "gpr")) of
                true -> Acc;
                false ->
                    I = al_nth(2, E),
                    case ((Tg =:= "tagged-61-signed") orelse
                        (Tg =:= "tagged-60-unsigned") orelse
                        (Tg =:= "tagged-56-ptr")) of
                        true -> al_cons([ubfm, I, I, 61, 60], Acc);
                        false -> case ((Tg =:= "raw-u64-mod") orelse (Tg =:= "raw-ptr56")) of
                            true -> Acc;
                            false -> case (Tg =:= "raw-i32") of
                                true -> _Th1 = Acc,
                                _Th2 = al_cons([sbfm, I, I, 0, 31], _Th1),
                                al_cons([ubfm, I, I, 61, 60], _Th2);
                                false -> case (Tg =:= "raw-u32") of
                                    true -> al_cons([ubfm, I, I, 61, 31], Acc);
                                    false -> case (Tg =:= "raw-bool") of
                                        true -> _Th1_1 = Acc,
                                        _Th2_1 = al_cons(['tst-bm', I, 0, 7], _Th1_1),
                                        al_cons([cset, I, "ne"], _Th2_1);
                                        false -> Acc
                                    end
                                end
                            end
                        end
                    end
            end,
            xa_be_a64_leaf_tag_cls(al_cdr(ClsList), al_cdr(Tags), A1)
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

%% Compile lfn for AArch64 under the explicit clone context of c-sym with optional `"leaf-c-abi"` plan: `(cons ir homes)` or nil.
xa_be_a64_leaf_u_compile_plan(Lfn, Flbl, CSym, RaTgt, Plan) ->
    Fm = al_put(#{}, xa_air_fn_name(Lfn), [Flbl, ""]),
    Cr = xa_be_a64_compile_fn_with_tgt_sv_nhr(
        xa_be_leaf_nojt_fn(Lfn, true),
        Fm,
        xa_be_leaf_ctx_data_map(CSym, Plan),
        xa_cmod_new(),
        nil,
        true,
        RaTgt,
        #{},
        nil
    ),
    case (al_truthy(xa_air_err_p(Cr)) orelse (not al_null(xa_cmod_xcmdata(al_nth(1, al_cdr(Cr)))))) of
        true -> nil;
        false ->
            Meta = al_nth(2, al_cdr(Cr)),
            Homes = case ((is_list(Meta) andalso Meta =/= []) andalso (xa_list_len(Meta) > 4)) of
                true -> al_nth(4, Meta);
                false -> nil
            end,
            al_cons(al_nth(0, al_cdr(Cr)), Homes)
    end.

%% Clone + independent MIR checks: division witness proof FIRST (proving zero divide-by-zero), then prefix
%% classification for Tier 2 (verified non-trapping sdiv/udiv stay replayable in PRE).
%% Returns `#(body tier used-cs spill h stk-desc div-ok)` with every division identity tag stripped, or nil.
xa_be_a64_leaf_u_clone_checked_ex(IrH, Flbl, CSym, Fixr, Ngpr, Nfpr, RetTy, CsP, MemP, SpillP, Wits) ->
    Ir = case (is_list(IrH) andalso IrH =/= []) of
        true -> al_car(IrH);
        false -> nil
    end,
    Homes = case (is_list(IrH) andalso IrH =/= []) of
        true -> al_cdr(IrH);
        false -> nil
    end,
    R = case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> xa_be_a64_leaf_clone_u_ex(Ir, Flbl, CSym, Fixr, Ngpr, Nfpr, RetTy, CsP, MemP, SpillP, Homes)
    end,
    DivOk = case (not (R =:= nil orelse R =:= [])) of
        true ->
            xa_be_a64_leaf_div_ok_p(al_at(R, 0), Wits, Fixr);
        false -> nil
    end,
    case (al_truthy(DivOk) andalso
        ((is_list(Homes) andalso Homes =/= []) orelse
            (al_at(R, 1) =:= 1) orelse
            al_truthy(xa_be_leaf_prefix_ok_ex2_p(
                xa_air_list_to_vec(al_at(R, 0)),
                "aarch64",
                xa_be_leaf_bail_lbl(CSym),
                nil,
                -256,
                0,
                nil,
                true
            )))) of
        true ->
            al_vec([
                xa_be_leaf_strip_div_tags(al_at(R, 0), nil),
                al_at(R, 1),
                al_at(R, 2),
                al_at(R, 3),
                al_at(R, 4),
                Homes,
                true
            ]);
        false -> nil
    end.

%% Unified AArch64 signature gate (Sections 3.1, 3.8): admits register-only signatures AND framed C-stack
%% signatures up to 16 total parameters via `xa-be-a64-classify-args`.
xa_be_a64_leaf_u_sig_p(Ps, Rt) ->
    case al_truthy(xa_be_x64_leaf_in_p(Rt, ["i64", "int", "u64", "i32", "u32", "bool", "void", "f64"])) of
        true ->
            case al_truthy(xa_be_leaf_c_params_ok_p(Ps)) of
                true ->
                    case xa_be_a64_leaf_sig_ok_2(Ps, "i64", 0, 0) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (xa_list_len(Ps) =< 16)
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Unified AArch64 leaf of export d for target td (Linux, Android, Apple Darwin/iOS): `#(leaf-clone fast desc tier tags cls-list)` or nil.
xa_be_a64_leaf_u_try_td(D, Flbl, Idx, Td) ->
    R = xa_be_a64_leaf_u_try_td_opt(D, Flbl, Idx, Td, true),
    case (al_null(al_car(R)) andalso al_truthy(al_cdr(R))) of
        true -> al_car(xa_be_a64_leaf_u_try_td_opt(D, Flbl, Idx, Td, nil));
        false -> al_car(R)
    end.

%% One driver attempt with the untagging passes enabled only when untag-p: `(clone-or-nil . retry-p)`, retry-p true
%% when the unified clone carries untagging steps (`xa-be-leaf-unbox-air-wits-mod-data-opt`), so any backend decline of
%% such a clone is retried without the untagging passes.
xa_be_a64_leaf_u_try_td_opt(D, Flbl, Idx, Td, UntagP) ->
    Hit = case (Idx =:= nil orelse Idx =:= []) of
        true -> nil;
        false -> maps:get(Flbl, Idx, nil)
    end,
    CSym = xa_ffi_exp_c_sym(D),
    Ps = xa_ffi_exp_params(D),
    Rt = al_str(xa_ffi_exp_ret(D)),
    Ok = case (is_list(Hit) andalso Hit =/= []) of
        true ->
            case al_truthy(xa_be_a64_leaf_u_sig_p(Ps, Rt)) of
                true ->
                    (string:lowercase(al_str(xa_air_fn_name(al_car(Hit)))) =:= string:lowercase(al_str(xa_ffi_exp_alien_fn(D))));
                false -> nil
            end;
        false -> nil
    end,
    ClsList = case al_truthy(Ok) of
        true -> xa_be_a64_classify_args(Ps, Td, 0);
        false -> nil
    end,
    HasStkP = case al_truthy(Ok) of true -> xa_be_leaf_cls_has_stack_p(ClsList); false -> nil end,
    U = case (al_truthy(Ok) andalso ((not al_truthy(HasStkP)) orelse (xa_list_len(Ps) =< 16))) of
        true ->
            xa_be_leaf_unbox_air_wits_mod_data_opt(
                al_car(Hit),
                case al_truthy(xa_be_leaf_fn_has_calls_p(al_car(Hit))) of
                    true -> xa_be_leaf_idx_fn_map(Idx);
                    false -> nil
                end,
                Ps,
                Rt,
                xa_be_leaf_idx_mod_data(Idx),
                UntagP
            );
        false -> nil
    end,
    al_cons(case (U =:= nil orelse U =:= []) of
    true -> nil;
    false ->
        Lfn = al_nth(0, U),
        Tags = al_nth(1, U),
        Wits = al_nth(2, U),
        Fplan = al_vec([
            'leaf-c-abi',
            ClsList,
            Tags,
            case (Td =:= nil orelse Td =:= []) of
                true -> xa_tgt_lookup("aarch64-linux");
                false -> Td
            end
        ]),
        Plan = case al_truthy(HasStkP) of
            true -> Fplan;
            false -> nil
        end,
        Eps = xa_be_leaf_entry_params(Ps, Tags),
        Fixr = case al_truthy(HasStkP) of
            true -> xa_be_a64_leaf_fix_regs_cls(ClsList, Tags, nil);
            false -> xa_be_a64_leaf_fix_regs(Eps, 0, nil)
        end,
        Rc = case al_truthy(HasStkP) of
            true -> xa_be_leaf_cls_reg_counts(ClsList, 0, 0);
            false -> xa_be_leaf_count_regs(Ps, 0, 0)
        end,
        Rty = xa_be_leaf_clone_ret_ty(Lfn),
        MemP = xa_be_leaf_mem_ok_p(Lfn, Tags),
        R0 = xa_be_a64_leaf_u_clone_checked_ex(
            xa_be_a64_leaf_u_compile_plan(Lfn, Flbl, CSym, xa_be_a64_leaf_ra_tgt(), Plan),
            Flbl,
            CSym,
            Fixr,
            al_car(Rc),
            al_cdr(Rc),
            Rty,
            nil,
            MemP,
            nil,
            Wits
        ),
        R1 = case (R0 =:= nil orelse R0 =:= []) of
            true ->
                xa_be_a64_leaf_u_clone_checked_ex(
                    xa_be_a64_leaf_u_compile_plan(Lfn, Flbl, CSym, xa_be_a64_leaf_ra_tgt_cs(), Fplan),
                    Flbl,
                    CSym,
                    Fixr,
                    al_car(Rc),
                    al_cdr(Rc),
                    Rty,
                    true,
                    MemP,
                    true,
                    Wits
                );
            false -> R0
        end,
        R = case (R1 =:= nil orelse R1 =:= []) of
            true ->
                xa_be_a64_leaf_u_clone_checked_ex(
                    xa_be_a64_leaf_u_compile_plan(Lfn, Flbl, CSym, xa_be_a64_leaf_ra_tgt(), Fplan),
                    Flbl,
                    CSym,
                    Fixr,
                    al_car(Rc),
                    al_cdr(Rc),
                    Rty,
                    nil,
                    MemP,
                    true,
                    Wits
                );
            false -> R1
        end,
        case (R =:= nil orelse R =:= []) of
            true -> nil;
            false ->
                xa_be_a64_leaf_u_assemble(
                    CSym,
                    Ps,
                    R,
                    Tags,
                    case al_truthy(HasStkP) of
                        true -> ClsList;
                        false -> nil
                    end
                )
        end
end, case (is_list(U) andalso U =/= []) of true -> al_nth(3, U); false -> nil end).

%% Build the AArch64 descriptor, remap negative spills, verify caller-stack prefix rules, and check the final stream.
xa_be_a64_leaf_u_assemble(CSym, Ps, R, Tags, StkCls) ->
    Tier = al_at(R, 1),
    RawP = (Tier =:= 2),
    HasStkP = (not (StkCls =:= nil orelse StkCls =:= [])),
    Eps = xa_be_leaf_entry_params(Ps, Tags),
    Args = case al_truthy(HasStkP) of
        true -> xa_be_a64_leaf_arg_regs_cls(StkCls, nil);
        false -> xa_be_a64_leaf_arg_regs(Ps, 0, 0, nil)
    end,
    Cs = al_at(R, 2),
    Spill = al_at(R, 3),
    H = al_at(R, 4),
    Desc = xa_be_a64_leaf_mk_desc_ex(Cs, RawP, Args, Spill, HasStkP),
    CsBytes = al_wrap((16 * (al_wrap((xa_list_len(Cs) + 1)) bsr 1))),
    Ns = xa_list_len(xa_be_leaf_desc_saves(Desc)),
    Delta = al_wrap((H - al_wrap((CsBytes + al_wrap((8 * Ns)))))),
    Body0 = al_at(R, 0),
    Body1 = case (Spill > 0) of
        true -> xa_be_a64_leaf_remap_spills(Body0, Delta, nil);
        false -> Body0
    end,
    StkDesc = case al_truthy(HasStkP) of
        true ->
            xa_be_leaf_remap_stk_desc_body_ex(
                al_at(R, 5),
                Delta,
                Body0,
                "aarch64",
                16,
                case al_truthy(RawP) of
                    true -> xa_be_leaf_bail_lbl(CSym);
                    false -> nil
                end
            );
        false -> nil
    end,
    Flo = al_wrap((0 - xa_be_leaf_desc_n(Desc))),
    Fhi = al_wrap((0 - al_wrap((CsBytes + al_wrap((8 * Ns)))))),
    DivOk = case (al_len(R) > 6) of true -> al_at(R, 6); false -> nil end,
    StkOk = case (not al_truthy(HasStkP)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_be_leaf_desc_framed_p(Desc)) of
                true ->
                    case al_truthy(xa_be_leaf_stk_desc_matches_cls_p(StkDesc, StkCls, Tags)) of
                        true ->
                            xa_be_leaf_prefix_ok_ex2_p(
                                xa_air_list_to_vec(Body1),
                                "aarch64",
                                case al_truthy(RawP) of
                                    true -> xa_be_leaf_bail_lbl(CSym);
                                    false -> nil
                                end,
                                StkDesc,
                                Flo,
                                Fhi,
                                nil,
                                DivOk
                            );
                        false -> nil
                    end;
                false -> nil
            end
    end,
    Pack = case (not al_truthy(RawP)) of
        true -> nil;
        false -> case al_truthy(HasStkP) of
            true -> lists:reverse(xa_be_a64_leaf_tag_cls(StkCls, Tags, nil));
            false -> lists:reverse(xa_be_a64_leaf_tag_args(Eps, 0, nil))
        end
    end,
    Fast = xa_be_a64_leaf_fast_body(CSym, Body1, Desc, Tier, Pack),
    case (al_truthy(StkOk) andalso
        al_truthy(xa_be_leaf_desc_ok_p(Desc, Tier)) andalso
        al_truthy(xa_be_a64_leaf_final_ok_p(Fast, Desc, Tier, CSym)) andalso
        (al_wrap((0 - xa_be_leaf_desc_n(Desc))) >= -256)) of
        true -> al_vec(['leaf-clone', Fast, Desc, Tier, Tags, StkCls]);
        false -> nil
    end.

%% Three-symbol AArch64 leaf (Section 3.6): `c-sym` (acquire loads of the lifecycle globals and the per-tag entry
%% checks branching to `xa_lf_slow_<c-sym>` before touching any argument register; Tier 1 then packs), the fast body,
%% and the general trampoline relabelled `xa_lf_slow_<c-sym>`.
xa_be_a64_leaf_emit_tramp3(CSym, Params0, Cl, General) ->
    Tags = al_at(Cl, 4),
    StkCls = case (al_len(Cl) > 5) of
        true -> al_at(Cl, 5);
        false -> nil
    end,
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
    Chk = case (not (StkCls =:= nil orelse StkCls =:= [])) of
        true -> xa_be_a64_leaf_check_cls(StkCls, Tags, Slow, Guards);
        false -> xa_be_a64_leaf_check_args(Params, 0, Slow, Guards)
    end,
    Entry = case al_truthy(xa_be_leaf_desc_raw_p(al_at(Cl, 2))) of
        true -> Chk;
        false -> case (not (StkCls =:= nil orelse StkCls =:= [])) of
            true -> xa_be_a64_leaf_tag_cls(StkCls, Tags, Chk);
            false -> xa_be_a64_leaf_tag_args(Params, 0, Chk)
        end
    end,
    xa_rev_prepend(Entry, xa_append_fast(al_at(Cl, 1), al_cons([lbl, Slow], al_cdr(General)))).

%% Build the AArch64 `xa_lf_fast_<c-sym>` MIR body for a zero-copy crypto leaf (`rt-zc-sym`, `nparams` 4/6/12):
%% frameless 1-instruction tail branch for 4/6-arg hashes; canonical 96B framed stack-arg packer for 12-arg AEAD.
% local
xa_be_a64_leaf_zc_fast_body(CSym, RtZcSym, Nparams) ->
    case (Nparams =< 6) of
        true -> [[lbl, xa_be_leaf_fast_lbl(CSym)], [b, RtZcSym]];
        false ->
            D = xa_be_leaf_mk_desc("aarch64", "aapcs64", true, nil, nil, 96, nil),
            al_cons([lbl, xa_be_leaf_fast_lbl(CSym)], xa_append_fast(
    xa_be_a64_leaf_prologue(D),
    xa_append_fast(
        [
            ['stp-off', 0, 1, 31, 0],
            ['stp-off', 2, 3, 31, 2],
            ['stp-off', 4, 5, 31, 4],
            ['stp-off', 6, 7, 31, 6],
            ['ldp-off', 9, 10, 29, 2],
            ['ldp-off', 11, 12, 29, 4],
            ['stp-off', 9, 10, 31, 8],
            ['stp-off', 11, 12, 31, 10],
            ['mov-rr', 0, 31],
            [bl, RtZcSym]
        ],
        xa_be_a64_leaf_epilogue(D, [ret])
    )
))
    end.

%% Emit the 3-symbol TC-free AArch64 leaf trampoline (Linux/Android/Apple) for a zero-copy crypto forwarder export `d`,
%% or keep `general` unchanged when `d` does not match.
% local
xa_be_a64_leaf_zc_tramp_try(D, Flbl, Idx, General) ->
    M = xa_be_leaf_zc_crypto_match(D, Flbl, Idx),
    case (M =:= nil orelse M =:= []) of
        true -> General;
        false ->
            CSym = xa_ffi_exp_c_sym(D),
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
            Fast = xa_be_a64_leaf_zc_fast_body(CSym, al_car(M), al_cdr(M)),
            xa_rev_prepend(Guards, xa_append_fast(Fast, al_cons([lbl, Slow], al_cdr(General))))
    end.

%% Target-aware AArch64 leaf dispatcher (Wave 4A-3: passes td to `xa-be-a64-classify-args` for Apple packed slots).
xa_be_a64_leaf_tramp3_try_td(D, Flbl, Idx, General, Td) ->
    Ok = ((is_list(General) andalso General =/= []) andalso
        (al_car(General) =:= [lbl, xa_ffi_exp_c_sym(D)])),
    U = case ((is_list(General) andalso General =/= []) andalso
        (al_car(General) =:= [lbl, xa_ffi_exp_c_sym(D)])) of
        true -> xa_be_a64_leaf_u_try_td(D, Flbl, Idx, Td);
        false -> nil
    end,
    case (not (U =:= nil orelse U =:= [])) of
        true -> xa_be_a64_leaf_emit_tramp3(xa_ffi_exp_c_sym(D), xa_ffi_exp_params(D), U, General);
        false -> case al_truthy(Ok) of
            true -> xa_be_a64_leaf_zc_tramp_try(D, Flbl, Idx, General);
            false -> General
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

