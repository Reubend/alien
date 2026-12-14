% [Alien pure view (erlang) | 33 fns, 0 structs | 1 effectful]
-module(alien_mod).
-export([xa_dwa_word/2, xa_dwa_sext/2, xa_dwa_branch/4, xa_dwa_addsub_imm/1, xa_dwa_cls_branch/1, xa_dwa_cls_imm/1, xa_dwa_ldst_wb_p/2, xa_dwa_ldst_writes_x29_p/2, xa_dwa_fp_writes_gpr_p/1, xa_dwa_cls_ldst/1, xa_dwa_decode/3, xa_dwa_mark_call_brackets/4, xa_dwa_cs_reg_p/1, xa_dwa_pre_clean_p/4, xa_dwa_find_stp/1, xa_dwa_cs_slot_used_p/2, xa_dwa_cs_rec/5, xa_dwa_cs_store/6, xa_dwa_cs_walk/10, xa_dwa_cs_scan/5, xa_dwa_cs_mark/3, xa_dwa_ffi_find_pro/4, xa_dwa_ffi_gpr_p/1, xa_dwa_ffi_fpr_p/1, xa_dwa_ffi_scan_saves/8, xa_dwa_ffi_scan_loads/4, xa_dwa_ffi_emit_off/3, xa_dwa_ffi_emit_res/2, xa_dwa_ffi_emit_saves/3, xa_dwa_ffi_emit_loads/3, xa_dwa_ffi_fn_ops/3, xa_dwarf_a64_link/5, xa_compile_air_a64_elf_dbg/9]).

%% The 32-bit word at offset `i` of `s`.
xa_dwa_word(S, I) ->
    (al_at(S, I) bor (al_wrap((al_at(S, al_wrap((I + 1))) bsl 8)) bor (al_wrap((al_at(S, al_wrap((I + 2))) bsl 16)) bor al_wrap((al_at(S, al_wrap((I + 3))) bsl 24))))).

%% Sign-extend the low `n` bits of `v`.
xa_dwa_sext(V, N) ->
    M = al_wrap((1 bsl (al_wrap((N - 1)) band 63))),
    case ((V band M) =:= 0) of
        true -> V;
        false -> al_wrap((V - al_wrap((M bsl 1))))
    end.

%% Branch record of kind `k` whose `n`-bit word offset field starts at bit `lo` of `w`.
xa_dwa_branch(W, K, Lo, N) ->
    xa_dwc_pk(
        4,
        K,
        al_wrap((al_wrap((4 * xa_dwa_sext(((W bsr (Lo band 63)) band al_wrap((al_wrap((1 bsl (N band 63))) - 1))), N))) - 4))
    ).

%% Amount of an `add`/`sub` (immediate) word: imm12, shifted left 12 when bit 22 is set.
xa_dwa_addsub_imm(W) ->
    Imm = ((W bsr 10) band 4095),
    case ((W band 4194304) =:= 0) of
        true -> Imm;
        false -> al_wrap((Imm bsl 12))
    end.

%% Classify a branch, exception or system word, or nil when it is none of them.
xa_dwa_cls_branch(W) ->
    case ((W band 4227858432) =:= 335544320) of
        true -> xa_dwa_branch(W, 9, 0, 26);
        false -> case ((W band 4227858432) =:= 2483027968) of
            true -> xa_dwa_branch(W, 18, 0, 26);
            false -> case ((W band 4278190096) =:= 1409286144) of
                true -> xa_dwa_branch(W, 10, 5, 19);
                false -> case ((W band 2113929216) =:= 872415232) of
                    true -> xa_dwa_branch(W, 10, 5, 19);
                    false -> case ((W band 2113929216) =:= 905969664) of
                        true -> xa_dwa_branch(W, 10, 5, 14);
                        false -> case ((W band 4294966303) =:= 3592355840) of
                            true -> xa_dwc_pk(4, 11, 0);
                            false -> case ((W band 4294966303) =:= 3594452992) of
                                true -> xa_dwc_pk(4, 18, xa_dwc_no_target());
                                false -> case ((W band 4294966303) =:= 3596550144) of
                                    true -> xa_dwc_pk(4, 8, 0);
                                    false -> case ((W band 4292870175) =:= 3558866944) of
                                        true -> xa_dwc_pk(4, 12, 0);
                                        false -> case ((W bsr 16) =:= 0) of
                                            true -> xa_dwc_pk(4, 12, 0);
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

%% Classify an `add`/`sub` (immediate) or logical (immediate) word that may name sp: the tracked frame forms, any
%% other write to sp (kind 13) or to x29 (kind 14), or nil.
xa_dwa_cls_imm(W) ->
    Rd = (W band 31),
    case (W =:= 2432697341) of
        true -> xa_dwc_pk(4, 5, 0);
        false -> case (W =:= 2432697279) of
            true -> xa_dwc_pk(4, 6, 0);
            false -> case ((W band 4286579711) =:= 3506439167) of
                true -> xa_dwc_pk(4, 3, xa_dwa_addsub_imm(W));
                false -> case ((W band 4286579711) =:= 2432697343) of
                    true -> xa_dwc_pk(4, 4, xa_dwa_addsub_imm(W));
                    false -> case (((W band 520093696) =:= 285212672) andalso ((W band 536870912) =:= 0) andalso (Rd =:= 31)) of
                        true -> xa_dwc_pk(4, 13, 0);
                        false -> case (((W band 528482304) =:= 301989888) andalso
                            (not ((W band 1610612736) =:= 1610612736)) andalso
                            (Rd =:= 31)) of
                            true -> xa_dwc_pk(4, 13, 0);
                            false -> case (((W band 469762048) =:= 268435456) andalso (Rd =:= 29)) of
                                true -> xa_dwc_pk(4, 14, 0);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when load/store word `w` (paired when `pair`) writes back to its base register `Rn` (GPR, FP, or `ldraa!`).
