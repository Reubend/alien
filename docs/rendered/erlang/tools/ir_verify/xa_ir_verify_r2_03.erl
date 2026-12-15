% [Alien pure view (erlang) | 49 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xav_nilsm_p/2, xav_nilm_put/3, xav_nilsm_put/3, xav_nilsm_clr_range/3, xav_nilsm_clr_slots/2, xav_nfx_clr_mask/2, xav_nfx_merge/2, xav_nilm_step_pop/5, xav_amir_step_nilm/4, xav_amir_fixed_adr_mask/1, xav_amir_nfx_ptr_p/3, xav_amir_adr_store_range/3, xav_amir_adr_store_range_all/3, xav_amir_vk_partial_mr/11, xav_amir_rmw_rslots/9, xav_amir_vk_lea_borrowed_r12/7, xav_air_mir_pos_nilm/0, xav_air_neg_nilm_cases/0, xav_air_neg_nilm_expected/0]).

%% Helper for AIR negative MIR cases: wraps insts in (xa-air-mir-dump "neg" nil nil ((fn-lbl meta-ngc 80 t insts)))
% @macro
xav_amir_neg(Name, FnLbl, MetaNgc, Noguard, Insts) ->
    [cons, Name, [list, [quote, 'xa-air-mir-dump'], "neg", nil, nil, [list, [list, FnLbl, MetaNgc, 80, Noguard, ([list] ++ Insts)]]]].

%% Packed slot-13 (`cd`, 56 unsigned bits) R2-03 field accessors, kept outside `fpm` so empty-`fpm` fast paths survive.
%% Layout: bits 0..15 dead, 16..19 mv, 20 clob-spill, 21..36 adr (ex-k56), 37..52 ptr60 (ex-k60), 53..55 k57/k58/k59.
% @macro
xav_cd_adr(Cd) ->
    [fxand, [fxshr, Cd, 21], 65535].

%% Known non-nil non-fixnum GPR mask (ex-fpm key 60, bits 37..52) of packed state slot-13 word `cd`.
% @macro
xav_cd_ptr60(Cd) ->
    [fxand, [fxshr, Cd, 37], 65535].

%% Sticky XMM address-taint bit (ex-fpm key 57, bit 53) of packed state slot-13 word `cd`.
% @macro
xav_cd_k57_p(Cd) ->
    ['not', ['fx=', [fxand, Cd, 9007199254740992], 0]].

%% Sticky profiling-counter address-taint bit (ex-fpm key 58, bit 54) of packed state slot-13 word `cd`.
% @macro
xav_cd_k58_p(Cd) ->
    ['not', ['fx=', [fxand, Cd, 18014398509481984], 0]].

%% Sticky writable-TC-word address-taint bit (ex-fpm key 59, bit 55) of packed state slot-13 word `cd`.
% @macro
xav_cd_k59_p(Cd) ->
    ['not', ['fx=', [fxand, Cd, 36028797018963968], 0]].

%% Function-constant flag (bit 56) enabling `ptr60` / `'nfx-nil` refinement only when the function can consume it.
% @macro
xav_cd_np60_p(Cd) ->
    ['not', ['fx=', [fxand, Cd, 72057594037927936], 0]].

%% Clear GPR bits `mask` from the `adr` lane (bits 21..36) of packed slot-13 word `cd`.
% @macro
xav_cd_clr_adr(Cd, Mask) ->
    [fxand, Cd, [fxxor, [fxshl, Mask, 21], -1]].

%% Clear GPR bits `mask` from the `ptr60` lane (bits 37..52) of packed slot-13 word `cd`.
% @macro
xav_cd_clr_ptr60(Cd, Mask) ->
    [fxand, Cd, [fxxor, [fxshl, Mask, 37], -1]].

%% True when GPR `r` is proven on every path to hold the exact 64-bit constant 7 (`nil` / raw integer 7, never a heap
%% pointer), stored in bits 16..31 of slot-9 `nfx` (joined by `fxand` at CFG merges).
% @macro
xav_nilm_p(Nfx, R) ->
    ['not', ['fx=', [fxand, [fxshr, Nfx, 16], ['xav-bitm', R]], 0]].

%% Packed slot-9 (`nfx`) bit for aligned frame slot `roff` in `[-232..-16]` (slots 0..27 in bits 32..59), else 0.
% local
% -spec xav_nilsm_bit(integer()) -> integer().
xav_nilsm_bit(Roff) ->
    case (((Roff band 7) =:= 0) andalso (Roff =< -16) andalso (Roff >= -232)) of
        true -> al_wrap((1 bsl (al_wrap((32 + (al_wrap((-16 - Roff)) bsr 3))) band 63)));
        false -> 0
    end.

%% True when aligned frame slot `[rbp + roff]` is proven on every path to hold exact constant 7 (`nilsm` bits 32..59).
% -spec xav_nilsm_p(integer(), integer()) -> boolean().
xav_nilsm_p(Nfx, Roff) ->
    B = xav_nilsm_bit(Roff),
    ((not (B =:= 0)) andalso (not ((Nfx band B) =:= 0))).

%% Set or clear GPR `r`'s MUST-constant-7 bit (bits 16..31) in `nfx`, never marking rsp (4) or rbp (5).
% -spec xav_nilm_put(integer(), integer(), boolean()) -> integer().
xav_nilm_put(Nfx, R, Flag) ->
    B = al_wrap((xav_bitm(R) bsl 16)),
    case (al_truthy(Flag) andalso (not (R =:= 4)) andalso (not (R =:= 5))) of
        true -> (Nfx bor B);
        false -> (Nfx band (B bxor -1))
    end.

%% Set or clear aligned frame slot `roff`'s MUST-constant-7 bit (bits 32..59) in `nfx`.
% -spec xav_nilsm_put(integer(), integer(), boolean()) -> integer().
xav_nilsm_put(Nfx, Roff, Flag) ->
    B = xav_nilsm_bit(Roff),
    case (B =:= 0) of
        true -> Nfx;
        false -> case al_truthy(Flag) of
            true -> (Nfx bor B);
            false -> (Nfx band (B bxor -1))
        end
    end.

%% Tail-recursive loop clearing `nilsm` bits for aligned frame slots `o` in `[o, hi)` up to `-16`.
% local
% -spec xav_nilsm_clr_range_loop(integer(), integer(), integer()) -> integer().
xav_nilsm_clr_range_loop(Nfx, O, Hi) ->
    case ((O >= Hi) orelse (O > -16)) of
        true -> Nfx;
        false -> xav_nilsm_clr_range_loop((Nfx band (xav_nilsm_bit(O) bxor -1)), al_wrap((O + 8)), Hi)
    end.

%% Clear every `nilsm` bit whose 8-byte frame slot `[off, off+8)` overlaps `[lo, hi)`.
% -spec xav_nilsm_clr_range(integer(), integer(), integer()) -> integer().
xav_nilsm_clr_range(Nfx, Lo, Hi) ->
    case (((Nfx bsr 32) =:= 0) orelse (Lo >= Hi) orelse (Lo >= -8) orelse (Hi =< -232)) of
        true -> Nfx;
        false ->
            O0 = xav_align_down_8(Lo),
            xav_nilsm_clr_range_loop(
                Nfx,
                case (O0 < -232) of
                    true -> -232;
                    false -> O0
                end,
                Hi
            )
    end.

%% Clear `nilsm` bits for each rbp-relative offset in `slots` (used when a fixnum-guard refines a frame slot to `'fx`).
% -spec xav_nilsm_clr_slots(xai_int_list(), integer()) -> integer().
xav_nilsm_clr_slots(Slots, Nfx) ->
    case ((Slots =:= nil orelse Slots =:= []) orelse ((Nfx bsr 32) =:= 0)) of
        true -> Nfx;
        false -> xav_nilsm_clr_slots(al_cdr(Slots), xav_nilsm_put(Nfx, al_car(Slots), nil))
    end.

%% Clear both MAY-`nfx` (bits 0..15) and MUST-`nilm` (bits 16..31) for GPR mask `m`, preserving frame `nilsm` (bits 32..59).
% -spec xav_nfx_clr_mask(integer(), integer()) -> integer().
xav_nfx_clr_mask(Nfx, M) ->
    M16 = (M band 65535),
    (Nfx band ((M16 bor al_wrap((M16 bsl 16))) bxor -1)).

%% Join two packed slot-9 `nfx` words at a CFG merge: MAY `nfx` (0..15) unites (`fxor`), MUST `nilm`/`nilsm` (16..59) intersects (`fxand`).
% -spec xav_nfx_merge(integer(), integer()) -> integer().
xav_nfx_merge(A, B) ->
    (((A band 65535) bor (B band 65535)) bor ((A band B) band -65536)).

%% Update packed slot-9 `nfx` across `pop r` (19): copies `nilsm[poff]` into `nilm[r]` and clears `nilsm[poff]` (or all `nilsm` on `pop rbp`).
% -spec xav_nilm_step_pop(integer(), integer(), boolean(), integer(), any()) -> integer().
xav_nilm_step_pop(Nfx, R, Framed, Poff, Rtag) ->
    N0 = xav_nfx_put(
        Nfx,
        R,
        case al_truthy(Framed) of
            true ->
                ((not (R =:= 5)) andalso (Poff =< -16) andalso ((Rtag =:= nfx) orelse (Rtag =:= 'nfx-nil')));
            false -> nil
        end
    ),
    case (R =:= 5) of
        true -> (N0 band 4294967295);
        false ->
            xav_nilsm_put(
                xav_nilm_put(
                    N0,
                    R,
                    case al_truthy(Framed) of
                        true ->
                            case (Poff =< -16) of true -> xav_nilsm_p(Nfx, Poff); false -> nil end;
                        false -> nil
                    end
                ),
                Poff,
                nil
            )
    end.

%% Update MUST-constant-7 (`nilm` 16..31, `nilsm` 32..59) in slot-9 `nfx` across one non-call MIR instruction.
%% Fails closed: every GPR write in `wmask` clears `nilm`, every unmodeled/raw-base/SIB/rep store clears `nilsm`, and
%% only exact immediate-7 writes (`mov r, 7`, `mov qword [rbp+off], 7`) seed new bits.
% -spec xav_amir_step_nilm(list(), xai_amir_st(), integer(), integer()) -> integer().
xav_amir_step_nilm(Ins, St, Wmask, Nfx0) ->
    Op = al_car(Ins),
    Old = al_at(St, 9),
    case (((Old bsr 16) =:= 0) andalso
        (not ((Op =:= 4) andalso (xav_i2(Ins) =:= 7))) andalso
        (not ((Op =:= 142) andalso (xav_i3(Ins) =:= 7)))) of
        true -> (Nfx0 band 65535);
        false ->
            Rsp = al_at(St, 0),
            Framed = xav_flag_pm(al_at(St, 2), 1),
            Fpm = al_at(St, 10),
            Base = ((Nfx0 band 65535) bor (Old band ((65535 bor al_wrap(((Wmask band 65535) bsl 16))) bxor -1))),
            case Op of
                4 -> case (xav_i2(Ins) =:= 7) of
                    true -> xav_nilm_put(Base, xav_i1(Ins), true);
                    false -> Base
                end;
                1 -> xav_nilm_put(Base, xav_i1(Ins), xav_nilm_p(Old, xav_i2(Ins)));
                2 -> Be = xav_fp_base_ea(xav_i2(Ins), Rsp, Framed, Fpm),
                case (al_truthy(Framed) andalso is_number(Be)) of
                    true -> xav_nilm_put(Base, xav_i1(Ins), xav_nilsm_p(Old, al_wrap((al_wrap((Be + xav_i3(Ins))) + 8))));
                    false -> Base
                end;
                AlCase_1 when AlCase_1 =:= 3; AlCase_1 =:= 142 -> Be_1 = xav_fp_base_ea(xav_i1(Ins), Rsp, Framed, Fpm),
                case ((Be_1 =:= raw) orelse
                    ((not al_truthy(Framed)) andalso (not (Be_1 =:= nil orelse Be_1 =:= [])))) of
                    true -> (Base band 4294967295);
                    false -> case (al_truthy(Framed) andalso is_number(Be_1)) of
                        true -> Roff = al_wrap((al_wrap((Be_1 + xav_i2(Ins))) + 8)),
                        case (not (xav_nilsm_bit(Roff) =:= 0)) of
                            true ->
                                xav_nilsm_put(
                                    Base,
                                    Roff,
                                    case (Op =:= 142) of
                                        true -> (xav_i3(Ins) =:= 7);
                                        false -> xav_nilm_p(Old, xav_i3(Ins))
                                    end
                                );
                            false -> xav_nilsm_clr_range(Base, Roff, al_wrap((Roff + 8)))
                        end;
                        false -> Base
                    end
                end;
                76 -> xav_nilm_put(
                    Base,
                    xav_i2(Ins),
                    case al_truthy(xav_nilm_p(Old, xav_i2(Ins))) of
                        true ->
                            xav_nilm_p(Old, xav_i3(Ins));
                        false -> nil
                    end
                );
                AlCase_2 when AlCase_2 =:= 11; AlCase_2 =:= 12; AlCase_2 =:= 32; AlCase_2 =:= 33 -> case (xav_i2(Ins) =:= 0) of
                    true -> xav_nilm_put(Base, xav_i1(Ins), xav_nilm_p(Old, xav_i1(Ins)));
                    false -> Base
                end;
                AlCase_3 when AlCase_3 =:= 34; AlCase_3 =:= 35; AlCase_3 =:= 36 -> case (case (Op =:= 34) of
                    true -> (xav_i2(Ins) band 63);
                    false -> xav_i2(Ins)
                end =:= 0) of
                    true -> xav_nilm_put(Base, xav_i1(Ins), xav_nilm_p(Old, xav_i1(Ins)));
                    false -> Base
                end;
                14 -> case (xav_i3(Ins) =:= 0) of
                    true -> xav_nilm_put(Base, xav_i1(Ins), xav_nilm_p(Old, xav_i2(Ins)));
                    false -> Base
                end;
                AlCase_4 when AlCase_4 =:= 63; AlCase_4 =:= 64 -> (Base band 4294967295);
                _ -> {values, Mkind, Mb, Md, Mw} = xav_amir_mem_info(Ins),
                case (Mkind =:= 7) of
                    true -> (Base band 4294967295);
                    false -> case ((Mkind =:= 4) orelse (Mkind =:= 5)) of
                        true -> Be_2 = xav_fp_base_ea(Mb, Rsp, Framed, Fpm),
                        case ((Be_2 =:= raw) orelse
                            ((not al_truthy(Framed)) andalso (not (Be_2 =:= nil orelse Be_2 =:= [])))) of
                            true -> (Base band 4294967295);
                            false -> case (al_truthy(Framed) andalso is_number(Be_2)) of
                                true -> Roff_1 = al_wrap((al_wrap((Be_2 + Md)) + 8)),
                                xav_nilsm_clr_range(Base, Roff_1, al_wrap((Roff_1 + Mw)));
                                false -> Base
                            end
                        end;
                        false -> Base
                    end
                end
            end
    end.

%% Bitmask of always-address registers: rsp(16) + rbp(32) = 48, plus r12(4096) when not saved in a no-heap-regs frame
%% (`fpm` key 39 bit 0) and r13(8192) when not saved (`fpm` key 39 bit 1). Saving r12/r13 seeds their bit into `cd.adr`
%% so they stay tracked as addresses until overwritten with a non-address, and monotone joins preserve one-arm paths.
% -spec xav_amir_fixed_adr_mask(xai_fp_map()) -> integer().
xav_amir_fixed_adr_mask(Fpm) ->
    case al_truthy(xav_fpm_bare_p(Fpm)) of
        true -> 12336;
        false ->
            Nhr = al_map_get_or(Fpm, 39, 0),
            (48 bor (case ((Nhr band 1) =:= 0) of
    true -> 4096;
    false -> 0
end bor case ((Nhr band 2) =:= 0) of
    true -> 8192;
    false -> 0
end))
    end.

