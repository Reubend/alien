% [Alien pure view (erlang) | 21 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xcl_ab/3, xcl_asx/2, xcl_az/1, xcl_avk/1, xcl_a4/3, xcl_a64_dec/4, xcl_a64_br/2, xcl_a64_dpi/1, xcl_a64_dpr/1, xcl_a64_dpr2/4, xcl_als/5, xcl_als_wl/3, xcl_a64_ls/1, xcl_a64_simd/1, xcl_a64_3same/4, xcl_a64_copy/3, xcl_a64_modimm/2, xcl_unit_cases/0, xcl_errs_has/2, xcl_selftest_loop/2, xcl_selftest/0]).

%% Unsigned bit field w[lo, lo + n).
% -spec xcl_ab(integer(), integer(), integer()) -> integer().
xcl_ab(W, Lo, N) ->
    ((W bsr (Lo band 63)) band al_wrap((al_wrap((1 bsl (N band 63))) - 1))).

%% Sign extension of the n-bit value v.
% -spec xcl_asx(integer(), integer()) -> integer().
xcl_asx(V, N) ->
    case (V >= al_wrap((1 bsl (al_wrap((N - 1)) band 63)))) of
        true -> al_wrap((V - al_wrap((1 bsl (N band 63)))));
        false -> V
    end.

%% Source key list of a zero-register-capable GPR field.
% -spec xcl_az(integer()) -> any().
xcl_az(R) ->
    case (R =:= 31) of
        true -> nil;
        false -> [R]
    end.

%% Key of vector register n.
% -spec xcl_avk(integer()) -> integer().
xcl_avk(N) ->
    al_wrap((32 + N)).

%% Generic 4-byte data instruction.
% -spec xcl_a4(any(), any(), string()) -> any().
xcl_a4(Ds, Ss, Txt) ->
    xcl_ins(4, 0, Ds, Ss, nil, -1, Txt).

%% Decode the A64 word at p (address addr) into an instruction record.
% -spec xcl_a64_dec(string(), integer(), integer(), integer()) -> any().
xcl_a64_dec(Code, P, End, Addr) ->
    case (al_wrap((P + 4)) > End) of
        true -> xcl_bad(0, "truncated");
        false ->
            W = bytes_u32_at(Code, P),
            Op0 = xcl_ab(W, 25, 4),
            case ((Op0 =:= 8) orelse (Op0 =:= 9)) of
                true -> xcl_a64_dpi(W);
                false -> case ((Op0 =:= 10) orelse (Op0 =:= 11)) of
                    true -> xcl_a64_br(W, Addr);
                    false -> case ((Op0 band 5) =:= 4) of
                        true -> xcl_a64_ls(W);
                        false -> case ((Op0 band 7) =:= 5) of
                            true -> xcl_a64_dpr(W);
                            false -> case ((Op0 band 7) =:= 7) of
                                true -> xcl_a64_simd(W);
                                false -> xcl_bad(4, ("unknown A64 word 0x" ++ xcl_hex(W)))
                            end
                        end
                    end
                end
            end
    end.

%% Branches, returns and hints.
% -spec xcl_a64_br(integer(), integer()) -> any().
xcl_a64_br(W, Addr) ->
    case (W =:= 3573751839) of
        true -> xcl_ins(4, 14, nil, nil, nil, -1, "nop");
        false -> case (W =:= 3596551104) of
            true -> xcl_ins(4, 6, nil, nil, nil, -1, "ret");
            false -> case ((W band 4227858432) =:= 335544320) of
                true -> xcl_ins(4, 5, nil, nil, nil, al_wrap((Addr + al_wrap((4 * xcl_asx(xcl_ab(W, 0, 26), 26))))), "b");
                false -> case ((W band 4278190096) =:= 1409286144) of
                    true -> Cc = (W band 15),
                    Tgt = al_wrap((Addr + al_wrap((4 * xcl_asx(xcl_ab(W, 5, 19), 19))))),
                    case (Cc >= 14) of
                        true -> xcl_ins(4, 5, nil, nil, nil, Tgt, "b.al");
                        false ->
                            xcl_jcc(
                                4,
                                Tgt,
                                case (Cc =:= 3) of
                                    true -> 1;
                                    false -> case (Cc =:= 2) of
                                        true -> 2;
                                        false -> case (Cc =:= 9) of
                                            true -> 3;
                                            false -> case (Cc =:= 8) of
                                                true -> 4;
                                                false -> 0
                                            end
                                        end
                                    end
                                end,
                                "b.cond"
                            )
                    end;
                    false -> case (((W band 2113929216) =:= 872415232) andalso (not ((W band 31) =:= 31))) of
                        true -> vec_set(
                            xcl_ins(
                                4,
                                4,
                                nil,
                                [(W band 31)],
                                nil,
                                al_wrap((Addr + al_wrap((4 * xcl_asx(xcl_ab(W, 5, 19), 19))))),
                                "cbz/cbnz"
                            ),
                            9,
                            al_wrap((al_wrap((10 + xcl_ab(W, 24, 1))) + case (xcl_ab(W, 31, 1) =:= 1) of
                                true -> 0;
                                false -> 2
                            end))
                        );
                        false -> case (((W band 2113929216) =:= 905969664) andalso (not ((W band 31) =:= 31))) of
                            true -> xcl_ins(
                                4,
                                4,
                                nil,
                                [(W band 31)],
                                nil,
                                al_wrap((Addr + al_wrap((4 * xcl_asx(xcl_ab(W, 5, 14), 14))))),
                                "tbz/tbnz"
                            );
                            false -> case ((W band 4227858432) =:= 2483027968) of
                                true -> xcl_ins(4, 18, nil, nil, nil, al_wrap((Addr + al_wrap((4 * xcl_asx(xcl_ab(W, 0, 26), 26))))), "bl");
                                false -> xcl_bad(4, ("unmodeled branch/system word 0x" ++ xcl_hex(W)))
                            end
                        end
                    end
                end
            end
        end
    end.