xa_dwa_ldst_wb_p(W, Pair) ->
    case al_truthy(Pair) of
        true -> ((not ((W band 25165824) =:= 16777216)) andalso (not ((W band 25165824) =:= 0)));
        false ->
            ((((W band 989855744) =:= 939524096) andalso
                    ((W band 2097152) =:= 0) andalso
                    ((W band 1024) =:= 1024)) orelse
                ((W band 991955968) =:= 941624320))
    end.

%% True when AArch64 load/store word `w` (`pair` for paired forms) writes GPR `x29` (excludes FP/SIMD `V=1`
%% accesses, covers unsigned/signed single-reg loads, PC-relative literals, `ldraa`/`ldrab`, and exclusive/atomic ops).
xa_dwa_ldst_writes_x29_p(W, Pair) ->
    Rt = (W band 31),
    Rt2 = ((W bsr 10) band 31),
    Rs = ((W bsr 16) band 31),
    V = (not ((W band 67108864) =:= 0)),
    Load = (not ((W band 4194304) =:= 0)),
    case al_truthy(V) of
        true -> nil;
        false -> case al_truthy(Pair) of
            true -> case al_truthy(Load) of true -> ((Rt =:= 29) orelse (Rt2 =:= 29)); false -> nil end;
            false -> case ((W band 1056964608) =:= 134217728) of
                true -> case ((W band 10485760) =:= 10485760) of
                    true -> (Rs =:= 29);
                    false -> case ((W band 2157969408) =:= 2097152) of
                        true -> ((Rs band 30) =:= 28);
                        false -> case al_truthy(Load) of
                            true -> ((Rt =:= 29) orelse ((not ((W band 2097152) =:= 0)) andalso (Rt2 =:= 29)));
                            false -> (Rs =:= 29)
                        end
                    end
                end;
                false -> case (not (Rt =:= 29)) of
                    true -> nil;
                    false -> case ((W band 1006632960) =:= 939524096) of
                        true -> ((not ((W band 12582912) =:= 0)) orelse
                            ((W band 991955968) =:= 941621248) orelse
                            ((W band 991953920) =:= 941622272));
                        false -> case ((W band 1056964608) =:= 419430400) of
                            true -> (not ((W band 12582912) =:= 0));
                            false -> case ((W band 1006632960) =:= 402653184) of
                                true -> (not ((W bsr 30) =:= 3));
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when FP/SIMD data-processing word `w` writes a general register: FP-to-integer and FP-to-fixed-point
%% conversions, `fmov` to a general register, `fjcvtzs`, and Advanced SIMD `smov`/`umov` (all other forms write V regs).
xa_dwa_fp_writes_gpr_p(W) ->
    Opc = ((W bsr 16) band 7),
    case ((W band 1595997184) =:= 505413632) of
        true -> ((Opc < 2) orelse (Opc =:= 4) orelse (Opc =:= 5) orelse (Opc =:= 6));
        false -> case ((W band 1595932672) =:= 503316480) of
            true -> (Opc < 2);
            false -> (((W band 3219192832) =:= 234892288) orelse ((W band 3219192832) =:= 234896384))
        end
    end.