%% True when GPR `r` carries R2-03 address provenance (rsp/rbp or unborrowed r12/r13, `cd.adr`, frame/TC/code-label in
%% `fpm`, fresh allocation pointer in `amask`, or untagged heap pointer in `aux >> 32`), so shifts/masks/multiplies never re-tag it.
% local
% -spec xav_amir_adr_reg_p(integer(), integer(), integer(), xai_fp_map(), integer()) -> boolean().
xav_amir_adr_reg_p(R, Amask, Aux, Fpm, Cd) ->
    B = xav_bitm(R),
    case al_truthy(xav_fpm_bare_p(Fpm)) of
        true -> (not (((12336 bor (Amask bor (((Aux bsr 32) band 65535) bor xav_cd_adr(Cd)))) band B) =:= 0));
        false ->
            ((not (((xav_amir_fixed_adr_mask(Fpm) bor (Amask bor (((Aux bsr 32) band 65535) bor xav_cd_adr(Cd)))) band B) =:= 0)) orelse
                maps:is_key(R, Fpm) orelse
                maps:is_key(al_wrap((R + 16)), Fpm) orelse
                (not (((al_map_get_or(Fpm, 36, 0) bor al_map_get_or(Fpm, 37, 0)) band B) =:= 0)))
    end.

%% Check whether any GPR bit in `mask` (from `r` up) has a frame (`r`) or thread-context (`r+16`) provenance entry in `fpm`.
% local
% -spec xav_amir_adr_fpm_any_p(integer(), xai_fp_map(), integer()) -> boolean().
xav_amir_adr_fpm_any_p(Mask, Fpm, R) ->
    case ((R >= 16) orelse (Mask =:= 0)) of
        true -> nil;
        false -> case ((not ((Mask band xav_bitm(R)) =:= 0)) andalso
            (maps:is_key(R, Fpm) orelse maps:is_key(al_wrap((R + 16)), Fpm))) of
            true -> true;
            false -> xav_amir_adr_fpm_any_p(Mask, Fpm, al_wrap((R + 1)))
        end
    end.

%% True when any GPR whose bit is set in `mask` carries R2-03 address provenance (`xav-amir-adr-reg-p`), checking bitmasks in O(1) first.
% local
% -spec xav_amir_adr_any_p(integer(), integer(), integer(), xai_fp_map(), integer(), integer()) -> boolean().
xav_amir_adr_any_p(Mask, Amask, Aux, Fpm, Cd, R) ->
    case (Mask =:= 0) of
        true -> nil;
        false ->
            EmptyP = xav_fpm_bare_p(Fpm),
            FastMask = (case al_truthy(EmptyP) of
    true -> 12336;
    false -> xav_amir_fixed_adr_mask(Fpm)
end bor (Amask bor (((Aux bsr 32) band 65535) bor (xav_cd_adr(Cd) bor case al_truthy(EmptyP) of
    true -> 0;
    false -> (al_map_get_or(Fpm, 36, 0) bor al_map_get_or(Fpm, 37, 0))
end)))),
            case (not ((Mask band FastMask) =:= 0)) of
                true -> true;
                false -> case al_truthy(EmptyP) of
                    true -> nil;
                    false -> xav_amir_adr_fpm_any_p(Mask, Fpm, R)
                end
            end
    end.

%% True when GPR `r` may hold a known non-nil non-fixnum (heap/static pointer, symbol, or bigint; `cd.ptr60`),
%% as opposed to nil (7), whose bitwise AND with a tag-clearing mask is fixnum 0.
% -spec xav_amir_nfx_ptr_p(integer(), integer(), integer()) -> boolean().
xav_amir_nfx_ptr_p(Nfx, Cd, R) ->
    (not (((Nfx band xav_cd_ptr60(Cd)) band xav_bitm(R)) =:= 0)).

%% True when an aligned word in `[o, end)` is a frame header word, an `'adr`/`'clob` spill or a known-pointer `'nfx` slot.
% local
% -spec xav_amir_adr_xmm_words_p(integer(), integer(), xai_rslots_map()) -> boolean().
xav_amir_adr_xmm_words_p(O, End, Rslots) ->
    case (O >= End) of
        true -> nil;
        false -> case (((O >= -8) andalso (O < 16)) orelse
            al_truthy(begin
                Rt = xav_rs_get(Rslots, O),
                ((Rt =:= adr) orelse (Rt =:= clob) orelse (Rt =:= nfx))
            end)) of
            true -> true;
            false -> xav_amir_adr_xmm_words_p(al_wrap((O + 8)), End, Rslots)
        end
    end.

%% True when an XMM/YMM load of `w` bytes at `[base + off]` with pre-computed frame base `be` may load an address into XMM.
% local
% -spec xav_amir_adr_xmm_ld_be_p(any(), integer(), integer(), boolean(), xai_rslots_map()) -> boolean().
xav_amir_adr_xmm_ld_be_p(Be, Off, W, Framed, Rslots) ->
    case (not (Be =:= nil orelse Be =:= [])) of
        true ->
            case (Be =:= raw) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not al_truthy(Framed)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            begin
                                Roff = al_wrap((al_wrap((Be + Off)) + 8)),
                                case (not ((Roff band 7) =:= 0)) of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        xav_amir_adr_xmm_words_p(Roff, al_wrap((Roff + W)), Rslots)
                                end
                            end
                    end
            end;
        false -> nil
    end.

%% Mark every frame word an XMM store overlaps in `[o, hi)` (below the header) as an `'adr` spill while `cd.k57` is set,
%% keeping a `'clob` dead spill and a partially covered `'uninit` word intact (a GC slot reload is refused; any other reload
%% is marked raw and `cd.adr` while `cd.k57` is set).
% -spec xav_amir_adr_store_range(integer(), integer(), xai_rslots_map()) -> xai_rslots_map().
xav_amir_adr_store_range(O, Hi, Rslots) ->
    case ((O >= Hi) orelse (O >= -8)) of
        true -> Rslots;
        false -> case al_truthy(begin
            Rt = xav_rs_get(Rslots, O),
            ((Rt =:= uninit) orelse (Rt =:= clob))
        end) of
            true -> xav_amir_adr_store_range(al_wrap((O + 8)), Hi, Rslots);
            false -> xav_amir_adr_store_range(al_wrap((O + 8)), Hi, xav_rs_put(Rslots, O, adr))
        end
    end.

%% Mark every frame slot in `[o, hi)` below the header (`-8`) as `'adr` for an unaligned, partial, or RMW address store,
%% keeping `'clob` dead spills at the top of the lattice.
% -spec xav_amir_adr_store_range_all(integer(), integer(), xai_rslots_map()) -> xai_rslots_map().
xav_amir_adr_store_range_all(O, Hi, Rslots) ->
    case ((O >= Hi) orelse (O >= -8)) of
        true -> Rslots;
        false -> case (xav_rs_get(Rslots, O) =:= clob) of
            true -> xav_amir_adr_store_range_all(al_wrap((O + 8)), Hi, Rslots);
            false -> xav_amir_adr_store_range_all(al_wrap((O + 8)), Hi, xav_rs_put(Rslots, O, adr))
        end
    end.

%% True when TC bytes `[off, off+w)` overlap a word a user store may fill with any GPR and reload unmarked: the
%% multi-value count / marker gs:[216..232) and the sandbox fuel gs:[328..336) (xav-tc-writable-p).
% local
% -spec xav_amir_tc_any_word_p(integer(), integer()) -> boolean().
xav_amir_tc_any_word_p(Off, W) ->
    End = al_wrap((Off + W)),
    (((Off < 232) andalso (End > 216)) orelse ((Off < 336) andalso (End > 328))).

