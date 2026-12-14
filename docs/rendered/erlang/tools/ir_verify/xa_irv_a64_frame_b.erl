% [Alien pure view (erlang) | 151 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xav_a64_step_post/4, xav_a64_hdlv_post/3, xav_a64_hdlv_merge/2, xav_a64_refine_branch_mv/5, xav_a64_sa_ind_store_err/6, xav_a64_sa_find_movz/4, xav_a64_sa_bl_wr_reg/4, xav_a64_merge_disc_keep/5, xav_a64_disc_match_dr/3, xav_a64_csel_disc_consts/5, xav_a64_build_sa_ret/6, xav_a64_call_sa_pack/3, xav_a64_gc_air_gfp_fixret/1, xav_a64_gc_r14_verify_mod/4]).

%% Post-step hook of the AArch64 step (xav-a64-step-inst) on its post-state `nst`: a dead scratch spill
%% (xav-a64-dead-spill-p) marks its stack word (eslots bit 4), a call-clobbered-dead own-stack spill marks
%% its stack word (eslots bit 8), and handler/call MV delivery facts advance (xav-a64-hdlv-post). A call leaves x16/x17
%% as dead scratch and, when `mv-en` holds and `[x28 + 224]` was clean before the call (`flags` bit 4), seeds `hdlv`
%% `DLV` + `FRESH` for any dead `x1..x7` lanes so a verified multi-value receive cascade can revive them.
% -spec xav_a64_step_post(list(), list(), list(), boolean()) -> list().
xav_a64_step_post(Ins, St, Nst, MvEn) ->
    Op = al_car(Ins),
    case ((al_at(St, 31) =:= 0) andalso
        (not al_truthy(case Op of
            AlCase_1 when AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= 'stp-pre'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-x' -> true;
            _ -> nil
        end))) of
        true -> Nst;
        false ->
            N0 = case (al_at(St, 33) =:= 0) of
                true -> Nst;
                false -> case al_truthy(xav_a64_cd_stp_pre_p(Ins)) of
                    true -> xav_a64_mark_cd_stp(Ins, St, Nst);
                    false -> case al_truthy(xav_a64_cd_own_spill_p(Ins, St)) of
                        true -> xav_a64_mark_cd_own(Ins, St, Nst);
                        false -> Nst
                    end
                end
            end,
            N1 = case al_truthy(xav_a64_dead_spill_p(Ins, St)) of
                true ->
                    {values, _S, Boff} = xav_a64_stk_base_off(xav_i2(Ins), St),
                    W = al_wrap((Boff + xav_i3(Ins))),
                    al_put(N0, 23, al_put(al_at(N0, 23), W, (al_map_get_or(al_at(N0, 23), W, 0) bor 4)));
                false -> N0
            end,
            N2 = xav_a64_hdlv_post(Ins, St, N1),
            case ((Op =:= bl) orelse (Op =:= blr)) of
                true ->
                    Cd7 = case (al_truthy(MvEn) andalso (not ((al_at(St, 20) band 16) =:= 0))) of
                        true -> (al_at(N2, 33) band 254);
                        false -> 0
                    end,
                    H0 = (al_at(N2, 31) bor xav_a64_dead_bits(196608)),
                    H1 = case (Cd7 =:= 0) of
                        true -> H0;
                        false -> ((Cd7 bor 256) bor (H0 band (2251799813685247 bxor -1)))
                    end,
                    al_put(al_put(N2, 16, (al_at(N2, 16) bor 196608)), 31, H1);
                false -> N2
            end
    end.

%% Handler delivery facts (state slot 31, `hdlv`), set at a catch-handler entry (xav-a64-hdl-hdlv) or after a cleared
%% multi-value call (xav-a64-step-post) and only weakened afterwards: bits 1..7 (DLV) the dead lanes x1..x7 still as
%% left; 256 (FRESH) the multi-value count [x28 + 216] and marker [x28 + 224] unchanged; 512 (MKOK) the entry marker
%% proven equal to x29 on this path; 1024 (EQM) the flags hold `entry marker == x29`; 2048 (GTV) the flags satisfy
%% `gt` only when the entry marker equals x29 and the entry count exceeds J (bits 12..14); bits 15..32 x0..x17 holding
%% the entry marker; bits 33..50 x0..x17 holding the entry count; bits 51..58 the dead scratch registers
%% (xav-a64-dead-m, xav-a64-hdlv-dead).
% -spec xav_a64_hdlv_post(list(), list(), list()) -> list().
xav_a64_hdlv_post(Ins, St, Nst) ->
    H = al_at(St, 31),
    case ((H =:= 0) andalso (not (al_car(Ins) =:= 'ldr-x')) andalso (not (al_car(Ins) =:= 'ldur-x'))) of
        true -> Nst;
        false ->
            Hl = case (al_truthy(al_at(Nst, 1)) andalso
                al_truthy(al_at(Nst, 2)) andalso
                (al_at(St, 3) =:= al_at(Nst, 3))) of
                true -> (H band 2251799813685247);
                false -> 0
            end,
            N2 = al_put(Nst, 31, (case (Hl =:= 0) of
    true -> 0;
    false -> xav_a64_hdlv_next(Ins, St, Hl)
end bor xav_a64_hdlv_dead(Ins, St, H))),
            case ((not (Hl =:= 0)) andalso al_truthy(xav_a64_hdlv_revive_p(Ins, St, Hl))) of
                true ->
                    D = xav_i1(Ins),
                    Clr = (xav_bit(xav_i1(Ins)) bxor 2147483647),
                    al_put(al_put(al_put(N2, 16, (al_at(N2, 16) band Clr)), 33, (al_at(N2, 33) band Clr)), 22, case al_truthy(xav_a64_elig_reg_p(xav_i3(Ins), al_at(St, 22))) of
    true -> (al_at(N2, 22) bor xav_bit(D));
    false -> al_at(N2, 22)
end);
                false -> N2
            end
    end.

%% Dead scratch bits (hdlv 51..58) after `ins` from facts `h`: a write retires its registers, while a copy of a dead
%% register or a whole-word reload of a marked dead stack word (eslots bit 4) at or above sp into x8 or x11..x17 makes
%% the destination dead (a stale word below sp keeps its mark but grants no spill permission).
% local
% -spec xav_a64_hdlv_dead(list(), list(), integer()) -> integer().
xav_a64_hdlv_dead(Ins, St, H) ->
    Op = al_car(Ins),
    Dm = xav_a64_dead_m(H),
    D = (Dm band (xav_a64_gpr_write_mask(Ins) bxor -1)),
    Rd = case (((Op =:= 'ldr-x') orelse (Op =:= 'ldur-x') orelse (Op =:= 'mov-rr')) andalso
        al_truthy(fixnump(xav_i1(Ins)))) of
        true -> xav_i1(Ins);
        false -> -1
    end,
    xav_a64_dead_bits(
        case (not ((Rd >= 0) andalso (Rd < 18) andalso al_truthy(fixnump(xav_i2(Ins))))) of
            true -> D;
            false -> case (Op =:= 'mov-rr') of
                true -> case ((xav_i2(Ins) < 18) andalso (not ((Dm band xav_bit(xav_i2(Ins))) =:= 0))) of
                    true -> (D bor xav_bit(Rd));
                    false -> D
                end;
                false -> case (not al_truthy(fixnump(xav_i3(Ins)))) of
                    true -> D;
                    false -> {values, IsStk, Boff} = xav_a64_stk_base_off(xav_i2(Ins), St),
                    W = al_wrap((Boff + xav_i3(Ins))),
                    case (al_truthy(IsStk) andalso
                        (W >= al_at(St, 0)) andalso
                        ((al_map_get_or(al_at(St, 23), W, 0) band 4) =:= 4)) of
                        true -> (D bor xav_bit(Rd));
                        false -> D
                    end
                end
            end
        end
    ).

%% Handler delivery facts of a CFG join of states `a` and `b` (xav-a64-st-merge): the lane, count and flag facts hold
%% only when they hold on both edges (AND), and a register stays dead scratch when it is an unknown-offset pointer on an
%% edge and, on each edge, either dead scratch or no frame, stack, TC or catch pointer at all.
% -spec xav_a64_hdlv_merge(list(), list()) -> integer().
xav_a64_hdlv_merge(A, B) ->
    Ha = al_at(A, 31),
    Hb = al_at(B, 31),
    (((Ha band Hb) band 2251799813685247) bor xav_a64_dead_bits(((al_at(A, 16) bor al_at(B, 16)) band ((xav_a64_dead_m(Ha) bor (xav_a64_all_ptr_mask(A) bxor -1)) band (xav_a64_dead_m(Hb) bor (xav_a64_all_ptr_mask(B) bxor -1)))))).

%% True when `ins` is the receive's `csel d k s "gt"` reviving dead lane k (1..7, still in DLV of `h`) into d: the flags
%% satisfy `gt` only when the entry marker equals x29 and the entry count exceeds J >= k (GTV), so a selected x_k holds
%% a delivered value, and s (the tagged nil selected otherwise) holds no pointer, static address or dead lane.
% local
% -spec xav_a64_hdlv_revive_p(list(), list(), integer()) -> boolean().
xav_a64_hdlv_revive_p(Ins, St, H) ->
    case (al_car(Ins) =:= csel) of
        true ->
            case (xav_i4(Ins) =:= "gt") of
                true ->
                    case (not ((H band 2048) =:= 0)) of
                        true ->
                            begin
                                D = xav_i1(Ins),
                                K = xav_i2(Ins),
                                S = xav_i3(Ins),
                                case al_truthy(fixnump(D)) of
                                    true ->
                                        case (D >= 0) of
                                            true ->
                                                case (D < 31) of
                                                    true ->
                                                        case al_truthy(fixnump(K)) of
                                                            true ->
                                                                case (K >= 1) of
                                                                    true ->
                                                                        case (K =< ((H bsr 12) band 7)) of
                                                                            true ->
                                                                                case (not ((H band xav_bit(K)) =:= 0)) of
                                                                                    true ->
                                                                                        case al_truthy(fixnump(S)) of
                                                                                            true ->
                                                                                                ((S >= 0) andalso
                                                                                                    (S < 31) andalso
                                                                                                    (((xav_a64_all_ptr_mask(St) bor (al_at(St, 25) bor al_at(St, 33))) band xav_bit(S)) =:= 0));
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
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Handler delivery facts after `ins` from state `st` with facts `h` (xav-a64-hdlv-post): a call ends them; a write
%% retires the lanes and the marker/count registers it overwrites; a store overlapping TC [216, 232) ends FRESH; a load of
%% the marker or count while FRESH records its register (xav-a64-hdlv-loads); the flag facts follow xav-a64-hdlv-flags.
% local
% -spec xav_a64_hdlv_next(list(), list(), integer()) -> integer().
xav_a64_hdlv_next(Ins, St, H) ->
    Wm = xav_a64_gpr_write_mask(Ins),
    Dlv = (H band (254 band (Wm bxor 2147483647))),
    Keep = ((Wm bxor 2147483647) band 262143),
    Fresh = (not ((H band 256) =:= 0)),
    case ((Dlv =:= 0) orelse (al_car(Ins) =:= bl) orelse (al_car(Ins) =:= blr)) of
        true -> 0;
        false ->
            {values, Mr, Cr} = xav_a64_hdlv_loads(Ins, St, Fresh, ((H bsr 15) band Keep), ((H bsr 33) band Keep)),
            (Dlv bor (case (al_truthy(Fresh) andalso (not al_truthy(xav_a64_hdlv_mv_store_p(Ins, St)))) of
    true -> 256;
    false -> 0
end bor ((H band 512) bor (xav_a64_hdlv_flags(Ins, St, H) bor (al_wrap((Mr bsl 15)) bor al_wrap((Cr bsl 33)))))))
    end.

%% True when store `ins` may write the multi-value count or marker (TC bytes [216, 232) through x28 or a TC pointer).
% local
% -spec xav_a64_hdlv_mv_store_p(list(), list()) -> boolean().
xav_a64_hdlv_mv_store_p(Ins, St) ->
    {values, IsSt, Base, Lo, Hi} = xav_a64_store_span(Ins),
    case al_truthy(IsSt) of
        true ->
            begin
                {values, IsTc, Toff} = xav_a64_tc_base_off(Base, al_at(St, 14)),
                case al_truthy(IsTc) of
                    true ->
                        ((al_wrap((Toff + Lo)) < 232) andalso (al_wrap((Toff + Hi)) > 216));
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Entry marker / count registers `(mr cr)` (x0..x17 masks, written registers already retired) after `ins`: while FRESH
%% a qword load of the marker [x28 + 224] or the count [x28 + 216] (ldr-x, ldur-x, or either half of an ldp-off with two
%% distinct destinations, through x28 or an exact TC pointer) records its destination.
% local
% -spec xav_a64_hdlv_loads(list(), list(), any(), integer(), integer()) -> {integer(), integer()}.
xav_a64_hdlv_loads(Ins, St, Fresh, Mr, Cr) ->
    Op = al_car(Ins),
    case (not (al_truthy(Fresh) andalso
        ((Op =:= 'ldr-x') orelse
            (Op =:= 'ldur-x') orelse
            ((Op =:= 'ldp-off') andalso (not (xav_i1(Ins) =:= xav_i2(Ins))))))) of
        true -> {values, Mr, Cr};
        false ->
            {values, IsTc, Toff} = xav_a64_tc_base_off(
                case (Op =:= 'ldp-off') of
                    true -> xav_i3(Ins);
                    false -> xav_i2(Ins)
                end,
                al_at(St, 14)
            ),
            case (not al_truthy(IsTc)) of
                true -> {values, Mr, Cr};
                false ->
                    T0 = al_wrap((Toff + case (Op =:= 'ldp-off') of
    true -> al_wrap((8 * xav_i4(Ins)));
    false -> xav_i3(Ins)
end)),
                    B1 = case (xav_i1(Ins) < 18) of
                        true -> xav_bit(xav_i1(Ins));
                        false -> 0
                    end,
                    B2 = case ((Op =:= 'ldp-off') andalso (xav_i2(Ins) < 18)) of
                        true -> xav_bit(xav_i2(Ins));
                        false -> 0
                    end,
                    {values, (Mr bor (case (T0 =:= 224) of
    true -> B1;
    false -> 0
end bor case (T0 =:= 216) of
    true -> B2;
    false -> 0
end)), (Cr bor (case (T0 =:= 216) of
    true -> B1;
    false -> 0
end bor case (T0 =:= 208) of
    true -> B2;
    false -> 0
end))}
            end
    end.

%% Flag facts (EQM, GTV and J of xav-a64-hdlv-post, at their bit positions) after `ins`: `cmp-r m 29` (either order)
%% with an entry-marker m in the active frame gives EQM; `ccmp-i c j 4 cc` with an entry-count c gives GTV with J =
%% min(j, 7) when `cc` is "eq" under EQM or "gt" under GTV (a failed condition sets NZCV 4, so `gt` fails); `cmp-i c j`
%% does under MKOK; movz, mov-rr and csel set no flags and keep them; every other instruction clears them.
% local
% -spec xav_a64_hdlv_flags(list(), list(), integer()) -> integer().
xav_a64_hdlv_flags(Ins, St, H) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= csel -> (H band 31744);
        'cmp-r' -> A = xav_i1(Ins),
        B = xav_i2(Ins),
        Mr = (H bsr 15),
        case (al_truthy(al_at(St, 1)) andalso
            al_truthy(al_at(St, 2)) andalso
            (((B =:= 29) andalso (A < 18) andalso (not ((Mr band xav_bit(A)) =:= 0))) orelse
                ((A =:= 29) andalso (B < 18) andalso (not ((Mr band xav_bit(B)) =:= 0))))) of
            true -> 1024;
            false -> 0
        end;
        AlCase_2 when AlCase_2 =:= 'ccmp-i'; AlCase_2 =:= 'cmp-i' -> C = xav_i1(Ins),
        J = xav_i2(Ins),
        case (al_truthy(fixnump(C)) andalso
            (C < 18) andalso
            (not (((H bsr 33) band xav_bit(C)) =:= 0)) andalso
            al_truthy(fixnump(J)) andalso
            (J >= 0) andalso
            al_truthy(case (Op =:= 'cmp-i') of
                true -> (not ((H band 512) =:= 0));
                false ->
                    ((xav_i3(Ins) =:= 4) andalso
                        (((xav_i4(Ins) =:= "eq") andalso (not ((H band 1024) =:= 0))) orelse
                            ((xav_i4(Ins) =:= "gt") andalso (not ((H band 2048) =:= 0)))))
            end)) of
            true ->
                (2048 bor al_wrap((case (J < 7) of
    true -> J;
    false -> 7
end bsl 12)));
            false -> 0
        end;
        _ -> 0
    end.

%% Return the unique `eslots` key `w < 0` with `sa` bit 2 set in `ea` and clear in `eb`, or `0` if none / multiple.
% local
% -spec xav_a64_disc_uniq_slot(xai_int_int_map(), xai_int_int_map()) -> integer().
xav_a64_disc_uniq_slot(Ea, Eb) ->
    al_map_fold(fun(Acc, K, V) -> case ((Acc =:= 1) orelse
        (K >= 0) orelse
        ((V band 2) =:= 0) orelse
        (not ((al_map_get_or(Eb, K, 0) band 2) =:= 0))) of
        true -> Acc;
        false -> case (Acc =:= 0) of
            true -> K;
            false -> 1
        end
    end end, 0, Ea).

%% xav-a64-refine-branch plus the receive's marker check (EQM/MKOK), sound multi-value `x0`-discriminant clearing, and
%% tag-5 high-half (`clo-gen`) clearing when every address-taken closure's static `x0` return is proven `(x0 & 7) != 5`.
% -spec xav_a64_refine_branch_mv(list(), integer(), integer(), list(), list()) -> {list(), list()}.
xav_a64_refine_branch_mv(Imap, S, E, St, SaInfo) ->
    {values, StT0, StF0} = xav_a64_refine_branch(Imap, S, E, St),
    I0 = al_wrap((E - 1)),
    Ins0 = al_at(Imap, I0),
    IsBc = (al_car(Ins0) =:= bcond),
    Cc = case al_truthy(IsBc) of
        true -> xav_i1(Ins0);
        false -> ""
    end,
    {values, Dm, Sw} = case (al_truthy(IsBc) andalso ((Cc =:= "eq") orelse (Cc =:= "ne"))) of
        true -> xav_a64_sa_disc_clear(Imap, S, I0, St, al_at(SaInfo, 0));
        false -> {values, 0, 0}
    end,
    StT1 = case (((not (Dm =:= 0)) orelse (Sw < 0)) andalso (Cc =:= "eq")) of
        true -> xav_a64_st_drop_sa_mask(StT0, Dm, Sw);
        false -> StT0
    end,
    StF1 = case (((not (Dm =:= 0)) orelse (Sw < 0)) andalso (Cc =:= "ne")) of
        true -> xav_a64_st_drop_sa_mask(StF0, Dm, Sw);
        false -> StF0
    end,
    {values, Tr, Tk} = case (al_truthy(IsBc) andalso
        ((Cc =:= "eq") orelse (Cc =:= "ne")) andalso
        ((not ((al_at(St, 25) bsr 30) =:= 0)) orelse (al_len(al_at(St, 23)) > 0))) of
        true -> xav_a64_tag_test_info(Imap, S, I0);
        false -> {values, -1, -1}
    end,
    Pr = case (al_truthy(IsBc) andalso
        ((Cc =:= "eq") orelse (Cc =:= "ne")) andalso
        (Tk < 0) andalso
        (I0 >= al_wrap((S + 2))) andalso
        (not ((al_at(St, 25) bsr 30) =:= 0)) andalso
        al_truthy(begin
            P1 = al_at(Imap, al_wrap((I0 - 1))),
            P2 = al_at(Imap, al_wrap((I0 - 2))),
            ((al_car(P1) =:= 'cmp-i') andalso
                (xav_i1(P1) =:= 0) andalso
                (xav_i2(P1) =:= 7) andalso
                (al_car(P2) =:= bl) andalso
                is_list(xav_i1(P2)) andalso
                maps:is_key(xav_i1(P2), al_at(SaInfo, 6)))
        end)) of
        true ->
            xav_a64_t5_pred_arg_reg(
                Imap,
                al_wrap((I0 - 3)),
                case (al_wrap((I0 - 10)) > S) of
                    true -> al_wrap((I0 - 10));
                    false -> S
                end,
                0
            );
        false -> -1
    end,
    StT = case (((Tk =:= 5) orelse (Tk =:= 1)) andalso (Cc =:= "eq")) of
        true -> xav_a64_st_drop_slot_from_ld(xav_a64_st_drop_hi(StT1, Tr), Imap, al_wrap((I0 - 3)), Tr, nil);
        false -> case ((Pr >= 0) andalso (Cc =:= "ne")) of
            true -> xav_a64_st_drop_hi(StT1, Pr);
            false -> StT1
        end
    end,
    StF = case (((Tk =:= 5) orelse (Tk =:= 1)) andalso (Cc =:= "ne")) of
        true -> xav_a64_st_drop_slot_from_ld(xav_a64_st_drop_hi(StF1, Tr), Imap, al_wrap((I0 - 3)), Tr, nil);
        false -> case ((Pr >= 0) andalso (Cc =:= "eq")) of
            true -> xav_a64_st_drop_hi(StF1, Pr);
            false -> StF1
        end
    end,
    case ((not al_truthy(IsBc)) orelse ((al_at(St, 31) band 1024) =:= 0)) of
        true -> {values, StT, StF};
        false -> case (Cc =:= "ne") of
            true -> {values, case ((al_at(St, 31) band 256) =:= 0) of
    true -> StT;
    false -> xav_a64_st_set_bit(StT, 20, 16)
end, xav_a64_st_set_bit(StF, 31, 512)};
            false -> case (Cc =:= "eq") of
                true -> {values, xav_a64_st_set_bit(StT, 31, 512), case ((al_at(St, 31) band 256) =:= 0) of
    true -> StF;
    false -> xav_a64_st_set_bit(StF, 20, 16)
end};
                false -> {values, StT, StF}
            end
        end
    end.

%% Return the GPR return-lane mask (`x0..x7`) of function `nm` (`255` for MV publishers, `rmv-m[nm]` for raw-mv, else 1).
% local
% -spec xav_a64_sa_fn_ret_m(string(), list(), xai_str_int_map()) -> integer().
xav_a64_sa_fn_ret_m(Nm, MvSets, RmvM) ->
    case maps:is_key(Nm, al_at(MvSets, 0)) of
        true -> 255;
        false -> al_map_get_or(RmvM, Nm, 1)
    end.

%% Return the input GPR bitmask (`x0..x7`) whose static-label taint passes to `x0` for runtime field/element readers.
% local
% -spec xav_a64_rt_sa_pass_mask(any()) -> integer().
xav_a64_rt_sa_pass_mask(Lbl) ->
    case (not (is_list(Lbl) andalso
        (al_len(Lbl) >= 6) andalso
        (al_at(Lbl, 0) =:= 114) andalso
        (al_at(Lbl, 1) =:= 116) andalso
        (al_at(Lbl, 2) =:= 95))) of
        true -> 0;
        false ->
            case al_at(Lbl, 3) of
                98 -> case ((Lbl =:= "rt_b_car") orelse
                    (Lbl =:= "rt_b_cdr") orelse
                    (Lbl =:= "rt_b_caar") orelse
                    (Lbl =:= "rt_b_cadr") orelse
                    (Lbl =:= "rt_b_cdar") orelse
                    (Lbl =:= "rt_b_cddr") orelse
                    (Lbl =:= "rt_b_vec_ref") orelse
                    (Lbl =:= "rt_b_at") orelse
                    (Lbl =:= "rt_b_elt") orelse
                    (Lbl =:= "rt_b_reverse") orelse
                    (Lbl =:= "rt_b_vecx_tail") orelse
                    (Lbl =:= "rt_b_vecx_take") orelse
                    (Lbl =:= "rt_b_vecx_drop") orelse
                    (Lbl =:= "rt_b_vecx_sub") orelse
                    (Lbl =:= "rt_b_map_get") orelse
                    (Lbl =:= "rt_b_map_get_raw") orelse
                    (Lbl =:= "rt_b_map_get_sym_raw") orelse
                    (Lbl =:= "rt_b_map_get_id_sub") orelse
                    (Lbl =:= "rt_b_map_get_str_sub") orelse
                    (Lbl =:= "rt_b_get") orelse
                    (Lbl =:= "rt_b_str") orelse
                    (Lbl =:= "rt_b_force")) of
                    true -> 1;
                    false -> case ((Lbl =:= "rt_b_nth") orelse (Lbl =:= "rt_b_assoc") orelse (Lbl =:= "rt_b_member")) of
                        true -> 2;
                        false -> case ((Lbl =:= "rt_b_append") orelse (Lbl =:= "rt_b_vecx_append") orelse (Lbl =:= "rt_b_vecx_push")) of
                            true -> 3;
                            false -> 0
                        end
                    end
                end;
                102 -> case (Lbl =:= "rt_fbip_reverse") of
                    true -> 1;
                    false -> 0
                end;
                109 -> case (Lbl =:= "rt_map_get_str_range") of
                    true -> 1;
                    false -> 0
                end;
                _ -> 0
            end
    end.

%% Record address-taken closure targets (`xfn_*` with exact `rt_alloc_clo` arity or `-1`, or `xclo_*` with `-1`) from
%% `lbl` into `(ataken, ext-clo)`.
% local
% -spec xav_a64_sa_add_ataken(any(), integer(), map(), map(), boolean()) -> {map(), boolean()}.
xav_a64_sa_add_ataken(Lbl, Ar, Cfgm, Ataken, ExtClo) ->
    case (not is_list(Lbl)) of
        true -> {values, Ataken, ExtClo};
        false -> case maps:is_key(Lbl, Cfgm) of
            true -> {values, xav_a64_sa_ataken_put(Ataken, Lbl, Ar), ExtClo};
            false -> case al_truthy(xav_sclo_lbl_p(Lbl)) of
                true -> Ls = xav_sclo_code_lbls(Lbl),
                Res = xav_list_fold(
                    fun(Acc, Fn) -> case maps:is_key(Fn, Cfgm) of
                            true -> al_cons(xav_a64_sa_ataken_put(al_car(Acc), Fn, -1), true);
                            false -> Acc
                        end end,
                    [Ataken],
                    Ls
                ),
                {values, al_car(Res), case ExtClo of
    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
    _ ->
        ((not al_truthy(al_cdr(Res))) andalso (not al_truthy(xav_sclo_same_unit_p(Lbl))))
end};
                false -> {values, Ataken, ExtClo}
            end
        end
    end.

%% Single linear scan of `imap[i..n)` returning `(values flags ataken ext-clo)`: bit 0 (`1`) = has `adr-lbl`/`adr-lbl-add`,
%% bit 1 (`2`) = has indirect call, bit 2 (`4`) = touches FP/SIMD, bit 3 (`8`) = RO-literal load op, bit 4 (`16`) =
%% direct self-recursion to `nm`, bit 5 (`32`) = calls `rt_w1d_vec_writable`.
% local
% -spec xav_a64_sa_scan_fn(list(), integer(), integer(), integer(), string(), map(), map(), boolean()) -> {integer(), map(), boolean()}.
xav_a64_sa_scan_fn(Imap, I, N, M, Nm, Cfgm, Ataken, ExtClo) ->
    case (I >= N) of
        true -> {values, M, Ataken, ExtClo};
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case ((Op =:= 'adr-lbl') orelse (Op =:= 'adr-lbl-add')) of
                true ->
                    Lbl = xav_i2(Ins),
                    Ar = case ((Op =:= 'adr-lbl') andalso (xav_i1(Ins) =:= 0)) of
                        true ->
                            xav_a64_sa_alloc_clo_arity(
                                Imap,
                                al_wrap((I + 1)),
                                case (al_wrap((I + 7)) < N) of
                                    true -> al_wrap((I + 7));
                                    false -> N
                                end,
                                -1
                            );
                        false -> -1
                    end,
                    RoAdr = case (is_list(Lbl) andalso
                        (((Op =:= 'adr-lbl') andalso al_truthy(xav_amir_user_ns_p(Lbl, "xba_dfk_"))) orelse
                            ((Op =:= 'adr-lbl-add') andalso
                                (xav_i3(Ins) =:= 2) andalso
                                al_truthy(xav_amir_user_ns_p(Lbl, "xstr_"))))) of
                        true -> 64;
                        false -> 0
                    end,
                    {values, At1, Ex1} = xav_a64_sa_add_ataken(Lbl, Ar, Cfgm, Ataken, ExtClo),
                    xav_a64_sa_scan_fn(Imap, al_wrap((I + 1)), N, (M bor (1 bor RoAdr)), Nm, Cfgm, At1, Ex1);
                false ->
                    M1 = case Op of
                        AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= movk; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'adds-i'; AlCase_1 =:= 'subs-i'; AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= bcond; AlCase_1 =:= cbz; AlCase_1 =:= cbnz; AlCase_1 =:= tbz; AlCase_1 =:= tbnz; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= 'ldp-off'; AlCase_1 =:= 'stp-pre'; AlCase_1 =:= 'ldp-post'; AlCase_1 =:= ret; AlCase_1 =:= 'and-bm'; AlCase_1 =:= 'orr-bm'; AlCase_1 =:= 'eor-bm'; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm; AlCase_1 =:= 'add-r'; AlCase_1 =:= 'sub-r'; AlCase_1 =:= 'orr-r'; AlCase_1 =:= 'eor-r'; AlCase_1 =:= 'and-r'; AlCase_1 =:= 'bic-r'; AlCase_1 =:= mul; AlCase_1 =:= sdiv; AlCase_1 =:= udiv; AlCase_1 =:= cset; AlCase_1 =:= csel; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= brk; AlCase_1 =:= nop -> M;
                        AlCase_2 when AlCase_2 =:= blr; AlCase_2 =:= br -> (M bor 2);
                        AlCase_3 when AlCase_3 =:= 'ldr-rb'; AlCase_3 =:= 'ldr-rx'; AlCase_3 =:= 'ldr-rw'; AlCase_3 =:= 'ldr-rh' -> (M bor 8);
                        AlCase_4 when AlCase_4 =:= 'ldr-rd'; AlCase_4 =:= 'ldur-d'; AlCase_4 =:= 'ldr-d' -> (M bor 12);
                        AlCase_5 when AlCase_5 =:= bl; AlCase_5 =:= b -> Tgt = xav_i1(Ins),
                        M0 = case ((Tgt =:= "rt_call_clo") orelse
                            (Tgt =:= "rt_b_funcall") orelse
                            (Tgt =:= "rt_b_apply") orelse
                            (Tgt =:= "rt_tail_guard")) of
                            true -> (M bor 2);
                            false -> M
                        end,
                        M2 = case (Tgt =:= Nm) of
                            true -> (M0 bor 16);
                            false -> M0
                        end,
                        case ((Op =:= bl) andalso (Tgt =:= "rt_w1d_vec_writable")) of
                            true -> (M2 bor 32);
                            false -> M2
                        end;
                        _ -> case (((M band 4) =:= 0) andalso
                            (al_truthy(xav_a64_fp_to_gpr_op_p(Op)) orelse
                                al_truthy(xav_a64_fp_store_op_p(Op)) orelse
                                (not (xav_a64_fp_dest_mask(Ins) =:= 0)))) of
                            true -> (M bor 4);
                            false -> M
                        end
                    end,
                    xav_a64_sa_scan_fn(Imap, al_wrap((I + 1)), N, M1, Nm, Cfgm, Ataken, ExtClo)
            end
    end.

%% Reject a direct call or tail transfer to user callee `tgt` when a static-label-tainted argument (GPR `x0..x7` in
%% either `sa-m` half, FP, or TC word read by `tgt`) enters a parameter lane that `tgt` (or a transitive callee) stores through.
% local
% -spec xav_a64_sa_param_store_err(string(), list(), list(), string(), integer()) -> string().
xav_a64_sa_param_store_err(Tgt, St, Ctx, FnName, Idx) ->
    SaRaw = al_at(St, 25),
    Sa8 = (((SaRaw band 1073741823) bor (SaRaw bsr 30)) band 255),
    Fsa = (al_at(St, 28) band 4294902015),
    Tcf = al_at(St, 24),
    case ((Sa8 =:= 0) andalso (Fsa =:= 0) andalso (al_len(Tcf) =:= 0)) of
        true -> "";
        false ->
            Sv = al_map_get_or(al_at(al_at(Ctx, 9), 0), Tgt, nil),
            Stin = case (Sv =:= nil orelse Sv =:= []) of
                true -> 0;
                false -> (al_at(Sv, 5) band 1023)
            end,
            case (Stin =:= 0) of
                true -> "";
                false ->
                    Tr = case (al_len(Sv) >= 8) of
                        true -> al_at(Sv, 7);
                        false -> 8589934591
                    end,
                    Tsink = xav_a64_sa_tsink_mask(Tr),
                    Tcin = case ((not ((Stin band 512) =:= 0)) andalso al_truthy(xav_a64_tcf_hits_rd_p(Tcf, Tsink))) of
                        true -> 512;
                        false -> 0
                    end,
                    Hit = ((Sa8 bor (case (Fsa =:= 0) of
    true -> 0;
    false -> 256
end bor Tcin)) band Stin),
                    case (Hit =:= 0) of
                        true -> "";
                        false -> xav_a64_sa_sink_msg(Hit, Tgt, FnName, Idx)
                    end
            end
    end.

%% Reject an indirect closure call (`blr`, closure tail `br`, or closure `rt_tail_guard`) when any active static-tainted
%% argument (`arg-mask` of `x0..x7`, FP, or TC) hits the closure store-through-parameter mask (exact target mask when `x9`
%% carries a local static closure `consts` marker `<= -281474976711000`, else arity-scoped `clo-astin` / `clo-stin`).
% -spec xav_a64_sa_ind_store_err(list(), list(), integer(), string(), integer(), string()) -> string().
xav_a64_sa_ind_store_err(St, Ctx, ArgMask, FnName, Idx, Who) ->
    SaInfo = al_at(Ctx, 9),
    Cstin0 = al_at(SaInfo, 4),
    case (Cstin0 =:= 0) of
        true -> "";
        false ->
            Imap = al_at(Ctx, 3),
            C9 = al_map_get_or(al_at(St, 13), 9, 0),
            ScOk = xav_a64_sclo_mark_p(C9),
            Ar = case ((not al_truthy(ScOk)) andalso (is_tuple(Imap) andalso element(1, Imap) =:= al_vec)) of
                true ->
                    xav_a64_sa_ind_call_arity(
                        Imap,
                        al_wrap((Idx - 1)),
                        case (al_wrap((Idx - 16)) > 0) of
                            true -> al_wrap((Idx - 16));
                            false -> 0
                        end
                    );
                false -> -1
            end,
            Cstin = case al_truthy(ScOk) of
                true -> al_wrap((-281474976711000 - C9));
                false -> xav_a64_sa_cstin_for(Cstin0, al_at(SaInfo, 5), Ar)
            end,
            case (Cstin =:= 0) of
                true -> "";
                false ->
                    SaRaw = al_at(St, 25),
                    Sa8 = ((((SaRaw band 1073741823) bor (SaRaw bsr 30)) band 255) band ArgMask),
                    Fsa = case ((al_at(St, 28) band 4294902015) =:= 0) of
                        true -> 0;
                        false -> 256
                    end,
                    Tcin = case al_truthy(xav_a64_tcf_has_sa_p(al_at(St, 24))) of
                        true -> 512;
                        false -> 0
                    end,
                    Hit = ((Sa8 bor (Fsa bor Tcin)) band Cstin),
                    case (Hit =:= 0) of
                        true -> "";
                        false -> xav_a64_sa_sink_msg(Hit, Who, FnName, Idx)
                    end
            end
    end.

%% Check whether any staged argument `j` in `0..narg-1` at `[boff + (skip + j)*8]` carries static-label taint (`eslots`
%% bit 2) into `cstin` (arg `j < 8` checked against bit `j`, extra arg `j >= 8` against TC bit 9).
% local
% -spec xav_a64_sa_staged_hit_p(xai_int_int_map(), integer(), integer(), integer(), integer(), integer()) -> boolean().
xav_a64_sa_staged_hit_p(Es, Boff, Skip, J, Narg, Cstin) ->
    case (J >= Narg) of
        true -> nil;
        false -> case (al_truthy(case (J < 8) of
                true -> (not ((Cstin band xav_bit(J)) =:= 0));
                false -> (not ((Cstin band 512) =:= 0))
            end) andalso
            al_truthy(xav_a64_word_bit_overlap_p(
                Es,
                al_wrap((Boff + al_wrap((al_wrap((Skip + J)) * 8)))),
                al_wrap((Boff + al_wrap((al_wrap((al_wrap((Skip + J)) + 1)) * 8)))),
                18
            ))) of
            true -> true;
            false -> xav_a64_sa_staged_hit_p(Es, Boff, Skip, al_wrap((J + 1)), Narg, Cstin)
        end
    end.

%% Reject a closure dispatcher call (`rt_call_clo`, `rt_b_funcall`, `rt_b_apply`) when arity-scoped `clo-stin != 0` and
%% any staged argument word matching `clo-stin` (or FP/TC) carries static-label taint.
% local
% -spec xav_a64_sa_ind_disp_err(string(), list(), list(), integer(), integer(), integer(), string(), integer()) -> string().
xav_a64_sa_ind_disp_err(Tgt, St, Ctx, Creg, Areg, Skip, FnName, Idx) ->
    SaInfo = al_at(Ctx, 9),
    Cstin0 = al_at(SaInfo, 4),
    case (Cstin0 =:= 0) of
        true -> "";
        false ->
            HasK = (maps:is_key(Creg, al_at(St, 13)) andalso (maps:get(Creg, al_at(St, 13), nil) >= 0)),
            K = case al_truthy(HasK) of
                true -> maps:get(Creg, al_at(St, 13), nil);
                false -> 8
            end,
            Narg = al_wrap((K - Skip)),
            C0 = case (Tgt =:= "rt_call_clo") of
                true -> al_map_get_or(al_at(St, 13), 0, 0);
                false -> case (maps:is_key(Areg, al_at(St, 15)) andalso al_truthy(al_at(St, 1))) of
                    true -> Xo = al_wrap((maps:get(Areg, al_at(St, 15), nil) - al_at(St, 3))),
                    case ((Xo < 0) andalso (Xo >= -1000)) of
                        true -> al_map_get_or(al_at(St, 13), al_wrap((4000 + Xo)), 0);
                        false -> 0
                    end;
                    false -> 0
                end
            end,
            ScOk = xav_a64_sclo_mark_p(C0),
            Ar = case ((not al_truthy(ScOk)) andalso
                (not (Tgt =:= "rt_b_apply")) andalso
                al_truthy(HasK) andalso
                (Narg >= 0)) of
                true -> Narg;
                false -> -1
            end,
            Cstin = case al_truthy(ScOk) of
                true -> al_wrap((-281474976711000 - C0));
                false -> xav_a64_sa_cstin_for(Cstin0, al_at(SaInfo, 5), Ar)
            end,
            case (Cstin =:= 0) of
                true -> "";
                false ->
                    Fsa = case ((al_at(St, 28) band 4294902015) =:= 0) of
                        true -> 0;
                        false -> 256
                    end,
                    Tcin = case al_truthy(xav_a64_tcf_has_sa_p(al_at(St, 24))) of
                        true -> 512;
                        false -> 0
                    end,
                    Hit0 = ((Fsa bor Tcin) band Cstin),
                    case (not (Hit0 =:= 0)) of
                        true -> xav_a64_sa_sink_msg(Hit0, Tgt, FnName, Idx);
                        false -> case (((Cstin band 767) =:= 0) orelse (not maps:is_key(Areg, al_at(St, 15)))) of
                            true -> "";
                            false -> Boff = maps:get(Areg, al_at(St, 15), nil),
                            Hit = case ((not (Tgt =:= "rt_b_apply")) andalso al_truthy(HasK) andalso (Narg >= 0) andalso (Narg =< 32)) of
                                true -> xav_a64_sa_staged_hit_p(al_at(St, 23), Boff, Skip, 0, Narg, Cstin);
                                false ->
                                    case (Narg > 0) of
                                        true ->
                                            case (not ((Cstin band 255) =:= 0)) of
                                                true ->
                                                    xav_a64_word_bit_overlap_p(
                                                        al_at(St, 23),
                                                        al_wrap((Boff + al_wrap((Skip * 8)))),
                                                        al_wrap((Boff + al_wrap((case (K < 8) of
                                                            true -> K;
                                                            false -> 8
                                                        end * 8)))),
                                                        18
                                                    );
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                            end,
                            case (not al_truthy(Hit)) of
                                true -> "";
                                false -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden static code/data label address in staged arguments to " ++ Tgt ++ " (stores through parameter)")
                            end
                        end
                    end
            end
    end.

%% Scan `imap[s..i)` backward up to 8 instructions for a constant `(movz r imm 0)` setting register `r`, or -1.
% -spec xav_a64_sa_find_movz(list(), integer(), integer(), integer()) -> integer().
xav_a64_sa_find_movz(Imap, J, Lim, R) ->
    case (J < Lim) of
        true -> -1;
        false ->
            Ins = al_at(Imap, J),
            case ((al_car(Ins) =:= movz) andalso (xav_i1(Ins) =:= R) andalso (xav_i3(Ins) =:= 0)) of
                true -> xav_i2(Ins);
                false -> case (not ((xav_a64_gpr_write_mask(Ins) band xav_bit(R)) =:= 0)) of
                    true -> -1;
                    false -> xav_a64_sa_find_movz(Imap, al_wrap((J - 1)), Lim, R)
                end
            end
    end.

%% Union provenances of staged arguments `[boff + (skip + j)*8]` for `j < narg` matching sink mask `m10`.
% local
% -spec xav_a64_sa_staged_loop(any(), integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> integer().
xav_a64_sa_staged_loop(SpSa, SpUnk, Boff, Skip, J, Narg, M10, Acc) ->
    case (J >= Narg) of
        true -> Acc;
        false ->
            Hit = case (J < 8) of
                true -> (not ((M10 band xav_bit(J)) =:= 0));
                false -> (not ((M10 band 512) =:= 0))
            end,
            xav_a64_sa_staged_loop(
                SpSa,
                SpUnk,
                Boff,
                Skip,
                al_wrap((J + 1)),
                Narg,
                M10,
                case al_truthy(Hit) of
                    true -> (Acc bor xav_a64_sa_stk_read(SpSa, SpUnk, al_wrap((Boff + al_wrap((al_wrap((Skip + J)) * 8)))), 8));
                    false -> Acc
                end
            )
    end.

%% Compute exact staged-argument provenance hitting `m10` at a `rt_call_clo` / `rt_b_funcall` / `rt_b_apply` call,
%% falling back to `sp-all` when the staged count or base offset is unknown (or for `rt_b_apply`).
% local
% -spec xav_a64_sa_staged_prov(any(), list(), integer(), integer(), integer(), any(), integer(), any()) -> integer().
xav_a64_sa_staged_prov(Tgt, Imap, S, I, M10, SpSa, SpUnk, SpOff) ->
    case ((M10 band 767) =:= 0) of
        true -> 0;
        false ->
            IsCc = (Tgt =:= "rt_call_clo"),
            IsFc = (Tgt =:= "rt_b_funcall"),
            Creg = case al_truthy(IsCc) of
                true -> 1;
                false -> 0
            end,
            Areg = case al_truthy(IsCc) of
                true -> 2;
                false -> 1
            end,
            Skip = case al_truthy(IsCc) of
                true -> 0;
                false -> 1
            end,
            Lim = case (al_wrap((I - 8)) > S) of
                true -> al_wrap((I - 8));
                false -> S
            end,
            K = case (al_truthy(IsCc) orelse al_truthy(IsFc)) of
                true -> xav_a64_sa_find_movz(Imap, al_wrap((I - 1)), Lim, Creg);
                false -> -1
            end,
            case ((al_truthy(IsCc) orelse al_truthy(IsFc)) andalso
                (K >= Skip) andalso
                (K =< 32) andalso
                (not (SpOff =:= nil orelse SpOff =:= [])) andalso
                maps:is_key(Areg, SpOff)) of
                true -> xav_a64_sa_staged_loop(
                    SpSa,
                    SpUnk,
                    maps:get(Areg, SpOff, nil),
                    Skip,
                    0,
                    al_wrap((K - Skip)),
                    M10,
                    0
                );
                false -> case ((M10 band 255) =:= 0) of
                    true -> 0;
                    false -> xav_a64_sa_stk_all(SpSa, SpUnk)
                end
            end
    end.

%% Update `(sp-sa sp-unk tc stin)` across one store instruction `ins` with per-word pair precision (LOW-3) and downward
%% parameter-store sink tracking (`stin`). `sp-rel` is unboxed `sp - x29` (`<= 0` when known, `1` when unknown).
% local
% -spec xav_a64_sa_step_store(list(), any(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), any(), any(), integer(), integer(), any()) -> {any(), integer(), any(), integer()}.
xav_a64_sa_step_store(Ins, Imap, Idx, P0, P1, P2, P3, P4, P5, Fp0, Fp1, Fph, Spm, Tcm, Tc, SpSa, SpUnk, SpRel, SpOff) ->
    Op = al_car(Ins),
    Dbase = xav_a64_dyn_store_base(Ins),
    case (Dbase >= 0) of
        true ->
            Didx = xav_a64_dyn_index(Ins),
            StB = case ((Dbase =:= 31) orelse
                (Dbase =:= 29) orelse
                (Dbase =:= 28) orelse
                (not (((Spm bor Tcm) band xav_a64_reg_bit(Dbase, nil)) =:= 0))) of
                true -> 0;
                false -> xav_a64_p_get(Dbase, P0, P1, P2, P3, P4, P5)
            end,
            StI = case ((Didx >= 0) andalso (Didx < 30)) of
                true -> xav_a64_p_get(Didx, P0, P1, P2, P3, P4, P5);
                false -> 0
            end,
            StM = (StB bor StI),
            Dp = case al_truthy(xav_a64_fp_store_op_p(Op)) of
                true -> xav_a64_fp_get(xav_i1(Ins), Fp0, Fp1, Fph);
                false -> xav_a64_p_get(xav_i1(Ins), P0, P1, P2, P3, P4, P5)
            end,
            IsSp = ((Dbase =:= 31) orelse
                (Dbase =:= 29) orelse
                (not ((Spm band xav_a64_reg_bit(Dbase, nil)) =:= 0))),
            IsTc = ((Dbase =:= 28) orelse (not ((Tcm band xav_a64_reg_bit(Dbase, nil)) =:= 0))),
            {values, SpSa, case al_truthy(IsSp) of
    true -> (SpUnk bor Dp);
    false -> SpUnk
end, case al_truthy(IsTc) of
    true -> xav_a64_sa_tc_or_unk(Tc, Dp);
    false -> Tc
end, (StM band 3071)};
        false ->
            {values, IsSt, Base, Lo, _Hi} = xav_a64_store_span(Ins),
            case (not al_truthy(IsSt)) of
                true -> {values, SpSa, SpUnk, Tc, 0};
                false ->
                    IsFp = xav_a64_fp_store_op_p(Op),
                    V1 = case al_truthy(IsFp) of
                        true -> xav_a64_fp_get(xav_i1(Ins), Fp0, Fp1, Fph);
                        false -> xav_a64_p_get(xav_i1(Ins), P0, P1, P2, P3, P4, P5)
                    end,
                    IsPr = ((Op =:= 'stp-off') orelse
                        (Op =:= 'stp-pre') orelse
                        (Op =:= 'stp-d-off') orelse
                        (Op =:= 'stp-q-off')),
                    V2 = case al_truthy(IsPr) of
                        true ->
                            case al_truthy(IsFp) of
                                true -> xav_a64_fp_get(xav_i2(Ins), Fp0, Fp1, Fph);
                                false -> xav_a64_p_get(xav_i2(Ins), P0, P1, P2, P3, P4, P5)
                            end;
                        false -> 0
                    end,
                    Vall = (V1 bor V2),
                    IsSpExact = ((Base =:= 31) andalso (SpRel =< 0)),
                    IsX29 = case (Base =:= 29) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case IsSpExact of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    ((not (SpOff =:= nil orelse SpOff =:= [])) andalso maps:is_key(Base, SpOff))
                            end
                    end,
                    Xlo = case (Base =:= 29) of
                        true -> Lo;
                        false -> case al_truthy(IsSpExact) of
                            true -> al_wrap((SpRel + Lo));
                            false -> case al_truthy(IsX29) of
                                true -> al_wrap((maps:get(Base, SpOff, nil) + Lo));
                                false -> Lo
                            end
                        end
                    end,
                    case (al_truthy(IsX29) andalso
                        ((Op =:= 'str-x') orelse (Op =:= 'stur-x') orelse (Op =:= 'str-d') orelse (Op =:= 'stur-d'))) of
                        true -> {values, xav_a64_sa_stk_put(SpSa, Xlo, V1), SpUnk, Tc, 0};
                        false -> case (al_truthy(IsX29) andalso
                            ((Op =:= 'stp-off') orelse (Op =:= 'stp-pre') orelse (Op =:= 'stp-d-off'))) of
                            true -> {values, xav_a64_sa_stk_put(xav_a64_sa_stk_put(SpSa, Xlo, V1), al_wrap((Xlo + 8)), V2), SpUnk, Tc, 0};
                            false -> case (al_truthy(IsX29) andalso ((Op =:= 'str-q') orelse (Op =:= 'stur-q'))) of
                                true -> {values, xav_a64_sa_stk_put(xav_a64_sa_stk_put(SpSa, Xlo, V1), al_wrap((Xlo + 8)), V1), SpUnk, Tc, 0};
                                false -> case (al_truthy(IsX29) andalso (Op =:= 'stp-q-off')) of
                                    true -> S1 = xav_a64_sa_stk_put(xav_a64_sa_stk_put(SpSa, Xlo, V1), al_wrap((Xlo + 8)), V1),
                                    S2 = xav_a64_sa_stk_put(xav_a64_sa_stk_put(S1, al_wrap((Xlo + 16)), V2), al_wrap((Xlo + 24)), V2),
                                    {values, S2, SpUnk, Tc, 0};
                                    false -> case ((Base =:= 31) orelse
                                        al_truthy(IsX29) orelse
                                        ((Base >= 0) andalso (Base < 31) andalso (not ((Spm band xav_bit(Base)) =:= 0)))) of
                                        true -> {values, SpSa, (SpUnk bor Vall), Tc, 0};
                                        false -> case ((Base =:= 28) andalso
                                            (Lo >= 512) andalso
                                            (Lo < 8704) andalso
                                            ((Op =:= 'str-x') orelse (Op =:= 'stur-x') orelse (Op =:= 'str-d') orelse (Op =:= 'stur-d'))) of
                                            true -> {values, SpSa, SpUnk, xav_a64_sa_tc_put(Tc, Lo, V1), 0};
                                            false -> case ((Base =:= 28) andalso
                                                (Lo >= 512) andalso
                                                (Lo < 8696) andalso
                                                ((Op =:= 'stp-off') orelse (Op =:= 'stp-d-off'))) of
                                                true -> {values, SpSa, SpUnk, xav_a64_sa_tc_put(xav_a64_sa_tc_put(Tc, Lo, V1), al_wrap((Lo + 8)), V2), 0};
                                                false -> case ((Base =:= 28) orelse
                                                    ((Base >= 0) andalso (Base < 31) andalso (not ((Tcm band xav_bit(Base)) =:= 0)))) of
                                                    true -> {values, SpSa, SpUnk, xav_a64_sa_tc_or_unk(Tc, Vall), 0};
                                                    false -> {values, SpSa, SpUnk, Tc, (xav_a64_p_get(Base, P0, P1, P2, P3, P4, P5) band 3071)}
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

%% Advance state `(p0..p5, fp0, fp1, fph, spm, tcm, tc, sp-sa, sp-unk, sp-rel, sp-off)` across one generic non-control
%% instruction `ins`, returning `(values next-st-vec stin tcrd)`.
% local
% -spec xav_a64_sa_step_generic(list(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), any(), any(), integer(), integer(), any(), integer(), boolean()) -> {list(), integer(), integer()}.
xav_a64_sa_step_generic(Ins, P0, P1, P2, P3, P4, P5, Fp0, Fp1, Fph, Spm, Tcm, Tc, SpSa, SpUnk, SpRel, SpOff, TcProbe, XstrB) ->
    Op = al_car(Ins),
    W30 = (xav_a64_gpr_write_mask(Ins) band 1073741823),
    Dm = xav_a64_fp_dest_mask(Ins),
    Vrm = xav_a64_gpr_val_read_mask(Ins),
    Spm1 = case (W30 =:= 0) of
        true -> Spm;
        false ->
            S0 = ((Spm band (W30 bxor 2147483647)) bor 536870912),
            S1 = case (not ((Vrm band (Spm band 2147483647)) =:= 0)) of
                true -> (S0 bor W30);
                false -> S0
            end,
            Z0 = case (((W30 band 1) =:= 0) andalso (not ((Spm band 2147483648) =:= 0))) of
                true -> 1;
                false -> 0
            end,
            Wr0 = ((Spm bsr 32) band 31),
            Wr = case ((Wr0 >= 31) orelse (not ((W30 band (1 bor xav_bit(Wr0))) =:= 0))) of
                true -> 31;
                false -> Wr0
            end,
            Z11 = case (((W30 band 2048) =:= 0) andalso (not ((Spm band 137438953472) =:= 0))) of
                true -> 1;
                false -> 0
            end,
            Okw0 = ((Spm bsr 38) band 31),
            Okw = case ((Okw0 >= 31) orelse (not ((W30 band xav_bit(Okw0)) =:= 0))) of
                true -> 31;
                false -> Okw0
            end,
            (xav_a64_spm_pack(S1, Z0, Wr, Z11, Okw) bor (case ((W30 band 1) =:= 0) of
    true -> (Spm band 8796093022208);
    false -> 0
end bor case ((W30 band 2) =:= 0) of
    true -> (Spm band 17592186044416);
    false -> 0
end))
    end,
    Tcm1 = case (W30 =:= 0) of
        true -> Tcm;
        false ->
            Tlo0 = (((Tcm band 1073741823) band (W30 bxor 1073741823)) bor 268435456),
            Tlo = case (not (((Vrm band 1073741823) band (Tcm band 1073741823)) =:= 0)) of
                true -> (Tlo0 bor W30);
                false -> Tlo0
            end,
            Nhi = ((Tcm bsr 30) band ((W30 band 536870911) bxor 536870911)),
            (Tlo bor al_wrap((Nhi bsl 30)))
    end,
    Sr1 = case ((Op =:= 'stp-pre') andalso (xav_i3(Ins) =:= 31)) of
        true ->
            case (SpRel =< 0) of
                true -> al_wrap((SpRel + al_wrap((8 * xav_i4(Ins)))));
                false -> 1
            end;
        false -> SpRel
    end,
    So1 = case (SpOff =:= nil orelse SpOff =:= []) of
        true -> nil;
        false -> xav_a64_spoff_del_mask(SpOff, W30)
    end,
    W = xav_a64_load_width(Op),
    {values, Gv, Tr1} = case (W30 =:= 0) of
        true -> {values, 0, 0};
        false -> case al_truthy(xav_a64_fp_to_gpr_op_p(Op)) of
            true -> {values, xav_a64_fp_read_mask(xav_a64_fp_src_mask(Ins), Fp0, Fp1, Fph, 0), 0};
            false -> case (W > 0) of
                true -> Di = xav_a64_dyn_index(Ins),
                B = case ((Op =:= 'ldp-off') orelse (Op =:= 'ldp-post')) of
                    true -> xav_i3(Ins);
                    false -> xav_i2(Ins)
                end,
                case (Di >= 0) of
                    true -> TcP = ((B =:= 28) orelse
                        (not ((Tcm band xav_a64_reg_bit(B, nil)) =:= 0)) orelse
                        (not ((Tcm band xav_a64_reg_bit(Di, nil)) =:= 0))),
                    {values, (case ((B =:= 31) orelse
    (not ((Spm band xav_a64_reg_bit(B, nil)) =:= 0)) orelse
    (not ((Spm band xav_a64_reg_bit(Di, nil)) =:= 0))) of
    true -> xav_a64_sa_stk_all(SpSa, SpUnk);
    false -> 0
end bor (case al_truthy(TcP) of
    true -> (512 bor xav_a64_sa_tc_out(Tc));
    false -> 0
end bor (case al_truthy(XstrB) of
    true -> 0;
    false -> xav_a64_p_get(B, P0, P1, P2, P3, P4, P5)
end bor xav_a64_p_get(Di, P0, P1, P2, P3, P4, P5)))), case al_truthy(TcP) of
    true -> 4294967296;
    false -> 0
end};
                    false -> xav_a64_sa_loadw(
                        B,
                        xav_a64_load_off(Ins),
                        W,
                        P0,
                        P1,
                        P2,
                        P3,
                        P4,
                        P5,
                        Spm,
                        Tcm,
                        Tc,
                        SpSa,
                        SpUnk,
                        SpRel,
                        SpOff,
                        TcProbe
                    )
                end;
                false -> {values, xav_a64_p_read_mask((Vrm band 1073741823), P0, P1, P2, P3, P4, P5, 0), 0}
            end
        end
    end,
    {values, Sp1, Su1, Tc1, St1} = case Op of
        AlCase_1 when AlCase_1 =:= 'add-r'; AlCase_1 =:= 'sub-r'; AlCase_1 =:= 'orr-r'; AlCase_1 =:= 'eor-r'; AlCase_1 =:= 'and-r'; AlCase_1 =:= csel; AlCase_1 =:= movk; AlCase_1 =:= mul; AlCase_1 =:= sdiv; AlCase_1 =:= udiv; AlCase_1 =:= madd; AlCase_1 =:= msub; AlCase_1 =:= 'add-r-lsl'; AlCase_1 =:= 'add-r-lsr'; AlCase_1 =:= 'add-r-asr'; AlCase_1 =:= 'orr-r-lsl'; AlCase_1 =:= 'add-ext'; AlCase_1 =:= 'sub-ext'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rb'; AlCase_1 =:= 'ldr-rd'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'fcmp-d'; AlCase_1 =:= 'fadd-d'; AlCase_1 =:= 'fsub-d'; AlCase_1 =:= 'fmul-d'; AlCase_1 =:= 'fdiv-d'; AlCase_1 =:= 'fmov-dd'; AlCase_1 =:= 'fmov-di'; AlCase_1 =:= 'v-movi0'; AlCase_1 =:= 'fmov-dx'; AlCase_1 =:= 'fmov-xd'; AlCase_1 =:= 'scvtf-dx'; AlCase_1 =:= 'fcvtzs-xd'; AlCase_1 =:= 'v-dup-gpr' -> {values, SpSa, SpUnk, Tc, 0};
        _ -> xav_a64_sa_step_store(
            Ins,
            nil,
            -1,
            P0,
            P1,
            P2,
            P3,
            P4,
            P5,
            Fp0,
            Fp1,
            Fph,
            Spm,
            Tcm,
            Tc,
            SpSa,
            SpUnk,
            SpRel,
            SpOff
        )
    end,
    {values, Q0, Q1, Q2, Q3, Q4, Q5} = xav_a64_p_set_mask(W30, Gv, P0, P1, P2, P3, P4, P5),
    case (Dm =:= 0) of
        true -> {values, al_vec([Q0, Q1, Q2, Q3, Q4, Q5, Fp0, Fp1, Fph, Spm1, Tcm1, Tc1, Sp1, Su1, Sr1, So1]), St1, Tr1};
        false -> case ((Op =:= 'ldp-d-off') andalso
            ((xav_i3(Ins) =:= 29) orelse
                ((xav_i3(Ins) =:= 31) andalso (SpRel =< 0)) orelse
                ((not (SpOff =:= nil orelse SpOff =:= [])) andalso maps:is_key(xav_i3(Ins), SpOff)))) of
            true -> B_1 = xav_i3(Ins),
            Bo = case (B_1 =:= 29) of
                true -> 0;
                false -> case (B_1 =:= 31) of
                    true -> SpRel;
                    false -> maps:get(B_1, SpOff, nil)
                end
            end,
            Lo = al_wrap((Bo + al_wrap((8 * xav_i4(Ins))))),
            V1 = xav_a64_sa_stk_read(SpSa, SpUnk, Lo, 8),
            V2 = xav_a64_sa_stk_read(SpSa, SpUnk, al_wrap((Lo + 8)), 8),
            {values, A0, A1, Ah} = xav_a64_fp_set(xav_i1(Ins), V1, Fp0, Fp1, Fph),
            {values, N0, N1, Nh} = xav_a64_fp_set(xav_i2(Ins), V2, A0, A1, Ah),
            {values, al_vec([Q0, Q1, Q2, Q3, Q4, Q5, N0, N1, Nh, Spm1, Tcm1, Tc1, Sp1, Su1, Sr1, So1]), St1, Tr1};
            false -> {values, Fv, Tr2} = case Op of
                AlCase_2 when AlCase_2 =:= 'fmov-dx'; AlCase_2 =:= 'fmov-sx'; AlCase_2 =:= 'scvtf-dx' -> {values, xav_a64_p_get(xav_i2(Ins), P0, P1, P2, P3, P4, P5), 0};
                'v-dup-gpr' -> {values, xav_a64_p_get(xav_i3(Ins), P0, P1, P2, P3, P4, P5), 0};
                AlCase_3 when AlCase_3 =:= 'ldr-d'; AlCase_3 =:= 'ldur-d'; AlCase_3 =:= 'ldr-s'; AlCase_3 =:= 'ldur-s'; AlCase_3 =:= 'ldr-q'; AlCase_3 =:= 'ldur-q'; AlCase_3 =:= 'ldr-rd'; AlCase_3 =:= 'ldr-rs'; AlCase_3 =:= 'ldr-rq'; AlCase_3 =:= 'ldp-d-off'; AlCase_3 =:= 'ldp-q-off' -> B_2 = al_nth(case ((Op =:= 'ldp-d-off') orelse (Op =:= 'ldp-q-off')) of
    true -> 3;
    false -> 2
end, Ins),
                Di_1 = xav_a64_dyn_index(Ins),
                RoF64 = xav_a64_ro_sa_load_ok_p(Ins, SpOff),
                case (al_truthy(RoF64) andalso (Di_1 < 0)) of
                    true -> {values, 0, 0};
                    false -> case (Di_1 >= 0) of
                        true -> TcP_1 = ((B_2 =:= 28) orelse
                            (not ((Tcm band xav_a64_reg_bit(B_2, nil)) =:= 0)) orelse
                            (not ((Tcm band xav_a64_reg_bit(Di_1, nil)) =:= 0))),
                        {values, (case ((B_2 =:= 31) orelse
    (not ((Spm band xav_a64_reg_bit(B_2, nil)) =:= 0)) orelse
    (not ((Spm band xav_a64_reg_bit(Di_1, nil)) =:= 0))) of
    true -> xav_a64_sa_stk_all(SpSa, SpUnk);
    false -> 0
end bor (case al_truthy(TcP_1) of
    true -> (512 bor xav_a64_sa_tc_out(Tc));
    false -> 0
end bor (case al_truthy(RoF64) of
    true -> 0;
    false -> xav_a64_p_get(B_2, P0, P1, P2, P3, P4, P5)
end bor xav_a64_p_get(Di_1, P0, P1, P2, P3, P4, P5)))), case al_truthy(TcP_1) of
    true -> 4294967296;
    false -> 0
end};
                        false -> xav_a64_sa_loadw(
                            B_2,
                            xav_a64_load_off(Ins),
                            W,
                            P0,
                            P1,
                            P2,
                            P3,
                            P4,
                            P5,
                            Spm,
                            Tcm,
                            Tc,
                            SpSa,
                            SpUnk,
                            SpRel,
                            SpOff,
                            TcProbe
                        )
                    end
                end;
                _ -> {values, xav_a64_fp_read_mask(xav_a64_fp_src_mask(Ins), Fp0, Fp1, Fph, 0), 0}
            end,
            {values, N0_1, N1_1, Nh_1} = xav_a64_fp_set_mask(Dm, Fv, Fp0, Fp1, Fph),
            {values, al_vec([Q0, Q1, Q2, Q3, Q4, Q5, N0_1, N1_1, Nh_1, Spm1, Tcm1, Tc1, Sp1, Su1, Sr1, So1]), St1, (Tr1 bor Tr2)}
        end
    end.

%% Read `(values prov tcrd)` of a `w`-byte load from `[b + off]`: preserves full 12-bit provenance and records any
%% unwritten TC slot read bit into `tcrd`.
% local
% -spec xav_a64_sa_loadw(integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), any(), any(), integer(), integer(), any(), integer()) -> {integer(), integer()}.
xav_a64_sa_loadw(B, Off, W, P0, P1, P2, P3, P4, P5, Spm, Tcm, Tc, SpSa, SpUnk, SpRel, SpOff, TcProbe) ->
    case (B =:= 29) of
        true -> {values, xav_a64_sa_stk_read(SpSa, SpUnk, Off, W), 0};
        false -> case ((B =:= 31) andalso (SpRel =< 0)) of
            true -> {values, xav_a64_sa_stk_read(SpSa, SpUnk, al_wrap((SpRel + Off)), W), 0};
            false -> case ((not (SpOff =:= nil orelse SpOff =:= [])) andalso maps:is_key(B, SpOff)) of
                true -> {values, xav_a64_sa_stk_read(SpSa, SpUnk, al_wrap((maps:get(B, SpOff, nil) + Off)), W), 0};
                false -> case ((B =:= 31) orelse ((B >= 0) andalso (B < 31) andalso (not ((Spm band xav_bit(B)) =:= 0)))) of
                    true -> {values, xav_a64_sa_stk_all(SpSa, SpUnk), 0};
                    false -> case (B =:= 28) of
                        true -> xav_a64_sa_tc_read_info(Tc, Off, W, TcProbe);
                        false -> case ((B >= 0) andalso (B < 31) andalso (not ((Tcm band xav_bit(B)) =:= 0))) of
                            true -> {values, (512 bor xav_a64_sa_tc_out(Tc)), 4294967296};
                            false -> {values, xav_a64_p_get(B, P0, P1, P2, P3, P4, P5), 0}
                        end
                    end
                end
            end
        end
    end.

%% Update unboxed `sp-rel` (`sp - x29`, `<= 0` known or `1` unknown) and `sp-off` across a 1-source GPR/SP arithmetic op.
% local
% -spec xav_a64_sa_step_sp_alu(atom(), list(), integer(), integer(), integer(), any(), integer()) -> {integer(), any()}.
xav_a64_sa_step_sp_alu(Op, Ins, D, Sr, SpRel, SpOff, FnFl) ->
    case ((D =:= 29) andalso (Op =:= 'mov-rr') andalso (Sr =:= 31)) of
        true -> {values, 0, SpOff};
        false -> case ((D =:= 31) andalso (Op =:= 'mov-rr') andalso (Sr =:= 29)) of
            true -> {values, 0, SpOff};
            false -> case ((D =:= 31) andalso
                ((Op =:= 'add-i') orelse (Op =:= 'sub-i') orelse (Op =:= 'add-i12') orelse (Op =:= 'sub-i12')) andalso
                (Sr =:= 31) andalso
                (SpRel =< 0)) of
                true -> {values, al_wrap((SpRel + case (Op =:= 'add-i') of
    true -> xav_i3(Ins);
    false -> case (Op =:= 'sub-i') of
        true -> al_wrap((0 - xav_i3(Ins)));
        false -> case (Op =:= 'add-i12') of
            true -> al_wrap((4096 * xav_i3(Ins)));
            false -> al_wrap((-4096 * xav_i3(Ins)))
        end
    end
end)), SpOff};
                false -> case (D =:= 31) of
                    true -> {values, 1, SpOff};
                    false -> case (((Op =:= 'mov-rr') orelse
                            (Op =:= 'add-i') orelse
                            (Op =:= 'sub-i') orelse
                            (Op =:= 'add-i12') orelse
                            (Op =:= 'sub-i12')) andalso
                        ((Sr =:= 29) orelse
                            ((Sr =:= 31) andalso (SpRel =< 0)) orelse
                            ((not (SpOff =:= nil orelse SpOff =:= [])) andalso maps:is_key(Sr, SpOff)))) of
                        true -> Bo = case (Sr =:= 29) of
                            true -> 0;
                            false -> case (Sr =:= 31) of
                                true -> SpRel;
                                false -> maps:get(Sr, SpOff, nil)
                            end
                        end,
                        Dl = case (Op =:= 'mov-rr') of
                            true -> 0;
                            false -> case (Op =:= 'add-i') of
                                true -> xav_i3(Ins);
                                false -> case (Op =:= 'sub-i') of
                                    true -> al_wrap((0 - xav_i3(Ins)));
                                    false -> case (Op =:= 'add-i12') of
                                        true -> al_wrap((4096 * xav_i3(Ins)));
                                        false -> al_wrap((-4096 * xav_i3(Ins)))
                                    end
                                end
                            end
                        end,
                        S0 = case (SpOff =:= nil orelse SpOff =:= []) of
                            true -> nil;
                            false -> xav_a64_spoff_del(SpOff, D)
                        end,
                        {values, SpRel, al_put(case (S0 =:= nil orelse S0 =:= []) of
    true -> #{};
    false -> S0
end, D, al_wrap((Bo + Dl)))};
                        false -> case ((Op =:= 'sub-i') andalso
                            (D =:= 0) andalso
                            (xav_i3(Ins) =:= 5) andalso
                            al_truthy(fixnump(Sr)) andalso
                            (Sr >= 0) andalso
                            (Sr < 19) andalso
                            (not (SpOff =:= nil orelse SpOff =:= [])) andalso
                            maps:is_key(al_wrap((100 + Sr)), SpOff)) of
                            true -> V = maps:get(al_wrap((100 + Sr)), SpOff, nil),
                            S0_1 = xav_a64_spoff_del(SpOff, 0),
                            {values, SpRel, al_put(case (S0_1 =:= nil orelse S0_1 =:= []) of
    true -> #{};
    false -> S0_1
end, 201, V)};
                            false -> case (((Op =:= 'add-i') orelse (Op =:= 'add-i12')) andalso
                                al_truthy(fixnump(D)) andalso
                                (D >= 0) andalso
                                (D < 30) andalso
                                al_truthy(fixnump(Sr)) andalso
                                (not (SpOff =:= nil orelse SpOff =:= [])) andalso
                                (not (xav_a64_xstr_step_add(Op, Ins, al_map_get_or(SpOff, al_wrap((300 + Sr)), 0)) =:= 0))) of
                                true -> Nm = xav_a64_xstr_step_add(Op, Ins, al_map_get_or(SpOff, al_wrap((300 + Sr)), 0)),
                                S0_2 = xav_a64_spoff_del(SpOff, D),
                                {values, SpRel, al_put(case (S0_2 =:= nil orelse S0_2 =:= []) of
    true -> #{};
    false -> S0_2
end, al_wrap((300 + D)), Nm)};
                                false -> case ((Op =:= 'mov-rr') andalso
                                    al_truthy(fixnump(D)) andalso
                                    (D >= 0) andalso
                                    (D < 30) andalso
                                    al_truthy(fixnump(Sr)) andalso
                                    (not (SpOff =:= nil orelse SpOff =:= [])) andalso
                                    maps:is_key(al_wrap((300 + Sr)), SpOff)) of
                                    true -> S0_3 = xav_a64_spoff_del(SpOff, D),
                                    {values, SpRel, al_put(case (S0_3 =:= nil orelse S0_3 =:= []) of
    true -> #{};
    false -> S0_3
end, al_wrap((300 + D)), maps:get(al_wrap((300 + Sr)), SpOff, nil))};
                                    false -> case ((not ((FnFl band 2) =:= 0)) andalso
                                        (Op =:= 'mov-rr') andalso
                                        (D >= 19) andalso
                                        (D =< 25) andalso
                                        al_truthy(fixnump(Sr)) andalso
                                        (Sr >= 0) andalso
                                        (Sr < 19)) of
                                        true -> S0_4 = xav_a64_spoff_del(SpOff, D),
                                        {values, SpRel, al_put(case (S0_4 =:= nil orelse S0_4 =:= []) of
    true -> #{};
    false -> S0_4
end, al_wrap((100 + Sr)), D)};
                                        false -> case (SpOff =:= nil orelse SpOff =:= []) of
                                            true -> {values, SpRel, nil};
                                            false -> {values, SpRel, xav_a64_spoff_del(SpOff, D)}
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

%% Pack `(z0, wr-reg, z11, ok-wr)` into high bits of `spm` (bit 31 = `x0 == 0`; bits 32..36 = callee-saved reg `19..25`
%% proven writable when `x0 != 0`; bit 37 = `x11 == 0`; bits 38..42 = callee-saved reg already proven writable on all
%% paths reaching here), keeping low 31 bits `spm[0..30]` unchanged.
% local
% -spec xav_a64_spm_pack(integer(), integer(), integer(), integer(), integer()) -> integer().
xav_a64_spm_pack(Spm31, Z0, Wr, Z11, Okw) ->
    ((Spm31 band 2147483647) bor (case (Z0 =:= 0) of
    true -> 0;
    false -> 2147483648
end bor (al_wrap(((Wr band 31) bsl 32)) bor (case (Z11 =:= 0) of
    true -> 0;
    false -> 137438953472
end bor al_wrap(((Okw band 31) bsl 38)))))).

%% Update `spm`'s high `(z0, wr, z11, okw)` metadata across a GPR write to register `d`: `(movz 0 0 0)` or `(mov-rr 0 11)`
%% with `z11=1` sets `z0=1`; `(movz 0 1 0)` sets `wr=okw`; `(movz 11 0 0)` sets `z11=1`; `(cset 0 "ne")` after
%% `(cmp-i 0 0)` and `(and-r 0 0 _)` preserve `wr`.
% local
% -spec xav_a64_spm_meta_step(atom(), list(), list(), integer(), integer(), integer(), integer()) -> integer().
xav_a64_spm_meta_step(Op, Ins, Imap, S, I, Spm, D) ->
    Z0 = case ((Spm band 2147483648) =:= 0) of
        true -> 0;
        false -> 1
    end,
    Wr = ((Spm bsr 32) band 31),
    Z11 = case ((Spm band 137438953472) =:= 0) of
        true -> 0;
        false -> 1
    end,
    Okw = ((Spm bsr 38) band 31),
    Okw1 = case (D =:= Okw) of
        true -> 31;
        false -> Okw
    end,
    Nt5 = (Spm band 8796093022208),
    Nt51 = (Spm band 17592186044416),
    case (D =:= 0) of
        true -> Nt5b = case ((Op =:= movz) andalso
            (xav_i3(Ins) =:= 0) andalso
            al_truthy(fixnump(xav_i2(Ins))) andalso
            (not ((xav_i2(Ins) band 7) =:= 5)) andalso
            (not ((xav_i2(Ins) band 7) =:= 1))) of
            true -> 8796093022208;
            false -> 0
        end,
        ((Nt5b bor Nt51) bor case ((Op =:= movz) andalso (xav_i2(Ins) =:= 0) andalso (xav_i3(Ins) =:= 0)) of
    true -> xav_a64_spm_pack(Spm, 1, 31, Z11, Okw1);
    false -> case ((Op =:= movz) andalso (xav_i2(Ins) =:= 1) andalso (xav_i3(Ins) =:= 0)) of
        true -> xav_a64_spm_pack(Spm, 0, Okw1, Z11, Okw1);
        false -> case ((Op =:= 'mov-rr') andalso (xav_i2(Ins) =:= 11) andalso (Z11 =:= 1)) of
            true -> xav_a64_spm_pack(Spm, 1, 31, Z11, Okw1);
            false -> case ((Op =:= 'mov-rr') andalso
                al_truthy(fixnump(xav_i2(Ins))) andalso
                (xav_i2(Ins) >= 0) andalso
                (xav_i2(Ins) < 30) andalso
                (xav_a64_sa_find_k48(
                    Imap,
                    al_wrap((I - 1)),
                    case (al_wrap((I - 20)) > 0) of
                        true -> al_wrap((I - 20));
                        false -> 0
                    end,
                    xav_i2(Ins)
                ) =:= 0)) of
                true -> xav_a64_spm_pack(Spm, 1, 31, Z11, Okw1);
                false -> case ((Op =:= cset) andalso
                    (xav_i2(Ins) =:= "ne") andalso
                    (Wr < 31) andalso
                    (I > S) andalso
                    al_truthy(begin
                        Pv = al_at(Imap, al_wrap((I - 1))),
                        ((al_car(Pv) =:= 'cmp-i') andalso (xav_i1(Pv) =:= 0) andalso (xav_i2(Pv) =:= 0))
                    end)) of
                    true -> xav_a64_spm_pack(Spm, 0, Wr, Z11, Okw1);
                    false -> case ((Op =:= 'and-r') andalso (Wr < 31) andalso ((xav_i2(Ins) =:= 0) orelse (xav_i3(Ins) =:= 0))) of
                        true -> xav_a64_spm_pack(Spm, 0, Wr, Z11, Okw1);
                        false -> xav_a64_spm_pack(Spm, 0, 31, Z11, Okw1)
                    end
                end
            end
        end
    end
end);
        false -> case (D =:= 1) of
            true -> (Spm band 17592186044415);
            false -> case (D =:= 11) of
                true -> ((Nt5 bor Nt51) bor xav_a64_spm_pack(
    Spm,
    Z0,
    case (D =:= Wr) of
        true -> 31;
        false -> Wr
    end,
    case ((Op =:= movz) andalso (xav_i2(Ins) =:= 0) andalso (xav_i3(Ins) =:= 0)) of
        true -> 1;
        false -> 0
    end,
    Okw1
));
                false -> case ((D =:= Wr) orelse (D =:= Okw)) of
                    true -> ((Nt5 bor Nt51) bor xav_a64_spm_pack(
    Spm,
    Z0,
    case (D =:= Wr) of
        true -> 31;
        false -> Wr
    end,
    Z11,
    Okw1
));
                    false -> Spm
                end
            end
        end
    end.

%% Resolve `(values wr-reg wr-slot)` for `(bl "rt_w1d_vec_writable")` at `imap[i]` following `(sub-i 0 r 5)`:
%% returns `wr-reg` in `19..25` directly or via `sp-off[100+r]` alias, and `wr-slot < 0` when `sp-off[100+r]` names a
%% spilled `x29` frame slot.
% local
% -spec xav_a64_sa_bl_wr_info(any(), list(), integer(), integer(), any()) -> {integer(), integer()}.
xav_a64_sa_bl_wr_info(Tgt, Imap, S, I, SpOff) ->
    case ((Tgt =:= "rt_w1d_vec_writable") andalso (I > S)) of
        true ->
            Pv = al_at(Imap, al_wrap((I - 1))),
            case ((al_car(Pv) =:= 'sub-i') andalso
                (xav_i1(Pv) =:= 0) andalso
                (xav_i3(Pv) =:= 5) andalso
                al_truthy(fixnump(xav_i2(Pv)))) of
                true ->
                    R = xav_i2(Pv),
                    case ((R >= 19) andalso (R =< 25)) of
                        true -> {values, R, 0};
                        false -> case ((not (SpOff =:= nil orelse SpOff =:= [])) andalso maps:is_key(201, SpOff)) of
                            true -> V = maps:get(201, SpOff, nil),
                            case (V < 0) of
                                true -> {values, 31, V};
                                false -> {values, V, 0}
                            end;
                            false -> case ((R >= 0) andalso
                                (R < 19) andalso
                                (not (SpOff =:= nil orelse SpOff =:= [])) andalso
                                maps:is_key(al_wrap((100 + R)), SpOff)) of
                                true -> V_1 = maps:get(al_wrap((100 + R)), SpOff, nil),
                                case (V_1 < 0) of
                                    true -> {values, 31, V_1};
                                    false -> {values, V_1, 0}
                                end;
                                false -> {values, 31, 0}
                            end
                        end
                    end;
                false -> {values, 31, 0}
            end;
        false -> {values, 31, 0}
    end.

%% Return callee-saved register `v` (19..25) when `bl "rt_w1d_vec_writable"` at `imap[i]` directly follows `(sub-i 0 v 5)`;
%% else `31` (none).
% -spec xav_a64_sa_bl_wr_reg(any(), list(), integer(), integer()) -> integer().
xav_a64_sa_bl_wr_reg(Tgt, Imap, S, I) ->
    {values, Wr, _Sl} = xav_a64_sa_bl_wr_info(Tgt, Imap, S, I, nil),
    Wr.

%% Step a non-tail `bl` or `blr` call in `xav-a64-sa-blk-step`, returning `(values call-vec acc1)`.
% local
% -spec xav_a64_sa_step_call(list(), atom(), list(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), any(), any(), integer(), any(), list()) -> {list(), list()}.
xav_a64_sa_step_call(Fctx, Op, Ins, S, I, P0, P1, Fp0, Fp1, Fph, Spm, Tcm, Tc, SpSa, SpUnk, SpOff, Acc) ->
    Imap = al_at(Fctx, 0),
    IsBl = (Op =:= bl),
    Tgt = case al_truthy(IsBl) of
        true -> xav_i1(Ins);
        false -> nil
    end,
    {values, _U, Sv, RtPm} = case al_truthy(IsBl) of
        true -> xav_a64_sa_resolve_tgt(Tgt, al_at(Fctx, 2), al_at(Fctx, 3), al_at(Fctx, 5), al_at(Fctx, 7), Imap, I);
        false ->
            Ar = xav_a64_sa_ind_call_arity(
                Imap,
                al_wrap((I - 1)),
                case (al_wrap((I - 16)) > S) of
                    true -> al_wrap((I - 16));
                    false -> S
                end
            ),
            Cs = xav_a64_sa_cstin_for(al_at(Fctx, 5), al_at(Fctx, 7), Ar),
            {values, nil, al_vec([
    al_at(Fctx, 3),
    0,
    0,
    0,
    0,
    Cs,
    -281474976710657,
    case ((Cs band 512) =:= 0) of
        true -> 0;
        false -> 8589934591
    end
]), 0}
    end,
    StP = case al_truthy(IsBl) of
        true ->
            ((Tgt =:= "rt_call_clo") orelse (Tgt =:= "rt_b_funcall") orelse (Tgt =:= "rt_b_apply"));
        false -> nil
    end,
    {values, Np0a, Np1, Nfp0, Nfp1, Nfph, Ntc, Nstin, Ptcr} = xav_a64_sa_call_effect(
        Sv,
        RtPm,
        P0,
        P1,
        Fp0,
        Fp1,
        Fph,
        Tc,
        StP,
        case al_truthy(StP) of
            true ->
                xav_a64_sa_staged_prov(
                    Tgt,
                    Imap,
                    S,
                    I,
                    case (Sv =:= nil orelse Sv =:= []) of
                        true -> 0;
                        false -> (al_at(Sv, 5) band 1023)
                    end,
                    SpSa,
                    SpUnk,
                    SpOff
                );
            false -> 0
        end,
        al_at(Fctx, 6)
    ),
    Np0 = case (al_truthy(IsBl) andalso
        ((Tgt =:= "rt_b_at") orelse (Tgt =:= "rt_b_vec_ref")) andalso
        ((P0 band 1023) =:= 0) andalso
        ((not ((Spm band 8796093022208) =:= 0)) orelse al_truthy(xav_a64_tcm_nt5_p(Tcm, 0)))) of
        true -> 0;
        false -> Np0a
    end,
    {values, Wr, Wsl} = case al_truthy(IsBl) of
        true -> xav_a64_sa_bl_wr_info(Tgt, Imap, S, I, SpOff);
        false -> {values, 31, 0}
    end,
    Acc0 = case (Nstin =:= 0) of
        true -> Acc;
        false -> al_put(Acc, 5, (al_at(Acc, 5) bor Nstin))
    end,
    Acc1 = case (Ptcr =:= 0) of
        true -> Acc0;
        false -> al_put(Acc0, 7, xav_a64_sa_tr_or(al_at(Acc0, 7), Ptcr))
    end,
    Nt5 = case ((is_tuple(Sv) andalso element(1, Sv) =:= al_vec) andalso
        ((al_at(Sv, 0) band 2199023255552) =:= 0) andalso
        al_truthy(xav_a64_sa_in_nt5_p((al_at(Sv, 1) band 1023), P0, P1, Fp0, Fp1, Fph, Tc, Tcm))) of
        true -> 8796093022208;
        false -> 0
    end,
    Nt51 = case ((is_tuple(Sv) andalso element(1, Sv) =:= al_vec) andalso
        ((al_at(Sv, 0) band 4398046511104) =:= 0) andalso
        al_truthy(xav_a64_sa_in_nt5_p(((al_at(Sv, 1) bsr 10) band 1023), P0, P1, Fp0, Fp1, Fph, Tc, Tcm))) of
        true -> 17592186044416;
        false -> 0
    end,
    Spm1 = (xav_a64_spm_pack(((Spm band 1073217536) bor 536870912), 0, Wr, 0, ((Spm bsr 38) band 31)) bor (Nt5 bor Nt51)),
    Nhi = (((Tcm bsr 30) band 536346624) bor (case ((not (Nt5 =:= 0)) orelse ((Np0 band 2047) =:= 0)) of
    true -> 1;
    false -> 0
end bor case ((not (Nt51 =:= 0)) orelse (((Np0 bsr 12) band 2047) =:= 0)) of
    true -> 2;
    false -> 0
end)),
    Tcm1 = ((((Tcm band 1073741823) band 1073217536) bor 268435456) bor al_wrap((Nhi bsl 30))),
    So0 = case (SpOff =:= nil orelse SpOff =:= []) of
        true -> nil;
        false -> xav_a64_spoff_del_mask(SpOff, 524287)
    end,
    So1 = case (Wsl < 0) of
        true ->
            al_put(case (So0 =:= nil orelse So0 =:= []) of
    true -> #{};
    false -> So0
end, 200, Wsl);
        false -> So0
    end,
    {values, al_vec([Np0, Np1, Nfp0, Nfp1, Nfph, Spm1, Tcm1, Ntc, So1]), Acc1}.

%% Step a terminator branch (`b`, `bcond`, `cbz`, `cbnz`, `tbz`, `tbnz`, `br`) in `xav-a64-sa-blk-step`, folding
%% direct or indirect tail transfers into `acc` and returning `(values st-out acc1 dead-p)`.
% local
% -spec xav_a64_sa_step_branch(list(), atom(), list(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), any(), any(), integer(), integer(), any(), integer(), list()) -> {list(), list(), boolean()}.
xav_a64_sa_step_branch(Fctx, Op, Ins, S, I, P0, P1, P2, P3, P4, P5, Fp0, Fp1, Fph, Spm, Tcm, Tc, SpSa, SpUnk, SpRel, SpOff, X0k, Acc) ->
    Imap = al_at(Fctx, 0),
    StOut = al_vec([P0, P1, P2, P3, P4, P5, Fp0, Fp1, Fph, Spm, Tcm, Tc, SpSa, SpUnk, SpRel, SpOff, X0k]),
    case (Op =:= br) of
        true ->
            case (al_truthy(xav_a64_match_jtbl_br_p(Imap, I, xav_i1(Ins))) orelse
                (xav_a64_catch_unwind_len(Imap, S, al_wrap((I + 1))) > 0)) of
                true -> {values, StOut, Acc, true};
                false ->
                    Ar = xav_a64_sa_ind_call_arity(
                        Imap,
                        al_wrap((I - 1)),
                        case (al_wrap((I - 16)) > S) of
                            true -> al_wrap((I - 16));
                            false -> S
                        end
                    ),
                    Cs = xav_a64_sa_cstin_for(al_at(Fctx, 5), al_at(Fctx, 7), Ar),
                    {values, Np0, Np1, Nfp0, Nfp1, Nfph, Ntc, Nstin, Ptcr} = xav_a64_sa_call_effect(
                        al_vec([
                            al_at(Fctx, 3),
                            0,
                            0,
                            0,
                            0,
                            Cs,
                            -281474976710657,
                            case ((Cs band 512) =:= 0) of
                                true -> 0;
                                false -> 8589934591
                            end
                        ]),
                        0,
                        P0,
                        P1,
                        Fp0,
                        Fp1,
                        Fph,
                        Tc,
                        nil,
                        0,
                        al_at(Fctx, 6)
                    ),
                    Acc0 = case (Nstin =:= 0) of
                        true -> Acc;
                        false -> al_put(Acc, 5, (al_at(Acc, 5) bor Nstin))
                    end,
                    Acc0b = case (Ptcr =:= 0) of
                        true -> Acc0;
                        false -> al_put(Acc0, 7, xav_a64_sa_tr_or(al_at(Acc0, 7), Ptcr))
                    end,
                    Nt5 = (((al_at(Fctx, 3) band 2199023255552) =:= 0) andalso ((Np0 band 1023) =:= 0)),
                    Nt51 = (((al_at(Fctx, 3) band 4398046511104) =:= 0) andalso (((Np0 bsr 12) band 1023) =:= 0)),
                    Acc1 = xav_a64_sa_acc_ret(
                        Np0,
                        Np1,
                        Nfp0,
                        Nfp1,
                        Nfph,
                        Ntc,
                        -281474976710657,
                        Nt5,
                        Nt51,
                        al_at(Fctx, 4),
                        Acc0b
                    ),
                    {values, StOut, Acc1, true}
            end;
        false ->
            Tgt = case Op of
                b -> xav_i1(Ins);
                AlCase_1 when AlCase_1 =:= tbz; AlCase_1 =:= tbnz -> xav_i3(Ins);
                _ -> xav_i2(Ins)
            end,
            case (is_list(Tgt) andalso
                (not maps:is_key(xav_lbl_key(Tgt), al_at(Fctx, 1))) andalso
                (not al_truthy(xav_a64_trap_lbl_p(Tgt)))) of
                true ->
                    {values, _U, Sv, RtPm} = xav_a64_sa_resolve_tgt(Tgt, al_at(Fctx, 2), al_at(Fctx, 3), al_at(Fctx, 5), al_at(Fctx, 7), Imap, I),
                    StP = ((Tgt =:= "rt_call_clo") orelse (Tgt =:= "rt_b_funcall") orelse (Tgt =:= "rt_b_apply")),
                    {values, Np0_1, Np1_1, Nfp0_1, Nfp1_1, Nfph_1, Ntc_1, Nstin_1, Ptcr_1} = xav_a64_sa_call_effect(
                        Sv,
                        RtPm,
                        P0,
                        P1,
                        Fp0,
                        Fp1,
                        Fph,
                        Tc,
                        StP,
                        case al_truthy(StP) of
                            true ->
                                xav_a64_sa_staged_prov(
                                    Tgt,
                                    Imap,
                                    S,
                                    I,
                                    case (Sv =:= nil orelse Sv =:= []) of
                                        true -> 0;
                                        false -> (al_at(Sv, 5) band 1023)
                                    end,
                                    SpSa,
                                    SpUnk,
                                    SpOff
                                );
                            false -> 0
                        end,
                        al_at(Fctx, 6)
                    ),
                    Acc0_1 = case (Nstin_1 =:= 0) of
                        true -> Acc;
                        false -> al_put(Acc, 5, (al_at(Acc, 5) bor Nstin_1))
                    end,
                    Acc0b_1 = case (Ptcr_1 =:= 0) of
                        true -> Acc0_1;
                        false -> al_put(Acc0_1, 7, xav_a64_sa_tr_or(al_at(Acc0_1, 7), Ptcr_1))
                    end,
                    Tk = case ((is_tuple(Sv) andalso element(1, Sv) =:= al_vec) andalso (al_len(Sv) >= 7)) of
                        true -> al_at(Sv, 6);
                        false -> -281474976710657
                    end,
                    Nt5_1 = case (is_tuple(Sv) andalso element(1, Sv) =:= al_vec) of
                        true ->
                            case ((al_at(Sv, 0) band 2199023255552) =:= 0) of
                                true ->
                                    xav_a64_sa_in_nt5_p((al_at(Sv, 1) band 1023), P0, P1, Fp0, Fp1, Fph, Tc, Tcm);
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Nt51_1 = case (is_tuple(Sv) andalso element(1, Sv) =:= al_vec) of
                        true ->
                            case ((al_at(Sv, 0) band 4398046511104) =:= 0) of
                                true ->
                                    xav_a64_sa_in_nt5_p(((al_at(Sv, 1) bsr 10) band 1023), P0, P1, Fp0, Fp1, Fph, Tc, Tcm);
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Acc1_1 = xav_a64_sa_acc_ret(
                        Np0_1,
                        Np1_1,
                        Nfp0_1,
                        Nfp1_1,
                        Nfph_1,
                        Ntc_1,
                        Tk,
                        Nt5_1,
                        Nt51_1,
                        al_at(Fctx, 4),
                        Acc0b_1
                    ),
                    {values, StOut, Acc1_1, (Op =:= b)};
                false ->
                    {values, StOut, Acc, case (Op =:= b) of
    true ->
        case is_list(Tgt) of true -> xav_a64_trap_lbl_p(Tgt); false -> nil end;
    false -> nil
end}
            end
    end.

%% Step `(spm, sp-off, tcm)` across `(adr-lbl d lbl)` or `(adr-lbl-add d lbl add)` in `xav-a64-sa-blk-step`.
% local
% -spec xav_a64_sa_step_adr(atom(), list(), list(), integer(), integer(), integer(), any(), integer(), xai_str_int_map(), integer()) -> {integer(), any(), integer()}.
xav_a64_sa_step_adr(Op, Ins, Imap, S, I, Spm, SpOff, Tcm, Xlens, FnFl) ->
    D = xav_i1(Ins),
    Spm0 = case ((not ((FnFl band 2) =:= 0)) orelse (D =:= 0) orelse (D =:= 1) orelse (D =:= 11)) of
        true -> xav_a64_spm_meta_step(Op, Ins, Imap, S, I, Spm, D);
        false -> Spm
    end,
    NtOk = ((Op =:= 'adr-lbl') orelse
        ((not ((xav_i3(Ins) band 7) =:= 5)) andalso (not ((xav_i3(Ins) band 7) =:= 1)))),
    Spm1 = case (D =:= 0) of
        true -> case al_truthy(NtOk) of
            true -> (Spm0 bor 8796093022208);
            false -> (Spm0 band 26388279066623)
        end;
        false -> case (D =:= 1) of
            true -> case al_truthy(NtOk) of
                true -> (Spm0 bor 17592186044416);
                false -> (Spm0 band 17592186044415)
            end;
            false -> Spm0
        end
    end,
    So0 = case (SpOff =:= nil orelse SpOff =:= []) of
        true -> nil;
        false -> xav_a64_spoff_del(SpOff, D)
    end,
    So1 = case ((Op =:= 'adr-lbl-add') andalso
        al_truthy(fixnump(D)) andalso
        (D >= 0) andalso
        (D < 30) andalso
        (xav_i3(Ins) =:= 2) andalso
        is_list(xav_i2(Ins)) andalso
        al_truthy(xav_amir_user_ns_p(xav_i2(Ins), "xstr_"))) of
        true -> Bl = al_map_get_or(Xlens, xav_i2(Ins), -1),
        case ((Bl > 0) andalso (Bl =< 16777215)) of
            true ->
                al_put(case (So0 =:= nil orelse So0 =:= []) of
    true -> #{};
    false -> So0
end, al_wrap((300 + D)), al_wrap((-281474976720000 - Bl)));
            false -> So0
        end;
        false -> case ((Op =:= 'adr-lbl') andalso
            al_truthy(fixnump(D)) andalso
            (D >= 0) andalso
            (D < 30) andalso
            is_list(xav_i2(Ins)) andalso
            al_truthy(xav_amir_user_ns_p(xav_i2(Ins), "xba_dfk_"))) of
            true -> al_put(case (So0 =:= nil orelse So0 =:= []) of
    true -> #{};
    false -> So0
end, al_wrap((300 + D)), -281474976710667);
            false -> So0
        end
    end,
    Tcm1 = case al_truthy(fixnump(D)) of
        true -> xav_a64_tcm_set_nt5(Tcm, D, NtOk);
        false -> Tcm
    end,
    {values, Spm1, So1, Tcm1}.

%% Build merged `(100..104)` discriminant correlation preserving `ca`'s correlation against `cb`/`eb`/`sa-b`, or nil.
% -spec xav_a64_merge_disc_keep(xai_int_int_map(), xai_int_int_map(), xai_int_int_map(), xai_int_int_map(), integer()) -> any().
xav_a64_merge_disc_keep(C1, Ca, Cb, Eb, SaB) ->
    case (not (maps:is_key(100, Ca) andalso maps:is_key(101, Ca))) of
        true -> nil;
        false ->
            K = maps:get(100, Ca, nil),
            W = maps:get(101, Ca, nil),
            Dr0 = al_map_get_or(Ca, 102, 0),
            Dm = al_map_get_or(Ca, 104, xav_bit(Dr0)),
            CleanB = case (W < 0) of
                true -> ((al_map_get_or(Eb, W, 0) band 18) =:= 0);
                false -> ((SaB band W) =:= 0)
            end,
            SameB = (maps:is_key(100, Cb) andalso
                maps:is_key(101, Cb) andalso
                (maps:get(100, Cb, nil) =:= K) andalso
                (maps:get(101, Cb, nil) =:= W)),
            Dmb = case al_truthy(SameB) of
                true -> (Dm band al_map_get_or(Cb, 104, xav_bit(al_map_get_or(Cb, 102, 0))));
                false -> 0
            end,
            Mr = xav_a64_disc_match_dr(Dm, Cb, K),
            Ndm = case al_truthy(CleanB) of
                true -> Dm;
                false -> case (Dmb > 0) of
                    true -> Dmb;
                    false -> case (Mr >= 0) of
                        true -> xav_bit(Mr);
                        false -> 0
                    end
                end
            end,
            case (Ndm =:= 0) of
                true -> nil;
                false ->
                    Dr = case (not ((Ndm band xav_bit(Dr0)) =:= 0)) of
                        true -> Dr0;
                        false -> xav_a64_first_bit(Ndm, 0)
                    end,
                    M0 = al_put(al_put(al_put(C1, 100, K), 101, W), 102, Dr),
                    M = case (not (Ndm =:= xav_bit(Dr))) of
                        true -> al_put(M0, 104, Ndm);
                        false -> M0
                    end,
                    case (maps:is_key(103, Ca) andalso
                        al_truthy(begin
                            Sw = maps:get(103, Ca, nil),
                            case ((al_map_get_or(Eb, Sw, 0) band 18) =:= 0) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case case al_truthy(SameB) of
                                        true ->
                                            ((Dmb > 0) andalso
                                                ((Ndm band (Dmb bxor 1073741823)) =:= 0) andalso
                                                maps:is_key(103, Cb) andalso
                                                (maps:get(103, Cb, nil) =:= Sw));
                                        false -> nil
                                    end of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            case (Ndm =:= xav_bit(Dr)) of
                                                true ->
                                                    case maps:is_key(Dr, Cb) of
                                                        true ->
                                                            case al_truthy(xav_a64_k48_p(maps:get(Dr, Cb, nil))) of
                                                                true ->
                                                                    (maps:get(Dr, Cb, nil) =:= K);
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end
                                    end
                            end
                        end)) of
                        true -> al_put(M, 103, maps:get(103, Ca, nil));
                        false -> M
                    end
            end
    end.

%% Find a register `r` in 30-bit mask `dm` whose exact 48-bit constant in `cb` equals `k`, or `-1`.
% -spec xav_a64_disc_match_dr(integer(), xai_int_int_map(), integer()) -> integer().
xav_a64_disc_match_dr(Dm, Cb, K) ->
    case (Dm =:= 0) of
        true -> -1;
        false ->
            R = xav_a64_first_bit(Dm, 0),
            case (maps:is_key(R, Cb) andalso
                al_truthy(xav_a64_k48_p(maps:get(R, Cb, nil))) andalso
                (maps:get(R, Cb, nil) =:= K)) of
                true -> R;
                false -> xav_a64_disc_match_dr((Dm band al_wrap((Dm - 1))), Cb, K)
            end
    end.

%% Record `(100 -> k-err, 101 -> 1<<d, 102 -> d1)` in `nc` when `imap[idx-1..idx]` is a paired same-condition `csel`
%% (`csel d1 t1 f1 cc; csel d s1 s2 cc`) choosing between two distinct 48-bit constants `(kt, kf)` in `d1` and one
%% static-tainted vs one clean arm in `d`.
% -spec xav_a64_csel_disc_consts(list(), list(), list(), xai_int_int_map(), integer()) -> xai_int_int_map().
xav_a64_csel_disc_consts(Ins, St, Ctx, Nc, Idx) ->
    Imap = al_at(Ctx, 3),
    D = xav_i1(Ins),
    S1 = xav_i2(Ins),
    S2 = xav_i3(Ins),
    Cc = xav_i4(Ins),
    case (not ((Idx > 0) andalso
        (is_tuple(Imap) andalso element(1, Imap) =:= al_vec) andalso
        is_list(Cc) andalso
        al_truthy(fixnump(D)) andalso
        (D >= 0) andalso
        (D < 30))) of
        true -> Nc;
        false ->
            Pv = al_at(Imap, al_wrap((Idx - 1))),
            case (not ((al_car(Pv) =:= csel) andalso (xav_i4(Pv) =:= Cc))) of
                true -> Nc;
                false ->
                    D1 = xav_i1(Pv),
                    T1 = xav_i2(Pv),
                    F1 = xav_i3(Pv),
                    case (not (al_truthy(fixnump(D1)) andalso
                        (D1 >= 0) andalso
                        (D1 < 30) andalso
                        (not (D1 =:= D)) andalso
                        (not (D1 =:= S1)) andalso
                        (not (D1 =:= S2)) andalso
                        al_truthy(fixnump(T1)) andalso
                        (T1 >= 0) andalso
                        (T1 < 30) andalso
                        al_truthy(fixnump(F1)) andalso
                        (F1 >= 0) andalso
                        (F1 < 30))) of
                        true -> Nc;
                        false ->
                            Lim = case (al_wrap((Idx - 16)) > 0) of
                                true -> al_wrap((Idx - 16));
                                false -> 0
                            end,
                            Kt = xav_a64_sa_find_k48(Imap, al_wrap((Idx - 2)), Lim, T1),
                            Kf = xav_a64_sa_find_k48(Imap, al_wrap((Idx - 2)), Lim, F1),
                            Sa = ((al_at(St, 25) band 1073741823) bor (al_at(St, 25) bsr 30)),
                            TSa = case al_truthy(fixnump(S1)) of
                                true ->
                                    ((S1 >= 0) andalso (S1 < 30) andalso (not ((Sa band xav_bit(S1)) =:= 0)));
                                false -> nil
                            end,
                            FSa = case al_truthy(fixnump(S2)) of
                                true ->
                                    ((S2 >= 0) andalso (S2 < 30) andalso (not ((Sa band xav_bit(S2)) =:= 0)));
                                false -> nil
                            end,
                            case (not (al_truthy(xav_a64_k48_p(Kt)) andalso al_truthy(xav_a64_k48_p(Kf)) andalso (not (Kt =:= Kf)))) of
                                true -> Nc;
                                false -> case ((not al_truthy(TSa)) andalso al_truthy(FSa)) of
                                    true -> al_put(al_put(al_put(xav_a64_del_disc_consts(Nc), 100, Kf), 101, xav_bit(D)), 102, D1);
                                    false -> case (al_truthy(TSa) andalso (not al_truthy(FSa))) of
                                        true -> al_put(al_put(al_put(xav_a64_del_disc_consts(Nc), 100, Kt), 101, xav_bit(D)), 102, D1);
                                        false -> Nc
                                    end
                                end
                            end
                    end
            end
    end.

%% Record `(391 -> k-err, 392 -> 1<<d, 393 -> d1)` in `so0` when `imap[i-1..i]` is a paired same-condition `csel`
%% (`csel d1 t1 f1 cc; csel d s1 s2 cc`) choosing between two distinct 48-bit constants `(kt, kf)` in `d1` and one
%% static-generated (`gen` bit 10) vs one non-`gen` arm in `d`.
% local
% -spec xav_a64_sa_csel_pair_so(list(), integer(), integer(), integer(), any(), any(), any(), integer(), integer(), integer(), integer(), integer(), integer(), any()) -> any().
xav_a64_sa_csel_pair_so(Imap, S, I, D, S1, S2, Cc, P0, P1, P2, P3, P4, P5, So0) ->
    case ((I =< S) orelse (not is_list(Cc))) of
        true -> So0;
        false ->
            Pv = al_at(Imap, al_wrap((I - 1))),
            case (not ((al_car(Pv) =:= csel) andalso (xav_i4(Pv) =:= Cc))) of
                true -> So0;
                false ->
                    D1 = xav_i1(Pv),
                    T1 = xav_i2(Pv),
                    F1 = xav_i3(Pv),
                    case (not (al_truthy(fixnump(D1)) andalso
                        (D1 >= 0) andalso
                        (D1 < 30) andalso
                        (not (D1 =:= D)) andalso
                        (not (D1 =:= S1)) andalso
                        (not (D1 =:= S2)) andalso
                        al_truthy(fixnump(T1)) andalso
                        (T1 >= 0) andalso
                        (T1 < 30) andalso
                        al_truthy(fixnump(F1)) andalso
                        (F1 >= 0) andalso
                        (F1 < 30))) of
                        true -> So0;
                        false ->
                            Lim = case (al_wrap((I - 16)) > S) of
                                true -> al_wrap((I - 16));
                                false -> S
                            end,
                            Kt = xav_a64_sa_find_k48(Imap, al_wrap((I - 2)), Lim, T1),
                            Kf = xav_a64_sa_find_k48(Imap, al_wrap((I - 2)), Lim, F1),
                            G1 = (xav_a64_p_get(S1, P0, P1, P2, P3, P4, P5) band 1024),
                            G2 = (xav_a64_p_get(S2, P0, P1, P2, P3, P4, P5) band 1024),
                            case (not (al_truthy(xav_a64_k48_p(Kt)) andalso al_truthy(xav_a64_k48_p(Kf)) andalso (not (Kt =:= Kf)))) of
                                true -> So0;
                                false -> case ((G1 =:= 0) andalso (not (G2 =:= 0))) of
                                    true -> al_put(al_put(al_put(case (So0 =:= nil orelse So0 =:= []) of
    true -> #{};
    false -> So0
end, 391, Kf), 392, xav_bit(D)), 393, D1);
                                    false -> case ((not (G1 =:= 0)) andalso (G2 =:= 0)) of
                                        true -> al_put(al_put(al_put(case (So0 =:= nil orelse So0 =:= []) of
    true -> #{};
    false -> So0
end, 391, Kt), 392, xav_bit(D)), 393, D1);
                                        false -> So0
                                    end
                                end
                            end
                    end
            end
    end.

%% Step one 2-source GPR ALU / `csel` instruction in `xav-a64-sa-blk-step`, returning `(values v spm1 tcm1 so1 xk1)`.
% local
% -spec xav_a64_sa_step_alu2(any(), list(), list(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), any(), integer(), boolean()) -> {integer(), integer(), integer(), any(), integer()}.
xav_a64_sa_step_alu2(Op, Ins, Imap, S, I, D, P0, P1, P2, P3, P4, P5, Spm, Tcm, SpOff, X0k, HasWr) ->
    S1 = xav_i2(Ins),
    S2 = xav_i3(Ins),
    Db = xav_bit(D),
    K = (Db bxor 2147483647),
    Bm = (case (al_truthy(fixnump(S1)) andalso (S1 >= 0) andalso (S1 < 31)) of
    true -> xav_bit(S1);
    false -> 0
end bor case (al_truthy(fixnump(S2)) andalso (S2 >= 0) andalso (S2 < 31)) of
    true -> xav_bit(S2);
    false -> 0
end),
    V = (xav_a64_p_get(S1, P0, P1, P2, P3, P4, P5) bor xav_a64_p_get(S2, P0, P1, P2, P3, P4, P5)),
    Ns0 = ((Spm band (K bor 35182224605184)) bor 536870912),
    Ns1 = case ((not ((Spm band Bm) =:= 0)) orelse (S1 =:= 31) orelse (S2 =:= 31)) of
        true -> (Ns0 bor Db);
        false -> Ns0
    end,
    Ns = case (al_truthy(HasWr) orelse (D =:= 0) orelse (D =:= 1) orelse (D =:= 11)) of
        true -> xav_a64_spm_meta_step(Op, Ins, Imap, S, I, Ns1, D);
        false -> Ns1
    end,
    Nt0 = (((Tcm band 1073741823) band K) bor (268435456 bor (Tcm band 576460751229681664))),
    Tcm1 = xav_a64_sa_csel_tcm(
        Op,
        D,
        S1,
        S2,
        P0,
        P1,
        P2,
        P3,
        P4,
        P5,
        case (not (((Tcm band 1073741823) band Bm) =:= 0)) of
            true -> (Nt0 bor Db);
            false -> Nt0
        end
    ),
    So0 = case (SpOff =:= nil orelse SpOff =:= []) of
        true -> nil;
        false -> xav_a64_spoff_del(SpOff, D)
    end,
    So1 = case (Op =:= csel) of
        true -> xav_a64_sa_csel_pair_so(Imap, S, I, D, S1, S2, xav_i4(Ins), P0, P1, P2, P3, P4, P5, So0);
        false -> So0
    end,
    {values, V, Ns, Tcm1, So1, case (D =:= 0) of
    true -> -281474976710657;
    false -> X0k
end}.

%% Compute `x0k` after a 1-source ALU op writing `d` from `sr` (propagating `sp-off[390]` on `mov-rr 0 1` across blocks).
% local
% -spec xav_a64_sa_alu1_x0k(atom(), integer(), any(), list(), integer(), any(), integer()) -> integer().
xav_a64_sa_alu1_x0k(Op, D, Sr, Imap, I, SpOff, X0k) ->
    case (not (D =:= 0)) of
        true -> X0k;
        false -> case ((Op =:= 'mov-rr') andalso
            (Sr =:= 1) andalso
            (not (SpOff =:= nil orelse SpOff =:= [])) andalso
            maps:is_key(390, SpOff)) of
            true -> maps:get(390, SpOff, nil);
            false -> case ((Op =:= 'mov-rr') andalso al_truthy(fixnump(Sr)) andalso (Sr >= 0) andalso (Sr < 30)) of
                true -> xav_a64_sa_find_k48(
                    Imap,
                    al_wrap((I - 1)),
                    case (al_wrap((I - 12)) > 0) of
                        true -> al_wrap((I - 12));
                        false -> 0
                    end,
                    Sr
                );
                false -> -281474976710657
            end
        end
    end.

%% Resolve `x1` error-discriminant `x0` constant at `ret`: direct `x0k`, else `sp-off[391]` when `(391, 392, 393=0)` covers `x1`.
% local
% -spec xav_a64_sa_ret_errk(integer(), any()) -> integer().
xav_a64_sa_ret_errk(X0k, SpOff) ->
    case al_truthy(xav_a64_k48_p(X0k)) of
        true -> X0k;
        false -> case ((not (SpOff =:= nil orelse SpOff =:= [])) andalso
            maps:is_key(391, SpOff) andalso
            maps:is_key(392, SpOff) andalso
            (al_map_get_or(SpOff, 393, 1) =:= 0) andalso
            (not ((maps:get(392, SpOff, nil) band 2) =:= 0))) of
            true -> maps:get(391, SpOff, nil);
            false -> X0k
        end
    end.

%% Step provenance state across block `imap[i..e)` (where `fctx` is `(vec imap l2b sums clo-gen ret-m clo-stin tc-probe clo-astin)`),
%% accumulating return, downward-store, TC-read, and `x0`-discriminant summary into 8-vec `acc`.
% local
% -spec xav_a64_sa_blk_step(list(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), any(), any(), integer(), integer(), any(), integer(), list()) -> {list(), list(), boolean()}.
xav_a64_sa_blk_step(Fctx, S, I, E, P0, P1, P2, P3, P4, P5, Fp0, Fp1, Fph, Spm, Tcm, Tc, SpSa, SpUnk, SpRel, SpOff, X0k, Acc) ->
    case (I >= E) of
        true -> {values, al_vec([P0, P1, P2, P3, P4, P5, Fp0, Fp1, Fph, Spm, Tcm, Tc, SpSa, SpUnk, SpRel, SpOff, X0k]), Acc, nil};
        false ->
            Imap = al_at(Fctx, 0),
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            FnFl = al_at(Fctx, 9),
            IsRo = (not ((FnFl band 1) =:= 0)),
            HasWr = (not ((FnFl band 2) =:= 0)),
            case Op of
                AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'cmp-sp'; AlCase_1 =:= 'ccmp-i'; AlCase_1 =:= nop; AlCase_1 =:= align32; AlCase_1 =:= 'fcmp-d'; AlCase_1 =:= 'fcmp-s'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'cmn-r'; AlCase_1 =:= 'tst-r'; AlCase_1 =:= 'cmp-r-lsl' -> xav_a64_sa_blk_step(
                    Fctx,
                    S,
                    al_wrap((I + 1)),
                    E,
                    P0,
                    P1,
                    P2,
                    P3,
                    P4,
                    P5,
                    Fp0,
                    Fp1,
                    Fph,
                    Spm,
                    Tcm,
                    Tc,
                    SpSa,
                    SpUnk,
                    SpRel,
                    SpOff,
                    X0k,
                    Acc
                );
                AlCase_2 when AlCase_2 =:= 'mov-rr'; AlCase_2 =:= 'add-i'; AlCase_2 =:= 'sub-i'; AlCase_2 =:= 'and-bm'; AlCase_2 =:= ubfm; AlCase_2 =:= sbfm; AlCase_2 =:= 'add-i12'; AlCase_2 =:= 'sub-i12'; AlCase_2 =:= 'adds-i'; AlCase_2 =:= 'subs-i'; AlCase_2 =:= 'orr-bm'; AlCase_2 =:= 'eor-bm'; AlCase_2 =:= 'neg-r'; AlCase_2 =:= 'mvn-r' -> D = xav_i1(Ins),
                Sr = xav_i2(Ins),
                {values, Sr1, So1a} = xav_a64_sa_step_sp_alu(Op, Ins, D, Sr, SpRel, SpOff, FnFl),
                So1r = case ((Op =:= 'mov-rr') andalso
                    (not (So1a =:= nil orelse So1a =:= [])) andalso
                    maps:is_key(391, So1a) andalso
                    maps:is_key(392, So1a) andalso
                    maps:is_key(393, So1a) andalso
                    al_truthy(fixnump(D)) andalso
                    (D >= 0) andalso
                    (D < 30) andalso
                    (Sr =:= maps:get(393, So1a, nil)) andalso
                    (not (D =:= Sr))) of
                    true -> al_put(So1a, 393, D);
                    false -> So1a
                end,
                So1b = case ((Op =:= 'mov-rr') andalso (D =:= 1)) of
                    true -> xav_a64_sa_alu1_spoff(Op, Imap, I, D, Sr, So1r);
                    false -> So1r
                end,
                So1 = case al_truthy(IsRo) of
                    true -> xav_a64_sa_step_ro_ubnd(Op, Ins, Imap, I, SpOff, So1b);
                    false -> So1b
                end,
                case (al_truthy(fixnump(D)) andalso (D >= 0) andalso (D < 30)) of
                    true ->
                        Db = xav_bit(D),
                        K = (Db bxor 2147483647),
                        Sb = case (al_truthy(fixnump(Sr)) andalso (Sr >= 0) andalso (Sr < 31)) of
                            true -> xav_bit(Sr);
                            false -> 0
                        end,
                        V = case ((Op =:= 'and-bm') andalso
                            (xav_i4(Ins) =< 15) andalso
                            ((al_wrap((xav_i4(Ins) + (al_wrap((64 - xav_i3(Ins))) band 63))) < 16) orelse
                                (xav_i3(Ins) =:= 61))) of
                            true -> 0;
                            false -> xav_a64_p_get(Sr, P0, P1, P2, P3, P4, P5)
                        end,
                        IsBm = ((Op =:= 'and-bm') orelse (Op =:= ubfm) orelse (Op =:= sbfm)),
                        Ns0 = ((Spm band (K bor 35182224605184)) bor 536870912),
                        Ns1 = case ((not ((Spm band Sb) =:= 0)) orelse ((Sr =:= 31) andalso (not al_truthy(IsBm)))) of
                            true -> (Ns0 bor Db);
                            false -> Ns0
                        end,
                        Ns = case (al_truthy(HasWr) orelse (D =:= 0) orelse (D =:= 1) orelse (D =:= 11)) of
                            true -> xav_a64_spm_meta_step(Op, Ins, Imap, S, I, Ns1, D);
                            false -> Ns1
                        end,
                        Nt = case ((V =:= 0) andalso
                            (((Tcm band 1073741823) band (Db bor Sb)) =:= 0) andalso
                            ((D >= 29) orelse (not (((Tcm bsr 30) band Db) =:= 0)))) of
                            true -> Tcm;
                            false -> xav_a64_sa_alu1_tcm(Op, Ins, D, Sr, V, IsBm, Tcm)
                        end,
                        Xk1 = xav_a64_sa_alu1_x0k(Op, D, Sr, Imap, I, SpOff, X0k),
                        case (V =:= xav_a64_p_get(D, P0, P1, P2, P3, P4, P5)) of
                            true ->
                                xav_a64_sa_blk_step(
                                    Fctx,
                                    S,
                                    al_wrap((I + 1)),
                                    E,
                                    P0,
                                    P1,
                                    P2,
                                    P3,
                                    P4,
                                    P5,
                                    Fp0,
                                    Fp1,
                                    Fph,
                                    Ns,
                                    Nt,
                                    Tc,
                                    SpSa,
                                    SpUnk,
                                    Sr1,
                                    So1,
                                    Xk1,
                                    Acc
                                );
                            false ->
                                {values, Q0, Q1, Q2, Q3, Q4, Q5} = xav_a64_p_set(D, V, P0, P1, P2, P3, P4, P5),
                                xav_a64_sa_blk_step(
                                    Fctx,
                                    S,
                                    al_wrap((I + 1)),
                                    E,
                                    Q0,
                                    Q1,
                                    Q2,
                                    Q3,
                                    Q4,
                                    Q5,
                                    Fp0,
                                    Fp1,
                                    Fph,
                                    Ns,
                                    Nt,
                                    Tc,
                                    SpSa,
                                    SpUnk,
                                    Sr1,
                                    So1,
                                    Xk1,
                                    Acc
                                )
                        end;
                    false ->
                        xav_a64_sa_blk_step(
                            Fctx,
                            S,
                            al_wrap((I + 1)),
                            E,
                            P0,
                            P1,
                            P2,
                            P3,
                            P4,
                            P5,
                            Fp0,
                            Fp1,
                            Fph,
                            Spm,
                            Tcm,
                            Tc,
                            SpSa,
                            SpUnk,
                            Sr1,
                            So1,
                            X0k,
                            Acc
                        )
                end;
                AlCase_3 when AlCase_3 =:= 'ldur-x'; AlCase_3 =:= 'ldr-x'; AlCase_3 =:= 'ldr-w'; AlCase_3 =:= 'ldur-w'; AlCase_3 =:= 'ldr-b'; AlCase_3 =:= 'ldur-b'; AlCase_3 =:= 'ldr-h'; AlCase_3 =:= 'ldur-h'; AlCase_3 =:= 'ldrsw-x'; AlCase_3 =:= 'ldursw-x' -> D_1 = xav_i1(Ins),
                case (al_truthy(fixnump(D_1)) andalso (D_1 >= 0) andalso (D_1 < 30)) of
                    true ->
                        K_1 = (xav_bit(D_1) bxor 2147483647),
                        W = case ((Op =:= 'ldur-x') orelse (Op =:= 'ldr-x')) of
                            true -> 8;
                            false -> xav_a64_load_width(Op)
                        end,
                        Off = case ((Op =:= 'ldur-x') orelse (Op =:= 'ldr-x')) of
                            true -> xav_i3(Ins);
                            false -> xav_a64_load_off(Ins)
                        end,
                        Ns0_1 = ((Spm band (K_1 bor 35182224605184)) bor 536870912),
                        Spm1a = case (al_truthy(HasWr) orelse (D_1 =:= 0) orelse (D_1 =:= 1) orelse (D_1 =:= 11)) of
                            true -> xav_a64_spm_meta_step(Op, Ins, Imap, S, I, Ns0_1, D_1);
                            false -> Ns0_1
                        end,
                        Tcm1a = (((Tcm band 1073741823) band K_1) bor (268435456 bor (Tcm band 576460751229681664))),
                        Xk1_1 = case (D_1 =:= 0) of
                            true -> -281474976710657;
                            false -> X0k
                        end,
                        {values, So1a_1, Spm1, Tcm1} = xav_a64_sa_ld_spoff(Op, Ins, D_1, Off, SpOff, Spm1a, Tcm1a, HasWr),
                        So1_1 = case al_truthy(IsRo) of
                            true -> xav_a64_sa_step_ro_ubnd(Op, Ins, Imap, I, SpOff, So1a_1);
                            false -> So1a_1
                        end,
                        {values, V0, Tr} = xav_a64_sa_loadw(
                            xav_i2(Ins),
                            Off,
                            W,
                            P0,
                            P1,
                            P2,
                            P3,
                            P4,
                            P5,
                            Spm,
                            Tcm,
                            Tc,
                            SpSa,
                            SpUnk,
                            SpRel,
                            SpOff,
                            al_at(Fctx, 6)
                        ),
                        V_1 = case al_truthy(xav_a64_sa_str_len_ld_p(Op, Off, xav_i2(Ins), al_at(Fctx, 8), Spm, Tcm, SpOff, Imap, I)) of
                            true -> 0;
                            false -> V0
                        end,
                        Acc1 = case (Tr =:= 0) of
                            true -> Acc;
                            false -> al_put(Acc, 7, xav_a64_sa_tr_or(al_at(Acc, 7), Tr))
                        end,
                        case (V_1 =:= xav_a64_p_get(D_1, P0, P1, P2, P3, P4, P5)) of
                            true ->
                                xav_a64_sa_blk_step(
                                    Fctx,
                                    S,
                                    al_wrap((I + 1)),
                                    E,
                                    P0,
                                    P1,
                                    P2,
                                    P3,
                                    P4,
                                    P5,
                                    Fp0,
                                    Fp1,
                                    Fph,
                                    Spm1,
                                    Tcm1,
                                    Tc,
                                    SpSa,
                                    SpUnk,
                                    SpRel,
                                    So1_1,
                                    Xk1_1,
                                    Acc1
                                );
                            false ->
                                {values, Q0_1, Q1_1, Q2_1, Q3_1, Q4_1, Q5_1} = xav_a64_p_set(D_1, V_1, P0, P1, P2, P3, P4, P5),
                                xav_a64_sa_blk_step(
                                    Fctx,
                                    S,
                                    al_wrap((I + 1)),
                                    E,
                                    Q0_1,
                                    Q1_1,
                                    Q2_1,
                                    Q3_1,
                                    Q4_1,
                                    Q5_1,
                                    Fp0,
                                    Fp1,
                                    Fph,
                                    Spm1,
                                    Tcm1,
                                    Tc,
                                    SpSa,
                                    SpUnk,
                                    SpRel,
                                    So1_1,
                                    Xk1_1,
                                    Acc1
                                )
                        end;
                    false ->
                        xav_a64_sa_blk_step(
                            Fctx,
                            S,
                            al_wrap((I + 1)),
                            E,
                            P0,
                            P1,
                            P2,
                            P3,
                            P4,
                            P5,
                            Fp0,
                            Fp1,
                            Fph,
                            Spm,
                            Tcm,
                            Tc,
                            SpSa,
                            SpUnk,
                            SpRel,
                            SpOff,
                            X0k,
                            Acc
                        )
                end;
                AlCase_4 when AlCase_4 =:= 'stur-x'; AlCase_4 =:= 'str-x'; AlCase_4 =:= 'stp-off'; AlCase_4 =:= 'str-d'; AlCase_4 =:= 'stur-d'; AlCase_4 =:= 'stp-d-off'; AlCase_4 =:= 'str-w'; AlCase_4 =:= 'stur-w'; AlCase_4 =:= 'str-b'; AlCase_4 =:= 'stur-b'; AlCase_4 =:= 'str-h'; AlCase_4 =:= 'stur-h'; AlCase_4 =:= 'str-s'; AlCase_4 =:= 'stur-s'; AlCase_4 =:= 'str-q'; AlCase_4 =:= 'stur-q'; AlCase_4 =:= 'stp-q-off'; AlCase_4 =:= 'str-rx'; AlCase_4 =:= 'str-rb'; AlCase_4 =:= 'str-rw'; AlCase_4 =:= 'str-rd'; AlCase_4 =:= 'str-rh' -> {values, Sp1, Su1, Tc1, St1} = xav_a64_sa_step_store(
                    Ins,
                    Imap,
                    I,
                    P0,
                    P1,
                    P2,
                    P3,
                    P4,
                    P5,
                    Fp0,
                    Fp1,
                    Fph,
                    Spm,
                    Tcm,
                    Tc,
                    SpSa,
                    SpUnk,
                    SpRel,
                    SpOff
                ),
                StM = ((St1 band 1023) bor case ((St1 band 2048) =:= 0) of
    true -> 0;
    false -> 512
end),
                Acc0 = case (StM =:= 0) of
                    true -> Acc;
                    false -> al_put(Acc, 5, (al_at(Acc, 5) bor StM))
                end,
                Acc1_1 = case ((St1 band 2048) =:= 0) of
                    true -> Acc0;
                    false -> al_put(Acc0, 7, (al_at(Acc0, 7) bor 4294967296))
                end,
                So1_2 = xav_a64_sa_spoff_store(Op, Ins, SpRel, SpOff, Spm, Tcm, P0, P1, P2, P3, P4, P5),
                xav_a64_sa_blk_step(
                    Fctx,
                    S,
                    al_wrap((I + 1)),
                    E,
                    P0,
                    P1,
                    P2,
                    P3,
                    P4,
                    P5,
                    Fp0,
                    Fp1,
                    Fph,
                    Spm,
                    Tcm,
                    Tc1,
                    Sp1,
                    Su1,
                    SpRel,
                    So1_2,
                    X0k,
                    Acc1_1
                );
                AlCase_5 when AlCase_5 =:= bcond; AlCase_5 =:= b; AlCase_5 =:= cbz; AlCase_5 =:= cbnz; AlCase_5 =:= tbz; AlCase_5 =:= tbnz; AlCase_5 =:= br -> xav_a64_sa_step_branch(
                    Fctx,
                    Op,
                    Ins,
                    S,
                    I,
                    P0,
                    P1,
                    P2,
                    P3,
                    P4,
                    P5,
                    Fp0,
                    Fp1,
                    Fph,
                    Spm,
                    Tcm,
                    Tc,
                    SpSa,
                    SpUnk,
                    SpRel,
                    SpOff,
                    X0k,
                    Acc
                );
                AlCase_6 when AlCase_6 =:= movz; AlCase_6 =:= movn; AlCase_6 =:= cset -> D_2 = xav_i1(Ins),
                case (al_truthy(fixnump(D_2)) andalso (D_2 >= 0) andalso (D_2 < 30)) of
                    true ->
                        K_2 = (xav_bit(D_2) bxor 2147483647),
                        So0 = case (SpOff =:= nil orelse SpOff =:= []) of
                            true -> nil;
                            false -> xav_a64_spoff_del(SpOff, D_2)
                        end,
                        So1a_2 = case ((D_2 =:= 1) andalso (Op =:= movz) andalso (xav_i3(Ins) =< 2) andalso (xav_i2(Ins) >= 256)) of
                            true ->
                                al_put(case (So0 =:= nil orelse So0 =:= []) of
    true -> #{};
    false -> So0
end, 390, al_wrap((xav_i2(Ins) bsl (al_wrap((xav_i3(Ins) * 16)) band 63))));
                            false -> So0
                        end,
                        So1_3 = case al_truthy(IsRo) of
                            true -> xav_a64_sa_step_ro_ubnd(Op, Ins, Imap, I, SpOff, So1a_2);
                            false -> So1a_2
                        end,
                        Ns0_2 = ((Spm band (K_2 bor 35182224605184)) bor 536870912),
                        Spm1_1 = case (al_truthy(HasWr) orelse (D_2 =:= 0) orelse (D_2 =:= 1) orelse (D_2 =:= 11)) of
                            true -> xav_a64_spm_meta_step(Op, Ins, Imap, S, I, Ns0_2, D_2);
                            false -> Ns0_2
                        end,
                        Tcm1_1 = case ((((Tcm band 1073741823) band xav_bit(D_2)) =:= 0) andalso
                            ((D_2 >= 29) orelse (not (((Tcm bsr 30) band xav_bit(D_2)) =:= 0)))) of
                            true -> Tcm;
                            false ->
                                xav_a64_tcm_set_nt5(
                                    (((Tcm band 1073741823) band K_2) bor (268435456 bor (Tcm band 576460751229681664))),
                                    D_2,
                                    true
                                )
                        end,
                        Xk1_2 = case (D_2 =:= 0) of
                            true -> xav_a64_sa_step_x0k(Op, Ins, X0k);
                            false -> X0k
                        end,
                        case (xav_a64_p_get(D_2, P0, P1, P2, P3, P4, P5) =:= 0) of
                            true ->
                                xav_a64_sa_blk_step(
                                    Fctx,
                                    S,
                                    al_wrap((I + 1)),
                                    E,
                                    P0,
                                    P1,
                                    P2,
                                    P3,
                                    P4,
                                    P5,
                                    Fp0,
                                    Fp1,
                                    Fph,
                                    Spm1_1,
                                    Tcm1_1,
                                    Tc,
                                    SpSa,
                                    SpUnk,
                                    SpRel,
                                    So1_3,
                                    Xk1_2,
                                    Acc
                                );
                            false ->
                                {values, Q0_2, Q1_2, Q2_2, Q3_2, Q4_2, Q5_2} = xav_a64_p_set(D_2, 0, P0, P1, P2, P3, P4, P5),
                                xav_a64_sa_blk_step(
                                    Fctx,
                                    S,
                                    al_wrap((I + 1)),
                                    E,
                                    Q0_2,
                                    Q1_2,
                                    Q2_2,
                                    Q3_2,
                                    Q4_2,
                                    Q5_2,
                                    Fp0,
                                    Fp1,
                                    Fph,
                                    Spm1_1,
                                    Tcm1_1,
                                    Tc,
                                    SpSa,
                                    SpUnk,
                                    SpRel,
                                    So1_3,
                                    Xk1_2,
                                    Acc
                                )
                        end;
                    false ->
                        xav_a64_sa_blk_step(
                            Fctx,
                            S,
                            al_wrap((I + 1)),
                            E,
                            P0,
                            P1,
                            P2,
                            P3,
                            P4,
                            P5,
                            Fp0,
                            Fp1,
                            Fph,
                            Spm,
                            Tcm,
                            Tc,
                            SpSa,
                            SpUnk,
                            SpRel,
                            SpOff,
                            X0k,
                            Acc
                        )
                end;
                AlCase_7 when AlCase_7 =:= bl; AlCase_7 =:= blr -> case ((Op =:= bl) andalso is_list(xav_i1(Ins)) andalso al_truthy(xav_a64_trap_lbl_p(xav_i1(Ins)))) of
                    true -> {values, al_vec([P0, P1, P2, P3, P4, P5, Fp0, Fp1, Fph, Spm, Tcm, Tc, SpSa, SpUnk, SpRel, SpOff, X0k]), Acc, true};
                    false ->
                        {values, Cv, Acc1_2} = xav_a64_sa_step_call(
                            Fctx,
                            Op,
                            Ins,
                            S,
                            I,
                            P0,
                            P1,
                            Fp0,
                            Fp1,
                            Fph,
                            Spm,
                            Tcm,
                            Tc,
                            SpSa,
                            SpUnk,
                            SpOff,
                            Acc
                        ),
                        xav_a64_sa_blk_step(
                            Fctx,
                            S,
                            al_wrap((I + 1)),
                            E,
                            al_at(Cv, 0),
                            al_at(Cv, 1),
                            0,
                            (P3 band 1152640029630136320),
                            P4,
                            P5,
                            al_at(Cv, 2),
                            al_at(Cv, 3),
                            al_at(Cv, 4),
                            al_at(Cv, 5),
                            al_at(Cv, 6),
                            al_at(Cv, 7),
                            SpSa,
                            SpUnk,
                            SpRel,
                            al_at(Cv, 8),
                            -281474976710657,
                            Acc1_2
                        )
                end;
                AlCase_8 when AlCase_8 =:= 'ldp-off'; AlCase_8 =:= 'ldp-post' -> R1 = xav_i1(Ins),
                R2 = xav_i2(Ins),
                B = xav_i3(Ins),
                Off_1 = case (Op =:= 'ldp-off') of
                    true -> al_wrap((8 * xav_i4(Ins)));
                    false -> 0
                end,
                K_3 = ((xav_a64_reg_bit(R1, nil) bor xav_a64_reg_bit(R2, nil)) bxor 2147483647),
                Sr1_1 = case ((Op =:= 'ldp-post') andalso (B =:= 31) andalso (SpRel =< 0)) of
                    true -> al_wrap((SpRel + al_wrap((8 * xav_i4(Ins)))));
                    false -> SpRel
                end,
                So1_4 = xav_a64_sa_ldp_spoff(
                    Op,
                    Ins,
                    case (SpOff =:= nil orelse SpOff =:= []) of
                        true -> nil;
                        false -> xav_a64_spoff_del(xav_a64_spoff_del(SpOff, R1), R2)
                    end,
                    SpOff
                ),
                Tcm1_2 = xav_a64_sa_ldp_tcm(
                    Op,
                    R1,
                    R2,
                    B,
                    Off_1,
                    SpOff,
                    (((Tcm band 1073741823) band K_3) bor (268435456 bor (Tcm band 576460751229681664)))
                ),
                Ns0_3 = ((Spm band (K_3 bor 35182224605184)) bor 536870912),
                Spm1_2 = case (al_truthy(HasWr) orelse
                    (R1 =:= 0) orelse
                    (R2 =:= 0) orelse
                    (R1 =:= 1) orelse
                    (R2 =:= 1) orelse
                    (R1 =:= 11) orelse
                    (R2 =:= 11)) of
                    true ->
                        xav_a64_spm_meta_step(
                            Op,
                            Ins,
                            Imap,
                            S,
                            I,
                            xav_a64_spm_meta_step(Op, Ins, Imap, S, I, Ns0_3, R1),
                            R2
                        );
                    false -> Ns0_3
                end,
                Xk1_3 = case ((R1 =:= 0) orelse (R2 =:= 0)) of
                    true -> -281474976710657;
                    false -> X0k
                end,
                {values, V1, Tr1} = xav_a64_sa_loadw(
                    B,
                    Off_1,
                    8,
                    P0,
                    P1,
                    P2,
                    P3,
                    P4,
                    P5,
                    Spm,
                    Tcm,
                    Tc,
                    SpSa,
                    SpUnk,
                    SpRel,
                    SpOff,
                    al_at(Fctx, 6)
                ),
                {values, V2, Tr2} = xav_a64_sa_loadw(
                    B,
                    al_wrap((Off_1 + 8)),
                    8,
                    P0,
                    P1,
                    P2,
                    P3,
                    P4,
                    P5,
                    Spm,
                    Tcm,
                    Tc,
                    SpSa,
                    SpUnk,
                    SpRel,
                    SpOff,
                    al_at(Fctx, 6)
                ),
                Acc1_3 = case ((Tr1 bor Tr2) =:= 0) of
                    true -> Acc;
                    false -> al_put(Acc, 7, xav_a64_sa_tr_or(al_at(Acc, 7), xav_a64_sa_tr_or(Tr1, Tr2)))
                end,
                {values, A0, A1, A2, A3, A4, A5} = xav_a64_p_set(R1, V1, P0, P1, P2, P3, P4, P5),
                {values, Q0_3, Q1_3, Q2_3, Q3_3, Q4_3, Q5_3} = xav_a64_p_set(R2, V2, A0, A1, A2, A3, A4, A5),
                xav_a64_sa_blk_step(
                    Fctx,
                    S,
                    al_wrap((I + 1)),
                    E,
                    Q0_3,
                    Q1_3,
                    Q2_3,
                    Q3_3,
                    Q4_3,
                    Q5_3,
                    Fp0,
                    Fp1,
                    Fph,
                    Spm1_2,
                    Tcm1_2,
                    Tc,
                    SpSa,
                    SpUnk,
                    Sr1_1,
                    So1_4,
                    Xk1_3,
                    Acc1_3
                );
                AlCase_9 when AlCase_9 =:= 'add-r'; AlCase_9 =:= 'sub-r'; AlCase_9 =:= 'adds-r'; AlCase_9 =:= 'subs-r'; AlCase_9 =:= 'orr-r'; AlCase_9 =:= 'eor-r'; AlCase_9 =:= 'and-r'; AlCase_9 =:= 'bic-r'; AlCase_9 =:= mul; AlCase_9 =:= sdiv; AlCase_9 =:= udiv; AlCase_9 =:= 'lsl-r'; AlCase_9 =:= 'lsr-r'; AlCase_9 =:= 'asr-r'; AlCase_9 =:= 'add-r-lsl'; AlCase_9 =:= 'add-r-lsr'; AlCase_9 =:= 'add-r-asr'; AlCase_9 =:= 'sub-r-lsl'; AlCase_9 =:= 'orr-r-lsl'; AlCase_9 =:= 'add-ext'; AlCase_9 =:= 'sub-ext'; AlCase_9 =:= csel -> D_3 = xav_i1(Ins),
                case (al_truthy(fixnump(D_3)) andalso (D_3 >= 0) andalso (D_3 < 30)) of
                    true ->
                        {values, V_2, Ns_1, Tcm1_3, So1_5, Xk1_4} = xav_a64_sa_step_alu2(Op, Ins, Imap, S, I, D_3, P0, P1, P2, P3, P4, P5, Spm, Tcm, SpOff, X0k, HasWr),
                        case (V_2 =:= xav_a64_p_get(D_3, P0, P1, P2, P3, P4, P5)) of
                            true ->
                                xav_a64_sa_blk_step(
                                    Fctx,
                                    S,
                                    al_wrap((I + 1)),
                                    E,
                                    P0,
                                    P1,
                                    P2,
                                    P3,
                                    P4,
                                    P5,
                                    Fp0,
                                    Fp1,
                                    Fph,
                                    Ns_1,
                                    Tcm1_3,
                                    Tc,
                                    SpSa,
                                    SpUnk,
                                    SpRel,
                                    So1_5,
                                    Xk1_4,
                                    Acc
                                );
                            false ->
                                {values, Q0_4, Q1_4, Q2_4, Q3_4, Q4_4, Q5_4} = xav_a64_p_set(D_3, V_2, P0, P1, P2, P3, P4, P5),
                                xav_a64_sa_blk_step(
                                    Fctx,
                                    S,
                                    al_wrap((I + 1)),
                                    E,
                                    Q0_4,
                                    Q1_4,
                                    Q2_4,
                                    Q3_4,
                                    Q4_4,
                                    Q5_4,
                                    Fp0,
                                    Fp1,
                                    Fph,
                                    Ns_1,
                                    Tcm1_3,
                                    Tc,
                                    SpSa,
                                    SpUnk,
                                    SpRel,
                                    So1_5,
                                    Xk1_4,
                                    Acc
                                )
                        end;
                    false ->
                        xav_a64_sa_blk_step(
                            Fctx,
                            S,
                            al_wrap((I + 1)),
                            E,
                            P0,
                            P1,
                            P2,
                            P3,
                            P4,
                            P5,
                            Fp0,
                            Fp1,
                            Fph,
                            Spm,
                            Tcm,
                            Tc,
                            SpSa,
                            SpUnk,
                            SpRel,
                            SpOff,
                            X0k,
                            Acc
                        )
                end;
                ret -> {values, al_vec([P0, P1, P2, P3, P4, P5, Fp0, Fp1, Fph, Spm, Tcm, Tc, SpSa, SpUnk, SpRel, SpOff, X0k]), xav_a64_sa_acc_ret(
    P0,
    P1,
    Fp0,
    Fp1,
    Fph,
    Tc,
    xav_a64_sa_ret_errk(X0k, SpOff),
    case (not ((Spm band 8796093022208) =:= 0)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xav_a64_tcm_nt5_p(Tcm, 0)
    end,
    case (not ((Spm band 17592186044416) =:= 0)) of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            xav_a64_tcm_nt5_p(Tcm, 1)
    end,
    al_at(Fctx, 4),
    Acc
), true};
                brk -> {values, al_vec([P0, P1, P2, P3, P4, P5, Fp0, Fp1, Fph, Spm, Tcm, Tc, SpSa, SpUnk, SpRel, SpOff, X0k]), Acc, true};
                AlCase_10 when AlCase_10 =:= 'adr-lbl'; AlCase_10 =:= 'adr-lbl-add' -> D_4 = xav_i1(Ins),
                {values, Spm1_3, So1_6, Tcm1_4} = xav_a64_sa_step_adr(Op, Ins, Imap, S, I, Spm, SpOff, Tcm, al_at(Fctx, 8), FnFl),
                {values, Q0_5, Q1_5, Q2_5, Q3_5, Q4_5, Q5_5} = xav_a64_p_set(D_4, 1024, P0, P1, P2, P3, P4, P5),
                xav_a64_sa_blk_step(
                    Fctx,
                    S,
                    al_wrap((I + 1)),
                    E,
                    Q0_5,
                    Q1_5,
                    Q2_5,
                    Q3_5,
                    Q4_5,
                    Q5_5,
                    Fp0,
                    Fp1,
                    Fph,
                    Spm1_3,
                    Tcm1_4,
                    Tc,
                    SpSa,
                    SpUnk,
                    SpRel,
                    So1_6,
                    case (D_4 =:= 0) of
                        true -> -281474976710657;
                        false -> X0k
                    end,
                    Acc
                );
                movk -> D_5 = xav_i1(Ins),
                xav_a64_sa_blk_step(
                    Fctx,
                    S,
                    al_wrap((I + 1)),
                    E,
                    P0,
                    P1,
                    P2,
                    P3,
                    P4,
                    P5,
                    Fp0,
                    Fp1,
                    Fph,
                    case (al_truthy(fixnump(D_5)) andalso
                        (al_truthy(HasWr) orelse (D_5 =:= 0) orelse (D_5 =:= 1) orelse (D_5 =:= 11))) of
                        true -> xav_a64_spm_meta_step(Op, Ins, Imap, S, I, Spm, D_5);
                        false -> Spm
                    end,
                    case (al_truthy(fixnump(D_5)) andalso (xav_i3(Ins) =:= 0)) of
                        true -> xav_a64_tcm_set_nt5(Tcm, D_5, nil);
                        false -> Tcm
                    end,
                    Tc,
                    SpSa,
                    SpUnk,
                    SpRel,
                    xav_a64_sa_movk_spoff(Ins, D_5, SpOff),
                    xav_a64_sa_step_x0k(Op, Ins, X0k),
                    Acc
                );
                _ -> {values, Nv, St1_1, Tr1_1} = xav_a64_sa_step_generic(
                    Ins,
                    P0,
                    P1,
                    P2,
                    P3,
                    P4,
                    P5,
                    Fp0,
                    Fp1,
                    Fph,
                    Spm,
                    Tcm,
                    Tc,
                    SpSa,
                    SpUnk,
                    SpRel,
                    SpOff,
                    al_at(Fctx, 6),
                    xav_a64_sa_str_pay_ld_p(Op, Ins, Imap, I, SpOff, al_at(Fctx, 8))
                ),
                StM_1 = ((St1_1 band 1023) bor case ((St1_1 band 2048) =:= 0) of
    true -> 0;
    false -> 512
end),
                TrM = case ((St1_1 band 2048) =:= 0) of
                    true -> Tr1_1;
                    false -> (Tr1_1 bor 4294967296)
                end,
                Acc0_1 = case (StM_1 =:= 0) of
                    true -> Acc;
                    false -> al_put(Acc, 5, (al_at(Acc, 5) bor StM_1))
                end,
                Acc1_4 = case (TrM =:= 0) of
                    true -> Acc0_1;
                    false -> al_put(Acc0_1, 7, xav_a64_sa_tr_or(al_at(Acc0_1, 7), TrM))
                end,
                So1_7 = case al_truthy(IsRo) of
                    true -> xav_a64_sa_step_ro_ubnd(Op, Ins, Imap, I, SpOff, al_at(Nv, 15));
                    false -> al_at(Nv, 15)
                end,
                Xk1_5 = case ((xav_a64_gpr_write_mask(Ins) band 1) =:= 0) of
                    true -> X0k;
                    false -> -281474976710657
                end,
                xav_a64_sa_blk_step(
                    Fctx,
                    S,
                    al_wrap((I + 1)),
                    E,
                    al_at(Nv, 0),
                    al_at(Nv, 1),
                    al_at(Nv, 2),
                    al_at(Nv, 3),
                    al_at(Nv, 4),
                    al_at(Nv, 5),
                    al_at(Nv, 6),
                    al_at(Nv, 7),
                    al_at(Nv, 8),
                    al_at(Nv, 9),
                    al_at(Nv, 10),
                    al_at(Nv, 11),
                    al_at(Nv, 12),
                    al_at(Nv, 13),
                    al_at(Nv, 14),
                    So1_7,
                    Xk1_5,
                    Acc1_4
                )
            end
    end.

%% Join successor states `sv` into `in-m`, inserting changed blocks into ascending ready list `inq`.
% local
% -spec xav_a64_sa_push_q(list(), list(), map(), list()) -> {map(), list()}.
xav_a64_sa_push_q(Succs, Sv, InM, Inq) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> {values, InM, Inq};
        false ->
            Sb = al_car(Succs),
            case (not maps:is_key(Sb, InM)) of
                true -> xav_a64_sa_push_q(al_cdr(Succs), Sv, al_put(InM, Sb, Sv), xav_a64_sa_ins_blk(Sb, Inq));
                false ->
                    Ov = maps:get(Sb, InM, nil),
                    case (Ov =:= Sv) of
                        true -> xav_a64_sa_push_q(al_cdr(Succs), Sv, InM, Inq);
                        false ->
                            N0 = (al_at(Ov, 0) bor al_at(Sv, 0)),
                            N1 = (al_at(Ov, 1) bor al_at(Sv, 1)),
                            N2 = (al_at(Ov, 2) bor al_at(Sv, 2)),
                            N3 = (al_at(Ov, 3) bor al_at(Sv, 3)),
                            N4 = (al_at(Ov, 4) bor al_at(Sv, 4)),
                            N5 = (al_at(Ov, 5) bor al_at(Sv, 5)),
                            Nf0 = (al_at(Ov, 6) bor al_at(Sv, 6)),
                            Nf1 = (al_at(Ov, 7) bor al_at(Sv, 7)),
                            Nfh = (al_at(Ov, 8) bor al_at(Sv, 8)),
                            Nsp0 = ((al_at(Ov, 9) band 2147483647) bor (al_at(Sv, 9) band 2147483647)),
                            Z0A = (not ((al_at(Ov, 9) band 2147483648) =:= 0)),
                            Z0B = (not ((al_at(Sv, 9) band 2147483648) =:= 0)),
                            Nz0 = case (al_truthy(Z0A) andalso al_truthy(Z0B)) of
                                true -> 1;
                                false -> 0
                            end,
                            Wr1 = ((al_at(Ov, 9) bsr 32) band 31),
                            Wr2 = ((al_at(Sv, 9) bsr 32) band 31),
                            Nwr = case (Wr1 =:= Wr2) of
                                true -> Wr1;
                                false -> case al_truthy(Z0A) of
                                    true -> Wr2;
                                    false -> case al_truthy(Z0B) of
                                        true -> Wr1;
                                        false -> 31
                                    end
                                end
                            end,
                            Nz11 = case ((not ((al_at(Ov, 9) band 137438953472) =:= 0)) andalso
                                (not ((al_at(Sv, 9) band 137438953472) =:= 0))) of
                                true -> 1;
                                false -> 0
                            end,
                            Okw1 = ((al_at(Ov, 9) bsr 38) band 31),
                            Okw2 = ((al_at(Sv, 9) bsr 38) band 31),
                            Nsp = (xav_a64_spm_pack(
    Nsp0,
    Nz0,
    Nwr,
    Nz11,
    case (Okw1 =:= Okw2) of
        true -> Okw1;
        false -> 31
    end
) bor ((al_at(Ov, 9) band al_at(Sv, 9)) band 26388279066624)),
                            Ntc0 = xav_a64_tcm_join(Ov, Sv),
                            Ntc = xav_a64_sa_tc_join(al_at(Ov, 11), al_at(Sv, 11)),
                            Nsps = xav_a64_sa_stk_join(al_at(Ov, 12), al_at(Sv, 12)),
                            Nsu = (al_at(Ov, 13) bor al_at(Sv, 13)),
                            Nsr = case (al_at(Ov, 14) =:= al_at(Sv, 14)) of
                                true -> al_at(Ov, 14);
                                false -> 1
                            end,
                            Nso = case (al_null(al_at(Ov, 15)) andalso
                                al_null(al_at(Sv, 15)) andalso
                                (al_at(Ov, 16) =:= -281474976710657) andalso
                                (al_at(Sv, 16) =:= -281474976710657)) of
                                true -> nil;
                                false ->
                                    xav_a64_sa_merge_x1d(
                                        xav_a64_spoff_join(al_at(Ov, 15), al_at(Sv, 15)),
                                        al_at(Ov, 15),
                                        al_at(Sv, 15),
                                        Ov,
                                        Sv
                                    )
                            end,
                            Nxk = case (al_at(Ov, 16) =:= al_at(Sv, 16)) of
                                true -> al_at(Ov, 16);
                                false -> -281474976710657
                            end,
                            case ((N0 =:= al_at(Ov, 0)) andalso
                                (N1 =:= al_at(Ov, 1)) andalso
                                (N2 =:= al_at(Ov, 2)) andalso
                                (N3 =:= al_at(Ov, 3)) andalso
                                (N4 =:= al_at(Ov, 4)) andalso
                                (N5 =:= al_at(Ov, 5)) andalso
                                (Nf0 =:= al_at(Ov, 6)) andalso
                                (Nf1 =:= al_at(Ov, 7)) andalso
                                (Nfh =:= al_at(Ov, 8)) andalso
                                (Nsp =:= al_at(Ov, 9)) andalso
                                (Ntc0 =:= al_at(Ov, 10)) andalso
                                (Nsu =:= al_at(Ov, 13)) andalso
                                (Nsr =:= al_at(Ov, 14)) andalso
                                (Nxk =:= al_at(Ov, 16)) andalso
                                al_truthy(xav_a64_sa_tc_eq_p(Ntc, al_at(Ov, 11))) andalso
                                al_truthy(xav_a64_sa_stk_eq_p(Nsps, al_at(Ov, 12))) andalso
                                al_truthy(xav_a64_sa_stk_eq_p(Nso, al_at(Ov, 15)))) of
                                true -> xav_a64_sa_push_q(al_cdr(Succs), Sv, InM, Inq);
                                false ->
                                    xav_a64_sa_push_q(
                                        al_cdr(Succs),
                                        Sv,
                                        al_put(InM, Sb, al_vec([N0, N1, N2, N3, N4, N5, Nf0, Nf1, Nfh, Nsp, Ntc0, Ntc, Nsps, Nsu, Nsr, Nso, Nxk])),
                                        xav_a64_sa_ins_blk(Sb, Inq)
                                    )
                            end
                    end
            end
    end.

%% Clear provenance of register `r` (and optional frame slot `off` when `< 0`; record `okw = r` in `sv[9]` when `rec-ok`).
% local
% -spec xav_a64_sa_st_clear_reg(list(), integer(), integer(), boolean()) -> list().
xav_a64_sa_st_clear_reg(Sv, R, Off, RecOk) ->
    {values, Q0, Q1, Q2, Q3, Q4, Q5} = xav_a64_p_set(
        R,
        0,
        al_at(Sv, 0),
        al_at(Sv, 1),
        al_at(Sv, 2),
        al_at(Sv, 3),
        al_at(Sv, 4),
        al_at(Sv, 5)
    ),
    S9 = al_at(Sv, 9),
    S9b = case al_truthy(RecOk) of
        true ->
            (xav_a64_spm_pack(
    S9,
    case ((S9 band 2147483648) =:= 0) of
        true -> 0;
        false -> 1
    end,
    ((S9 bsr 32) band 31),
    case ((S9 band 137438953472) =:= 0) of
        true -> 0;
        false -> 1
    end,
    R
) bor (S9 band 8796093022208));
        false -> S9
    end,
    al_vec([
        Q0,
        Q1,
        Q2,
        Q3,
        Q4,
        Q5,
        al_at(Sv, 6),
        al_at(Sv, 7),
        al_at(Sv, 8),
        S9b,
        al_at(Sv, 10),
        al_at(Sv, 11),
        case (Off < 0) of
            true -> xav_a64_sa_stk_put(al_at(Sv, 12), Off, 0);
            false -> al_at(Sv, 12)
        end,
        al_at(Sv, 13),
        al_at(Sv, 14),
        al_at(Sv, 15),
        al_at(Sv, 16)
    ]).

%% On the fallthrough edge of a block `[s, e)` ending in `cbz 0 _` when `wr-reg` in `sv[9]` or `sp-off[200]` proves
%% a register or spilled `x29` slot passed `rt_w1d_vec_writable`, clear its provenance.
% local
% -spec xav_a64_sa_ft_refine(list(), integer(), integer(), list()) -> list().
xav_a64_sa_ft_refine(Imap, S, E, StOut) ->
    Ins = al_at(Imap, al_wrap((E - 1))),
    Wr = ((al_at(StOut, 9) bsr 32) band 31),
    So = al_at(StOut, 15),
    Wsl = case ((not (So =:= nil orelse So =:= [])) andalso maps:is_key(200, So)) of
        true -> maps:get(200, So, nil);
        false -> 0
    end,
    case ((al_car(Ins) =:= cbz) andalso (xav_i1(Ins) =:= 0) andalso (Wr < 29)) of
        true -> xav_a64_sa_st_clear_reg(StOut, Wr, 0, true);
        false -> case ((al_car(Ins) =:= cbz) andalso (xav_i1(Ins) =:= 0) andalso (Wsl < 0)) of
            true -> xav_a64_sa_st_clear_reg(StOut, 31, Wsl, nil);
            false -> StOut
        end
    end.

%% Clear generated static-label bit 10 (`1024`) on every register in `rm` (preserving parameter/FP/TC dependency bits
%% 0..9) on summary state vector `sv`.
% local
% -spec xav_a64_p_clr_gen_mask(integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> {integer(), integer(), integer(), integer(), integer(), integer()}.
xav_a64_p_clr_gen_mask(Rm, P0, P1, P2, P3, P4, P5) ->
    case (Rm =:= 0) of
        true -> {values, P0, P1, P2, P3, P4, P5};
        false ->
            R = xav_a64_first_bit(Rm, 0),
            V = (xav_a64_p_get(R, P0, P1, P2, P3, P4, P5) band 1023),
            {values, Q0, Q1, Q2, Q3, Q4, Q5} = xav_a64_p_set(R, V, P0, P1, P2, P3, P4, P5),
            xav_a64_p_clr_gen_mask((Rm band al_wrap((Rm - 1))), Q0, Q1, Q2, Q3, Q4, Q5)
    end.

%% Clear bit 10 (`gen`) for every register in 30-bit mask `rm` and optional spilled `x29` slot `soff < 0` on `sv`.
% local
% -spec xav_a64_sa_st_clear_mask(list(), integer(), integer()) -> list().
xav_a64_sa_st_clear_mask(Sv, Rm, Soff) ->
    M = (Rm band 1073741823),
    Sp0 = al_at(Sv, 12),
    Sp1 = case ((Soff < 0) andalso (not (Sp0 =:= nil orelse Sp0 =:= [])) andalso maps:is_key(Soff, Sp0)) of
        true -> al_put(Sp0, Soff, (maps:get(Soff, Sp0, nil) band 1023));
        false -> Sp0
    end,
    case ((M =:= 0) andalso (Sp1 =:= Sp0)) of
        true -> Sv;
        false ->
            {values, Q0, Q1, Q2, Q3, Q4, Q5} = xav_a64_p_clr_gen_mask(
                M,
                al_at(Sv, 0),
                al_at(Sv, 1),
                al_at(Sv, 2),
                al_at(Sv, 3),
                al_at(Sv, 4),
                al_at(Sv, 5)
            ),
            al_vec([
                Q0,
                Q1,
                Q2,
                Q3,
                Q4,
                Q5,
                al_at(Sv, 6),
                al_at(Sv, 7),
                al_at(Sv, 8),
                al_at(Sv, 9),
                al_at(Sv, 10),
                al_at(Sv, 11),
                Sp1,
                al_at(Sv, 13),
                al_at(Sv, 14),
                al_at(Sv, 15),
                al_at(Sv, 16)
            ])
    end.

%% Summary-pass analog of `xav-a64-sa-disc-clear`: returns the register mask to clear on the `x0 == k-test` edge of
%% `(cmp-r 0 rc) (bcond "eq"/"ne" _)` when the preceding `(bl tgt)` returns tainted `x1` only at `x0 == k-err != k-test`.
% local
% -spec xav_a64_sa_disc_clear_sum(list(), integer(), integer(), map()) -> integer().
xav_a64_sa_disc_clear_sum(Imap, S, I0, Sums) ->
    case (I0 < al_wrap((S + 2))) of
        true -> 0;
        false ->
            Ins1 = al_at(Imap, al_wrap((I0 - 1))),
            case (not (al_car(Ins1) =:= 'cmp-r')) of
                true -> 0;
                false ->
                    A = xav_i1(Ins1),
                    B = xav_i2(Ins1),
                    Rc = case (A =:= 0) of
                        true -> B;
                        false -> case (B =:= 0) of
                            true -> A;
                            false -> -1
                        end
                    end,
                    KTest = case (Rc >= 0) of
                        true -> xav_a64_sa_imm_before(Imap, S, al_wrap((I0 - 1)), Rc);
                        false -> -281474976710657
                    end,
                    case (not al_truthy(xav_a64_k48_p(KTest))) of
                        true -> 0;
                        false ->
                            Lim = case (al_wrap((I0 - 18)) > S) of
                                true -> al_wrap((I0 - 18));
                                false -> S
                            end,
                            Bi = xav_a64_sa_disc_find_bl(Imap, al_wrap((I0 - 2)), Lim),
                            case (Bi < 0) of
                                true -> 0;
                                false ->
                                    Tgt = xav_i1(al_at(Imap, Bi)),
                                    Sv = case is_list(Tgt) of
                                        true -> al_map_get_or(Sums, Tgt, nil);
                                        false -> nil
                                    end,
                                    case ((is_tuple(Sv) andalso element(1, Sv) =:= al_vec) andalso
                                        (al_len(Sv) >= 7) andalso
                                        al_truthy(xav_a64_k48_p(al_at(Sv, 6))) andalso
                                        (not (al_at(Sv, 6) =:= KTest))) of
                                        true ->
                                            {values, Rm, _So} = xav_a64_sa_disc_fwd(Imap, al_wrap((Bi + 1)), al_wrap((I0 - 1)), 2, 0, 0),
                                            Rm;
                                        false -> 0
                                    end
                            end
                    end
            end
    end.

%% Record `(tr & 7) != 1 && != 5` in `tcm[30..58]` on `sv` when `(and-bm t tr 0 2) (cmp-i t tk) (bcond "eq"/"ne" _)` proves
%% `(tr & 7) == tk != 1 && != 5` on this edge.
% local
% -spec xav_a64_sa_mark_nt5(list(), list(), integer(), integer(), boolean()) -> list().
xav_a64_sa_mark_nt5(Sv, Imap, S, I0, EqEdge) ->
    case (not al_truthy(EqEdge)) of
        true -> Sv;
        false ->
            {values, Tr, Tk} = xav_a64_tag_test_info(Imap, S, I0),
            case ((Tr >= 0) andalso
                (Tr < 29) andalso
                (Tk >= 0) andalso
                (not ((Tk band 7) =:= 5)) andalso
                (not ((Tk band 7) =:= 1))) of
                true ->
                    Nt = xav_a64_tcm_set_nt5(al_at(Sv, 10), Tr, true),
                    case (Nt =:= al_at(Sv, 10)) of
                        true -> Sv;
                        false -> al_put(Sv, 10, Nt)
                    end;
                false -> Sv
            end
    end.

%% Return 1 if the edge `eq-edge` of `(bcond "eq"/"ne" _)` at `imap[i0]` proves `(x0 & 7) != 1` and `!= 5` via `(cmp-i 0 k)`
%% or `(and-bm t 0 0 2) (cmp-i t k)`, else 0.
% local
% -spec xav_a64_sa_edge_nt5_p(list(), integer(), integer(), boolean()) -> boolean().
xav_a64_sa_edge_nt5_p(Imap, S, I0, EqEdge) ->
    case al_truthy(EqEdge) of
        true ->
            case (I0 >= al_wrap((S + 1))) of
                true ->
                    begin
                        P1 = al_at(Imap, al_wrap((I0 - 1))),
                        case case (al_car(P1) =:= 'cmp-i') of
                            true ->
                                case (xav_i1(P1) =:= 0) of
                                    true ->
                                        case al_truthy(fixnump(xav_i2(P1))) of
                                            true ->
                                                ((not ((xav_i2(P1) band 7) =:= 5)) andalso (not ((xav_i2(P1) band 7) =:= 1)));
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                begin
                                    {values, Tr, Tk} = xav_a64_tag_test_info(Imap, S, I0),
                                    ((Tr =:= 0) andalso
                                        (Tk >= 0) andalso
                                        (not ((Tk band 7) =:= 5)) andalso
                                        (not ((Tk band 7) =:= 1)))
                                end
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Full fail-closed 8-element top summary for GPR return mask `rm` (taints every return lane, FP, TC, may-t5, sinks & TC reads).
% local
% -spec xav_a64_sa_top_sum(integer()) -> list().
xav_a64_sa_top_sum(Rm) ->
    al_vec([
        (Rm bor (al_wrap((4294902015 bsl 8)) bor (1099511627776 bor 6597069766656))),
        1099511627775,
        1099511627775,
        1099511627775,
        1099511627775,
        (1048575 bor (al_wrap((1023 bsl 20)) bor al_wrap((65535 bsl 30)))),
        -281474976710657,
        8589934591
    ]).

%% Min-block-id worklist solver for `xav-a64-sa-eval-fn`: visits sequential diamond CFGs in 1 pass (never O(D^2) waves)
%% and cold-path loops without sweep exhaustion, failing closed to full return + store-sink summary on fuel exhaustion.
% local
% -spec xav_a64_sa_solve(list(), map(), list(), list(), list(), integer()) -> list().
xav_a64_sa_solve(Inq, InM, Cfg, Fctx, Acc, Fuel) ->
    case (Inq =:= nil orelse Inq =:= []) of
        true -> Acc;
        false -> case (Fuel =< 0) of
            true -> xav_a64_sa_top_sum(al_at(Fctx, 4));
            false -> B = al_car(Inq),
            Inq1 = al_cdr(Inq),
            Imap = al_nth(0, Cfg),
            Bmap = al_nth(1, Cfg),
            Br = al_at(Bmap, B),
            Sv = maps:get(B, InM, nil),
            {values, StOut, Acc1, Dead} = xav_a64_sa_blk_step(
                Fctx,
                al_car(Br),
                al_car(Br),
                al_cdr(Br),
                al_at(Sv, 0),
                al_at(Sv, 1),
                al_at(Sv, 2),
                al_at(Sv, 3),
                al_at(Sv, 4),
                al_at(Sv, 5),
                al_at(Sv, 6),
                al_at(Sv, 7),
                al_at(Sv, 8),
                al_at(Sv, 9),
                al_at(Sv, 10),
                al_at(Sv, 11),
                al_at(Sv, 12),
                al_at(Sv, 13),
                al_at(Sv, 14),
                al_at(Sv, 15),
                al_at(Sv, 16),
                Acc
            ),
            case al_truthy(Dead) of
                true -> xav_a64_sa_solve(Inq1, InM, Cfg, Fctx, Acc1, al_wrap((Fuel - 1)));
                false ->
                    LastIns = al_at(Imap, al_wrap((al_cdr(Br) - 1))),
                    Lop = al_car(LastIns),
                    IsBc = (Lop =:= bcond),
                    Ft = al_wrap((B + 1)),
                    case (not (al_truthy(IsBc) orelse (Lop =:= cbz) orelse (Lop =:= cbnz))) of
                        true ->
                            {values, M1, Inq2} = xav_a64_sa_push_q(
                                xav_a64_x9_succs(Imap, Bmap, B, al_nth(2, Cfg), al_nth(3, Cfg), al_nth(4, Cfg), al_nth(5, Cfg)),
                                StOut,
                                InM,
                                Inq1
                            ),
                            xav_a64_sa_solve(Inq2, M1, Cfg, Fctx, Acc1, al_wrap((Fuel - 1)));
                        false ->
                            Z0Dead = ((Lop =:= cbnz) andalso
                                (xav_i1(LastIns) =:= 0) andalso
                                (not ((al_at(StOut, 9) band 2147483648) =:= 0))),
                            Succs = case (al_truthy(Z0Dead) andalso (Ft < al_nth(2, Cfg))) of
                                true -> [Ft];
                                false -> xav_a64_x9_succs(Imap, Bmap, B, al_nth(2, Cfg), al_nth(3, Cfg), al_nth(4, Cfg), al_nth(5, Cfg))
                            end,
                            Bcc = case al_truthy(IsBc) of
                                true -> xav_i1(LastIns);
                                false -> ""
                            end,
                            IsEqNe = case al_truthy(IsBc) of true -> ((Bcc =:= "eq") orelse (Bcc =:= "ne")); false -> nil end,
                            HasGen = (not (((al_at(StOut, 0) bor (al_at(StOut, 1) bor (al_at(StOut, 2) bor (al_at(StOut, 3) bor (al_at(StOut, 4) bor al_at(StOut, 5)))))) band 1126174883218432) =:= 0)),
                            Dm0a = case (al_truthy(IsEqNe) andalso (not ((al_at(StOut, 0) band 4194304) =:= 0))) of
                                true -> xav_a64_sa_disc_clear_sum(Imap, al_car(Br), al_wrap((al_cdr(Br) - 1)), al_at(Fctx, 2));
                                false -> 0
                            end,
                            SoOut = al_at(StOut, 15),
                            Dm0 = case (al_truthy(IsEqNe) andalso
                                al_truthy(HasGen) andalso
                                (not (SoOut =:= nil orelse SoOut =:= [])) andalso
                                maps:is_key(391, SoOut) andalso
                                maps:is_key(392, SoOut) andalso
                                (al_wrap((al_cdr(Br) - 1)) >= al_wrap((al_car(Br) + 2)))) of
                                true ->
                                    P1 = al_at(Imap, al_wrap((al_cdr(Br) - 2))),
                                    Dr = al_map_get_or(SoOut, 393, 1),
                                    case ((al_car(P1) =:= 'cmp-r') andalso ((xav_i1(P1) =:= Dr) orelse (xav_i2(P1) =:= Dr))) of
                                        true ->
                                            Rc = case (xav_i1(P1) =:= Dr) of
                                                true -> xav_i2(P1);
                                                false -> xav_i1(P1)
                                            end,
                                            Kt = case al_truthy(fixnump(Rc)) of
                                                true -> xav_a64_sa_imm_before(Imap, al_car(Br), al_wrap((al_cdr(Br) - 2)), Rc);
                                                false -> -281474976710657
                                            end,
                                            case (al_truthy(xav_a64_k48_p(Kt)) andalso (not (Kt =:= maps:get(391, SoOut, nil)))) of
                                                true -> (Dm0a bor maps:get(392, SoOut, nil));
                                                false -> Dm0a
                                            end;
                                        false -> Dm0a
                                    end;
                                false -> Dm0a
                            end,
                            DOff = case (al_truthy(IsEqNe) andalso (not ((Dm0a band 2) =:= 0))) of
                                true -> xav_a64_sa_find_x1_spill(Imap, al_car(Br), al_wrap((al_cdr(Br) - 2)));
                                false -> case (al_truthy(IsEqNe) andalso
                                    al_truthy(HasGen) andalso
                                    (not (SoOut =:= nil orelse SoOut =:= [])) andalso
                                    maps:is_key(380, SoOut)) of
                                    true -> {values, Tr, Tk} = xav_a64_tag_test_info(Imap, al_car(Br), al_wrap((al_cdr(Br) - 1))),
                                    case (((Tk =:= 5) orelse (Tk =:= 1)) andalso
                                        (al_wrap((al_cdr(Br) - 4)) >= al_car(Br)) andalso
                                        al_truthy(begin
                                            P3 = al_at(Imap, al_wrap((al_cdr(Br) - 4))),
                                            (((al_car(P3) =:= 'stur-x') orelse (al_car(P3) =:= 'str-x')) andalso
                                                (xav_i1(P3) =:= Tr) andalso
                                                (xav_i2(P3) =:= 29) andalso
                                                (xav_i3(P3) =:= maps:get(380, SoOut, nil)))
                                        end)) of
                                        true -> maps:get(380, SoOut, nil);
                                        false -> 0
                                    end;
                                    false -> 0
                                end
                            end,
                            TcmOut = al_at(StOut, 10),
                            Dm = case (al_truthy(IsEqNe) andalso al_truthy(HasGen) andalso (not ((TcmOut bsr 30) =:= 0))) of
                                true ->
                                    {values, Tr_1, Tk_1} = xav_a64_tag_test_info(Imap, al_car(Br), al_wrap((al_cdr(Br) - 1))),
                                    case (((Tk_1 =:= 5) orelse (Tk_1 =:= 1)) andalso (Tr_1 >= 0) andalso (Tr_1 < 29)) of
                                        true ->
                                            M1_1 = case al_truthy(xav_a64_tcm_nt5_p(TcmOut, Tr_1)) of
                                                true -> (Dm0 bor xav_bit(Tr_1));
                                                false -> Dm0
                                            end,
                                            M2 = case (al_wrap((al_cdr(Br) - 4)) >= al_car(Br)) of
                                                true ->
                                                    P3_1 = al_at(Imap, al_wrap((al_cdr(Br) - 4))),
                                                    case ((al_car(P3_1) =:= 'mov-rr') andalso
                                                        (xav_i2(P3_1) =:= Tr_1) andalso
                                                        al_truthy(fixnump(xav_i1(P3_1))) andalso
                                                        al_truthy(xav_a64_tcm_nt5_p(TcmOut, xav_i1(P3_1)))) of
                                                        true -> (M1_1 bor xav_bit(xav_i1(P3_1)));
                                                        false -> M1_1
                                                    end;
                                                false -> M1_1
                                            end,
                                            M2;
                                        false -> Dm0
                                    end;
                                false -> Dm0
                            end,
                            IsRo = (not ((al_at(Fctx, 9) band 1) =:= 0)),
                            StFt0 = begin
                                F0 = case (Lop =:= cbz) of
                                    true -> xav_a64_sa_ft_refine(Imap, al_car(Br), al_cdr(Br), StOut);
                                    false -> StOut
                                end,
                                F1 = case (((not (Dm =:= 0)) orelse (DOff < 0)) andalso (Bcc =:= "ne")) of
                                    true -> xav_a64_sa_st_clear_mask(F0, Dm, DOff);
                                    false -> F0
                                end,
                                F2a = case (al_truthy(IsBc) andalso
                                    (Bcc =:= "ne") andalso
                                    (not ((al_at(F1, 0) band 1024) =:= 0)) andalso
                                    al_truthy(xav_a64_sa_edge_nt5_p(Imap, al_car(Br), al_wrap((al_cdr(Br) - 1)), true))) of
                                    true -> al_put(F1, 9, (al_at(F1, 9) bor 8796093022208));
                                    false -> F1
                                end,
                                F2b = case (al_truthy(IsBc) andalso al_truthy(HasGen) andalso (Bcc =:= "ne")) of
                                    true -> xav_a64_sa_eq_small_clear(F2a, Imap, al_car(Br), al_wrap((al_cdr(Br) - 1)), true);
                                    false -> F2a
                                end,
                                F2 = case (al_truthy(IsBc) andalso al_truthy(HasGen) andalso (Bcc =:= "ne")) of
                                    true -> xav_a64_sa_mark_nt5(F2b, Imap, al_car(Br), al_wrap((al_cdr(Br) - 1)), true);
                                    false -> F2b
                                end,
                                case ((Lop =:= cbnz) andalso (xav_i1(LastIns) =:= 0) andalso ((al_at(F2, 9) band 2147483648) =:= 0)) of
                                    true -> al_put(F2, 9, (al_at(F2, 9) bor 2147483648));
                                    false -> F2
                                end
                            end,
                            StFt = case al_truthy(IsRo) of
                                true -> xav_a64_sa_refine_ro_ubnd(StFt0, Imap, al_car(Br), al_wrap((al_cdr(Br) - 1)), nil);
                                false -> StFt0
                            end,
                            StTk0 = case (((not (Dm =:= 0)) orelse (DOff < 0)) andalso (Bcc =:= "eq")) of
                                true -> xav_a64_sa_st_clear_mask(StOut, Dm, DOff);
                                false -> case ((Lop =:= cbz) andalso
                                    (xav_i1(LastIns) =:= 0) andalso
                                    ((al_at(StOut, 9) band 2147483648) =:= 0)) of
                                    true -> al_put(StOut, 9, (al_at(StOut, 9) bor 2147483648));
                                    false -> case ((Lop =:= cbnz) andalso
                                        (xav_i1(LastIns) =:= 0) andalso
                                        (((al_at(StOut, 9) bsr 32) band 31) < 29)) of
                                        true -> xav_a64_sa_st_clear_reg(StOut, ((al_at(StOut, 9) bsr 32) band 31), 0, true);
                                        false -> case ((Lop =:= cbnz) andalso
                                            (xav_i1(LastIns) =:= 0) andalso
                                            (not (SoOut =:= nil orelse SoOut =:= [])) andalso
                                            maps:is_key(200, SoOut) andalso
                                            (maps:get(200, SoOut, nil) < 0)) of
                                            true -> xav_a64_sa_st_clear_reg(StOut, 31, maps:get(200, SoOut, nil), nil);
                                            false -> StOut
                                        end
                                    end
                                end
                            end,
                            StTk1 = case (al_truthy(IsBc) andalso
                                (Bcc =:= "eq") andalso
                                (not ((al_at(StTk0, 0) band 1024) =:= 0)) andalso
                                al_truthy(xav_a64_sa_edge_nt5_p(Imap, al_car(Br), al_wrap((al_cdr(Br) - 1)), true))) of
                                true -> al_put(StTk0, 9, (al_at(StTk0, 9) bor 8796093022208));
                                false -> StTk0
                            end,
                            StTk2 = case (al_truthy(IsBc) andalso al_truthy(HasGen) andalso (Bcc =:= "eq")) of
                                true -> xav_a64_sa_eq_small_clear(StTk1, Imap, al_car(Br), al_wrap((al_cdr(Br) - 1)), true);
                                false -> StTk1
                            end,
                            StTk3 = case (al_truthy(IsBc) andalso al_truthy(HasGen) andalso (Bcc =:= "eq")) of
                                true -> xav_a64_sa_mark_nt5(StTk2, Imap, al_car(Br), al_wrap((al_cdr(Br) - 1)), true);
                                false -> StTk2
                            end,
                            StTk = case al_truthy(IsRo) of
                                true -> xav_a64_sa_refine_ro_ubnd(StTk3, Imap, al_car(Br), al_wrap((al_cdr(Br) - 1)), true);
                                false -> StTk3
                            end,
                            case (((not (StFt =:= StOut)) orelse (not (StTk =:= StOut))) andalso (Ft < al_nth(2, Cfg))) of
                                true ->
                                    {values, M0, Inq0} = xav_a64_sa_push_q([Ft], StFt, InM, Inq1),
                                    Other = case ((is_list(Succs) andalso Succs =/= []) andalso (al_car(Succs) =:= Ft)) of
                                        true -> al_cdr(Succs);
                                        false -> case ((is_list(Succs) andalso Succs =/= []) andalso
                                            al_pairp(al_cdr(Succs)) andalso
                                            (al_car(al_cdr(Succs)) =:= Ft)) of
                                            true -> [al_car(Succs)];
                                            false -> Succs
                                        end
                                    end,
                                    {values, M1_2, Inq2_1} = xav_a64_sa_push_q(Other, StTk, M0, Inq0),
                                    xav_a64_sa_solve(Inq2_1, M1_2, Cfg, Fctx, Acc1, al_wrap((Fuel - 1)));
                                false ->
                                    {values, M1_3, Inq2_2} = xav_a64_sa_push_q(Succs, StTk, InM, Inq1),
                                    xav_a64_sa_solve(Inq2_2, M1_3, Cfg, Fctx, Acc1, al_wrap((Fuel - 1)))
                            end
                    end
            end
        end
    end.

%% Evaluate 8-element summary `(vec gen gout0 gout1 fout0 fout1 meta err-k tc-rd)` of `cfg` in linear time; when multiple
%% exact TC slots `512..568` are read without wildcard bit 32, prune slots proven never to reach any return/store/TC-out.
% local
% -spec xav_a64_sa_eval_fn(list(), map(), integer(), integer(), xai_int_int_map(), integer(), boolean(), xai_str_int_map(), integer()) -> list().
xav_a64_sa_eval_fn(Cfg, Sums, CloGen, CloStin, CloAstin, RetM, HasFp, Xlens, FnFl) ->
    case ((not (is_list(Cfg) andalso Cfg =/= [])) orelse (al_nth(2, Cfg) =< 0)) of
        true -> al_vec([0, 0, 0, 0, 0, 0, -281474976710658, 0]);
        false ->
            P0 = 4504149450301441,
            P1 = 2147745824,
            Fp0 = case al_truthy(HasFp) of
                true -> 72075190519988480;
                false -> 0
            end,
            Fp1 = case al_truthy(HasFp) of
                true -> 17596482060544;
                false -> 0
            end,
            Fph = case al_truthy(HasFp) of
                true -> 4294901760;
                false -> 0
            end,
            Spm0 = xav_a64_spm_pack(536870912, 0, 31, 0, 31),
            Fctx = al_vec([al_nth(0, Cfg), al_nth(3, Cfg), Sums, CloGen, RetM, CloStin, 0, CloAstin, Xlens, FnFl]),
            Acc0 = al_vec([0, 0, 0, 0, 0, 0, -281474976710658, 0]),
            Tcm0 = 576460751498117120,
            Res = case (al_nth(2, Cfg) =:= 1) of
                true ->
                    Br = al_at(al_nth(1, Cfg), 0),
                    {values, _St, Acc1, _D} = xav_a64_sa_blk_step(
                        Fctx,
                        al_car(Br),
                        al_car(Br),
                        al_cdr(Br),
                        P0,
                        P1,
                        0,
                        0,
                        0,
                        0,
                        Fp0,
                        Fp1,
                        Fph,
                        Spm0,
                        Tcm0,
                        nil,
                        nil,
                        0,
                        1,
                        nil,
                        -281474976710657,
                        Acc0
                    ),
                    Acc1;
                false ->
                    St0 = al_vec([P0, P1, 0, 0, 0, 0, Fp0, Fp1, Fph, Spm0, Tcm0, nil, nil, 0, 1, nil, -281474976710657]),
                    xav_a64_sa_solve(
                        [0],
                        al_put(#{}, 0, St0),
                        Cfg,
                        Fctx,
                        Acc0,
                        al_wrap((256 + al_wrap((al_nth(2, Cfg) * 48))))
                    )
            end,
            Tr0 = al_at(Res, 7),
            Tr8 = (Tr0 band 255),
            Thi = al_wrap((((Tr0 bsr 51) band 255) bsl 51)),
            Tr1 = case (((Tr0 band 4294967296) =:= 0) andalso
                (not (Tr8 =:= 0)) andalso
                (not ((Tr8 band al_wrap((Tr8 - 1))) =:= 0))) of
                true ->
                    case (((al_at(Res, 5) band 537395712) =:= 0) andalso
                        (((al_at(Res, 1) bor (al_at(Res, 2) bor (al_at(Res, 3) bor al_at(Res, 4)))) band 550293209600) =:= 0)) of
                        true -> (Thi bor ((Tr0 band 8589934336) bor 2199023255552));
                        false ->
                            Fctx2 = al_vec([al_nth(0, Cfg), al_nth(3, Cfg), Sums, CloGen, RetM, CloStin, 1, CloAstin, Xlens, FnFl]),
                            Acc2 = al_vec([0, 0, 0, 0, 0, 0, -281474976710658, 0]),
                            Pr = case (al_nth(2, Cfg) =:= 1) of
                                true ->
                                    Br_1 = al_at(al_nth(1, Cfg), 0),
                                    {values, _St_1, A1, _D_1} = xav_a64_sa_blk_step(
                                        Fctx2,
                                        al_car(Br_1),
                                        al_car(Br_1),
                                        al_cdr(Br_1),
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        Spm0,
                                        268435456,
                                        nil,
                                        nil,
                                        0,
                                        1,
                                        nil,
                                        -281474976710657,
                                        Acc2
                                    ),
                                    A1;
                                false ->
                                    St2 = al_vec([0, 0, 0, 0, 0, 0, 0, 0, 0, Spm0, 268435456, nil, nil, 0, 1, nil, -281474976710657]),
                                    xav_a64_sa_solve(
                                        [0],
                                        al_put(#{}, 0, St2),
                                        Cfg,
                                        Fctx2,
                                        Acc2,
                                        al_wrap((256 + al_wrap((al_nth(2, Cfg) * 48))))
                                    )
                            end,
                            U8 = xav_a64_sa_sum_used8(Pr),
                            S8 = (al_at(Pr, 5) band 255),
                            (Thi bor (((Tr0 band 8589934336) bor (Tr8 band U8)) bor (2199023255552 bor al_wrap(((Tr8 band S8) bsl 33)))))
                    end;
                false -> Tr0
            end,
            Trh = ((Tr0 bsr 8) band 255),
            Tr2 = case (((Tr0 band 4294967296) =:= 0) andalso (not (Trh =:= 0))) of
                true ->
                    case ((al_at(Res, 5) band 512) =:= 0) of
                        true -> (Tr1 bor 1125899906842624);
                        false ->
                            Fctx3 = al_vec([al_nth(0, Cfg), al_nth(3, Cfg), Sums, CloGen, RetM, CloStin, 2, CloAstin, Xlens, FnFl]),
                            Acc3 = al_vec([0, 0, 0, 0, 0, 0, -281474976710658, 0]),
                            Prh = case (al_nth(2, Cfg) =:= 1) of
                                true ->
                                    Br_2 = al_at(al_nth(1, Cfg), 0),
                                    {values, _St_2, A1_1, _D_2} = xav_a64_sa_blk_step(
                                        Fctx3,
                                        al_car(Br_2),
                                        al_car(Br_2),
                                        al_cdr(Br_2),
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        0,
                                        Spm0,
                                        268435456,
                                        nil,
                                        nil,
                                        0,
                                        1,
                                        nil,
                                        -281474976710657,
                                        Acc3
                                    ),
                                    A1_1;
                                false ->
                                    St3 = al_vec([0, 0, 0, 0, 0, 0, 0, 0, 0, Spm0, 268435456, nil, nil, 0, 1, nil, -281474976710657]),
                                    xav_a64_sa_solve(
                                        [0],
                                        al_put(#{}, 0, St3),
                                        Cfg,
                                        Fctx3,
                                        Acc3,
                                        al_wrap((256 + al_wrap((al_nth(2, Cfg) * 48))))
                                    )
                            end,
                            Sh = (al_at(Prh, 5) band 255),
                            (Tr1 bor (1125899906842624 bor al_wrap(((Trh band Sh) bsl 42))))
                    end;
                false -> Tr1
            end,
            case (Tr2 =:= Tr0) of
                true -> Res;
                false -> al_put(Res, 7, Tr2)
            end
    end.

%% Pointwise union of two 8-element function summaries (preserves exact TC-sink bits 33..50 only when both sides agree).
% local
% -spec xav_a64_sa_sum_or(list(), list()) -> list().
xav_a64_sa_sum_or(A, B) ->
    Ta = al_at(A, 7),
    Tb = al_at(B, 7),
    Ha = ((Ta bsr 51) band 255),
    Hb = ((Tb bsr 51) band 255),
    Tlo = (((Ta band 8589934591) bor (Tb band 8589934591)) bor al_wrap((case (Ha > Hb) of
    true -> Ha;
    false -> Hb
end bsl 51))),
    Pa = (not ((Ta band 2199023255552) =:= 0)),
    Pb = (not ((Tb band 2199023255552) =:= 0)),
    Qa = (not ((Ta band 1125899906842624) =:= 0)),
    Qb = (not ((Tb band 1125899906842624) =:= 0)),
    T7a = case (al_truthy(Pa) andalso al_truthy(Pb) andalso ((Tlo band 4294967296) =:= 0)) of
        true -> (Tlo bor (2199023255552 bor al_wrap(((((Ta bsr 33) band 255) bor ((Tb bsr 33) band 255)) bsl 33))));
        false -> Tlo
    end,
    T7 = case (al_truthy(Qa) andalso al_truthy(Qb) andalso ((Tlo band 4294967296) =:= 0)) of
        true -> (T7a bor (1125899906842624 bor al_wrap(((((Ta bsr 42) band 255) bor ((Tb bsr 42) band 255)) bsl 42))));
        false -> T7a
    end,
    al_vec([
        (al_at(A, 0) bor al_at(B, 0)),
        (al_at(A, 1) bor al_at(B, 1)),
        (al_at(A, 2) bor al_at(B, 2)),
        (al_at(A, 3) bor al_at(B, 3)),
        (al_at(A, 4) bor al_at(B, 4)),
        (al_at(A, 5) bor al_at(B, 5)),
        xav_a64_sa_errk_join(al_at(A, 6), al_at(B, 6)),
        T7
    ]).

%% Fail-closed top-summary fill for every function in `order` when the module fixpoint exhausts its step fuel.
% local
% -spec xav_a64_sa_fail_closed(list(), map()) -> {map(), integer(), integer(), xai_int_int_map()}.
xav_a64_sa_fail_closed(Order, Sums) ->
    Top = xav_a64_sa_top_sum(255),
    {values, xav_list_fold(fun(Acc, Nm) -> al_put(Acc, Nm, Top) end, Sums, Order), al_at(Top, 0), 1023, al_put(#{}, -1, 1023)}.

%% Amortized-O(1) callee-first FIFO worklist for module static-label summaries: runs in linear time on arbitrary DAG call
%% chains (e.g. 2,000+ deep), converges cyclic and self-recursive call graphs, and fails closed on fuel exhaustion.
% local
% -spec xav_a64_sa_wl(list(), list(), xai_str_set(), map(), map(), map(), integer(), integer(), xai_int_int_map(), list(), xai_str_int_map(), list(), xai_str_set(), map(), list(), list(), integer()) -> {map(), integer(), integer(), xai_int_int_map()}.
xav_a64_sa_wl(Qf, Qb, Inq, Cfgm, Callers, Sums, CloGen, CloStin, CloAstin, MvSets, RmvM, IcallLs, Fpfns, Ataken, Order, Wmeta, Fuel) ->
    case ((Qf =:= nil orelse Qf =:= []) andalso (Qb =:= nil orelse Qb =:= [])) of
        true -> {values, Sums, CloGen, CloStin, CloAstin};
        false -> case (Fuel =< 0) of
            true -> xav_a64_sa_fail_closed(Order, Sums);
            false -> case (Qf =:= nil orelse Qf =:= []) of
                true -> xav_a64_sa_wl(
                    lists:reverse(Qb),
                    nil,
                    Inq,
                    Cfgm,
                    Callers,
                    Sums,
                    CloGen,
                    CloStin,
                    CloAstin,
                    MvSets,
                    RmvM,
                    IcallLs,
                    Fpfns,
                    Ataken,
                    Order,
                    Wmeta,
                    Fuel
                );
                false -> Nm = al_car(Qf),
                Qf1 = al_cdr(Qf),
                Inq1 = maps:remove(Nm, Inq),
                Cfg = al_map_get_or(Cfgm, Nm, nil),
                case ((not (is_list(Cfg) andalso Cfg =/= [])) orelse (al_nth(2, Cfg) =< 0)) of
                    true ->
                        xav_a64_sa_wl(
                            Qf1,
                            Qb,
                            Inq1,
                            Cfgm,
                            Callers,
                            Sums,
                            CloGen,
                            CloStin,
                            CloAstin,
                            MvSets,
                            RmvM,
                            IcallLs,
                            Fpfns,
                            Ataken,
                            Order,
                            Wmeta,
                            al_wrap((Fuel - 1))
                        );
                    false ->
                        Old = al_map_get_or(Sums, Nm, nil),
                        FnFl = (case maps:is_key(Nm, al_at(Wmeta, 1)) of
    true -> 1;
    false -> 0
end bor case maps:is_key(Nm, al_at(Wmeta, 2)) of
    true -> 2;
    false -> 0
end),
                        Raw = xav_a64_sa_eval_fn(
                            Cfg,
                            Sums,
                            CloGen,
                            CloStin,
                            CloAstin,
                            xav_a64_sa_fn_ret_m(Nm, MvSets, RmvM),
                            maps:is_key(Nm, Fpfns),
                            al_at(Wmeta, 0),
                            FnFl
                        ),
                        Nv = case (Old =:= nil orelse Old =:= []) of
                            true -> Raw;
                            false -> xav_a64_sa_sum_or(Old, Raw)
                        end,
                        case (((Old =:= nil orelse Old =:= []) andalso al_truthy(xav_a64_sa_sum_zero_p(Nv))) orelse
                            ((not (Old =:= nil orelse Old =:= [])) andalso al_truthy(xav_a64_sa_sum_eq_p(Nv, Old)))) of
                            true ->
                                xav_a64_sa_wl(
                                    Qf1,
                                    Qb,
                                    Inq1,
                                    Cfgm,
                                    Callers,
                                    Sums,
                                    CloGen,
                                    CloStin,
                                    CloAstin,
                                    MvSets,
                                    RmvM,
                                    IcallLs,
                                    Fpfns,
                                    Ataken,
                                    Order,
                                    Wmeta,
                                    al_wrap((Fuel - 1))
                                );
                            false ->
                                HasAt = (al_len(Ataken) > 0),
                                Cg1 = case ((not al_truthy(HasAt)) orelse maps:is_key(Nm, Ataken)) of
                                    true -> (CloGen bor al_at(Nv, 0));
                                    false -> CloGen
                                end,
                                StM = (al_at(Nv, 5) band 1023),
                                Cs1 = case maps:is_key(Nm, Ataken) of
                                    true -> (CloStin bor StM);
                                    false -> CloStin
                                end,
                                Ca1 = case (maps:is_key(Nm, Ataken) andalso (not (StM =:= 0))) of
                                    true ->
                                        Ar = maps:get(Nm, Ataken, nil),
                                        Ov = al_map_get_or(CloAstin, Ar, 0),
                                        Nv2 = (Ov bor StM),
                                        case (Nv2 =:= Ov) of
                                            true -> CloAstin;
                                            false -> al_put(CloAstin, Ar, Nv2)
                                        end;
                                    false -> CloAstin
                                end,
                                CsWl = case maps:is_key(Nm, al_at(Wmeta, 3)) of
                                    true -> al_cons(Nm, al_map_get_or(Callers, Nm, nil));
                                    false -> al_map_get_or(Callers, Nm, nil)
                                end,
                                {values, Qb1, Inq2} = xav_a64_sa_wl_enq(CsWl, al_at(Wmeta, 4), Qb, Inq1),
                                {values, Qb2, Inq3} = case (((not (Cg1 =:= CloGen)) orelse (not (Cs1 =:= CloStin)) orelse (not (Ca1 =:= CloAstin))) andalso
                                    (is_list(IcallLs) andalso IcallLs =/= [])) of
                                    true -> xav_a64_sa_wl_enq(IcallLs, al_at(Wmeta, 4), Qb1, Inq2);
                                    false -> {values, Qb1, Inq2}
                                end,
                                xav_a64_sa_wl(
                                    Qf1,
                                    Qb2,
                                    Inq3,
                                    Cfgm,
                                    Callers,
                                    al_put(Sums, Nm, Nv),
                                    Cg1,
                                    Cs1,
                                    Ca1,
                                    MvSets,
                                    RmvM,
                                    IcallLs,
                                    Fpfns,
                                    Ataken,
                                    Order,
                                    Wmeta,
                                    al_wrap((Fuel - 1))
                                )
                        end
                end
            end
        end
    end.

%% Collect `(values adr-fns icall-set fp-set ataken ext-clo t5-preds (vec ro-set selfrec wr-set))` across `cfgs`.
% local
% -spec xav_a64_sa_collect(list(), map(), list(), xai_str_set(), xai_str_set(), map(), boolean(), xai_str_int_map(), xai_str_set(), xai_str_set(), xai_str_set()) -> {list(), xai_str_set(), xai_str_set(), map(), boolean(), xai_str_int_map(), list()}.
xav_a64_sa_collect(Cfgs, Cfgm, AdrFns, Icalls, Fpfns, Ataken, ExtClo, T5p, RoSet, Selfrec, WrSet) ->
    case (Cfgs =:= nil orelse Cfgs =:= []) of
        true -> {values, AdrFns, Icalls, Fpfns, Ataken, ExtClo, T5p, al_vec([RoSet, Selfrec, WrSet])};
        false ->
            C = al_car(Cfgs),
            Cfg = al_cdr(C),
            case (not (is_list(Cfg) andalso Cfg =/= [])) of
                true ->
                    xav_a64_sa_collect(
                        al_cdr(Cfgs),
                        Cfgm,
                        AdrFns,
                        Icalls,
                        Fpfns,
                        Ataken,
                        ExtClo,
                        T5p,
                        RoSet,
                        Selfrec,
                        WrSet
                    );
                false ->
                    Nm = al_car(C),
                    Tk = xav_a64_sa_t5_pred_kind(Cfg),
                    {values, Fl, At1, Ex1} = xav_a64_sa_scan_fn(al_nth(0, Cfg), 0, al_len(al_nth(0, Cfg)), 0, Nm, Cfgm, Ataken, ExtClo),
                    xav_a64_sa_collect(
                        al_cdr(Cfgs),
                        Cfgm,
                        case ((Fl band 1) =:= 0) of
                            true -> AdrFns;
                            false -> al_cons(Nm, AdrFns)
                        end,
                        case ((Fl band 2) =:= 0) of
                            true -> Icalls;
                            false -> al_put(Icalls, Nm, true)
                        end,
                        case ((Fl band 4) =:= 0) of
                            true -> Fpfns;
                            false -> al_put(Fpfns, Nm, true)
                        end,
                        At1,
                        Ex1,
                        case (Tk =:= 0) of
                            true -> T5p;
                            false -> al_put(T5p, Nm, Tk)
                        end,
                        case ((Fl band 72) =:= 72) of
                            true -> al_put(RoSet, Nm, true);
                            false -> RoSet
                        end,
                        case ((Fl band 16) =:= 0) of
                            true -> Selfrec;
                            false -> al_put(Selfrec, Nm, true)
                        end,
                        case ((Fl band 32) =:= 0) of
                            true -> WrSet;
                            false -> al_put(WrSet, Nm, true)
                        end
                    )
            end
    end.

%% Precompute once per module `(vec sums clo-gen icalls fpfns clo-stin clo-astin t5-preds ro-set has-tcout xstr-lens)`:
%% per-function static-label generation, pass-through transfer, arity-scoped closure sinks, bounded literal lengths, and flags.
% -spec xav_a64_build_sa_ret(list(), map(), list(), xai_str_int_map(), list(), any()) -> list().
xav_a64_build_sa_ret(Cfgs, Cfgm, MvSets, RmvM, MirFns, Lmod) ->
    {values, AdrFns, Icalls, Fpfns0, Ataken, ExtClo, T5p, Sets3} = xav_a64_sa_collect(Cfgs, Cfgm, nil, #{}, #{}, #{}, nil, #{}, #{}, #{}, #{}),
    RoSet = al_at(Sets3, 0),
    Selfrec = al_at(Sets3, 1),
    WrSet = al_at(Sets3, 2),
    case ((AdrFns =:= nil orelse AdrFns =:= []) andalso (not al_truthy(ExtClo))) of
        true -> al_vec([#{}, 0, Icalls, Fpfns0, 0, #{}, T5p, RoSet, nil, #{}]);
        false ->
            {values, Order0, Callers} = xav_a64_cg_order_callers(Cfgs, Cfgm),
            Xlens = xav_a64_build_xstr_lens(MirFns, Lmod, RoSet),
            IcallLs = maps:keys(Icalls),
            {values, Order, Need} = xav_a64_sa_prune_order(Order0, AdrFns, Callers, Cfgm, Icalls, IcallLs, Ataken, ExtClo),
            Wmeta = al_vec([Xlens, RoSet, WrSet, Selfrec, Need]),
            FpSeeds = case (al_len(Fpfns0) =:= 0) of
                true -> nil;
                false -> (maps:keys(Fpfns0) ++ IcallLs)
            end,
            Fpfns1 = xav_list_fold(fun(Acc, Nm) -> al_put(Acc, Nm, true) end, Fpfns0, FpSeeds),
            Fpfns = case (FpSeeds =:= nil orelse FpSeeds =:= []) of
                true -> Fpfns1;
                false -> xav_a64_sa_fp_bfs(FpSeeds, nil, Callers, Fpfns1)
            end,
            Inq0 = xav_list_fold(fun(Acc_1, Nm_1) -> al_put(Acc_1, Nm_1, true) end, #{}, Order),
            Cg0 = case al_truthy(ExtClo) of
                true -> al_at(xav_a64_sa_top_sum(255), 0);
                false -> 0
            end,
            Cs0 = case al_truthy(ExtClo) of
                true -> 1023;
                false -> 0
            end,
            Ca0 = case al_truthy(ExtClo) of
                true -> al_put(#{}, -1, 1023);
                false -> #{}
            end,
            {values, Sums, CloGen, CloStin, CloAstin} = xav_a64_sa_wl(
                Order,
                nil,
                Inq0,
                Cfgm,
                Callers,
                #{},
                Cg0,
                Cs0,
                Ca0,
                MvSets,
                RmvM,
                IcallLs,
                Fpfns,
                Ataken,
                Order,
                Wmeta,
                al_wrap((256 + al_wrap((32 * xav_list_len(Order)))))
            ),
            HasTco = case (not ((CloGen band 1099511627776) =:= 0)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_map_fold(fun(B, _K, V) -> case B of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            (not ((al_at(V, 0) band 1099511627776) =:= 0))
    end end, nil, Sums)
            end,
            al_vec([Sums, CloGen, Icalls, Fpfns, CloStin, CloAstin, T5p, RoSet, HasTco, Xlens])
    end.

%% Packed 41-bit static-label taint returned by call `ins` (`bl` or `blr`) from state `st` and `ctx` in O(1): applies
%% the precomputed module summary (`sums`/`clo-gen`) and runtime field-reader pass-through (`xav-a64-rt-sa-pass-mask`)
%% to caller's tainted GPR, FP, and TC extra-argument inputs with zero per-call callee re-walks.
% -spec xav_a64_call_sa_pack(list(), list(), list()) -> integer().
xav_a64_call_sa_pack(Ins, St, Ctx) ->
    Op = al_car(Ins),
    SaInfo = al_at(Ctx, 9),
    Sums = al_at(SaInfo, 0),
    CloGen = al_at(SaInfo, 1),
    case (Op =:= blr) of
        true -> CloGen;
        false ->
            Tgt = xav_i1(Ins),
            case (not is_list(Tgt)) of
                true -> CloGen;
                false -> case ((Tgt =:= "rt_call_clo") orelse (Tgt =:= "rt_b_funcall") orelse (Tgt =:= "rt_b_apply")) of
                    true -> CloGen;
                    false -> case al_truthy(xav_str_starts_with_p(Tgt, "rt_")) of
                        true -> Pm = xav_a64_rt_sa_pass_mask(Tgt),
                        SaAll = ((al_at(St, 25) band 1073741823) bor (al_at(St, 25) bsr 30)),
                        case ((not (Pm =:= 0)) andalso (not ((SaAll band Pm) =:= 0))) of
                            true -> 1;
                            false -> 0
                        end;
                        false -> Sv = al_map_get_or(Sums, Tgt, nil),
                        FsaCs = (al_at(St, 28) band 4294902015),
                        FpKeep = case ((not (FsaCs =:= 0)) andalso (not maps:is_key(Tgt, al_at(SaInfo, 3)))) of
                            true -> al_wrap((FsaCs bsl 8));
                            false -> 0
                        end,
                        case (Sv =:= nil orelse Sv =:= []) of
                            true -> FpKeep;
                            false ->
                                SaRaw = al_at(St, 25),
                                T5Trap = (al_map_get_or(al_at(SaInfo, 6), Tgt, 0) =:= 2),
                                SaHi = case al_truthy(T5Trap) of
                                    true -> ((SaRaw bsr 30) band 1073741822);
                                    false -> (SaRaw bsr 30)
                                end,
                                Sa8 = (((SaRaw band 1073741823) bor SaHi) band 255),
                                Fin = case (FsaCs =:= 0) of
                                    true -> 0;
                                    false -> 256
                                end,
                                TrSv = case (al_len(Sv) >= 8) of
                                    true ->
                                        Tr7 = al_at(Sv, 7),
                                        ((Tr7 band 8589934591) bor al_wrap((((Tr7 bsr 51) band 255) bsl 51)));
                                    false -> 8589934591
                                end,
                                Tcin = case al_truthy(xav_a64_tcf_hits_rd_p(al_at(St, 24), TrSv)) of
                                    true -> 512;
                                    false -> 0
                                end,
                                In10 = (Sa8 bor (Fin bor Tcin)),
                                X1GenOnly = case ((not ((al_at(Sv, 0) band 2) =:= 0)) andalso
                                    ((((al_at(Sv, 1) bsr 10) band 1023) band In10) =:= 0)) of
                                    true -> 2199023255552;
                                    false -> 0
                                end,
                                X0Hi = case ((not ((al_at(Sv, 0) band 1) =:= 0)) andalso
                                    (((al_at(Sv, 1) band 1023) band In10) =:= 0) andalso
                                    ((al_at(Sv, 0) band 2199023255552) =:= 0)) of
                                    true -> 8796093022208;
                                    false -> 0
                                end,
                                X1Hi = case ((not (X1GenOnly =:= 0)) andalso ((al_at(Sv, 0) band 4398046511104) =:= 0)) of
                                    true -> 4398046511104;
                                    false -> 0
                                end,
                                (X0Hi bor (X1Hi bor (X1GenOnly bor (FpKeep bor (xav_a64_sa_eval_sum(Sv, In10) band 1152914907537080319)))))
                        end
                    end
                end
            end
    end.

%% Build an AArch64 R1-R4 GC-root abstract state vector (16 slots):
%%   5: nfx (non-fixnum tagged mask), 12: cmp-fx-m (bitmask of GPRs proven fixnum on eq/cbz),
%%   14: pfix (proven-fixnum mask: (w & 7) == 0), 15: orr-m (map rd -> bitmask of orr-r inputs for combined tag checks).
% local
% -spec xav_a64_gc_mk(integer(), boolean(), integer(), integer(), integer(), integer(), integer(), integer(), xai_int_int_map(), xai_int_int_map(), integer(), xai_int_int_map(), integer(), integer(), integer(), xai_int_int_map()) -> list().
xav_a64_gc_mk(Sp, Fr, Fp, Hn, Rr, Nfx, Am, Vn, Sl, Cs, Cd, Csl, Cfxm, Cinv, Pfix, Orrm) ->
    al_vec([Sp, Fr, Fp, Hn, Rr, Nfx, Am, Vn, Sl, Cs, Cd, Csl, Cfxm, Cinv, Pfix, Orrm]).

%% True when AIR parameter fact list `fs` carries the verified `fix` fact.
% local
% -spec xav_a64_gc_facts_fix_p(any()) -> boolean().
xav_a64_gc_facts_fix_p(Fs) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> nil;
        false -> case (xav_air_id(al_car(Fs)) =:= "fix") of
            true -> true;
            false -> xav_a64_gc_facts_fix_p(al_cdr(Fs))
        end
    end.

%% Compute `(values gpr-pfix extra-pfix)` bitmasks from verified AIR-L parameter list `ps` (`(name ty [facts])`):
%% `gpr-pfix` bits `0..7` cover `x0..x7`, `extra-pfix` bit `k` covers TC extra-arg `k` at `[x28 + 512 + 8*k]`.
% local
% -spec xav_a64_gc_air_pfix_loop(any(), integer(), integer(), integer()) -> {integer(), integer()}.
xav_a64_gc_air_pfix_loop(Ps, G, Gm, Em) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> {values, Gm, Em};
        false ->
            P = al_car(Ps),
            Ty = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true -> al_nth(1, P);
                false -> nil
            end,
            IsFp = case xav_t2_rep_fp_p(Ty) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xav_t2_rep_simd_p(Ty)
            end,
            Fs = case ((is_list(P) andalso P =/= []) andalso (xav_list_len(P) >= 3)) of
                true -> al_nth(2, P);
                false -> nil
            end,
            IsVal = (xav_air_id(Ty) =:= "val"),
            IsFx = case al_truthy(IsVal) of true -> xav_a64_gc_facts_fix_p(Fs); false -> nil end,
            case al_truthy(IsFp) of
                true -> xav_a64_gc_air_pfix_loop(al_cdr(Ps), G, Gm, Em);
                false ->
                    Ngm = case (al_truthy(IsFx) andalso (G < 8)) of
                        true -> (Gm bor xav_bit(G));
                        false -> Gm
                    end,
                    Nem = case (al_truthy(IsFx) andalso (G >= 8) andalso (G < 60)) of
                        true -> (Em bor xav_bit(al_wrap((G - 8))));
                        false -> Em
                    end,
                    xav_a64_gc_air_pfix_loop(al_cdr(Ps), al_wrap((G + 1)), Ngm, Nem)
            end
    end.

%% Collect MIR labels of sibling functions whose verified AIR-L calls carry `(facts fix)` (already checked by AIR verifier).
% local
% -spec xav_a64_gc_scan_fixcalls_insts(any(), xai_str_set()) -> xai_str_set().
xav_a64_gc_scan_fixcalls_insts(Insts, Acc) ->
    case (not (is_list(Insts) andalso Insts =/= [])) of
        true -> Acc;
        false ->
            It = al_car(Insts),
            Acc1 = case ((is_list(It) andalso It =/= []) andalso
                (xav_air_id(al_car(It)) =:= "=") andalso
                (xav_list_len(It) >= 4)) of
                true ->
                    Rhs = al_nth(2, It),
                    Rop = case (is_list(Rhs) andalso Rhs =/= []) of
                        true -> xav_air_id(al_car(Rhs));
                        false -> ""
                    end,
                    Callee = case (((Rop =:= "call") orelse (Rop =:= "call.u")) andalso
                        al_pairp(al_cdr(Rhs)) andalso
                        al_pairp(al_nth(1, Rhs)) andalso
                        (xav_air_id(al_car(al_nth(1, Rhs))) =:= "sym")) of
                        true -> xav_air_id(al_nth(1, al_nth(1, Rhs)));
                        false -> nil
                    end,
                    case (is_list(Callee) andalso al_truthy(xav_a64_gc_inst_has_fix_fact_p(al_cdr(al_cdr(al_cdr(It)))))) of
                        true -> al_put(Acc, Callee, true);
                        false -> Acc
                    end;
                false -> Acc
            end,
            xav_a64_gc_scan_fixcalls_insts(al_cdr(Insts), Acc1)
    end.

%% True when trailing clauses of an AIR `(= ...)` form include `(facts ... fix ...)`.
% local
% -spec xav_a64_gc_inst_has_fix_fact_p(any()) -> boolean().
xav_a64_gc_inst_has_fix_fact_p(Clauses) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Clauses)) andalso
            (xav_air_id(al_car(al_car(Clauses))) =:= "facts") andalso
            al_truthy(xav_a64_gc_facts_fix_p(al_cdr(al_car(Clauses))))) of
            true -> true;
            false -> xav_a64_gc_inst_has_fix_fact_p(al_cdr(Clauses))
        end
    end.

%% Scan all blocks of AIR-L functions `afns` for verified `(facts fix)` direct call targets.
% local
% -spec xav_a64_gc_scan_fixcalls_blks(any(), xai_str_set()) -> xai_str_set().
xav_a64_gc_scan_fixcalls_blks(Blks, Acc) ->
    case (not (is_list(Blks) andalso Blks =/= [])) of
        true -> Acc;
        false ->
            B = al_car(Blks),
            xav_a64_gc_scan_fixcalls_blks(
                al_cdr(Blks),
                case ((is_list(B) andalso B =/= []) andalso
                    (xav_air_id(al_car(B)) =:= "block") andalso
                    (xav_list_len(B) >= 4)) of
                    true -> xav_a64_gc_scan_fixcalls_insts(al_cdr(al_cdr(al_cdr(B))), Acc);
                    false -> Acc
                end
            )
    end.

%% Collect local SSA names in `afn` proven to be tagged fixnums (`(fix)` params, `h.const (i ...)`, `l.fix.word`, `(facts ... fix)`).
% local
% -spec xav_a64_gc_fn_fix_vars_params(any(), xai_str_set()) -> xai_str_set().
xav_a64_gc_fn_fix_vars_params(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false ->
            P = al_car(Ps),
            Nm = case (is_list(P) andalso P =/= []) of
                true -> xav_air_id(al_car(P));
                false -> nil
            end,
            Fs = case ((is_list(P) andalso P =/= []) andalso (xav_list_len(P) >= 3)) of
                true -> al_nth(2, P);
                false -> nil
            end,
            xav_a64_gc_fn_fix_vars_params(
                al_cdr(Ps),
                case (is_list(Nm) andalso al_truthy(xav_a64_gc_facts_fix_p(Fs))) of
                    true -> al_put(Acc, Nm, true);
                    false -> Acc
                end
            )
    end.

%% Scan instructions of one block to add proven-fixnum SSA destinations into `acc` (consulting GFP `cand` for calls).
% local
% -spec xav_a64_gc_fn_fix_vars_insts(any(), xai_str_int_map(), xai_str_set()) -> xai_str_set().
xav_a64_gc_fn_fix_vars_insts(Insts, Cand, Acc) ->
    case (not (is_list(Insts) andalso Insts =/= [])) of
        true -> Acc;
        false ->
            It = al_car(Insts),
            Acc1 = case ((is_list(It) andalso It =/= []) andalso
                (xav_air_id(al_car(It)) =:= "=") andalso
                (xav_list_len(It) >= 3)) of
                true ->
                    Dst = al_nth(1, It),
                    Rhs = al_nth(2, It),
                    Rop = case (is_list(Rhs) andalso Rhs =/= []) of
                        true -> xav_air_id(al_car(Rhs));
                        false -> ""
                    end,
                    Cm = case (((Rop =:= "call") orelse (Rop =:= "call.u")) andalso
                        al_pairp(al_cdr(Rhs)) andalso
                        al_pairp(al_nth(1, Rhs)) andalso
                        (xav_air_id(al_car(al_nth(1, Rhs))) =:= "sym")) of
                        true -> al_map_get_or(Cand, xav_air_id(al_nth(1, al_nth(1, Rhs))), 0);
                        false -> 0
                    end,
                    case ((is_list(Dst) andalso Dst =/= []) andalso al_pairp(al_car(Dst))) of
                        true ->
                            case (Cm > 0) of
                                true -> xav_a64_gc_mv_call_fix(Dst, 0, Cm, Acc);
                                false -> Acc
                            end;
                        false ->
                            Dnm = case (is_list(Dst) andalso Dst =/= []) of
                                true -> xav_air_id(al_car(Dst));
                                false -> nil
                            end,
                            IsFx = case (not ((Cm band 1) =:= 0)) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (Rop =:= "l.fix.word") of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            case ((Rop =:= "h.const") andalso
                                                al_pairp(al_cdr(Rhs)) andalso
                                                al_pairp(al_nth(1, Rhs)) andalso
                                                (xav_air_id(al_car(al_nth(1, Rhs))) =:= "i")) of
                                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                _ ->
                                                    case case ((Rop =:= "h.refine") orelse (Rop =:= "l.copy") orelse (Rop =:= "h.copy")) of
                                                        true ->
                                                            case al_pairp(al_cdr(Rhs)) of
                                                                true ->
                                                                    begin
                                                                        Sn = xav_air_id(al_nth(1, Rhs)),
                                                                        (is_list(Sn) andalso maps:is_key(Sn, Acc))
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end of
                                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                        _ ->
                                                            xav_a64_gc_inst_has_fix_fact_p(al_cdr(al_cdr(al_cdr(It))))
                                                    end
                                            end
                                    end
                            end,
                            case (is_list(Dnm) andalso al_truthy(IsFx)) of
                                true -> al_put(Acc, Dnm, true);
                                false -> Acc
                            end
                    end;
                false -> Acc
            end,
            xav_a64_gc_fn_fix_vars_insts(al_cdr(Insts), Cand, Acc1)
    end.

%% Scan all blocks of `afn` for proven-fixnum SSA names (entry/block params and instructions, one pass).
% local
% -spec xav_a64_gc_fn_fix_vars_blks_raw(any(), xai_str_int_map(), xai_str_set()) -> xai_str_set().
xav_a64_gc_fn_fix_vars_blks_raw(Blks, Cand, Acc) ->
    case (not (is_list(Blks) andalso Blks =/= [])) of
        true -> Acc;
        false ->
            B = al_car(Blks),
            case ((is_list(B) andalso B =/= []) andalso
                (xav_air_id(al_car(B)) =:= "block") andalso
                (xav_list_len(B) >= 4)) of
                true ->
                    A1 = xav_a64_gc_fn_fix_vars_params(al_nth(2, B), Acc),
                    xav_a64_gc_fn_fix_vars_blks_raw(
                        al_cdr(Blks),
                        Cand,
                        xav_a64_gc_fn_fix_vars_insts(al_cdr(al_cdr(al_cdr(B))), Cand, A1)
                    );
                false -> xav_a64_gc_fn_fix_vars_blks_raw(al_cdr(Blks), Cand, Acc)
            end
    end.

%% Iterate instruction + non-entry non-handler block-parameter fixnum closure to fixpoint (bounded by `rem` rounds).
% local
% -spec xav_a64_gc_fn_fix_vars_fp(any(), xai_str_int_map(), map(), xai_str_set(), xai_str_set(), integer()) -> xai_str_set().
xav_a64_gc_fn_fix_vars_fp(Blks, Cand, Jmap, Bad, Acc, Rem) ->
    case (Rem =< 0) of
        true -> Acc;
        false ->
            A1 = xav_a64_gc_fn_fix_vars_blks_raw(Blks, Cand, Acc),
            {values, A2, _Chg} = xav_a64_gc_bparam_fix_sweep(Blks, Jmap, Bad, A1, nil),
            case (al_len(A2) =:= al_len(Acc)) of
                true -> A2;
                false -> xav_a64_gc_fn_fix_vars_fp(Blks, Cand, Jmap, Bad, A2, al_wrap((Rem - 1)))
            end
    end.

%% Scan all blocks of `afn` for proven-fixnum SSA names, closing over copies, direct calls, and non-entry non-handler phis.
% local
% -spec xav_a64_gc_fn_fix_vars_blks(any(), xai_str_int_map(), xai_str_set()) -> xai_str_set().
xav_a64_gc_fn_fix_vars_blks(Blks, Cand, Acc) ->
    A1 = xav_a64_gc_fn_fix_vars_blks_raw(Blks, Cand, Acc),
    case (not al_truthy(xav_a64_gc_any_nonentry_bparams_p(Blks, nil))) of
        true ->
            A2 = xav_a64_gc_fn_fix_vars_blks_raw(Blks, Cand, A1),
            case (al_len(A2) =:= al_len(A1)) of
                true -> A2;
                false -> xav_a64_gc_fn_fix_vars_fp(Blks, Cand, #{}, #{}, A2, 6)
            end;
        false ->
            {values, Jmap, Bad} = xav_a64_gc_collect_bparam_cfg(Blks, nil, #{}, #{}),
            xav_a64_gc_fn_fix_vars_fp(Blks, Cand, Jmap, Bad, A1, 8)
    end.

%% Return the last element of non-empty list `xs`, or nil.
% local
% -spec xav_a64_gc_last_elem(any()) -> any().
xav_a64_gc_last_elem(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_car(Xs);
            false -> xav_a64_gc_last_elem(al_cdr(Xs))
        end
    end.

%% Return `t` when every parameter/return type in AIR-L return-type list `rtys` is `"val"` (so return index == GPR `x0..x7`).
% local
% -spec xav_a64_gc_all_val_rtys_p(any()) -> boolean().
xav_a64_gc_all_val_rtys_p(Rtys) ->
    case (not (is_list(Rtys) andalso Rtys =/= [])) of
        true -> true;
        false -> case (xav_air_id(al_car(Rtys)) =:= "val") of
            true -> xav_a64_gc_all_val_rtys_p(al_cdr(Rtys));
            false -> nil
        end
    end.

%% Compute 8-bit proven-fixnum bitmask (`x0..x7`) of `ret`/`ret.u` operands `args` given proven-fixnum SSA set `fvars`.
% local
% -spec xav_a64_gc_ret_args_fix_mask(any(), integer(), xai_str_set(), integer()) -> integer().
xav_a64_gc_ret_args_fix_mask(Args, I, Fvars, Acc) ->
    case ((not (is_list(Args) andalso Args =/= [])) orelse (I >= 8)) of
        true -> Acc;
        false ->
            Arg = al_car(Args),
            IsFx = case ((is_list(Arg) andalso Arg =/= []) andalso (xav_air_id(al_car(Arg)) =:= "i")) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    begin
                        Vn = xav_air_id(Arg),
                        (is_list(Vn) andalso maps:is_key(Vn, Fvars))
                    end
            end,
            xav_a64_gc_ret_args_fix_mask(
                al_cdr(Args),
                al_wrap((I + 1)),
                Fvars,
                case al_truthy(IsFx) of
                    true -> (Acc bor xav_bit(I));
                    false -> Acc
                end
            )
    end.

%% Intersect 8-bit proven-fixnum return bitmask (`x0..x7`) across every `ret`/`tailcall` terminator in `blks`.
% local
% -spec xav_a64_gc_fn_rets_fix_mask(any(), xai_str_set(), xai_str_int_map(), integer()) -> integer().
xav_a64_gc_fn_rets_fix_mask(Blks, Fvars, Cand, Acc) ->
    case ((not (is_list(Blks) andalso Blks =/= [])) orelse (Acc =:= 0)) of
        true -> Acc;
        false ->
            B = al_car(Blks),
            case (not ((is_list(B) andalso B =/= []) andalso
                (xav_air_id(al_car(B)) =:= "block") andalso
                (xav_list_len(B) >= 4))) of
                true -> xav_a64_gc_fn_rets_fix_mask(al_cdr(Blks), Fvars, Cand, Acc);
                false ->
                    Tm = xav_a64_gc_last_elem(al_cdr(al_cdr(al_cdr(B)))),
                    Top = case (is_list(Tm) andalso Tm =/= []) of
                        true -> xav_air_id(al_car(Tm));
                        false -> ""
                    end,
                    case ((Top =:= "ret") orelse (Top =:= "ret.u")) of
                        true -> xav_a64_gc_fn_rets_fix_mask(
                            al_cdr(Blks),
                            Fvars,
                            Cand,
                            (Acc band xav_a64_gc_ret_args_fix_mask(al_cdr(Tm), 0, Fvars, 0))
                        );
                        false -> case ((Top =:= "tailcall") orelse (Top =:= "tailcall.u")) of
                            true -> Tc = case (al_pairp(al_cdr(Tm)) andalso
                                al_pairp(al_nth(1, Tm)) andalso
                                (xav_air_id(al_car(al_nth(1, Tm))) =:= "sym")) of
                                true -> xav_air_id(al_nth(1, al_nth(1, Tm)));
                                false -> ""
                            end,
                            xav_a64_gc_fn_rets_fix_mask(al_cdr(Blks), Fvars, Cand, (Acc band al_map_get_or(Cand, Tc, 0)));
                            false -> case ((Top =:= "tailcall.rt") orelse (Top =:= "tailcall.clo")) of
                                true -> 0;
                                false -> xav_a64_gc_fn_rets_fix_mask(al_cdr(Blks), Fvars, Cand, Acc)
                            end
                        end
                    end
            end
    end.

%% True when block list `blks` contains at least one `(block ...)` form (excluding body-less `extern` declarations).
% local
% -spec xav_a64_gc_has_blk_p(any()) -> boolean().
xav_a64_gc_has_blk_p(Blks) ->
    case (not (is_list(Blks) andalso Blks =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Blks)) andalso
            (xav_air_id(al_car(al_car(Blks))) =:= "block") andalso
            (xav_list_len(al_car(Blks)) >= 4)) of
            true -> true;
            false -> xav_a64_gc_has_blk_p(al_cdr(Blks))
        end
    end.

%% Collect all defined AIR-L functions (with >= 1 block) having `val` or all-`val` MV return signature mapped to `255` for GFP.
% local
% -spec xav_a64_gc_air_fn_masks(any(), xai_str_int_map()) -> xai_str_int_map().
xav_a64_gc_air_fn_masks(Afns, Acc) ->
    case (not (is_list(Afns) andalso Afns =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Afns),
            Fnm = case ((is_list(F) andalso F =/= []) andalso (xav_list_len(F) >= 6)) of
                true -> xav_air_id(al_nth(1, F));
                false -> nil
            end,
            Rtys = case ((is_list(F) andalso F =/= []) andalso (xav_list_len(F) >= 6)) of
                true -> al_nth(4, F);
                false -> nil
            end,
            Ok = case ((xav_air_id(Rtys) =:= "val") orelse
                ((is_list(Rtys) andalso Rtys =/= []) andalso al_truthy(xav_a64_gc_all_val_rtys_p(Rtys)))) of
                true ->
                    xav_a64_gc_has_blk_p(al_cdr(al_cdr(al_cdr(al_cdr(F)))));
                false -> nil
            end,
            xav_a64_gc_air_fn_masks(
                al_cdr(Afns),
                case (is_list(Fnm) andalso al_truthy(Ok)) of
                    true -> al_put(Acc, Fnm, 255);
                    false -> Acc
                end
            )
    end.

%% Insert target block names from `(bname . args)` pairs `refs` into `hset`.
% local
% -spec xav_a64_gc_add_ref_names(list(), xai_str_set()) -> xai_str_set().
xav_a64_gc_add_ref_names(Refs, Hset) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Hset;
        false -> xav_a64_gc_add_ref_names(al_cdr(Refs), al_put(Hset, al_car(al_car(Refs)), true))
    end.

%% Record `(blk bname ...)` instruction operands in `insts` into `hset` so unwind/handler targets stay excluded.
% local
% -spec xav_a64_gc_blk_opnds_set(any(), xai_str_set()) -> xai_str_set().
xav_a64_gc_blk_opnds_set(Insts, Hset) ->
    case (not (is_list(Insts) andalso Insts =/= [])) of
        true -> Hset;
        false ->
            It = al_car(Insts),
            Rhs = case ((is_list(It) andalso It =/= []) andalso
                (xav_air_id(al_car(It)) =:= "=") andalso
                (xav_list_len(It) >= 3)) of
                true -> al_nth(2, It);
                false -> It
            end,
            Refs = case (is_list(Rhs) andalso Rhs =/= []) of
                true -> xav_air_collect_blk_opnds_loop(al_cdr(Rhs), nil);
                false -> nil
            end,
            xav_a64_gc_blk_opnds_set(al_cdr(Insts), xav_a64_gc_add_ref_names(Refs, Hset))
    end.

%% Append `(bname . args)` terminator edges `refs` into `jmap` (`bname -> list of arg-lists`).
% local
% -spec xav_a64_gc_add_edges(list(), map()) -> map().
xav_a64_gc_add_edges(Refs, Jmap) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Jmap;
        false ->
            R = al_car(Refs),
            Bn = al_car(R),
            xav_a64_gc_add_edges(
                al_cdr(Refs),
                al_put(Jmap, Bn, al_cons(al_cdr(R), al_map_get_or(Jmap, Bn, nil)))
            )
    end.

%% Extract outgoing `(bname . args)` edges from raw AIR-L terminator `tm` (`jump`, `br`, `switch`).
% local
% -spec xav_a64_gc_bparam_term_edges(any()) -> list().
xav_a64_gc_bparam_term_edges(Tm) ->
    case (not (is_list(Tm) andalso Tm =/= [])) of
        true -> nil;
        false ->
            Op = xav_air_id(al_car(Tm)),
            Args = al_cdr(Tm),
            case ((Op =:= "jump") andalso (is_list(Args) andalso Args =/= [])) of
                true -> case al_pairp(al_car(Args)) of
                    true ->
                        {values, Ok, R, _E} = xav_air_parse_blk_ref(al_car(Args)),
                        case al_truthy(Ok) of
                            true -> [R];
                            false -> nil
                        end;
                    false ->
                        Bn = xav_air_id(al_car(Args)),
                        case is_list(Bn) of
                            true -> [al_cons(Bn, al_cdr(Args))];
                            false -> nil
                        end
                end;
                false -> case ((Op =:= "br") andalso (xav_list_len(Args) =:= 3)) of
                    true -> {values, Ok1, R1, _E1} = xav_air_parse_blk_ref(al_nth(1, Args)),
                    {values, Ok2, R2, _E2} = xav_air_parse_blk_ref(al_nth(2, Args)),
                    (case al_truthy(Ok1) of
    true -> [R1];
    false -> nil
end ++ case al_truthy(Ok2) of
    true -> [R2];
    false -> nil
end);
                    false -> case ((Op =:= "switch") andalso
                        (xav_list_len(Args) >= 3) andalso
                        al_pairp(al_nth(2, Args)) andalso
                        (xav_air_id(al_car(al_nth(2, Args))) =:= "default") andalso
                        al_pairp(al_cdr(al_nth(2, Args)))) of
                        true -> {values, OkA, Arefs, _Ea} = case al_null(al_nth(1, Args)) of
                            true -> {values, true, nil, nil};
                            false -> xav_air_parse_sw_arms(al_nth(1, Args), nil)
                        end,
                        {values, OkD, Dref, _Ed} = xav_air_parse_blk_ref(al_nth(1, al_nth(2, Args))),
                        (case al_truthy(OkD) of
    true -> [Dref];
    false -> nil
end ++ case al_truthy(OkA) of
    true -> Arefs;
    false -> nil
end);
                        false -> nil
                    end
                end
            end
    end.

%% Collect `(values jmap bad-blks)` across `blks`: incoming `jump`/`br`/`switch` edge-arg lists plus entry/handler set.
% local
% -spec xav_a64_gc_collect_bparam_cfg(any(), boolean(), map(), xai_str_set()) -> {map(), xai_str_set()}.
xav_a64_gc_collect_bparam_cfg(Blks, SeenEntry, Jmap, Bad) ->
    case (not (is_list(Blks) andalso Blks =/= [])) of
        true -> {values, Jmap, Bad};
        false ->
            B = al_car(Blks),
            case (not ((is_list(B) andalso B =/= []) andalso
                (xav_air_id(al_car(B)) =:= "block") andalso
                (xav_list_len(B) >= 4))) of
                true -> xav_a64_gc_collect_bparam_cfg(al_cdr(Blks), SeenEntry, Jmap, Bad);
                false ->
                    Bn = xav_air_id(al_nth(1, B)),
                    Body = al_cdr(al_cdr(al_cdr(B))),
                    Tm = xav_a64_gc_last_elem(Body),
                    J1 = xav_a64_gc_add_edges(xav_a64_gc_bparam_term_edges(Tm), Jmap),
                    _Th1 = case (is_list(Bn) andalso ((not al_truthy(SeenEntry)) orelse al_truthy(xav_a64_gc_blk_handler_p(B)))) of
                        true -> al_put(Bad, Bn, true);
                        false -> Bad
                    end,
                    _Th2 = xav_a64_gc_blk_opnds_set(Body, _Th1),
                    xav_a64_gc_collect_bparam_cfg(al_cdr(Blks), true, J1, _Th2)
            end
    end.

%% True when every incoming edge in `edges` supplies a proven-fixnum operand (`(i ...)` or in `fvars`) at slot `idx`.
% local
% -spec xav_a64_gc_edges_all_fix_p(any(), integer(), xai_str_set()) -> boolean().
xav_a64_gc_edges_all_fix_p(Edges, Idx, Fvars) ->
    case (not (is_list(Edges) andalso Edges =/= [])) of
        true -> true;
        false ->
            Args = al_car(Edges),
            case ((is_list(Args) andalso Args =/= []) andalso (xav_list_len(Args) > Idx)) of
                true ->
                    Arg = al_nth(Idx, Args),
                    Ok = case ((is_list(Arg) andalso Arg =/= []) andalso (xav_air_id(al_car(Arg)) =:= "i")) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            begin
                                Vn = xav_air_id(Arg),
                                (is_list(Vn) andalso maps:is_key(Vn, Fvars))
                            end
                    end,
                    case al_truthy(Ok) of
                        true -> xav_a64_gc_edges_all_fix_p(al_cdr(Edges), Idx, Fvars);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Add `val` block parameters of `ps` whose incoming edges in `edges` all pass proven-fixnum values into `fvars`.
% local
% -spec xav_a64_gc_bparam_fix_ps(any(), integer(), any(), xai_str_set(), boolean()) -> {xai_str_set(), boolean()}.
xav_a64_gc_bparam_fix_ps(Ps, Idx, Edges, Fvars, Chg) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> {values, Fvars, Chg};
        false ->
            P = al_car(Ps),
            Nm = case (is_list(P) andalso P =/= []) of
                true -> xav_air_id(al_car(P));
                false -> nil
            end,
            Ty = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
                true -> xav_air_id(al_nth(1, P));
                false -> nil
            end,
            Add = case is_list(Nm) of
                true ->
                    case (Ty =:= "val") of
                        true ->
                            case (not maps:is_key(Nm, Fvars)) of
                                true ->
                                    xav_a64_gc_edges_all_fix_p(Edges, Idx, Fvars);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xav_a64_gc_bparam_fix_ps(
                al_cdr(Ps),
                al_wrap((Idx + 1)),
                Edges,
                case al_truthy(Add) of
                    true -> al_put(Fvars, Nm, true);
                    false -> Fvars
                end,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Add end
            )
    end.

%% True when AIR-L block `b` carries a `(attrs ... handler ...)` or `(attrs ... (handler ...) ...)` clause.
% local
% -spec xav_a64_gc_blk_handler_p(any()) -> boolean().
xav_a64_gc_blk_handler_p(B) ->
    Body = case ((is_list(B) andalso B =/= []) andalso (xav_list_len(B) >= 4)) of
        true -> al_cdr(al_cdr(al_cdr(B)));
        false -> nil
    end,
    case (is_list(Body) andalso Body =/= []) of
        true ->
            case al_pairp(al_car(Body)) of
                true ->
                    case (xav_air_id(al_car(al_car(Body))) =:= "attrs") of
                        true ->
                            xav_a64_gc_attrs_has_p(al_cdr(al_car(Body)), "handler");
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when attribute list `xs` contains `want` as an atom or headed clause `(want ...)`.
% local
% -spec xav_a64_gc_attrs_has_p(any(), string()) -> boolean().
xav_a64_gc_attrs_has_p(Xs, Want) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case ((xav_air_id(al_car(Xs)) =:= Want) orelse
            (al_pairp(al_car(Xs)) andalso (xav_air_id(al_car(al_car(Xs))) =:= Want))) of
            true -> true;
            false -> xav_a64_gc_attrs_has_p(al_cdr(Xs), Want)
        end
    end.

%% One monotone sweep promoting parameterized non-entry non-handler block params in `blks` whose edges are all fixnum.
% local
% -spec xav_a64_gc_bparam_fix_sweep(any(), map(), xai_str_set(), xai_str_set(), boolean()) -> {xai_str_set(), boolean()}.
xav_a64_gc_bparam_fix_sweep(Blks, Jmap, Bad, Fvars, Chg) ->
    case (not (is_list(Blks) andalso Blks =/= [])) of
        true -> {values, Fvars, Chg};
        false ->
            B = al_car(Blks),
            case ((is_list(B) andalso B =/= []) andalso
                (xav_air_id(al_car(B)) =:= "block") andalso
                (xav_list_len(B) >= 4) andalso
                al_pairp(al_nth(2, B))) of
                true ->
                    Bn = xav_air_id(al_nth(1, B)),
                    Edges = case (is_list(Bn) andalso (not maps:is_key(Bn, Bad))) of
                        true -> al_map_get_or(Jmap, Bn, nil);
                        false -> nil
                    end,
                    case (is_list(Edges) andalso Edges =/= []) of
                        true ->
                            {values, Fv1, C1} = xav_a64_gc_bparam_fix_ps(al_nth(2, B), 0, Edges, Fvars, Chg),
                            xav_a64_gc_bparam_fix_sweep(al_cdr(Blks), Jmap, Bad, Fv1, C1);
                        false -> xav_a64_gc_bparam_fix_sweep(al_cdr(Blks), Jmap, Bad, Fvars, Chg)
                    end;
                false -> xav_a64_gc_bparam_fix_sweep(al_cdr(Blks), Jmap, Bad, Fvars, Chg)
            end
    end.

%% True when any non-entry block in `blks` declares at least one block parameter.
% local
% -spec xav_a64_gc_any_nonentry_bparams_p(any(), boolean()) -> boolean().
xav_a64_gc_any_nonentry_bparams_p(Blks, SeenEntry) ->
    case (not (is_list(Blks) andalso Blks =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Blks)) andalso
            (xav_air_id(al_car(al_car(Blks))) =:= "block") andalso
            (xav_list_len(al_car(Blks)) >= 4)) of
            true -> case (al_truthy(SeenEntry) andalso al_pairp(al_nth(2, al_car(Blks)))) of
                true -> true;
                false -> xav_a64_gc_any_nonentry_bparams_p(al_cdr(Blks), true)
            end;
            false -> xav_a64_gc_any_nonentry_bparams_p(al_cdr(Blks), SeenEntry)
        end
    end.

%% One greatest-fixpoint pruning pass over `afns`, narrowing each function's 8-bit `x0..x7` fixnum return mask.
% local
% -spec xav_a64_gc_gfp_fixret_pass(any(), xai_str_int_map(), xai_str_int_map(), boolean()) -> {xai_str_int_map(), boolean()}.
xav_a64_gc_gfp_fixret_pass(Afns, Cand, Acc, Chg) ->
    case (not (is_list(Afns) andalso Afns =/= [])) of
        true -> {values, Acc, Chg};
        false ->
            F = al_car(Afns),
            case ((is_list(F) andalso F =/= []) andalso (xav_list_len(F) >= 5)) of
                true ->
                    Fnm = xav_air_id(al_nth(1, F)),
                    Old = case is_list(Fnm) of
                        true -> al_map_get_or(Cand, Fnm, 0);
                        false -> 0
                    end,
                    case (Old > 0) of
                        true ->
                            Blks = al_cdr(al_cdr(al_cdr(al_cdr(F)))),
                            Fvars = xav_a64_gc_fn_fix_vars_blks(Blks, Cand, xav_a64_gc_fn_fix_vars_params(al_nth(2, F), #{})),
                            Nm = (Old band xav_a64_gc_fn_rets_fix_mask(Blks, Fvars, Cand, Old)),
                            xav_a64_gc_gfp_fixret_pass(
                                al_cdr(Afns),
                                Cand,
                                case (Nm > 0) of
                                    true -> al_put(Acc, Fnm, Nm);
                                    false -> Acc
                                end,
                                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nm =:= Old)) end
                            );
                        false -> xav_a64_gc_gfp_fixret_pass(al_cdr(Afns), Cand, Acc, Chg)
                    end;
                false -> xav_a64_gc_gfp_fixret_pass(al_cdr(Afns), Cand, Acc, Chg)
            end
    end.

%% Iterate greatest-fixpoint pruning to convergence (closing mutual tailcall cycles across single & multi-value returns).
% local
% -spec xav_a64_gc_gfp_fixret_loop(any(), xai_str_int_map(), integer()) -> xai_str_int_map().
xav_a64_gc_gfp_fixret_loop(Afns, Cand, Rem) ->
    case ((Rem =< 0) orelse (al_len(Cand) =:= 0)) of
        true ->
            case (Rem =< 0) of
                true -> #{};
                false -> Cand
            end;
        false ->
            {values, Nxt, Chg} = xav_a64_gc_gfp_fixret_pass(Afns, Cand, #{}, nil),
            case (not al_truthy(Chg)) of
                true -> Nxt;
                false -> xav_a64_gc_gfp_fixret_loop(Afns, Nxt, al_wrap((Rem - 1)))
            end
    end.

%% Merge verified `(facts fix)` direct call targets (bit 0 = `x0`) into 8-bit fixnum return mask map `acc`.
% local
% -spec xav_a64_gc_merge_fixcalls(list(), xai_str_int_map()) -> xai_str_int_map().
xav_a64_gc_merge_fixcalls(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xav_a64_gc_merge_fixcalls(al_cdr(Ks), al_put(Acc, K, (al_map_get_or(Acc, K, 0) bor 1)))
    end.

%% Collect verified `(facts fix)` direct call targets across `afns`.
% local
% -spec xav_a64_gc_scan_fixcalls_fns(any(), xai_str_set()) -> xai_str_set().
xav_a64_gc_scan_fixcalls_fns(Afns, Acc) ->
    case (not (is_list(Afns) andalso Afns =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Afns),
            xav_a64_gc_scan_fixcalls_fns(
                al_cdr(Afns),
                case ((is_list(F) andalso F =/= []) andalso (xav_list_len(F) >= 5)) of
                    true -> xav_a64_gc_scan_fixcalls_blks(al_cdr(al_cdr(al_cdr(al_cdr(F)))), Acc);
                    false -> Acc
                end
            )
    end.

%% Map verified AIR-L 8-bit fixnum-return masks in `air-fix` onto MIR labels of `fents`.
% local
% -spec xav_a64_gc_map_fixret_mir(list(), xai_str_int_map(), xai_str_int_map()) -> xai_str_int_map().
xav_a64_gc_map_fixret_mir(Fents, AirFix, Acc) ->
    case (Fents =:= nil orelse Fents =:= []) of
        true -> Acc;
        false ->
            Fe = al_car(Fents),
            Mnm = case ((is_list(Fe) andalso Fe =/= []) andalso is_list(al_nth(0, Fe))) of
                true -> al_nth(0, Fe);
                false -> nil
            end,
            Ev = case ((is_list(Fe) andalso Fe =/= []) andalso (xav_list_len(Fe) >= 7)) of
                true -> al_nth(6, Fe);
                false -> nil
            end,
            Anm = case ((is_list(Ev) andalso Ev =/= []) andalso (al_car(Ev) =:= ev)) of
                true -> xav_t2_find_air_fn_tag(Ev);
                false -> nil
            end,
            M = case (is_list(Anm) andalso maps:is_key(Anm, AirFix)) of
                true -> maps:get(Anm, AirFix, nil);
                false -> case (is_list(Mnm) andalso maps:is_key(Mnm, AirFix)) of
                    true -> maps:get(Mnm, AirFix, nil);
                    false -> 0
                end
            end,
            xav_a64_gc_map_fixret_mir(
                al_cdr(Fents),
                AirFix,
                case ((M > 0) andalso is_list(Mnm)) of
                    true -> al_put(Acc, Mnm, M);
                    false -> Acc
                end
            )
    end.

%% Compute pure GFP `air-fn-name -> 8-bit x0..x7 fixnum return mask` over all return paths of verified AIR-L `lmod`.
% -spec xav_a64_gc_air_gfp_fixret(any()) -> xai_str_int_map().
xav_a64_gc_air_gfp_fixret(Lmod) ->
    case (not (is_list(Lmod) andalso Lmod =/= [])) of
        true -> #{};
        false ->
            Afns = xav_t2_lmod_funcs(Lmod),
            C0 = xav_a64_gc_air_fn_masks(Afns, #{}),
            xav_a64_gc_gfp_fixret_loop(Afns, C0, al_wrap((al_wrap((al_len(C0) * 8)) + 4)))
    end.

%% Build map `mir-name -> 8-bit x0..x7 fixnum return mask` over `mir-fns` from verified AIR-L module `lmod`.
% local
% -spec xav_a64_gc_local_fixret(list(), any()) -> xai_str_int_map().
xav_a64_gc_local_fixret(MirFns, Lmod) ->
    case (not (is_list(Lmod) andalso Lmod =/= [])) of
        true -> #{};
        false ->
            Afns = xav_t2_lmod_funcs(Lmod),
            Gfp = xav_a64_gc_air_gfp_fixret(Lmod),
            Af = xav_a64_gc_merge_fixcalls(maps:keys(xav_a64_gc_scan_fixcalls_fns(Afns, #{})), Gfp),
            case (al_len(Af) =:= 0) of
                true -> #{};
                false -> xav_a64_gc_map_fixret_mir(MirFns, Af, #{})
            end
    end.

%% Compute `(values gpr-pfix extra-pfix)` for `fent` from verified AIR-L module `lmod` (`0, 0` without AIR-L).
% local
% -spec xav_a64_gc_entry_pfix(list(), any()) -> {integer(), integer()}.
xav_a64_gc_entry_pfix(Fent, Lmod) ->
    case (not (is_list(Lmod) andalso Lmod =/= [])) of
        true -> {values, 0, 0};
        false ->
            Ev = case (xav_list_len(Fent) >= 7) of
                true -> al_nth(6, Fent);
                false -> nil
            end,
            Anm = case ((is_list(Ev) andalso Ev =/= []) andalso (al_car(Ev) =:= ev)) of
                true -> xav_t2_find_air_fn_tag(Ev);
                false -> nil
            end,
            Afn = case is_list(Anm) of
                true -> xav_t2_find_air_fn(Lmod, Anm);
                false -> case is_list(al_nth(0, Fent)) of
                    true -> xav_t2_find_air_fn(Lmod, al_nth(0, Fent));
                    false -> nil
                end
            end,
            case ((is_list(Afn) andalso Afn =/= []) andalso (xav_list_len(Afn) >= 3)) of
                true -> xav_a64_gc_air_pfix_loop(al_nth(2, Afn), 0, 0, 0);
                false -> {values, 0, 0}
            end
    end.

%% Initial entry state: x0..x7 (params), x9 (env, nfx), x19..x22 (caller GC roots) are tagged; all other GPRs raw.
%% `cinv` encodes tag-test provenance: `-2` none, `-1` NZCV flags (`tst-bm`/`cmp-i 0`), `0..30` GPR holding `(rn & 7)`.
%% `epfix` carries verified AIR-L `(fix)` parameter facts for `x0..x7`; `expfix` is stored in `orrm` key `128`.
% local
% -spec xav_a64_gc_entry_st(integer(), integer()) -> list().
xav_a64_gc_entry_st(Epfix, Expfix) ->
    xav_a64_gc_mk(
        0,
        nil,
        0,
        -1,
        2139618560,
        xav_bit(9),
        xav_bit(27),
        0,
        #{},
        #{},
        0,
        #{},
        0,
        -2,
        Epfix,
        case (Expfix =:= 0) of
            true -> #{};
            false -> al_put(#{}, 128, Expfix)
        end
    ).

%% True when GPR `r` (0..31) is proven fixnum (`(w & 7) == 0`) in `pfix` (`xzr` 31 is 0 = fixnum).
% local
% -spec xav_a64_gc_reg_pfix_p(integer(), integer()) -> boolean().
xav_a64_gc_reg_pfix_p(R, Pfix) ->
    ((R =:= 31) orelse ((R >= 0) andalso (R < 31) andalso (not ((Pfix band xav_bit(R)) =:= 0)))).

%% True when GPR `r` (0..31) is tagged (GC-safe) in `r-raw` (`xzr` 31 is 0 = fixnum).
% local
% -spec xav_a64_gc_reg_tag_p(integer(), integer()) -> boolean().
xav_a64_gc_reg_tag_p(R, Rr) ->
    ((R =:= 31) orelse ((R >= 0) andalso (R < 31) andalso ((Rr band xav_bit(R)) =:= 0))).

%% True when GPR `r` (0..31) is marked non-fixnum (`nil`/pointer) in `nfx`.
% local
% -spec xav_a64_gc_reg_nfx_p(integer(), integer()) -> boolean().
xav_a64_gc_reg_nfx_p(R, Nfx) ->
    ((R >= 0) andalso (R < 31) andalso (not ((Nfx band xav_bit(R)) =:= 0))).

%% Set or clear bit `r` (0..30) in bitmask `m`.
% local
% -spec xav_a64_gc_bset(integer(), integer(), boolean()) -> integer().
xav_a64_gc_bset(M, R, On) ->
    case ((R < 0) orelse (R >= 31)) of
        true -> M;
        false -> case al_truthy(On) of
            true -> (M bor xav_bit(R));
            false -> (M band (xav_bit(R) bxor -1))
        end
    end.

%% True when 64-bit constant `v` is GC-safe (fixnum `(v & 7) == 0`, `t` 3, or `nil` 7).
% local
% -spec xav_a64_gc_const_tag_p(integer()) -> boolean().
xav_a64_gc_const_tag_p(V) ->
    Tg = (V band 7),
    ((Tg =:= 0) orelse (V =:= 3) orelse (V =:= 7)).

%% True when `(and-bm rd rn immr imms)` clears low 3 bits (`1 <= immr <= 61` and `imms < immr`, e.g. `-8` = 61/60).
% local
% -spec xav_a64_gc_andbm_fix_p(integer(), integer()) -> boolean().
xav_a64_gc_andbm_fix_p(Immr, Imms) ->
    ((Immr >= 1) andalso (Immr =< 61) andalso (Imms >= 0) andalso (Imms < Immr)).

%% True when `(ubfm rd rn immr imms)` is a `ubfiz`/`lsl` left-inserting by `64 - immr >= 3` bits (`1 <= immr <= 61`, `0 <= imms < immr`).
% local
% -spec xav_a64_gc_ubfm_fix_p(integer(), integer()) -> boolean().
xav_a64_gc_ubfm_fix_p(Immr, Imms) ->
    ((Immr >= 1) andalso (Immr =< 61) andalso (Imms >= 0) andalso (Imms < Immr)).

%% True when `ins` is any AArch64 store instruction recognized by `xav-a64-store-span`.
% local
% -spec xav_a64_gc_store_p(list()) -> boolean().
xav_a64_gc_store_p(Ins) ->
    {values, IsSt, _B, _Lo, _Hi} = xav_a64_store_span(Ins),
    IsSt.

%% True when `tgt` is a local user function proven non-allocating or a strict-noalloc/trap runtime label.
% local
% -spec xav_a64_gc_nogc_call_p(any(), xai_str_set(), xai_str_set()) -> boolean().
xav_a64_gc_nogc_call_p(Tgt, StrictNoalloc, LocalNogc) ->
    case is_list(Tgt) of
        true ->
            case xav_a64_trap_lbl_p(Tgt) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (maps:is_key(Tgt, StrictNoalloc) orelse maps:is_key(Tgt, LocalNogc))
            end;
        false -> nil
    end.

%% Scan instructions `i..n-1` of one AArch64 function for GC-capable call targets: returns `(values gc-p callees)`.
% local
% -spec xav_a64_gc_scan_nogc(list(), integer(), integer(), xai_str_set(), xai_str_set(), boolean(), list()) -> {boolean(), list()}.
xav_a64_gc_scan_nogc(Imap, I, N, Known, Sn, Gc, Cs) ->
    case (al_truthy(Gc) orelse (I >= N)) of
        true -> {values, Gc, Cs};
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case (Op =:= blr) of
                true -> {values, true, Cs};
                false -> case (Op =:= bl) of
                    true -> Tgt = xav_i1(Ins),
                    case (not is_list(Tgt)) of
                        true -> {values, true, Cs};
                        false -> case (al_truthy(xav_a64_trap_lbl_p(Tgt)) orelse maps:is_key(Tgt, Sn)) of
                            true -> xav_a64_gc_scan_nogc(Imap, al_wrap((I + 1)), N, Known, Sn, Gc, Cs);
                            false -> case maps:is_key(Tgt, Known) of
                                true -> xav_a64_gc_scan_nogc(Imap, al_wrap((I + 1)), N, Known, Sn, Gc, al_cons(Tgt, Cs));
                                false -> {values, true, Cs}
                            end
                        end
                    end;
                    false -> case ((Op =:= b) andalso is_list(xav_i1(Ins)) andalso maps:is_key(xav_i1(Ins), Known)) of
                        true -> xav_a64_gc_scan_nogc(Imap, al_wrap((I + 1)), N, Known, Sn, Gc, al_cons(xav_i1(Ins), Cs));
                        false -> xav_a64_gc_scan_nogc(Imap, al_wrap((I + 1)), N, Known, Sn, Gc, Cs)
                    end
                end
            end
    end.

%% Collect known function name set from AArch64 `mir-fns`.
% local
% -spec xav_a64_gc_known_set(list(), xai_str_set()) -> xai_str_set().
xav_a64_gc_known_set(Fents, Acc) ->
    case (Fents =:= nil orelse Fents =:= []) of
        true -> Acc;
        false ->
            Fe = al_car(Fents),
            xav_a64_gc_known_set(
                al_cdr(Fents),
                case ((is_list(Fe) andalso Fe =/= []) andalso is_list(al_nth(0, Fe))) of
                    true -> al_put(Acc, al_nth(0, Fe), true);
                    false -> Acc
                end
            )
    end.

%% Record reverse call edge `callee -> caller` for each callee in `cs`.
% local
% -spec xav_a64_gc_rev_add(list(), string(), map()) -> map().
xav_a64_gc_rev_add(Cs, Caller, Rev) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Rev;
        false ->
            xav_a64_gc_rev_add(
                al_cdr(Cs),
                Caller,
                al_put(Rev, al_car(Cs), al_cons(Caller, al_map_get_or(Rev, al_car(Cs), nil)))
            )
    end.

%% Seed GC-capable function worklist and reverse call graph over `mir-fns`.
% local
% -spec xav_a64_gc_seed_nogc(list(), map(), xai_str_set(), xai_str_set(), list(), map()) -> {list(), map()}.
xav_a64_gc_seed_nogc(Fents, Cfgm, Known, Sn, Wl, Rev) ->
    case (Fents =:= nil orelse Fents =:= []) of
        true -> {values, Wl, Rev};
        false ->
            Fe = al_car(Fents),
            Nm = case ((is_list(Fe) andalso Fe =/= []) andalso is_list(al_nth(0, Fe))) of
                true -> al_nth(0, Fe);
                false -> ""
            end,
            case (Nm =:= "") of
                true -> xav_a64_gc_seed_nogc(al_cdr(Fents), Cfgm, Known, Sn, Wl, Rev);
                false ->
                    C = al_map_get_or(Cfgm, Nm, nil),
                    Imap = case (is_list(C) andalso C =/= []) of
                        true -> al_nth(0, C);
                        false -> al_apply(vec, al_nth(4, Fe))
                    end,
                    {values, Gc, Cs} = xav_a64_gc_scan_nogc(Imap, 0, al_len(Imap), Known, Sn, nil, nil),
                    xav_a64_gc_seed_nogc(
                        al_cdr(Fents),
                        Cfgm,
                        Known,
                        Sn,
                        case al_truthy(Gc) of
                            true -> al_cons(Nm, Wl);
                            false -> Wl
                        end,
                        xav_a64_gc_rev_add(Cs, Nm, Rev)
                    )
            end
    end.

%% Backward BFS closing GC-capable functions over `rev`.
% local
% -spec xav_a64_gc_close(list(), map(), xai_str_set()) -> xai_str_set().
xav_a64_gc_close(Wl, Rev, Gcs) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Gcs;
        false -> case maps:is_key(al_car(Wl), Gcs) of
            true -> xav_a64_gc_close(al_cdr(Wl), Rev, Gcs);
            false -> xav_a64_gc_close(
                (al_map_get_or(Rev, al_car(Wl), nil) ++ al_cdr(Wl)),
                Rev,
                al_put(Gcs, al_car(Wl), true)
            )
        end
    end.

%% Compute complement of `gcs` over `known` (all proven local `nogc` sibling functions).
% local
% -spec xav_a64_gc_comp(list(), xai_str_set(), xai_str_set()) -> xai_str_set().
xav_a64_gc_comp(Ks, Gcs, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xav_a64_gc_comp(
                al_cdr(Ks),
                Gcs,
                case maps:is_key(al_car(Ks), Gcs) of
                    true -> Acc;
                    false -> al_put(Acc, al_car(Ks), true)
                end
            )
    end.

%% Inter-procedural local `nogc` function set over `mir-fns`.
% local
% -spec xav_a64_gc_local_nogc(list(), map(), xai_str_set()) -> xai_str_set().
xav_a64_gc_local_nogc(Fents, Cfgm, Sn) ->
    Known = xav_a64_gc_known_set(Fents, #{}),
    {values, Wl, Rev} = xav_a64_gc_seed_nogc(Fents, Cfgm, Known, Sn, nil, #{}),
    xav_a64_gc_comp(maps:keys(Known), xav_a64_gc_close(Wl, Rev, #{}), #{}).

%% Initialize uninitialized counted GC slots `[-8*(hn+1), -16]` to `0` (`uninit`) where not yet present in `sl`.
% local
% -spec xav_a64_gc_init_slots(integer(), integer(), xai_int_int_map()) -> xai_int_int_map().
xav_a64_gc_init_slots(W, Lo, Sl) ->
    case (W < Lo) of
        true -> Sl;
        false ->
            xav_a64_gc_init_slots(
                al_wrap((W - 8)),
                Lo,
                case maps:is_key(W, Sl) of
                    true -> Sl;
                    false -> al_put(Sl, W, 0)
                end
            )
    end.

%% Set 8-byte slots covering `[lo, hi)` to kind `k` in `sl`.
% local
% -spec xav_a64_gc_set_span(integer(), integer(), integer(), xai_int_int_map()) -> xai_int_int_map().
xav_a64_gc_set_span(W, Hi, K, Sl) ->
    case (W >= Hi) of
        true -> Sl;
        false -> xav_a64_gc_set_span(al_wrap((W + 8)), Hi, K, al_put(Sl, W, K))
    end.

%% Check whether every counted GC slot in `[-8*(hn+1), -16]` holds `1` (`tagged`), `3` (`pfix`), or `4` (`fixvec`), returning bad offset or `0`.
% local
% -spec xav_a64_gc_bad_slot(integer(), integer(), xai_int_int_map()) -> integer().
xav_a64_gc_bad_slot(W, Lo, Sl) ->
    case (W < Lo) of
        true -> 0;
        false -> case al_truthy(begin
            K = al_map_get_or(Sl, W, 0),
            ((not (K =:= 1)) andalso (not (K =:= 3)) andalso (not (K =:= 4)))
        end) of
            true -> W;
            false -> xav_a64_gc_bad_slot(al_wrap((W - 8)), Lo, Sl)
        end
    end.

%% Check R4 callee-saved root save rule for `x19..x22`: returns bad reg `19..22` or `-1`.
% local
% -spec xav_a64_gc_bad_csroot(integer(), integer(), xai_int_int_map(), integer()) -> integer().
xav_a64_gc_bad_csroot(R, Cd, Csl, Lo) ->
    case (R > 22) of
        true -> -1;
        false -> case ((Cd band xav_bit(al_wrap((R - 19)))) =:= 0) of
            true -> xav_a64_gc_bad_csroot(al_wrap((R + 1)), Cd, Csl, Lo);
            false -> W = al_map_get_or(Csl, R, 0),
            case ((W =< -16) andalso (W >= Lo) andalso ((W band 7) =:= 0)) of
                true -> xav_a64_gc_bad_csroot(al_wrap((R + 1)), Cd, Csl, Lo);
                false -> R
            end
        end
    end.

%% Check R1 callee-saved GC root regs `x19..x22` are tagged (not raw): returns bad reg `19..22` or `-1`.
% local
% -spec xav_a64_gc_bad_rootreg(integer(), integer()) -> integer().
xav_a64_gc_bad_rootreg(R, Rr) ->
    case (R > 22) of
        true -> -1;
        false -> case (not ((Rr band xav_bit(R)) =:= 0)) of
            true -> R;
            false -> xav_a64_gc_bad_rootreg(al_wrap((R + 1)), Rr)
        end
    end.

%% Merge two `slot-st` entries (`0`=uninit, `1`=tagged, `2`=raw, `3`=pfix, `4`=fixvec): raw > uninit > tagged > pfix/fixvec.
% local
% -spec xav_a64_gc_slot_join(integer(), integer()) -> integer().
xav_a64_gc_slot_join(A, B) ->
    case ((A =:= 2) orelse (B =:= 2)) of
        true -> 2;
        false -> case ((A =:= 0) orelse (B =:= 0)) of
            true -> 0;
            false -> case ((A =:= 3) andalso (B =:= 3)) of
                true -> 3;
                false -> case ((A =:= 4) andalso (B =:= 4)) of
                    true -> 4;
                    false -> 1
                end
            end
        end
    end.

%% Merge two `slot-st` maps across all keys in `ks`.
% local
% -spec xav_a64_gc_smap_join(list(), xai_int_int_map(), xai_int_int_map(), xai_int_int_map()) -> xai_int_int_map().
xav_a64_gc_smap_join(Ks, A, B, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xav_a64_gc_smap_join(
                al_cdr(Ks),
                A,
                B,
                al_put(Acc, K, xav_a64_gc_slot_join(al_map_get_or(A, K, 0), al_map_get_or(B, K, 0)))
            )
    end.

%% Intersect two exact-constant or `cs-slot` maps (keep only keys equal on both paths).
% local
% -spec xav_a64_gc_imap_inter(list(), xai_int_int_map(), xai_int_int_map(), xai_int_int_map()) -> xai_int_int_map().
xav_a64_gc_imap_inter(Ks, A, B, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xav_a64_gc_imap_inter(
                al_cdr(Ks),
                A,
                B,
                case (maps:is_key(K, B) andalso (maps:get(K, A, nil) =:= maps:get(K, B, nil))) of
                    true -> al_put(Acc, K, maps:get(K, A, nil));
                    false -> Acc
                end
            )
    end.

%% Merge two AArch64 GC-root states at a CFG join.
% local
% -spec xav_a64_gc_merge(list(), list()) -> list().
xav_a64_gc_merge(A, B) ->
    Ha = al_at(A, 3),
    Hb = al_at(B, 3),
    Hn = case (Ha =:= Hb) of
        true -> Ha;
        false -> case ((Ha >= 0) andalso (Hb >= 0)) of
            true -> case (Ha < Hb) of
                true -> Ha;
                false -> Hb
            end;
            false -> -1
        end
    end,
    Sa = al_at(A, 8),
    Sb = al_at(B, 8),
    S0 = xav_a64_gc_smap_join(maps:keys(Sa), Sa, Sb, #{}),
    Sl = xav_a64_gc_smap_join(maps:keys(Sb), Sa, Sb, S0),
    xav_a64_gc_mk(
        al_at(A, 0),
        case al_truthy(al_at(A, 1)) of true -> al_at(B, 1); false -> nil end,
        al_at(A, 2),
        Hn,
        (al_at(A, 4) bor al_at(B, 4)),
        (al_at(A, 5) bor al_at(B, 5)),
        (al_at(A, 6) band al_at(B, 6)),
        (al_at(A, 7) band al_at(B, 7)),
        Sl,
        xav_a64_gc_imap_inter(maps:keys(al_at(A, 9)), al_at(A, 9), al_at(B, 9), #{}),
        (al_at(A, 10) bor al_at(B, 10)),
        xav_a64_gc_imap_inter(maps:keys(al_at(A, 11)), al_at(A, 11), al_at(B, 11), #{}),
        case ((al_at(A, 12) =:= al_at(B, 12)) andalso (al_at(A, 13) =:= al_at(B, 13))) of
            true -> al_at(A, 12);
            false -> 0
        end,
        case ((al_at(A, 12) =:= al_at(B, 12)) andalso (al_at(A, 13) =:= al_at(B, 13))) of
            true -> al_at(A, 13);
            false -> -2
        end,
        (al_at(A, 14) band al_at(B, 14)),
        xav_a64_gc_om_inter(maps:keys(al_at(A, 15)), al_at(A, 15), al_at(B, 15), #{})
    ).

%% Equality test for two `xai-int-int-map` maps on `ks`.
% local
% -spec xav_a64_gc_imap_eq_p(list(), xai_int_int_map(), xai_int_int_map()) -> boolean().
xav_a64_gc_imap_eq_p(Ks, A, B) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (maps:is_key(al_car(Ks), B) andalso
            (maps:get(al_car(Ks), A, nil) =:= maps:get(al_car(Ks), B, nil))) of
            true -> xav_a64_gc_imap_eq_p(al_cdr(Ks), A, B);
            false -> nil
        end
    end.

%% Exact equality of two AArch64 GC-root abstract states.
% local
% -spec xav_a64_gc_st_eq_p(list(), list()) -> boolean().
xav_a64_gc_st_eq_p(A, B) ->
    case (al_at(A, 0) =:= al_at(B, 0)) of
        true ->
            case (al_at(A, 1) =:= al_at(B, 1)) of
                true ->
                    case (al_at(A, 2) =:= al_at(B, 2)) of
                        true ->
                            case (al_at(A, 3) =:= al_at(B, 3)) of
                                true ->
                                    case (al_at(A, 4) =:= al_at(B, 4)) of
                                        true ->
                                            case (al_at(A, 5) =:= al_at(B, 5)) of
                                                true ->
                                                    case (al_at(A, 6) =:= al_at(B, 6)) of
                                                        true ->
                                                            case (al_at(A, 7) =:= al_at(B, 7)) of
                                                                true ->
                                                                    case (al_at(A, 10) =:= al_at(B, 10)) of
                                                                        true ->
                                                                            case (al_at(A, 12) =:= al_at(B, 12)) of
                                                                                true ->
                                                                                    case (al_at(A, 13) =:= al_at(B, 13)) of
                                                                                        true ->
                                                                                            case (al_at(A, 14) =:= al_at(B, 14)) of
                                                                                                true ->
                                                                                                    case (al_len(al_at(A, 8)) =:= al_len(al_at(B, 8))) of
                                                                                                        true ->
                                                                                                            case al_truthy(xav_a64_gc_imap_eq_p(maps:keys(al_at(A, 8)), al_at(A, 8), al_at(B, 8))) of
                                                                                                                true ->
                                                                                                                    case (al_len(al_at(A, 9)) =:= al_len(al_at(B, 9))) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xav_a64_gc_imap_eq_p(maps:keys(al_at(A, 9)), al_at(A, 9), al_at(B, 9))) of
                                                                                                                                true ->
                                                                                                                                    case (al_len(al_at(A, 11)) =:= al_len(al_at(B, 11))) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xav_a64_gc_imap_eq_p(maps:keys(al_at(A, 11)), al_at(A, 11), al_at(B, 11))) of
                                                                                                                                                true ->
                                                                                                                                                    case (al_len(al_at(A, 15)) =:= al_len(al_at(B, 15))) of
                                                                                                                                                        true ->
                                                                                                                                                            xav_a64_gc_imap_eq_p(maps:keys(al_at(A, 15)), al_at(A, 15), al_at(B, 15));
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

%% Resolve stack base GPR `base` to `(values is-fp-rel x29-rel-off)` when `framed`, tracking `x29`, `sp`, and
%% far-offset scratch `x17`/`x16` materialized by `sub-i`/`add-i` from `x29` (recorded in `orrm` key `base + 64`).
% local
% -spec xav_a64_gc_fp_base(integer(), list()) -> {boolean(), integer()}.
xav_a64_gc_fp_base(Base, St) ->
    case (not al_truthy(al_at(St, 1))) of
        true -> {values, nil, 0};
        false -> case (Base =:= 29) of
            true -> {values, true, 0};
            false -> case (Base =:= 31) of
                true -> {values, true, al_wrap((al_at(St, 0) - al_at(St, 2)))};
                false -> case ((Base >= 0) andalso (Base < 31) andalso maps:is_key(al_wrap((Base + 64)), al_at(St, 15))) of
                    true -> {values, true, maps:get(al_wrap((Base + 64)), al_at(St, 15), nil)};
                    false -> {values, nil, 0}
                end
            end
        end
    end.

%% Update `cs-slot` if an unmodified callee-saved root `rs` (`19..22`) is stored at `x29`-relative offset `w`.
% local
% -spec xav_a64_gc_rec_csroot(integer(), integer(), integer(), xai_int_int_map()) -> xai_int_int_map().
xav_a64_gc_rec_csroot(Rs, W, Cd, Csl) ->
    case ((Rs >= 19) andalso
        (Rs =< 22) andalso
        ((Cd band xav_bit(al_wrap((Rs - 19)))) =:= 0) andalso
        (not maps:is_key(Rs, Csl))) of
        true -> al_put(Csl, Rs, W);
        false -> Csl
    end.

%% Invalidate any `cs-slot` entry whose saved offset overlaps `[lo, hi)`.
% local
% -spec xav_a64_gc_inval_cs(list(), xai_int_int_map(), integer(), integer()) -> xai_int_int_map().
xav_a64_gc_inval_cs(Ks, Csl, Lo, Hi) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Csl;
        false ->
            R = al_car(Ks),
            W = maps:get(R, Csl, nil),
            xav_a64_gc_inval_cs(
                al_cdr(Ks),
                case ((W < Hi) andalso (al_wrap((W + 8)) > Lo)) of
                    true -> maps:remove(R, Csl);
                    false -> Csl
                end,
                Lo,
                Hi
            )
    end.

%% Compute post-call `xav-a64-gc-mk` state after checking R1/R4 at a `bl`/`blr` instruction `ins`.
% local
% -spec xav_a64_gc_step_call(list(), list(), integer(), xai_str_set(), xai_str_set(), xai_str_int_map(), string(), integer()) -> {boolean(), list(), string()}.
xav_a64_gc_step_call(Ins, St, MetaNgc, Sn, Ln, Lf, FnName, Idx) ->
    Op = al_car(Ins),
    Tgt = case (Op =:= bl) of
        true -> xav_i1(Ins);
        false -> nil
    end,
    IsGc = (not ((Op =:= bl) andalso al_truthy(xav_a64_gc_nogc_call_p(Tgt, Sn, Ln)))),
    Fr = al_at(St, 1),
    Hn = al_at(St, 3),
    Rr = al_at(St, 4),
    Sl = al_at(St, 8),
    Cd = al_at(St, 10),
    Csl = al_at(St, 11),
    NeedHdr = ((MetaNgc > 0) orelse (Hn >= 0)),
    GcLo = case (Hn > 0) of
        true -> al_wrap((-8 * al_wrap((Hn + 1))));
        false -> 0
    end,
    SpRel = al_wrap((al_at(St, 0) - al_at(St, 2))),
    BadSl = case (al_truthy(IsGc) andalso (Hn > 0)) of
        true -> xav_a64_gc_bad_slot(-16, GcLo, Sl);
        false -> 0
    end,
    BadRr = case al_truthy(IsGc) of
        true -> xav_a64_gc_bad_rootreg(19, Rr);
        false -> -1
    end,
    BadCs = case al_truthy(IsGc) of
        true -> xav_a64_gc_bad_csroot(19, Cd, Csl, GcLo);
        false -> -1
    end,
    Tname = case is_list(Tgt) of
        true -> Tgt;
        false -> "<indirect>"
    end,
    case (al_truthy(IsGc) andalso al_truthy(NeedHdr) andalso ((not al_truthy(Fr)) orelse (Hn < 0))) of
        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: GC-capable call " ++ Tname ++ " without counted frame header [x29-8]")};
        false -> case (al_truthy(IsGc) andalso (MetaNgc > 0) andalso (Hn < MetaNgc)) of
            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: GC frame header count N=" ++ al_str(Hn) ++ " < required " ++ al_str(MetaNgc))};
            false -> case (al_truthy(IsGc) andalso (Hn > 0) andalso (SpRel > GcLo)) of
                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: GC slot count N=" ++ al_str(Hn) ++ " exceeds allocated stack sp-fp=" ++ al_str(SpRel))};
                false -> case (not (BadSl =:= 0)) of
                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R1 violation: raw/uninit value live in GC-root slot [x29" ++ al_str(BadSl) ++ "] at call " ++ Tname)};
                    false -> case (BadRr >= 0) of
                        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R1 violation: raw unboxed value in callee-saved GC root reg x" ++ al_str(BadRr) ++ " at call " ++ Tname)};
                        false -> case (BadCs >= 0) of
                            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R4 violation: modified callee-saved GC root reg x" ++ al_str(BadCs) ++ " not saved in counted GC slot at call " ++ Tname)};
                            false -> IsAlloc = (is_list(Tgt) andalso ((Tgt =:= "rt_alloc") orelse (Tgt =:= "rt_alloc_slow"))),
                            IsF64 = case is_list(Tgt) of true -> xav_str_ends_with_p(Tgt, "$f64"); false -> nil end,
                            IsUnbox = case is_list(Tgt) of true -> xav_rt_i64_unbox_p(Tgt); false -> nil end,
                            IsMv = ((not al_truthy(IsF64)) andalso
                                ((Op =:= blr) orelse
                                    (not is_list(Tgt)) orelse
                                    (not al_truthy(xav_str_starts_with_p(Tgt, "rt_"))) orelse
                                    (Tgt =:= "rt_call_clo") orelse
                                    (Tgt =:= "rt_call_clo_vec") orelse
                                    (Tgt =:= "rt_b_funcall") orelse
                                    (Tgt =:= "rt_b_apply"))),
                            Rr0 = case al_truthy(IsMv) of
                                true -> ((Rr band (254 bxor -1)) bor 261888);
                                false -> (Rr bor 262142)
                            end,
                            Rr1 = xav_a64_gc_bset(
                                Rr0,
                                0,
                                case IsAlloc of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        case IsF64 of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> IsUnbox end
                                end
                            ),
                            Nfx1 = (al_at(St, 5) band (262143 bxor -1)),
                            Pfix0 = (al_at(St, 14) band (262143 bxor -1)),
                            FxvRet = ((Tgt =:= "rt_b_vec_ref") andalso (al_map_get_or(al_at(St, 15), 600, 0) =:= 1)),
                            Fmask = case is_list(Tgt) of
                                true ->
                                    (case (al_truthy(FxvRet) orelse al_truthy(xav_a64_gc_rt_fix_ret_p(Tgt))) of
    true -> 1;
    false -> 0
end bor (al_map_get_or(Lf, Tgt, 0) band 255));
                                false -> 0
                            end,
                            Pfix1 = (Pfix0 bor Fmask),
                            Am1 = case al_truthy(IsGc) of
                                true ->
                                    case al_truthy(IsAlloc) of
                                        true -> (xav_bit(27) bor 1);
                                        false -> xav_bit(27)
                                    end;
                                false -> (al_at(St, 6) band (262143 bxor -1))
                            end,
                            Mvp = (Fmask band 254),
                            Om0 = xav_a64_gc_om_call_keep(maps:keys(al_at(St, 15)), al_at(St, 15), #{}),
                            Om1 = case (Mvp > 0) of
                                true -> al_put(Om0, 129, Mvp);
                                false -> Om0
                            end,
                            {values, true, xav_a64_gc_mk(
    al_at(St, 0),
    Fr,
    al_at(St, 2),
    Hn,
    Rr1,
    Nfx1,
    Am1,
    0,
    Sl,
    #{},
    Cd,
    Csl,
    0,
    -2,
    Pfix1,
    Om1
), ""}
                        end
                    end
                end
            end
        end
    end.

%% Step a stack store instruction `ins` (via register `base`) on `x29`-relative span `[lo, hi)`, checking R2/R3/R4 and updating `hdr-n`/`slot-st`/`cs-slot`.
% local
% -spec xav_a64_gc_step_stk_store(list(), list(), integer(), integer(), integer(), string(), integer()) -> {boolean(), list(), string()}.
xav_a64_gc_step_stk_store(Ins, St, Base, Lo, Hi, FnName, Idx) ->
    Op = al_car(Ins),
    Hn = al_at(St, 3),
    Rr = al_at(St, 4),
    Sl = al_at(St, 8),
    Cs = al_at(St, 9),
    Cd = al_at(St, 10),
    Csl = al_at(St, 11),
    GcLo = case (Hn > 0) of
        true -> al_wrap((-8 * al_wrap((Hn + 1))));
        false -> 0
    end,
    HitsGc = ((Hn > 0) andalso (Lo < -8) andalso (Hi > GcLo)),
    HitsHdr = ((Hn >= 0) andalso (Lo < 0) andalso (Hi > -8)),
    Unaligned = (not ((Lo band 7) =:= 0)),
    IsFp = case Op of
        AlCase_1 when AlCase_1 =:= 'str-d'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'stp-d-off' -> true;
        _ -> nil
    end,
    IsQ = case Op of
        AlCase_2 when AlCase_2 =:= 'str-q'; AlCase_2 =:= 'stur-q'; AlCase_2 =:= 'stp-q-off' -> true;
        _ -> nil
    end,
    IsNarrow = case Op of
        AlCase_3 when AlCase_3 =:= 'str-b'; AlCase_3 =:= 'str-h'; AlCase_3 =:= 'str-w'; AlCase_3 =:= 'stur-b'; AlCase_3 =:= 'stur-h'; AlCase_3 =:= 'stur-w' -> true;
        _ -> nil
    end,
    VnOk = case al_truthy(IsQ) of
        true ->
            case (Op =:= 'stp-q-off') of
                true ->
                    ((not ((al_at(St, 7) band xav_a64_vbit(xav_i1(Ins))) =:= 0)) andalso
                        (not ((al_at(St, 7) band xav_a64_vbit(xav_i2(Ins))) =:= 0)));
                false -> (not ((al_at(St, 7) band xav_a64_vbit(xav_i1(Ins))) =:= 0))
            end;
        false -> nil
    end,
    case (al_truthy(Unaligned) andalso (al_truthy(HitsGc) orelse al_truthy(HitsHdr))) of
        true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R2/R3 violation: unaligned store (" ++ al_str(Op) ++ ") overlaps GC-root or header slots")};
        false -> case (al_truthy(HitsGc) andalso (al_truthy(IsFp) orelse al_truthy(IsNarrow))) of
            true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R2 violation: unboxed float/narrow write (" ++ al_str(Op) ++ ") overlaps GC-root slots")};
            false -> case (al_truthy(HitsGc) andalso al_truthy(IsQ) andalso (not al_truthy(VnOk))) of
                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R2 violation: unboxed SIMD write (" ++ al_str(Op) ++ ") overlaps GC-root slots")};
                false -> case (al_truthy(HitsHdr) andalso (al_truthy(IsFp) orelse al_truthy(IsQ) orelse al_truthy(IsNarrow))) of
                    true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3/R4 violation: non-64-bit/FP write corrupts GC frame header [x29-8]")};
                    false -> case (al_truthy(IsQ) orelse al_truthy(IsFp) orelse al_truthy(IsNarrow) orelse al_truthy(Unaligned)) of
                        true -> Sl1 = xav_a64_gc_set_span(
                            xav_align_down_8(Lo),
                            Hi,
                            case ((not al_truthy(Unaligned)) andalso al_truthy(VnOk)) of
                                true -> 1;
                                false -> 2
                            end,
                            Sl
                        ),
                        Csl1 = xav_a64_gc_inval_cs(maps:keys(Csl), Csl, Lo, Hi),
                        Om1 = xav_a64_gc_orrm_kill_stk(maps:keys(al_at(St, 15)), al_at(St, 15), Lo, Hi),
                        {values, true, xav_a64_gc_mk(
    al_at(St, 0),
    al_at(St, 1),
    al_at(St, 2),
    Hn,
    Rr,
    al_at(St, 5),
    al_at(St, 6),
    al_at(St, 7),
    Sl1,
    Cs,
    Cd,
    Csl1,
    al_at(St, 12),
    al_at(St, 13),
    al_at(St, 14),
    Om1
), ""};
                        false -> case (Op =:= 'stp-off') of
                            true -> R0 = xav_i1(Ins),
                            R1 = xav_i2(Ins),
                            Pf = al_at(St, 14),
                            OmIn = al_at(St, 15),
                            K0 = case al_truthy(xav_a64_gc_reg_pfix_p(R0, Pf)) of
                                true -> 3;
                                false -> case ((R0 >= 0) andalso (R0 < 31) andalso (al_map_get_or(OmIn, al_wrap((600 + R0)), 0) =:= 1)) of
                                    true -> 4;
                                    false -> case al_truthy(xav_a64_gc_reg_tag_p(R0, Rr)) of
                                        true -> 1;
                                        false -> 2
                                    end
                                end
                            end,
                            K1 = case al_truthy(xav_a64_gc_reg_pfix_p(R1, Pf)) of
                                true -> 3;
                                false -> case ((R1 >= 0) andalso (R1 < 31) andalso (al_map_get_or(OmIn, al_wrap((600 + R1)), 0) =:= 1)) of
                                    true -> 4;
                                    false -> case al_truthy(xav_a64_gc_reg_tag_p(R1, Rr)) of
                                        true -> 1;
                                        false -> 2
                                    end
                                end
                            end,
                            HdrAt1 = ((al_wrap((Lo + 8)) =:= -8) andalso ((Base =:= 29) orelse (Hn >= 0))),
                            Hconst = case al_truthy(HdrAt1) of
                                true ->
                                    case (R1 =:= 31) of
                                        true -> 0;
                                        false -> case maps:is_key(R1, Cs) of
                                            true -> maps:get(R1, Cs, nil);
                                            false -> -2
                                        end
                                    end;
                                false -> -1
                            end,
                            BadHdr = case al_truthy(HdrAt1) of
                                true ->
                                    (((Hn >= 0) orelse ((Hconst >= 0) andalso (Hconst > 65535))) andalso
                                        ((Hconst < 0) orelse (Hconst > 65535)));
                                false -> nil
                            end,
                            Nhn = case (al_truthy(HdrAt1) andalso (Hconst >= 0) andalso (Hconst =< 65535)) of
                                true -> Hconst;
                                false -> Hn
                            end,
                            case al_truthy(BadHdr) of
                                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3/R4 violation: non-constant or invalid GC frame header store to [x29-8]")};
                                false ->
                                    Csl0 = xav_a64_gc_inval_cs(maps:keys(Csl), Csl, Lo, Hi),
                                    Csl1_1 = xav_a64_gc_rec_csroot(R0, Lo, Cd, Csl0),
                                    Csl2 = case (al_truthy(HdrAt1) andalso (Nhn >= 0)) of
                                        true -> Csl1_1;
                                        false -> xav_a64_gc_rec_csroot(R1, al_wrap((Lo + 8)), Cd, Csl1_1)
                                    end,
                                    Sl0 = case (al_truthy(HdrAt1) andalso (Nhn > 0)) of
                                        true -> xav_a64_gc_init_slots(-16, al_wrap((-8 * al_wrap((Nhn + 1)))), Sl);
                                        false -> Sl
                                    end,
                                    Sl1_1 = al_put(Sl0, Lo, K0),
                                    Sl2 = case (al_truthy(HdrAt1) andalso (Nhn >= 0)) of
                                        true -> Sl1_1;
                                        false -> al_put(Sl1_1, al_wrap((Lo + 8)), K1)
                                    end,
                                    Om0 = xav_a64_gc_orrm_kill_stk(maps:keys(al_at(St, 15)), al_at(St, 15), Lo, Hi),
                                    Om1_1 = case ((R0 >= 0) andalso (R0 < 31) andalso (Lo =< -16) andalso (not (R0 =:= R1))) of
                                        true -> al_put(Om0, al_wrap((R0 + 512)), Lo);
                                        false -> Om0
                                    end,
                                    Om2 = case ((not (al_truthy(HdrAt1) andalso (Nhn >= 0))) andalso
                                        (R1 >= 0) andalso
                                        (R1 < 31) andalso
                                        (al_wrap((Lo + 8)) =< -16)) of
                                        true -> al_put(Om1_1, al_wrap((R1 + 512)), al_wrap((Lo + 8)));
                                        false -> Om1_1
                                    end,
                                    {values, true, xav_a64_gc_mk(
    al_at(St, 0),
    al_at(St, 1),
    al_at(St, 2),
    Nhn,
    Rr,
    al_at(St, 5),
    al_at(St, 6),
    al_at(St, 7),
    Sl2,
    Cs,
    Cd,
    Csl2,
    al_at(St, 12),
    al_at(St, 13),
    al_at(St, 14),
    Om2
), ""}
                            end;
                            false -> Rs = xav_i1(Ins),
                            Pf_1 = al_at(St, 14),
                            OmIn_1 = al_at(St, 15),
                            Ks = case al_truthy(xav_a64_gc_reg_pfix_p(Rs, Pf_1)) of
                                true -> 3;
                                false -> case ((Rs >= 0) andalso (Rs < 31) andalso (al_map_get_or(OmIn_1, al_wrap((600 + Rs)), 0) =:= 1)) of
                                    true -> 4;
                                    false -> case al_truthy(xav_a64_gc_reg_tag_p(Rs, Rr)) of
                                        true -> 1;
                                        false -> 2
                                    end
                                end
                            end,
                            IsHdr = ((Lo =:= -8) andalso ((Base =:= 29) orelse (Hn >= 0))),
                            Hconst_1 = case al_truthy(IsHdr) of
                                true ->
                                    case (Rs =:= 31) of
                                        true -> 0;
                                        false -> case maps:is_key(Rs, Cs) of
                                            true -> maps:get(Rs, Cs, nil);
                                            false -> -2
                                        end
                                    end;
                                false -> -1
                            end,
                            BadHdr_1 = case al_truthy(IsHdr) of
                                true ->
                                    (((Hn >= 0) orelse ((Hconst_1 >= 0) andalso (Hconst_1 > 65535))) andalso
                                        ((Hconst_1 < 0) orelse (Hconst_1 > 65535)));
                                false -> nil
                            end,
                            Nhn_1 = case (al_truthy(IsHdr) andalso (Hconst_1 >= 0) andalso (Hconst_1 =< 65535)) of
                                true -> Hconst_1;
                                false -> Hn
                            end,
                            case al_truthy(BadHdr_1) of
                                true -> {values, nil, St, (FnName ++ "@" ++ al_str(Idx) ++ ": R3/R4 violation: non-constant or invalid GC frame header store to [x29-8]")};
                                false ->
                                    Csl0_1 = xav_a64_gc_inval_cs(maps:keys(Csl), Csl, Lo, Hi),
                                    Csl1_2 = case (al_truthy(IsHdr) andalso (Nhn_1 >= 0)) of
                                        true -> Csl0_1;
                                        false -> xav_a64_gc_rec_csroot(Rs, Lo, Cd, Csl0_1)
                                    end,
                                    Sl0_1 = case (al_truthy(IsHdr) andalso (Nhn_1 > 0)) of
                                        true -> xav_a64_gc_init_slots(-16, al_wrap((-8 * al_wrap((Nhn_1 + 1)))), Sl);
                                        false -> Sl
                                    end,
                                    Sl1_2 = case (al_truthy(IsHdr) andalso (Nhn_1 >= 0)) of
                                        true -> Sl0_1;
                                        false -> al_put(Sl0_1, Lo, Ks)
                                    end,
                                    Om0_1 = xav_a64_gc_orrm_kill_stk(maps:keys(al_at(St, 15)), al_at(St, 15), Lo, Hi),
                                    Om1_2 = case ((not (al_truthy(IsHdr) andalso (Nhn_1 >= 0))) andalso
                                        (Rs >= 0) andalso
                                        (Rs < 31) andalso
                                        (Lo =< -16)) of
                                        true -> al_put(Om0_1, al_wrap((Rs + 512)), Lo);
                                        false -> Om0_1
                                    end,
                                    {values, true, xav_a64_gc_mk(
    al_at(St, 0),
    al_at(St, 1),
    al_at(St, 2),
    Nhn_1,
    Rr,
    al_at(St, 5),
    al_at(St, 6),
    al_at(St, 7),
    Sl1_2,
    Cs,
    Cd,
    Csl1_2,
    al_at(St, 12),
    al_at(St, 13),
    al_at(St, 14),
    Om1_2
), ""}
                            end
                        end
                    end
                end
            end
        end
    end.

%% Invalidate ALL stack-slot copy aliases (`om[512..542]`) on any non-FP-tracked memory store (defense-in-depth).
%% Invalidate all stack-slot copy aliases (`om[512+r]`) and slot tag-tests (`om[800+r]`, `om[850]`).
% local
% -spec xav_a64_gc_orrm_kill_all_stk(list(), xai_int_int_map()) -> xai_int_int_map().
xav_a64_gc_orrm_kill_all_stk(Ks, Om) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Om;
        false ->
            K = al_car(Ks),
            xav_a64_gc_orrm_kill_all_stk(
                al_cdr(Ks),
                case (((K >= 512) andalso (K < 543)) orelse ((K >= 800) andalso (K < 831)) orelse (K =:= 850)) of
                    true -> maps:remove(K, Om);
                    false -> Om
                end
            )
    end.

%% Invalidate any stack-slot copy alias (`om[512+r]`) or slot tag-test (`om[800+r]`, `om[850]`) overlapping `[lo, hi)`.
% local
% -spec xav_a64_gc_orrm_kill_stk(list(), xai_int_int_map(), integer(), integer()) -> xai_int_int_map().
xav_a64_gc_orrm_kill_stk(Ks, Om, Lo, Hi) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Om;
        false ->
            K = al_car(Ks),
            W = maps:get(K, Om, nil),
            Hit = ((((K >= 512) andalso (K < 543)) orelse ((K >= 800) andalso (K < 831)) orelse (K =:= 850)) andalso
                (W < Hi) andalso
                (al_wrap((W + 8)) > Lo)),
            xav_a64_gc_orrm_kill_stk(
                al_cdr(Ks),
                case al_truthy(Hit) of
                    true -> maps:remove(K, Om);
                    false -> Om
                end,
                Lo,
                Hi
            )
    end.

%% Apply a GPR write of destination `rd` with `(is-tag is-nfx is-pfix is-alloc cval cfxm cinv)` to `st`.
%% When `cfxm == 0` and `cinv == -2` (no new tag-test produced), preserve an existing GPR-held tag-test (`st[13] >= 0`)
%% if `rd` overwrites neither the tested tag register `st[13]` nor any source register in `st[12]`; clears stale NZCV
%% flags (`st[13] < 0`) even when `rd == 31` (`xzr`, e.g. flag-setting `adds`/`subs` targeting `xzr`).
% local
% -spec xav_a64_gc_upd_gpr(list(), integer(), boolean(), boolean(), boolean(), boolean(), any(), integer(), integer()) -> list().
xav_a64_gc_upd_gpr(St, Rd, IsTag, IsNfx, IsPfix, IsAlloc, Cval, Cfxm, Cinv) ->
    case ((Rd < 0) orelse (Rd >= 31)) of
        true ->
            case ((Cinv =:= -2) andalso (al_at(St, 13) < 0) andalso (not (al_at(St, 12) =:= 0))) of
                true ->
                    xav_a64_gc_mk(
                        al_at(St, 0),
                        al_at(St, 1),
                        al_at(St, 2),
                        al_at(St, 3),
                        al_at(St, 4),
                        al_at(St, 5),
                        al_at(St, 6),
                        al_at(St, 7),
                        al_at(St, 8),
                        al_at(St, 9),
                        al_at(St, 10),
                        al_at(St, 11),
                        0,
                        -2,
                        al_at(St, 14),
                        al_at(St, 15)
                    );
                false -> St
            end;
        false ->
            Rr = xav_a64_gc_bset(al_at(St, 4), Rd, (not al_truthy(IsTag))),
            Nfx = xav_a64_gc_bset(al_at(St, 5), Rd, case al_truthy(IsTag) of true -> IsNfx; false -> nil end),
            Pfix = xav_a64_gc_bset(al_at(St, 14), Rd, case al_truthy(IsTag) of true -> IsPfix; false -> nil end),
            Am = xav_a64_gc_bset(al_at(St, 6), Rd, IsAlloc),
            Cs = case al_truthy(fixnump(Cval)) of
                true -> al_put(al_at(St, 9), Rd, Cval);
                false -> maps:remove(Rd, al_at(St, 9))
            end,
            Cd = case ((Rd >= 19) andalso (Rd =< 22)) of
                true -> (al_at(St, 10) bor xav_bit(al_wrap((Rd - 19))));
                false -> al_at(St, 10)
            end,
            Om = xav_a64_gc_orrm_kill(maps:keys(al_at(St, 15)), al_at(St, 15), xav_bit(Rd)),
            KeepGprCi = ((Cfxm =:= 0) andalso
                (Cinv =:= -2) andalso
                (al_at(St, 13) >= 0) andalso
                (not (Rd =:= al_at(St, 13))) andalso
                ((al_at(St, 12) band xav_bit(Rd)) =:= 0)),
            Ncfxm = case al_truthy(KeepGprCi) of
                true -> al_at(St, 12);
                false -> Cfxm
            end,
            Ncinv = case al_truthy(KeepGprCi) of
                true -> al_at(St, 13);
                false -> Cinv
            end,
            xav_a64_gc_mk(
                al_at(St, 0),
                al_at(St, 1),
                al_at(St, 2),
                al_at(St, 3),
                Rr,
                Nfx,
                Am,
                al_at(St, 7),
                al_at(St, 8),
                Cs,
                Cd,
                al_at(St, 11),
                Ncfxm,
                Ncinv,
                Pfix,
                Om
            )
    end.

%% Step `ldr-x`/`ldur-x` GPR load updates for AArch64 R1-R4 verification (FP slot, TCB extra-arg, and quote-fixvec tracking).
% local
% -spec xav_a64_gc_step_ldx(list(), list()) -> list().
xav_a64_gc_step_ldx(Ins, St0) ->
    Rd = xav_i1(Ins),
    Base = xav_i2(Ins),
    Off = xav_a64_load_off(Ins),
    Om = al_at(St0, 15),
    case (not (al_truthy(fixnump(Rd)) andalso al_truthy(fixnump(Base)))) of
        true -> St0;
        false ->
            {values, IsFp, Boff} = xav_a64_gc_fp_base(Base, St0),
            W = al_wrap((Boff + Off)),
            Sk = case (al_truthy(IsFp) andalso (W < 16)) of
                true -> al_map_get_or(al_at(St0, 8), W, 2);
                false -> 1
            end,
            TagP = case al_truthy(IsFp) of
                true -> case (W >= 16) of
                    true -> true;
                    false -> ((Sk =:= 1) orelse (Sk =:= 3) orelse (Sk =:= 4))
                end;
                false -> case (Base =:= 28) of
                    true -> (((Off >= 232) andalso (Off < 264)) orelse ((Off >= 512) andalso (Off < 8704)));
                    false -> true
                end
            end,
            PfP = case case al_truthy(IsFp) of true -> ((W < 16) andalso (Sk =:= 3)); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case ((not al_truthy(IsFp)) andalso
                        (not (Base =:= 28)) andalso
                        (Off =:= 11) andalso
                        (Base >= 0) andalso
                        (Base < 31) andalso
                        (al_map_get_or(Om, al_wrap((600 + Base)), 0) =:= 3)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (Base =:= 28) of
                                true ->
                                    case (Off >= 512) of
                                        true ->
                                            case (Off < 928) of
                                                true ->
                                                    case ((Off band 7) =:= 0) of
                                                        true ->
                                                            begin
                                                                Ek = (al_wrap((Off - 512)) bsr 3),
                                                                Em = al_map_get_or(Om, 128, 0),
                                                                ((Ek < 52) andalso (not ((Em band xav_bit(Ek)) =:= 0)))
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
            end,
            S1 = xav_a64_gc_upd_gpr(St0, Rd, TagP, nil, PfP, nil, nil, 0, -2),
            S2 = case (al_truthy(IsFp) andalso (W < 16) andalso (Sk =:= 4) andalso (Rd >= 0) andalso (Rd < 31)) of
                true -> al_put(S1, 15, al_put(al_at(S1, 15), al_wrap((600 + Rd)), 1));
                false -> case ((not al_truthy(IsFp)) andalso
                    (not (Base =:= 28)) andalso
                    (Off =:= 3) andalso
                    (Base >= 0) andalso
                    (Base < 31) andalso
                    (al_map_get_or(Om, al_wrap((600 + Base)), 0) =:= 1) andalso
                    (Rd >= 0) andalso
                    (Rd < 31) andalso
                    (not (Rd =:= Base))) of
                    true -> al_put(S1, 15, al_put(al_at(S1, 15), al_wrap((600 + Rd)), al_wrap((10 + Base))));
                    false -> S1
                end
            end,
            case (al_truthy(IsFp) andalso
                (W =< -16) andalso
                ((W band 7) =:= 0) andalso
                (Rd >= 0) andalso
                (Rd < 31)) of
                true -> al_put(S2, 15, al_put(al_at(S2, 15), al_wrap((Rd + 512)), W));
                false -> S2
            end
    end.

%% Step arithmetic/bitwise/load GPR updates for AArch64 R1-R4 verification (companion of `xav-a64-gc-step-gpr`).
% local
% -spec xav_a64_gc_step_gpr_alu(list(), list()) -> list().
xav_a64_gc_step_gpr_alu(Ins, St0) ->
    Op = al_car(Ins),
    Rr = al_at(St0, 4),
    Nfx = al_at(St0, 5),
    Am = al_at(St0, 6),
    Cs = al_at(St0, 9),
    Pfix = al_at(St0, 14),
    Om = al_at(St0, 15),
    case ((Op =:= 'and-r-lsl') orelse (Op =:= 'and-r-lsr') orelse (Op =:= 'and-r-asr')) of
        true -> Rd = xav_i1(Ins),
        Rn = xav_i2(Ins),
        Rm = xav_i3(Ins),
        Sh = xav_i4(Ins),
        case (not (al_truthy(fixnump(Rd)) andalso
            al_truthy(fixnump(Rn)) andalso
            al_truthy(fixnump(Rm)) andalso
            al_truthy(fixnump(Sh)))) of
            true -> St0;
            false ->
                IsPf = case xav_a64_gc_reg_pfix_p(Rn, Pfix) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case (Op =:= 'and-r-lsl') of
                            true ->
                                case (Sh >= 3) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        xav_a64_gc_reg_pfix_p(Rm, Pfix)
                                end;
                            false -> nil
                        end
                end,
                xav_a64_gc_upd_gpr(St0, Rd, IsPf, nil, IsPf, nil, nil, 0, -2)
        end;
        false -> case ((Op =:= 'orr-r-lsl') orelse
            (Op =:= 'eor-r-lsl') orelse
            (Op =:= 'add-r-lsl') orelse
            (Op =:= 'sub-r-lsl')) of
            true -> Rd_1 = xav_i1(Ins),
            Rn_1 = xav_i2(Ins),
            Rm_1 = xav_i3(Ins),
            Sh_1 = xav_i4(Ins),
            case (not (al_truthy(fixnump(Rd_1)) andalso
                al_truthy(fixnump(Rn_1)) andalso
                al_truthy(fixnump(Rm_1)) andalso
                al_truthy(fixnump(Sh_1)))) of
                true -> St0;
                false ->
                    IsPf_1 = case al_truthy(xav_a64_gc_reg_pfix_p(Rn_1, Pfix)) of
                        true ->
                            case (Sh_1 >= 3) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    xav_a64_gc_reg_pfix_p(Rm_1, Pfix)
                            end;
                        false -> nil
                    end,
                    xav_a64_gc_upd_gpr(St0, Rd_1, IsPf_1, nil, IsPf_1, nil, nil, 0, -2)
            end;
            false -> case ((Op =:= 'bic-r') orelse
                (Op =:= 'bic-r-lsl') orelse
                (Op =:= 'bic-r-lsr') orelse
                (Op =:= 'bic-r-asr')) of
                true -> Rd_2 = xav_i1(Ins),
                Rn_2 = xav_i2(Ins),
                case (not (al_truthy(fixnump(Rd_2)) andalso al_truthy(fixnump(Rn_2)))) of
                    true -> St0;
                    false ->
                        IsPf_2 = xav_a64_gc_reg_pfix_p(Rn_2, Pfix),
                        xav_a64_gc_upd_gpr(St0, Rd_2, IsPf_2, nil, IsPf_2, nil, nil, 0, -2)
                end;
                false -> case ((Op =:= madd) orelse (Op =:= msub)) of
                    true -> Rd_3 = xav_i1(Ins),
                    Rn_3 = xav_i2(Ins),
                    Rm_2 = xav_i3(Ins),
                    Ra = xav_i4(Ins),
                    case (not (al_truthy(fixnump(Rd_3)) andalso
                        al_truthy(fixnump(Rn_3)) andalso
                        al_truthy(fixnump(Rm_2)) andalso
                        al_truthy(fixnump(Ra)))) of
                        true -> St0;
                        false ->
                            IsPf_3 = case al_truthy(xav_a64_gc_reg_pfix_p(Ra, Pfix)) of
                                true ->
                                    case xav_a64_gc_reg_pfix_p(Rn_3, Pfix) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            xav_a64_gc_reg_pfix_p(Rm_2, Pfix)
                                    end;
                                false -> nil
                            end,
                            xav_a64_gc_upd_gpr(St0, Rd_3, IsPf_3, nil, IsPf_3, nil, nil, 0, -2)
                    end;
                    false -> case (Op =:= lslv) of
                        true -> Rd_4 = xav_i1(Ins),
                        Rn_4 = xav_i2(Ins),
                        case (not (al_truthy(fixnump(Rd_4)) andalso al_truthy(fixnump(Rn_4)))) of
                            true -> St0;
                            false ->
                                IsPf_4 = xav_a64_gc_reg_pfix_p(Rn_4, Pfix),
                                xav_a64_gc_upd_gpr(St0, Rd_4, IsPf_4, nil, IsPf_4, nil, nil, 0, -2)
                        end;
                        false -> case (Op =:= 'neg-r') of
                            true -> Rd_5 = xav_i1(Ins),
                            Rn_5 = xav_i2(Ins),
                            case (not (al_truthy(fixnump(Rd_5)) andalso al_truthy(fixnump(Rn_5)))) of
                                true -> St0;
                                false ->
                                    IsPf_5 = xav_a64_gc_reg_pfix_p(Rn_5, Pfix),
                                    xav_a64_gc_upd_gpr(St0, Rd_5, IsPf_5, nil, IsPf_5, nil, nil, 0, -2)
                            end;
                            false -> case (Op =:= 'orr-r') of
                                true -> Rd_6 = xav_i1(Ins),
                                R1 = xav_i2(Ins),
                                R2 = xav_i3(Ins),
                                case (not (al_truthy(fixnump(Rd_6)) andalso al_truthy(fixnump(R1)) andalso al_truthy(fixnump(R2)))) of
                                    true -> St0;
                                    false ->
                                        IsPf_6 = case al_truthy(xav_a64_gc_reg_pfix_p(R1, Pfix)) of
                                            true ->
                                                xav_a64_gc_reg_pfix_p(R2, Pfix);
                                            false -> nil
                                        end,
                                        Inm0 = (case ((R1 >= 0) andalso (R1 < 31)) of
    true -> (xav_bit(R1) bor al_map_get_or(Om, R1, 0));
    false -> 0
end bor case ((R2 >= 0) andalso (R2 < 31)) of
    true -> (xav_bit(R2) bor al_map_get_or(Om, R2, 0));
    false -> 0
end),
                                        Inm1 = case (Inm0 =:= 0) of
                                            true -> 0;
                                            false -> xav_a64_gc_expand_copies(maps:keys(Om), Om, Inm0, Inm0)
                                        end,
                                        Inm = case ((Rd_6 >= 0) andalso (Rd_6 < 31)) of
                                            true -> (Inm1 band (xav_bit(Rd_6) bxor -1));
                                            false -> Inm1
                                        end,
                                        S1 = xav_a64_gc_upd_gpr(St0, Rd_6, IsPf_6, nil, IsPf_6, nil, nil, 0, -2),
                                        case ((Rd_6 >= 0) andalso (Rd_6 < 31) andalso (not (Inm =:= 0))) of
                                            true -> al_put(S1, 15, al_put(al_at(S1, 15), Rd_6, Inm));
                                            false -> S1
                                        end
                                end;
                                false -> case ((Op =:= 'orr-bm') orelse (Op =:= 'eor-bm') orelse (Op =:= 'orr-bm0') orelse (Op =:= 'eor-bm0')) of
                                    true -> Rd_7 = xav_i1(Ins),
                                    Rn_6 = xav_i2(Ins),
                                    Ir = xav_i3(Ins),
                                    Is = xav_i4(Ins),
                                    case (not (al_truthy(fixnump(Rd_7)) andalso
                                        al_truthy(fixnump(Rn_6)) andalso
                                        al_truthy(fixnump(Ir)) andalso
                                        al_truthy(fixnump(Is)))) of
                                        true -> St0;
                                        false ->
                                            M8 = case ((Op =:= 'orr-bm0') orelse (Op =:= 'eor-bm0')) of
                                                true -> xav_a64_gc_bm0_fix_p(Ir, Is);
                                                false -> xav_a64_gc_andbm_fix_p(Ir, Is)
                                            end,
                                            IsPf_7 = case al_truthy(M8) of true -> xav_a64_gc_reg_pfix_p(Rn_6, Pfix); false -> nil end,
                                            xav_a64_gc_upd_gpr(St0, Rd_7, IsPf_7, nil, IsPf_7, nil, nil, 0, -2)
                                    end;
                                    false -> case ((Op =:= 'add-r') orelse
                                        (Op =:= 'sub-r') orelse
                                        (Op =:= 'adds-r') orelse
                                        (Op =:= 'subs-r') orelse
                                        (Op =:= 'eor-r') orelse
                                        (Op =:= 'and-r') orelse
                                        (Op =:= mul)) of
                                        true -> Rd_8 = xav_i1(Ins),
                                        R1_1 = xav_i2(Ins),
                                        R2_1 = xav_i3(Ins),
                                        case (not (al_truthy(fixnump(Rd_8)) andalso al_truthy(fixnump(R1_1)) andalso al_truthy(fixnump(R2_1)))) of
                                            true -> St0;
                                            false ->
                                                ZeroId = (((Op =:= 'sub-r') orelse (Op =:= 'eor-r')) andalso (R1_1 =:= R2_1)),
                                                OnePf = case xav_a64_gc_reg_pfix_p(R1_1, Pfix) of
                                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                    _ ->
                                                        xav_a64_gc_reg_pfix_p(R2_1, Pfix)
                                                end,
                                                BothPf = case al_truthy(xav_a64_gc_reg_pfix_p(R1_1, Pfix)) of
                                                    true ->
                                                        xav_a64_gc_reg_pfix_p(R2_1, Pfix);
                                                    false -> nil
                                                end,
                                                IsPf_8 = case ZeroId of
                                                    AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                    _ ->
                                                        case BothPf of
                                                            AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                            _ ->
                                                                case ((Op =:= 'and-r') orelse (Op =:= mul)) of true -> OnePf; false -> nil end
                                                        end
                                                end,
                                                FxvAddr = case (Op =:= 'add-r') of true -> xav_a64_gc_fxv_addr_p(Om, R1_1, R2_1); false -> nil end,
                                                S1_1 = xav_a64_gc_upd_gpr(
                                                    St0,
                                                    Rd_8,
                                                    IsPf_8,
                                                    nil,
                                                    IsPf_8,
                                                    nil,
                                                    case al_truthy(ZeroId) of
                                                        true -> 0;
                                                        false -> nil
                                                    end,
                                                    0,
                                                    -2
                                                ),
                                                S2 = case (al_truthy(FxvAddr) andalso (Rd_8 >= 0) andalso (Rd_8 < 31)) of
                                                    true -> al_put(S1_1, 15, al_put(al_at(S1_1, 15), al_wrap((600 + Rd_8)), 3));
                                                    false -> S1_1
                                                end,
                                                case ((Op =:= 'adds-r') orelse (Op =:= 'subs-r')) of
                                                    true -> al_put(S2, 15, maps:remove(850, maps:remove(640, maps:remove(131, al_at(S2, 15)))));
                                                    false -> S2
                                                end
                                        end;
                                        false -> case (Op =:= 'ldr-rx') of
                                            true -> Rd_9 = xav_i1(Ins),
                                            Rb = xav_i2(Ins),
                                            case al_truthy(fixnump(Rd_9)) of
                                                true ->
                                                    FxvP = case al_truthy(fixnump(Rb)) of
                                                        true ->
                                                            ((Rb >= 0) andalso (Rb < 31) andalso (al_map_get_or(Om, al_wrap((600 + Rb)), 0) =:= 2));
                                                        false -> nil
                                                    end,
                                                    xav_a64_gc_upd_gpr(St0, Rd_9, true, nil, FxvP, nil, nil, 0, -2);
                                                false -> St0
                                            end;
                                            false -> case ((Op =:= 'ldr-x') orelse (Op =:= 'ldur-x')) of
                                                true -> xav_a64_gc_step_ldx(Ins, St0);
                                                false -> case (Op =:= 'ldp-off') of
                                                    true -> R0 = xav_i1(Ins),
                                                    R1_2 = xav_i2(Ins),
                                                    Base = xav_i3(Ins),
                                                    Imm = xav_i4(Ins),
                                                    case (not (al_truthy(fixnump(R0)) andalso
                                                        al_truthy(fixnump(R1_2)) andalso
                                                        al_truthy(fixnump(Base)) andalso
                                                        al_truthy(fixnump(Imm)))) of
                                                        true -> St0;
                                                        false ->
                                                            {values, IsFp, Boff} = xav_a64_gc_fp_base(Base, St0),
                                                            W0 = al_wrap((Boff + al_wrap((8 * Imm)))),
                                                            W1 = al_wrap((W0 + 8)),
                                                            Sk0 = case (al_truthy(IsFp) andalso (W0 < 16)) of
                                                                true -> al_map_get_or(al_at(St0, 8), W0, 2);
                                                                false -> 1
                                                            end,
                                                            Sk1 = case (al_truthy(IsFp) andalso (W1 < 16)) of
                                                                true -> al_map_get_or(al_at(St0, 8), W1, 2);
                                                                false -> 1
                                                            end,
                                                            T0 = case al_truthy(IsFp) of
                                                                true ->
                                                                    case (W0 >= 16) of
                                                                        true -> true;
                                                                        false -> ((Sk0 =:= 1) orelse (Sk0 =:= 3) orelse (Sk0 =:= 4))
                                                                    end;
                                                                false -> true
                                                            end,
                                                            T1 = case al_truthy(IsFp) of
                                                                true ->
                                                                    case (W1 >= 16) of
                                                                        true -> true;
                                                                        false -> ((Sk1 =:= 1) orelse (Sk1 =:= 3) orelse (Sk1 =:= 4))
                                                                    end;
                                                                false -> true
                                                            end,
                                                            P0 = case al_truthy(IsFp) of true -> ((W0 < 16) andalso (Sk0 =:= 3)); false -> nil end,
                                                            P1 = case al_truthy(IsFp) of true -> ((W1 < 16) andalso (Sk1 =:= 3)); false -> nil end,
                                                            S1_2 = xav_a64_gc_upd_gpr(
                                                                xav_a64_gc_upd_gpr(St0, R0, T0, nil, P0, nil, nil, 0, -2),
                                                                R1_2,
                                                                T1,
                                                                nil,
                                                                P1,
                                                                nil,
                                                                nil,
                                                                0,
                                                                -2
                                                            ),
                                                            Om0 = al_at(S1_2, 15),
                                                            Om0a = case (al_truthy(IsFp) andalso
                                                                (W0 < 16) andalso
                                                                (Sk0 =:= 4) andalso
                                                                (R0 >= 0) andalso
                                                                (R0 < 31) andalso
                                                                (not (R0 =:= R1_2))) of
                                                                true -> al_put(Om0, al_wrap((600 + R0)), 1);
                                                                false -> Om0
                                                            end,
                                                            Om0b = case (al_truthy(IsFp) andalso (W1 < 16) andalso (Sk1 =:= 4) andalso (R1_2 >= 0) andalso (R1_2 < 31)) of
                                                                true -> al_put(Om0a, al_wrap((600 + R1_2)), 1);
                                                                false -> Om0a
                                                            end,
                                                            Om1 = case (al_truthy(IsFp) andalso
                                                                (W0 =< -16) andalso
                                                                ((W0 band 7) =:= 0) andalso
                                                                (R0 >= 0) andalso
                                                                (R0 < 31) andalso
                                                                (not (R0 =:= R1_2))) of
                                                                true -> al_put(Om0b, al_wrap((R0 + 512)), W0);
                                                                false -> Om0b
                                                            end,
                                                            Om2 = case (al_truthy(IsFp) andalso
                                                                (W1 =< -16) andalso
                                                                ((W1 band 7) =:= 0) andalso
                                                                (R1_2 >= 0) andalso
                                                                (R1_2 < 31)) of
                                                                true -> al_put(Om1, al_wrap((R1_2 + 512)), W1);
                                                                false -> Om1
                                                            end,
                                                            Om3 = case ((Base =:= 28) andalso
                                                                (Imm =:= 27) andalso
                                                                (al_map_get_or(Om2, 129, 0) > 0) andalso
                                                                (R0 >= 0) andalso
                                                                (R0 < 31) andalso
                                                                (R1_2 >= 0) andalso
                                                                (R1_2 < 31) andalso
                                                                (not (R0 =:= R1_2))) of
                                                                true -> al_put(al_put(Om2, 130, R0), 132, R1_2);
                                                                false -> Om2
                                                            end,
                                                            al_put(S1_2, 15, Om3)
                                                    end;
                                                    false -> Wm = (xav_a64_gpr_write_mask(Ins) band 1073741823),
                                                    case (Wm =:= 0) of
                                                        true ->
                                                            case ((al_at(St0, 13) < 0) andalso (not (al_at(St0, 12) =:= 0))) of
                                                                true ->
                                                                    xav_a64_gc_mk(
                                                                        al_at(St0, 0),
                                                                        al_at(St0, 1),
                                                                        al_at(St0, 2),
                                                                        al_at(St0, 3),
                                                                        Rr,
                                                                        Nfx,
                                                                        Am,
                                                                        al_at(St0, 7),
                                                                        al_at(St0, 8),
                                                                        Cs,
                                                                        al_at(St0, 10),
                                                                        al_at(St0, 11),
                                                                        0,
                                                                        -2,
                                                                        Pfix,
                                                                        Om
                                                                    );
                                                                false -> St0
                                                            end;
                                                        false ->
                                                            Cinv0 = al_at(St0, 13),
                                                            Cfxm0 = al_at(St0, 12),
                                                            KeepGprCi = ((Cinv0 >= 0) andalso ((Wm band (xav_bit(Cinv0) bor Cfxm0)) =:= 0)),
                                                            Ncfxm = case al_truthy(KeepGprCi) of
                                                                true -> Cfxm0;
                                                                false -> 0
                                                            end,
                                                            Ncinv = case al_truthy(KeepGprCi) of
                                                                true -> Cinv0;
                                                                false -> -2
                                                            end,
                                                            xav_a64_gc_mk(
                                                                al_at(St0, 0),
                                                                al_at(St0, 1),
                                                                al_at(St0, 2),
                                                                al_at(St0, 3),
                                                                (Rr bor Wm),
                                                                (Nfx band (Wm bxor -1)),
                                                                (Am band (Wm bxor -1)),
                                                                al_at(St0, 7),
                                                                al_at(St0, 8),
                                                                xav_a64_gc_del_mask(maps:keys(Cs), Cs, Wm),
                                                                (al_at(St0, 10) bor ((Wm bsr 19) band 15)),
                                                                al_at(St0, 11),
                                                                Ncfxm,
                                                                Ncinv,
                                                                (Pfix band (Wm bxor -1)),
                                                                maps:remove(850, xav_a64_gc_orrm_kill(maps:keys(Om), Om, Wm))
                                                            )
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

%% Step `csinc`/`csinv` for AArch64 R1-R4 GC-root verification: proves a GC-safe tagged result only when `r2` holds an
%% exact tracked 48-bit constant whose transformed value (`v2 + 1` or `~v2`) passes `xav-a64-gc-const-tag-p` alongside tagged `r1`.
% local
% -spec xav_a64_gc_step_csop(atom(), list(), list()) -> list().
xav_a64_gc_step_csop(Op, Ins, St0) ->
    Rd = xav_i1(Ins),
    R1 = xav_i2(Ins),
    R2 = xav_i3(Ins),
    case (not (al_truthy(fixnump(Rd)) andalso al_truthy(fixnump(R1)) andalso al_truthy(fixnump(R2)))) of
        true -> St0;
        false ->
            Cs = al_at(St0, 9),
            V2 = case (R2 =:= 31) of
                true -> 0;
                false -> case maps:is_key(R2, Cs) of
                    true -> maps:get(R2, Cs, nil);
                    false -> nil
                end
            end,
            V2p = case (al_truthy(fixnump(V2)) andalso (V2 >= -140737488355328) andalso (V2 < 140737488355327)) of
                true ->
                    case (Op =:= csinc) of
                        true -> al_wrap((V2 + 1));
                        false -> (V2 bxor -1)
                    end;
                false -> nil
            end,
            R2Tag = case al_truthy(fixnump(V2p)) of true -> xav_a64_gc_const_tag_p(V2p); false -> nil end,
            R2Fx = case al_truthy(fixnump(V2p)) of true -> ((V2p band 7) =:= 0); false -> nil end,
            IsTag = case al_truthy(xav_a64_gc_reg_tag_p(R1, al_at(St0, 4))) of true -> R2Tag; false -> nil end,
            IsPf = case al_truthy(xav_a64_gc_reg_pfix_p(R1, al_at(St0, 14))) of true -> R2Fx; false -> nil end,
            IsNfx = case al_truthy(IsTag) of
                true ->
                    case xav_a64_gc_reg_nfx_p(R1, al_at(St0, 5)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (not al_truthy(R2Fx))
                    end;
                false -> nil
            end,
            xav_a64_gc_upd_gpr(St0, Rd, IsTag, IsNfx, IsPf, nil, nil, 0, -2)
    end.

%% Step constant/move/select/immediate GPR updates for AArch64 R1-R4 value-kind verification.
% local
% -spec xav_a64_gc_step_gpr(list(), list()) -> list().
xav_a64_gc_step_gpr(Ins, St0) ->
    Op = al_car(Ins),
    Rr = al_at(St0, 4),
    Nfx = al_at(St0, 5),
    Am = al_at(St0, 6),
    Cs = al_at(St0, 9),
    Pfix = al_at(St0, 14),
    Om = al_at(St0, 15),
    case (Op =:= movz) of
        true -> Rd = xav_i1(Ins),
        Imm = xav_i2(Ins),
        Sh = xav_i3(Ins),
        case (not (al_truthy(fixnump(Rd)) andalso al_truthy(fixnump(Imm)) andalso al_truthy(fixnump(Sh)))) of
            true -> St0;
            false ->
                V = al_wrap((Imm bsl (al_wrap((Sh * 16)) band 63))),
                Fx0 = ((V band 7) =:= 0),
                KeepCi = ((not (Rd =:= al_at(St0, 13))) andalso ((al_at(St0, 12) band xav_bit(Rd)) =:= 0)),
                xav_a64_gc_upd_gpr(
                    St0,
                    Rd,
                    xav_a64_gc_const_tag_p(V),
                    (not al_truthy(Fx0)),
                    Fx0,
                    nil,
                    V,
                    case al_truthy(KeepCi) of
                        true -> al_at(St0, 12);
                        false -> 0
                    end,
                    case al_truthy(KeepCi) of
                        true -> al_at(St0, 13);
                        false -> -2
                    end
                )
        end;
        false -> case (Op =:= movn) of
            true -> Rd_1 = xav_i1(Ins),
            Imm_1 = xav_i2(Ins),
            Sh_1 = xav_i3(Ins),
            case (not (al_truthy(fixnump(Rd_1)) andalso al_truthy(fixnump(Imm_1)) andalso al_truthy(fixnump(Sh_1)))) of
                true -> St0;
                false ->
                    V_1 = (al_wrap((Imm_1 bsl (al_wrap((Sh_1 * 16)) band 63))) bxor -1),
                    Fx0_1 = ((V_1 band 7) =:= 0),
                    KeepCi_1 = ((not (Rd_1 =:= al_at(St0, 13))) andalso ((al_at(St0, 12) band xav_bit(Rd_1)) =:= 0)),
                    xav_a64_gc_upd_gpr(
                        St0,
                        Rd_1,
                        xav_a64_gc_const_tag_p(V_1),
                        (not al_truthy(Fx0_1)),
                        Fx0_1,
                        nil,
                        V_1,
                        case al_truthy(KeepCi_1) of
                            true -> al_at(St0, 12);
                            false -> 0
                        end,
                        case al_truthy(KeepCi_1) of
                            true -> al_at(St0, 13);
                            false -> -2
                        end
                    )
            end;
            false -> case (Op =:= movk) of
                true -> Rd_2 = xav_i1(Ins),
                Imm_2 = xav_i2(Ins),
                Sh0 = xav_i3(Ins),
                case (not (al_truthy(fixnump(Rd_2)) andalso al_truthy(fixnump(Imm_2)) andalso al_truthy(fixnump(Sh0)))) of
                    true -> St0;
                    false ->
                        Sh_2 = al_wrap((Sh0 * 16)),
                        V_2 = case maps:is_key(Rd_2, Cs) of
                            true -> ((maps:get(Rd_2, Cs, nil) band (al_wrap((65535 bsl (Sh_2 band 63))) bxor -1)) bor al_wrap((Imm_2 bsl (Sh_2 band 63))));
                            false -> nil
                        end,
                        Fx0_2 = case al_truthy(fixnump(V_2)) of true -> ((V_2 band 7) =:= 0); false -> nil end,
                        KeepCi_2 = ((not (Rd_2 =:= al_at(St0, 13))) andalso ((al_at(St0, 12) band xav_bit(Rd_2)) =:= 0)),
                        xav_a64_gc_upd_gpr(
                            St0,
                            Rd_2,
                            case al_truthy(fixnump(V_2)) of true -> xav_a64_gc_const_tag_p(V_2); false -> nil end,
                            case al_truthy(fixnump(V_2)) of true -> (not al_truthy(Fx0_2)); false -> nil end,
                            Fx0_2,
                            nil,
                            V_2,
                            case al_truthy(KeepCi_2) of
                                true -> al_at(St0, 12);
                                false -> 0
                            end,
                            case al_truthy(KeepCi_2) of
                                true -> al_at(St0, 13);
                                false -> -2
                            end
                        )
                end;
                false -> case (Op =:= 'mov-rr') of
                    true -> Rd_3 = xav_i1(Ins),
                    Rs = xav_i2(Ins),
                    case (not (al_truthy(fixnump(Rd_3)) andalso al_truthy(fixnump(Rs)))) of
                        true -> St0;
                        false ->
                            KeepCi_3 = ((not (Rd_3 =:= al_at(St0, 13))) andalso ((al_at(St0, 12) band xav_bit(Rd_3)) =:= 0)),
                            Ncfxm = case al_truthy(KeepCi_3) of
                                true -> al_at(St0, 12);
                                false -> 0
                            end,
                            Ncinv = case al_truthy(KeepCi_3) of
                                true -> al_at(St0, 13);
                                false -> -2
                            end,
                            Orig0 = case ((Rs >= 0) andalso (Rs < 31) andalso maps:is_key(al_wrap((Rs + 256)), Om)) of
                                true -> maps:get(al_wrap((Rs + 256)), Om, nil);
                                false -> Rs
                            end,
                            Orig = case (Orig0 =:= Rd_3) of
                                true -> Rs;
                                false -> Orig0
                            end,
                            S1 = xav_a64_gc_upd_gpr(
                                St0,
                                Rd_3,
                                xav_a64_gc_reg_tag_p(Rs, Rr),
                                xav_a64_gc_reg_nfx_p(Rs, Nfx),
                                xav_a64_gc_reg_pfix_p(Rs, Pfix),
                                ((Rs >= 0) andalso (Rs < 31) andalso (not ((Am band xav_bit(Rs)) =:= 0))),
                                case (Rs =:= 31) of
                                    true -> 0;
                                    false -> case maps:is_key(Rs, Cs) of
                                        true -> maps:get(Rs, Cs, nil);
                                        false -> nil
                                    end
                                end,
                                Ncfxm,
                                Ncinv
                            ),
                            S2 = case ((Rd_3 >= 0) andalso
                                (Rd_3 < 31) andalso
                                (Rs >= 0) andalso
                                (Rs < 31) andalso
                                maps:is_key(al_wrap((600 + Rs)), al_at(S1, 15))) of
                                true -> al_put(S1, 15, al_put(al_at(S1, 15), al_wrap((600 + Rd_3)), maps:get(al_wrap((600 + Rs)), al_at(S1, 15), nil)));
                                false -> S1
                            end,
                            {values, IsFp, Boff} = case (al_truthy(al_at(St0, 1)) andalso (Rd_3 >= 0) andalso (Rd_3 < 31)) of
                                true -> xav_a64_gc_fp_base(Rs, St0);
                                false -> {values, nil, 0}
                            end,
                            case al_truthy(IsFp) of
                                true -> al_put(S2, 15, al_put(al_at(S2, 15), al_wrap((Rd_3 + 64)), Boff));
                                false -> case ((Rd_3 >= 0) andalso
                                    (Rd_3 < 31) andalso
                                    (Orig >= 0) andalso
                                    (Orig < 31) andalso
                                    (not (Rd_3 =:= Orig))) of
                                    true -> al_put(S2, 15, al_put(al_at(S2, 15), al_wrap((Rd_3 + 256)), Orig));
                                    false -> S2
                                end
                            end
                    end;
                    false -> case (Op =:= csel) of
                        true -> Rd_4 = xav_i1(Ins),
                        R1 = xav_i2(Ins),
                        R2 = xav_i3(Ins),
                        Cc = xav_i4(Ins),
                        case (not (al_truthy(fixnump(Rd_4)) andalso al_truthy(fixnump(R1)) andalso al_truthy(fixnump(R2)))) of
                            true -> St0;
                            false ->
                                MvKeep = case (Cc =:= "gt") of
                                    true ->
                                        case (R1 >= 1) of
                                            true ->
                                                case (R1 =< 7) of
                                                    true ->
                                                        case (al_map_get_or(Om, 131, -1) =:= R1) of
                                                            true ->
                                                                case (not ((al_map_get_or(Om, 129, 0) band xav_bit(R1)) =:= 0)) of
                                                                    true ->
                                                                        case al_truthy(xav_a64_gc_reg_pfix_p(R1, Pfix)) of
                                                                            true ->
                                                                                xav_a64_gc_reg_tag_p(R2, Rr);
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
                                Fxm = case ((al_at(St0, 13) =:= -1) andalso (not (al_at(St0, 12) =:= 0))) of
                                    true -> (xav_a64_gc_expand_copies(maps:keys(Om), Om, al_at(St0, 12), al_at(St0, 12)) band ((Am bor 2080374784) bxor -1));
                                    false -> 0
                                end,
                                R1Fx = (((Cc =:= "eq") orelse (Cc =:= "e")) andalso
                                    (R1 >= 0) andalso
                                    (R1 < 26) andalso
                                    (not ((Fxm band xav_bit(R1)) =:= 0))),
                                R2Fx = ((Cc =:= "ne") andalso (R2 >= 0) andalso (R2 < 26) andalso (not ((Fxm band xav_bit(R2)) =:= 0))),
                                IsPf = case MvKeep of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        case (al_truthy(R1Fx) orelse al_truthy(xav_a64_gc_reg_pfix_p(R1, Pfix))) of
                                            true ->
                                                case R2Fx of
                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                    _ ->
                                                        xav_a64_gc_reg_pfix_p(R2, Pfix)
                                                end;
                                            false -> nil
                                        end
                                end,
                                IsTag = case MvKeep of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case (al_truthy(R1Fx) orelse al_truthy(xav_a64_gc_reg_tag_p(R1, Rr))) of
                                            true ->
                                                case R2Fx of
                                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                    _ ->
                                                        xav_a64_gc_reg_tag_p(R2, Rr)
                                                end;
                                            false -> nil
                                        end
                                end,
                                IsNfx = case (not al_truthy(MvKeep)) of
                                    true ->
                                        case (not al_truthy(IsPf)) of
                                            true ->
                                                case xav_a64_gc_reg_nfx_p(R1, Nfx) of
                                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                    _ ->
                                                        xav_a64_gc_reg_nfx_p(R2, Nfx)
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end,
                                xav_a64_gc_upd_gpr(St0, Rd_4, IsTag, IsNfx, IsPf, nil, nil, 0, -2)
                        end;
                        false -> case (Op =:= csneg) of
                            true -> Rd_5 = xav_i1(Ins),
                            R1_1 = xav_i2(Ins),
                            R2_1 = xav_i3(Ins),
                            case (not (al_truthy(fixnump(Rd_5)) andalso al_truthy(fixnump(R1_1)) andalso al_truthy(fixnump(R2_1)))) of
                                true -> St0;
                                false ->
                                    IsPf_1 = case al_truthy(xav_a64_gc_reg_pfix_p(R1_1, Pfix)) of
                                        true ->
                                            xav_a64_gc_reg_pfix_p(R2_1, Pfix);
                                        false -> nil
                                    end,
                                    xav_a64_gc_upd_gpr(St0, Rd_5, IsPf_1, nil, IsPf_1, nil, nil, 0, -2)
                            end;
                            false -> case (Op =:= cset) of
                                true -> Rd_6 = xav_i1(Ins),
                                case (not al_truthy(fixnump(Rd_6))) of
                                    true -> St0;
                                    false ->
                                        xav_a64_gc_cset_om(
                                            St0,
                                            xav_a64_gc_upd_gpr(St0, Rd_6, nil, nil, nil, nil, nil, 0, -2),
                                            Rd_6,
                                            xav_i2(Ins)
                                        )
                                end;
                                false -> case ((Op =:= csinc) orelse (Op =:= csinv)) of
                                    true -> xav_a64_gc_step_csop(Op, Ins, St0);
                                    false -> case (Op =:= 'adr-ldr-x') of
                                        true -> case al_truthy(fixnump(xav_i1(Ins))) of
                                            true -> xav_a64_gc_upd_gpr(St0, xav_i1(Ins), true, nil, nil, nil, nil, 0, -2);
                                            false -> St0
                                        end;
                                        false -> case (Op =:= 'adr-lbl-add') of
                                            true -> Rd_7 = xav_i1(Ins),
                                            Off = xav_i3(Ins),
                                            case (not al_truthy(fixnump(Rd_7))) of
                                                true -> St0;
                                                false ->
                                                    Ok = case al_truthy(fixnump(Off)) of true -> ((Off >= 1) andalso (Off =< 6)); false -> nil end,
                                                    xav_a64_gc_upd_gpr(St0, Rd_7, Ok, Ok, nil, nil, nil, 0, -2)
                                            end;
                                            false -> case ((Op =:= 'and-bm') orelse (Op =:= 'and-bm0')) of
                                                true -> Rd_8 = xav_i1(Ins),
                                                Rn = xav_i2(Ins),
                                                Ir = xav_i3(Ins),
                                                Is = xav_i4(Ins),
                                                case (not (al_truthy(fixnump(Rd_8)) andalso
                                                    al_truthy(fixnump(Rn)) andalso
                                                    al_truthy(fixnump(Ir)) andalso
                                                    al_truthy(fixnump(Is)))) of
                                                    true -> St0;
                                                    false ->
                                                        IsT7 = ((Op =:= 'and-bm') andalso (Ir =:= 0) andalso (Is =:= 2)),
                                                        IsFx = case case (Op =:= 'and-bm0') of
                                                            true -> xav_a64_gc_bm0_fix_p(Ir, Is);
                                                            false -> xav_a64_gc_andbm_fix_p(Ir, Is)
                                                        end of
                                                            AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                            _ ->
                                                                case (Op =:= 'and-bm0') of true -> xav_a64_gc_reg_pfix_p(Rn, Pfix); false -> nil end
                                                        end,
                                                        Fm = case (al_truthy(IsT7) andalso (Rn >= 0) andalso (Rn < 31)) of
                                                            true ->
                                                                xav_a64_gc_andbm_t7_mask(
                                                                    Rd_8,
                                                                    Rn,
                                                                    Om,
                                                                    case (Rd_8 =:= Rn) of
                                                                        true -> xav_a64_gc_expand_copies(maps:keys(Om), Om, xav_bit(Rn), xav_bit(Rn));
                                                                        false -> 0
                                                                    end
                                                                );
                                                            false -> 0
                                                        end,
                                                        S1_1 = xav_a64_gc_upd_gpr(
                                                            St0,
                                                            Rd_8,
                                                            IsFx,
                                                            nil,
                                                            IsFx,
                                                            nil,
                                                            nil,
                                                            Fm,
                                                            case (not (Fm =:= 0)) of
                                                                true -> Rd_8;
                                                                false -> -2
                                                            end
                                                        ),
                                                        xav_a64_gc_andbm_slot_om(S1_1, Om, IsT7, Rd_8, Rn, Fm)
                                                end;
                                                false -> case (Op =:= ubfm) of
                                                    true -> Rd_9 = xav_i1(Ins),
                                                    Rn_1 = xav_i2(Ins),
                                                    Ir_1 = xav_i3(Ins),
                                                    Is_1 = xav_i4(Ins),
                                                    case (not (al_truthy(fixnump(Rd_9)) andalso
                                                        al_truthy(fixnump(Rn_1)) andalso
                                                        al_truthy(fixnump(Ir_1)) andalso
                                                        al_truthy(fixnump(Is_1)))) of
                                                        true -> St0;
                                                        false ->
                                                            Fxp = case xav_a64_gc_ubfm_fix_p(Ir_1, Is_1) of
                                                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                _ ->
                                                                    case (Ir_1 >= 1) of
                                                                        true ->
                                                                            case (Ir_1 =< 63) of
                                                                                true ->
                                                                                    case (Is_1 >= 0) of
                                                                                        true ->
                                                                                            case (Is_1 < Ir_1) of true -> xav_a64_gc_reg_pfix_p(Rn_1, Pfix); false -> nil end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end
                                                            end,
                                                            xav_a64_gc_upd_gpr(St0, Rd_9, Fxp, nil, Fxp, nil, nil, 0, -2)
                                                    end;
                                                    false -> case ((Op =:= 'add-i') orelse
                                                        (Op =:= 'sub-i') orelse
                                                        (Op =:= 'adds-i') orelse
                                                        (Op =:= 'subs-i') orelse
                                                        (Op =:= 'add-i12') orelse
                                                        (Op =:= 'sub-i12') orelse
                                                        (Op =:= 'adds-i12') orelse
                                                        (Op =:= 'subs-i12')) of
                                                        true -> Rd_10 = xav_i1(Ins),
                                                        Rn_2 = xav_i2(Ins),
                                                        Imm0 = xav_i3(Ins),
                                                        case (not (al_truthy(fixnump(Rd_10)) andalso al_truthy(fixnump(Rn_2)) andalso al_truthy(fixnump(Imm0)))) of
                                                            true -> St0;
                                                            false ->
                                                                Sh12 = ((Op =:= 'add-i12') orelse
                                                                    (Op =:= 'sub-i12') orelse
                                                                    (Op =:= 'adds-i12') orelse
                                                                    (Op =:= 'subs-i12')),
                                                                Imm_3 = case al_truthy(Sh12) of
                                                                    true -> al_wrap((Imm0 bsl 12));
                                                                    false -> Imm0
                                                                end,
                                                                RnAm = ((Rn_2 >= 0) andalso (Rn_2 < 31) andalso (not ((Am band xav_bit(Rn_2)) =:= 0))),
                                                                IsTagAlloc = case (Op =:= 'add-i') of
                                                                    true ->
                                                                        case al_truthy(RnAm) of true -> ((Imm_3 >= 1) andalso (Imm_3 =< 6)); false -> nil end;
                                                                    false -> nil
                                                                end,
                                                                IsAllocBump = case al_truthy(RnAm) of true -> ((Imm_3 band 7) =:= 0); false -> nil end,
                                                                Imm8 = ((Imm_3 band 7) =:= 0),
                                                                IsPf_2 = case al_truthy(Imm8) of true -> xav_a64_gc_reg_pfix_p(Rn_2, Pfix); false -> nil end,
                                                                IsFx_1 = case IsPf_2 of
                                                                    AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                    _ ->
                                                                        case (Imm_3 =:= 0) of true -> xav_a64_gc_reg_tag_p(Rn_2, Rr); false -> nil end
                                                                end,
                                                                S1_2 = begin
                                                                    S0 = xav_a64_gc_upd_gpr(
                                                                        St0,
                                                                        Rd_10,
                                                                        case IsTagAlloc of AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9; _ -> IsFx_1 end,
                                                                        case IsTagAlloc of
                                                                            AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                            _ ->
                                                                                case (Imm_3 =:= 0) of true -> xav_a64_gc_reg_nfx_p(Rn_2, Nfx); false -> nil end
                                                                        end,
                                                                        IsPf_2,
                                                                        IsAllocBump,
                                                                        nil,
                                                                        0,
                                                                        -2
                                                                    ),
                                                                    case ((Op =:= 'adds-i') orelse
                                                                        (Op =:= 'subs-i') orelse
                                                                        (Op =:= 'adds-i12') orelse
                                                                        (Op =:= 'subs-i12')) of
                                                                        true -> al_put(S0, 15, maps:remove(850, maps:remove(640, maps:remove(131, al_at(S0, 15)))));
                                                                        false -> S0
                                                                    end
                                                                end,
                                                                IsFpOp = case al_truthy(al_at(St0, 1)) of
                                                                    true ->
                                                                        ((Rd_10 >= 0) andalso
                                                                            (Rd_10 < 31) andalso
                                                                            ((Op =:= 'add-i') orelse (Op =:= 'sub-i') orelse (Op =:= 'add-i12') orelse (Op =:= 'sub-i12')));
                                                                    false -> nil
                                                                end,
                                                                {values, IsFp_1, Boff_1} = case al_truthy(IsFpOp) of
                                                                    true -> xav_a64_gc_fp_base(Rn_2, St0);
                                                                    false -> {values, nil, 0}
                                                                end,
                                                                case al_truthy(IsFp_1) of
                                                                    true -> al_put(S1_2, 15, al_put(al_at(S1_2, 15), al_wrap((Rd_10 + 64)), case ((Op =:= 'sub-i') orelse (Op =:= 'sub-i12')) of
    true -> al_wrap((Boff_1 - Imm_3));
    false -> al_wrap((Boff_1 + Imm_3))
end));
                                                                    false -> case ((Op =:= 'add-i') andalso
                                                                        (Imm_3 >= 11) andalso
                                                                        ((al_wrap((Imm_3 - 11)) band 7) =:= 0) andalso
                                                                        (Rd_10 >= 0) andalso
                                                                        (Rd_10 < 31) andalso
                                                                        (Rn_2 >= 0) andalso
                                                                        (Rn_2 < 31) andalso
                                                                        (al_map_get_or(Om, al_wrap((600 + Rn_2)), 0) =:= 1)) of
                                                                        true -> al_put(S1_2, 15, al_put(al_at(S1_2, 15), al_wrap((600 + Rd_10)), 2));
                                                                        false -> case (al_truthy(Imm8) andalso
                                                                            (not al_truthy(RnAm)) andalso
                                                                            (Rd_10 >= 0) andalso
                                                                            (Rd_10 < 26) andalso
                                                                            (Rn_2 >= 0) andalso
                                                                            (Rn_2 < 26) andalso
                                                                            (not maps:is_key(al_wrap((Rn_2 + 64)), Om))) of
                                                                            true -> Orig_1 = case maps:is_key(al_wrap((Rn_2 + 256)), Om) of
                                                                                true -> maps:get(al_wrap((Rn_2 + 256)), Om, nil);
                                                                                false -> Rn_2
                                                                            end,
                                                                            case ((Orig_1 >= 0) andalso (Orig_1 < 26) andalso (not (Rd_10 =:= Orig_1))) of
                                                                                true -> al_put(S1_2, 15, al_put(al_at(S1_2, 15), al_wrap((Rd_10 + 256)), Orig_1));
                                                                                false -> S1_2
                                                                            end;
                                                                            false -> S1_2
                                                                        end
                                                                    end
                                                                end
                                                        end;
                                                        false -> xav_a64_gc_step_gpr_alu(Ins, St0)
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

%% Update MV-receive cascade NZCV proof (`om[131]`: `0` after `cmp-r rmk 29`, `k` after `ccmp-i rcnt k 4 eq/gt`) on a flag-setting op.
% local
% -spec xav_a64_gc_mv_flag_om(list(), xai_int_int_map()) -> xai_int_int_map().
xav_a64_gc_mv_flag_om(Ins, Om) ->
    Op = al_car(Ins),
    Mvp = al_map_get_or(Om, 129, 0),
    case (Mvp =:= 0) of
        true -> case maps:is_key(131, Om) of
            true -> maps:remove(131, Om);
            false -> Om
        end;
        false -> case ((Op =:= 'cmp-r') andalso
            maps:is_key(132, Om) andalso
            al_truthy(begin
                Rmk = maps:get(132, Om, nil),
                A = xav_i1(Ins),
                B = xav_i2(Ins),
                (((A =:= Rmk) andalso (B =:= 29)) orelse ((A =:= 29) andalso (B =:= Rmk)))
            end)) of
            true -> al_put(Om, 131, 0);
            false -> case ((Op =:= 'ccmp-i') andalso
                maps:is_key(130, Om) andalso
                maps:is_key(131, Om) andalso
                (xav_i1(Ins) =:= maps:get(130, Om, nil)) andalso
                (xav_i3(Ins) =:= 4) andalso
                al_truthy(fixnump(xav_i2(Ins))) andalso
                (xav_i2(Ins) >= 1) andalso
                (xav_i2(Ins) =< 7) andalso
                ((Mvp bsr (xav_i2(Ins) band 63)) > 0) andalso
                al_truthy(begin
                    Prev = maps:get(131, Om, nil),
                    Cc = xav_i4(Ins),
                    (((Prev =:= 0) andalso (Cc =:= "eq")) orelse
                        ((Prev >= 1) andalso (xav_i2(Ins) > Prev) andalso (Cc =:= "gt")))
                end)) of
                true -> al_put(Om, 131, xav_i2(Ins));
                false -> case maps:is_key(131, Om) of
                    true -> maps:remove(131, Om);
                    false -> Om
                end
            end
        end
    end.

%% Step one non-branch AArch64 instruction for R1-R4 GC-root value-kind tracking.
% local
% -spec xav_a64_gc_step_inst(list(), list(), integer(), xai_str_set(), xai_str_set(), xai_str_int_map(), string(), integer()) -> {boolean(), list(), string()}.
xav_a64_gc_step_inst(Ins, St, MetaNgc, Sn, Ln, Lf, FnName, Idx) ->
    Op = al_car(Ins),
    Rr = al_at(St, 4),
    Nfx = al_at(St, 5),
    Am = al_at(St, 6),
    Cs = al_at(St, 9),
    Pf = al_at(St, 14),
    Om = al_at(St, 15),
    Vn = (al_at(St, 7) band (xav_a64_fp_dest_mask(Ins) bxor -1)),
    St0 = case (Vn =:= al_at(St, 7)) of
        true -> St;
        false ->
            xav_a64_gc_mk(
                al_at(St, 0),
                al_at(St, 1),
                al_at(St, 2),
                al_at(St, 3),
                Rr,
                Nfx,
                Am,
                Vn,
                al_at(St, 8),
                Cs,
                al_at(St, 10),
                al_at(St, 11),
                al_at(St, 12),
                al_at(St, 13),
                Pf,
                Om
            )
    end,
    case ((Op =:= lbl) orelse
        (Op =:= nop) orelse
        (Op =:= align32) orelse
        (Op =:= 'dmb-ish') orelse
        (Op =:= 'dmb-ishst') orelse
        (Op =:= yield)) of
        true -> {values, true, St0, ""};
        false -> case ((Op =:= bl) orelse (Op =:= blr)) of
            true -> xav_a64_gc_step_call(Ins, St0, MetaNgc, Sn, Ln, Lf, FnName, Idx);
            false -> case ((Op =:= 'stp-pre') andalso
                (xav_i1(Ins) =:= 29) andalso
                (xav_i2(Ins) =:= 30) andalso
                (xav_i3(Ins) =:= 31)) of
                true -> {values, true, xav_a64_gc_mk(
    al_wrap((al_at(St0, 0) + al_wrap((8 * xav_i4(Ins))))),
    nil,
    al_at(St0, 2),
    -1,
    Rr,
    Nfx,
    Am,
    Vn,
    #{},
    Cs,
    0,
    #{},
    0,
    -2,
    Pf,
    Om
), ""};
                false -> case ((Op =:= 'ldp-post') andalso
                    (xav_i1(Ins) =:= 29) andalso
                    (xav_i2(Ins) =:= 30) andalso
                    (xav_i3(Ins) =:= 31)) of
                    true -> {values, true, xav_a64_gc_mk(
    al_wrap((al_at(St0, 0) + al_wrap((8 * xav_i4(Ins))))),
    nil,
    0,
    -1,
    Rr,
    Nfx,
    Am,
    Vn,
    #{},
    Cs,
    0,
    #{},
    0,
    -2,
    Pf,
    Om
), ""};
                    false -> case ((Op =:= 'mov-rr') andalso (xav_i1(Ins) =:= 29) andalso (xav_i2(Ins) =:= 31)) of
                        true -> {values, true, xav_a64_gc_mk(
    al_at(St0, 0),
    true,
    al_at(St0, 0),
    -1,
    Rr,
    Nfx,
    Am,
    Vn,
    al_at(St0, 8),
    Cs,
    al_at(St0, 10),
    al_at(St0, 11),
    0,
    -2,
    Pf,
    Om
), ""};
                        false -> case ((Op =:= 'mov-rr') andalso (xav_i1(Ins) =:= 31) andalso (xav_i2(Ins) =:= 29)) of
                            true -> {values, true, xav_a64_gc_mk(
    al_at(St0, 2),
    al_at(St0, 1),
    al_at(St0, 2),
    al_at(St0, 3),
    Rr,
    Nfx,
    Am,
    Vn,
    al_at(St0, 8),
    Cs,
    al_at(St0, 10),
    al_at(St0, 11),
    0,
    -2,
    Pf,
    Om
), ""};
                            false -> case ((Op =:= 'sub-i') andalso (xav_i1(Ins) =:= 31) andalso (xav_i2(Ins) =:= 31)) of
                                true -> {values, true, xav_a64_gc_mk(
    al_wrap((al_at(St0, 0) - xav_i3(Ins))),
    al_at(St0, 1),
    al_at(St0, 2),
    al_at(St0, 3),
    Rr,
    Nfx,
    Am,
    Vn,
    al_at(St0, 8),
    Cs,
    al_at(St0, 10),
    al_at(St0, 11),
    al_at(St0, 12),
    al_at(St0, 13),
    Pf,
    Om
), ""};
                                false -> case ((Op =:= 'add-i') andalso (xav_i1(Ins) =:= 31) andalso (xav_i2(Ins) =:= 31)) of
                                    true -> {values, true, xav_a64_gc_mk(
    al_wrap((al_at(St0, 0) + xav_i3(Ins))),
    al_at(St0, 1),
    al_at(St0, 2),
    al_at(St0, 3),
    Rr,
    Nfx,
    Am,
    Vn,
    al_at(St0, 8),
    Cs,
    al_at(St0, 10),
    al_at(St0, 11),
    al_at(St0, 12),
    al_at(St0, 13),
    Pf,
    Om
), ""};
                                    false -> case ((Op =:= 'sub-i12') andalso (xav_i1(Ins) =:= 31) andalso (xav_i2(Ins) =:= 31)) of
                                        true -> {values, true, xav_a64_gc_mk(
    al_wrap((al_at(St0, 0) - al_wrap((xav_i3(Ins) bsl 12)))),
    al_at(St0, 1),
    al_at(St0, 2),
    al_at(St0, 3),
    Rr,
    Nfx,
    Am,
    Vn,
    al_at(St0, 8),
    Cs,
    al_at(St0, 10),
    al_at(St0, 11),
    al_at(St0, 12),
    al_at(St0, 13),
    Pf,
    Om
), ""};
                                        false -> case ((Op =:= 'add-i12') andalso (xav_i1(Ins) =:= 31) andalso (xav_i2(Ins) =:= 31)) of
                                            true -> {values, true, xav_a64_gc_mk(
    al_wrap((al_at(St0, 0) + al_wrap((xav_i3(Ins) bsl 12)))),
    al_at(St0, 1),
    al_at(St0, 2),
    al_at(St0, 3),
    Rr,
    Nfx,
    Am,
    Vn,
    al_at(St0, 8),
    Cs,
    al_at(St0, 10),
    al_at(St0, 11),
    al_at(St0, 12),
    al_at(St0, 13),
    Pf,
    Om
), ""};
                                            false -> case ((Op =:= 'v-dup-gpr') andalso
                                                (xav_i1(Ins) =:= d2) andalso
                                                al_truthy(fixnump(xav_i2(Ins))) andalso
                                                al_truthy(fixnump(xav_i3(Ins))) andalso
                                                (al_map_get_or(Cs, xav_i3(Ins), -1) =:= 7)) of
                                                true -> {values, true, xav_a64_gc_mk(
    al_at(St0, 0),
    al_at(St0, 1),
    al_at(St0, 2),
    al_at(St0, 3),
    Rr,
    Nfx,
    Am,
    (Vn bor xav_a64_vbit(xav_i2(Ins))),
    al_at(St0, 8),
    Cs,
    al_at(St0, 10),
    al_at(St0, 11),
    al_at(St0, 12),
    al_at(St0, 13),
    Pf,
    Om
), ""};
                                                false -> case ((Op =:= 'tst-bm') andalso
                                                    al_truthy(fixnump(xav_i1(Ins))) andalso
                                                    (xav_i2(Ins) =:= 0) andalso
                                                    (xav_i3(Ins) =:= 2)) of
                                                    true -> Rn = xav_i1(Ins),
                                                    Fm = case ((Rn >= 0) andalso (Rn < 31)) of
                                                        true -> (xav_bit(Rn) bor al_map_get_or(Om, Rn, 0));
                                                        false -> 0
                                                    end,
                                                    Om1 = maps:remove(850, maps:remove(640, maps:remove(131, Om))),
                                                    {values, true, xav_a64_gc_mk(
    al_at(St0, 0),
    al_at(St0, 1),
    al_at(St0, 2),
    al_at(St0, 3),
    Rr,
    Nfx,
    Am,
    Vn,
    al_at(St0, 8),
    Cs,
    al_at(St0, 10),
    al_at(St0, 11),
    Fm,
    -1,
    Pf,
    Om1
), ""};
                                                    false -> case ((Op =:= 'cmp-i') andalso
                                                        al_truthy(fixnump(xav_i1(Ins))) andalso
                                                        (xav_i2(Ins) =:= 0) andalso
                                                        al_truthy(begin
                                                            R = xav_i1(Ins),
                                                            (((not (al_at(St0, 12) =:= 0)) andalso (R =:= al_at(St0, 13))) orelse
                                                                ((R >= 0) andalso (R < 31) andalso maps:is_key(al_wrap((700 + R)), Om)))
                                                        end)) of
                                                        true -> R_1 = xav_i1(Ins),
                                                        Fm_1 = case ((not (al_at(St0, 12) =:= 0)) andalso (R_1 =:= al_at(St0, 13))) of
                                                            true -> al_at(St0, 12);
                                                            false -> maps:get(al_wrap((700 + R_1)), Om, nil)
                                                        end,
                                                        Om1_1 = xav_a64_gc_cmp_slot_om(maps:remove(640, maps:remove(131, Om)), Op, R_1, 0),
                                                        {values, true, xav_a64_gc_mk(
    al_at(St0, 0),
    al_at(St0, 1),
    al_at(St0, 2),
    al_at(St0, 3),
    Rr,
    Nfx,
    Am,
    Vn,
    al_at(St0, 8),
    Cs,
    al_at(St0, 10),
    al_at(St0, 11),
    Fm_1,
    -1,
    Pf,
    Om1_1
), ""};
                                                        false -> case (((Op =:= 'cmp-i') orelse (Op =:= 'cmn-i')) andalso
                                                            al_truthy(fixnump(xav_i1(Ins))) andalso
                                                            al_truthy(fixnump(xav_i2(Ins))) andalso
                                                            (xav_i1(Ins) >= 0) andalso
                                                            (xav_i1(Ins) < 26) andalso
                                                            ((xav_i2(Ins) band 7) =:= 0)) of
                                                            true -> Om1_2 = xav_a64_gc_cmp_slot_om(
                                                                xav_a64_gc_fxv_flag_om(Ins, xav_a64_gc_mv_flag_om(Ins, Om), Pf),
                                                                Op,
                                                                xav_i1(Ins),
                                                                xav_i2(Ins)
                                                            ),
                                                            {values, true, xav_a64_gc_mk(
    al_at(St0, 0),
    al_at(St0, 1),
    al_at(St0, 2),
    al_at(St0, 3),
    Rr,
    Nfx,
    Am,
    Vn,
    al_at(St0, 8),
    Cs,
    al_at(St0, 10),
    al_at(St0, 11),
    xav_bit(xav_i1(Ins)),
    -1,
    Pf,
    Om1_2
), ""};
                                                            false -> case ((Op =:= 'ccmp-i') andalso
                                                                (not (al_at(St0, 12) =:= 0)) andalso
                                                                al_truthy(fixnump(xav_i3(Ins))) andalso
                                                                (xav_i3(Ins) >= 0) andalso
                                                                (xav_i3(Ins) =< 15) andalso
                                                                is_list(xav_i4(Ins)) andalso
                                                                al_truthy(begin
                                                                    Ci = al_at(St0, 13),
                                                                    Cc = xav_i4(Ins),
                                                                    (((Ci =:= -1) andalso ((Cc =:= "eq") orelse (Cc =:= "e"))) orelse
                                                                        ((Ci =< -4) andalso (Ci >= -19) andalso (xav_a64_nzcv_cc_eval(Cc, al_wrap((-4 - Ci))) =:= 0)))
                                                                end)) of
                                                                true -> Om1_3 = maps:remove(850, maps:remove(640, xav_a64_gc_mv_flag_om(Ins, Om))),
                                                                {values, true, xav_a64_gc_mk(
    al_at(St0, 0),
    al_at(St0, 1),
    al_at(St0, 2),
    al_at(St0, 3),
    Rr,
    Nfx,
    Am,
    Vn,
    al_at(St0, 8),
    Cs,
    al_at(St0, 10),
    al_at(St0, 11),
    al_at(St0, 12),
    al_wrap((-4 - xav_i3(Ins))),
    Pf,
    Om1_3
), ""};
                                                                false -> case ((Op =:= 'ccmp-i') andalso
                                                                    al_truthy(fixnump(xav_i1(Ins))) andalso
                                                                    (xav_i2(Ins) =:= 0) andalso
                                                                    al_truthy(fixnump(xav_i3(Ins))) andalso
                                                                    ((xav_i3(Ins) band 4) =:= 0) andalso
                                                                    (xav_i1(Ins) >= 0) andalso
                                                                    (xav_i1(Ins) < 31) andalso
                                                                    maps:is_key(al_wrap((700 + xav_i1(Ins))), Om)) of
                                                                    true -> Om1_4 = maps:remove(850, maps:remove(640, xav_a64_gc_mv_flag_om(Ins, Om))),
                                                                    {values, true, xav_a64_gc_mk(
    al_at(St0, 0),
    al_at(St0, 1),
    al_at(St0, 2),
    al_at(St0, 3),
    Rr,
    Nfx,
    Am,
    Vn,
    al_at(St0, 8),
    Cs,
    al_at(St0, 10),
    al_at(St0, 11),
    maps:get(al_wrap((700 + xav_i1(Ins))), Om, nil),
    -1,
    Pf,
    Om1_4
), ""};
                                                                    false -> case al_truthy(case Op of
                                                                        AlCase_1 when AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmp-i12'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'cmp-sp'; AlCase_1 =:= 'cmp-r-asr63'; AlCase_1 =:= 'cmp-r-lsl'; AlCase_1 =:= 'cmp-r-lsr'; AlCase_1 =:= 'cmp-r-asr'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'cmn-i12'; AlCase_1 =:= 'ccmp-i'; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'tst-bm0'; AlCase_1 =:= 'tst-r'; AlCase_1 =:= 'tst-r-lsl'; AlCase_1 =:= 'tst-r-lsr'; AlCase_1 =:= 'tst-r-asr'; AlCase_1 =:= 'fcmp-d'; AlCase_1 =:= 'fcmp-s'; AlCase_1 =:= 'fcmp-dd' -> true;
                                                                        _ -> nil
                                                                    end) of
                                                                        true -> Om1_5 = xav_a64_gc_cmp_slot_om(
                                                                            xav_a64_gc_fxv_flag_om(Ins, xav_a64_gc_mv_flag_om(Ins, Om), Pf),
                                                                            Op,
                                                                            xav_i1(Ins),
                                                                            xav_i2(Ins)
                                                                        ),
                                                                        {values, true, xav_a64_gc_mk(
    al_at(St0, 0),
    al_at(St0, 1),
    al_at(St0, 2),
    al_at(St0, 3),
    Rr,
    Nfx,
    Am,
    Vn,
    al_at(St0, 8),
    Cs,
    al_at(St0, 10),
    al_at(St0, 11),
    case (al_at(St0, 13) >= 0) of
        true -> al_at(St0, 12);
        false -> 0
    end,
    case (al_at(St0, 13) >= 0) of
        true -> al_at(St0, 13);
        false -> -2
    end,
    Pf,
    Om1_5
), ""};
                                                                        false -> case al_truthy(xav_a64_gc_store_p(Ins)) of
                                                                            true -> {values, _IsSt, Base, Lo, Hi} = xav_a64_store_span(Ins),
                                                                            {values, IsFp, Boff} = xav_a64_gc_fp_base(Base, St0),
                                                                            case al_truthy(IsFp) of
                                                                                true -> xav_a64_gc_step_stk_store(Ins, St0, Base, al_wrap((Boff + Lo)), al_wrap((Boff + Hi)), FnName, Idx);
                                                                                false ->
                                                                                    Om1_6 = case (Base =:= 28) of
                                                                                        true -> Om;
                                                                                        false -> xav_a64_gc_orrm_kill_all_stk(maps:keys(Om), Om)
                                                                                    end,
                                                                                    Om2 = case ((Base =:= 28) andalso (Lo < 928) andalso (Hi > 512) andalso maps:is_key(128, Om1_6)) of
                                                                                        true -> maps:remove(128, Om1_6);
                                                                                        false -> Om1_6
                                                                                    end,
                                                                                    Om3 = case ((Base =:= 28) andalso (Lo < 232) andalso (Hi > 216) andalso maps:is_key(129, Om2)) of
                                                                                        true -> maps:remove(129, Om2);
                                                                                        false -> Om2
                                                                                    end,
                                                                                    {values, true, al_put(St0, 15, Om3), ""}
                                                                            end;
                                                                            false -> case ((Op =:= 'adr-ldr-x') andalso
                                                                                al_truthy(fixnump(xav_i1(Ins))) andalso
                                                                                is_list(xav_i2(Ins)) andalso
                                                                                (not ((al_map_get_or(Lf, xav_i2(Ins), 0) band 256) =:= 0))) of
                                                                                true -> Rd = xav_i1(Ins),
                                                                                S1 = xav_a64_gc_upd_gpr(St0, Rd, true, nil, nil, nil, nil, 0, -2),
                                                                                {values, true, case ((Rd >= 0) andalso (Rd < 31)) of
    true -> al_put(S1, 15, al_put(al_at(S1, 15), al_wrap((600 + Rd)), 1));
    false -> S1
end, ""};
                                                                                false -> {values, true, xav_a64_gc_step_gpr(Ins, St0), ""}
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

%% Delete all keys in `ks` whose bit is set in `wm` from constant map `cs`.
% local
% -spec xav_a64_gc_del_mask(list(), xai_int_int_map(), integer()) -> xai_int_int_map().
xav_a64_gc_del_mask(Ks, Cs, Wm) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Cs;
        false ->
            K = al_car(Ks),
            xav_a64_gc_del_mask(
                al_cdr(Ks),
                case ((K >= 0) andalso (K < 31) andalso (not ((Wm band xav_bit(K)) =:= 0))) of
                    true -> maps:remove(K, Cs);
                    false -> Cs
                end,
                Wm
            )
    end.

%% Step instructions `[i, lim)` of one basic block for R1-R4 GC-root verification.
% local
% -spec xav_a64_gc_step_blk(list(), integer(), integer(), list(), integer(), xai_str_set(), xai_str_set(), xai_str_int_map(), string()) -> {boolean(), list(), string(), boolean()}.
xav_a64_gc_step_blk(Imap, I, Lim, St, MetaNgc, Sn, Ln, Lf, FnName) ->
    case (I >= Lim) of
        true -> {values, true, St, "", nil};
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            NextBrk = ((al_wrap((I + 1)) < Lim) andalso (al_car(al_at(Imap, al_wrap((I + 1)))) =:= brk)),
            case (Op =:= brk) of
                true -> {values, true, St, "", true};
                false -> case ((Op =:= bl) andalso
                    is_list(xav_i1(Ins)) andalso
                    al_truthy(xav_a64_trap_lbl_p(xav_i1(Ins))) andalso
                    al_truthy(NextBrk)) of
                    true -> {values, true, St, "", true};
                    false -> {values, Ok, Nst, Msg} = xav_a64_gc_step_inst(Ins, St, MetaNgc, Sn, Ln, Lf, FnName, I),
                    case (not al_truthy(Ok)) of
                        true -> {values, nil, Nst, Msg, nil};
                        false -> xav_a64_gc_step_blk(Imap, al_wrap((I + 1)), Lim, Nst, MetaNgc, Sn, Ln, Lf, FnName)
                    end
                end
            end
    end.

%% Refine `st` on a `cbz`-taken / `cbnz`-fallthrough edge: GPR `r` is proven equal to `0` (fixnum 0 = tagged + pfix).
% local
% -spec xav_a64_gc_refine_zero(list(), integer()) -> list().
xav_a64_gc_refine_zero(St, R) ->
    case ((R < 0) orelse (R >= 31)) of
        true -> St;
        false ->
            xav_a64_gc_mk(
                al_at(St, 0),
                al_at(St, 1),
                al_at(St, 2),
                al_at(St, 3),
                xav_a64_gc_bset(al_at(St, 4), R, nil),
                xav_a64_gc_bset(al_at(St, 5), R, nil),
                xav_a64_gc_bset(al_at(St, 6), R, nil),
                al_at(St, 7),
                al_at(St, 8),
                al_put(al_at(St, 9), R, 0),
                al_at(St, 10),
                al_at(St, 11),
                al_at(St, 12),
                al_at(St, 13),
                xav_a64_gc_bset(al_at(St, 14), R, true),
                al_at(St, 15)
            )
    end.

%% Expand fixnum-proven bitmask `rm` across live exact register copies (`om[256+rd] == rs` implies `reg[rd] == reg[rs]`).
% local
% -spec xav_a64_gc_expand_copies(list(), xai_int_int_map(), integer(), integer()) -> integer().
xav_a64_gc_expand_copies(Ks, Om, Rm, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            case ((K >= 256) andalso (K < 287)) of
                true ->
                    Rd = al_wrap((K - 256)),
                    Rs = maps:get(K, Om, nil),
                    Bd = xav_bit(Rd),
                    Bs = xav_bit(Rs),
                    Hit = ((not ((Rm band Bd) =:= 0)) orelse (not ((Rm band Bs) =:= 0))),
                    xav_a64_gc_expand_copies(
                        al_cdr(Ks),
                        Om,
                        Rm,
                        case al_truthy(Hit) of
                            true -> (Acc bor (Bd bor Bs));
                            false -> Acc
                        end
                    );
                false -> xav_a64_gc_expand_copies(al_cdr(Ks), Om, Rm, Acc)
            end
    end.

%% Upgrade tagged stack slots aliased to a newly proven-fixnum register (`om[512+r] == off`) to slot kind `3` (`pfix`).
% local
% -spec xav_a64_gc_refine_fx_slots(list(), xai_int_int_map(), integer(), xai_int_int_map()) -> xai_int_int_map().
xav_a64_gc_refine_fx_slots(Ks, Om, Okm, Sl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Sl;
        false ->
            K = al_car(Ks),
            case ((K >= 512) andalso (K < 543) andalso (not ((Okm band xav_bit(al_wrap((K - 512)))) =:= 0))) of
                true ->
                    W = maps:get(K, Om, nil),
                    Sk = al_map_get_or(Sl, W, 2),
                    xav_a64_gc_refine_fx_slots(
                        al_cdr(Ks),
                        Om,
                        Okm,
                        case (Sk =:= 1) of
                            true -> al_put(Sl, W, 3);
                            false -> Sl
                        end
                    );
                false -> xav_a64_gc_refine_fx_slots(al_cdr(Ks), Om, Okm, Sl)
            end
    end.

%% Refine `st` on a fixnum-guard edge (every GPR in bitmask `rm`, its live reg copies, and aliased tagged stack slots).
% local
% -spec xav_a64_gc_refine_fx(list(), integer()) -> list().
xav_a64_gc_refine_fx(St, Rm) ->
    Om = al_at(St, 15),
    Ks = maps:keys(Om),
    Rm1 = xav_a64_gc_expand_copies(Ks, Om, Rm, Rm),
    Rm2 = xav_a64_gc_expand_copies(Ks, Om, Rm1, Rm1),
    Okm = (Rm2 band ((al_at(St, 6) bor 2080374784) bxor -1)),
    case (Okm =:= 0) of
        true -> St;
        false ->
            xav_a64_gc_mk(
                al_at(St, 0),
                al_at(St, 1),
                al_at(St, 2),
                al_at(St, 3),
                (al_at(St, 4) band (Okm bxor -1)),
                (al_at(St, 5) band (Okm bxor -1)),
                al_at(St, 6),
                al_at(St, 7),
                xav_a64_gc_refine_fx_slots(Ks, Om, Okm, al_at(St, 8)),
                al_at(St, 9),
                al_at(St, 10),
                al_at(St, 11),
                case (al_at(St, 13) >= 0) of
                    true -> al_at(St, 12);
                    false -> 0
                end,
                case (al_at(St, 13) >= 0) of
                    true -> al_at(St, 13);
                    false -> -2
                end,
                (al_at(St, 14) bor Okm),
                Om
            )
    end.

%% Enqueue successor edge `(tgt-blk . edge-st)` into worklist `(wl . in-map)`.
% local
% -spec xav_a64_gc_push(integer(), list(), list(), map()) -> {list(), map()}.
xav_a64_gc_push(Bi, St, Wl, InM) ->
    case (not maps:is_key(Bi, InM)) of
        true -> {values, al_cons(Bi, Wl), al_put(InM, Bi, St)};
        false ->
            Old = maps:get(Bi, InM, nil),
            Mrg = xav_a64_gc_merge(Old, St),
            case al_truthy(xav_a64_gc_st_eq_p(Old, Mrg)) of
                true -> {values, Wl, InM};
                false -> {values, al_cons(Bi, Wl), al_put(InM, Bi, Mrg)}
            end
    end.

%% Look up jump table `tlbl` in `jtbls` (`((jtbl-lbl . targets) ...)`), returning its target list or nil.
% local
% -spec xav_a64_gc_find_jtbl(list(), string()) -> list().
xav_a64_gc_find_jtbl(Jtbls, Tlbl) ->
    case (Jtbls =:= nil orelse Jtbls =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Jtbls)) andalso (al_car(al_car(Jtbls)) =:= Tlbl)) of
            true -> al_cdr(al_car(Jtbls));
            false -> xav_a64_gc_find_jtbl(al_cdr(Jtbls), Tlbl)
        end
    end.

%% Enqueue all local jump-table target blocks of `jtbls` (`((jtbl-lbl . targets) ...)`) from `st`.
% local
% -spec xav_a64_gc_push_jtbls(list(), list(), xai_str_int_map(), list(), map()) -> {list(), map()}.
xav_a64_gc_push_jtbls(Jtbls, St, L2b, Wl, InM) ->
    case (Jtbls =:= nil orelse Jtbls =:= []) of
        true -> {values, Wl, InM};
        false ->
            Ent = al_car(Jtbls),
            case ((is_list(Ent) andalso Ent =/= []) andalso al_pairp(al_cdr(Ent))) of
                true ->
                    {values, W1, M1} = xav_a64_gc_push_lbls(al_cdr(Ent), St, L2b, Wl, InM),
                    xav_a64_gc_push_jtbls(al_cdr(Jtbls), St, L2b, W1, M1);
                false -> xav_a64_gc_push_jtbls(al_cdr(Jtbls), St, L2b, Wl, InM)
            end
    end.

%% Enqueue each label in `lbls` present in `l2b`.
% local
% -spec xav_a64_gc_push_lbls(list(), list(), xai_str_int_map(), list(), map()) -> {list(), map()}.
xav_a64_gc_push_lbls(Lbls, St, L2b, Wl, InM) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> {values, Wl, InM};
        false ->
            Bi = al_map_get_or(L2b, xav_lbl_key(al_car(Lbls)), -1),
            case (Bi >= 0) of
                true ->
                    {values, W1, M1} = xav_a64_gc_push(Bi, St, Wl, InM),
                    xav_a64_gc_push_lbls(al_cdr(Lbls), St, L2b, W1, M1);
                false -> xav_a64_gc_push_lbls(al_cdr(Lbls), St, L2b, Wl, InM)
            end
    end.

%% Refine `st1` on a `cbz`-taken / `cbnz`-fallthrough edge for register `br` (zero + GPR/stack-slot tag-test).
% local
% -spec xav_a64_gc_refine_cbz(list(), any(), integer(), integer()) -> list().
xav_a64_gc_refine_cbz(St1, Br, Cfxm, Cinv) ->
    case (not al_truthy(fixnump(Br))) of
        true -> St1;
        false ->
            S0 = xav_a64_gc_refine_zero(St1, Br),
            Tfm = case ((Cinv >= 0) andalso (Br =:= Cinv) andalso (not (Cfxm =:= 0))) of
                true -> Cfxm;
                false -> case ((Br >= 0) andalso (Br < 31)) of
                    true -> al_map_get_or(al_at(St1, 15), al_wrap((700 + Br)), 0);
                    false -> 0
                end
            end,
            S1 = case (not (Tfm =:= 0)) of
                true -> xav_a64_gc_refine_fx(S0, Tfm);
                false -> S0
            end,
            case ((Br >= 0) andalso (Br < 31) andalso maps:is_key(al_wrap((800 + Br)), al_at(S1, 15))) of
                true -> xav_a64_gc_refine_slot_pfix(S1, maps:get(al_wrap((800 + Br)), al_at(S1, 15), nil));
                false -> S1
            end
    end.

%% Worklist CFG fixpoint for AArch64 GC-root value-kind R1-R4 verification on one function.
% local
% -spec xav_a64_gc_wl(list(), map(), list(), list(), xai_str_int_map(), list(), integer(), xai_str_set(), xai_str_set(), xai_str_int_map(), string(), integer(), integer()) -> {boolean(), string()}.
xav_a64_gc_wl(Wl, InM, Bmap, Imap, L2b, Jtbls, MetaNgc, Sn, Ln, Lf, FnName, Steps, Lim) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> {values, true, "OK"};
        false -> case (Steps >= Lim) of
            true -> {values, nil, (FnName ++ ": AArch64 R1-R4 GC-root verifier worklist limit exceeded")};
            false -> Bi = al_car(Wl),
            Rest = al_cdr(Wl),
            St = maps:get(Bi, InM, nil),
            Br = al_at(Bmap, Bi),
            S = al_car(Br),
            E = al_cdr(Br),
            LastI = al_wrap((E - 1)),
            LastIns = case (LastI >= S) of
                true -> al_at(Imap, LastI);
                false -> nil
            end,
            Top = case (is_list(LastIns) andalso LastIns =/= []) of
                true -> al_car(LastIns);
                false -> nil
            end,
            IsTerm = case Top of
                AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= bcond; AlCase_1 =:= cbz; AlCase_1 =:= cbnz; AlCase_1 =:= tbz; AlCase_1 =:= tbnz; AlCase_1 =:= ret; AlCase_1 =:= br; AlCase_1 =:= brk -> true;
                _ -> nil
            end,
            BodyEnd = case al_truthy(IsTerm) of
                true -> LastI;
                false -> E
            end,
            {values, Ok, St1, Msg, Dead} = xav_a64_gc_step_blk(Imap, S, BodyEnd, St, MetaNgc, Sn, Ln, Lf, FnName),
            case (not al_truthy(Ok)) of
                true -> {values, nil, Msg};
                false -> case al_truthy(Dead) of
                    true -> xav_a64_gc_wl(
                        Rest,
                        InM,
                        Bmap,
                        Imap,
                        L2b,
                        Jtbls,
                        MetaNgc,
                        Sn,
                        Ln,
                        Lf,
                        FnName,
                        al_wrap((Steps + 1)),
                        Lim
                    );
                    false -> case (not al_truthy(IsTerm)) of
                        true -> case (al_wrap((Bi + 1)) < al_len(Bmap)) of
                            true ->
                                {values, W1, M1} = xav_a64_gc_push(al_wrap((Bi + 1)), St1, Rest, InM),
                                xav_a64_gc_wl(
                                    W1,
                                    M1,
                                    Bmap,
                                    Imap,
                                    L2b,
                                    Jtbls,
                                    MetaNgc,
                                    Sn,
                                    Ln,
                                    Lf,
                                    FnName,
                                    al_wrap((Steps + 1)),
                                    Lim
                                );
                            false ->
                                xav_a64_gc_wl(
                                    Rest,
                                    InM,
                                    Bmap,
                                    Imap,
                                    L2b,
                                    Jtbls,
                                    MetaNgc,
                                    Sn,
                                    Ln,
                                    Lf,
                                    FnName,
                                    al_wrap((Steps + 1)),
                                    Lim
                                )
                        end;
                        false -> case ((Top =:= ret) orelse (Top =:= brk)) of
                            true -> xav_a64_gc_wl(
                                Rest,
                                InM,
                                Bmap,
                                Imap,
                                L2b,
                                Jtbls,
                                MetaNgc,
                                Sn,
                                Ln,
                                Lf,
                                FnName,
                                al_wrap((Steps + 1)),
                                Lim
                            );
                            false -> case (Top =:= br) of
                                true -> {values, IsJt, Tlbl, _Jr} = xav_a64_match_jtbl_br(Imap, S, LastI, xav_i1(LastIns)),
                                Tgts = case (al_truthy(IsJt) andalso is_list(Tlbl)) of
                                    true -> xav_a64_gc_find_jtbl(Jtbls, Tlbl);
                                    false -> nil
                                end,
                                {values, W1_1, M1_1} = case (is_list(Tgts) andalso Tgts =/= []) of
                                    true -> xav_a64_gc_push_lbls(Tgts, St1, L2b, Rest, InM);
                                    false -> xav_a64_gc_push_jtbls(Jtbls, St1, L2b, Rest, InM)
                                end,
                                xav_a64_gc_wl(
                                    W1_1,
                                    M1_1,
                                    Bmap,
                                    Imap,
                                    L2b,
                                    Jtbls,
                                    MetaNgc,
                                    Sn,
                                    Ln,
                                    Lf,
                                    FnName,
                                    al_wrap((Steps + 1)),
                                    Lim
                                );
                                false -> case (Top =:= b) of
                                    true -> Ti = al_map_get_or(L2b, xav_lbl_key(xav_i1(LastIns)), -1),
                                    case (Ti >= 0) of
                                        true ->
                                            {values, W1_2, M1_2} = xav_a64_gc_push(Ti, St1, Rest, InM),
                                            xav_a64_gc_wl(
                                                W1_2,
                                                M1_2,
                                                Bmap,
                                                Imap,
                                                L2b,
                                                Jtbls,
                                                MetaNgc,
                                                Sn,
                                                Ln,
                                                Lf,
                                                FnName,
                                                al_wrap((Steps + 1)),
                                                Lim
                                            );
                                        false ->
                                            xav_a64_gc_wl(
                                                Rest,
                                                InM,
                                                Bmap,
                                                Imap,
                                                L2b,
                                                Jtbls,
                                                MetaNgc,
                                                Sn,
                                                Ln,
                                                Lf,
                                                FnName,
                                                al_wrap((Steps + 1)),
                                                Lim
                                            )
                                    end;
                                    false -> Tgt = case ((Top =:= tbz) orelse (Top =:= tbnz)) of
                                        true -> xav_i3(LastIns);
                                        false -> xav_i2(LastIns)
                                    end,
                                    Ti_1 = al_map_get_or(L2b, xav_lbl_key(Tgt), -1),
                                    Cfxm = al_at(St1, 12),
                                    Cinv = al_at(St1, 13),
                                    Cc = case (Top =:= bcond) of
                                        true -> xav_i1(LastIns);
                                        false -> ""
                                    end,
                                    EqP = ((Cc =:= "eq") orelse (Cc =:= "e")),
                                    NeP = (Cc =:= "ne"),
                                    CcEv = case ((Top =:= bcond) andalso (Cinv =< -4) andalso (Cinv >= -19) andalso (not (Cfxm =:= 0))) of
                                        true -> xav_a64_nzcv_cc_eval(Cc, al_wrap((-4 - Cinv)));
                                        false -> -1
                                    end,
                                    StT = xav_a64_gc_bcond_slot_pfix(
                                        xav_a64_gc_fxv_bcond(
                                            case ((Top =:= bcond) andalso al_truthy(EqP) andalso (Cinv =:= -1) andalso (not (Cfxm =:= 0))) of
                                                true -> xav_a64_gc_refine_fx(St1, Cfxm);
                                                false -> case (CcEv =:= 0) of
                                                    true -> xav_a64_gc_refine_fx(St1, Cfxm);
                                                    false -> case (Top =:= cbz) of
                                                        true -> xav_a64_gc_refine_cbz(St1, xav_i1(LastIns), Cfxm, Cinv);
                                                        false -> case ((Top =:= cbnz) andalso
                                                            al_truthy(fixnump(xav_i1(LastIns))) andalso
                                                            (xav_i1(LastIns) >= 0) andalso
                                                            (xav_i1(LastIns) < 31) andalso
                                                            maps:is_key(al_wrap((750 + xav_i1(LastIns))), al_at(St1, 15))) of
                                                            true -> xav_a64_gc_refine_fx(St1, maps:get(al_wrap((750 + xav_i1(LastIns))), al_at(St1, 15), nil));
                                                            false -> St1
                                                        end
                                                    end
                                                end
                                            end,
                                            Cc,
                                            true
                                        ),
                                        Top,
                                        EqP
                                    ),
                                    StF = xav_a64_gc_bcond_slot_pfix(
                                        xav_a64_gc_fxv_bcond(
                                            case ((Top =:= bcond) andalso al_truthy(NeP) andalso (Cinv =:= -1) andalso (not (Cfxm =:= 0))) of
                                                true -> xav_a64_gc_refine_fx(St1, Cfxm);
                                                false -> case (CcEv =:= 1) of
                                                    true -> xav_a64_gc_refine_fx(St1, Cfxm);
                                                    false -> case (Top =:= cbnz) of
                                                        true -> xav_a64_gc_refine_cbz(St1, xav_i1(LastIns), Cfxm, Cinv);
                                                        false -> case ((Top =:= cbz) andalso
                                                            al_truthy(fixnump(xav_i1(LastIns))) andalso
                                                            (xav_i1(LastIns) >= 0) andalso
                                                            (xav_i1(LastIns) < 31) andalso
                                                            maps:is_key(al_wrap((750 + xav_i1(LastIns))), al_at(St1, 15))) of
                                                            true -> xav_a64_gc_refine_fx(St1, maps:get(al_wrap((750 + xav_i1(LastIns))), al_at(St1, 15), nil));
                                                            false -> St1
                                                        end
                                                    end
                                                end
                                            end,
                                            Cc,
                                            nil
                                        ),
                                        Top,
                                        NeP
                                    ),
                                    {values, W1_3, M1_3} = case (Ti_1 >= 0) of
                                        true -> xav_a64_gc_push(Ti_1, StT, Rest, InM);
                                        false -> {values, Rest, InM}
                                    end,
                                    {values, W2, M2} = case (al_wrap((Bi + 1)) < al_len(Bmap)) of
                                        true -> xav_a64_gc_push(al_wrap((Bi + 1)), StF, W1_3, M1_3);
                                        false -> {values, W1_3, M1_3}
                                    end,
                                    xav_a64_gc_wl(
                                        W2,
                                        M2,
                                        Bmap,
                                        Imap,
                                        L2b,
                                        Jtbls,
                                        MetaNgc,
                                        Sn,
                                        Ln,
                                        Lf,
                                        FnName,
                                        al_wrap((Steps + 1)),
                                        Lim
                                    )
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Verify R1-R4 GC-root value-kind invariants on one AArch64 MIR function entry `fent`.
% local
% -spec xav_a64_gc_verify_fn(list(), any(), any(), xai_str_set(), xai_str_set(), xai_str_int_map()) -> {boolean(), string()}.
xav_a64_gc_verify_fn(Fent, Lmod, Cfg, Sn, Ln, Lf) ->
    FnName = al_nth(0, Fent),
    MetaNgc = al_nth(1, Fent),
    Insts = al_nth(4, Fent),
    Jtbls = case (xav_list_len(Fent) >= 6) of
        true -> al_nth(5, Fent);
        false -> nil
    end,
    Imap = case (is_list(Cfg) andalso Cfg =/= []) of
        true -> al_nth(0, Cfg);
        false -> al_apply(vec, Insts)
    end,
    Ix = case (is_list(Cfg) andalso Cfg =/= []) of
        true -> nil;
        false -> xav_a64_index_loop(Insts, 0, 0, 0, nil, nil, #{}, #{})
    end,
    Bmap = case (is_list(Cfg) andalso Cfg =/= []) of
        true -> al_nth(1, Cfg);
        false -> al_apply(vec, al_nth(0, Ix))
    end,
    L2b = case (is_list(Cfg) andalso Cfg =/= []) of
        true -> al_nth(3, Cfg);
        false -> al_nth(1, Ix)
    end,
    Nb = al_len(Bmap),
    {values, Epfix, Expfix} = xav_a64_gc_entry_pfix(Fent, Lmod),
    xav_a64_gc_wl(
        [0],
        al_put(#{}, 0, xav_a64_gc_entry_st(Epfix, Expfix)),
        Bmap,
        Imap,
        L2b,
        Jtbls,
        MetaNgc,
        Sn,
        Ln,
        Lf,
        FnName,
        0,
        al_wrap((256 + al_wrap((Nb * 32))))
    ).

%% Verify R1-R4 GC-root value-kind invariants across all AArch64 MIR functions in `mir-fns`.
% -spec xav_a64_gc_r14_verify_mod(list(), any(), map(), xai_str_set()) -> {boolean(), string()}.
xav_a64_gc_r14_verify_mod(MirFns, Lmod, Cfgm, StrictNoalloc) ->
    Ln = xav_a64_gc_local_nogc(MirFns, Cfgm, StrictNoalloc),
    Lf = xav_a64_gc_add_fixvecs(MirFns, Lmod, xav_a64_gc_local_fixret(MirFns, Lmod)),
    xav_a64_gc_verify_mod_loop(MirFns, Lmod, Cfgm, StrictNoalloc, Ln, Lf).

%% Loop verifying every function in `fents` under `xav-a64-gc-verify-fn`.
% local
% -spec xav_a64_gc_verify_mod_loop(list(), any(), map(), xai_str_set(), xai_str_set(), xai_str_int_map()) -> {boolean(), string()}.
xav_a64_gc_verify_mod_loop(Fents, Lmod, Cfgm, Sn, Ln, Lf) ->
    case (Fents =:= nil orelse Fents =:= []) of
        true -> {values, true, "OK"};
        false ->
            Fe = al_car(Fents),
            Nm = case ((is_list(Fe) andalso Fe =/= []) andalso is_list(al_nth(0, Fe))) of
                true -> al_nth(0, Fe);
                false -> ""
            end,
            {values, Ok, Msg} = xav_a64_gc_verify_fn(Fe, Lmod, al_map_get_or(Cfgm, Nm, nil), Sn, Ln, Lf),
            case (not al_truthy(Ok)) of
                true -> {values, nil, Msg};
                false -> xav_a64_gc_verify_mod_loop(al_cdr(Fents), Lmod, Cfgm, Sn, Ln, Lf)
            end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->
    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);
al_map_fold(_, _, _) -> erlang:error(badarg).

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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