%% Classify a load/store word: the frame-record pair forms, simultaneous x29 + sp writes (kind 15), any load or
%% write-back into x29 (kind 14), any write-back to sp (kind 13), or nil (plain).
xa_dwa_cls_ldst(W) ->
    Rt = (W band 31),
    Rn = ((W bsr 5) band 31),
    Rt2 = ((W bsr 10) band 31),
    Rs = ((W bsr 16) band 31),
    case ((not (Rn =:= 31)) andalso
        (not (Rn =:= 29)) andalso
        (not (Rt =:= 29)) andalso
        (not (Rt2 =:= 29)) andalso
        (not ((Rs band 30) =:= 28))) of
        true -> nil;
        false ->
            Pair = ((W band 973078528) =:= 671088640),
            Wb = case ((Rn =:= 29) orelse (Rn =:= 31)) of
                true -> xa_dwa_ldst_wb_p(W, Pair);
                false -> nil
            end,
            WFp = case case (Rn =:= 29) of true -> Wb; false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case ((Rt =:= 29) orelse (Rt2 =:= 29) orelse ((Rs band 30) =:= 28)) of
                        true ->
                            xa_dwa_ldst_writes_x29_p(W, Pair);
                        false -> nil
                    end
            end,
            WSp = case (Rn =:= 31) of true -> Wb; false -> nil end,
            case ((W band 4290805759) =:= 2843769853) of
                true -> xa_dwc_pk(4, 19, al_wrap((-8 * xa_dwa_sext(((W bsr 15) band 127), 7))));
                false -> case ((W band 4290805759) =:= 2831186941) of
                    true -> xa_dwc_pk(4, 20, al_wrap((8 * xa_dwa_sext(((W bsr 15) band 127), 7))));
                    false -> case (al_truthy(WFp) andalso al_truthy(WSp)) of
                        true -> xa_dwc_pk(4, 15, 0);
                        false -> case al_truthy(WFp) of
                            true -> xa_dwc_pk(4, 14, 0);
                            false -> case al_truthy(WSp) of
                                true -> xa_dwc_pk(4, 13, 0);
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Decode the AArch64 instruction at offset `i` of `s` into a packed record (0 when it runs past `end`).
xa_dwa_decode(S, I, End) ->
    case (al_wrap((I + 4)) > End) of
        true -> 0;
        false ->
            W = xa_dwa_word(S, I),
            Op0 = ((W bsr 25) band 15),
            case ((Op0 band 14) =:= 10) of
                true -> B = xa_dwa_cls_branch(W),
                case (B =:= nil orelse B =:= []) of
                    true -> xa_dwc_pk(4, 0, 0);
                    false -> B
                end;
                false -> case ((Op0 band 14) =:= 8) of
                    true -> B_1 = xa_dwa_cls_imm(W),
                    case (B_1 =:= nil orelse B_1 =:= []) of
                        true -> xa_dwc_pk(4, 0, 0);
                        false -> B_1
                    end;
                    false -> case ((Op0 band 5) =:= 4) of
                        true -> B_2 = xa_dwa_cls_ldst(W),
                        case (B_2 =:= nil orelse B_2 =:= []) of
                            true -> xa_dwc_pk(4, 0, 0);
                            false -> B_2
                        end;
                        false -> case (((Op0 band 7) =:= 5) andalso ((W band 31) =:= 29)) of
                            true -> xa_dwc_pk(4, 14, 0);
                            false -> case (((Op0 band 7) =:= 7) andalso ((W band 31) =:= 29) andalso al_truthy(xa_dwa_fp_writes_gpr_p(W))) of
                                true -> xa_dwc_pk(4, 14, 0);
                                false -> case ((W bsr 16) =:= 0) of
                                    true -> xa_dwc_pk(4, 12, 0);
                                    false -> xa_dwc_pk(4, 0, 0)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Rewrite `ldp x29, x30, [sp], #16` (kind 20) to kind 22 when it immediately closes a straight-line
%% `stp x29, x30, [sp, #-16]!; bl <ext>; ldp x29, x30, [sp], #16` call bracket (such as `qs-chk`) with no internal
%% branch landing on the `bl` or `ldp`.
xa_dwa_mark_call_brackets(Evs, Fnlen, Tgts, Acc) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E0 = al_car(Evs),
            R1 = al_cdr(Evs),
            E1 = case (is_list(R1) andalso R1 =/= []) of
                true -> al_car(R1);
                false -> nil
            end,
            R2 = case (is_list(R1) andalso R1 =/= []) of
                true -> al_cdr(R1);
                false -> nil
            end,
            E2 = case (is_list(R2) andalso R2 =/= []) of
                true -> al_car(R2);
                false -> nil
            end,
            P0 = al_car(E0),
            Pk0 = al_cdr(E0),
            case ((is_list(E1) andalso E1 =/= []) andalso
                (is_list(E2) andalso E2 =/= []) andalso
                (xa_dwc_pk_kind(Pk0) =:= 19) andalso
                (xa_dwc_pk_arg(Pk0) =:= 16) andalso
                (al_car(E1) =:= al_wrap((P0 + 4))) andalso
                (xa_dwc_pk_kind(al_cdr(E1)) =:= 18) andalso
                (xa_dwc_ev_target(E1, Fnlen, true) < 0) andalso
                (not al_truthy(xa_dwc_cs_target_in_p(Tgts, al_wrap((P0 + 4))))) andalso
                (al_car(E2) =:= al_wrap((P0 + 8))) andalso
                (xa_dwc_pk_kind(al_cdr(E2)) =:= 20) andalso
                (xa_dwc_pk_arg(al_cdr(E2)) =:= 16) andalso
                (not al_truthy(xa_dwc_cs_target_in_p(Tgts, al_wrap((P0 + 8)))))) of
                true ->
                    xa_dwa_mark_call_brackets(
                        al_cdr(R2),
                        Fnlen,
                        Tgts,
                        [al_cons(al_car(E2), xa_dwc_pk(4, 22, 16)) | [E1 | al_cons(E0, Acc)]]
                    );
                false -> xa_dwa_mark_call_brackets(R1, Fnlen, Tgts, al_cons(E0, Acc))
            end
    end.

%% True for an AArch64 callee-saved GPR tracked in `.debug_frame` (x19..x28).
xa_dwa_cs_reg_p(R) ->
    ((R >= 19) andalso (R =< 28)).

%% True when every instruction in `[off, off + end)` leaves x19..x28 untouched and makes no calls (safe for
%% shrink-wrapped fast paths before `stp x29, x30, [sp, #-N]!`).
xa_dwa_pre_clean_p(S, Off, I, End) ->
    case (I >= End) of
        true -> true;
        false ->
            Eff = xa_dwl_effect_a64(xa_dwa_word(S, al_wrap((Off + I)))),
            K = al_car(Eff),
            case ((K =:= 3) orelse (K =:= 4)) of
                true -> nil;
                false -> case ((K =:= 1) andalso (not ((al_car(al_cdr(Eff)) band 536346624) =:= 0))) of
                    true -> nil;
                    false -> case ((K =:= 2) andalso al_truthy(xa_dwa_cs_reg_p(al_car(al_cdr(Eff))))) of
                        true -> nil;
                        false -> xa_dwa_pre_clean_p(S, Off, al_wrap((I + 4)), End)
                    end
                end
            end
    end.