%% Data processing (immediate): add/sub (stack and bound tracking), logical, move wide, bitfield, extract, adr.
% -spec xcl_a64_dpi(integer()) -> any().
xcl_a64_dpi(W) ->
    Rd = (W band 31),
    Rn = xcl_ab(W, 5, 5),
    K = xcl_ab(W, 23, 3),
    S = (xcl_ab(W, 29, 1) =:= 1),
    case (K < 2) of
        true -> xcl_ins(4, 12, xcl_az(Rd), nil, al_vec([-2, -1, 0, 0, 0, 1]), -1, "adr");
        false -> case (K =:= 2) of
            true -> Imm = al_wrap((xcl_ab(W, 10, 12) bsl (case (xcl_ab(W, 22, 1) =:= 1) of
    true -> 12;
    false -> 0
end band 63))),
            Sub = (xcl_ab(W, 30, 1) =:= 1),
            Sf = (xcl_ab(W, 31, 1) =:= 1),
            Ds = case al_truthy(S) of
                true -> al_cons(80, xcl_az(Rd));
                false -> [Rd]
            end,
            Ins = case al_truthy(Sf) of
                true ->
                    vec_set(
                        xcl_ins(
                            4,
                            11,
                            Ds,
                            [Rn],
                            nil,
                            -1,
                            case al_truthy(Sub) of
                                true -> "sub";
                                false -> "add"
                            end
                        ),
                        9,
                        case al_truthy(Sub) of
                            true -> al_wrap((0 - Imm));
                            false -> Imm
                        end
                    );
                false ->
                    xcl_a4(
                        Ds,
                        [Rn],
                        case al_truthy(Sub) of
                            true -> "sub";
                            false -> "add"
                        end
                    )
            end,
            case (al_truthy(S) andalso
                al_truthy(Sub) andalso
                (Rd =:= 31) andalso
                (not (Rn =:= 31)) andalso
                al_truthy(Sf)) of
                true -> vec_set(Ins, 10, al_vec([Rn, -1, Imm]));
                false -> Ins
            end;
            false -> case (K =:= 4) of
                true -> Opc = xcl_ab(W, 29, 2),
                case ((Opc =:= 1) andalso (Rn =:= 31)) of
                    true -> xcl_pub(4, [Rd], -1, "mov");
                    false -> case (Opc =:= 3) of
                        true -> xcl_a4(al_cons(80, xcl_az(Rd)), xcl_az(Rn), "ands");
                        false -> xcl_a4([Rd], xcl_az(Rn), "logic-imm")
                    end
                end;
                false -> case (K =:= 5) of
                    true -> Opc_1 = xcl_ab(W, 29, 2),
                    Hw = xcl_ab(W, 21, 2),
                    I16 = xcl_ab(W, 5, 16),
                    case (Opc_1 =:= 2) of
                        true -> xcl_pub(
                            4,
                            xcl_az(Rd),
                            case (Hw < 2) of
                                true -> al_wrap((I16 bsl (al_wrap((16 * Hw)) band 63)));
                                false -> -1
                            end,
                            "movz"
                        );
                        false -> case (Opc_1 =:= 0) of
                            true -> xcl_pub(4, xcl_az(Rd), -1, "movn");
                            false -> case (Opc_1 =:= 3) of
                                true -> xcl_a4(xcl_az(Rd), xcl_az(Rd), "movk");
                                false -> xcl_bad(4, "unallocated move wide")
                            end
                        end
                    end;
                    false -> case (K =:= 3) of
                        true -> xcl_bad(4, "add/sub immediate with tags");
                        false -> case ((K =:= 6) andalso
                            (xcl_ab(W, 29, 3) =:= 6) andalso
                            (xcl_ab(W, 16, 7) =:= 64) andalso
                            (xcl_ab(W, 10, 6) =< 30)) of
                            true -> vec_set(
                                xcl_ins(4, 16, xcl_az(Rd), xcl_az(Rn), nil, -1, "ubfx lo"),
                                9,
                                al_wrap((al_wrap((2 bsl (xcl_ab(W, 10, 6) band 63))) - 1))
                            );
                            false -> case (K =:= 6) of
                                true -> xcl_a4(
                                    xcl_az(Rd),
                                    xav_append_fast(
                                        xcl_az(Rn),
                                        case (xcl_ab(W, 29, 2) =:= 1) of
                                            true -> xcl_az(Rd);
                                            false -> nil
                                        end
                                    ),
                                    "bitfield"
                                );
                                false -> xcl_a4(xcl_az(Rd), xav_append_fast(xcl_az(Rn), xcl_az(xcl_ab(W, 16, 5))), "extr")
                            end
                        end
                    end
                end
            end
        end
    end.

%% Data processing (register): logical / add / sub shifted, add/sub extended, adc, csel, ccmp, 1/2/3-source.
% -spec xcl_a64_dpr(integer()) -> any().
xcl_a64_dpr(W) ->
    Rd = (W band 31),
    Rn = xcl_ab(W, 5, 5),
    Rm = xcl_ab(W, 16, 5),
    S = (xcl_ab(W, 29, 1) =:= 1),
    Sh0 = (xcl_ab(W, 10, 6) =:= 0),
    case ((W band 520093696) =:= 167772160) of
        true -> Opc = xcl_ab(W, 29, 2),
        Nb = xcl_ab(W, 21, 1),
        case ((Opc =:= 2) andalso
            (Nb =:= 0) andalso
            (Rn =:= Rm) andalso
            al_truthy(Sh0) andalso
            (not (Rn =:= 31))) of
            true -> xcl_pub(4, xcl_az(Rd), 0, "eor zero");
            false -> case ((Opc =:= 1) andalso (Nb =:= 0) andalso (Rn =:= 31) andalso al_truthy(Sh0)) of
                true -> case (Rm =:= 31) of
                    true -> xcl_pub(4, xcl_az(Rd), 0, "mov");
                    false -> case (xcl_ab(W, 31, 1) =:= 1) of
                        true -> xcl_ins(4, 1, xcl_az(Rd), [Rm], nil, -1, "mov");
                        false -> xcl_a4(xcl_az(Rd), [Rm], "mov")
                    end
                end;
                false -> case (Opc =:= 3) of
                    true -> xcl_a4(al_cons(80, xcl_az(Rd)), xav_append_fast(xcl_az(Rn), xcl_az(Rm)), "ands");
                    false -> case ((Opc =:= 1) andalso
                        (Nb =:= 0) andalso
                        al_truthy(Sh0) andalso
                        (xcl_ab(W, 31, 1) =:= 1) andalso
                        (not (Rn =:= Rm)) andalso
                        (not (Rn =:= 31)) andalso
                        (not (Rm =:= 31))) of
                        true -> xcl_vd(xcl_a4(xcl_az(Rd), [Rn, Rm], "orr"));
                        false -> xcl_a4(xcl_az(Rd), xav_append_fast(xcl_az(Rn), xcl_az(Rm)), "logic")
                    end
                end
            end
        end;
        false -> case ((W band 522190848) =:= 184549376) of
            true -> Sub = (xcl_ab(W, 30, 1) =:= 1),
            Ds = case al_truthy(S) of
                true -> al_cons(80, xcl_az(Rd));
                false -> xcl_az(Rd)
            end,
            Ss = xav_append_fast(xcl_az(Rn), xcl_az(Rm)),
            case (al_truthy(Sub) andalso
                (not al_truthy(S)) andalso
                (Rn =:= Rm) andalso
                al_truthy(Sh0) andalso
                (not (Rn =:= 31))) of
                true -> xcl_pub(4, xcl_az(Rd), 0, "sub zero");
                false -> case ((not al_truthy(Sub)) andalso
                    (not al_truthy(S)) andalso
                    al_truthy(Sh0) andalso
                    (not (Rn =:= 31)) andalso
                    (not (Rm =:= 31)) andalso
                    (xcl_ab(W, 31, 1) =:= 1)) of
                    true -> xcl_ins(4, 15, Ds, [Rn, Rm], nil, -1, "add");
                    false -> case (al_truthy(Sub) andalso
                        al_truthy(S) andalso
                        (Rd =:= 31) andalso
                        al_truthy(Sh0) andalso
                        (not (Rn =:= 31)) andalso
                        (not (Rm =:= 31)) andalso
                        (xcl_ab(W, 31, 1) =:= 1)) of
                        true -> vec_set(xcl_a4([80], Ss, "cmp"), 10, al_vec([Rn, Rm, 0]));
                        false -> xcl_a4(
                            Ds,
                            Ss,
                            case al_truthy(Sub) of
                                true -> "sub";
                                false -> "add"
                            end
                        )
                    end
                end
            end;
            false -> case ((W band 522190848) =:= 186646528) of
                true -> Ds_1 = case al_truthy(S) of
                    true -> al_cons(80, xcl_az(Rd));
                    false -> [Rd]
                end,
                case ((not al_truthy(S)) andalso
                    (xcl_ab(W, 30, 1) =:= 0) andalso
                    (xcl_ab(W, 10, 3) =:= 0) andalso
                    ((xcl_ab(W, 13, 3) band 3) =:= 3) andalso
                    (not (Rm =:= 31)) andalso
                    (xcl_ab(W, 31, 1) =:= 1)) of
                    true -> xcl_ins(4, 15, Ds_1, [Rn, Rm], nil, -1, "add");
                    false -> xcl_a4(Ds_1, al_cons(Rn, xcl_az(Rm)), "addsub-ext")
                end;
                false -> case ((W band 534838272) =:= 436207616) of
                    true -> xcl_a4(
                        case al_truthy(S) of
                            true -> al_cons(80, xcl_az(Rd));
                            false -> xcl_az(Rd)
                        end,
                        al_cons(80, xav_append_fast(xcl_az(Rn), xcl_az(Rm))),
                        case al_truthy(S) of
                            true -> "adcs/sbcs";
                            false -> "adc/sbc"
                        end
                    );
                    false -> case ((W band 534773760) =:= 440401920) of
                        true -> xcl_a4(
                            [80],
                            al_cons(80, xav_append_fast(
                                xcl_az(Rn),
                                case (xcl_ab(W, 11, 1) =:= 0) of
                                    true -> xcl_az(Rm);
                                    false -> nil
                                end
                            )),
                            "ccmp"
                        );
                        false -> case ((W band 534773760) =:= 444596224) of
                            true -> xcl_a4(xcl_az(Rd), al_cons(80, xav_append_fast(xcl_az(Rn), xcl_az(Rm))), "csel");
                            false -> xcl_a64_dpr2(W, Rd, Rn, Rm)
                        end
                    end
                end
            end
        end
    end.