%% True when `[base + off]` (base an exact-offset TC pointer, 'tcb provenance) overlaps such a TC word.
% local
% -spec xav_amir_tcb_any_word_p(integer(), integer(), integer(), xai_fp_map()) -> boolean().
xav_amir_tcb_any_word_p(Base, Off, W, Fpm) ->
    P = xav_fpm_tc_prov(Fpm, Base),
    case (is_list(P) andalso P =/= []) of
        true ->
            case (al_car(P) =:= tcb) of
                true ->
                    case is_number(al_cdr(P)) of
                        true ->
                            case is_number(Off) of
                                true ->
                                    case (Off >= -1000000000) of
                                        true ->
                                            case (Off =< 1000000000) of
                                                true ->
                                                    xav_amir_tc_any_word_p(al_wrap((al_cdr(P) + Off)), W);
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

%% True when GPR `r` carries an address a later reload could not see (R2-03 mark, unborrowed r12/r13, fresh or untagged
%% pointer, or a known pointer), as opposed to frame or TC provenance, whose own escape checks refuse the store.
% local
% -spec xav_amir_adr_taint_src_p(integer(), integer(), boolean(), integer(), integer(), integer(), xai_fp_map(), integer()) -> boolean().
xav_amir_adr_taint_src_p(R, Rsp, Framed, Amask, Aux, Nfx, Fpm, Cd) ->
    case (al_truthy(xav_amir_adr_reg_p(R, Amask, Aux, Fpm, Cd)) orelse
        al_truthy(xav_amir_nfx_ptr_p(Nfx, Cd, R))) of
        true ->
            (al_null(xav_fp_base_ea(R, Rsp, Framed, Fpm)) andalso al_null(xav_fpm_tc_prov(Fpm, R)));
        false -> nil
    end.

%% True when any aligned 8-byte stack slot in `[o, end)` may hold an address, pointer, header word, or uninit/clob data
%% (only slots <= -16 explicitly marked plain non-address raw `t`, `'fx`, or `'nfx-nil` are proven address-free).
% local
% -spec xav_amir_adr_span_bad_p(integer(), integer(), xai_rslots_map()) -> boolean().
xav_amir_adr_span_bad_p(O, End, Rslots) ->
    case (O >= End) of
        true -> nil;
        false -> case (O > -16) of
            true -> true;
            false -> Rt = xav_rs_get(Rslots, O),
            case ((Rt =:= true) orelse (Rt =:= fx) orelse (Rt =:= 'nfx-nil')) of
                true -> xav_amir_adr_span_bad_p(al_wrap((O + 8)), End, Rslots);
                false -> true
            end
        end
    end.

%% Update `cd.adr`/`cd.ptr60` for GPR loads (`2`/`38`/`135`/`143`) using at most 6 register arguments and one `rslots` lookup.
% local
% -spec xav_amir_adr_cd_load(list(), integer(), xai_amir_st(), integer(), integer()) -> integer().
xav_amir_adr_cd_load(Ins, Op, St, Cd, Wmask) ->
    Rsp = al_at(St, 0),
    Flags = al_at(St, 2),
    Framed = xav_flag_pm(Flags, 1),
    RcFrame = xav_flag_pm(Flags, 1024),
    Rslots = al_at(St, 6),
    Fpm = al_at(St, 10),
    Be = xav_fp_base_ea(xav_i2(Ins), Rsp, Framed, Fpm),
    Clr = (al_wrap((Wmask bsl 21)) bor al_wrap((Wmask bsl 37))),
    case ((Be =:= nil orelse Be =:= []) andalso (not al_truthy(xav_cd_k59_p(Cd)))) of
        true -> case ((Cd band Clr) =:= 0) of
            true -> Cd;
            false -> (Cd band (Clr bxor -1))
        end;
        false -> case (Be =:= nil orelse Be =:= []) of
            true -> W = case Op of
                38 -> 1;
                AlCase_1 when AlCase_1 =:= 143; AlCase_1 =:= 245 -> 2;
                AlCase_2 when AlCase_2 =:= 135; AlCase_2 =:= 261 -> 4;
                _ -> 8
            end,
            case ((not al_truthy(xav_fpm_bare_p(Fpm))) andalso
                al_truthy(xav_amir_tcb_any_word_p(xav_i2(Ins), xav_i3(Ins), W, Fpm))) of
                true -> ((Cd band (Clr bxor -1)) bor al_wrap(((Wmask band 65487) bsl 21)));
                false -> case ((Cd band Clr) =:= 0) of
                    true -> Cd;
                    false -> (Cd band (Clr bxor -1))
                end
            end;
            false -> case ((Be =:= raw) orelse (not al_truthy(Framed))) of
                true -> ((Cd band (Clr bxor -1)) bor al_wrap(((Wmask band 65487) bsl 21)));
                false -> Roff = al_wrap((al_wrap((Be + xav_i3(Ins))) + 8)),
                Db = (Wmask band 65487),
                case ((Roff >= -8) andalso (Roff < 16)) of
                    true -> ((Cd band (Clr bxor -1)) bor al_wrap((Db bsl 21)));
                    false -> case (not ((Roff band 7) =:= 0)) of
                        true -> W_1 = case Op of
                            38 -> 1;
                            AlCase_3 when AlCase_3 =:= 143; AlCase_3 =:= 245 -> 2;
                            AlCase_4 when AlCase_4 =:= 135; AlCase_4 =:= 261 -> 4;
                            _ -> 8
                        end,
                        case al_truthy(xav_amir_adr_span_bad_p(xav_align_down_8(Roff), al_wrap((Roff + W_1)), Rslots)) of
                            true -> ((Cd band (Clr bxor -1)) bor al_wrap((Db bsl 21)));
                            false -> case ((Cd band Clr) =:= 0) of
                                true -> Cd;
                                false -> (Cd band (Clr bxor -1))
                            end
                        end;
                        false -> Rt = xav_rs_get(Rslots, Roff),
                        BadLd = case (Rt =:= adr) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case (Rt =:= clob) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case (Rt =:= uninit) of
                                            true ->
                                                case (not al_truthy(RcFrame)) of
                                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                    _ ->
                                                        xav_cd_k57_p(Cd)
                                                end;
                                            false -> nil
                                        end
                                end
                        end,
                        IsNfx = case (Op =:= 2) of
                            true ->
                                case al_truthy(xav_cd_np60_p(Cd)) of
                                    true ->
                                        ((Roff =< -16) andalso (Rt =:= nfx));
                                    false -> nil
                                end;
                            false -> nil
                        end,
                        case al_truthy(BadLd) of
                            true -> ((Cd band (Clr bxor -1)) bor al_wrap((Db bsl 21)));
                            false -> case al_truthy(IsNfx) of
                                true -> ((Cd band (Clr bxor -1)) bor al_wrap((Db bsl 37)));
                                false -> case ((Cd band Clr) =:= 0) of
                                    true -> Cd;
                                    false -> (Cd band (Clr bxor -1))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Update `cd.adr`/`cd.ptr60`/`cd.k59` for lock RMW (`72`/`73`/`74`) using 5 register arguments.
% local
% -spec xav_amir_adr_cd_rmw(list(), integer(), xai_amir_st(), integer(), integer()) -> integer().
xav_amir_adr_cd_rmw(Ins, Op, St, Cd, Wmask) ->
    Rsp = al_at(St, 0),
    Flags = al_at(St, 2),
    Framed = xav_flag_pm(Flags, 1),
    RcFrame = xav_flag_pm(Flags, 1024),
    Amask = al_at(St, 3),
    Rslots = al_at(St, 6),
    Aux = al_at(St, 8),
    Nfx = al_at(St, 9),
    Fpm = al_at(St, 10),
    Base = xav_i1(Ins),
    Off = xav_i2(Ins),
    Src = xav_i3(Ins),
    Be = xav_fp_base_ea(Base, Rsp, Framed, Fpm),
    Dst = case (Op =:= 74) of
        true -> 0;
        false -> Src
    end,
    Db = (xav_bitm(Dst) band 65487),
    Clr = (al_wrap((Wmask bsl 21)) bor al_wrap((Wmask bsl 37))),
    BadLd = case (not (Be =:= nil orelse Be =:= [])) of
        true -> case (Be =:= raw) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case (not al_truthy(Framed)) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        begin
                            Roff = al_wrap((al_wrap((Be + Off)) + 8)),
                            case (not ((Roff band 7) =:= 0)) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case ((Roff >= -8) andalso (Roff < 16)) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            begin
                                                Rt = xav_rs_get(Rslots, Roff),
                                                case (Rt =:= adr) of
                                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                    _ ->
                                                        case (Rt =:= clob) of
                                                            AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                            _ ->
                                                                case (Rt =:= uninit) of
                                                                    true ->
                                                                        case (not al_truthy(RcFrame)) of
                                                                            AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                            _ ->
                                                                                xav_cd_k57_p(Cd)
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
        end;
        false -> case (al_truthy(xav_cd_k59_p(Cd)) andalso (not al_truthy(xav_fpm_bare_p(Fpm)))) of
            true -> xav_amir_tcb_any_word_p(Base, Off, 8, Fpm);
            false -> nil
        end
    end,
    KeepRax = case (Op =:= 74) of true -> xav_amir_adr_reg_p(0, Amask, Aux, Fpm, Cd); false -> nil end,
    SetAdr = case (al_truthy(BadLd) orelse al_truthy(KeepRax)) of
        true -> al_wrap((Db bsl 21));
        false -> 0
    end,
    SetP60 = case ((Op =:= 74) andalso (not ((xav_cd_ptr60(Cd) band 1) =:= 0))) of
        true -> al_wrap((1 bsl 37));
        false -> 0
    end,
    SetK59 = case ((not al_truthy(xav_cd_k59_p(Cd))) andalso
        (not al_truthy(xav_fpm_bare_p(Fpm))) andalso
        al_truthy(xav_amir_tcb_any_word_p(Base, Off, 8, Fpm)) andalso
        al_truthy(xav_amir_adr_taint_src_p(Src, Rsp, Framed, Amask, Aux, Nfx, Fpm, Cd))) of
        true -> 36028797018963968;
        false -> 0
    end,
    ((Cd band (Clr bxor -1)) bor (SetAdr bor (SetP60 bor SetK59))).

%% Update `cd.adr`/`cd.ptr60` for `pop r` (19): preserves `'adr`/`'clob`/non-rc-or-k57 `'uninit` and known-pointer `'nfx`.
% local
% -spec xav_amir_adr_cd_pop(list(), xai_amir_st(), integer()) -> integer().
xav_amir_adr_cd_pop(Ins, St, Cd) ->
    Dst = xav_i1(Ins),
    case ((Dst =:= 4) orelse (Dst =:= 5)) of
        true -> Cd;
        false ->
            Rsp = al_at(St, 0),
            Flags = al_at(St, 2),
            Framed = xav_flag_pm(Flags, 1),
            RcFrame = xav_flag_pm(Flags, 1024),
            Rslots = al_at(St, 6),
            Db = xav_bitm(Dst),
            Clr = (al_wrap((Db bsl 21)) bor al_wrap((Db bsl 37))),
            Poff = al_wrap((Rsp + 8)),
            Rtag = case (al_truthy(Framed) andalso (Poff =< -16)) of
                true -> xav_rs_get(Rslots, Poff);
                false -> nil
            end,
            BadPop = case (not al_truthy(Framed)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Poff > -16) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (Rtag =:= adr) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (Rtag =:= clob) of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case (Rtag =:= uninit) of
                                                true ->
                                                    case (not al_truthy(RcFrame)) of
                                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                        _ ->
                                                            xav_cd_k57_p(Cd)
                                                    end;
                                                false -> nil
                                            end
                                    end
                            end
                    end
            end,
            case al_truthy(BadPop) of
                true -> ((Cd band (Clr bxor -1)) bor al_wrap((Db bsl 21)));
                false -> case (al_truthy(Framed) andalso
                    al_truthy(xav_cd_np60_p(Cd)) andalso
                    (Poff =< -16) andalso
                    (Rtag =:= nfx)) of
                    true -> ((Cd band (Clr bxor -1)) bor al_wrap((Db bsl 37)));
                    false -> case ((Cd band Clr) =:= 0) of
                        true -> Cd;
                        false -> (Cd band (Clr bxor -1))
                    end
                end
            end
    end.

%% True when `shl d, cnt` (op 34) immediately after `(2 d base disp)` shifts out every byte outside address-free
%% stack slots (the x64 `v.extract-mem` lane idiom: only bytes `[roff, roff + 8 - cnt/8)` survive in `d`).
% local
% -spec xav_amir_adr_lane_clear_p(integer(), integer(), any(), xai_amir_st()) -> boolean().
xav_amir_adr_lane_clear_p(D, Cnt, PrevIns, St) ->
    case (not (PrevIns =:= nil orelse PrevIns =:= [])) of
        true ->
            case (al_car(PrevIns) =:= 2) of
                true ->
                    case (xav_i1(PrevIns) =:= D) of
                        true ->
                            case (not (xav_i2(PrevIns) =:= D)) of
                                true ->
                                    case al_truthy(fixnump(Cnt)) of
                                        true ->
                                            case (Cnt > 0) of
                                                true ->
                                                    case (Cnt < 64) of
                                                        true ->
                                                            case ((Cnt band 7) =:= 0) of
                                                                true ->
                                                                    case al_truthy(xav_flag_pm(al_at(St, 2), 1)) of
                                                                        true ->
                                                                            begin
                                                                                Be = xav_fp_base_ea(xav_i2(PrevIns), al_at(St, 0), true, al_at(St, 10)),
                                                                                case is_number(Be) of
                                                                                    true ->
                                                                                        begin
                                                                                            Roff = al_wrap((al_wrap((Be + xav_i3(PrevIns))) + 8)),
                                                                                            Keep = al_wrap((8 - (Cnt bsr 3))),
                                                                                            ((Roff =< -16) andalso
                                                                                                (not al_truthy(xav_amir_adr_span_bad_p(xav_align_down_8(Roff), al_wrap((Roff + Keep)), al_at(St, 6)))))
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
    end.

%% Update `cd.adr`/`cd.ptr60` for immediate add/sub/or/xor/shifts and `lea-rm` (`11`/`12`/`14`/`32`/`33`/`34`/`35`/`36`).
% local
% -spec xav_amir_adr_cd_add_lea(list(), any(), integer(), xai_amir_st(), integer(), xai_str_set()) -> integer().
xav_amir_adr_cd_add_lea(Ins, PrevIns, Op, St, Cd, CodeLbls) ->
    D = xav_i1(Ins),
    case ((D =:= 4) orelse (D =:= 5)) of
        true -> Cd;
        false ->
            Amask = al_at(St, 3),
            Vk = al_at(St, 5),
            Aux = al_at(St, 8),
            Fpm = al_at(St, 10),
            Db = xav_bitm(D),
            Clr = (al_wrap((Db bsl 21)) bor al_wrap((Db bsl 37))),
            BaseCd = case ((Cd band Clr) =:= 0) of
                true -> Cd;
                false -> (Cd band (Clr bxor -1))
            end,
            case Op of
                11 -> Imm = xav_i2(Ins),
                TagA = ((not ((Amask band Db) =:= 0)) andalso (Imm >= 1) andalso (Imm =< 6)),
                TagS = xav_amir_static_tag_p(PrevIns, D, Imm, CodeLbls),
                case (al_truthy(TagA) orelse al_truthy(TagS)) of
                    true -> case al_truthy(xav_cd_np60_p(Cd)) of
                        true -> (BaseCd bor al_wrap((Db bsl 37)));
                        false -> BaseCd
                    end;
                    false -> case al_truthy(xav_amir_adr_reg_p(D, Amask, Aux, Fpm, Cd)) of
                        true -> (BaseCd bor al_wrap((Db bsl 21)));
                        false -> case ((Imm =:= 0) andalso
                            (not (xav_vk_get(Vk, D) =:= 2)) andalso
                            (not ((xav_cd_ptr60(Cd) band Db) =:= 0))) of
                            true -> (BaseCd bor al_wrap((Db bsl 37)));
                            false -> BaseCd
                        end
                    end
                end;
                14 -> B = xav_i2(Ins),
                Disp = xav_i3(Ins),
                Bb = xav_bitm(B),
                TagA_1 = ((not ((Amask band Bb) =:= 0)) andalso (not ((Disp band 7) =:= 0))),
                TagS_1 = xav_amir_static_tag_p(PrevIns, B, Disp, CodeLbls),
                case (al_truthy(TagA_1) orelse al_truthy(TagS_1)) of
                    true -> case al_truthy(xav_cd_np60_p(Cd)) of
                        true -> (BaseCd bor al_wrap((Db bsl 37)));
                        false -> BaseCd
                    end;
                    false -> case al_truthy(xav_amir_adr_reg_p(B, Amask, Aux, Fpm, Cd)) of
                        true -> (BaseCd bor al_wrap((Db bsl 21)));
                        false -> case ((Disp =:= 0) andalso
                            ((Amask band Bb) =:= 0) andalso
                            (not (xav_vk_get(Vk, B) =:= 2)) andalso
                            (not ((xav_cd_ptr60(Cd) band Bb) =:= 0))) of
                            true -> (BaseCd bor al_wrap((Db bsl 37)));
                            false -> BaseCd
                        end
                    end
                end;
                AlCase_1 when AlCase_1 =:= 12; AlCase_1 =:= 32; AlCase_1 =:= 33 -> case al_truthy(xav_amir_adr_reg_p(D, Amask, Aux, Fpm, Cd)) of
                    true -> (BaseCd bor al_wrap((Db bsl 21)));
                    false -> case ((xav_i2(Ins) =:= 0) andalso
                        (not (xav_vk_get(Vk, D) =:= 2)) andalso
                        (not ((xav_cd_ptr60(Cd) band Db) =:= 0))) of
                        true -> (BaseCd bor al_wrap((Db bsl 37)));
                        false -> BaseCd
                    end
                end;
                _ -> Cnt = xav_i2(Ins),
                KeepP60 = case (Op =:= 34) of
                    true -> ((Cnt band 63) =:= 0);
                    false -> (Cnt =:= 0)
                end,
                LaneClr = case (Op =:= 34) of true -> xav_amir_adr_lane_clear_p(D, Cnt, PrevIns, St); false -> nil end,
                SetAdr = case ((not al_truthy(LaneClr)) andalso al_truthy(xav_amir_adr_reg_p(D, Amask, Aux, Fpm, Cd))) of
                    true -> al_wrap((Db bsl 21));
                    false -> 0
                end,
                SetP60 = case (al_truthy(KeepP60) andalso (not ((xav_cd_ptr60(Cd) band Db) =:= 0))) of
                    true -> al_wrap((Db bsl 37));
                    false -> 0
                end,
                (BaseCd bor (SetAdr bor SetP60))
            end
    end.

%% Update `cd.k57` for XMM/YMM loads (only called when `k57` is still 0).
% local
% -spec xav_amir_adr_cd_xmm_ld(list(), integer(), xai_amir_st(), integer()) -> integer().
xav_amir_adr_cd_xmm_ld(Ins, Op, St, Cd) ->
    Rsp = al_at(St, 0),
    Framed = xav_flag_pm(al_at(St, 2), 1),
    Rslots = al_at(St, 6),
    Fpm = al_at(St, 10),
    Be = xav_fp_base_ea(xav_i2(Ins), Rsp, Framed, Fpm),
    W = case Op of
        AlCase_1 when AlCase_1 =:= 114; AlCase_1 =:= 126 -> 4;
        AlCase_2 when AlCase_2 =:= 95; AlCase_2 =:= 111 -> 8;
        AlCase_3 when AlCase_3 =:= 81; AlCase_3 =:= 97; AlCase_3 =:= 134; AlCase_3 =:= 171 -> 16;
        _ -> 32
    end,
    case (al_truthy(xav_amir_adr_xmm_ld_be_p(Be, xav_i3(Ins), W, Framed, Rslots)) orelse
        (al_truthy(xav_cd_k59_p(Cd)) andalso
            (not al_truthy(xav_fpm_bare_p(Fpm))) andalso
            al_truthy(xav_amir_tcb_any_word_p(xav_i2(Ins), xav_i3(Ins), W, Fpm)))) of
        true -> (Cd bor 9007199254740992);
        false -> Cd
    end.

%% General-case `cd.adr`/`cd.ptr60` transfer for remaining GPR-writing ALU ops (with self-zeroing & `setcc+movzx` clear).
% local
% -spec xav_amir_adr_cd_alu(list(), any(), integer(), xai_amir_st(), integer(), integer()) -> integer().
xav_amir_adr_cd_alu(Ins, PrevIns, Op, St, Cd, Rw) ->
    Wmask = (Rw bsr 16),
    case (Wmask =:= 0) of
        true -> Cd;
        false ->
            Rmask = (Rw band 65535),
            Clr = (al_wrap((Wmask bsl 21)) bor al_wrap((Wmask bsl 37))),
            BaseCd = case ((Cd band Clr) =:= 0) of
                true -> Cd;
                false -> (Cd band (Clr bxor -1))
            end,
            case ((((Op =:= 24) orelse (Op =:= 27) orelse (Op =:= 163)) andalso (xav_i1(Ins) =:= xav_i2(Ins))) orelse
                ((Op =:= 141) andalso al_truthy(xav_amir_setcc_zext_p(Ins, PrevIns))) orelse
                (not al_truthy(xav_amir_adr_any_p(Rmask, al_at(St, 3), al_at(St, 8), al_at(St, 10), Cd, 0)))) of
                true -> BaseCd;
                false -> (BaseCd bor al_wrap(((Wmask band 65487) bsl 21)))
            end
    end.

%% Inline fast-path macro for `xav-amir-adr-cd-step`: bypasses all function-call overhead on ~82% of MIR instructions
%% (zero-write non-taint ops, calls, pushes, `mov-ri`, heap `mov-rm`, and empty-`fpm` `mov-rr`), falling back to the
%% 6-register-argument `xav-amir-adr-cd-step` with zero `gs:[512..]` extra-args on the remaining instructions.
% @macro
xav_amir_adr_cd_fast(Ins, PrevIns, Op, Mkind, Base, St, Cd0, Fpm, Amask, Aux, Rmask, Wmask, CodeLbls) ->
    ['cond', [['and', ['fx=', Wmask, 0], ['fx=', ['map-len', Fpm], 0], ['not', ['fx=', Mkind, 2]], ['not', ['or', ['fx=', Op, 17], ['fx=', Op, 71], ['fx=', Op, 79], ['fx=', Op, 92], ['fx=', Op, 259]]]], Cd0], [['or', ['fx=', Op, 9], ['fx=', Op, 18], ['fx=', Op, 20], ['fx=', Op, 59]], Cd0], [['or', ['fx=', Op, 4], ['fx=', Op, 15], ['fx=', Op, 53], ['and', ['fx=', Op, 2], ['fx=', ['map-len', Fpm], 0], ['not', ['fx=', Base, 4]], ['not', ['fx=', Base, 5]], ['not', ['xav-cd-k59-p', Cd0]]]], ['let', [['_clr', [fxor, [fxshl, Wmask, 21], [fxshl, Wmask, 37]]]], ['if', ['fx=', [fxand, Cd0, '_clr'], 0], Cd0, [fxand, Cd0, [fxxor, '_clr', -1]]]]], [['and', ['fx=', Op, 1], ['fx=', ['map-len', Fpm], 0]], ['let', [['_d', ['xav-i1', Ins]], ['_s', ['xav-i2', Ins]]], ['if', ['or', ['fx=', '_d', 4], ['fx=', '_d', 5]], Cd0, ['let*', [['_db', ['xav-bitm', '_d']], ['_sb', ['xav-bitm', '_s']], ['_clr', [fxor, [fxshl, '_db', 21], [fxshl, '_db', 37]]], ['_sa', ['not', ['fx=', [fxand, [fxor, 12336, [fxor, Amask, [fxor, [fxand, [fxshr, Aux, 32], 65535], ['xav-cd-adr', Cd0]]]], '_sb'], 0]]], ['_sp', ['not', ['fx=', [fxand, ['xav-cd-ptr60', Cd0], '_sb'], 0]]]], [fxor, ['if', ['fx=', [fxand, Cd0, '_clr'], 0], Cd0, [fxand, Cd0, [fxxor, '_clr', -1]]], [fxor, ['if', '_sa', [fxshl, '_db', 21], 0], ['if', '_sp', [fxshl, '_db', 37], 0]]]]]]], [true, ['xav-amir-adr-cd-step', Ins, PrevIns, St, Cd0, [fxor, Rmask, [fxshl, Wmask, 16]], CodeLbls]]].

%% Advance packed R2-03 fields in slot-13 `cd` (`adr` 21..36, `ptr60` 37..52, sticky `k57..k59` 53..55) across one
%% non-call instruction via 6-register-argument O(1) `case op` dispatch (zero `gs:[512..]` extra-args, zero HAMT ops).
% local
% -spec xav_amir_adr_cd_step(list(), any(), xai_amir_st(), integer(), integer(), xai_str_set()) -> integer().
xav_amir_adr_cd_step(Ins, PrevIns, St, Cd, Rw, CodeLbls) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 10; AlCase_1 =:= 13; AlCase_1 =:= 18; AlCase_1 =:= 20; AlCase_1 =:= 21; AlCase_1 =:= 22; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 41; AlCase_1 =:= 43; AlCase_1 =:= 45; AlCase_1 =:= 46; AlCase_1 =:= 47; AlCase_1 =:= 48; AlCase_1 =:= 49; AlCase_1 =:= 50; AlCase_1 =:= 51; AlCase_1 =:= 59; AlCase_1 =:= 60; AlCase_1 =:= 75; AlCase_1 =:= 82; AlCase_1 =:= 83; AlCase_1 =:= 85; AlCase_1 =:= 86; AlCase_1 =:= 87; AlCase_1 =:= 88; AlCase_1 =:= 89; AlCase_1 =:= 90; AlCase_1 =:= 91; AlCase_1 =:= 94; AlCase_1 =:= 99; AlCase_1 =:= 100; AlCase_1 =:= 101; AlCase_1 =:= 102; AlCase_1 =:= 105; AlCase_1 =:= 108; AlCase_1 =:= 109; AlCase_1 =:= 110; AlCase_1 =:= 112; AlCase_1 =:= 113; AlCase_1 =:= 116; AlCase_1 =:= 117; AlCase_1 =:= 118; AlCase_1 =:= 119; AlCase_1 =:= 123; AlCase_1 =:= 124; AlCase_1 =:= 125; AlCase_1 =:= 129; AlCase_1 =:= 130; AlCase_1 =:= 131; AlCase_1 =:= 133; AlCase_1 =:= 142; AlCase_1 =:= 150; AlCase_1 =:= 152; AlCase_1 =:= 153; AlCase_1 =:= 154; AlCase_1 =:= 155; AlCase_1 =:= 156; AlCase_1 =:= 157; AlCase_1 =:= 158; AlCase_1 =:= 159; AlCase_1 =:= 160; AlCase_1 =:= 161; AlCase_1 =:= 162; AlCase_1 =:= 164; AlCase_1 =:= 165; AlCase_1 =:= 166; AlCase_1 =:= 167; AlCase_1 =:= 168; AlCase_1 =:= 169; AlCase_1 =:= 170; AlCase_1 =:= 172; AlCase_1 =:= 173; AlCase_1 =:= 174; AlCase_1 =:= 175; AlCase_1 =:= 176; AlCase_1 =:= 178; AlCase_1 =:= 179; AlCase_1 =:= 180; AlCase_1 =:= 181; AlCase_1 =:= 184; AlCase_1 =:= 185; AlCase_1 =:= 186; AlCase_1 =:= 188; AlCase_1 =:= 190; AlCase_1 =:= 191; AlCase_1 =:= 267; AlCase_1 =:= 239; AlCase_1 =:= 240; AlCase_1 =:= 241; AlCase_1 =:= 242; AlCase_1 =:= 248; AlCase_1 =:= 249; AlCase_1 =:= 250; AlCase_1 =:= 251; AlCase_1 =:= 252; AlCase_1 =:= 253; AlCase_1 =:= 254; AlCase_1 =:= 255; AlCase_1 =:= 256; AlCase_1 =:= 257; AlCase_1 =:= 258; AlCase_1 =:= 262; AlCase_1 =:= 264; AlCase_1 =:= 265; AlCase_1 =:= 268; AlCase_1 =:= 269; AlCase_1 =:= 270 -> Cd;
        AlCase_2 when AlCase_2 =:= 3; AlCase_2 =:= 39; AlCase_2 =:= 136; AlCase_2 =:= 144 -> Fpm = al_at(St, 10),
        case (al_truthy(xav_fpm_bare_p(Fpm)) orelse al_truthy(xav_cd_k59_p(Cd))) of
            true -> Cd;
            false -> case (al_truthy(xav_amir_tcb_any_word_p(
                    xav_i1(Ins),
                    xav_i2(Ins),
                    case Op of
                        39 -> 1;
                        144 -> 2;
                        136 -> 4;
                        _ -> 8
                    end,
                    Fpm
                )) andalso
                al_truthy(xav_amir_adr_taint_src_p(
                    xav_i3(Ins),
                    al_at(St, 0),
                    xav_flag_pm(al_at(St, 2), 1),
                    al_at(St, 3),
                    al_at(St, 8),
                    al_at(St, 9),
                    Fpm,
                    Cd
                ))) of
                true -> (Cd bor 36028797018963968);
                false -> Cd
            end
        end;
        AlCase_3 when AlCase_3 =:= 4; AlCase_3 =:= 15; AlCase_3 =:= 53 -> Wmask = (Rw bsr 16),
        Clr = (al_wrap((Wmask bsl 21)) bor al_wrap((Wmask bsl 37))),
        case ((Cd band Clr) =:= 0) of
            true -> Cd;
            false -> (Cd band (Clr bxor -1))
        end;
        1 -> D = xav_i1(Ins),
        S = xav_i2(Ins),
        case ((D =:= 4) orelse (D =:= 5)) of
            true -> Cd;
            false ->
                Db = xav_bitm(D),
                Sb = xav_bitm(S),
                Clr_1 = (al_wrap((Db bsl 21)) bor al_wrap((Db bsl 37))),
                SetA = case al_truthy(xav_amir_adr_reg_p(S, al_at(St, 3), al_at(St, 8), al_at(St, 10), Cd)) of
                    true -> al_wrap((Db bsl 21));
                    false -> 0
                end,
                SetP = case ((xav_cd_ptr60(Cd) band Sb) =:= 0) of
                    true -> 0;
                    false -> al_wrap((Db bsl 37))
                end,
                (case ((Cd band Clr_1) =:= 0) of
    true -> Cd;
    false -> (Cd band (Clr_1 bxor -1))
end bor (SetA bor SetP))
        end;
        AlCase_4 when AlCase_4 =:= 2; AlCase_4 =:= 38; AlCase_4 =:= 135; AlCase_4 =:= 143; AlCase_4 =:= 245; AlCase_4 =:= 261 -> xav_amir_adr_cd_load(Ins, Op, St, Cd, (Rw bsr 16));
        AlCase_5 when AlCase_5 =:= 72; AlCase_5 =:= 73; AlCase_5 =:= 74 -> xav_amir_adr_cd_rmw(Ins, Op, St, Cd, (Rw bsr 16));
        19 -> xav_amir_adr_cd_pop(Ins, St, Cd);
        AlCase_6 when AlCase_6 =:= 11; AlCase_6 =:= 12; AlCase_6 =:= 14; AlCase_6 =:= 32; AlCase_6 =:= 33; AlCase_6 =:= 34; AlCase_6 =:= 35; AlCase_6 =:= 36 -> xav_amir_adr_cd_add_lea(Ins, PrevIns, Op, St, Cd, CodeLbls);
        16 -> D_1 = xav_i1(Ins),
        Lbl = xav_i2(Ins),
        Db_1 = xav_bitm(D_1),
        Clr_2 = (al_wrap((Db_1 bsl 21)) bor al_wrap((Db_1 bsl 37))),
        SetA_1 = case (al_truthy(xav_cd_k58_p(Cd)) andalso
            is_list(Lbl) andalso
            al_truthy(xav_str_starts_with_p(Lbl, "xpc_"))) of
            true -> al_wrap((Db_1 bsl 21));
            false -> 0
        end,
        SetP_1 = case (al_truthy(xav_cd_np60_p(Cd)) andalso
            al_truthy(xav_amir_rrip_val_lbl_p(Lbl, CodeLbls)) andalso
            al_truthy(xav_rrip_nonfx_lbl_p(Lbl))) of
            true -> al_wrap((Db_1 bsl 37));
            false -> 0
        end,
        (case ((Cd band Clr_2) =:= 0) of
    true -> Cd;
    false -> (Cd band (Clr_2 bxor -1))
end bor (SetA_1 bor SetP_1));
        70 -> D_2 = xav_i1(Ins),
        Off = xav_i2(Ins),
        Db_2 = xav_bitm(D_2),
        Clr_3 = (al_wrap((Db_2 bsl 21)) bor al_wrap((Db_2 bsl 37))),
        SetA_2 = case (al_truthy(xav_cd_k59_p(Cd)) andalso
            is_number(Off) andalso
            al_truthy(xav_amir_tc_any_word_p(Off, 8))) of
            true -> al_wrap((Db_2 bsl 21));
            false -> 0
        end,
        (case ((Cd band Clr_3) =:= 0) of
    true -> Cd;
    false -> (Cd band (Clr_3 bxor -1))
end bor SetA_2);
        26 -> D_3 = xav_i1(Ins),
        S_1 = xav_i2(Ins),
        Db_3 = xav_bitm(D_3),
        Amask = al_at(St, 3),
        Aux = al_at(St, 8),
        Nfx = al_at(St, 9),
        Fpm_1 = al_at(St, 10),
        Clr_4 = (al_wrap((Db_3 bsl 21)) bor al_wrap((Db_3 bsl 37))),
        SetA_3 = case (al_truthy(xav_amir_adr_reg_p(D_3, Amask, Aux, Fpm_1, Cd)) orelse
            al_truthy(xav_amir_adr_reg_p(S_1, Amask, Aux, Fpm_1, Cd)) orelse
            ((al_truthy(xav_amir_nfx_ptr_p(Nfx, Cd, D_3)) orelse al_truthy(xav_amir_nfx_ptr_p(Nfx, Cd, S_1))) andalso
                (al_truthy(xav_amir_fx_has_p(Aux, D_3)) orelse al_truthy(xav_amir_fx_has_p(Aux, S_1))))) of
            true -> al_wrap((Db_3 bsl 21));
            false -> 0
        end,
        (case ((Cd band Clr_4) =:= 0) of
    true -> Cd;
    false -> (Cd band (Clr_4 bxor -1))
end bor SetA_3);
        31 -> D_4 = xav_i1(Ins),
        Imm = xav_i2(Ins),
        Db_4 = xav_bitm(D_4),
        Clr_5 = (al_wrap((Db_4 bsl 21)) bor al_wrap((Db_4 bsl 37))),
        SetA_4 = case ((not (Imm =:= 0)) andalso
            (not ((Imm >= 0) andalso (Imm =< 7))) andalso
            (al_truthy(xav_amir_nfx_ptr_p(al_at(St, 9), Cd, D_4)) orelse
                al_truthy(xav_amir_adr_reg_p(D_4, al_at(St, 3), al_at(St, 8), al_at(St, 10), Cd)))) of
            true -> al_wrap((Db_4 bsl 21));
            false -> 0
        end,
        (case ((Cd band Clr_5) =:= 0) of
    true -> Cd;
    false -> (Cd band (Clr_5 bxor -1))
end bor SetA_4);
        AlCase_7 when AlCase_7 =:= 78; AlCase_7 =:= 139 -> case al_truthy(xav_amir_bsx_nz_p(Ins, al_at(St, 10))) of
            true ->
                D_5 = xav_i1(Ins),
                S_2 = xav_i2(Ins),
                Db_5 = xav_bitm(D_5),
                Clr_6 = (al_wrap((Db_5 bsl 21)) bor al_wrap((Db_5 bsl 37))),
                SetA_5 = case al_truthy(xav_amir_adr_reg_p(S_2, al_at(St, 3), al_at(St, 8), al_at(St, 10), Cd)) of
                    true -> al_wrap((Db_5 bsl 21));
                    false -> 0
                end,
                (case ((Cd band Clr_6) =:= 0) of
    true -> Cd;
    false -> (Cd band (Clr_6 bxor -1))
end bor SetA_5);
            false -> xav_amir_adr_cd_alu(Ins, PrevIns, Op, St, Cd, Rw)
        end;
        76 -> D_6 = xav_i2(Ins),
        S_3 = xav_i3(Ins),
        Db_6 = xav_bitm(D_6),
        Sb_1 = xav_bitm(S_3),
        BsxP = xav_amir_bsx_cmove_p(Ins, PrevIns),
        A0 = case al_truthy(BsxP) of
            true -> xav_i2(PrevIns);
            false -> D_6
        end,
        A0b = xav_bitm(A0),
        Amask_1 = al_at(St, 3),
        Aux_1 = al_at(St, 8),
        Fpm_2 = al_at(St, 10),
        Clr_7 = (al_wrap((Db_6 bsl 21)) bor al_wrap((Db_6 bsl 37))),
        SetA_6 = case (al_truthy(xav_amir_adr_reg_p(A0, Amask_1, Aux_1, Fpm_2, Cd)) orelse
            al_truthy(xav_amir_adr_reg_p(S_3, Amask_1, Aux_1, Fpm_2, Cd))) of
            true -> al_wrap((Db_6 bsl 21));
            false -> 0
        end,
        SetP_2 = case ((xav_cd_ptr60(Cd) band (A0b bor Sb_1)) =:= 0) of
            true -> 0;
            false -> al_wrap((Db_6 bsl 37))
        end,
        (case ((Cd band Clr_7) =:= 0) of
    true -> Cd;
    false -> (Cd band (Clr_7 bxor -1))
end bor (SetA_6 bor SetP_2));
        AlCase_8 when AlCase_8 =:= 40; AlCase_8 =:= 42; AlCase_8 =:= 44; AlCase_8 =:= 120; AlCase_8 =:= 187; AlCase_8 =:= 246; AlCase_8 =:= 247 -> Rsp = al_at(St, 0),
        Framed = xav_flag_pm(al_at(St, 2), 1),
        Fpm_3 = al_at(St, 10),
        Db_7 = (xav_bitm(xav_i1(Ins)) band 65487),
        Clr_8 = (al_wrap((Db_7 bsl 21)) bor al_wrap((Db_7 bsl 37))),
        SetA_7 = case ((not al_null(xav_fp_base_ea(xav_i2(Ins), Rsp, Framed, Fpm_3))) orelse
            (not al_null(xav_fp_base_ea(xav_i3(Ins), Rsp, Framed, Fpm_3)))) of
            true -> al_wrap((Db_7 bsl 21));
            false -> 0
        end,
        (case ((Cd band Clr_8) =:= 0) of
    true -> Cd;
    false -> (Cd band (Clr_8 bxor -1))
end bor SetA_7);
        AlCase_9 when AlCase_9 =:= 80; AlCase_9 =:= 84; AlCase_9 =:= 93; AlCase_9 =:= 132; AlCase_9 =:= 260; AlCase_9 =:= 271; AlCase_9 =:= 272 -> Db_8 = (xav_bitm(xav_i1(Ins)) band 65487),
        Clr_9 = (al_wrap((Db_8 bsl 21)) bor al_wrap((Db_8 bsl 37))),
        (case ((Cd band Clr_9) =:= 0) of
    true -> Cd;
    false -> (Cd band (Clr_9 bxor -1))
end bor case al_truthy(xav_cd_k57_p(Cd)) of
    true -> al_wrap((Db_8 bsl 21));
    false -> 0
end);
        AlCase_10 when AlCase_10 =:= 79; AlCase_10 =:= 92; AlCase_10 =:= 259 -> case ((not al_truthy(xav_cd_k57_p(Cd))) andalso
            (al_truthy(xav_amir_adr_reg_p(xav_i2(Ins), al_at(St, 3), al_at(St, 8), al_at(St, 10), Cd)) orelse
                al_truthy(xav_amir_nfx_ptr_p(al_at(St, 9), Cd, xav_i2(Ins))))) of
            true -> (Cd bor 9007199254740992);
            false -> Cd
        end;
        AlCase_11 when AlCase_11 =:= 81; AlCase_11 =:= 95; AlCase_11 =:= 97; AlCase_11 =:= 106; AlCase_11 =:= 111; AlCase_11 =:= 114; AlCase_11 =:= 121; AlCase_11 =:= 126; AlCase_11 =:= 127; AlCase_11 =:= 134; AlCase_11 =:= 171 -> case al_truthy(xav_cd_k57_p(Cd)) of
            true -> Cd;
            false -> xav_amir_adr_cd_xmm_ld(Ins, Op, St, Cd)
        end;
        AlCase_12 when AlCase_12 =:= 96; AlCase_12 =:= 98; AlCase_12 =:= 107; AlCase_12 =:= 115; AlCase_12 =:= 122; AlCase_12 =:= 128; AlCase_12 =:= 151 -> Fpm_4 = al_at(St, 10),
        case (al_truthy(xav_cd_k57_p(Cd)) andalso
            (not al_truthy(xav_cd_k59_p(Cd))) andalso
            (not al_truthy(xav_fpm_bare_p(Fpm_4))) andalso
            al_truthy(xav_amir_tcb_any_word_p(xav_i1(Ins), xav_i2(Ins), 1, Fpm_4))) of
            true -> (Cd bor 36028797018963968);
            false -> Cd
        end;
        17 -> case ((not al_truthy(xav_cd_k58_p(Cd))) andalso
            is_list(xav_i1(Ins)) andalso
            al_truthy(xav_str_starts_with_p(xav_i1(Ins), "xpc_")) andalso
            (al_truthy(xav_amir_adr_reg_p(xav_i2(Ins), al_at(St, 3), al_at(St, 8), al_at(St, 10), Cd)) orelse
                al_truthy(xav_amir_nfx_ptr_p(al_at(St, 9), Cd, xav_i2(Ins))))) of
            true -> (Cd bor 18014398509481984);
            false -> Cd
        end;
        71 -> case ((not al_truthy(xav_cd_k59_p(Cd))) andalso
            is_number(xav_i1(Ins)) andalso
            al_truthy(xav_amir_tc_any_word_p(xav_i1(Ins), 8)) andalso
            al_truthy(xav_amir_adr_taint_src_p(
                xav_i2(Ins),
                al_at(St, 0),
                xav_flag_pm(al_at(St, 2), 1),
                al_at(St, 3),
                al_at(St, 8),
                al_at(St, 9),
                al_at(St, 10),
                Cd
            ))) of
            true -> (Cd bor 36028797018963968);
            false -> Cd
        end;
        _ -> xav_amir_adr_cd_alu(Ins, PrevIns, Op, St, Cd, Rw)
    end.

%% Track AIR GC-slot range `[-8*(nslots+1)..-16]`, `'clob`, `'adr`, `'fx`, `'nfx` (pointer) and `'nfx-nil` (nil-only) for `mov-mr` (3).
% local
% -spec xav_amir_vk_mov_mr(list(), integer(), boolean(), integer(), integer(), integer(), xai_rslots_map(), integer(), xai_fp_map(), integer()) -> any().
xav_amir_vk_mov_mr(Ins, Rsp, Framed, Amask, Aux, Vk, Rslots, Nfx, Fpm, Cd) ->
    Base = xav_i1(Ins),
    Off = xav_i2(Ins),
    Src = xav_i3(Ins),
    Be = xav_fp_base_ea(Base, Rsp, Framed, Fpm),
    case (al_truthy(Framed) andalso is_number(Be)) of
        true ->
            Roff = al_wrap((al_wrap((Be + Off)) + 8)),
            case (((Roff band 7) =:= 0) andalso (Roff =< -16)) of
                true -> Sk = xav_vk_get(Vk, Src),
                case (not ((xav_cd_dead(Cd) band xav_bitm(Src)) =:= 0)) of
                    true -> {values, Vk, xav_rs_put(Rslots, Roff, clob), Nfx};
                    false -> case al_truthy(xav_amir_adr_reg_p(Src, Amask, Aux, Fpm, Cd)) of
                        true -> {values, Vk, xav_rs_put(Rslots, Roff, adr), Nfx};
                        false -> case ((Sk =:= 1) andalso al_truthy(xav_amir_fx_has_p(Aux, Src))) of
                            true -> {values, Vk, xav_rs_put(Rslots, Roff, fx), Nfx};
                            false -> case ((Sk =:= 2) orelse (Sk =:= 0)) of
                                true -> {values, Vk, xav_rs_put(Rslots, Roff, true), Nfx};
                                false -> case al_truthy(xav_nfx_p(Nfx, Src)) of
                                    true -> {values, Vk, xav_rs_put(
    Rslots,
    Roff,
    case ((not al_truthy(xav_cd_np60_p(Cd))) orelse al_truthy(xav_amir_nfx_ptr_p(Nfx, Cd, Src))) of
        true -> nfx;
        false -> 'nfx-nil'
    end
), Nfx};
                                    false -> {values, Vk, xav_rs_del(Rslots, Roff), Nfx}
                                end
                            end
                        end
                    end
                end;
                false -> R1 = xav_amir_taint_store_range(Roff, al_wrap((Roff + 8)), Rslots),
                {values, Vk, case al_truthy(xav_amir_adr_reg_p(Src, Amask, Aux, Fpm, Cd)) of
    true -> xav_amir_adr_store_range_all(xav_align_down_8(Roff), al_wrap((Roff + 8)), R1);
    false -> R1
end, Nfx}
            end;
        false -> {values, Vk, Rslots, Nfx}
    end.

%% Track partial 1-/2-/4-byte GPR frame stores (`39`/`144`/`136`): apply coverage-aware raw tainting (preserving
%% partially covered `'uninit` and `'adr` slots) and mark overlapped slots `'adr` when `src` carries address provenance.
% -spec xav_amir_vk_partial_mr(list(), integer(), integer(), boolean(), integer(), integer(), integer(), xai_rslots_map(), integer(), xai_fp_map(), integer()) -> any().
xav_amir_vk_partial_mr(Ins, Width, Rsp, Framed, Amask, Aux, Vk, Rslots, Nfx, Fpm, Cd) ->
    Base = xav_i1(Ins),
    Off = xav_i2(Ins),
    Src = xav_i3(Ins),
    Be = xav_fp_base_ea(Base, Rsp, Framed, Fpm),
    case (al_truthy(Framed) andalso is_number(Be)) of
        true ->
            Roff = al_wrap((al_wrap((Be + Off)) + 8)),
            R1 = xav_amir_taint_store_range(Roff, al_wrap((Roff + Width)), Rslots),
            {values, Vk, case al_truthy(xav_amir_adr_reg_p(Src, Amask, Aux, Fpm, Cd)) of
    true -> xav_amir_adr_store_range_all(xav_align_down_8(Roff), al_wrap((Roff + Width)), R1);
    false -> R1
end, Nfx};
        false -> {values, Vk, Rslots, Nfx}
    end.

%% Update `rslots` for a framed lock RMW (`72`/`73`/`74`) at `roff` with source GPR `src`: taint overlapped slots raw,
%% and mark overlapped/aligned slots `'adr` when `src` carries address/pointer provenance or `xadd`/`cmpxchg` updates an `'adr` slot.
% -spec xav_amir_rmw_rslots(integer(), integer(), integer(), integer(), integer(), integer(), xai_rslots_map(), xai_fp_map(), integer()) -> xai_rslots_map().
xav_amir_rmw_rslots(Op, Roff, Src, Amask, Aux, Nfx, Rslots, Fpm, Cd) ->
    R1 = xav_amir_taint_store_range(Roff, al_wrap((Roff + 8)), Rslots),
    SrcAdr = case xav_amir_adr_reg_p(Src, Amask, Aux, Fpm, Cd) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xav_amir_nfx_ptr_p(Nfx, Cd, Src)
    end,
    KeepOldAdr = (((Op =:= 72) orelse (Op =:= 74)) andalso
        ((Roff band 7) =:= 0) andalso
        (Roff =< -16) andalso
        (xav_rs_get(Rslots, Roff) =:= adr)),
    case al_truthy(SrcAdr) of
        true -> xav_amir_adr_store_range_all(xav_align_down_8(Roff), al_wrap((Roff + 8)), R1);
        false -> case al_truthy(KeepOldAdr) of
            true -> xav_rs_put(R1, Roff, adr);
            false -> R1
        end
    end.

%% Update `(vk, rslots, nfx)` for `lea dst, [r12 + disp]` when `r12` is borrowed in a no-heap-regs frame (outside `amask`),
%% treating `r12` as an ordinary GPR so `lea d, [r12+1]` cannot forge a tagged pointer and `lea d, [r12+0]` stays in sync with key 60.
% -spec xav_amir_vk_lea_borrowed_r12(integer(), integer(), any(), integer(), xai_rslots_map(), integer(), xai_str_set()) -> any().
xav_amir_vk_lea_borrowed_r12(Dst, Disp, PrevIns, Vk, Rslots, Nfx, CodeLbls) ->
    Lo = (Disp band 7),
    Bk = xav_vk_get(Vk, 12),
    Bnfx = xav_nfx_p(Nfx, 12),
    IsStaticTag = xav_amir_static_tag_p(PrevIns, 12, Disp, CodeLbls),
    K = case al_truthy(IsStaticTag) of
        true -> 1;
        false -> case (Bk =:= 2) of
            true -> 2;
            false -> case (not (Lo =:= 0)) of
                true -> 2;
                false -> case (al_truthy(Bnfx) andalso (not (Disp =:= 0))) of
                    true -> 2;
                    false -> case (Bk =:= 1) of
                        true -> 1;
                        false -> 3
                    end
                end
            end
        end
    end,
    Dnfx = case IsStaticTag of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(Bnfx) of true -> ((Disp =:= 0) andalso (not (K =:= 2))); false -> nil end
    end,
    {values, xav_vk_set(Vk, Dst, K), Rslots, xav_nfx_put(Nfx, Dst, Dnfx)}.

%% Negative MIR tests 673..691: R2-03 address re-tagging via shr/shl, imul, lea-sib scale 3, and -8/and-rr, sub/neg, and push/pop r12 stays raw.
% local
xav_air_negative_tests_r2_03() ->
    [
        xav_amir_neg(
            "air-mir-neg-adr-shr3-shl3-imul1-rbp",
            "xfn_n3r49_673",
            2,
            true,
            [[0, "xfn_n3r49_673"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [35, 0, 3], [34, 0, 3], [4, 11, 1], [37, 0, 11], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-shr3-shl3-rbp",
            "xfn_n3r49_674",
            2,
            true,
            [[0, "xfn_n3r49_674"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-shr3-shl3-guard-rbp",
            "xfn_n3r49_675",
            2,
            true,
            [[0, "xfn_n3r49_675"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [35, 0, 3], [34, 0, 3], [13, 0, 7], [5, "ne", 9], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [4, 0, 8], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-shr3-imul8-tcbase",
            "xfn_n3r49_676",
            2,
            true,
            [[0, "xfn_n3r49_676"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 0, 0], [35, 0, 3], [4, 11, 8], [37, 0, 11], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-shr3-imulrri8-rbp",
            "xfn_n3r49_677",
            2,
            true,
            [[0, "xfn_n3r49_677"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [35, 0, 3], [77, 3, 0, 8], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-andri-rbp",
            "xfn_n3r49_678",
            2,
            true,
            [[0, "xfn_n3r49_678"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [31, 0, -8], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-andri-retaddr",
            "xfn_n3r49_679",
            2,
            true,
            [[0, "xfn_n3r49_679"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [31, 0, -8], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-andri-fresh-ptr",
            "xfn_n3r49_680",
            2,
            true,
            [[0, "xfn_n3r49_680"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [14, 0, 12, 1], [31, 0, -8], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-sub-neg-shr-shl-rbp",
            "xfn_n3r49_681",
            2,
            true,
            [[0, "xfn_n3r49_681"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [4, 1, 0], [24, 1, 0], [61, 1], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-push-pop-r12",
            "xfn_n3r49_682",
            2,
            true,
            [[0, "xfn_n3r49_682"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 12], [18, 0], [19, 1], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-leasib-scale3-rbp-shr",
            "xfn_n3r61_683",
            2,
            true,
            [[0, "xfn_n3r61_683"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [35, 0, 3], [24, 1, 1], [148, 3, 1, 0, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-leasib-scale3-rbp",
            "xfn_n3r61_684",
            2,
            true,
            [[0, "xfn_n3r61_684"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [24, 1, 1], [148, 3, 1, 0, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-leasib-scale3-rbp-d8",
            "xfn_n3r61_685",
            2,
            true,
            [[0, "xfn_n3r61_685"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [24, 1, 1], [148, 3, 1, 0, 3, 8], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-leasib-scale3-r12",
            "xfn_n3r61_686",
            2,
            true,
            [[0, "xfn_n3r61_686"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [148, 3, 1, 12, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-leasib-scale3-retaddr",
            "xfn_n3r61_687",
            2,
            true,
            [[0, "xfn_n3r61_687"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [24, 1, 1], [148, 3, 1, 0, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-shr4-shl4-rbp",
            "xfn_n3r61_688",
            2,
            true,
            [[0, "xfn_n3r61_688"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [35, 0, 4], [34, 0, 4], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-shr3-imulrri16-rbp",
            "xfn_n3r61_689",
            2,
            true,
            [[0, "xfn_n3r61_689"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [35, 0, 3], [77, 3, 0, 16], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-andrr-rbp",
            "xfn_n3r61_690",
            2,
            true,
            [[0, "xfn_n3r61_690"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [4, 1, -8], [26, 0, 1], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-andrr-fresh-ptr",
            "xfn_n3r61_691",
            2,
            true,
            [[0, "xfn_n3r61_691"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [14, 0, 12, 1], [4, 1, -8], [26, 0, 1], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        )
    ].

%% Negative MIR tests 692..712: R63 LOW-1 SIB-indexed load / XMM round-trip provenance bypasses and MED-1 k38 delivery.
% local
xav_air_negative_tests_r2_03_sib_xmm() ->
    [
        xav_amir_neg(
            "air-mir-neg-adr-sib44-retaddr-shr-shl",
            "xfn_n3r63_692",
            2,
            true,
            [[0, "xfn_n3r63_692"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [44, 0, 5, 1, 8], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-sib44-savedrbp-andri",
            "xfn_n3r63_693",
            2,
            true,
            [[0, "xfn_n3r63_693"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [44, 0, 5, 1, 0], [31, 0, -8], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-sib44-savedrbp-andrr",
            "xfn_n3r63_694",
            2,
            true,
            [[0, "xfn_n3r63_694"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [44, 0, 5, 1, 0], [4, 2, -8], [26, 0, 2], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-sib44-retaddr-leasib3",
            "xfn_n3r63_695",
            2,
            true,
            [[0, "xfn_n3r63_695"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [44, 0, 5, 1, 8], [35, 0, 3], [24, 2, 2], [148, 3, 2, 0, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-sib44-retaddr-imul8",
            "xfn_n3r63_696",
            2,
            true,
            [[0, "xfn_n3r63_696"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [44, 0, 5, 1, 8], [35, 0, 3], [77, 3, 0, 8], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-xmm95-retaddr-shr-shl",
            "xfn_n3r63_697",
            2,
            true,
            [[0, "xfn_n3r63_697"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [95, 0, 5, 8], [80, 0, 0], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-xmm95-savedrbp-andrr",
            "xfn_n3r63_698",
            2,
            true,
            [[0, "xfn_n3r63_698"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [95, 0, 5, 0], [80, 0, 0], [4, 2, -8], [26, 0, 2], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-sib44-rspbase-retaddr",
            "xfn_n3r63_699",
            2,
            true,
            [[0, "xfn_n3r63_699"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [44, 0, 4, 1, 88], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-r12spill-sib44-shr-shl",
            "xfn_n3r63_700",
            2,
            true,
            [[0, "xfn_n3r63_700"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [3, 5, -48, 12], [24, 1, 1], [44, 0, 5, 1, -48], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-sib120-retaddr-shl3",
            "xfn_n3r63_701",
            2,
            true,
            [[0, "xfn_n3r63_701"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [120, 0, 5, 1, 8], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-sib44-rbpcopy-retaddr",
            "xfn_n3r63_702",
            2,
            true,
            [[0, "xfn_n3r63_702"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 2, 5], [24, 1, 1], [44, 0, 2, 1, 8], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-xmm79-r12-shr-shl",
            "xfn_n3r63_703",
            2,
            true,
            [[0, "xfn_n3r63_703"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [79, 0, 12], [80, 0, 0], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-retaddr-xmm79-shr-shl",
            "xfn_n3r63_704",
            2,
            true,
            [[0, "xfn_n3r63_704"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [79, 0, 0], [80, 0, 0], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-freshptr-xmm79-andri",
            "xfn_n3r63_705",
            2,
            true,
            [[0, "xfn_n3r63_705"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [14, 0, 12, 1], [79, 0, 0], [80, 0, 0], [31, 0, -8], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-sib40-retaddr-2byte-or",
            "xfn_n3r63_706",
            2,
            true,
            [[0, "xfn_n3r63_706"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [40, 0, 5, 1, 8], [40, 2, 5, 1, 9], [34, 2, 8], [25, 0, 2], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-sib42-retaddr-2dword-or",
            "xfn_n3r63_707",
            2,
            true,
            [[0, "xfn_n3r63_707"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [42, 0, 5, 1, 8], [42, 2, 5, 1, 12], [34, 2, 32], [25, 0, 2], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-sib44-gcslot-andrr",
            "xfn_n3r63_708",
            2,
            true,
            [[0, "xfn_n3r63_708"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [44, 0, 5, 1, -24], [4, 2, -8], [26, 0, 2], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-xmm97-retaddr-andrr",
            "xfn_n3r63_709",
            2,
            true,
            [[0, "xfn_n3r63_709"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [97, 0, 5, 8], [80, 0, 0], [4, 2, -8], [26, 0, 2], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-xmm114-savedrbp-shl3",
            "xfn_n3r63_710",
            2,
            true,
            [[0, "xfn_n3r63_710"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [114, 0, 5, 0], [80, 0, 0], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-adr-sib44-retaddr-cmov-andrr",
            "xfn_n3r63_711",
            2,
            true,
            [[0, "xfn_n3r63_711"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [24, 1, 1], [44, 0, 5, 1, 8], [4, 2, 0], [13, 1, 7], [76, "e", 2, 0], [4, 6, -8], [26, 2, 6], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r63-deliver-adr-k38",
            "xfn_n3r63_712",
            0,
            true,
            [[0, "xfn_n3r63_712"], [18, 5], [1, 5, 4], [20, 0], [2, 7, 5, 8], [7, "rt_unwind_return"]]
        )
    ].

%% Negative MIR tests 713..730: R65 LOW-1 XMM taint routes (cvt, magic cvtt, pmovmskb, XMM spill, upper lanes, 'nfx GC slots) and key-39 join.
% local
xav_air_negative_tests_r65_xmm() ->
    [
        xav_amir_neg(
            "air-mir-neg-r65-cvt92-93-retaddr",
            "xfn_n3r65_713",
            2,
            true,
            [[0, "xfn_n3r65_713"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [92, 0, 0], [93, 0, 0], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-cvt92-93-r12",
            "xfn_n3r65_714",
            2,
            true,
            [[0, "xfn_n3r65_714"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [92, 0, 12], [93, 0, 0], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-cvt92-93-savedrbp-andri",
            "xfn_n3r65_715",
            2,
            true,
            [[0, "xfn_n3r65_715"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 0], [92, 1, 0], [93, 0, 1], [31, 0, -8], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-movq-magic-cvtt-retaddr",
            "xfn_n3r65_716",
            2,
            true,
            [[0, "xfn_n3r65_716"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [79, 0, 0], [4, 1, 4841369599423283200], [79, 1, 1], [83, 0, 1], [87, 0, 1], [93, 2, 0], [35, 2, 3], [34, 2, 3], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-pmovmskb84-retaddr",
            "xfn_n3r65_717",
            2,
            true,
            [[0, "xfn_n3r65_717"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [79, 0, 0], [84, 1, 0], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-vpmovmskb132-retaddr",
            "xfn_n3r65_718",
            2,
            true,
            [[0, "xfn_n3r65_718"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [79, 0, 0], [132, 1, 0], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-xmmst96-scratch-reload",
            "xfn_n3r65_719",
            2,
            true,
            [[0, "xfn_n3r65_719"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [79, 0, 0], [96, 5, -48, 0], [2, 1, 5, -48], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-xmmst151-scratch-reload",
            "xfn_n3r65_720",
            2,
            true,
            [[0, "xfn_n3r65_720"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [79, 0, 0], [151, 5, -48, 0], [2, 1, 5, -48], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-ymm127-hdr-span-hi",
            "xfn_n3r65_721",
            2,
            true,
            [[0, "xfn_n3r65_721"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [127, 0, 5, -16], [112, 1, 0, 1], [80, 2, 1], [35, 2, 3], [34, 2, 3], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-ymm106-hdr-span-lane3",
            "xfn_n3r65_722",
            2,
            true,
            [[0, "xfn_n3r65_722"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [106, 0, 5, -24], [112, 1, 0, 1], [153, 1, 1], [80, 2, 1], [35, 2, 3], [34, 2, 3], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-xmm81-adr-upper-lane",
            "xfn_n3r65_723",
            2,
            true,
            [[0, "xfn_n3r65_723"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [3, 5, -48, 0], [81, 1, 5, -56], [153, 1, 1], [80, 2, 1], [35, 2, 3], [34, 2, 3], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-cvt92-93-freshptr-andri",
            "xfn_n3r65_724",
            2,
            true,
            [[0, "xfn_n3r65_724"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [14, 0, 12, 1], [92, 0, 0], [93, 1, 0], [31, 1, -8], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-xmmst115-ss-reload",
            "xfn_n3r65_725",
            2,
            true,
            [[0, "xfn_n3r65_725"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [79, 0, 0], [115, 5, -48, 0], [2, 1, 5, -48], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-ymmst128-scratch-reload",
            "xfn_n3r65_726",
            2,
            true,
            [[0, "xfn_n3r65_726"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [79, 0, 0], [128, 5, -80, 0], [2, 1, 5, -80], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-xmm95-nfxslot-andri",
            "xfn_n3r65_727",
            2,
            true,
            [[0, "xfn_n3r65_727"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [0, 50], [3, 5, -24, 0], [95, 0, 5, -24], [80, 1, 0], [31, 1, -8], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-xmm95-nfxslot-shrshl",
            "xfn_n3r65_728",
            2,
            true,
            [[0, "xfn_n3r65_728"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [0, 50], [3, 5, -24, 0], [95, 0, 5, -24], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-xmm81-nfxslot-lane-andri",
            "xfn_n3r65_729",
            2,
            true,
            [[0, "xfn_n3r65_729"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [0, 50], [3, 5, -24, 0], [81, 0, 5, -32], [153, 0, 0], [80, 1, 0], [31, 1, -8], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-join-xmm-taint-one-arm",
            "xfn_n3r65_730",
            2,
            true,
            [[0, "xfn_n3r65_730"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [28, 2, 2], [5, "e", 77], [79, 0, 0], [0, 77], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        )
    ].

%% Negative MIR tests 731..742: R65 LOW-2 profiling-counter and writable TC-word round trips, plus MED-1 real-pointer controls.
% local
xav_air_negative_tests_r65_xpc_tc() ->
    [
        xav_amir_neg(
            "air-mir-neg-r65-xpc-retaddr-retag",
            "xfn_n3r65_731",
            2,
            true,
            [[0, "xfn_n3r65_731"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [17, "xpc_0", 0], [16, 1, "xpc_0"], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-xpc-r12-retag",
            "xfn_n3r65_732",
            2,
            true,
            [[0, "xfn_n3r65_732"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [17, "xpc_0", 12], [16, 1, "xpc_0"], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-xpc-join-one-arm",
            "xfn_n3r65_733",
            2,
            true,
            [[0, "xfn_n3r65_733"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [28, 2, 2], [5, "e", 77], [17, "xpc_0", 0], [0, 77], [16, 1, "xpc_0"], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-xpc-freshptr-andri",
            "xfn_n3r65_734",
            2,
            true,
            [[0, "xfn_n3r65_734"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [14, 0, 12, 1], [17, "xpc_0", 0], [16, 1, "xpc_0"], [31, 1, -8], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-gs328-fuel-retaddr",
            "xfn_n3r65_735",
            2,
            true,
            [[0, "xfn_n3r65_735"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [71, 328, 0], [70, 1, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-gs216-mvcnt-retaddr",
            "xfn_n3r65_736",
            2,
            true,
            [[0, "xfn_n3r65_736"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [71, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-gs328-fuel-r12-andri",
            "xfn_n3r65_737",
            2,
            true,
            [[0, "xfn_n3r65_737"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [71, 328, 12], [70, 1, 328], [31, 1, -8], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-tcb-fuel-store-reload",
            "xfn_n3r65_738",
            2,
            true,
            [[0, "xfn_n3r65_738"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [3, 2, 328, 0], [2, 1, 2, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-gs-store-tcb-reload",
            "xfn_n3r65_739",
            2,
            true,
            [[0, "xfn_n3r65_739"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [2, 1, 2, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-tcb-store-gs-reload-mvcnt",
            "xfn_n3r65_740",
            2,
            true,
            [[0, "xfn_n3r65_740"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [3, 2, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-ptr-path-fxand",
            "xfn_n3r65_741",
            2,
            true,
            [[0, "xfn_n3r65_741"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [0, 50], [1, 1, 0], [28, 2, 2], [5, "e", 77], [4, 1, 8], [0, 77], [31, 1, 1073741816], [3, 5, -24, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r65-ptr-spill-fxand",
            "xfn_n3r65_742",
            2,
            true,
            [[0, "xfn_n3r65_742"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 7, 7], [4, 6, 7], [9, "rt_b_cons"], [0, 50], [3, 5, -24, 0], [28, 2, 2], [5, "e", 77], [142, 5, -24, 7], [0, 77], [2, 1, 5, -24], [31, 1, 1073741816], [3, 5, -24, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        )
    ].

%% Negative MIR tests 743..763: R67 LOW-2 thread-context return-address leaks via lock RMW and XMM loads/stores through 'tcb.
% local
xav_air_negative_tests_r67_tc() ->
    [
        xav_amir_neg(
            "air-mir-neg-r67-tcb-fuel-xadd72",
            "xfn_n3r67_743",
            2,
            true,
            [[0, "xfn_n3r67_743"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [4, 1, 0], [72, 2, 328, 1], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-tcb-fuel-xchg73",
            "xfn_n3r67_744",
            2,
            true,
            [[0, "xfn_n3r67_744"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [4, 1, 0], [73, 2, 328, 1], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-tcb-fuel-cmpxchg74",
            "xfn_n3r67_745",
            2,
            true,
            [[0, "xfn_n3r67_745"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 1, 5, 8], [71, 328, 1], [4, 0, 0], [4, 1, 0], [74, 2, 328, 1], [35, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-tcb-mvcnt-xchg73",
            "xfn_n3r67_746",
            2,
            true,
            [[0, "xfn_n3r67_746"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 216, 0], [4, 1, 0], [73, 2, 216, 1], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-tcb-xadd72-store-gs-reload",
            "xfn_n3r67_747",
            2,
            true,
            [[0, "xfn_n3r67_747"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [72, 2, 328, 0], [70, 1, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-tcb-xchg73-store-gs-reload",
            "xfn_n3r67_748",
            2,
            true,
            [[0, "xfn_n3r67_748"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [73, 2, 328, 0], [70, 1, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-tcb-cmpxchg74-store-gs-reload",
            "xfn_n3r67_749",
            2,
            true,
            [[0, "xfn_n3r67_749"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 1, 5, 8], [4, 0, 0], [74, 2, 328, 1], [70, 1, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-tcb-fuel-xmm95-movq",
            "xfn_n3r67_750",
            2,
            true,
            [[0, "xfn_n3r67_750"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [95, 0, 2, 328], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-tcb-mvcnt-xmm111-movq",
            "xfn_n3r67_751",
            2,
            true,
            [[0, "xfn_n3r67_751"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 216, 0], [111, 0, 2, 216], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-tcb-fuel-xmm114-shl3",
            "xfn_n3r67_752",
            2,
            true,
            [[0, "xfn_n3r67_752"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [114, 0, 2, 328], [80, 1, 0], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-tcb-mvcnt-xmm126-shl3",
            "xfn_n3r67_753",
            2,
            true,
            [[0, "xfn_n3r67_753"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 216, 0], [126, 0, 2, 216], [80, 1, 0], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-tcb-fuel-xmm81-span16",
            "xfn_n3r67_754",
            2,
            true,
            [[0, "xfn_n3r67_754"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [81, 0, 2, 320], [153, 0, 0], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-tcb-fuel-xmm97-span16",
            "xfn_n3r67_755",
            2,
            true,
            [[0, "xfn_n3r67_755"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [97, 0, 2, 320], [153, 0, 0], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-tcb-fuel-xmm134-span16",
            "xfn_n3r67_756",
            2,
            true,
            [[0, "xfn_n3r67_756"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [134, 0, 2, 320], [153, 0, 0], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-tcb-fuel-xmm171-span16",
            "xfn_n3r67_757",
            2,
            true,
            [[0, "xfn_n3r67_757"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [171, 0, 2, 320], [153, 0, 0], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-tcb-fuel-xmm95-cvtt93",
            "xfn_n3r67_758",
            2,
            true,
            [[0, "xfn_n3r67_758"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [95, 0, 2, 328], [93, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-tcb-fuel-xmm95-pmovmskb84",
            "xfn_n3r67_759",
            2,
            true,
            [[0, "xfn_n3r67_759"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 328, 0], [95, 0, 2, 328], [84, 1, 0], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-xmm-st96-tcb-fuel-reload",
            "xfn_n3r67_760",
            2,
            true,
            [[0, "xfn_n3r67_760"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [79, 0, 0], [96, 2, 328, 0], [70, 1, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-xmm-st115-tcb-fuel-reload",
            "xfn_n3r67_761",
            2,
            true,
            [[0, "xfn_n3r67_761"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [79, 0, 0], [115, 2, 328, 0], [70, 1, 328], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-xmm-st98-tcb-mvcnt-reload",
            "xfn_n3r67_762",
            2,
            true,
            [[0, "xfn_n3r67_762"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [79, 0, 0], [98, 2, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r67-xmm-st151-tcb-mvcnt-reload",
            "xfn_n3r67_763",
            2,
            true,
            [[0, "xfn_n3r67_763"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [79, 0, 0], [151, 2, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        )
    ].

%% Negative MIR tests 978..985 (W8-7): the mv-count twins of R65/R67 thread-context return-address round trips
%% 738/739/747..750/760/761, whose fuel-slot fixtures W7-4's fuel integrity rule now refuses at the gs:[328] store
%% (before the k59 taint is reached): a return address stored to the 'tcb or direct mv-count word gs:[216] through
%% mov, lock xadd / xchg / cmpxchg or an XMM store reloads raw, so it never becomes a GC root.
% local
xav_air_negative_tests_r67_tc216() ->
    [
        xav_amir_neg(
            "air-mir-neg-w87-tcb-mvcnt-store-reload",
            "xfn_w87t_975",
            2,
            true,
            [[0, "xfn_w87t_975"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [3, 2, 216, 0], [2, 1, 2, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-w87-gs-mvcnt-store-tcb-reload",
            "xfn_w87t_976",
            2,
            true,
            [[0, "xfn_w87t_976"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [71, 216, 0], [2, 1, 2, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-w87-tcb-mvcnt-xadd72-gs-reload",
            "xfn_w87t_977",
            2,
            true,
            [[0, "xfn_w87t_977"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [72, 2, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-w87-tcb-mvcnt-xchg73-gs-reload",
            "xfn_w87t_978",
            2,
            true,
            [[0, "xfn_w87t_978"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [73, 2, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-w87-tcb-mvcnt-cmpxchg74-gs-reload",
            "xfn_w87t_979",
            2,
            true,
            [[0, "xfn_w87t_979"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 1, 5, 8], [4, 0, 0], [74, 2, 216, 1], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-w87-xmm-st96-tcb-mvcnt-reload",
            "xfn_w87t_980",
            2,
            true,
            [[0, "xfn_w87t_980"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [79, 0, 0], [96, 2, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-w87-xmm-st115-tcb-mvcnt-reload",
            "xfn_w87t_981",
            2,
            true,
            [[0, "xfn_w87t_981"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [79, 0, 0], [115, 2, 216, 0], [70, 1, 216], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-w87-tcb-mvcnt-xmm95-movq",
            "xfn_w87t_982",
            2,
            true,
            [[0, "xfn_w87t_982"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [70, 2, 0], [2, 0, 5, 8], [3, 2, 216, 0], [95, 0, 2, 216], [80, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        )
    ].

%% Negative MIR tests: R69 MED-1 op 183 (`ror r64`) provenance propagation and Wave-10 no-heap-regs r12/r13 laundering.
% local
xav_air_negative_tests_r69_w10_ror() ->
    [
        xav_amir_neg(
            "air-mir-neg-r69-adr-ror183-shl3-rbp",
            "xfn_n3r69_764",
            2,
            true,
            [[0, "xfn_n3r69_764"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 0, 5], [183, 0, 3], [34, 0, 3], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r69-nhr-r12-before-overwrite",
            "xfn_n3r69_765",
            0,
            true,
            [[0, "xfn_n3r69_765"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 24], [3, 5, -16, 12], [1, 7, 12], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]]
        ),
        xav_amir_neg(
            "air-mir-neg-r69-nhr-r13-before-overwrite",
            "xfn_n3r69_766",
            0,
            true,
            [[0, "xfn_n3r69_766"], [18, 5], [1, 5, 4], [20, 1515870722], [12, 4, 24], [3, 5, -16, 13], [1, 7, 13], [31, 7, -8], [7, "rt_unwind_return"]]
        ),
        xav_amir_neg(
            "air-mir-neg-r69-nhr-r12-one-arm-launder",
            "xfn_n3r69_767",
            0,
            true,
            [[0, "xfn_n3r69_767"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 24], [3, 5, -16, 12], [28, 7, 7], [5, "e", 76], [7, 77], [0, 76], [4, 12, 40], [0, 77], [1, 7, 12], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]]
        ),
        xav_amir_neg(
            "air-mir-neg-r69-nhr-r12-saved-slot-reload",
            "xfn_n3r69_768",
            0,
            true,
            [[0, "xfn_n3r69_768"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 24], [3, 5, -16, 12], [4, 12, 40], [2, 7, 5, -16], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]]
        ),
        xav_amir_neg(
            "air-mir-neg-r69-nhr-r12-after-restore",
            "xfn_n3r69_769",
            0,
            true,
            [[0, "xfn_n3r69_769"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 24], [3, 5, -16, 12], [4, 12, 40], [2, 12, 5, -16], [1, 7, 12], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]]
        ),
        xav_amir_neg(
            "air-mir-neg-r69-adr-retaddr-fxguard",
            "xfn_n3r69_770",
            2,
            true,
            [[0, "xfn_n3r69_770"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 0, 5, 8], [13, 0, 7], [5, "ne", 9], [1, 3, 0], [9, "rt_b_cons"], [0, 9], [4, 0, 8], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        )
    ].

%% Negative MIR tests 771..792: R71 LOW-1 `'adr` spill-slot lock RMW / partial-overwrite / unaligned-store seals,
%% running-count key-57 `'uninit` reload seal, and LOW-2 borrowed-r12 `lea` (op 14) key-60 / forgery fixtures.
% local
xav_air_negative_tests_r71_rmw_partial() ->
    [
        xav_amir_neg(
            "air-mir-neg-r71-rmw-xchg-retaddr",
            "xfn_n3r71_771",
            2,
            true,
            [[0, "xfn_n3r71_771"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [4, 0, 40], [3, 5, -40, 0], [73, 5, -40, 1], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-rmw-xadd-retaddr",
            "xfn_n3r71_772",
            2,
            true,
            [[0, "xfn_n3r71_772"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [4, 0, 0], [3, 5, -40, 0], [72, 5, -40, 1], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-rmw-cmpxchg-retaddr",
            "xfn_n3r71_773",
            2,
            true,
            [[0, "xfn_n3r71_773"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [4, 0, 0], [3, 5, -40, 0], [74, 5, -40, 1], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-rmw-xchg-r12copy",
            "xfn_n3r71_774",
            2,
            true,
            [[0, "xfn_n3r71_774"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 1, 12], [4, 0, 40], [3, 5, -40, 0], [73, 5, -40, 1], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-rmw-xchg-savedrbp",
            "xfn_n3r71_775",
            2,
            true,
            [[0, "xfn_n3r71_775"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 0], [4, 0, 40], [3, 5, -40, 0], [73, 5, -40, 1], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-rmw-xadd-old-adr",
            "xfn_n3r71_776",
            2,
            true,
            [[0, "xfn_n3r71_776"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -40, 1], [4, 0, 0], [72, 5, -40, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-rmw-cmpxchg-old-adr",
            "xfn_n3r71_777",
            2,
            true,
            [[0, "xfn_n3r71_777"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -40, 1], [4, 0, 0], [74, 5, -40, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-partial8-over-adr",
            "xfn_n3r71_778",
            2,
            true,
            [[0, "xfn_n3r71_778"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -40, 1], [4, 0, 0], [39, 5, -40, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-partial16-over-adr",
            "xfn_n3r71_779",
            2,
            true,
            [[0, "xfn_n3r71_779"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -40, 1], [4, 0, 0], [144, 5, -34, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-partial32hi-over-adr",
            "xfn_n3r71_780",
            2,
            true,
            [[0, "xfn_n3r71_780"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -40, 1], [4, 0, 0], [136, 5, -36, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-partial32hi-over-adr-r12",
            "xfn_n3r71_781",
            2,
            true,
            [[0, "xfn_n3r71_781"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [1, 1, 12], [3, 5, -40, 1], [4, 0, 0], [136, 5, -36, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-xmm-movss-over-adr",
            "xfn_n3r71_782",
            2,
            true,
            [[0, "xfn_n3r71_782"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -40, 1], [4, 0, 0], [79, 0, 0], [115, 5, -36, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-nhr-xchg-hp",
            "xfn_n3r71_783",
            0,
            true,
            [[0, "xfn_n3r71_783"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 40], [3, 5, -16, 12], [4, 0, 40], [3, 5, -24, 0], [73, 5, -24, 12], [2, 7, 5, -24], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-nhr-xadd-hp",
            "xfn_n3r71_784",
            0,
            true,
            [[0, "xfn_n3r71_784"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 40], [3, 5, -16, 12], [4, 0, 0], [3, 5, -24, 0], [72, 5, -24, 12], [2, 7, 5, -24], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-nhr-cmpxchg-hpcopy",
            "xfn_n3r71_785",
            0,
            true,
            [[0, "xfn_n3r71_785"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 40], [3, 5, -16, 12], [1, 6, 12], [4, 0, 0], [3, 5, -24, 0], [74, 5, -24, 6], [2, 7, 5, -24], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-nhr-partial32hi-hp",
            "xfn_n3r71_786",
            0,
            true,
            [[0, "xfn_n3r71_786"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 40], [3, 5, -16, 12], [3, 5, -24, 12], [4, 0, 0], [136, 5, -20, 0], [2, 7, 5, -24], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-nhr-xchg-unsaved-r13",
            "xfn_n3r71_787",
            0,
            true,
            [[0, "xfn_n3r71_787"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 40], [3, 5, -16, 12], [1, 6, 13], [4, 0, 40], [3, 5, -24, 0], [73, 5, -24, 6], [2, 7, 5, -24], [35, 7, 3], [34, 7, 3], [7, "rt_unwind_return"]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-unaligned-movmr-r12",
            "xfn_n3r71_788",
            2,
            true,
            [[0, "xfn_n3r71_788"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [3, 5, -44, 12], [2, 1, 5, -48], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-partial32-store-r12",
            "xfn_n3r71_789",
            2,
            true,
            [[0, "xfn_n3r71_789"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [136, 5, -40, 12], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-nhr-r12-lea0-ptr60-andri",
            "xfn_n3r71_790",
            0,
            true,
            [[0, "xfn_n3r71_790"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 24], [3, 5, -16, 12], [16, 12, "xsym_0"], [14, 7, 12, 0], [31, 7, -8], [7, "rt_unwind_return"]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-nhr-r12-lea1-forge",
            "xfn_n3r71_791",
            0,
            true,
            [[0, "xfn_n3r71_791"], [18, 5], [1, 5, 4], [20, 1515870752], [12, 4, 24], [3, 5, -16, 12], [4, 12, 40], [14, 7, 12, 1], [7, "rt_unwind_return"]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-rc-k57-uninit-root",
            "xfn_n3r71_792",
            4,
            true,
            [[0, "xfn_n3r71_792"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [12, 4, 48], [2, 0, 5, 8], [79, 0, 0], [115, 5, -64, 0], [2, 3, 5, -64], [9, "rt_b_cons"], [0, 9], [2, 15, 5, -32], [2, 14, 5, -24], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r71-frameless-key56-right-merge",
            "xfn_n3r71_793",
            0,
            true,
            [[0, "xfn_n3r71_793"], [28, 7, 7], [5, "e", 76], [2, 0, 4, 0], [7, 77], [0, 76], [4, 0, 40], [0, 77], [35, 0, 3], [34, 0, 3], [1, 7, 0], [7, "rt_unwind_return"]]
        )
    ].

%% Negative MIR tests 794..806: R73 LOW-1 `'adr` spill survival across frame-slot reuse (`pop`, `add`/`sub rsp`,
%% teardown/reframe A1..A4/A6) and LOW-2 mutation-killing fixtures for N3, N5 (R1/R1b), N9 (K1), N19 (E1/E1b/E1c), N21 (J4).
% local
xav_air_negative_tests_r73_low1_low2() ->
    Callee = ["xfn_n3r73_callee", 0, 80, true, [[0, "xfn_n3r73_callee"], [4, 0, 8], [21]]],
    [
        xav_amir_neg(
            "air-mir-neg-r73-a1-push-add-sub-reload",
            "xfn_n3r73_794",
            2,
            true,
            [[0, "xfn_n3r73_794"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [18, 1], [11, 4, 8], [12, 4, 8], [2, 1, 5, -96], [11, 4, 8], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r73-a2-push-pop-sub-reload",
            "xfn_n3r73_795",
            2,
            true,
            [[0, "xfn_n3r73_795"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [18, 1], [19, 2], [12, 4, 8], [2, 1, 5, -96], [11, 4, 8], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r73-a3-spill-add-sub-reload",
            "xfn_n3r73_796",
            2,
            true,
            [[0, "xfn_n3r73_796"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -88, 1], [11, 4, 8], [12, 4, 8], [2, 1, 5, -88], [11, 4, 8], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r73-a4-push-add-sub-pop",
            "xfn_n3r73_797",
            2,
            true,
            [[0, "xfn_n3r73_797"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [18, 1], [11, 4, 8], [12, 4, 8], [19, 1], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r73-a6-teardown-reframe-reload",
            "xfn_n3r73_798",
            2,
            true,
            [[0, "xfn_n3r73_798"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -40, 1], [2, 3, 5, -16], [1, 4, 5], [19, 5], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r73-n3-rmw-known-ptr-andm8",
            "xfn_n3r73_799",
            2,
            true,
            [[0, "xfn_n3r73_799"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [9, "rt_b_cons"], [1, 1, 0], [4, 0, 40], [3, 5, -40, 0], [73, 5, -40, 1], [2, 1, 5, -40], [31, 1, -8], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r73-r1-rc-adr-across-gc-root",
            "xfn_n3r73_800",
            4,
            true,
            [[0, "xfn_n3r73_800"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [12, 4, 48], [2, 0, 5, 8], [3, 5, -64, 0], [9, "rt_b_cons"], [2, 3, 5, -64], [9, "rt_b_cons"], [0, 9], [2, 15, 5, -32], [2, 14, 5, -24], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r73-r1b-rc-adr-across-gc-launder",
            "xfn_n3r73_801",
            4,
            true,
            [[0, "xfn_n3r73_801"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [12, 4, 48], [2, 0, 5, 8], [3, 5, -64, 0], [9, "rt_b_cons"], [2, 3, 5, -64], [35, 3, 3], [34, 3, 3], [9, "rt_b_cons"], [0, 9], [2, 15, 5, -32], [2, 14, 5, -24], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r73-k1-rc-k57-uninit-pop-root",
            "xfn_n3r73_802",
            4,
            true,
            [[0, "xfn_n3r73_802"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [12, 4, 48], [2, 0, 5, 8], [79, 0, 0], [115, 4, 0, 0], [19, 3], [12, 4, 8], [9, "rt_b_cons"], [0, 9], [2, 15, 5, -32], [2, 14, 5, -24], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        ["air-mir-neg-r73-e1-join-adr-clob-launder" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                [
                    "xfn_n3r73_803",
                    2,
                    80,
                    true,
                    [
                        [0, "xfn_n3r73_803"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 2],
                        [18, 3],
                        [20, 7],
                        [12, 4, 64],
                        [28, 7, 7],
                        [5, "e", 76],
                        [2, 1, 5, 8],
                        [3, 5, -40, 1],
                        [7, 77],
                        [0, 76],
                        [9, "xfn_n3r73_callee"],
                        [3, 5, -40, 1],
                        [0, 77],
                        [2, 1, 5, -40],
                        [35, 1, 3],
                        [34, 1, 3],
                        [4, 7, 8],
                        [4, 6, 16],
                        [1, 3, 1],
                        [9, "rt_b_cons"],
                        [0, 9],
                        [2, 3, 5, -16],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                Callee
            ]
        ]],
        ["air-mir-neg-r73-e1b-clob-reload-launder" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                [
                    "xfn_n3r73_804",
                    2,
                    80,
                    true,
                    [
                        [0, "xfn_n3r73_804"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 2],
                        [18, 3],
                        [20, 7],
                        [12, 4, 64],
                        [9, "xfn_n3r73_callee"],
                        [3, 5, -40, 1],
                        [2, 1, 5, -40],
                        [35, 1, 3],
                        [34, 1, 3],
                        [4, 7, 8],
                        [4, 6, 16],
                        [1, 3, 1],
                        [9, "rt_b_cons"],
                        [0, 9],
                        [2, 3, 5, -16],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                Callee
            ]
        ]],
        ["air-mir-neg-r73-e1c-join-adr-clob-andm8" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                [
                    "xfn_n3r73_805",
                    2,
                    80,
                    true,
                    [
                        [0, "xfn_n3r73_805"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 2],
                        [18, 3],
                        [20, 7],
                        [12, 4, 64],
                        [28, 7, 7],
                        [5, "e", 76],
                        [2, 1, 5, 8],
                        [3, 5, -40, 1],
                        [7, 77],
                        [0, 76],
                        [9, "xfn_n3r73_callee"],
                        [3, 5, -40, 1],
                        [0, 77],
                        [2, 1, 5, -40],
                        [31, 1, -8],
                        [4, 7, 8],
                        [4, 6, 16],
                        [1, 3, 1],
                        [9, "rt_b_cons"],
                        [0, 9],
                        [2, 3, 5, -16],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                Callee
            ]
        ]],
        xav_amir_neg(
            "air-mir-neg-r73-j4-join-vdeep-adr-fallthrough",
            "xfn_n3r73_806",
            2,
            true,
            [[0, "xfn_n3r73_806"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 512], [28, 7, 7], [5, "e", 76], [2, 1, 5, 8], [3, 5, -480, 1], [0, 76], [2, 1, 5, -480], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r73-n6-partial32-over-fx-r12",
            "xfn_n3r73_807",
            2,
            true,
            [[0, "xfn_n3r73_807"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 8], [3, 5, -40, 0], [136, 5, -40, 12], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r73-n7-unaligned-over-fx-r12",
            "xfn_n3r73_808",
            2,
            true,
            [[0, "xfn_n3r73_808"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 8], [3, 5, -48, 0], [3, 5, -40, 0], [3, 5, -44, 12], [2, 1, 5, -48], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r73-l1-rc-push-pop-sub-reload",
            "xfn_n3r73_809",
            4,
            true,
            [[0, "xfn_n3r73_809"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [12, 4, 48], [2, 1, 5, 8], [18, 1], [19, 2], [12, 4, 8], [2, 1, 5, -88], [11, 4, 8], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 15, 5, -32], [2, 14, 5, -24], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r73-l2-rc-spill-add-sub-reload",
            "xfn_n3r73_810",
            4,
            true,
            [[0, "xfn_n3r73_810"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [12, 4, 48], [2, 1, 5, 8], [3, 5, -80, 1], [11, 4, 8], [12, 4, 8], [2, 1, 5, -80], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 15, 5, -32], [2, 14, 5, -24], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r73-n10-rc-k57-uninit-launder",
            "xfn_n3r73_811",
            4,
            true,
            [[0, "xfn_n3r73_811"], [18, 5], [1, 5, 4], [20, 3], [18, 3], [18, 14], [18, 15], [12, 4, 48], [2, 0, 5, 8], [79, 0, 0], [115, 5, -64, 0], [2, 3, 5, -64], [35, 3, 3], [34, 3, 3], [9, "rt_b_cons"], [0, 9], [2, 15, 5, -32], [2, 14, 5, -24], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        )
    ].

%% Negative MIR tests 812..827: R75 LOW-2 mutation-killing fixtures for need-ptr60 gate entries (17, 70, 71, 72..74,
%% 79, 92), bit-56 preservation across cd-pack joins and clob-dead-step repacks, A6R/A6P non-rc `'uninit` RMW/pop,
%% CF4 mov-rr empty-fpm `cd.adr`, and CS1 `bsr`/`bsf`/`popcnt` provenance.
% local
xav_air_negative_tests_r75_low2() ->
    Callee = ["xfn_n3r75_callee", 0, 80, true, [[0, "xfn_n3r75_callee"], [4, 0, 8], [21]]],
    [
        xav_amir_neg(
            "air-mir-neg-r75-k17-xpc-ptr-roundtrip",
            "xfn_n3r75_812",
            2,
            true,
            [[0, "xfn_n3r75_812"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [9, "rt_b_cons"], [17, "xpc_r75", 0], [16, 1, "xpc_r75"], [13, 1, 7], [5, "ne", 9], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r75-k70-tcb-store-ptr-reload",
            "xfn_n3r75_813",
            2,
            true,
            [[0, "xfn_n3r75_813"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [9, "rt_b_cons"], [70, 11, 0], [3, 11, 328, 0], [70, 1, 328], [13, 1, 7], [5, "ne", 9], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r75-k71-gs328-ptr-roundtrip",
            "xfn_n3r75_814",
            2,
            true,
            [[0, "xfn_n3r75_814"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [9, "rt_b_cons"], [71, 328, 0], [70, 1, 328], [13, 1, 7], [5, "ne", 9], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r75-k72-xadd-ptr-into-slot",
            "xfn_n3r75_815",
            2,
            true,
            [[0, "xfn_n3r75_815"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [9, "rt_b_cons"], [4, 2, 8], [3, 5, -40, 2], [72, 5, -40, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r75-k73-xchg-ptr-into-slot",
            "xfn_n3r75_816",
            2,
            true,
            [[0, "xfn_n3r75_816"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [9, "rt_b_cons"], [4, 2, 8], [3, 5, -40, 2], [73, 5, -40, 0], [2, 1, 5, -40], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r75-k79-movq-ptr-roundtrip",
            "xfn_n3r75_817",
            2,
            true,
            [[0, "xfn_n3r75_817"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [9, "rt_b_cons"], [79, 0, 0], [80, 1, 0], [13, 1, 7], [5, "ne", 9], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r75-k92-cvtsi2sd-ptr-cvttsd2si",
            "xfn_n3r75_818",
            2,
            true,
            [[0, "xfn_n3r75_818"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [9, "rt_b_cons"], [92, 0, 0], [93, 1, 0], [13, 1, 7], [5, "ne", 9], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r75-b56j-join-cons-andm8",
            "xfn_n3r75_819",
            2,
            true,
            [[0, "xfn_n3r75_819"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [28, 7, 7], [5, "e", 76], [2, 2, 5, 8], [0, 76], [9, "rt_b_cons"], [1, 1, 0], [31, 1, -8], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        ["air-mir-neg-r75-b56d-usercall-revive-cons-andm8" | [
            'xa-air-mir-dump',
            "neg",
            nil,
            nil,
            [
                [
                    "xfn_n3r75_820",
                    2,
                    80,
                    true,
                    [
                        [0, "xfn_n3r75_820"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 2],
                        [18, 3],
                        [20, 7],
                        [12, 4, 64],
                        [9, "xfn_n3r75_callee"],
                        [4, 1, 8],
                        [4, 7, 8],
                        [4, 6, 16],
                        [4, 2, 24],
                        [9, "rt_b_cons"],
                        [1, 1, 0],
                        [31, 1, -8],
                        [1, 3, 1],
                        [9, "rt_b_cons"],
                        [0, 9],
                        [2, 3, 5, -16],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ],
                Callee
            ]
        ]],
        xav_amir_neg(
            "air-mir-neg-r75-p2-rmw-nonrc-uninit",
            "xfn_n3r75_821",
            2,
            true,
            [[0, "xfn_n3r75_821"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [135, 2, 5, -48], [3, 5, -48, 2], [11, 4, 8], [12, 4, 8], [4, 0, 8], [73, 5, -88, 0], [1, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r75-p2b-xadd-nonrc-uninit",
            "xfn_n3r75_822",
            2,
            true,
            [[0, "xfn_n3r75_822"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [135, 2, 5, -48], [3, 5, -48, 2], [11, 4, 8], [12, 4, 8], [4, 0, 8], [72, 5, -88, 0], [1, 1, 0], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r75-t3-a6-pop-after-reframe",
            "xfn_n3r75_823",
            2,
            true,
            [[0, "xfn_n3r75_823"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [3, 5, -88, 1], [2, 3, 5, -16], [1, 4, 5], [19, 5], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [19, 1], [12, 4, 8], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r75-f1-movrr-adr-empty-fpm",
            "xfn_n3r75_824",
            2,
            true,
            [[0, "xfn_n3r75_824"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [1, 2, 1], [1, 1, 2], [35, 1, 3], [34, 1, 3], [1, 3, 1], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r75-p3-bsr-retaddr-root",
            "xfn_n3r75_825",
            2,
            true,
            [[0, "xfn_n3r75_825"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [189, 2, 1], [13, 2, 7], [5, "ne", 9], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r75-p3b-bsf-retaddr-root",
            "xfn_n3r75_826",
            2,
            true,
            [[0, "xfn_n3r75_826"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [78, 2, 1], [13, 2, 7], [5, "ne", 9], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-r75-p3c-popcnt-retaddr-root",
            "xfn_n3r75_827",
            2,
            true,
            [[0, "xfn_n3r75_827"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [2, 1, 5, 8], [139, 2, 1], [13, 2, 7], [5, "ne", 9], [1, 3, 2], [9, "rt_b_cons"], [0, 9], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        )
    ].

%% Positive MIR fixtures for MUST-constant-7 (`nilm`/`nilsm`): unboxed `-O2` loops starting at raw i64 7 (decremented
%% by 1 via `sub r, 1` or `lea d, [r-1]`) must NOT taint the counter as an untagged heap pointer (`aux.untag`).
% -spec xav_air_mir_pos_nilm() -> list().
xav_air_mir_pos_nilm() ->
    [
        ["air-mir-pos-nilm-loop7-spill-sar-string-ref" | [
            'xa-air-mir-dump',
            "pos",
            nil,
            nil,
            [
                [
                    "xfn_nilm_pos_1",
                    1,
                    96,
                    true,
                    [
                        [0, "xfn_nilm_pos_1"],
                        [18, 5],
                        [1, 5, 4],
                        [20, 1],
                        [18, 3],
                        [12, 4, 16],
                        [1, 3, 2],
                        [36, 7, 3],
                        [3, 5, -24, 7],
                        [142, 5, -32, 7],
                        [4, 11, 7],
                        [28, 11, 11],
                        [5, "s", 75],
                        [0, 76],
                        [15, 7, "xstr_1"],
                        [11, 7, 2],
                        [1, 1, 11],
                        [34, 1, 2],
                        [2, 0, 5, -24],
                        [67, 0],
                        [34, 0, 3],
                        [31, 0, 120],
                        [1, 6, 0],
                        [9, "rt_b_string_ref"],
                        [1, 7, 3],
                        [1, 6, 0],
                        [9, "rt_str_append2"],
                        [2, 1, 5, -32],
                        [12, 1, 1],
                        [3, 5, -32, 1],
                        [1, 3, 0],
                        [1, 11, 1],
                        [28, 1, 1],
                        [5, "ns", 76],
                        [0, 75],
                        [1, 0, 3],
                        [150, 224, 0],
                        [2, 3, 5, -16],
                        [1, 4, 5],
                        [19, 5],
                        [21]
                    ]
                ]
            ]
        ]],
        ["air-mir-pos-nilm-loop7-reg-lea-sar-string-ref" | [
            'xa-air-mir-dump',
            "pos",
            nil,
            nil,
            [
                [
                    "xfn_nilm_pos_2",
                    0,
                    0,
                    true,
                    [
                        [0, "xfn_nilm_pos_2"],
                        [1, 0, 2],
                        [36, 7, 3],
                        [4, 6, 7],
                        [7, 75],
                        [0, 76],
                        [14, 2, 6, -1],
                        [1, 1, 6],
                        [34, 1, 2],
                        [1, 11, 7],
                        [67, 11],
                        [1, 1, 11],
                        [34, 1, 3],
                        [31, 1, 120],
                        [1, 0, 1],
                        [1, 6, 2],
                        [0, 75],
                        [28, 6, 6],
                        [5, "ns", 76],
                        [15, 7, "xstr_1"],
                        [11, 7, 2],
                        [1, 6, 0],
                        [9, "rt_b_string_ref"],
                        [21]
                    ]
                ]
            ]
        ]]
    ].

%% Negative MIR fixtures pinning MUST (`fxand`) join soundness for `nilm`/`nilsm` and rejecting constant-7 header loads.
% -spec xav_air_neg_nilm_cases() -> list().
xav_air_neg_nilm_cases() ->
    [
        xav_amir_neg(
            "air-mir-neg-nilm-merge-param-and-7",
            "xfn_nilm_neg_1",
            2,
            true,
            [[0, "xfn_nilm_neg_1"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [28, 6, 6], [5, "e", 77], [4, 7, 7], [0, 77], [14, 1, 7, -1], [34, 1, 3], [3, 5, -24, 1], [9, "rt_b_cons"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-nilm-slot-merge-param-and-7",
            "xfn_nilm_neg_2",
            2,
            true,
            [[0, "xfn_nilm_neg_2"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [3, 5, -32, 7], [28, 6, 6], [5, "e", 78], [142, 5, -32, 7], [0, 78], [2, 0, 5, -32], [12, 0, 1], [34, 0, 3], [3, 5, -24, 0], [9, "rt_b_cons"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        ),
        xav_amir_neg(
            "air-mir-neg-nilm-const7-hdr-launder",
            "xfn_nilm_neg_3",
            2,
            true,
            [[0, "xfn_nilm_neg_3"], [18, 5], [1, 5, 4], [20, 2], [18, 3], [20, 7], [12, 4, 64], [4, 0, 7], [2, 1, 0, -1], [35, 1, 8], [12, 1, 8], [3, 5, -24, 1], [9, "rt_b_cons"], [2, 3, 5, -16], [1, 4, 5], [19, 5], [21]]
        )
    ].

%% Expected rejection reasons for `xav-air-neg-nilm-cases`.
% -spec xav_air_neg_nilm_expected() -> xai_str_pair_list().
xav_air_neg_nilm_expected() ->
    [
        al_cons("air-mir-neg-nilm-merge-param-and-7", "xfn_nilm_neg_1@14: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
        al_cons("air-mir-neg-nilm-slot-merge-param-and-7", "xfn_nilm_neg_2@16: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons"),
        al_cons("air-mir-neg-nilm-const7-hdr-launder", "xfn_nilm_neg_3@12: R1 violation: raw/uninit value live in GC-root slot at call rt_b_cons")
    ].

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