%% First prologue `stp x29, x30, [sp, #-N]!` event in `evs` with positive 8-byte-aligned frame push `N`
%% (skipping closed `stp; bl; ldp` call brackets marked with kind 22), or nil.
xa_dwa_find_stp(Evs) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            Pk = al_cdr(al_car(Evs)),
            ((xa_dwc_pk_kind(Pk) =:= 19) andalso
                (xa_dwc_pk_arg(Pk) > 0) andalso
                ((xa_dwc_pk_arg(Pk) band 7) =:= 0))
        end) of
            true -> R1 = al_cdr(Evs),
            R2 = case (is_list(R1) andalso R1 =/= []) of
                true -> al_cdr(R1);
                false -> nil
            end,
            case ((is_list(R2) andalso R2 =/= []) andalso
                (xa_dwc_pk_kind(al_cdr(al_car(R2))) =:= 22) andalso
                (al_car(al_car(R2)) =:= al_wrap((al_car(al_car(Evs)) + 8)))) of
                true -> xa_dwa_find_stp(al_cdr(R2));
                false -> al_car(Evs)
            end;
            false -> xa_dwa_find_stp(al_cdr(Evs))
        end
    end.

%% True when CFA slot `slot` already holds a recorded callee-saved register in `acc`.
xa_dwa_cs_slot_used_p(Acc, Slot) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> nil;
        false -> case (al_cdr(al_car(Acc)) =:= Slot) of
            true -> true;
            false -> xa_dwa_cs_slot_used_p(al_cdr(Acc), Slot)
        end
    end.

%% Record `(r . slot)` into `#(seen acc last-p)` when `r` is an unseen, unmodified x19..x28 register at a positive
%% 8-aligned slot; returns `'clobber` if the store overwrites an already-recorded save slot.
xa_dwa_cs_rec(R, Slot, P, Dirty, St) ->
    case (St =:= clobber) of
        true -> clobber;
        false ->
            Seen = al_at(St, 0),
            Acc = al_at(St, 1),
            case al_truthy(xa_dwa_cs_slot_used_p(Acc, Slot)) of
                true -> clobber;
                false -> case (al_truthy(xa_dwa_cs_reg_p(R)) andalso
                    (Slot > 0) andalso
                    ((Slot band 7) =:= 0) andalso
                    ((Seen band al_wrap((1 bsl (R band 63)))) =:= 0) andalso
                    ((Dirty band al_wrap((1 bsl (R band 63)))) =:= 0)) of
                    true -> al_vec([(Seen bor al_wrap((1 bsl (R band 63)))), al_cons(al_cons(R, Slot), Acc), P]);
                    false -> St
                end
            end
    end.