%% Data processing (register), remaining groups: 2-source (divides forbidden), 1-source (clz/cls are bit scans;
%% pointer authentication fails closed), 3-source multiplies.
% -spec xcl_a64_dpr2(integer(), integer(), integer(), integer()) -> any().
xcl_a64_dpr2(W, Rd, Rn, Rm) ->
    case ((W band 1608515584) =:= 448790528) of
        true -> O = xcl_ab(W, 10, 6),
        case ((O =:= 2) orelse (O =:= 3)) of
            true -> xcl_bad(
                4,
                case (O =:= 2) of
                    true -> "udiv (variable-latency divide)";
                    false -> "sdiv (variable-latency divide)"
                end
            );
            false -> case ((O >= 8) andalso (O =< 11)) of
                true -> case (Rm =:= 31) of
                    true -> xcl_a4(xcl_az(Rd), xcl_az(Rn), "shiftv");
                    false -> vec_set(xcl_ins(4, 17, xcl_az(Rd), xav_append_fast(xcl_az(Rn), [Rm]), nil, -1, "shiftv"), 9, Rm)
                end;
                false -> case ((O >= 16) andalso (O =< 23)) of
                    true -> xcl_a4(xcl_az(Rd), xav_append_fast(xcl_az(Rn), xcl_az(Rm)), "crc32");
                    false -> xcl_bad(4, "unmodeled 2-source")
                end
            end
        end;
        false -> case ((W band 1608515584) =:= 1522532352) of
            true -> O_1 = xcl_ab(W, 10, 6),
            case ((not (xcl_ab(W, 16, 5) =:= 0)) orelse (xcl_ab(W, 29, 1) =:= 1)) of
                true -> xcl_bad(4, "unmodeled 1-source (pointer authentication)");
                false -> case (O_1 =< 3) of
                    true -> xcl_a4(xcl_az(Rd), xcl_az(Rn), "rbit/rev");
                    false -> case (O_1 =< 5) of
                        true -> xcl_ins(4, 13, xcl_az(Rd), xcl_az(Rn), nil, -1, "clz/cls");
                        false -> xcl_bad(4, "unmodeled 1-source")
                    end
                end
            end;
            false -> case ((W band 4292934656) =:= 2613083136) of
                true -> xcl_a4(xcl_az(Rd), xav_append_fast(xcl_az(Rn), xcl_az(Rm)), "umulh");
                false -> case ((W band 520093696) =:= 452984832) of
                    true -> xcl_a4(
                        xcl_az(Rd),
                        xav_append_fast(xcl_az(Rn), xav_append_fast(xcl_az(Rm), xcl_az(xcl_ab(W, 10, 5)))),
                        "mul"
                    );
                    false -> xcl_bad(4, ("unmodeled data-processing word 0x" ++ xcl_hex(W)))
                end
            end
        end
    end.

%% Load/store record for register(s) keys with mem (vec base index disp width dir scale); stores of one register
%% keep its exact value (mov), other stores join their sources; sign-extending loads (sx) drop bounds (gen).
% -spec xcl_als(boolean(), any(), any(), string(), boolean()) -> any().
xcl_als(Ld, Keys, Mem, Txt, Sx) ->
    case (al_truthy(Ld) andalso al_truthy(Sx)) of
        true -> xcl_ins(4, 0, Keys, nil, Mem, -1, Txt);
        false -> case al_truthy(Ld) of
            true -> xcl_ins(4, 1, Keys, nil, Mem, -1, Txt);
            false -> case (Keys =:= nil orelse Keys =:= []) of
                true -> vec_set(xcl_ins(4, 2, nil, nil, Mem, -1, Txt), 9, 0);
                false -> case (xav_list_len(Keys) =:= 1) of
                    true -> xcl_ins(4, 1, nil, Keys, Mem, -1, Txt);
                    false -> xcl_ins(4, 0, nil, Keys, Mem, -1, Txt)
                end
            end
        end
    end.

%% Memory width, load flag and sign-extend flag of a single-register load/store (size, V, opc):
%% (vec width load-p sx-p) or nil (unmodeled); ldrsb/ldrsh/ldrsw access 1 << size bytes whatever the target width.
% -spec xcl_als_wl(integer(), integer(), integer()) -> any().
xcl_als_wl(Size, V, Opc) ->
    case (V =:= 1) of
        true -> case ((Size =:= 0) andalso (Opc >= 2)) of
            true -> al_vec([16, (Opc =:= 3), nil]);
            false -> case (Opc < 2) of
                true -> al_vec([al_wrap((1 bsl (Size band 63))), (Opc =:= 1), nil]);
                false -> nil
            end
        end;
        false -> case (Opc =:= 0) of
            true -> al_vec([al_wrap((1 bsl (Size band 63))), nil, nil]);
            false -> case (Opc =:= 1) of
                true -> al_vec([al_wrap((1 bsl (Size band 63))), true, nil]);
                false -> case ((Opc =:= 2) andalso (Size < 3)) of
                    true -> al_vec([al_wrap((1 bsl (Size band 63))), true, true]);
                    false -> case ((Opc =:= 3) andalso (Size < 2)) of
                        true -> al_vec([al_wrap((1 bsl (Size band 63))), true, true]);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Loads and stores: unsigned offset, unscaled immediate and register offset single registers, and signed-offset
%% pairs; literal loads, writeback forms, exclusives and structure loads fail closed.
% -spec xcl_a64_ls(integer()) -> any().
xcl_a64_ls(W) ->
    Rt = (W band 31),
    Rn = xcl_ab(W, 5, 5),
    V = xcl_ab(W, 26, 1),
    Size = xcl_ab(W, 30, 2),
    Opc = xcl_ab(W, 22, 2),
    Key = case (V =:= 1) of
        true -> xcl_avk(Rt);
        false -> Rt
    end,
    Keys = case ((V =:= 0) andalso (Rt =:= 31)) of
        true -> nil;
        false -> [Key]
    end,
    case (((W band 1073740800) =:= 148896768) andalso ((Size =:= 0) orelse (Size =:= 3))) of
        true -> xcl_ins(4, 24, Keys, nil, al_vec([Rn, -1, 0, al_wrap((1 bsl (Size band 63))), 1, 1]), -1, "ldar");
        false -> case ((W band 4294966272) =:= 3361733632) of
            true -> xcl_ins(4, 23, Keys, [Rn], nil, -1, "ldaxr");
            false -> case ((W band 4292934656) =:= 3355507712) of
                true -> xcl_ins(4, 23, xcl_az(xcl_ab(W, 16, 5)), al_cons(Rn, Keys), nil, -1, "stlxr");
                false -> case ((W band 989855744) =:= 402653184) of
                    true -> xcl_bad(4, "pc-relative literal load (inline data in .text)");
                    false -> case ((W band 989855744) =:= 956301312) of
                        true -> Wl = xcl_als_wl(Size, V, Opc),
                        case (Wl =:= nil orelse Wl =:= []) of
                            true -> xcl_bad(4, "unmodeled load/store");
                            false ->
                                xcl_als(
                                    al_at(Wl, 1),
                                    Keys,
                                    al_vec([
                                        Rn,
                                        -1,
                                        al_wrap((xcl_ab(W, 10, 12) * al_at(Wl, 0))),
                                        al_at(Wl, 0),
                                        case al_truthy(al_at(Wl, 1)) of
                                            true -> 1;
                                            false -> 2
                                        end,
                                        1
                                    ]),
                                    "ldr/str",
                                    al_at(Wl, 2)
                                )
                        end;
                        false -> case ((W band 991952896) =:= 939524096) of
                            true -> Wl_1 = xcl_als_wl(Size, V, Opc),
                            M = xcl_ab(W, 10, 2),
                            case ((Wl_1 =:= nil orelse Wl_1 =:= []) orelse (not (M =:= 0))) of
                                true -> xcl_bad(4, "unmodeled load/store (writeback or unprivileged)");
                                false ->
                                    xcl_als(
                                        al_at(Wl_1, 1),
                                        Keys,
                                        al_vec([
                                            Rn,
                                            -1,
                                            xcl_asx(xcl_ab(W, 12, 9), 9),
                                            al_at(Wl_1, 0),
                                            case al_truthy(al_at(Wl_1, 1)) of
                                                true -> 1;
                                                false -> 2
                                            end,
                                            1
                                        ]),
                                        "ldur/stur",
                                        al_at(Wl_1, 2)
                                    )
                            end;
                            false -> case ((W band 991955968) =:= 941623296) of
                                true -> Wl_2 = xcl_als_wl(Size, V, Opc),
                                Rm = xcl_ab(W, 16, 5),
                                Opt = xcl_ab(W, 13, 3),
                                case ((Wl_2 =:= nil orelse Wl_2 =:= []) orelse
                                    (Rm =:= 31) orelse
                                    (not ((Opt =:= 2) orelse (Opt =:= 3)))) of
                                    true -> xcl_bad(4, "unmodeled register-offset load/store (only uxtw/lsl index)");
                                    false ->
                                        xcl_als(
                                            al_at(Wl_2, 1),
                                            Keys,
                                            al_vec([
                                                Rn,
                                                Rm,
                                                0,
                                                al_at(Wl_2, 0),
                                                case al_truthy(al_at(Wl_2, 1)) of
                                                    true -> 1;
                                                    false -> 2
                                                end,
                                                case (xcl_ab(W, 12, 1) =:= 1) of
                                                    true -> al_at(Wl_2, 0);
                                                    false -> 1
                                                end
                                            ]),
                                            "ldr/str reg",
                                            al_at(Wl_2, 2)
                                        )
                                end;
                                false -> case ((W band 973078528) =:= 671088640) of
                                    true -> M_1 = xcl_ab(W, 23, 2),
                                    Ld = (xcl_ab(W, 22, 1) =:= 1),
                                    O2 = xcl_ab(W, 30, 2),
                                    Wd = case (V =:= 1) of
                                        true -> al_wrap((4 bsl (O2 band 63)));
                                        false -> case (O2 =:= 2) of
                                            true -> 8;
                                            false -> 4
                                        end
                                    end,
                                    Rt2 = xcl_ab(W, 10, 5),
                                    K2 = case (V =:= 1) of
                                        true -> xcl_avk(Rt2);
                                        false -> Rt2
                                    end,
                                    Ks = xav_append_fast(
                                        Keys,
                                        case ((V =:= 0) andalso (Rt2 =:= 31)) of
                                            true -> nil;
                                            false -> [K2]
                                        end
                                    ),
                                    case ((V =:= 0) andalso
                                        (O2 =:= 2) andalso
                                        (((M_1 =:= 3) andalso (not al_truthy(Ld))) orelse ((M_1 =:= 1) andalso al_truthy(Ld))) andalso
                                        (Rn =:= 31)) of
                                        true -> vec_set(
                                            vec_set(
                                                xcl_ins(
                                                    4,
                                                    22,
                                                    case al_truthy(Ld) of
                                                        true -> Ks;
                                                        false -> nil
                                                    end,
                                                    case al_truthy(Ld) of
                                                        true -> nil;
                                                        false -> Ks
                                                    end,
                                                    al_vec([
                                                        Rn,
                                                        -1,
                                                        0,
                                                        16,
                                                        case al_truthy(Ld) of
                                                            true -> 1;
                                                            false -> 2
                                                        end,
                                                        1
                                                    ]),
                                                    -1,
                                                    "ldp/stp-wb"
                                                ),
                                                9,
                                                al_wrap((xcl_asx(xcl_ab(W, 15, 7), 7) * Wd))
                                            ),
                                            10,
                                            al_vec([Rt, Rt2])
                                        );
                                        false -> case ((M_1 =:= 1) orelse (M_1 =:= 3) orelse (O2 =:= 3) orelse ((V =:= 0) andalso (O2 =:= 1))) of
                                            true -> xcl_bad(4, "unmodeled load/store pair (writeback)");
                                            false -> xcl_ins(
                                                4,
                                                0,
                                                case al_truthy(Ld) of
                                                    true -> Ks;
                                                    false -> nil
                                                end,
                                                case al_truthy(Ld) of
                                                    true -> nil;
                                                    false -> Ks
                                                end,
                                                al_vec([
                                                    Rn,
                                                    -1,
                                                    al_wrap((xcl_asx(xcl_ab(W, 15, 7), 7) * Wd)),
                                                    al_wrap((2 * Wd)),
                                                    case al_truthy(Ld) of
                                                        true -> 1;
                                                        false -> 2
                                                    end,
                                                    1
                                                ]),
                                                -1,
                                                "ldp/stp"
                                            )
                                        end
                                    end;
                                    false -> xcl_bad(4, ("unmodeled load/store word 0x" ++ xcl_hex(W)))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Advanced SIMD and crypto extension instructions.