%% Try to record callee-saved GPR stores from one non-writeback `[x29]` or `[sp]` GPR store `w` at offset `p`
%% (including mixed pairs such as `stp x1, x25, [x29, #-48]`), returning updated state, `'clobber`, or nil.
xa_dwa_cs_store(W, P, FpD, SpD, Dirty, St) ->
    Rt = (W band 31),
    Rt2 = ((W bsr 10) band 31),
    case ((FpD > 0) andalso ((W band 4290773984) =:= 2835350432)) of
        true -> Doff = al_wrap((8 * xa_dwa_sext(((W bsr 15) band 127), 7))),
        xa_dwa_cs_rec(
            Rt2,
            al_wrap((FpD - al_wrap((Doff + 8)))),
            P,
            Dirty,
            xa_dwa_cs_rec(Rt, al_wrap((FpD - Doff)), P, Dirty, St)
        );
        false -> case ((FpD > 0) andalso ((W band 4292874208) =:= 4160750496)) of
            true -> xa_dwa_cs_rec(Rt, al_wrap((FpD - xa_dwa_sext(((W bsr 12) band 511), 9))), P, Dirty, St);
            false -> case ((FpD > 0) andalso ((W band 4290773984) =:= 4177527712)) of
                true -> xa_dwa_cs_rec(Rt, al_wrap((FpD - al_wrap((8 * ((W bsr 10) band 4095))))), P, Dirty, St);
                false -> case ((SpD > 0) andalso ((W band 4290773984) =:= 2835350496)) of
                    true -> Doff_1 = al_wrap((8 * xa_dwa_sext(((W bsr 15) band 127), 7))),
                    xa_dwa_cs_rec(
                        Rt2,
                        al_wrap((SpD - al_wrap((Doff_1 + 8)))),
                        P,
                        Dirty,
                        xa_dwa_cs_rec(Rt, al_wrap((SpD - Doff_1)), P, Dirty, St)
                    );
                    false -> case ((SpD > 0) andalso ((W band 4290773984) =:= 4177527776)) of
                        true -> xa_dwa_cs_rec(Rt, al_wrap((SpD - al_wrap((8 * ((W bsr 10) band 4095))))), P, Dirty, St);
                        false -> case ((SpD > 0) andalso ((W band 4292874208) =:= 4160750560)) of
                            true -> xa_dwa_cs_rec(Rt, al_wrap((SpD - xa_dwa_sext(((W bsr 12) band 511), 9))), P, Dirty, St);
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Walk up to `left` straight-line prologue instructions from offset `p` collecting callee-saved x19..x28 slot saves,
%% tracking `dirty` (x19..x28 bits overwritten so far) and stopping at any branch, call, unknown op, or frame change.
xa_dwa_cs_walk(S, Off, Fnlen, P, FpD, SpD, Tgts, Left, Dirty, St) ->
    case ((P >= Fnlen) orelse (Left =< 0) orelse al_truthy(xa_dwc_cs_target_in_p(Tgts, P))) of
        true ->
            case al_null(al_at(St, 1)) of
                true -> nil;
                false -> al_cons(lists:reverse(al_at(St, 1)), al_at(St, 2))
            end;
        false ->
            W = xa_dwa_word(S, al_wrap((Off + P))),
            St1 = xa_dwa_cs_store(W, P, FpD, SpD, Dirty, St),
            case (St1 =:= clobber) of
                true -> nil;
                false -> case (not (St1 =:= nil orelse St1 =:= [])) of
                    true -> xa_dwa_cs_walk(S, Off, Fnlen, al_wrap((P + 4)), FpD, SpD, Tgts, al_wrap((Left - 1)), Dirty, St1);
                    false -> case ((W band 4286579711) =:= 3506439167) of
                        true -> xa_dwa_cs_walk(
                            S,
                            Off,
                            Fnlen,
                            al_wrap((P + 4)),
                            FpD,
                            case (SpD < 0) of
                                true -> -1;
                                false -> al_wrap((SpD + xa_dwa_addsub_imm(W)))
                            end,
                            Tgts,
                            al_wrap((Left - 1)),
                            Dirty,
                            St
                        );
                        false -> case ((W band 4286579711) =:= 2432697343) of
                            true -> Imm = xa_dwa_addsub_imm(W),
                            xa_dwa_cs_walk(
                                S,
                                Off,
                                Fnlen,
                                al_wrap((P + 4)),
                                FpD,
                                case (SpD < Imm) of
                                    true -> -1;
                                    false -> al_wrap((SpD - Imm))
                                end,
                                Tgts,
                                al_wrap((Left - 1)),
                                Dirty,
                                St
                            );
                            false -> case ((W band 4292871167) =:= 3407873023) of
                                true -> xa_dwa_cs_walk(S, Off, Fnlen, al_wrap((P + 4)), FpD, -1, Tgts, al_wrap((Left - 1)), Dirty, St);
                                false -> Pk = xa_dwa_decode(S, al_wrap((Off + P)), al_wrap((Off + Fnlen))),
                                Eff = case (xa_dwc_pk_kind(Pk) =:= 0) of
                                    true -> xa_dwl_effect_a64(W);
                                    false -> [4]
                                end,
                                Ek = al_car(Eff),
                                case ((Ek =:= 0) orelse (Ek =:= 3) orelse (Ek =:= 4)) of
                                    true ->
                                        case al_null(al_at(St, 1)) of
                                            true -> nil;
                                            false -> al_cons(lists:reverse(al_at(St, 1)), al_at(St, 2))
                                        end;
                                    false ->
                                        Wmask = case (Ek =:= 1) of
                                            true -> al_car(al_cdr(Eff));
                                            false -> xa_dwl_a64_bit(al_car(al_cdr(Eff)))
                                        end,
                                        case (not ((Wmask band 536870912) =:= 0)) of
                                            true ->
                                                case al_null(al_at(St, 1)) of
                                                    true -> nil;
                                                    false -> al_cons(lists:reverse(al_at(St, 1)), al_at(St, 2))
                                                end;
                                            false ->
                                                xa_dwa_cs_walk(
                                                    S,
                                                    Off,
                                                    Fnlen,
                                                    al_wrap((P + 4)),
                                                    FpD,
                                                    SpD,
                                                    Tgts,
                                                    al_wrap((Left - 1)),
                                                    (Dirty bor (Wmask band 536346624)),
                                                    St
                                                )
                                        end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Scan an AArch64 function `[off, off+fnlen)` for prologue callee-saved x19..x28 saves: `(saves . completing-offset)`
%% or nil when none exist or the prologue is unsafe.
xa_dwa_cs_scan(S, Off, Fnlen, Evs, Tgts) ->
    Stp = xa_dwa_find_stp(Evs),
    case (Stp =:= nil orelse Stp =:= []) of
        true -> nil;
        false ->
            P0 = al_car(Stp),
            N = xa_dwc_pk_arg(al_cdr(Stp)),
            case (not al_truthy(xa_dwa_pre_clean_p(S, Off, 0, P0))) of
                true -> nil;
                false ->
                    P1 = al_wrap((P0 + 4)),
                    HasFp = ((P1 < Fnlen) andalso
                        (not al_truthy(xa_dwc_cs_target_in_p(Tgts, P1))) andalso
                        (xa_dwa_word(S, al_wrap((Off + P1))) =:= 2432697341)),
                    xa_dwa_cs_walk(
                        S,
                        Off,
                        Fnlen,
                        case al_truthy(HasFp) of
                            true -> al_wrap((P0 + 8));
                            false -> P1
                        end,
                        case al_truthy(HasFp) of
                            true -> N;
                            false -> -1
                        end,
                        N,
                        Tgts,
                        48,
                        0,
                        al_vec([0, nil, -1])
                    )
            end
    end.