% -spec xcl_a64_simd(integer()) -> any().
xcl_a64_simd(W) ->
    Rd = xcl_avk((W band 31)),
    Rn = xcl_avk(xcl_ab(W, 5, 5)),
    Rm = xcl_avk(xcl_ab(W, 16, 5)),
    case (((W band 4294904832) =:= 1311246336) andalso
        (xcl_ab(W, 12, 5) >= 4) andalso
        (xcl_ab(W, 12, 5) =< 7)) of
        true -> xcl_a4(
            [Rd],
            case (xcl_ab(W, 12, 5) < 6) of
                true -> [Rd, Rn];
                false -> [Rn]
            end,
            "aes"
        );
        false -> case (((W band 4292905984) =:= 1577058304) andalso (xcl_ab(W, 12, 3) =< 6)) of
            true -> xcl_a4([Rd], [Rd, Rn, Rm], "sha 3-reg");
            false -> case ((W band 4294966272) =:= 1579681792) of
                true -> xcl_a4([Rd], [Rn], "sha1h");
                false -> case (((W band 4294966272) =:= 1579685888) orelse ((W band 4294966272) =:= 1579689984)) of
                    true -> xcl_a4([Rd], [Rd, Rn], "sha1su1/sha256su0");
                    false -> case ((W band 4292934656) =:= 3462433792) of
                        true -> xcl_a4([Rd], [Rn, Rm], "rax1");
                        false -> case (((W band 4292931584) =:= 3462430720) andalso (xcl_ab(W, 10, 2) =< 2)) of
                            true -> xcl_a4([Rd], [Rd, Rn, Rm], "sha512 3-reg");
                            false -> case ((W band 4294963200) =:= 3468722176) of
                                true -> xcl_a4([Rd], [Rd, Rn], "sha512su0");
                                false -> case ((W band 4290805760) =:= 3456106496) of
                                    true -> xcl_a4([Rd], [Rn, Rm, xcl_avk(xcl_ab(W, 10, 5))], "eor3/bcax");
                                    false -> case ((W band 4292870144) =:= 3464495104) of
                                        true -> xcl_a4([Rd], [Rn, Rm], "xar");
                                        false -> case ((W band 2669675520) =:= 236979200) of
                                            true -> xcl_a64_3same(W, Rd, Rn, Rm);
                                            false -> case ((W band 2669677568) =:= 236978176) of
                                                true -> O = xcl_ab(W, 12, 4),
                                                xcl_a4(
                                                    [Rd],
                                                    case (al_truthy(member(O, [5, 8, 9, 10, 11])) orelse
                                                        (al_truthy(member(O, [4, 6])) andalso (xcl_ab(W, 30, 1) =:= 1))) of
                                                        true -> [Rd, Rn, Rm];
                                                        false -> [Rn, Rm]
                                                    end,
                                                    "simd 3-diff"
                                                );
                                                false -> case (((W band 2671643648) =:= 236980224) andalso
                                                    (xcl_ab(W, 12, 5) =:= 31) andalso
                                                    (xcl_ab(W, 29, 1) =:= 1) andalso
                                                    (xcl_ab(W, 22, 2) >= 2)) of
                                                    true -> xcl_bad(4, "fsqrt (variable latency)");
                                                    false -> case ((W band 2671643648) =:= 236980224) of
                                                        true -> O_1 = xcl_ab(W, 12, 5),
                                                        xcl_a4(
                                                            [Rd],
                                                            case ((O_1 =:= 3) orelse
                                                                (O_1 =:= 6) orelse
                                                                (al_truthy(member(O_1, [18, 20, 22])) andalso (xcl_ab(W, 30, 1) =:= 1))) of
                                                                true -> [Rd, Rn];
                                                                false -> [Rn]
                                                            end,
                                                            "simd 2-misc"
                                                        );
                                                        false -> case ((W band 2671643648) =:= 238028800) of
                                                            true -> xcl_a4([Rd], [Rn], "simd across");
                                                            false -> case ((W band 2682291200) =:= 234882048) of
                                                                true -> xcl_a64_copy(W, Rd, Rn);
                                                                false -> case ((W band 3219162112) =:= 771751936) of
                                                                    true -> xcl_a4([Rd], [Rn, Rm], "ext");
                                                                    false -> case ((W band 3206581248) =:= 234883072) of
                                                                        true -> xcl_a4([Rd], [Rn, Rm], "zip/uzp/trn");
                                                                        false -> case ((W band 3206585344) =:= 234881024) of
                                                                            true -> xcl_a4(
                                                                                [Rd],
                                                                                al_cons(Rm, xav_append_fast(
                                                                                    case (xcl_ab(W, 12, 1) =:= 1) of
                                                                                        true -> [Rd];
                                                                                        false -> nil
                                                                                    end,
                                                                                    xcl_mapl(
                                                                                        fun(I) -> xcl_avk((al_wrap((xcl_ab(W, 5, 5) + I)) band 31)) end,
                                                                                        xcl_range(0, al_wrap((1 + xcl_ab(W, 13, 2))), nil)
                                                                                    )
                                                                                )),
                                                                                "tbl/tbx"
                                                                            );
                                                                            false -> case (((W band 2675966976) =:= 251659264) andalso (xcl_ab(W, 19, 4) =:= 0)) of
                                                                                true -> xcl_a64_modimm(W, Rd);
                                                                                false -> case ((W band 2675966976) =:= 251659264) of
                                                                                    true -> O_2 = xcl_ab(W, 11, 5),
                                                                                    U = xcl_ab(W, 29, 1),
                                                                                    Q = xcl_ab(W, 30, 1),
                                                                                    xcl_a4(
                                                                                        [Rd],
                                                                                        case (al_truthy(member(O_2, [2, 6, 8])) orelse
                                                                                            ((O_2 =:= 10) andalso (U =:= 1)) orelse
                                                                                            ((O_2 >= 16) andalso (O_2 =< 19) andalso (Q =:= 1))) of
                                                                                            true -> [Rd, Rn];
                                                                                            false -> [Rn]
                                                                                        end,
                                                                                        "simd shift-imm"
                                                                                    );
                                                                                    false -> xcl_bad(4, ("unmodeled SIMD/FP word 0x" ++ xcl_hex(W)))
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

%% Advanced SIMD three-same: eor v, v (same register) is a zero idiom, orr v, v a move; bsl/bit/bif, mla/mls,
%% saba/uaba, fmla/fmls, fmlal/fmlsl (opcode 29, U = 0) and fmlal2/fmlsl2 also read the destination.
% -spec xcl_a64_3same(integer(), integer(), integer(), integer()) -> any().
xcl_a64_3same(W, Rd, Rn, Rm) ->
    O = xcl_ab(W, 11, 5),
    U = xcl_ab(W, 29, 1),
    Sz = xcl_ab(W, 22, 2),
    case ((O =:= 31) andalso (U =:= 1) andalso (Sz < 2)) of
        true -> xcl_bad(4, "fdiv (variable-latency divide)");
        false -> case ((O =:= 3) andalso (U =:= 1) andalso (Sz =:= 0) andalso (Rn =:= Rm)) of
            true -> xcl_pub(4, [Rd], 0, "eor zero");
            false -> case ((O =:= 3) andalso (U =:= 0) andalso (Sz =:= 2) andalso (Rn =:= Rm)) of
                true -> xcl_ins(4, 1, [Rd], [Rn], nil, -1, "mov");
                false -> case (((O =:= 3) andalso (U =:= 1) andalso (Sz > 0)) orelse
                    (O =:= 15) orelse
                    (O =:= 18) orelse
                    (O =:= 25) orelse
                    ((O =:= 29) andalso (U =:= 0))) of
                    true -> xcl_a4([Rd], [Rd, Rn, Rm], "simd 3-same acc");
                    false -> xcl_a4([Rd], [Rn, Rm], "simd 3-same")
                end
            end
        end
    end.

%% Advanced SIMD copy: dup (element / general), ins (general / element), smov, umov.
% -spec xcl_a64_copy(integer(), integer(), integer()) -> any().
xcl_a64_copy(W, Rd, Rn) ->
    Op = xcl_ab(W, 29, 1),
    I4 = xcl_ab(W, 11, 4),
    Gd = (W band 31),
    Gn = xcl_ab(W, 5, 5),
    case (Op =:= 1) of
        true -> case (xcl_ab(W, 30, 1) =:= 1) of
            true -> xcl_a4([Rd], [Rd, Rn], "ins element");
            false -> xcl_bad(4, "unallocated copy")
        end;
        false -> case (I4 =:= 0) of
            true -> xcl_a4([Rd], [Rn], "dup element");
            false -> case (I4 =:= 1) of
                true -> xcl_a4([Rd], xcl_az(Gn), "dup general");
                false -> case (I4 =:= 3) of
                    true -> xcl_a4([Rd], al_cons(Rd, xcl_az(Gn)), "ins general");
                    false -> case ((I4 =:= 5) orelse (I4 =:= 7)) of
                        true -> xcl_a4(xcl_az(Gd), [Rn], "umov/smov");
                        false -> xcl_bad(4, "unmodeled SIMD copy")
                    end
                end
            end
        end
    end.

%% Advanced SIMD modified immediate: orr/bic immediate read the destination; movi/mvni/fmov write a public constant
%% (zero when every immediate bit is clear and the form is movi).
% -spec xcl_a64_modimm(integer(), integer()) -> any().
xcl_a64_modimm(W, Rd) ->
    Op = xcl_ab(W, 29, 1),
    Cm = xcl_ab(W, 12, 4),
    Imm = (al_wrap((xcl_ab(W, 16, 3) bsl 5)) bor xcl_ab(W, 5, 5)),
    case (((Cm band 1) =:= 1) andalso (Cm < 12)) of
        true -> xcl_a4([Rd], [Rd], "orr/bic imm");
        false ->
            xcl_pub(
                4,
                [Rd],
                case ((Imm =:= 0) andalso ((Op =:= 0) orelse (Cm =:= 14))) of
                    true -> 0;
                    false -> -1
                end,
                "movi"
            )
    end.