%% Insert the synthetic kind-21 event at offset `p` (completing the AArch64 callee-saved set) in ascending offset order.
xa_dwa_cs_mark(Evs, P, Acc) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> lists:reverse(al_cons(al_cons(P, xa_dwc_pk(4, 21, 0)), Acc));
        false -> case (al_car(al_car(Evs)) =:= P) of
            true -> xa_obj_wasm_bs(al_cons(al_cons(P, xa_dwc_pk(4, 21, 0)), Acc), al_cdr(Evs));
            false -> case (al_car(al_car(Evs)) > P) of
                true -> xa_obj_wasm_bs(al_cons(al_cons(P, xa_dwc_pk(4, 21, 0)), Acc), Evs);
                false -> xa_dwa_cs_mark(al_cdr(Evs), P, al_cons(al_car(Evs), Acc))
            end
        end
    end.

%% Scan AArch64 `[off + p, off + fnlen)` for the C-ABI trampoline prologue `sub sp, sp, #frame_sz` (`frame_sz >= 416`)
%% followed by sequential `stp`/`str` saves of x29, x30, x19..x28 and d8..d15. Returns `#(p frame-sz saves)` or nil.
xa_dwa_ffi_find_pro(S, Off, Fnlen, P) ->
    case (al_wrap((P + 44)) > Fnlen) of
        true -> nil;
        false ->
            W = xa_dwa_word(S, al_wrap((Off + P))),
            case ((W band 4286579711) =:= 3506439167) of
                true ->
                    Fsz = xa_dwa_addsub_imm(W),
                    case ((Fsz >= 416) andalso ((Fsz band 15) =:= 0)) of
                        true ->
                            Sv = xa_dwa_ffi_scan_saves(S, Off, Fnlen, al_wrap((P + 4)), Fsz, 0, 0, nil),
                            case (not (Sv =:= nil orelse Sv =:= [])) of
                                true -> al_vec([P, Fsz, Sv]);
                                false -> xa_dwa_ffi_find_pro(S, Off, Fnlen, al_wrap((P + 4)))
                            end;
                        false -> xa_dwa_ffi_find_pro(S, Off, Fnlen, al_wrap((P + 4)))
                    end;
                false -> xa_dwa_ffi_find_pro(S, Off, Fnlen, al_wrap((P + 4)))
            end
    end.

%% True when `r` is a C callee-saved AArch64 GPR (`x19..x28`, `x29`, `x30`).
xa_dwa_ffi_gpr_p(R) ->
    ((R >= 19) andalso (R =< 30)).

%% True when `r` is a C callee-saved AArch64 FPR (`d8..d15`).
xa_dwa_ffi_fpr_p(R) ->
    ((R >= 8) andalso (R =< 15)).