%% Synthetic machine-code units (arch hex expect-pass needle): secret branches, secret addresses, divides, missing
%% register / stack zeroization, unknown opcodes, calls, literal pools, partial-width writes, verdict loops and their
%% zeroized or public twins (an optional fifth element names the leaf policy).
xcl_unit_cases() ->
    [
        ["x86-64", "488b07 4885c0 7400 c3", nil, "conditional branch on secret data"],
        ["x86-64", "488b07 488b1c06 c3", nil, "secret-indexed memory access"],
        ["x86-64", "48f7f9 c3", nil, "variable-latency divide"],
        ["x86-64", "f30f6f07 c3", nil, "secret left in xmm0"],
        ["x86-64", "4883ec10 f30f6f07 f30f7f0424 660fefc0 4883c410 c3", nil, "stack cells hold secret"],
        ["x86-64", "4883ec10 f30f6f07 f30f7f0424 660fefc0 f30f7f0424 4883c410 c3", true, ""],
        ["x86-64", "c5fe6f07 660fefc0 c3", nil, "ymm0.hi"],
        ["x86-64", "c5fe6f07 c5f877 660fefc0 c3", true, ""],
        ["x86-64", "0f0b c3", nil, "unknown opcode"],
        ["x86-64", "488b07 b005 4885c0 7400 c3", nil, "conditional branch on secret data"],
        ["x86-64", "c3 0000", nil, "possible inline data"],
        ["aarch64", "010040f9 410000b4 c0035fd6 c0035fd6", nil, "conditional branch on secret data"],
        ["aarch64", "010040f9 626861f8 c0035fd6", nil, "secret-indexed memory access"],
        ["aarch64", "2008c29a c0035fd6", nil, "variable-latency divide"],
        ["aarch64", "0000c03d c0035fd6", nil, "secret left in v0"],
        ["aarch64", "ff4300d1 0000c03d e003803d 00e4006f ff430091 c0035fd6", nil, "stack cells hold secret"],
        ["aarch64", "ff4300d1 0000c03d e003803d 00e4006f e003803d ff430091 c0035fd6", true, ""],
        ["aarch64", "41000058 c0035fd6", nil, "literal load"],
        ["x86-64", "488b07 30c0 4885c0 7400 c3", nil, "conditional branch on secret data"],
        ["x86-64", "488b07 30e4 4885c0 7400 c3", nil, "conditional branch on secret data"],
        ["x86-64", "488b07 6631c0 4885c0 7400 c3", nil, "conditional branch on secret data"],
        ["x86-64", "488b07 28c0 4885c0 7400 c3", nil, "conditional branch on secret data"],
        ["x86-64", "488b07 31c0 4885c0 7400 c3", true, ""],
        [
            "x86-64",
            "4881ec00010000 31c9 6681c18000 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 4881c400010000 c3",
            nil,
            "unbounded offset"
        ],
        ["x86-64", "488b07 660fb6c1 4885c0 7400 c3", nil, "conditional branch on secret data"],
        ["x86-64", "488b07 668d4101 4885c0 7400 c3", nil, "conditional branch on secret data"],
        [
            "x86-64",
            "4883ec10 48896740 488b4740 488b7708 f30f6f06 f30f7f00 660fefc0 4883c410 c3",
            nil,
            "stack pointer stored outside",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "x86-64",
            "4883ec20 c7042405000000 c744240405000000 488b0c24 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 f30f7f442410 4883c420 c3",
            nil,
            "unbounded offset"
        ],
        [
            "x86-64",
            "4883ec20 48c7042405000000 488b0c24 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 f30f7f442410 4883c420 c3",
            true,
            ""
        ],
        [
            "x86-64",
            "488b7708 488b5710 31c9 4531c9 0fb6040e 440fb6040a 4431c0 4c09c8 750d 4883c101 4883f910 72e5 31c0 c3 b801000000 c3",
            nil,
            "verdict branch inside a loop",
            "rt_aead_aes128_gcm_hw"
        ],
        ["x86-64", "488b7708 488b06 488b4e08 4809c8 7400 c3", true, "", "rt_aead_aes128_gcm_hw"],
        ["x86-64", "488b442408 4885c0 7400 c3", nil, "stack load above the entry stack pointer"],
        ["x86-64", "488b4424c0 4885c0 7400 c3", nil, "conditional branch on secret data"],
        [
            "aarch64",
            "ff4300d1 e10340f9 610000b4 ff430091 c0035fd6 ff430091 c0035fd6",
            nil,
            "conditional branch on secret data"
        ],
        [
            "x86-64",
            "488b7708 488b06 488b4e08 08c8 7a00 c3",
            nil,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "x86-64",
            "488b7708 488b06 488b4e08 09c8 7800 c3",
            nil,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "x86-64",
            "4883ec10 4885ff 740a 48c7042400000000 eb02 eb00 488b0424 4885c0 7400 4883c410 c3",
            nil,
            "conditional branch on secret data"
        ],
        [
            "x86-64",
            "4883ec10 4885ff 7408 48c7042400000000 488b0424 4885c0 7400 4883c410 c3",
            nil,
            "conditional branch on secret data"
        ],
        [
            "x86-64",
            "4883ec10 4885ff 7416 48c7042400000000 488b0424 4885c0 7400 4883c410 c3 48c7042401000000 ebe8",
            true,
            ""
        ],
        [
            "aarch64",
            "ff4300d1 610000b4 ff0300f9 02000014 01000014 e20340f9 220000b4 ff430091 c0035fd6",
            nil,
            "conditional branch on secret data"
        ],
        [
            "x86-64",
            "4883ec10 4885ff 740d f30f6f07 f30f7f0424 660fefc0 eb00 4883c410 c3",
            nil,
            "stack cells hold secret"
        ],
        [
            "aarch64",
            "010440f9 020840f9 030080d2 24686338 45686338 8400054a 840007aa a40000b5 63040091 7f4000f1 23ffff54 c0035fd6 c0035fd6",
            nil,
            "verdict branch inside a loop",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "aarch64",
            "010440f9 240040f9 250440f9 840005aa 240000b4 c0035fd6",
            true,
            "",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "aarch64",
            "010440f9 240040f9 250440f9 8400052a 240000b4 c0035fd6",
            nil,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "aarch64",
            "010440f9 240040f9 250440f9 84fc45aa 240000b4 c0035fd6",
            nil,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "aarch64",
            "010440f9 240040f9 250440f9 840005aa 24000034 c0035fd6",
            nil,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "aarch64",
            "010440f9 240040f9 250440f9 840005aa 24000036 c0035fd6",
            nil,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        [
            "aarch64",
            "010440f9 240040f9 250440f9 400000b4 840005aa 240000b4 c0035fd6",
            nil,
            "conditional branch on secret data",
            "rt_aead_aes128_gcm_hw"
        ],
        ["aarch64", "0000c03d 2028a14e c0035fd6", nil, "secret left in v0"],
        ["aarch64", "0000c03d 2040a14e c0035fd6", nil, "secret left in v0"],
        ["aarch64", "0000c03d 038c65ce 00e4006f c0035fd6", nil, "secret left in v3"],
        ["aarch64", "0000c03d 038c65ce 00e4006f 03e4006f c0035fd6", true, ""],
        ["aarch64", "0000c03d 808c65ce c0035fd6", true, ""],
        ["aarch64", "ff831ff8 c0035fd6", nil, "outside the allocated frame"],
        ["aarch64", "e10340f9 c0035fd6", nil, "outside the allocated frame"],
        ["aarch64", "ff4308d1 212040d3 e06ba13c 00e4006f ff430891 c0035fd6", true, ""],
        [
            "aarch64",
            "010040f9 212040d3 410000b4 c0035fd6 c0035fd6",
            nil,
            "conditional branch on secret data"
        ],
        ["aarch64", "0b0040f9 610140b9 c0035fd6", nil, "secret left in x1", "rt_aead_aes128_ecb_hw"],
        ["aarch64", "0b0040f9 610140b9 010080d2 c0035fd6", true, "", "rt_aead_aes128_ecb_hw"],
        [
            "aarch64",
            "ef0300aa ee1d40f9 c60140f9 c70540f9 080106ca 290107ca 080109aa 280000b4 c0035fd6",
            true,
            "",
            "rt_aead_chacha20_avx2"
        ],
        [
            "aarch64",
            "ef0300aa ee1d40f9 c60140f9 c70540f9 080106ca 1f2003d5 080109aa 280000b4 c0035fd6",
            nil,
            "conditional branch on secret data",
            "rt_aead_chacha20_avx2"
        ],
        [
            "aarch64",
            "ff8300d1 0000c03d e003803d e10b8039 00e4006f e003803d ff830091 410000b4 c0035fd6 c0035fd6",
            nil,
            "conditional branch on secret data"
        ],
        [
            "aarch64",
            "ff0304d1 021080d2 e20300f9 e1038039 0000c03d e06ba13c 00e4006f e003803d e007803d e00b803d e00f803d e013803d e017803d e01b803d e01f803d e023803d ff030491 c0035fd6",
            nil,
            "unbounded offset"
        ],
        [
            "aarch64",
            "ff4300d1 0000c03d e003803d 00e4006f e003803d e10b8039 ff430091 410000b4 c0035fd6 c0035fd6",
            true,
            ""
        ],
        [
            "x86-64",
            "4883ec20 48c744240200001000 8b4c2404 f30f6f07 f30f7f040c 660fefc0 f30f7f0424 4883c420 c3",
            nil,
            "unbounded offset"
        ],
        [
            "x86-64",
            "4883ec20 488b4f08 31c0 4889f7 aa f30f6f07 f30f7f040c 660fefc0 f30f7f0424 4883c420 c3",
            nil,
            "stos without rep",
            "rt_aead_aes128_gcm_hw"
        ],
        ["x86-64", "488b07 6651 6658 4885c0 7400 c3", nil, "16-bit push"],
        ["x86-64", "488b07 51 6658 4885c0 7400 c3", nil, "16-bit pop"],
        ["x86-64", "488b07 50 5c c3", nil, "unbalanced stack pointer"],
        ["x86-64", "62e1fe486f07 c5f877 c3", nil, "secret left in xmm16"],
        ["x86-64", "62e1fe486f07 62a17d40efc0 c3", true, ""],
        ["x86-64", "62e1fe496f07 c3", nil, "unmodeled EVEX"],
        [
            "x86-64",
            "4881ec80000000 62f1fe486f07 62f1fe487f442401 c5fc77 4881c480000000 c3",
            nil,
            "stack cells hold secret"
        ],
        [
            "x86-64",
            "4881ec80000000 62f1fe486f07 62f1fe487f442401 c5fc77 62f1fe487f842440000000 4881c480000000 c3",
            true,
            ""
        ],
        ["aarch64", "010040f9 20005fd6", nil, "unmodeled branch"],
        ["aarch64", "1e0040f9 c0035fd6", nil, "secret link register x30"],
        [
            "x86-64",
            "4883ec10 f30f6f07 f30f7f0424 660fefc0 89e0 f30f7f00 4883c410 c3",
            nil,
            "missing zeroization"
        ],
        [
            "aarch64",
            "ff4300d1 0000c03d e003803d 00e4006f e1030011 2000803d ff430091 c0035fd6",
            nil,
            "missing zeroization"
        ],
        [
            "x86-64",
            "4883ec20 4889642410 4889642418 488b442414 f30f6f07 f30f7f0424 660fefc0 f30f7f00 4883c420 c3",
            nil,
            "missing zeroization"
        ],
        [
            "aarch64",
            "ff8300d1 e1030091 e10b00f9 e2434039 0000c03d e003803d 00e4006f 4000803d ff830091 c0035fd6",
            nil,
            "missing zeroization"
        ],
        [
            "aarch64",
            "ff8300d1 e1030091 e17f01a9 e20f40f9 0000c03d e003803d 00e4006f 4000803d ff830091 c0035fd6",
            nil,
            "missing zeroization"
        ],
        ["aarch64", "200040f9 4000c1da 400000b4 c0035fd6 c0035fd6", nil, "pointer authentication"],
        ["aarch64", "200040f9 4010c1da 400000b4 c0035fd6 c0035fd6", nil, "pointer authentication"],
        ["aarch64", "0000c03d 01e4006f 2068204e 01e4006f c0035fd6", nil, "secret left in v0"],
        ["aarch64", "0000c03d 01e4006f 2068204e 00e4006f 01e4006f c0035fd6", true, ""],
        [
            "aarch64",
            "0000c03d 01e4006f 02e4006f 20ec220e 01e4006f 02e4006f c0035fd6",
            nil,
            "secret left in v0"
        ],
        [
            "aarch64",
            "0000c03d 01e4006f 02e4006f 20eca20e 01e4006f 02e4006f c0035fd6",
            nil,
            "secret left in v0"
        ],
        ["x86-64", "488b07 31c9 660f8500000000 c3", nil, "operand-size prefixed"],
        ["x86-64", "66eb00 c3", nil, "operand-size prefixed"],
        ["x86-64", "66c3", nil, "operand-size prefixed"],
        ["x86-64", "f3c3", true, ""],
        ["x86-64", "31c9 480f8500000000 c3", true, ""],
        ["x86-64", "488b0f 48d3e0 c3", nil, "secret variable shift count"],
        ["x86-64", "b903000000 488b07 48d3e0 c3", true, ""],
        ["aarch64", "020040f9 2020c29a c0035fd6", nil, "secret variable shift count"],
        ["aarch64", "010040f9 620080d2 2020c29a c0035fd6", true, ""]
    ].

%% True when some message of errs contains needle.
% -spec xcl_errs_has(any(), string()) -> boolean().
xcl_errs_has(Errs, Needle) ->
    case (Errs =:= nil orelse Errs =:= []) of
        true -> nil;
        false -> case (string_find(al_car(Errs), Needle, 0) >= 0) of
            true -> true;
            false -> xcl_errs_has(al_cdr(Errs), Needle)
        end
    end.

%% Run the units: (pair ok-p "<passed>/<total>" or the failing unit).
% -spec xcl_selftest_loop(any(), integer()) -> any().
xcl_selftest_loop(Cases, N) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> al_cons(true, (al_str(N) ++ "/" ++ al_str(N)));
        false ->
            C = al_car(Cases),
            Code = xcl_unhex(al_nth(1, C), 0, nil),
            Pol = case (xav_list_len(C) > 4) of
                true -> xcl_policy(al_nth(0, C), al_nth(4, C));
                false -> al_vec([2, 0])
            end,
            R = xcl_audit(Code, 0, al_len(Code), 4194304, al_nth(0, C), "unit", Pol),
            Ok = case al_truthy(al_nth(2, C)) of
                true -> al_at(R, 0);
                false ->
                    case (not al_truthy(al_at(R, 0))) of
                        true ->
                            xcl_errs_has(al_at(R, 1), al_nth(3, C));
                        false -> nil
                    end
            end,
            case al_truthy(Ok) of
                true -> xcl_selftest_loop(al_cdr(Cases), al_wrap((N + 1)));
                false -> al_cons(nil, (al_nth(0, C) ++ " " ++ al_nth(1, C)))
            end
    end.

%% Leaf auditor and CT jump-table overflow regression self-test entry used by `alien-ir-verify --self-test`.
xcl_selftest() ->
    JtblOk = ((xcb_digits("1152921504606846975", 0, 0) =:= 1152921504606846975) andalso
        al_null(xcb_digits("1152921504606846976", 0, 0)) andalso
        al_null(xcb_digits("2305843009213693953", 0, 0)) andalso
        (xcb_jtbl_idxs(al_put(al_put(#{}, "lmap", al_put(#{}, 1, 10)), "jtbls", [["t" | ["2305843009213693953"]]])) =:= bad)),
    case (not al_truthy(JtblOk)) of
        true -> al_cons(nil, "xcb-digits 61-bit overflow wraparound regression");
        false -> case (not al_truthy(xcb_coord_selftest_ok_p())) of
            true -> al_cons(nil, "xcb 61-bit checked stack-coordinate regression");
            false -> xcl_selftest_loop(xcl_unit_cases(), 0)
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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