%% Collect sequential 64-bit `stp`/`str` saves of C callee-saved regs (`x19..x30`, `d8..d15`) into `[sp, #off]`.
%% Returns ascending `(after-off . (dwreg . cfa-slot))` list once all 12 GPRs and 8 FPRs are seen, else nil.
xa_dwa_ffi_scan_saves(S, Off, Fnlen, P, Fsz, Gmask, Fmask, Acc) ->
    case ((Gmask =:= 4095) andalso (Fmask =:= 255)) of
        true -> lists:reverse(Acc);
        false -> case (al_wrap((P + 4)) >= Fnlen) of
            true -> nil;
            false -> W = xa_dwa_word(S, al_wrap((Off + P))),
            Hi = (W band 4290773984),
            Rt = (W band 31),
            Rt2 = ((W bsr 10) band 31),
            P1 = al_wrap((P + 4)),
            case ((Hi =:= 2835350496) andalso
                al_truthy(xa_dwa_ffi_gpr_p(Rt)) andalso
                al_truthy(xa_dwa_ffi_gpr_p(Rt2))) of
                true -> So = al_wrap((8 * xa_dwa_sext(((W bsr 15) band 127), 7))),
                S1 = al_wrap((Fsz - So)),
                S2 = al_wrap((Fsz - al_wrap((So + 8)))),
                case ((So >= 0) andalso (S2 > 0) andalso ((S1 band 7) =:= 0)) of
                    true ->
                        xa_dwa_ffi_scan_saves(
                            S,
                            Off,
                            Fnlen,
                            P1,
                            Fsz,
                            (Gmask bor (al_wrap((1 bsl (al_wrap((Rt - 19)) band 63))) bor al_wrap((1 bsl (al_wrap((Rt2 - 19)) band 63))))),
                            Fmask,
                            [[P1 | al_cons(Rt2, S2)] | al_cons([P1 | al_cons(Rt, S1)], Acc)]
                        );
                    false -> nil
                end;
                false -> case ((Hi =:= 1828717536) andalso
                    al_truthy(xa_dwa_ffi_fpr_p(Rt)) andalso
                    al_truthy(xa_dwa_ffi_fpr_p(Rt2))) of
                    true -> So_1 = al_wrap((8 * xa_dwa_sext(((W bsr 15) band 127), 7))),
                    S1_1 = al_wrap((Fsz - So_1)),
                    S2_1 = al_wrap((Fsz - al_wrap((So_1 + 8)))),
                    case ((So_1 >= 0) andalso (S2_1 > 0) andalso ((S1_1 band 7) =:= 0)) of
                        true ->
                            xa_dwa_ffi_scan_saves(
                                S,
                                Off,
                                Fnlen,
                                P1,
                                Fsz,
                                Gmask,
                                (Fmask bor (al_wrap((1 bsl (al_wrap((Rt - 8)) band 63))) bor al_wrap((1 bsl (al_wrap((Rt2 - 8)) band 63))))),
                                [[P1 | al_cons(al_wrap((64 + Rt2)), S2_1)] | al_cons([P1 | al_cons(al_wrap((64 + Rt)), S1_1)], Acc)]
                            );
                        false -> nil
                    end;
                    false -> case ((Hi =:= 4177527776) andalso al_truthy(xa_dwa_ffi_gpr_p(Rt))) of
                        true -> Slot = al_wrap((Fsz - al_wrap((8 * ((W bsr 10) band 4095))))),
                        case ((Slot > 0) andalso ((Slot band 7) =:= 0)) of
                            true ->
                                xa_dwa_ffi_scan_saves(
                                    S,
                                    Off,
                                    Fnlen,
                                    P1,
                                    Fsz,
                                    (Gmask bor al_wrap((1 bsl (al_wrap((Rt - 19)) band 63)))),
                                    Fmask,
                                    al_cons([P1 | al_cons(Rt, Slot)], Acc)
                                );
                            false -> nil
                        end;
                        false -> case ((Hi =:= 4244636640) andalso al_truthy(xa_dwa_ffi_fpr_p(Rt))) of
                            true -> Slot_1 = al_wrap((Fsz - al_wrap((8 * ((W bsr 10) band 4095))))),
                            case ((Slot_1 > 0) andalso ((Slot_1 band 7) =:= 0)) of
                                true ->
                                    xa_dwa_ffi_scan_saves(
                                        S,
                                        Off,
                                        Fnlen,
                                        P1,
                                        Fsz,
                                        Gmask,
                                        (Fmask bor al_wrap((1 bsl (al_wrap((Rt - 8)) band 63)))),
                                        al_cons([P1 | al_cons(al_wrap((64 + Rt)), Slot_1)], Acc)
                                    );
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Scan backward from `p` (just before `add sp, sp, #fsz; ret`) for sequential `ldp`/`ldr` restores from `[sp, #off]`.
%% Returns ascending `(after-off . dwreg)` list or nil.
xa_dwa_ffi_scan_loads(S, Off, P, Acc) ->
    case (P < 0) of
        true -> Acc;
        false ->
            W = xa_dwa_word(S, al_wrap((Off + P))),
            Hi = (W band 4290773984),
            Rt = (W band 31),
            Rt2 = ((W bsr 10) band 31),
            P1 = al_wrap((P + 4)),
            case ((Hi =:= 2839544800) andalso
                al_truthy(xa_dwa_ffi_gpr_p(Rt)) andalso
                al_truthy(xa_dwa_ffi_gpr_p(Rt2))) of
                true -> xa_dwa_ffi_scan_loads(S, Off, al_wrap((P - 4)), [al_cons(P1, Rt) | al_cons(al_cons(P1, Rt2), Acc)]);
                false -> case ((Hi =:= 1832911840) andalso
                    al_truthy(xa_dwa_ffi_fpr_p(Rt)) andalso
                    al_truthy(xa_dwa_ffi_fpr_p(Rt2))) of
                    true -> xa_dwa_ffi_scan_loads(
                        S,
                        Off,
                        al_wrap((P - 4)),
                        [al_cons(P1, al_wrap((64 + Rt))) | al_cons(al_cons(P1, al_wrap((64 + Rt2))), Acc)]
                    );
                    false -> case ((Hi =:= 4181722080) andalso al_truthy(xa_dwa_ffi_gpr_p(Rt))) of
                        true -> xa_dwa_ffi_scan_loads(S, Off, al_wrap((P - 4)), al_cons(al_cons(P1, Rt), Acc));
                        false -> case ((Hi =:= 4248830944) andalso al_truthy(xa_dwa_ffi_fpr_p(Rt))) of
                            true -> xa_dwa_ffi_scan_loads(S, Off, al_wrap((P - 4)), al_cons(al_cons(P1, al_wrap((64 + Rt))), Acc));
                            false -> Acc
                        end
                    end
                end
            end
    end.

%% Emit `DW_CFA_offset` (reg < 64) or `DW_CFA_offset_extended` (reg >= 64) onto reversed `ops`.
xa_dwa_ffi_emit_off(R, Slot, Ops) ->
    F = al_wrap(al_div(Slot, 8)),
    case (R < 64) of
        true -> xa_dwc_uleb(F, al_cons((128 bor R), Ops));
        false -> xa_dwc_uleb(F, xa_dwc_uleb(R, al_cons(5, Ops)))
    end.

%% Emit `DW_CFA_restore` (reg < 64) or `DW_CFA_restore_extended` (reg >= 64) onto reversed `ops`.
xa_dwa_ffi_emit_res(R, Ops) ->
    case (R < 64) of
        true -> al_cons((192 bor R), Ops);
        false -> xa_dwc_uleb(R, al_cons(6, Ops))
    end.

%% Emit save rows `(off . (dwreg . slot))` onto `(loc . ops)`.
xa_dwa_ffi_emit_saves(Saves, Loc, Ops) ->
    case (Saves =:= nil orelse Saves =:= []) of
        true -> al_cons(Loc, Ops);
        false ->
            Sv = al_car(Saves),
            P = al_car(Sv),
            Ops1 = xa_dwa_ffi_emit_off(
                al_car(al_cdr(Sv)),
                al_cdr(al_cdr(Sv)),
                xa_dwc_emit_advance((al_wrap((P - Loc)) bsr 2), Ops)
            ),
            xa_dwa_ffi_emit_saves(al_cdr(Saves), P, Ops1)
    end.

%% Emit restore rows `(off . dwreg)` onto `(loc . ops)`.
xa_dwa_ffi_emit_loads(Loads, Loc, Ops) ->
    case (Loads =:= nil orelse Loads =:= []) of
        true -> al_cons(Loc, Ops);
        false ->
            Ld = al_car(Loads),
            P = al_car(Ld),
            Ops1 = xa_dwa_ffi_emit_res(al_cdr(Ld), xa_dwc_emit_advance((al_wrap((P - Loc)) bsr 2), Ops)),
            xa_dwa_ffi_emit_loads(al_cdr(Loads), P, Ops1)
    end.

%% Reversed CFI instructions for an AArch64 `export-c` / `ffi-callback` wrapper `[off, off+fnlen)`, or nil if not one.
xa_dwa_ffi_fn_ops(S, Off, Fnlen) ->
    case ((Fnlen < 96) orelse (not ((Fnlen band 3) =:= 0))) of
        true -> nil;
        false ->
            Pro = xa_dwa_ffi_find_pro(S, Off, Fnlen, 0),
            case (Pro =:= nil orelse Pro =:= []) of
                true -> nil;
                false ->
                    P0 = al_at(Pro, 0),
                    Fsz = al_at(Pro, 1),
                    Saves = al_at(Pro, 2),
                    AddP = al_wrap((Fnlen - 8)),
                    WAdd = xa_dwa_word(S, al_wrap((Off + AddP))),
                    WRet = xa_dwa_word(S, al_wrap((Off + al_wrap((Fnlen - 4))))),
                    EpiOk = ((WRet =:= 3596551104) andalso
                        ((WAdd band 4286579711) =:= 2432697343) andalso
                        (xa_dwa_addsub_imm(WAdd) =:= Fsz)),
                    Loads = case al_truthy(EpiOk) of
                        true -> xa_dwa_ffi_scan_loads(S, Off, al_wrap((AddP - 4)), nil);
                        false -> nil
                    end,
                    case (Loads =:= nil orelse Loads =:= []) of
                        true -> nil;
                        false ->
                            P1 = al_wrap((P0 + 4)),
                            O0 = xa_dwc_uleb(Fsz, al_cons(14, xa_dwc_emit_advance((P1 bsr 2), nil))),
                            R1 = xa_dwa_ffi_emit_saves(Saves, P1, O0),
                            PEnd = al_wrap((AddP + 4)),
                            case (al_car(al_car(Loads)) < al_car(R1)) of
                                true -> nil;
                                false ->
                                    R2 = xa_dwa_ffi_emit_loads(Loads, al_car(R1), al_cdr(R1)),
                                    case (PEnd < al_car(R2)) of
                                        true -> nil;
                                        false -> xa_dwc_uleb(0, al_cons(14, xa_dwc_emit_advance((al_wrap((PEnd - al_car(R2))) bsr 2), al_cdr(R2))))
                                    end
                            end
                    end
            end
    end.

%% Final link of every AArch64 static ELF: an ordinary build gets `xa-be-a64-link-runtime-packed` unchanged; a module
%% flagged `:dbg` gets `#(xa-dwarf-capture parts funs ftypes dbg-ctx)` instead, matching the x86-64 finisher's shape.
xa_dwarf_a64_link(Cmod, CodeChunks, RtData, Udata, JitNoteP) ->
    case al_null(xa_cmod_xcmdbg(Cmod)) of
        true -> xa_be_a64_link_runtime_packed(CodeChunks, RtData, Udata, JitNoteP);
        false ->
            al_vec([
                'xa-dwarf-capture',
                xa_be_a64_link_runtime_parts(CodeChunks, RtData, Udata, JitNoteP),
                xa_cmod_xcmfuns(Cmod),
                begin
                    Tt = xa_cmod_typtbl(Cmod),
                    case (is_list(Tt) andalso Tt =/= []) of
                        true -> al_car(Tt);
                        false -> nil
                    end
                end,
                xa_cmod_xcmdbg(Cmod)
            ])
    end.

%% `-g` twin of `xa-compile-air-a64-to-elf-full-prof`: compiles exactly as it does with the module flagged `:dbg`, then
%% appends DWARF 4 debug info, statement lines, formal parameters, AArch64 CFI (including callee-saved x19..x28) and a
%% symbol table to the unchanged image (`dbg` as for `xa-compile-air-m4b-elf-dbg`). Returns the finished ELF bytes.
% !caps: (!jit !io !fs-ro !try)
xa_compile_air_a64_elf_dbg(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn, Dbg) ->
    Cmod0 = xa_be_a64_cmod_with_dotprod(
        xa_be_a64_cmod_with_lse(
            xa_air_prep_cmod_opts(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn, true),
            xa_be_a64_cli_lse_p()
        ),
        xa_be_a64_cli_dotprod_p()
    ),
    Cap = xa_be_a64_build_elf_from_cmod(xa_cmod_upd(Cmod0, ':dbg', xa_dws_ctx(al_nth(1, Dbg))), Prof),
    case ((is_tuple(Cap) andalso element(1, Cap) =:= al_vec) andalso
        (al_at(Cap, 0) =:= 'xa-dwarf-capture')) of
        true -> xa_dwarf_elf_from_capture(Cap, Dbg, true);
        false -> error("-g: internal error: the AArch64 pipeline dropped the debug-info request")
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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

