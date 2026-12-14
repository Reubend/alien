% [Alien pure view (erlang) | 133 fns, 0 structs | 4 effectful]
-module(alien_mod).
-export([xav_fp_decode_one/4, xav_fpre_verify_image_form/4, xav_fpre_verify_image_files/4, xav_fpre_decoder_unit_tests/0]).

%% Read unsigned byte at offset `p` in `s`.
% local
% -spec xav_fp_u8(string(), integer()) -> integer().
xav_fp_u8(S, P) ->
    al_at(S, P).

%% Read signed 8-bit integer at offset `p` in `s`.
% local
% -spec xav_fp_i8(string(), integer()) -> integer().
xav_fp_i8(S, P) ->
    B = al_at(S, P),
    case (B >= 128) of
        true -> al_wrap((B - 256));
        false -> B
    end.

%% Read unsigned 32-bit little-endian integer at offset `p` in `s`.
% local
% -spec xav_fp_u32(string(), integer()) -> integer().
xav_fp_u32(S, P) ->
    (al_at(S, P) bor (al_wrap((al_at(S, al_wrap((P + 1))) bsl 8)) bor (al_wrap((al_at(S, al_wrap((P + 2))) bsl 16)) bor al_wrap((al_at(S, al_wrap((P + 3))) bsl 24))))).

%% Read signed 32-bit little-endian integer at offset `p` in `s`.
% local
% -spec xav_fp_i32(string(), integer()) -> integer().
xav_fp_i32(S, P) ->
    U = xav_fp_u32(S, P),
    case (U >= 2147483648) of
        true -> al_wrap((U - 4294967296));
        false -> U
    end.

%% Read unsigned 64-bit little-endian word at offset `p` in `s` (returns big int if >= 2^61).
% local
% -spec xav_fp_u64(string(), integer()) -> any().
xav_fp_u64(S, P) ->
    (xav_fp_u32(S, P) + (xav_fp_u32(S, al_wrap((P + 4))) * 4294967296)).

%% Convert a raw byte string to lowercase hexadecimal.
% local
% -spec xav_fp_hex_loop(string(), integer(), integer(), list()) -> string().
xav_fp_hex_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> string_join(lists:reverse(Acc), "");
        false ->
            B = al_at(S, I),
            Dig = "0123456789abcdef",
            Hi = al_sub(Dig, (B bsr 4), al_wrap(((B bsr 4) + 1))),
            Lo = al_sub(Dig, (B band 15), al_wrap(((B band 15) + 1))),
            xav_fp_hex_loop(S, al_wrap((I + 1)), N, al_cons((Hi ++ Lo), Acc))
    end.

%% Genuine SHA-256 lowercase 64-char hex digest of raw bytes `s` for item MACH-SHA binding.
% local
% -spec xav_fp_sha256_hex(string()) -> string().
xav_fp_sha256_hex(S) ->
    xav_fp_hex_loop(sha256(S), 0, 32, nil).

%% Decode one hex nibble character to 0..15.
% local
% -spec xav_fp_hex_nib(integer()) -> integer().
xav_fp_hex_nib(C) ->
    case ((C >= 48) andalso (C =< 57)) of
        true -> al_wrap((C - 48));
        false -> case ((C >= 97) andalso (C =< 102)) of
            true -> al_wrap((C - 87));
            false -> al_wrap((C - 55))
        end
    end.

%% Binary search sorted item vector `#(name kind start end extra sha edges)` for `va` in `[start, end)`.
% local
% -spec xav_fp_find_item(list(), integer(), integer(), integer()) -> any().
xav_fp_find_item(Iv, Lo, Hi, Va) ->
    case (Lo >= Hi) of
        true -> nil;
        false ->
            Mid = (al_wrap((Lo + Hi)) bsr 1),
            It = al_at(Iv, Mid),
            St = al_at(It, 2),
            En = al_at(It, 3),
            case (Va < St) of
                true -> xav_fp_find_item(Iv, Lo, Mid, Va);
                false -> case (Va >= En) of
                    true -> xav_fp_find_item(Iv, al_wrap((Mid + 1)), Hi, Va);
                    false -> It
                end
            end
    end.

%% True when `va` lies inside the 8-byte flag word `[g, g + 8)`.
% local
% -spec xav_fp_in_flag_p(any(), integer()) -> boolean().
xav_fp_in_flag_p(Va, G) ->
    ((Va >= G) andalso (Va < (G + 8))).

%% True when `[va, va + w)` overlaps `[g, g + 8)`.
% local
% -spec xav_fp_overlap_flag_p(any(), integer(), integer()) -> boolean().
xav_fp_overlap_flag_p(Va, W, G) ->
    ((Va < (G + 8)) andalso ((Va + W) > G)).

%% True when bytes `[p, end)` of `s` are decoded x86-64 alignment padding (nop, 66 90, 0f 1f ..., int3).
% local
% -spec xav_fp_pad_bytes_p(string(), integer(), integer()) -> boolean().
xav_fp_pad_bytes_p(S, P, End) ->
    case (P >= End) of
        true -> true;
        false ->
            B0 = al_at(S, P),
            case ((B0 =:= 144) orelse (B0 =:= 204)) of
                true -> xav_fp_pad_bytes_p(S, al_wrap((P + 1)), End);
                false -> case ((B0 =:= 102) andalso (al_wrap((P + 1)) < End) andalso (al_at(S, al_wrap((P + 1))) =:= 144)) of
                    true -> xav_fp_pad_bytes_p(S, al_wrap((P + 2)), End);
                    false -> case ((B0 =:= 15) andalso (al_wrap((P + 2)) < End) andalso (al_at(S, al_wrap((P + 1))) =:= 31)) of
                        true -> Mrm = al_at(S, al_wrap((P + 2))),
                        Mod = (Mrm bsr 6),
                        Rm = (Mrm band 7),
                        Sib = case ((Mod < 3) andalso (Rm =:= 4)) of
                            true -> 1;
                            false -> 0
                        end,
                        Disp = case (Mod =:= 1) of
                            true -> 1;
                            false -> case ((Mod =:= 2) orelse ((Mod =:= 0) andalso (Rm =:= 5))) of
                                true -> 4;
                                false -> 0
                            end
                        end,
                        Nxt = al_wrap((P + al_wrap((3 + al_wrap((Sib + Disp)))))),
                        case (Nxt =< End) of
                            true -> xav_fp_pad_bytes_p(S, Nxt, End);
                            false -> nil
                        end;
                        false -> case ((B0 =:= 102) andalso
                            (al_wrap((P + 2)) < End) andalso
                            (al_at(S, al_wrap((P + 1))) =:= 15) andalso
                            (al_at(S, al_wrap((P + 2))) =:= 31)) of
                            true -> xav_fp_pad_bytes_p(S, al_wrap((P + 1)), End);
                            false -> case ((B0 =:= 102) andalso
                                (al_wrap((P + 3)) < End) andalso
                                (al_at(S, al_wrap((P + 1))) =:= 46) andalso
                                (al_at(S, al_wrap((P + 2))) =:= 15) andalso
                                (al_at(S, al_wrap((P + 3))) =:= 31)) of
                                true -> xav_fp_pad_bytes_p(S, al_wrap((P + 2)), End);
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% True when padding bytes `[p, end)` can fall through (no `int3` byte 0xCC in the padding span).
% local
% -spec xav_fp_pad_falls_through_p(string(), integer(), integer()) -> boolean().
xav_fp_pad_falls_through_p(S, P, End) ->
    case (P >= End) of
        true -> true;
        false -> case (al_at(S, P) =:= 204) of
            true -> nil;
            false -> xav_fp_pad_falls_through_p(S, al_wrap((P + 1)), End)
        end
    end.

%% Canonical 527-byte hex skeleton of `m4b_detect_cpu_features` with zeroed 4-byte open relocation fields.
% local
% -spec xav_fp_det_canon_hex() -> string().
xav_fp_det_canon_hex() ->
    ("e80000000053b8000000004889050000000048890500000000488905000000000fa24989c04983f8010f82de010000b8010000000fa24989c94d89ca" ++ "4981e2000000384981fa00000038755a4831c90f01d04883e0064883f806754a4c8b1d000000004983fb007431498b0b4983c3084883f90074244c8d" ++ "1500000000480fb601490fb6124839d075df4883f80074164883c1014983c201ebe3b801000000488905000000004983f8070f825d0100004d89ca49" ++ "81e2001000184981fa001000180f85af0000004831c90f01d04883e0064883f8060f859b000000b8070000004831c90fa2f6c3200f84880000004c8b" ++ "1d000000004983fb007431498b0b4983c3084883f90074244c8d1500000000480fb601490fb6124839d075df4883f80074544883c1014983c201ebe3" ++ "4c8b1d000000004983fb007431498b0b4983c3084883f90074244c8d1500000000480fb601490fb6124839d075df4883f80074164883c1014983c201" ++ "ebe3b801000000488905000000004d89ca4981e2000208004981fa000208000f8580000000b8070000004831c90fa248f7c3000000200f8469000000" ++ "4c8b05000000004983f80074504d8b084983f90074474983c0084c8d150000000041bb100000004983fb00741b490fb601490fb6124839d075d34983" ++ "c1014983c2014983eb01ebdf490fb6014883f831750b490fb641014883f800740cb801000000488905000000005bc3").

%% Open 4-byte relocation field offsets within the 527-byte `m4b_detect_cpu_features` body.
% local
% -spec xav_fp_det_open_offs() -> list().
xav_fp_det_open_offs() ->
    [1, 14, 21, 28, 95, 121, 162, 241, 267, 303, 329, 370, 423, 449, 521].

%% Canonical 408-byte hex skeleton of `m4b_detect_sse42` with zeroed 4-byte open fields at offsets 33, 180, 197, 374.
% local
% -spec xav_fp_sse42_canon_hex() -> string().
xav_fp_sse42_canon_hex() ->
    ("53b8010000004831c90fa25bb80200000048f7c1000010000f84550100004c8b05000000004983f800745c4d8b084983f90074534983c0084c8d153c" ++ "01000041bb0f0000004983fb00741b490fb601490fb6124839d075d34983c1014983c2014983eb01ebdf490fb6014883f83175bb490fb641014883f8" ++ "007402ebaeb802000000e9ec000000b801000000f6c1020f84de000000b8030000004989ca4981e2000000184981fa000000180f85c20000004c8b05" ++ "0000000041f6c0080f85ac0000004c8b05000000004983f80074594d8b084983f90074504983c0084c8d15a700000041bb0e0000004983fb00741b49" ++ "0fb601490fb6124839d075d34983c1014983c2014983eb01ebdf490fb6014883f83175bb490fb641014883f8007402ebaeb803000000eb4b53b80000" ++ "00000fa24883f80772304831c90f01d04883e0064883f8067520b8070000004831c90fa2f6c320741148f7c10004000074085bb807000000eb0d5bb8" ++ "03000000eb05b80b00000048890500000000c3414c49454e5f4e4f5f53534534323d414c49454e5f4e4f5f415658323d").

%% True when offset `i` lies inside one of the 4-byte open relocation fields `opens`.
% local
% -spec xav_fp_in_open_p(integer(), list()) -> boolean().
xav_fp_in_open_p(I, Opens) ->
    case (Opens =:= nil orelse Opens =:= []) of
        true -> nil;
        false -> case ((I >= al_car(Opens)) andalso (I < al_wrap((al_car(Opens) + 4)))) of
            true -> true;
            false -> xav_fp_in_open_p(I, al_cdr(Opens))
        end
    end.

%% Compare every pinned byte of a skeleton of length `n` against hex string `hex`, skipping `opens`.
% local
% -spec xav_fp_match_skel(string(), integer(), string(), list(), integer(), integer()) -> boolean().
xav_fp_match_skel(Elf, Foff, Hex, Opens, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xav_fp_in_open_p(I, Opens)) of
            true -> xav_fp_match_skel(Elf, Foff, Hex, Opens, al_wrap((I + 1)), N);
            false -> Want = (al_wrap((xav_fp_hex_nib(al_at(Hex, al_wrap((2 * I)))) bsl 4)) bor xav_fp_hex_nib(al_at(Hex, al_wrap((al_wrap((2 * I)) + 1))))),
            case (al_at(Elf, al_wrap((Foff + I))) =:= Want) of
                true -> xav_fp_match_skel(Elf, Foff, Hex, Opens, al_wrap((I + 1)), N);
                false -> nil
            end
        end
    end.

%% Resolve a 4-byte RIP-relative displacement at offset `off` inside an item starting at `va`/`foff`.
% local
% -spec xav_fp_det_rip(string(), integer(), integer(), integer()) -> integer().
xav_fp_det_rip(Elf, Va, Foff, Off) ->
    al_wrap((al_wrap((Va + al_wrap((Off + 4)))) + xav_fp_i32(Elf, al_wrap((Foff + Off))))).

%% Verify pinned 408-byte `m4b_detect_sse42` body and its four open fields (`rt_cli_envp` x2, `rt_has_sse42` x2).
% local
% -spec xav_fp_check_sse42(string(), integer(), integer(), integer(), any(), integer(), integer(), integer(), integer()) -> string().
xav_fp_check_sse42(Elf, Vbase, Dv, FbEnd, SseIt, EnvpVa, GFma, GF16, GSha) ->
    case ((SseIt =:= nil orelse SseIt =:= []) orelse (not (al_at(SseIt, 1) =:= stub))) of
        true -> "missing canonical m4b_detect_sse42 stub";
        false ->
            Va = al_at(SseIt, 2),
            En = al_at(SseIt, 3),
            Foff = al_wrap((Va - Vbase)),
            case (not (al_wrap((En - Va)) =:= 408)) of
                true -> "m4b_detect_sse42 length differs from canonical 408 bytes";
                false -> case (not al_truthy(xav_fp_match_skel(Elf, Foff, xav_fp_sse42_canon_hex(), [33, 180, 197, 374], 0, 408))) of
                    true -> "m4b_detect_sse42 bytes or internal CFG differ from canonical";
                    false -> E1Va = xav_fp_det_rip(Elf, Va, Foff, 33),
                    GSseR = xav_fp_det_rip(Elf, Va, Foff, 180),
                    E2Va = xav_fp_det_rip(Elf, Va, Foff, 197),
                    GSse = xav_fp_det_rip(Elf, Va, Foff, 374),
                    case ((not (E1Va =:= EnvpVa)) orelse (not (E2Va =:= EnvpVa))) of
                        true -> "m4b_detect_sse42 rt_cli_envp target disagrees with detector";
                        false -> case (not (GSseR =:= GSse)) of
                            true -> "m4b_detect_sse42 rt_has_sse42 load and store targets disagree";
                            false -> case (not ((GSse band 7) =:= 0)) of
                                true -> "m4b_detect_sse42 flag word is not 8-byte aligned";
                                false -> case ((GSse < Dv) orelse (al_wrap((GSse + 8)) > FbEnd)) of
                                    true -> "m4b_detect_sse42 flag word is not file-backed in RW data";
                                    false -> case ((GSse =:= GFma) orelse (GSse =:= GF16) orelse (GSse =:= GSha)) of
                                        true -> "m4b_detect_sse42 flag word overlaps FMA/F16C/SHA-NI guard flags";
                                        false -> ""
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Verify canonical `m4b_detect_cpu_features` + its sole callee `m4b_detect_sse42`; return `#(err g-fma g-f16 g-sha sse-st)`.
% local
% -spec xav_fp_check_detector(string(), integer(), integer(), integer(), integer(), integer(), list(), integer(), list()) -> list().
xav_fp_check_detector(Elf, Vbase, DataOff, Dv, DataFilesz, DataMemsz, Iv, Niv, DetIt) ->
    Va = al_at(DetIt, 2),
    En = al_at(DetIt, 3),
    Foff = al_wrap((Va - Vbase)),
    RwEnd = al_wrap((Dv + DataMemsz)),
    FbEnd = al_wrap((Dv + DataFilesz)),
    case (not (al_wrap((En - Va)) =:= 527)) of
        true -> al_vec(["m4b_detect_cpu_features length differs from canonical 527 bytes", 0, 0, 0, 0]);
        false -> case (not al_truthy(xav_fp_match_skel(Elf, Foff, xav_fp_det_canon_hex(), xav_fp_det_open_offs(), 0, 527))) of
            true -> al_vec([
                "m4b_detect_cpu_features bytes or internal CFG displacements differ from canonical",
                0,
                0,
                0,
                0
            ]);
            false -> SseVa = xav_fp_det_rip(Elf, Va, Foff, 1),
            SseIt = xav_fp_find_item(Iv, 0, Niv, SseVa),
            ZFma = xav_fp_det_rip(Elf, Va, Foff, 14),
            ZF16 = xav_fp_det_rip(Elf, Va, Foff, 21),
            ZSha = xav_fp_det_rip(Elf, Va, Foff, 28),
            GF16 = xav_fp_det_rip(Elf, Va, Foff, 162),
            GFma = xav_fp_det_rip(Elf, Va, Foff, 370),
            GSha = xav_fp_det_rip(Elf, Va, Foff, 521),
            E1 = xav_fp_det_rip(Elf, Va, Foff, 95),
            E2 = xav_fp_det_rip(Elf, Va, Foff, 241),
            E3 = xav_fp_det_rip(Elf, Va, Foff, 303),
            E4 = xav_fp_det_rip(Elf, Va, Foff, 423),
            S1 = xav_fp_det_rip(Elf, Va, Foff, 121),
            S2 = xav_fp_det_rip(Elf, Va, Foff, 267),
            S3 = xav_fp_det_rip(Elf, Va, Foff, 329),
            S4 = xav_fp_det_rip(Elf, Va, Foff, 449),
            case ((SseIt =:= nil orelse SseIt =:= []) orelse (not (SseVa =:= al_at(SseIt, 2)))) of
                true -> al_vec(["m4b_detect_cpu_features leading call does not target a stub start", 0, 0, 0, 0]);
                false -> case (not ((ZFma =:= GFma) andalso (ZF16 =:= GF16) andalso (ZSha =:= GSha))) of
                    true -> al_vec(["m4b_detect_cpu_features zero-store and set-to-1 store targets disagree", 0, 0, 0, 0]);
                    false -> case (not ((E1 =:= E2) andalso (E2 =:= E3) andalso (E3 =:= E4))) of
                        true -> al_vec(["m4b_detect_cpu_features rt_cli_envp loads disagree", 0, 0, 0, 0]);
                        false -> case (not (((GFma band 7) =:= 0) andalso ((GF16 band 7) =:= 0) andalso ((GSha band 7) =:= 0))) of
                            true -> al_vec(["detector flag word is not 8-byte aligned", 0, 0, 0, 0]);
                            false -> case (not ((GFma >= Dv) andalso
                                (al_wrap((GFma + 8)) =< FbEnd) andalso
                                (GF16 >= Dv) andalso
                                (al_wrap((GF16 + 8)) =< FbEnd) andalso
                                (GSha >= Dv) andalso
                                (al_wrap((GSha + 8)) =< FbEnd))) of
                                true -> al_vec(["detector flag word is not file-backed in RW data", 0, 0, 0, 0]);
                                false -> case ((GFma =:= GF16) orelse (GFma =:= GSha) orelse (GF16 =:= GSha)) of
                                    true -> al_vec(["detector flag words overlap each other", 0, 0, 0, 0]);
                                    false -> case (al_truthy(xav_fp_in_flag_p(E1, GFma)) orelse
                                        al_truthy(xav_fp_in_flag_p(E1, GF16)) orelse
                                        al_truthy(xav_fp_in_flag_p(S1, GFma)) orelse
                                        al_truthy(xav_fp_in_flag_p(S1, GF16)) orelse
                                        al_truthy(xav_fp_in_flag_p(S2, GFma)) orelse
                                        al_truthy(xav_fp_in_flag_p(S2, GF16)) orelse
                                        al_truthy(xav_fp_in_flag_p(S3, GFma)) orelse
                                        al_truthy(xav_fp_in_flag_p(S3, GF16)) orelse
                                        al_truthy(xav_fp_in_flag_p(S4, GFma)) orelse
                                        al_truthy(xav_fp_in_flag_p(S4, GF16)) orelse
                                        (E1 < Dv) orelse
                                        (E1 >= RwEnd) orelse
                                        (S1 < Dv) orelse
                                        (S1 >= RwEnd) orelse
                                        (S2 < Dv) orelse
                                        (S2 >= RwEnd) orelse
                                        (S3 < Dv) orelse
                                        (S3 >= RwEnd) orelse
                                        (S4 < Dv) orelse
                                        (S4 >= RwEnd)) of
                                        true -> al_vec(["detector envp or override string reference overlaps a flag or leaves RW data", 0, 0, 0, 0]);
                                        false -> case (not ((xav_fp_u64(Elf, al_wrap((DataOff + al_wrap((GFma - Dv))))) =:= 0) andalso
                                            (xav_fp_u64(Elf, al_wrap((DataOff + al_wrap((GF16 - Dv))))) =:= 0))) of
                                            true -> al_vec(["detector flag word is nonzero in initial ELF image bytes", 0, 0, 0, 0]);
                                            false -> Se = xav_fp_check_sse42(Elf, Vbase, Dv, FbEnd, SseIt, E1, GFma, GF16, GSha),
                                            case (Se =:= "") of
                                                true -> al_vec(["", GFma, GF16, GSha, SseVa]);
                                                false -> al_vec([Se, 0, 0, 0, 0])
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

%% Locate the single canonical detector item reached by a direct `call` from `_start` (never by name string).
% local
% -spec xav_fp_find_det_from_start(list(), integer(), integer(), list(), integer(), string(), integer()) -> any().
xav_fp_find_det_from_start(Insts, I, N, Iv, Niv, Elf, Vbase) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Kd = al_at(Ins, 2),
            Tgt = al_at(Ins, 3),
            case (Kd =:= call) of
                true ->
                    Tit = xav_fp_find_item(Iv, 0, Niv, Tgt),
                    case ((not (Tit =:= nil orelse Tit =:= [])) andalso
                        (al_at(Tit, 1) =:= stub) andalso
                        (Tgt =:= al_at(Tit, 2)) andalso
                        (al_wrap((al_at(Tit, 3) - al_at(Tit, 2))) =:= 527) andalso
                        al_truthy(xav_fp_match_skel(
                            Elf,
                            al_wrap((al_at(Tit, 2) - Vbase)),
                            xav_fp_det_canon_hex(),
                            xav_fp_det_open_offs(),
                            0,
                            527
                        ))) of
                        true -> Tit;
                        false -> xav_fp_find_det_from_start(Insts, al_wrap((I + 1)), N, Iv, Niv, Elf, Vbase)
                    end;
                false -> xav_fp_find_det_from_start(Insts, al_wrap((I + 1)), N, Iv, Niv, Elf, Vbase)
            end
    end.

%% Validate `(data-objs ...)` bounds, disjointness, unique names (disjoint from `iset`), and map `sym -> (base . size)`.
% local
% -spec xav_fp_parse_data_objs(list(), integer(), integer(), integer(), map(), map(), list()) -> list().
xav_fp_parse_data_objs(Objs, Dv, RwEnd, PrevEnd, Iset, M, Ranges) ->
    case (Objs =:= nil orelse Objs =:= []) of
        true -> al_vec(["", M, lists:reverse(Ranges)]);
        false ->
            O = al_car(Objs),
            case (not ((is_list(O) andalso O =/= []) andalso
                (xav_list_len(O) =:= 3) andalso
                is_list(al_nth(0, O)) andalso
                al_truthy(fixnump(al_nth(1, O))) andalso
                al_truthy(fixnump(al_nth(2, O))))) of
                true -> al_vec(["malformed data-objs entry", M, nil]);
                false ->
                    Nm = al_nth(0, O),
                    Base = al_nth(1, O),
                    Sz = al_nth(2, O),
                    En = al_wrap((Base + Sz)),
                    case maps:is_key(Nm, M) of
                        true -> al_vec([("duplicate data-objs entry name: " ++ Nm), M, nil]);
                        false -> case maps:is_key(Nm, Iset) of
                            true -> al_vec([("data-objs entry name collides with code item: " ++ Nm), M, nil]);
                            false -> case ((Sz < 0) orelse (Base < Dv) orelse (En > RwEnd)) of
                                true -> al_vec([("data-objs entry out of RW segment bounds: " ++ Nm), M, nil]);
                                false -> case ((Sz > 0) andalso (Base < PrevEnd)) of
                                    true -> al_vec([("data-objs entry overlaps a preceding object: " ++ Nm), M, nil]);
                                    false -> xav_fp_parse_data_objs(
                                        al_cdr(Objs),
                                        Dv,
                                        RwEnd,
                                        case (Sz > 0) of
                                            true -> En;
                                            false -> PrevEnd
                                        end,
                                        Iset,
                                        al_put(M, Nm, al_cons(Base, Sz)),
                                        case (Sz > 0) of
                                            true -> al_cons(al_cons(Base, En), Ranges);
                                            false -> Ranges
                                        end
                                    )
                                end
                            end
                        end
                    end
            end
    end.

%% Rebuild relocated runtime BSS `(sym base size)` entries from `rt-bss-lbls` (`((sym off) ...)`) and `rt-bss-base`.
% local
% -spec xav_fp_build_rt_bss_objs(list(), integer(), integer(), list()) -> list().
xav_fp_build_rt_bss_objs(Lbls, RtBssBase, RtBssSize, Acc) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Lbls),
            Nxt = al_cdr(Lbls),
            Off = al_nth(1, E),
            End = case (Nxt =:= nil orelse Nxt =:= []) of
                true -> RtBssSize;
                false -> al_nth(1, al_car(Nxt))
            end,
            xav_fp_build_rt_bss_objs(
                Nxt,
                RtBssBase,
                RtBssSize,
                al_cons([al_nth(0, E), al_wrap((RtBssBase + Off)), al_wrap((End - Off))], Acc)
            )
    end.

%% Check that list `xs` starts with exact prefix `pfx`, returning `(ok . remainder)`.
% local
% -spec xav_fp_match_prefix(list(), list()) -> {boolean(), list()}.
xav_fp_match_prefix(Xs, Pfx) ->
    case (Pfx =:= nil orelse Pfx =:= []) of
        true -> al_cons(true, Xs);
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> [nil];
            false -> case (al_car(Xs) =:= al_car(Pfx)) of
                true -> xav_fp_match_prefix(al_cdr(Xs), al_cdr(Pfx));
                false -> [nil]
            end
        end
    end.

%% Check that middle user data-objs lie strictly in `[min-va, max-va]` and end with exact `suffix`.
% local
% -spec xav_fp_check_mid_and_suffix(list(), integer(), integer(), integer(), integer(), list()) -> string().
xav_fp_check_mid_and_suffix(Xs, Nrem, Nsuf, MinVa, MaxVa, Suf) ->
    case (Nrem < Nsuf) of
        true -> "data-objs missing relocated runtime BSS suffix";
        false -> case (Nrem =:= Nsuf) of
            true -> case (Xs =:= Suf) of
                true -> "";
                false -> "data-objs relocated runtime BSS entries do not match rebuilt layout"
            end;
            false -> O = al_car(Xs),
            Base = al_nth(1, O),
            Sz = al_nth(2, O),
            case ((Base < MinVa) orelse (al_wrap((Base + Sz)) > MaxVa)) of
                true -> ("data-objs user entry overlaps runtime region: " ++ al_nth(0, O));
                false -> xav_fp_check_mid_and_suffix(al_cdr(Xs), al_wrap((Nrem - 1)), Nsuf, MinVa, MaxVa, Suf)
            end
        end
    end.

%% Verify `data-objs` against independently rebuilt runtime file-backed + relocated BSS objects and detector flags.
% local
% -spec xav_fp_check_grounded_dobjs(list(), map(), integer(), integer(), integer(), list(), integer(), integer(), list(), integer(), integer(), integer()) -> string().
xav_fp_check_grounded_dobjs(Dobjs, M, Dv, FbEnd, RwEnd, RtFb, Rtdsz, RtBssSz, RtBssLbls, GFma, GF16, GSha) ->
    Pr = xav_fp_match_prefix(Dobjs, RtFb),
    RtBssBase = al_wrap((RwEnd - RtBssSz)),
    WantSuf = xav_fp_build_rt_bss_objs(RtBssLbls, RtBssBase, RtBssSz, nil),
    Fma = maps:get("rt_has_avx2_fma", M, nil),
    F16 = maps:get("rt_has_f16c", M, nil),
    Sha = maps:get("rt_has_sha_ni", M, nil),
    S41 = maps:get("rt_has_sse41", M, nil),
    A512 = maps:get("rt_has_avx512vl_dq", M, nil),
    Rs = maps:get("rt_static_roots_start", M, nil),
    Re = maps:get("rt_static_roots_end", M, nil),
    case (not al_truthy(al_car(Pr))) of
        true -> "data-objs runtime file-backed prefix does not match rebuilt runtime data layout";
        false -> case (RtBssBase < FbEnd) of
            true -> "data-objs relocated runtime BSS extends into file-backed data";
            false -> case ((Fma =:= nil orelse Fma =:= []) orelse
                (not (al_car(Fma) =:= GFma)) orelse
                (not (al_cdr(Fma) =:= 8))) of
                true -> "data-objs missing dedicated 8-byte rt_has_avx2_fma at detector address";
                false -> case ((F16 =:= nil orelse F16 =:= []) orelse
                    (not (al_car(F16) =:= GF16)) orelse
                    (not (al_cdr(F16) =:= 8))) of
                    true -> "data-objs missing dedicated 8-byte rt_has_f16c at detector address";
                    false -> case ((Sha =:= nil orelse Sha =:= []) orelse
                        (not (al_car(Sha) =:= GSha)) orelse
                        (not (al_cdr(Sha) =:= 8))) of
                        true -> "data-objs missing dedicated 8-byte rt_has_sha_ni at detector address";
                        false -> case ((not (S41 =:= nil orelse S41 =:= [])) andalso
                            ((not (al_cdr(S41) =:= 8)) orelse
                                (not ((al_car(S41) band 7) =:= 0)) orelse
                                (al_car(S41) < Dv) orelse
                                (al_wrap((al_car(S41) + 8)) > FbEnd) orelse
                                (al_car(S41) =:= GFma) orelse
                                (al_car(S41) =:= GF16) orelse
                                (al_car(S41) =:= GSha))) of
                            true -> "data-objs invalid rt_has_sse41 guard flag entry";
                            false -> case ((not (A512 =:= nil orelse A512 =:= [])) andalso
                                ((not (al_cdr(A512) =:= 8)) orelse
                                    (not ((al_car(A512) band 7) =:= 0)) orelse
                                    (al_car(A512) < Dv) orelse
                                    (al_wrap((al_car(A512) + 8)) > FbEnd) orelse
                                    (al_car(A512) =:= GFma) orelse
                                    (al_car(A512) =:= GF16) orelse
                                    (al_car(A512) =:= GSha) orelse
                                    ((not (S41 =:= nil orelse S41 =:= [])) andalso (al_car(A512) =:= al_car(S41))))) of
                                true -> "data-objs invalid rt_has_avx512vl_dq guard flag entry";
                                false -> case ((is_list(Rs) andalso Rs =/= []) andalso
                                    (is_list(Re) andalso Re =/= []) andalso
                                    (((GFma >= al_car(Rs)) andalso (GFma < al_car(Re))) orelse
                                        ((GF16 >= al_car(Rs)) andalso (GF16 < al_car(Re))) orelse
                                        ((not (S41 =:= nil orelse S41 =:= [])) andalso
                                            (al_car(S41) >= al_car(Rs)) andalso
                                            (al_car(S41) < al_car(Re))) orelse
                                        ((not (A512 =:= nil orelse A512 =:= [])) andalso
                                            (al_car(A512) >= al_car(Rs)) andalso
                                            (al_car(A512) < al_car(Re))))) of
                                    true -> "guard flag lies inside GC static root range";
                                    false -> xav_fp_check_mid_and_suffix(
                                        al_cdr(Pr),
                                        xav_list_len(al_cdr(Pr)),
                                        xav_list_len(WantSuf),
                                        al_wrap((Dv + Rtdsz)),
                                        RtBssBase,
                                        WantSuf
                                    )
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when `va` lies inside `[base, end]` of some nonempty object in `ranges` (one-past-end permitted).
% local
% -spec xav_fp_in_data_objs_p(list(), integer()) -> boolean().
xav_fp_in_data_objs_p(Ranges, Va) ->
    case (Ranges =:= nil orelse Ranges =:= []) of
        true -> nil;
        false -> case ((Va >= al_car(al_car(Ranges))) andalso (Va =< al_cdr(al_car(Ranges)))) of
            true -> true;
            false -> xav_fp_in_data_objs_p(al_cdr(Ranges), Va)
        end
    end.

%% Scan every 8-aligned word of `[data-off, data-off + (data-filesz & ~7))`, returning `#(err scan-list)`.
% local
% -spec xav_fp_scan_s_loop(string(), integer(), integer(), integer(), integer(), list(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), list()) -> list().
xav_fp_scan_s_loop(Elf, Doff, Dv, J, End, Iv, Niv, Vbase, TextEnd, GFma, GF16, GS41, G512, Acc) ->
    case (J >= End) of
        true -> al_vec(["", lists:reverse(Acc)]);
        false ->
            W = xav_fp_u64(Elf, al_wrap((Doff + J))),
            case (al_truthy(xav_fp_in_flag_p(W, GFma)) orelse
                al_truthy(xav_fp_in_flag_p(W, GF16)) orelse
                ((GS41 > 0) andalso al_truthy(xav_fp_in_flag_p(W, GS41))) orelse
                ((G512 > 0) andalso al_truthy(xav_fp_in_flag_p(W, G512)))) of
                true -> al_vec([("data word at " ++ al_str(al_wrap((Dv + J))) ++ " names a guard flag address"), nil]);
                false -> case ((W >= Vbase) andalso (W < al_wrap((Vbase + 192)))) of
                    true -> al_vec([("data word at " ++ al_str(al_wrap((Dv + J))) ++ " points into ELF header prefix"), nil]);
                    false -> case ((W >= al_wrap((Vbase + 192))) andalso (W < al_wrap((Vbase + TextEnd)))) of
                        true -> It = xav_fp_find_item(Iv, 0, Niv, W),
                        case (It =:= nil orelse It =:= []) of
                            true -> al_vec([("data word at " ++ al_str(al_wrap((Dv + J))) ++ " points into an alignment gap"), nil]);
                            false ->
                                xav_fp_scan_s_loop(
                                    Elf,
                                    Doff,
                                    Dv,
                                    al_wrap((J + 8)),
                                    End,
                                    Iv,
                                    Niv,
                                    Vbase,
                                    TextEnd,
                                    GFma,
                                    GF16,
                                    GS41,
                                    G512,
                                    al_cons([al_wrap((Dv + J)), al_at(It, 0), W], Acc)
                                )
                        end;
                        false -> xav_fp_scan_s_loop(
                            Elf,
                            Doff,
                            Dv,
                            al_wrap((J + 8)),
                            End,
                            Iv,
                            Niv,
                            Vbase,
                            TextEnd,
                            GFma,
                            GF16,
                            GS41,
                            G512,
                            Acc
                        )
                    end
                end
            end
    end.

%% Build `(name va)` label pairs from all items in `iv` and all `(sym base size)` entries in `dobjs`.
% local
% -spec xav_fp_collect_lbl_pairs(list(), integer(), integer(), list(), list()) -> list().
xav_fp_collect_lbl_pairs(Iv, I, N, Dobjs, Acc) ->
    case (I < N) of
        true -> It = al_at(Iv, I),
        xav_fp_collect_lbl_pairs(Iv, al_wrap((I + 1)), N, Dobjs, al_cons([al_at(It, 0), al_at(It, 2)], Acc));
        false -> case (is_list(Dobjs) andalso Dobjs =/= []) of
            true -> O = al_car(Dobjs),
            xav_fp_collect_lbl_pairs(Iv, I, N, al_cdr(Dobjs), al_cons([al_nth(0, O), al_nth(1, O)], Acc));
            false -> lists:reverse(Acc)
        end
    end.

%% Reject raw-byte/data emission ops (`46..50`) or malformed alignment/instruction forms in USER-MIR.
%% Allows pure canonical NOP alignment ops `51` (`(51)`) and `191` (`(191)` or `(191 n)` with `0 <= n <= 31`).
% local
% -spec xav_fp_user_insts_safe_p(list()) -> boolean().
xav_fp_user_insts_safe_p(Insts) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> true;
        false -> case (not (is_list(Insts) andalso Insts =/= [])) of
            true -> nil;
            false -> Ins = al_car(Insts),
            case (not ((is_list(Ins) andalso Ins =/= []) andalso al_truthy(fixnump(al_car(Ins))))) of
                true -> nil;
                false ->
                    Op = al_car(Ins),
                    case ((Op >= 46) andalso (Op =< 50)) of
                        true -> nil;
                        false -> case (Op =:= 51) of
                            true -> case al_null(al_cdr(Ins)) of
                                true -> xav_fp_user_insts_safe_p(al_cdr(Insts));
                                false -> nil
                            end;
                            false -> case (Op =:= 191) of
                                true -> case (al_null(al_cdr(Ins)) orelse
                                    (al_pairp(al_cdr(Ins)) andalso
                                        al_null(al_cdr(al_cdr(Ins))) andalso
                                        al_truthy(fixnump(al_nth(1, Ins))) andalso
                                        (al_nth(1, Ins) >= 0) andalso
                                        (al_nth(1, Ins) =< 31))) of
                                    true -> xav_fp_user_insts_safe_p(al_cdr(Insts));
                                    false -> nil
                                end;
                                false -> xav_fp_user_insts_safe_p(al_cdr(Insts))
                            end
                        end
                    end
            end
        end
    end.

%% Extract `(flbl insts)` pairs from `USER-MIR`, validating list shape and rejecting raw-byte/malformed alignment ops.
% local
% -spec xav_fp_extract_ufns(any(), list()) -> {boolean(), list()}.
xav_fp_extract_ufns(Umir, Acc) ->
    case (Umir =:= nil orelse Umir =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false -> case (not (is_list(Umir) andalso Umir =/= [])) of
            true -> [nil];
            false -> Fe = al_car(Umir),
            case (not ((is_list(Fe) andalso Fe =/= []) andalso
                (xav_list_len(Fe) >= 5) andalso
                is_list(al_nth(0, Fe)) andalso
                al_pairp(al_nth(4, Fe)) andalso
                al_truthy(xav_fp_user_insts_safe_p(al_nth(4, Fe))))) of
                true -> [nil];
                false -> xav_fp_extract_ufns(al_cdr(Umir), al_cons([al_nth(0, Fe), al_nth(4, Fe)], Acc))
            end
        end
    end.

%% Collect `(rt-name start-va)` pairs for all `rt` items in `iv`.
% local
% -spec xav_fp_collect_rt_items(list(), integer(), integer(), list()) -> list().
xav_fp_collect_rt_items(Iv, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            It = al_at(Iv, I),
            xav_fp_collect_rt_items(
                Iv,
                al_wrap((I + 1)),
                N,
                case (al_at(It, 1) =:= rt) of
                    true -> al_cons([al_at(It, 0), al_at(It, 2)], Acc);
                    false -> Acc
                end
            )
    end.

%% True when `iv` contains a `'stub` item named `nm`.
% local
% -spec xav_fp_has_stub_p(list(), integer(), integer(), string()) -> boolean().
xav_fp_has_stub_p(Iv, I, N, Nm) ->
    case (I >= N) of
        true -> nil;
        false -> case ((al_at(al_at(Iv, I), 1) =:= stub) andalso (al_at(al_at(Iv, I), 0) =:= Nm)) of
            true -> true;
            false -> xav_fp_has_stub_p(Iv, al_wrap((I + 1)), N, Nm)
        end
    end.

%% Invoke trusted `xa-m4b-verify-grounding` via `comp` and return `(ok . result-or-err)`.
% local
% !caps: (!fs !exec)
% -spec xav_fp_run_grounding(string(), string(), any(), any(), integer(), integer(), list(), list(), list(), boolean(), boolean(), list()) -> {boolean(), any()}.
xav_fp_run_grounding(Comp, Td, Bclo, Jsyms, Dv, Vbase, Lbls, Ufns, RtItems, O2P, CliMainP, InitArgs) ->
    ReqP = xav_path_join(Td, "fpre-ground-req.aln"),
    OutP = xav_path_join(Td, "fpre-ground-out.sexp"),
    Body = (format_sexp(Bclo) ++ "\n" ++ format_sexp(Jsyms) ++ "\n" ++ al_str(Dv) ++ "\n" ++ al_str(Vbase) ++ "\n" ++ format_sexp(Lbls) ++ "\n" ++ format_sexp(Ufns) ++ "\n" ++ format_sexp(RtItems) ++ "\n" ++ format_sexp([O2P, CliMainP]) ++ "\n" ++ format_sexp(InitArgs) ++ "\n"),
    write_file(ReqP, Body),
    {values, Ok, Why} = xav_run_cmd(
        [Comp, "--call", "xa-m4b-verify-grounding", "--aln-file-arg", ReqP, "--out", OutP],
        "verify grounding"
    ),
    case (not al_truthy(Ok)) of
        true -> al_cons(nil, ("trusted grounding failed: " ++ Why));
        false ->
            Forms = parse_lisp(read_file(OutP)),
            case ((is_list(Forms) andalso Forms =/= []) andalso
                al_null(al_cdr(Forms)) andalso
                al_pairp(al_car(Forms)) andalso
                (xav_list_len(al_car(Forms)) =:= 12)) of
                true -> al_cons(true, al_car(Forms));
                false -> al_cons(nil, "malformed grounding response from compiler")
            end
    end.

%% Build `flbl -> (reenc-st reenc-len reenc-sha256)` map from grounding `reenc` list.
% local
% -spec xav_fp_reenc_map(list(), map()) -> map().
xav_fp_reenc_map(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            E = al_car(Xs),
            xav_fp_reenc_map(al_cdr(Xs), al_put(M, al_nth(0, E), al_cdr(E)))
    end.

%% Build `rt-name -> (tmpl-len tmpl-sha open-offs)` map from grounding `rt-reenc` list.
% local
% -spec xav_fp_rt_reenc_map(list(), map()) -> map().
xav_fp_rt_reenc_map(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            E = al_car(Xs),
            xav_fp_rt_reenc_map(al_cdr(Xs), al_put(M, al_nth(0, E), al_cdr(E)))
    end.

%% Build `stub-name -> stub-va` map from grounding `stub-vas` list.
% local
% -spec xav_fp_stub_va_map(list(), map()) -> map().
xav_fp_stub_va_map(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            E = al_car(Xs),
            xav_fp_stub_va_map(al_cdr(Xs), al_put(M, al_nth(0, E), al_nth(1, E)))
    end.

%% Verify rebuilt runtime file-backed data bytes match the ELF RW data prefix byte-for-byte.
% local
% -spec xav_fp_check_rt_fb_bytes(string(), integer(), integer(), integer(), string()) -> string().
xav_fp_check_rt_fb_bytes(Elf, DataOff, DataFilesz, Rtdsz, WantSha) ->
    case ((Rtdsz < 0) orelse (Rtdsz > DataFilesz)) of
        true -> "rebuilt runtime file-backed data size exceeds ELF data filesz";
        false -> case (not (xav_fp_sha256_hex(al_sub(Elf, DataOff, al_wrap((DataOff + Rtdsz)))) =:= WantSha)) of
            true -> "ELF runtime file-backed data bytes differ from rebuilt runtime data";
            false -> ""
        end
    end.

%% Verify every stub item (including `xa_init_program`) matches trusted regenerated bytes byte-for-byte.
% local
% -spec xav_fp_check_stub_items(list(), integer(), integer(), string(), integer(), integer(), map(), integer(), integer(), string(), boolean()) -> string().
xav_fp_check_stub_items(Iv, I, N, Elf, Vbase, TrampEndVa, SvM, InitVa, InitLen, InitSha, SeenInit) ->
    case (I >= N) of
        true ->
            case al_truthy(SeenInit) of
                true -> "";
                false -> "missing xa_init_program stub"
            end;
        false ->
            It = al_at(Iv, I),
            case (not (al_at(It, 1) =:= stub)) of
                true ->
                    xav_fp_check_stub_items(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Elf,
                        Vbase,
                        TrampEndVa,
                        SvM,
                        InitVa,
                        InitLen,
                        InitSha,
                        SeenInit
                    );
                false ->
                    Nm = al_at(It, 0),
                    St = al_at(It, 2),
                    En = al_at(It, 3),
                    case (Nm =:= "xa_init_program") of
                        true -> REnd = al_wrap((St + InitLen)),
                        case al_truthy(SeenInit) of
                            true -> "duplicate xa_init_program stub";
                            false -> case (not (InitVa =:= St)) of
                                true -> "regenerated xa_init_program start VA disagrees with item start";
                                false -> case ((InitLen =< 0) orelse (REnd > En)) of
                                    true -> "regenerated xa_init_program exceeds item bounds";
                                    false -> case (not al_truthy(xav_fp_pad_bytes_p(Elf, al_wrap((REnd - Vbase)), al_wrap((En - Vbase))))) of
                                        true -> "non-padding trailing bytes after regenerated xa_init_program";
                                        false -> case (not (xav_fp_sha256_hex(al_sub(Elf, al_wrap((St - Vbase)), al_wrap((REnd - Vbase)))) =:= InitSha)) of
                                            true -> "ELF xa_init_program bytes differ from trusted init generator";
                                            false -> xav_fp_check_stub_items(
                                                Iv,
                                                al_wrap((I + 1)),
                                                N,
                                                Elf,
                                                Vbase,
                                                TrampEndVa,
                                                SvM,
                                                InitVa,
                                                InitLen,
                                                InitSha,
                                                true
                                            )
                                        end
                                    end
                                end
                            end
                        end;
                        false -> case (not maps:is_key(Nm, SvM)) of
                            true -> ("stub not emitted by trusted trampoline generator: " ++ Nm);
                            false -> case (not (St =:= maps:get(Nm, SvM, nil))) of
                                true -> ("stub VA disagrees with trusted trampoline generator: " ++ Nm);
                                false -> case (St >= TrampEndVa) of
                                    true -> ("stub starts past regenerated trampoline prefix: " ++ Nm);
                                    false -> case ((En > TrampEndVa) andalso
                                        (not al_truthy(xav_fp_pad_bytes_p(Elf, al_wrap((TrampEndVa - Vbase)), al_wrap((En - Vbase)))))) of
                                        true -> ("non-padding bytes after regenerated trampoline prefix in " ++ Nm);
                                        false -> xav_fp_check_stub_items(
                                            Iv,
                                            al_wrap((I + 1)),
                                            N,
                                            Elf,
                                            Vbase,
                                            TrampEndVa,
                                            SvM,
                                            InitVa,
                                            InitLen,
                                            InitSha,
                                            SeenInit
                                        )
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Verify the contiguous trampoline/stub prefix bytes, `xa_init_program`, and every stub item record.
% local
% -spec xav_fp_check_stub_pin(list(), integer(), string(), integer(), integer(), list(), list()) -> string().
xav_fp_check_stub_pin(Iv, Niv, Elf, Vbase, TextEnd, StubPin, InitPin) ->
    Tlen = al_nth(0, StubPin),
    Tsha = al_nth(1, StubPin),
    SvM = xav_fp_stub_va_map(al_nth(2, StubPin), #{}),
    TendOff = al_wrap((192 + Tlen)),
    Iva = al_nth(0, InitPin),
    Ilen = al_nth(1, InitPin),
    Isha = al_nth(2, InitPin),
    case ((Tlen =< 0) orelse (TendOff > TextEnd)) of
        true -> "regenerated trampoline prefix exceeds text segment";
        false -> case (not (xav_fp_sha256_hex(al_sub(Elf, 192, TendOff)) =:= Tsha)) of
            true -> "ELF trampoline/stub bytes differ from trusted trampoline generator";
            false -> xav_fp_check_stub_items(
                Iv,
                0,
                Niv,
                Elf,
                Vbase,
                al_wrap((Vbase + TendOff)),
                SvM,
                Iva,
                Ilen,
                Isha,
                nil
            )
        end
    end.

%% Verify that every open event-data rel32 in an `rt` template targets user data `[udata-lo, udata-hi)` in `dranges`.
% local
% -spec xav_fp_check_rt_opens(string(), integer(), list(), integer(), integer(), list(), string()) -> string().
xav_fp_check_rt_opens(Raw, St, Opens, UdataLo, UdataHi, Dranges, Nm) ->
    case (Opens =:= nil orelse Opens =:= []) of
        true -> "";
        false ->
            Off = al_car(Opens),
            Tva = al_wrap((al_wrap((St + al_wrap((Off + 4)))) + xav_fp_i32(Raw, Off))),
            case ((Tva >= UdataLo) andalso
                (Tva < UdataHi) andalso
                al_truthy(xav_fp_in_data_objs_p(Dranges, Tva))) of
                true -> xav_fp_check_rt_opens(Raw, St, al_cdr(Opens), UdataLo, UdataHi, Dranges, Nm);
                false -> ("rt template open data relocation targets outside user data in " ++ Nm ++ " at +" ++ al_str(Off))
            end
    end.

%% Mask out 4-byte open event-data rel32 offsets in `raw` with zero bytes for SHA-256 comparison against template.
% local
% -spec xav_fp_mask_rt_opens(string(), list(), integer(), integer(), list()) -> string().
xav_fp_mask_rt_opens(Raw, Opens, Pos, N, Acc) ->
    case (Opens =:= nil orelse Opens =:= []) of
        true ->
            bytes_concat(
                lists:reverse(case (Pos < N) of
                    true -> al_cons(al_sub(Raw, Pos, N), Acc);
                    false -> Acc
                end)
            );
        false ->
            Off = al_car(Opens),
            Acc1 = case (Off > Pos) of
                true -> al_cons(al_sub(Raw, Pos, Off), Acc);
                false -> Acc
            end,
            xav_fp_mask_rt_opens(Raw, al_cdr(Opens), al_wrap((Off + 4)), N, al_cons(bytes_u32(0), Acc1))
    end.

%% Verify every `rt` item's ELF bytes match its trusted x86-64 template shard regeneration (plus optional padding).
% local
% -spec xav_fp_check_rt_reenc(list(), integer(), integer(), string(), integer(), map(), integer(), integer(), list()) -> string().
xav_fp_check_rt_reenc(Iv, I, N, Elf, Vbase, RtM, UdataLo, UdataHi, Dranges) ->
    case (I >= N) of
        true -> "";
        false ->
            It = al_at(Iv, I),
            case (not (al_at(It, 1) =:= rt)) of
                true -> xav_fp_check_rt_reenc(Iv, al_wrap((I + 1)), N, Elf, Vbase, RtM, UdataLo, UdataHi, Dranges);
                false ->
                    Nm = al_at(It, 0),
                    St = al_at(It, 2),
                    En = al_at(It, 3),
                    Re = maps:get(Nm, RtM, nil),
                    case (Re =:= nil orelse Re =:= []) of
                        true -> ("rt item missing from template regeneration: " ++ Nm);
                        false ->
                            Tlen = al_nth(0, Re),
                            Tsha = al_nth(1, Re),
                            Opens = al_nth(2, Re),
                            REnd = al_wrap((St + Tlen)),
                            case (REnd > En) of
                                true -> ("regenerated rt template exceeds item bounds for " ++ Nm);
                                false -> case (not al_truthy(xav_fp_pad_bytes_p(Elf, al_wrap((REnd - Vbase)), al_wrap((En - Vbase))))) of
                                    true -> ("non-padding trailing bytes after regenerated rt template in " ++ Nm);
                                    false -> Raw = al_sub(Elf, al_wrap((St - Vbase)), al_wrap((REnd - Vbase))),
                                    Oerr = xav_fp_check_rt_opens(Raw, St, Opens, UdataLo, UdataHi, Dranges, Nm),
                                    ChkS = case (Opens =:= nil orelse Opens =:= []) of
                                        true -> Raw;
                                        false -> xav_fp_mask_rt_opens(Raw, Opens, 0, Tlen, nil)
                                    end,
                                    case (not (Oerr =:= "")) of
                                        true -> Oerr;
                                        false -> case (not (xav_fp_sha256_hex(ChkS) =:= Tsha)) of
                                            true -> ("ELF bytes differ from trusted x86-64 template shard for " ++ Nm);
                                            false -> xav_fp_check_rt_reenc(Iv, al_wrap((I + 1)), N, Elf, Vbase, RtM, UdataLo, UdataHi, Dranges)
                                        end
                                    end
                                end
                            end
                    end
            end
    end.

%% Verify every `user` item's ELF bytes match trusted re-encoded `MACH-INSTS` (plus optional trailing alignment padding).
% local
% -spec xav_fp_check_user_reenc(list(), integer(), integer(), string(), integer(), map()) -> string().
xav_fp_check_user_reenc(Iv, I, N, Elf, Vbase, ReencM) ->
    case (I >= N) of
        true -> "";
        false ->
            It = al_at(Iv, I),
            case (not (al_at(It, 1) =:= user)) of
                true -> xav_fp_check_user_reenc(Iv, al_wrap((I + 1)), N, Elf, Vbase, ReencM);
                false ->
                    Nm = al_at(It, 0),
                    St = al_at(It, 2),
                    En = al_at(It, 3),
                    Re = maps:get(Nm, ReencM, nil),
                    case (Re =:= nil orelse Re =:= []) of
                        true -> ("user item missing from USER-MIR re-encoding: " ++ Nm);
                        false ->
                            Rst = al_nth(0, Re),
                            Rlen = al_nth(1, Re),
                            Rsha = al_nth(2, Re),
                            case (not (Rst =:= St)) of
                                true -> ("re-encoded USER-MIR start VA disagrees with item start for " ++ Nm);
                                false -> case (al_wrap((St + Rlen)) > En) of
                                    true -> ("re-encoded USER-MIR exceeds item bounds for " ++ Nm);
                                    false -> case (not al_truthy(xav_fp_pad_bytes_p(Elf, al_wrap((al_wrap((St + Rlen)) - Vbase)), al_wrap((En - Vbase))))) of
                                        true -> ("non-padding trailing bytes after re-encoded USER-MIR in " ++ Nm);
                                        false -> case (not (xav_fp_sha256_hex(al_sub(Elf, al_wrap((St - Vbase)), al_wrap((al_wrap((St + Rlen)) - Vbase)))) =:= Rsha)) of
                                            true -> ("ELF bytes differ from trusted re-encoding of USER-MIR for " ++ Nm);
                                            false -> xav_fp_check_user_reenc(Iv, al_wrap((I + 1)), N, Elf, Vbase, ReencM)
                                        end
                                    end
                                end
                            end
                    end
            end
    end.

%% Decode ModRM + optional SIB + displacement starting at `p` (after opcode byte).
%% Returns `#(next-p mod reg rm rip-p rip-disp rbp-p rbp-disp)`.
% local
% -spec xav_fp_dec_modrm(string(), integer(), integer(), integer(), integer()) -> list().
xav_fp_dec_modrm(S, P, End, RexR, RexB) ->
    case (P >= End) of
        true -> al_vec([-1, 0, 0, 0, nil, 0, nil, 0]);
        false ->
            Mrm = al_at(S, P),
            Mod = (Mrm bsr 6),
            Reg = (((Mrm bsr 3) band 7) bor al_wrap((RexR bsl 3))),
            RmLo = (Mrm band 7),
            Rm = (RmLo bor al_wrap((RexB bsl 3))),
            P1 = al_wrap((P + 1)),
            case (Mod =:= 3) of
                true -> al_vec([P1, 3, Reg, Rm, nil, 0, nil, 0]);
                false -> case ((Mod =:= 0) andalso (RmLo =:= 5)) of
                    true -> case (al_wrap((P1 + 4)) > End) of
                        true -> al_vec([-1, 0, 0, 0, nil, 0, nil, 0]);
                        false -> al_vec([al_wrap((P1 + 4)), 0, Reg, Rm, true, xav_fp_i32(S, P1), nil, 0])
                    end;
                    false -> HasSib = (RmLo =:= 4),
                    Sib = case (al_truthy(HasSib) andalso (P1 < End)) of
                        true -> al_at(S, P1);
                        false -> 0
                    end,
                    P2 = case al_truthy(HasSib) of
                        true -> al_wrap((P1 + 1));
                        false -> P1
                    end,
                    BaseLo = case al_truthy(HasSib) of
                        true -> (Sib band 7);
                        false -> RmLo
                    end,
                    DispLen = case (Mod =:= 1) of
                        true -> 1;
                        false -> case (Mod =:= 2) of
                            true -> 4;
                            false -> case ((Mod =:= 0) andalso al_truthy(HasSib) andalso (BaseLo =:= 5)) of
                                true -> 4;
                                false -> 0
                            end
                        end
                    end,
                    P3 = al_wrap((P2 + DispLen)),
                    RbpP = ((not al_truthy(HasSib)) andalso (Rm =:= 5) andalso ((Mod =:= 1) orelse (Mod =:= 2))),
                    RbpD = case (al_truthy(RbpP) andalso (P3 =< End)) of
                        true ->
                            case (Mod =:= 1) of
                                true -> xav_fp_i8(S, P2);
                                false -> xav_fp_i32(S, P2)
                            end;
                        false -> 0
                    end,
                    case ((al_truthy(HasSib) andalso (P1 >= End)) orelse (P3 > End)) of
                        true -> al_vec([-1, 0, 0, 0, nil, 0, nil, 0]);
                        false -> al_vec([P3, Mod, Reg, Rm, nil, 0, RbpP, RbpD])
                    end
                end
            end
    end.

%% True when VEX/EVEX map-2 opcode `op` is any FMA3 instruction (`96..9F`, `A6..AF`, `B6..BF`).
% local
% -spec xav_fp_fma3_op_p(integer()) -> boolean().
xav_fp_fma3_op_p(Op) ->
    (((Op >= 150) andalso (Op =< 159)) orelse
        ((Op >= 166) andalso (Op =< 175)) orelse
        ((Op >= 182) andalso (Op =< 191))).

%% True when VEX/EVEX map-1 opcode `op` takes an imm8 byte.
% local
% -spec xav_fp_vex_m1_imm8_p(integer()) -> boolean().
xav_fp_vex_m1_imm8_p(Op) ->
    (((Op >= 112) andalso (Op =< 115)) orelse
        (Op =:= 194) orelse
        (Op =:= 196) orelse
        (Op =:= 197) orelse
        (Op =:= 198)).

%% True when VEX.256 (`L=1`) map/opcode is a 256-bit AVX/AVX2 integer instruction the x86-64 backend emits only behind
%% `rt_has_avx2_fma` (vpsubq/vpand/vpmuludq/vpunpcklqdq/shifts/vpshufd/vpbroadcastq/vinserti128/vextracti128 plus
%% vpaddq/vpxor/vpor/vpcmpeqb and vmovdqu loads/stores).
% local
% -spec xav_fp_avx2_int_op_p(integer(), integer()) -> boolean().
xav_fp_avx2_int_op_p(MapSel, Op) ->
    (((MapSel =:= 2) andalso (Op =:= 89)) orelse
        ((MapSel =:= 3) andalso ((Op =:= 56) orelse (Op =:= 57))) orelse
        ((MapSel =:= 1) andalso
            ((Op =:= 251) orelse
                (Op =:= 219) orelse
                (Op =:= 244) orelse
                (Op =:= 108) orelse
                (Op =:= 115) orelse
                (Op =:= 112) orelse
                (Op =:= 212) orelse
                (Op =:= 239) orelse
                (Op =:= 235) orelse
                (Op =:= 116) orelse
                (Op =:= 111) orelse
                (Op =:= 127)))).

%% Decode a 2-byte (`C5`) or 3-byte (`C4`) VEX instruction starting at `p`.
% local
% -spec xav_fp_dec_vex(string(), integer(), integer(), integer(), integer()) -> list().
xav_fp_dec_vex(S, P0, P, End, Pc) ->
    V0 = al_at(S, P),
    Vex3 = (V0 =:= 196),
    Hdr = case al_truthy(Vex3) of
        true -> 3;
        false -> 2
    end,
    case (al_wrap((P + al_wrap((Hdr + 1)))) > End) of
        true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
        false ->
            B1 = al_at(S, al_wrap((P + 1))),
            MapSel = case al_truthy(Vex3) of
                true -> (B1 band 31);
                false -> 1
            end,
            RexR = case ((B1 band 128) =:= 0) of
                true -> 1;
                false -> 0
            end,
            RexB = case (al_truthy(Vex3) andalso ((B1 band 32) =:= 0)) of
                true -> 1;
                false -> 0
            end,
            VexL = (not ((al_at(S, al_wrap((P + case al_truthy(Vex3) of
    true -> 2;
    false -> 1
end))) band 4) =:= 0)),
            Op = al_at(S, al_wrap((P + Hdr))),
            PMrm = al_wrap((P + al_wrap((Hdr + 1)))),
            case ((MapSel < 1) orelse (MapSel > 3)) of
                true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                false -> case ((MapSel =:= 1) andalso (Op =:= 119)) of
                    true -> al_vec([al_wrap((PMrm - P0)), other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                    false -> Mr = xav_fp_dec_modrm(S, PMrm, End, RexR, RexB),
                    PImm = al_at(Mr, 0),
                    HasImm = case (MapSel =:= 3) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (MapSel =:= 1) of true -> xav_fp_vex_m1_imm8_p(Op); false -> nil end
                    end,
                    PEnd = case ((PImm >= 0) andalso al_truthy(HasImm)) of
                        true -> al_wrap((PImm + 1));
                        false -> PImm
                    end,
                    Fpx = case ((MapSel =:= 2) andalso al_truthy(xav_fp_fma3_op_p(Op))) of
                        true -> fma;
                        false -> case (al_truthy(VexL) andalso al_truthy(xav_fp_avx2_int_op_p(MapSel, Op))) of
                            true -> avx2;
                            false -> case (al_truthy(Vex3) andalso (MapSel =:= 1) andalso ((Op =:= 110) orelse (Op =:= 126))) of
                                true -> avx2;
                                false -> case (((MapSel =:= 2) andalso (Op =:= 19)) orelse ((MapSel =:= 3) andalso (Op =:= 29))) of
                                    true -> f16c;
                                    false -> nil
                                end
                            end
                        end
                    end,
                    WrP = ((MapSel =:= 1) andalso
                        ((Op =:= 17) orelse (Op =:= 127) orelse (Op =:= 41) orelse (Op =:= 214))),
                    RipP = al_at(Mr, 4),
                    RipA = case al_truthy(RipP) of
                        true -> al_wrap((al_wrap((Pc + al_wrap((PEnd - P0)))) + al_at(Mr, 5)));
                        false -> 0
                    end,
                    Rk = case al_truthy(RipP) of
                        true ->
                            case al_truthy(WrP) of
                                true -> write;
                                false -> read
                            end;
                        false -> nil
                    end,
                    case ((PImm < 0) orelse (PEnd > End)) of
                        true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                        false -> al_vec([al_wrap((PEnd - P0)), other, 0, 0, Rk, RipA, nil, Fpx, ['kill-all']])
                    end
                end
            end
    end.

%% Decode a 4-byte EVEX (`62 P0 P1 P2`) instruction starting at `p`.
% local
% -spec xav_fp_dec_evex(string(), integer(), integer(), integer(), integer()) -> list().
xav_fp_dec_evex(S, P0, P, End, Pc) ->
    case (al_wrap((P + 5)) > End) of
        true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
        false ->
            E0 = al_at(S, al_wrap((P + 1))),
            E1 = al_at(S, al_wrap((P + 2))),
            MapSel = (E0 band 7),
            RexR = case ((E0 band 128) =:= 0) of
                true -> 1;
                false -> 0
            end,
            RexB = case ((E0 band 32) =:= 0) of
                true -> 1;
                false -> 0
            end,
            Op = al_at(S, al_wrap((P + 4))),
            PMrm = al_wrap((P + 5)),
            case ((not ((E0 band 8) =:= 0)) orelse
                (not ((E1 band 4) =:= 4)) orelse
                (MapSel < 1) orelse
                (MapSel > 3)) of
                true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                false ->
                    Mr = xav_fp_dec_modrm(S, PMrm, End, RexR, RexB),
                    PImm = al_at(Mr, 0),
                    HasImm = case (MapSel =:= 3) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (MapSel =:= 1) of true -> xav_fp_vex_m1_imm8_p(Op); false -> nil end
                    end,
                    PEnd = case ((PImm >= 0) andalso al_truthy(HasImm)) of
                        true -> al_wrap((PImm + 1));
                        false -> PImm
                    end,
                    Fpx = avx512,
                    WrP = ((MapSel =:= 1) andalso
                        ((Op =:= 17) orelse (Op =:= 127) orelse (Op =:= 41) orelse (Op =:= 214))),
                    RipP = al_at(Mr, 4),
                    RipA = case al_truthy(RipP) of
                        true -> al_wrap((al_wrap((Pc + al_wrap((PEnd - P0)))) + al_at(Mr, 5)));
                        false -> 0
                    end,
                    Rk = case al_truthy(RipP) of
                        true ->
                            case al_truthy(WrP) of
                                true -> write;
                                false -> read
                            end;
                        false -> nil
                    end,
                    case ((PImm < 0) orelse (PEnd > End)) of
                        true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                        false -> al_vec([al_wrap((PEnd - P0)), other, 0, 0, Rk, RipA, nil, Fpx, ['kill-all']])
                    end
            end
    end.

%% True when `0F <op>` is an allowed ModRM instruction in our fail-closed x86-64 decoder.
% local
% -spec xav_fp_0f_modrm_ok_p(integer()) -> boolean().
xav_fp_0f_modrm_ok_p(Op) ->
    (((Op >= 16) andalso (Op =< 23)) orelse
        (Op =:= 31) orelse
        ((Op >= 40) andalso (Op =< 47)) orelse
        ((Op >= 64) andalso (Op =< 118)) orelse
        (Op =:= 126) orelse
        (Op =:= 127) orelse
        ((Op >= 144) andalso (Op =< 159)) orelse
        (Op =:= 163) orelse
        (Op =:= 164) orelse
        (Op =:= 165) orelse
        (Op =:= 171) orelse
        (Op =:= 172) orelse
        (Op =:= 173) orelse
        (Op =:= 174) orelse
        (Op =:= 175) orelse
        (Op =:= 176) orelse
        (Op =:= 177) orelse
        (Op =:= 179) orelse
        (Op =:= 182) orelse
        (Op =:= 183) orelse
        (Op =:= 184) orelse
        (Op =:= 186) orelse
        (Op =:= 187) orelse
        (Op =:= 188) orelse
        (Op =:= 189) orelse
        (Op =:= 190) orelse
        (Op =:= 191) orelse
        (Op =:= 192) orelse
        (Op =:= 193) orelse
        (Op =:= 194) orelse
        (Op =:= 196) orelse
        (Op =:= 197) orelse
        (Op =:= 198) orelse
        ((Op >= 208) andalso (Op =< 255))).

%% Decode a 2-byte `0F <op2>` instruction starting at `p2` (byte after `0F`), fail-closed on unknown opcodes.
% local
% -spec xav_fp_dec_0f(string(), integer(), integer(), integer(), integer(), integer(), integer()) -> list().
xav_fp_dec_0f(S, P0, P2, End, Pc, RexR, RexB) ->
    case (P2 >= End) of
        true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
        false ->
            Op = al_at(S, P2),
            P3 = al_wrap((P2 + 1)),
            case ((Op >= 128) andalso (Op =< 143)) of
                true -> case (al_wrap((P3 + 4)) > End) of
                    true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                    false ->
                        Ln = al_wrap((al_wrap((P3 + 4)) - P0)),
                        al_vec([
                            Ln,
                            jcc,
                            al_wrap((al_wrap((Pc + Ln)) + xav_fp_i32(S, P3))),
                            (Op band 15),
                            nil,
                            0,
                            nil,
                            nil,
                            [nop]
                        ])
                end;
                false -> case ((Op =:= 11) orelse (Op =:= 5) orelse (Op =:= 162) orelse (Op =:= 49)) of
                    true -> al_vec([
                        al_wrap((P3 - P0)),
                        case (Op =:= 11) of
                            true -> trap;
                            false -> other
                        end,
                        0,
                        0,
                        nil,
                        0,
                        nil,
                        nil,
                        case (Op =:= 11) of
                            true -> [nop];
                            false -> ['kill-all']
                        end
                    ]);
                    false -> case ((Op =:= 1) andalso (P3 < End) andalso (al_at(S, P3) =:= 208)) of
                        true -> al_vec([al_wrap((al_wrap((P3 + 1)) - P0)), other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                        false -> case ((Op >= 200) andalso (Op =< 207)) of
                            true -> al_vec([
                                al_wrap((P3 - P0)),
                                other,
                                0,
                                0,
                                nil,
                                0,
                                nil,
                                nil,
                                ['kill-r', (al_wrap((Op - 200)) bor al_wrap((RexB bsl 3))), true]
                            ]);
                            false -> case ((Op =:= 56) orelse (Op =:= 58)) of
                                true -> case (P3 >= End) of
                                    true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                    false ->
                                        Op3 = al_at(S, P3),
                                        Mr = xav_fp_dec_modrm(S, al_wrap((P3 + 1)), End, RexR, RexB),
                                        Pe = case (Op =:= 58) of
                                            true -> al_wrap((al_at(Mr, 0) + 1));
                                            false -> al_at(Mr, 0)
                                        end,
                                        Fpx = case ((Op =:= 58) andalso (Op3 =:= 11)) of
                                            true -> sse41;
                                            false -> nil
                                        end,
                                        case ((al_at(Mr, 0) < 0) orelse (Pe > End)) of
                                            true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                            false ->
                                                al_vec([
                                                    al_wrap((Pe - P0)),
                                                    other,
                                                    0,
                                                    0,
                                                    case al_truthy(al_at(Mr, 4)) of
                                                        true -> read;
                                                        false -> nil
                                                    end,
                                                    case al_truthy(al_at(Mr, 4)) of
                                                        true -> al_wrap((al_wrap((Pc + al_wrap((Pe - P0)))) + al_at(Mr, 5)));
                                                        false -> 0
                                                    end,
                                                    nil,
                                                    Fpx,
                                                    ['kill-all']
                                                ])
                                        end
                                end;
                                false -> case (not al_truthy(xav_fp_0f_modrm_ok_p(Op))) of
                                    true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                    false -> Mr_1 = xav_fp_dec_modrm(S, P3, End, RexR, RexB),
                                    PImm = al_at(Mr_1, 0),
                                    HasI8 = ((Op =:= 112) orelse
                                        (Op =:= 113) orelse
                                        (Op =:= 114) orelse
                                        (Op =:= 115) orelse
                                        (Op =:= 164) orelse
                                        (Op =:= 172) orelse
                                        (Op =:= 186) orelse
                                        (Op =:= 194) orelse
                                        (Op =:= 196) orelse
                                        (Op =:= 197) orelse
                                        (Op =:= 198)),
                                    Pe_1 = case ((PImm >= 0) andalso al_truthy(HasI8)) of
                                        true -> al_wrap((PImm + 1));
                                        false -> PImm
                                    end,
                                    WrP = ((Op =:= 17) orelse
                                        (Op =:= 41) orelse
                                        (Op =:= 127) orelse
                                        (Op =:= 176) orelse
                                        (Op =:= 177) orelse
                                        (Op =:= 192) orelse
                                        (Op =:= 193) orelse
                                        (Op =:= 214) orelse
                                        ((Op >= 144) andalso (Op =< 159))),
                                    RipP = al_at(Mr_1, 4),
                                    RipA = case al_truthy(RipP) of
                                        true -> al_wrap((al_wrap((Pc + al_wrap((Pe_1 - P0)))) + al_at(Mr_1, 5)));
                                        false -> 0
                                    end,
                                    Rop = case ((Op =:= 31) orelse
                                        (Op =:= 16) orelse
                                        (Op =:= 40) orelse
                                        ((Op >= 81) andalso (Op =< 95)) orelse
                                        (Op =:= 110) orelse
                                        (Op =:= 111)) of
                                        true -> [nop];
                                        false -> case ((Op =:= 182) orelse
                                            (Op =:= 183) orelse
                                            (Op =:= 190) orelse
                                            (Op =:= 191) orelse
                                            ((Op >= 64) andalso (Op =< 79))) of
                                            true -> ['kill-r', al_at(Mr_1, 2), true];
                                            false -> case ((Op =:= 175) orelse (Op =:= 184) orelse (Op =:= 188) orelse (Op =:= 189)) of
                                                true -> ['kill-r', al_at(Mr_1, 2), nil];
                                                false -> case ((Op =:= 46) orelse (Op =:= 47)) of
                                                    true -> ['kill-flags'];
                                                    false -> ['kill-all']
                                                end
                                            end
                                        end
                                    end,
                                    case ((PImm < 0) orelse (Pe_1 > End)) of
                                        true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                        false ->
                                            al_vec([
                                                al_wrap((Pe_1 - P0)),
                                                case (Op =:= 31) of
                                                    true -> nop;
                                                    false -> other
                                                end,
                                                0,
                                                0,
                                                case al_truthy(RipP) of
                                                    true ->
                                                        case al_truthy(WrP) of
                                                            true -> write;
                                                            false -> read
                                                        end;
                                                    false -> nil
                                                end,
                                                RipA,
                                                nil,
                                                nil,
                                                Rop
                                            ])
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% True when 1-byte `op` is an ALU `r/m, r` opcode (`00,01,08,09,10,11,18,19,20,21,28,29,30,31,38,39`).
% local
% -spec xav_fp_alu_mr_p(integer()) -> boolean().
xav_fp_alu_mr_p(Op) ->
    ((Op =< 57) andalso ((Op band 7) =< 1)).

%% True when 1-byte `op` is an ALU `r, r/m` opcode (`02,03,0A,0B,12,13,1A,1B,22,23,2A,2B,32,33,3A,3B`).
% local
% -spec xav_fp_alu_rm_p(integer()) -> boolean().
xav_fp_alu_rm_p(Op) ->
    case (Op =< 59) of
        true ->
            begin
                Lo = (Op band 7),
                ((Lo =:= 2) orelse (Lo =:= 3))
            end;
        false -> nil
    end.

%% True when 1-byte `op` (with ModRM `reg-lo`) is an allowed 1-byte ModRM opcode in our fail-closed decoder.
% local
% -spec xav_fp_1b_modrm_ok_p(integer(), integer()) -> boolean().
xav_fp_1b_modrm_ok_p(Op, RegLo) ->
    case xav_fp_alu_mr_p(Op) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xav_fp_alu_rm_p(Op) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    ((Op =:= 99) orelse
                        (Op =:= 105) orelse
                        (Op =:= 107) orelse
                        (Op =:= 128) orelse
                        (Op =:= 129) orelse
                        (Op =:= 131) orelse
                        (Op =:= 132) orelse
                        (Op =:= 133) orelse
                        (Op =:= 134) orelse
                        (Op =:= 135) orelse
                        (Op =:= 136) orelse
                        (Op =:= 137) orelse
                        (Op =:= 138) orelse
                        (Op =:= 139) orelse
                        (Op =:= 141) orelse
                        ((Op =:= 143) andalso (RegLo =:= 0)) orelse
                        (Op =:= 192) orelse
                        (Op =:= 193) orelse
                        (((Op =:= 198) orelse (Op =:= 199)) andalso (RegLo =:= 0)) orelse
                        (Op =:= 208) orelse
                        (Op =:= 209) orelse
                        (Op =:= 210) orelse
                        (Op =:= 211) orelse
                        (Op =:= 246) orelse
                        (Op =:= 247) orelse
                        ((Op =:= 254) andalso (RegLo =< 1)) orelse
                        ((Op =:= 255) andalso ((RegLo =< 2) orelse (RegLo =:= 4) orelse (RegLo =:= 6))))
            end
    end.

%% True when 1-byte `op` operates on 8-bit register/memory operands (legacy high-byte AH/CH/DH/BH risk).
% local
% -spec xav_fp_8bit_op_p(integer()) -> boolean().
xav_fp_8bit_op_p(Op) ->
    case (Op =:= 128) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= 134) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Op =:= 136) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Op =:= 138) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Op =:= 192) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Op =:= 198) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Op =:= 208) of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Op =:= 210) of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Op =:= 246) of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Op =:= 254) of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (al_truthy(xav_fp_alu_mr_p(Op)) orelse al_truthy(xav_fp_alu_rm_p(Op))) of
                                                                                        true ->
                                                                                            ((Op band 1) =:= 0);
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

%% Compute strict-allowlist `reg-op` for a validated 1-byte ModRM instruction (conservative on 8-bit reg writes & FS/GS).
% local
% -spec xav_fp_1b_rop(integer(), integer(), integer(), integer(), integer(), integer(), boolean(), boolean(), boolean(), any(), integer(), boolean(), integer(), boolean(), integer()) -> list().
xav_fp_1b_rop(Op, Mod, Reg, Rm, RegLo, RexW, P66, Pseg, RipP, Rk, RipA, RbpP, RbpD, WrP, Iv) ->
    Is8 = xav_fp_8bit_op_p(Op),
    WSz = case al_truthy(Is8) of
        true -> 1;
        false -> case (RexW =:= 1) of
            true -> 8;
            false -> case al_truthy(P66) of
                true -> 2;
                false -> 4
            end
        end
    end,
    CmpP = ((Op =:= 56) orelse
        (Op =:= 57) orelse
        (Op =:= 58) orelse
        (Op =:= 59) orelse
        (Op =:= 132) orelse
        (Op =:= 133) orelse
        (((Op =:= 128) orelse (Op =:= 129) orelse (Op =:= 131)) andalso (RegLo =:= 7)) orelse
        (((Op =:= 246) orelse (Op =:= 247)) andalso (RegLo =< 1))),
    case ((Op =:= 255) andalso (RegLo =:= 2)) of
        true -> ['kill-all'];
        false -> case ((Op =:= 255) andalso (RegLo =:= 4)) of
            true -> [nop];
            false -> case ((Op =:= 134) orelse (Op =:= 135)) of
                true -> [xchg];
                false -> case (((Op =:= 246) orelse (Op =:= 247)) andalso (RegLo >= 4)) of
                    true -> ['kill-all'];
                    false -> case al_truthy(Pseg) of
                        true -> case al_truthy(RipP) of
                            true -> ['kill-all'];
                            false -> case al_truthy(WrP) of
                                true -> ['kill-all'];
                                false -> case ((not al_truthy(Is8)) andalso ((Op =:= 139) orelse (Op =:= 141) orelse (Op =:= 99))) of
                                    true -> ['kill-r', Reg, true];
                                    false -> ['kill-all']
                                end
                            end
                        end;
                        false -> case (al_truthy(RipP) andalso (Rk =:= load)) of
                            true -> ['load-flag', Reg, RipA];
                            false -> case (al_truthy(RipP) andalso (Rk =:= cmp0)) of
                                true -> ['cmp-m0', RipA];
                                false -> case (al_truthy(RipP) andalso (Op =:= 141)) of
                                    true -> ['lea-rip', Reg];
                                    false -> case ((Op =:= 141) andalso (not (Mod =:= 3))) of
                                        true -> ['lea-reg', Reg, Rm];
                                        false -> case ((Op =:= 137) andalso (RexW =:= 1) andalso (Mod =:= 3)) of
                                            true -> ['mov-rr', Rm, Reg];
                                            false -> case ((Op =:= 139) andalso (RexW =:= 1) andalso (Mod =:= 3)) of
                                                true -> ['mov-rr', Reg, Rm];
                                                false -> case ((Op =:= 137) andalso (RexW =:= 1) andalso al_truthy(RbpP)) of
                                                    true -> [spill, RbpD, Reg];
                                                    false -> case ((Op =:= 139) andalso (RexW =:= 1) andalso al_truthy(RbpP)) of
                                                        true -> [reload, Reg, RbpD];
                                                        false -> case ((Op =:= 137) andalso (not (Mod =:= 3)) andalso (Rm =:= 4)) of
                                                            true -> ['stk-store', Reg];
                                                            false -> case ((Op =:= 133) andalso (RexW =:= 1) andalso (Mod =:= 3) andalso (Reg =:= Rm)) of
                                                                true -> ['test-r', Reg];
                                                                false -> case (((Op =:= 131) orelse (Op =:= 129)) andalso
                                                                    (RexW =:= 1) andalso
                                                                    (Mod =:= 3) andalso
                                                                    (RegLo =:= 7) andalso
                                                                    (Iv =:= 0)) of
                                                                    true -> ['cmp-r0', Rm];
                                                                    false -> case al_truthy(CmpP) of
                                                                        true -> ['kill-flags'];
                                                                        false -> case (al_truthy(Is8) andalso ((Mod =:= 3) orelse al_truthy(xav_fp_alu_rm_p(Op)) orelse (Op =:= 138))) of
                                                                            true -> ['kill-all'];
                                                                            false -> case ((Op =:= 139) orelse (Op =:= 141) orelse (Op =:= 99)) of
                                                                                true -> ['kill-r', Reg, true];
                                                                                false -> case (al_truthy(xav_fp_alu_rm_p(Op)) orelse (Op =:= 105) orelse (Op =:= 107)) of
                                                                                    true -> ['kill-r', Reg, nil];
                                                                                    false -> case ((Mod =:= 3) andalso ((Op =:= 137) orelse (Op =:= 199) orelse (Op =:= 143))) of
                                                                                        true -> ['kill-r', Rm, true];
                                                                                        false -> case ((Mod =:= 3) andalso (not (Op =:= 255))) of
                                                                                            true -> ['kill-r', Rm, nil];
                                                                                            false -> case ((Mod =:= 3) andalso (Op =:= 255) andalso (RegLo =< 1)) of
                                                                                                true -> ['kill-r', Rm, nil];
                                                                                                false -> case ((Op =:= 255) andalso (RegLo =:= 6)) of
                                                                                                    true -> ['kill-mem', true];
                                                                                                    false -> case (al_truthy(WrP) andalso al_truthy(RbpP)) of
                                                                                                        true -> ['kill-slot', RbpD, WSz, ((Op =:= 136) orelse (Op =:= 137) orelse (Op =:= 198) orelse (Op =:= 199))];
                                                                                                        false -> case al_truthy(WrP) of
                                                                                                            true -> ['kill-mem', ((Op =:= 136) orelse (Op =:= 137) orelse (Op =:= 198) orelse (Op =:= 199))];
                                                                                                            false -> ['kill-all']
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
                        end
                    end
                end
            end
        end
    end.

%% Decode a 1-byte x86-64 opcode with ModRM (strict allowlist; fails closed on unknown opcodes).
% local
% -spec xav_fp_dec_1b_modrm(string(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), boolean(), boolean(), boolean()) -> list().
xav_fp_dec_1b_modrm(S, P0, Op, P, End, Pc, RexW, RexR, RexB, P66, Plock, Pseg) ->
    Mr = xav_fp_dec_modrm(S, P, End, RexR, RexB),
    PImm = al_at(Mr, 0),
    Mod = al_at(Mr, 1),
    Reg = al_at(Mr, 2),
    Rm = al_at(Mr, 3),
    RipP = al_at(Mr, 4),
    RbpP = al_at(Mr, 6),
    RbpD = al_at(Mr, 7),
    RegLo = (Reg band 7),
    case ((PImm < 0) orelse (not al_truthy(xav_fp_1b_modrm_ok_p(Op, RegLo)))) of
        true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
        false ->
            ImmSz = case ((Op =:= 128) orelse
                (Op =:= 131) orelse
                (Op =:= 192) orelse
                (Op =:= 193) orelse
                (Op =:= 198) orelse
                (Op =:= 107)) of
                true -> 1;
                false -> case ((Op =:= 246) andalso (RegLo =< 1)) of
                    true -> 1;
                    false -> case ((Op =:= 129) orelse
                        (Op =:= 199) orelse
                        (Op =:= 105) orelse
                        ((Op =:= 247) andalso (RegLo =< 1))) of
                        true -> case (al_truthy(P66) andalso (RexW =:= 0)) of
                            true -> 2;
                            false -> 4
                        end;
                        false -> 0
                    end
                end
            end,
            Pe = al_wrap((PImm + ImmSz)),
            case (Pe > End) of
                true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                false ->
                    Ln = al_wrap((Pe - P0)),
                    Iv = case (ImmSz =:= 0) of
                        true -> 0;
                        false -> case (ImmSz =:= 1) of
                            true -> case ((Op =:= 192) orelse (Op =:= 193) orelse (Op =:= 246)) of
                                true -> al_at(S, PImm);
                                false -> xav_fp_i8(S, PImm)
                            end;
                            false -> case (ImmSz =:= 2) of
                                true -> (al_at(S, PImm) bor al_wrap((al_at(S, al_wrap((PImm + 1))) bsl 8)));
                                false -> xav_fp_i32(S, PImm)
                            end
                        end
                    end,
                    Imms = case (ImmSz > 0) of
                        true -> [Iv];
                        false -> nil
                    end,
                    RipA = case al_truthy(RipP) of
                        true -> al_wrap((al_wrap((Pc + Ln)) + al_at(Mr, 5)));
                        false -> 0
                    end,
                    WrP = case Plock of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (Op =:= 136) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case (Op =:= 137) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case (Op =:= 198) of
                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                _ ->
                                                    case (Op =:= 199) of
                                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                        _ ->
                                                            case (Op =:= 134) of
                                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                _ ->
                                                                    case (Op =:= 135) of
                                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                        _ ->
                                                                            case case al_truthy(xav_fp_alu_mr_p(Op)) of
                                                                                true ->
                                                                                    ((not (Op =:= 56)) andalso (not (Op =:= 57)));
                                                                                false -> nil
                                                                            end of
                                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                                _ ->
                                                                                    ((Op =:= 192) orelse
                                                                                        (Op =:= 193) orelse
                                                                                        (Op =:= 208) orelse
                                                                                        (Op =:= 209) orelse
                                                                                        (Op =:= 210) orelse
                                                                                        (Op =:= 211) orelse
                                                                                        (((Op =:= 128) orelse (Op =:= 129) orelse (Op =:= 131)) andalso (not (RegLo =:= 7))) orelse
                                                                                        (((Op =:= 246) orelse (Op =:= 247)) andalso (RegLo >= 2) andalso (RegLo =< 3)) orelse
                                                                                        (Op =:= 254) orelse
                                                                                        ((Op =:= 255) andalso (RegLo =< 1)))
                                                                            end
                                                                    end
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end,
                    Rk = case (not al_truthy(RipP)) of
                        true -> nil;
                        false -> case al_truthy(Pseg) of
                            true -> case al_truthy(WrP) of
                                true -> write;
                                false -> read
                            end;
                            false -> case (Op =:= 141) of
                                true -> lea;
                                false -> case al_truthy(WrP) of
                                    true -> write;
                                    false -> case ((Op =:= 139) andalso (RexW =:= 1)) of
                                        true -> load;
                                        false -> case (((Op =:= 131) orelse (Op =:= 129)) andalso
                                            (RexW =:= 1) andalso
                                            (RegLo =:= 7) andalso
                                            (Iv =:= 0)) of
                                            true -> cmp0;
                                            false -> case ((Op =:= 133) orelse ((Op =:= 247) andalso (RegLo =< 1))) of
                                                true -> test;
                                                false -> read
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end,
                    Kind = case ((Op =:= 255) andalso (RegLo =:= 2)) of
                        true -> icall;
                        false -> case ((Op =:= 255) andalso (RegLo =:= 4)) of
                            true -> ijmp;
                            false -> other
                        end
                    end,
                    Rop = xav_fp_1b_rop(Op, Mod, Reg, Rm, RegLo, RexW, P66, Pseg, RipP, Rk, RipA, RbpP, RbpD, WrP, Iv),
                    al_vec([Ln, Kind, 0, 0, Rk, RipA, Imms, nil, Rop])
            end
    end.

%% Consume legacy prefixes and optional REX byte, then dispatch to VEX / EVEX / 0F / 1-byte decoder (fail-closed).
% local
% -spec xav_fp_dec_pfx(string(), integer(), integer(), integer(), integer(), boolean(), boolean(), boolean(), boolean(), boolean()) -> list().
xav_fp_dec_pfx(S, P0, P, End, Pc, P66, Pf2, Pf3, Plock, Pseg) ->
    case ((P >= End) orelse (al_wrap((P - P0)) > 4)) of
        true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
        false ->
            B = al_at(S, P),
            case (B =:= 102) of
                true -> xav_fp_dec_pfx(S, P0, al_wrap((P + 1)), End, Pc, true, Pf2, Pf3, Plock, Pseg);
                false -> case (B =:= 242) of
                    true -> xav_fp_dec_pfx(S, P0, al_wrap((P + 1)), End, Pc, P66, true, Pf3, Plock, Pseg);
                    false -> case (B =:= 243) of
                        true -> xav_fp_dec_pfx(S, P0, al_wrap((P + 1)), End, Pc, P66, Pf2, true, Plock, Pseg);
                        false -> case (B =:= 240) of
                            true -> xav_fp_dec_pfx(S, P0, al_wrap((P + 1)), End, Pc, P66, Pf2, Pf3, true, Pseg);
                            false -> case ((B =:= 101) orelse
                                (B =:= 100) orelse
                                (B =:= 46) orelse
                                (B =:= 38) orelse
                                (B =:= 54) orelse
                                (B =:= 62)) of
                                true -> xav_fp_dec_pfx(S, P0, al_wrap((P + 1)), End, Pc, P66, Pf2, Pf3, Plock, true);
                                false -> case ((B =:= 196) orelse (B =:= 197)) of
                                    true -> xav_fp_dec_vex(S, P0, P, End, Pc);
                                    false -> case (B =:= 98) of
                                        true -> xav_fp_dec_evex(S, P0, P, End, Pc);
                                        false -> HasRex = ((B >= 64) andalso (B =< 79)),
                                        RexW = case al_truthy(HasRex) of
                                            true -> ((B bsr 3) band 1);
                                            false -> 0
                                        end,
                                        RexR = case al_truthy(HasRex) of
                                            true -> ((B bsr 2) band 1);
                                            false -> 0
                                        end,
                                        RexB = case al_truthy(HasRex) of
                                            true -> (B band 1);
                                            false -> 0
                                        end,
                                        P1 = case al_truthy(HasRex) of
                                            true -> al_wrap((P + 1));
                                            false -> P
                                        end,
                                        case (P1 >= End) of
                                            true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                            false ->
                                                Op = al_at(S, P1),
                                                P2 = al_wrap((P1 + 1)),
                                                case (Op =:= 15) of
                                                    true -> xav_fp_dec_0f(S, P0, P2, End, Pc, RexR, RexB);
                                                    false -> case (Op =:= 232) of
                                                        true -> case (al_wrap((P2 + 4)) > End) of
                                                            true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                                            false ->
                                                                Ln = al_wrap((al_wrap((P2 + 4)) - P0)),
                                                                Tgt = al_wrap((al_wrap((Pc + Ln)) + xav_fp_i32(S, P2))),
                                                                al_vec([Ln, call, Tgt, 0, nil, 0, nil, nil, ['direct-call', Tgt]])
                                                        end;
                                                        false -> case (Op =:= 233) of
                                                            true -> case (al_wrap((P2 + 4)) > End) of
                                                                true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                                                false ->
                                                                    Ln_1 = al_wrap((al_wrap((P2 + 4)) - P0)),
                                                                    al_vec([Ln_1, jmp, al_wrap((al_wrap((Pc + Ln_1)) + xav_fp_i32(S, P2))), 0, nil, 0, nil, nil, [nop]])
                                                            end;
                                                            false -> case (Op =:= 235) of
                                                                true -> case (P2 >= End) of
                                                                    true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                                                    false ->
                                                                        Ln_2 = al_wrap((al_wrap((P2 + 1)) - P0)),
                                                                        al_vec([Ln_2, jmp, al_wrap((al_wrap((Pc + Ln_2)) + xav_fp_i8(S, P2))), 0, nil, 0, nil, nil, [nop]])
                                                                end;
                                                                false -> case ((Op >= 112) andalso (Op =< 127)) of
                                                                    true -> case (P2 >= End) of
                                                                        true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                                                        false ->
                                                                            Ln_3 = al_wrap((al_wrap((P2 + 1)) - P0)),
                                                                            al_vec([
                                                                                Ln_3,
                                                                                jcc,
                                                                                al_wrap((al_wrap((Pc + Ln_3)) + xav_fp_i8(S, P2))),
                                                                                (Op band 15),
                                                                                nil,
                                                                                0,
                                                                                nil,
                                                                                nil,
                                                                                [nop]
                                                                            ])
                                                                    end;
                                                                    false -> case (Op =:= 195) of
                                                                        true -> al_vec([al_wrap((P2 - P0)), ret, 0, 0, nil, 0, nil, nil, [nop]]);
                                                                        false -> case (Op =:= 204) of
                                                                            true -> al_vec([al_wrap((P2 - P0)), trap, 0, 0, nil, 0, nil, nil, [nop]]);
                                                                            false -> case (Op =:= 144) of
                                                                                true -> al_vec([al_wrap((P2 - P0)), nop, 0, 0, nil, 0, nil, nil, [nop]]);
                                                                                false -> case ((Op =:= 153) orelse
                                                                                    (Op =:= 152) orelse
                                                                                    (Op =:= 156) orelse
                                                                                    (Op =:= 157) orelse
                                                                                    (Op =:= 201) orelse
                                                                                    (Op =:= 248) orelse
                                                                                    (Op =:= 249) orelse
                                                                                    (Op =:= 252) orelse
                                                                                    (Op =:= 253) orelse
                                                                                    ((Op >= 164) andalso (Op =< 167)) orelse
                                                                                    ((Op >= 170) andalso (Op =< 175))) of
                                                                                    true -> al_vec([al_wrap((P2 - P0)), other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                                                                    false -> case ((Op >= 80) andalso (Op =< 95)) of
                                                                                        true -> al_vec([
                                                                                            al_wrap((P2 - P0)),
                                                                                            other,
                                                                                            0,
                                                                                            0,
                                                                                            nil,
                                                                                            0,
                                                                                            nil,
                                                                                            nil,
                                                                                            case (Op >= 88) of
                                                                                                true -> ['pop-r', (al_wrap((Op - 88)) bor al_wrap((RexB bsl 3)))];
                                                                                                false -> ['push-r', (al_wrap((Op - 80)) bor al_wrap((RexB bsl 3)))]
                                                                                            end
                                                                                        ]);
                                                                                        false -> case (Op =:= 106) of
                                                                                            true -> case (P2 >= End) of
                                                                                                true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                                                                                false ->
                                                                                                    al_vec([
                                                                                                        al_wrap((al_wrap((P2 + 1)) - P0)),
                                                                                                        other,
                                                                                                        0,
                                                                                                        0,
                                                                                                        nil,
                                                                                                        0,
                                                                                                        [xav_fp_i8(S, P2)],
                                                                                                        nil,
                                                                                                        ['push-imm']
                                                                                                    ])
                                                                                            end;
                                                                                            false -> case (Op =:= 104) of
                                                                                                true -> case (al_wrap((P2 + 4)) > End) of
                                                                                                    true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                                                                                    false ->
                                                                                                        al_vec([
                                                                                                            al_wrap((al_wrap((P2 + 4)) - P0)),
                                                                                                            other,
                                                                                                            0,
                                                                                                            0,
                                                                                                            nil,
                                                                                                            0,
                                                                                                            [xav_fp_i32(S, P2)],
                                                                                                            nil,
                                                                                                            ['push-imm']
                                                                                                        ])
                                                                                                end;
                                                                                                false -> case ((Op >= 184) andalso (Op =< 191)) of
                                                                                                    true -> Isz = case (RexW =:= 1) of
                                                                                                        true -> 8;
                                                                                                        false -> 4
                                                                                                    end,
                                                                                                    R = (al_wrap((Op - 184)) bor al_wrap((RexB bsl 3))),
                                                                                                    case (al_wrap((P2 + Isz)) > End) of
                                                                                                        true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                                                                                        false ->
                                                                                                            Iv = case (Isz =:= 8) of
                                                                                                                true -> xav_fp_u64(S, P2);
                                                                                                                false -> xav_fp_u32(S, P2)
                                                                                                            end,
                                                                                                            al_vec([al_wrap((al_wrap((P2 + Isz)) - P0)), other, 0, 0, nil, 0, [Iv], nil, ['kill-r', R, true]])
                                                                                                    end;
                                                                                                    false -> case ((Op >= 176) andalso (Op =< 183)) of
                                                                                                        true -> case (P2 >= End) of
                                                                                                            true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                                                                                            false -> al_vec([al_wrap((al_wrap((P2 + 1)) - P0)), other, 0, 0, nil, 0, [al_at(S, P2)], nil, ['kill-all']])
                                                                                                        end;
                                                                                                        false -> case ((Op =:= 5) orelse
                                                                                                            (Op =:= 13) orelse
                                                                                                            (Op =:= 21) orelse
                                                                                                            (Op =:= 29) orelse
                                                                                                            (Op =:= 37) orelse
                                                                                                            (Op =:= 45) orelse
                                                                                                            (Op =:= 53) orelse
                                                                                                            (Op =:= 61) orelse
                                                                                                            (Op =:= 169)) of
                                                                                                            true -> case (al_wrap((P2 + 4)) > End) of
                                                                                                                true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                                                                                                false ->
                                                                                                                    al_vec([
                                                                                                                        al_wrap((al_wrap((P2 + 4)) - P0)),
                                                                                                                        other,
                                                                                                                        0,
                                                                                                                        0,
                                                                                                                        nil,
                                                                                                                        0,
                                                                                                                        [xav_fp_i32(S, P2)],
                                                                                                                        nil,
                                                                                                                        case ((Op =:= 61) orelse (Op =:= 169)) of
                                                                                                                            true -> ['kill-flags'];
                                                                                                                            false -> ['kill-r', 0, nil]
                                                                                                                        end
                                                                                                                    ])
                                                                                                            end;
                                                                                                            false -> case ((Op =:= 4) orelse
                                                                                                                (Op =:= 12) orelse
                                                                                                                (Op =:= 20) orelse
                                                                                                                (Op =:= 28) orelse
                                                                                                                (Op =:= 36) orelse
                                                                                                                (Op =:= 44) orelse
                                                                                                                (Op =:= 52) orelse
                                                                                                                (Op =:= 60) orelse
                                                                                                                (Op =:= 168)) of
                                                                                                                true -> case (P2 >= End) of
                                                                                                                    true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                                                                                                    false ->
                                                                                                                        al_vec([
                                                                                                                            al_wrap((al_wrap((P2 + 1)) - P0)),
                                                                                                                            other,
                                                                                                                            0,
                                                                                                                            0,
                                                                                                                            nil,
                                                                                                                            0,
                                                                                                                            [al_at(S, P2)],
                                                                                                                            nil,
                                                                                                                            case ((Op =:= 60) orelse (Op =:= 168)) of
                                                                                                                                true -> ['kill-flags'];
                                                                                                                                false -> ['kill-all']
                                                                                                                            end
                                                                                                                        ])
                                                                                                                end;
                                                                                                                false -> case (Op =:= 194) of
                                                                                                                    true -> case (al_wrap((P2 + 2)) > End) of
                                                                                                                        true -> al_vec([-1, other, 0, 0, nil, 0, nil, nil, ['kill-all']]);
                                                                                                                        false -> al_vec([al_wrap((al_wrap((P2 + 2)) - P0)), ret, 0, 0, nil, 0, nil, nil, [nop]])
                                                                                                                    end;
                                                                                                                    false -> xav_fp_dec_1b_modrm(S, P0, Op, P2, End, Pc, RexW, RexR, RexB, P66, Plock, Pseg)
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
                            end
                        end
                    end
                end
            end
    end.

%% Decode one x86-64 instruction at file offset `p` (virtual address `pc`), returning the 9-element tuple.
% -spec xav_fp_decode_one(string(), integer(), integer(), integer()) -> list().
xav_fp_decode_one(S, P, End, Pc) ->
    xav_fp_dec_pfx(S, P, P, End, Pc, nil, nil, nil, nil, nil).

%% Convert a list to a vector in O(N) via in-place `!vec` updates.
% local
% !unique: V: (!vec any)
% -spec xav_fp_l2v_loop(list(), list(any()), integer()) -> list().
xav_fp_l2v_loop(Xs, V, I) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> V;
        false -> xav_fp_l2v_loop(al_cdr(Xs), al_put(V, I, al_car(Xs)), al_wrap((I + 1)))
    end.

%% Allocate and fill a vector from list `xs` in O(N).
% local
% -spec xav_fp_list_to_vec(list()) -> list().
xav_fp_list_to_vec(Xs) ->
    xav_fp_l2v_loop(Xs, al_vec(lists:duplicate(xav_list_len(Xs), nil)), 0).

%% Decode all instructions of item `[start-va, end-va)` from `elf`, returning `#(err insts-vec off-to-idx)`.
% local
% -spec xav_fp_decode_item_loop(string(), integer(), integer(), integer(), integer(), map(), list()) -> list().
xav_fp_decode_item_loop(Elf, P, End, Vbase, Idx, O2i, Acc) ->
    case (P >= End) of
        true -> al_vec(["", xav_fp_list_to_vec(lists:reverse(Acc)), O2i]);
        false ->
            Pc = al_wrap((Vbase + P)),
            D = xav_fp_decode_one(Elf, P, End, Pc),
            Ln = al_at(D, 0),
            case ((Ln =< 0) orelse (al_wrap((P + Ln)) > End)) of
                true -> al_vec([("failed to decode x86-64 instruction at VA " ++ al_str(Pc)), al_vec([]), O2i]);
                false ->
                    xav_fp_decode_item_loop(
                        Elf,
                        al_wrap((P + Ln)),
                        End,
                        Vbase,
                        al_wrap((Idx + 1)),
                        al_put(O2i, Pc, Idx),
                        al_cons(al_vec([
                            Pc,
                            Ln,
                            al_at(D, 1),
                            al_at(D, 2),
                            al_at(D, 3),
                            al_at(D, 4),
                            al_at(D, 5),
                            al_at(D, 6),
                            al_at(D, 7),
                            al_at(D, 8)
                        ]), Acc)
                    )
            end
    end.

%% Trusted stub names allowed in `(stub NAME tramp ...)` records (all compiler trampolines + HW crypto/PQC/ECC/FFI leaves).
% local
% -spec xav_fp_known_stub_p(string()) -> boolean().
xav_fp_known_stub_p(Nm) ->
    ((Nm =:= "_start") orelse
        (Nm =:= "m4b_detect_cpu_features") orelse
        (Nm =:= "m4b_detect_sse42") orelse
        (Nm =:= "m4b_detect_sse41") orelse
        (Nm =:= "m4b_detect_avx512vl_dq") orelse
        (Nm =:= "m4b_cstr_eq") orelse
        (Nm =:= "m4b_cstr_len") orelse
        (Nm =:= "m4b_write_u64") orelse
        (Nm =:= "m4b_print_gc_stats") orelse
        (Nm =:= "m4b_parse_cli_dashdash") orelse
        (Nm =:= "m4b_run_cli_call") orelse
        (Nm =:= "rt_gc_entry") orelse
        (Nm =:= "rt_call_clo") orelse
        (Nm =:= "rt_tail_guard") orelse
        (Nm =:= "rt_tail_guard_ret") orelse
        (Nm =:= "rt_tail_guard_chk") orelse
        (Nm =:= "rt_x64_wr_slow") orelse
        (Nm =:= "rt_call_clo_vec") orelse
        (Nm =:= "rt_catch_barrier") orelse
        (Nm =:= "rt_bad_ret") orelse
        (Nm =:= "rt_unwind_return") orelse
        (Nm =:= "rt_b_xa_try") orelse
        (Nm =:= "rt_try_catch") orelse
        (Nm =:= "rt_m4b_ur_arena_r15") orelse
        (Nm =:= "rt_clone_thread") orelse
        (Nm =:= "rt_sb_longjmp") orelse
        (Nm =:= "rt_jit_invoke_tramp") orelse
        (Nm =:= "rt_sb_catch") orelse
        (Nm =:= "rt_crc32c_hw") orelse
        (Nm =:= "rt_sandbox_worker_main") orelse
        (Nm =:= "rt_w2s_jit_cli_exec") orelse
        (Nm =:= "rt_w2s_jit_cli_cleanup") orelse
        (Nm =:= "rt_b_xa_jit_call") orelse
        (Nm =:= "xa_init_program") orelse
        (Nm =:= "rt_w2s_unwind_try_jit") orelse
        (Nm =:= "rt_thr_pthread_start") orelse
        (Nm =:= "rt_sha256_blocks_shani") orelse
        (Nm =:= "rt_sha1_blocks_shani") orelse
        (Nm =:= "rt_aead_hw_probe") orelse
        (Nm =:= "rt_aead_aes128_ecb_hw") orelse
        (Nm =:= "rt_aead_aes_ecb_hw") orelse
        (Nm =:= "rt_aead_aes128_cbcmac_hw") orelse
        (Nm =:= "rt_aead_aes128_ctr_hw") orelse
        (Nm =:= "rt_aead_aes128_gcm_hw") orelse
        (Nm =:= "rt_aead_aes256_gcm_hw") orelse
        (Nm =:= "rt_adler32_hw") orelse
        (Nm =:= "rt_aead_aes256_gcm_siv_hw") orelse
        (Nm =:= "rt_argon2_fill_block_avx512") orelse
        (Nm =:= "rt_argon2_fill_block_avx2") orelse
        (Nm =:= "rt_cg3_probe") orelse
        (Nm =:= "rt_crc32_ieee_hw") orelse
        (Nm =:= "rt_media_hw_probe") orelse
        (Nm =:= "rt_aead_chacha20_avx2") orelse
        (Nm =:= "rt_aead_chacha20_avx512") orelse
        (Nm =:= "rt_aead_poly1305_x64") orelse
        (Nm =:= "rt_sha512_hw_probe") orelse
        (Nm =:= "rt_sha512_blocks_hw") orelse
        (Nm =:= "rt_sha512_blocks_avx512") orelse
        (Nm =:= "rt_pqc_hw_probe") orelse
        (Nm =:= "rt_keccak1x_hw") orelse
        (Nm =:= "rt_keccak1x_avx512") orelse
        (Nm =:= "rt_keccak1x_absorb_avx512") orelse
        (Nm =:= "rt_keccak4x_hw") orelse
        (Nm =:= "rt_ntt_avx2") orelse
        (Nm =:= "rt_pqmul_avx2") orelse
        (Nm =:= "rt_ecc_hw_probe") orelse
        (Nm =:= "rt_fe25519_mul_hw") orelse
        (Nm =:= "rt_fe25519_sq_hw") orelse
        (Nm =:= "rt_p256_mont_mul_hw") orelse
        (Nm =:= "rt_p256_mont_sq_hw") orelse
        (Nm =:= "rt_fe25519_add_hw") orelse
        (Nm =:= "rt_fe25519_sub_hw") orelse
        (Nm =:= "rt_p256_add_hw") orelse
        (Nm =:= "rt_p256_sub_hw") orelse
        (Nm =:= "rt_p256_dbl_hw") orelse
        (Nm =:= "rt_p256_madd_hw") orelse
        (Nm =:= "rt_fe25519_ed_dbl_hw") orelse
        (Nm =:= "rt_fe25519_ed_add_hw") orelse
        (Nm =:= "rt_ecc_lookup_hw") orelse
        (Nm =:= "rt_p384_mont_mul_hw") orelse
        (Nm =:= "rt_p384_mont_sq_hw") orelse
        (Nm =:= "rt_p384_add_hw") orelse
        (Nm =:= "rt_p384_sub_hw") orelse
        (Nm =:= "rt_p384_lookup_hw") orelse
        (Nm =:= "rt_modexp_hw_probe") orelse
        (Nm =:= "rt_mont_mul_hw") orelse
        (Nm =:= "rt_mont_sqr_hw") orelse
        (Nm =:= "rt_mont_gather_hw") orelse
        (Nm =:= "rt_mont_rmodn_hw") orelse
        (Nm =:= "rt_ffi_bmi2_probe") orelse
        (Nm =:= "rt_ffi_leb128_dec_bmi2") orelse
        (Nm =:= "rt_ffi_leb128_enc_bmi2") orelse
        (Nm =:= "rt_bytes_notstr") orelse
        (Nm =:= "rt_f64_xmm0_to_int") orelse
        ((al_len(Nm) >= 12) andalso (al_sub(Nm, 0, 12) =:= "rt_err_i64_r"))).

%% Known trusted HW stubs gated by their own CPUID/XGETBV probe (AES-NI/VAES/VPCLMULQDQ/AVX2/AVX-512),
%% allowed to execute non-FMA3/non-F16C AVX2 integer instructions (`'avx2`), never `'fma` or `'f16c`.
% local
% -spec xav_fp_hw_avx2_stub_p(string()) -> boolean().
xav_fp_hw_avx2_stub_p(Nm) ->
    ((Nm =:= "rt_aead_aes128_gcm_hw") orelse
        (Nm =:= "rt_aead_aes256_gcm_hw") orelse
        (Nm =:= "rt_aead_aes256_gcm_siv_hw") orelse
        (Nm =:= "rt_aead_chacha20_avx2") orelse
        (Nm =:= "rt_aead_chacha20_avx512") orelse
        (Nm =:= "rt_argon2_fill_block_avx2") orelse
        (Nm =:= "rt_argon2_fill_block_avx512") orelse
        (Nm =:= "rt_sha512_blocks_avx512") orelse
        (Nm =:= "rt_keccak1x_avx512") orelse
        (Nm =:= "rt_keccak1x_absorb_avx512") orelse
        (Nm =:= "rt_keccak4x_hw") orelse
        (Nm =:= "rt_ntt_avx2") orelse
        (Nm =:= "rt_pqmul_avx2") orelse
        (Nm =:= "rt_adler32_hw") orelse
        (Nm =:= "rt_crc32_ieee_hw")).

%% Verifier's copy of `xa-be-x64-peep-rt-sv-p` (`RtSv`): rule (d) requires `P'` to be disjoint from `RtSv`.
% local
% -spec xav_fp_rtsv_p(string()) -> boolean().
xav_fp_rtsv_p(Nm) ->
    ((Nm =:= "rt_str_range_to_sym") orelse
        (Nm =:= "rt_b_string_append") orelse
        (Nm =:= "rt_b_string_length") orelse
        (Nm =:= "rt_b_cons") orelse
        (Nm =:= "rt_b_vec") orelse
        (Nm =:= "rt_b_number_to_string")).

%% Parse `(items ...)` into a sorted vector `#(name kind start end extra sha edges)`, enforcing unique names, tiling, and SHA-256.
% local
% -spec xav_fp_parse_items(list(), string(), integer(), integer(), integer(), map(), list()) -> list().
xav_fp_parse_items(Xs, Elf, Vbase, TextEnd, PrevEnd, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            CodeEndVa = al_wrap((Vbase + TextEnd)),
            case (Acc =:= nil orelse Acc =:= []) of
                true -> al_vec(["rt-air-v1 items list is empty", al_vec([])]);
                false -> case (al_wrap((CodeEndVa - PrevEnd)) > 15) of
                    true -> al_vec(["uncovered trailing executable bytes past last item", al_vec([])]);
                    false -> case (not al_truthy(xav_fp_pad_bytes_p(Elf, al_wrap((PrevEnd - Vbase)), TextEnd))) of
                        true -> al_vec(["non-padding executable bytes after last tiled item", al_vec([])]);
                        false -> al_vec(["", xav_fp_list_to_vec(lists:reverse(Acc))])
                    end
                end
            end;
        false ->
            It = al_car(Xs),
            Kd = case (is_list(It) andalso It =/= []) of
                true -> al_car(It);
                false -> nil
            end,
            case (not ((is_list(It) andalso It =/= []) andalso
                ((Kd =:= stub) orelse (Kd =:= rt) orelse (Kd =:= user)))) of
                true -> al_vec(["malformed rt-air-v1 item record", al_vec([])]);
                false ->
                    Nm = al_nth(1, It),
                    St = al_nth(3, It),
                    En = al_nth(4, It),
                    Ex = case (Kd =:= stub) of
                        true -> al_nth(2, It);
                        false -> case (Kd =:= rt) of
                            true -> al_nth(5, It);
                            false -> al_nth(2, It)
                        end
                    end,
                    Sh = case (Kd =:= stub) of
                        true -> al_nth(5, It);
                        false -> case (Kd =:= rt) of
                            true -> al_nth(6, It);
                            false -> al_nth(5, It)
                        end
                    end,
                    Ed = case ((Kd =:= rt) andalso (xav_list_len(It) >= 8)) of
                        true -> al_nth(7, It);
                        false -> case ((Kd =:= user) andalso (xav_list_len(It) >= 7)) of
                            true -> al_nth(6, It);
                            false -> nil
                        end
                    end,
                    case (not (is_list(Nm) andalso
                        al_truthy(fixnump(St)) andalso
                        al_truthy(fixnump(En)) andalso
                        is_list(Sh) andalso
                        (St < En))) of
                        true -> al_vec([("invalid item bounds or hash for " ++ al_str(Nm)), al_vec([])]);
                        false -> case maps:is_key(Nm, Seen) of
                            true -> al_vec([("duplicate rt-air-v1 item name: " ++ Nm), al_vec([])]);
                            false -> case ((St < al_wrap((Vbase + 192))) orelse (En > al_wrap((Vbase + TextEnd)))) of
                                true -> al_vec([("item outside executable code interval [192, text_end): " ++ Nm), al_vec([])]);
                                false -> case (St < PrevEnd) of
                                    true -> al_vec([("overlapping tiled items at " ++ Nm), al_vec([])]);
                                    false -> case (al_wrap((St - PrevEnd)) > 15) of
                                        true -> al_vec([("gap > 15 bytes before tiled item " ++ Nm), al_vec([])]);
                                        false -> case (not al_truthy(xav_fp_pad_bytes_p(Elf, al_wrap((PrevEnd - Vbase)), al_wrap((St - Vbase))))) of
                                            true -> al_vec([("non-padding executable bytes in gap before " ++ Nm), al_vec([])]);
                                            false -> case ((Kd =:= stub) andalso ((not (Ex =:= tramp)) orelse (not al_truthy(xav_fp_known_stub_p(Nm))))) of
                                                true -> al_vec([("unknown or unsupported stub: " ++ Nm), al_vec([])]);
                                                false -> case (not (xav_fp_sha256_hex(al_sub(Elf, al_wrap((St - Vbase)), al_wrap((En - Vbase)))) =:= Sh)) of
                                                    true -> al_vec([("image bytes do not match recorded MACH-SHA for " ++ Nm), al_vec([])]);
                                                    false -> xav_fp_parse_items(
                                                        al_cdr(Xs),
                                                        Elf,
                                                        Vbase,
                                                        TextEnd,
                                                        En,
                                                        al_put(Seen, Nm, true),
                                                        al_cons(al_vec([Nm, Kd, St, En, Ex, Sh, Ed]), Acc)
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
    end.

%% Inspect immediate operands of one instruction: reject flag-word/detector-interior/gap immediates,
%% and emit `(imm-addr callee pc)` into `cedges` for any immediate falling in `[vbase+192, vbase+text_end)`.
% local
% -spec xav_fp_check_imms(list(), string(), integer(), list(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), list()) -> {string(), list()}.
xav_fp_check_imms(Imms, Nm, Pc, Iv, Niv, DetSt, DetEn, Vbase, TextEnd, GFma, GF16, GS41, G512, Cedges) ->
    case (Imms =:= nil orelse Imms =:= []) of
        true -> al_cons("", Cedges);
        false ->
            V = al_car(Imms),
            case (al_truthy(xav_fp_in_flag_p(V, GFma)) orelse
                al_truthy(xav_fp_in_flag_p(V, GF16)) orelse
                ((GS41 > 0) andalso al_truthy(xav_fp_in_flag_p(V, GS41))) orelse
                ((G512 > 0) andalso al_truthy(xav_fp_in_flag_p(V, G512)))) of
                true -> [(Nm ++ "@" ++ al_str(Pc) ++ ": immediate operand lies in guard flag word [G, G+8)")];
                false -> case ((V >= al_wrap((Vbase + 192))) andalso (V < al_wrap((Vbase + TextEnd)))) of
                    true -> Tit = xav_fp_find_item(Iv, 0, Niv, V),
                    case (Tit =:= nil orelse Tit =:= []) of
                        true -> [(Nm ++ "@" ++ al_str(Pc) ++ ": immediate code address points into alignment gap")];
                        false -> case ((V > DetSt) andalso (V < DetEn)) of
                            true -> [(Nm ++ "@" ++ al_str(Pc) ++ ": immediate code address targets interior of detector")];
                            false -> xav_fp_check_imms(
                                al_cdr(Imms),
                                Nm,
                                Pc,
                                Iv,
                                Niv,
                                DetSt,
                                DetEn,
                                Vbase,
                                TextEnd,
                                GFma,
                                GF16,
                                GS41,
                                G512,
                                al_cons(['imm-addr', al_at(Tit, 0), Pc], Cedges)
                            )
                        end
                    end;
                    false -> xav_fp_check_imms(
                        al_cdr(Imms),
                        Nm,
                        Pc,
                        Iv,
                        Niv,
                        DetSt,
                        DetEn,
                        Vbase,
                        TextEnd,
                        GFma,
                        GF16,
                        GS41,
                        G512,
                        Cedges
                    )
                end
            end
    end.

%% Inspect all decoded instructions of one item: check immediates, exclusive flag writes/lea, RW data-objs,
%% detector offset-0 rule (by canonical address `det-st`), mid-instruction targets, `M(f)` edges, and closure edges.
%% Returns `#(err m-edges closure-edges interior-entries)`.
% local
% -spec xav_fp_check_item_insts(list(), map(), integer(), integer(), list(), list(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), list(), list(), list(), list()) -> list().
xav_fp_check_item_insts(Insts, O2i, I, N, It, Iv, Niv, DetSt, DetEn, SseSt, Vbase, TextEnd, Dv, RwEnd, GFma, GF16, GS41, G512, Dranges, Edges, Cedges, Entries) ->
    case (I >= N) of
        true -> al_vec(["", lists:reverse(Edges), lists:reverse(Cedges), Entries]);
        false ->
            Ins = al_at(Insts, I),
            Pc = al_at(Ins, 0),
            Kd = al_at(Ins, 2),
            Tgt = al_at(Ins, 3),
            Rk = al_at(Ins, 5),
            Ra = al_at(Ins, 6),
            Imms = al_at(Ins, 7),
            Fpx = al_at(Ins, 8),
            Nm = al_at(It, 0),
            Ist = al_at(It, 2),
            Ien = al_at(It, 3),
            DetP = (Ist =:= DetSt),
            S41DetP = ((al_at(It, 1) =:= stub) andalso (Nm =:= "m4b_detect_sse41")),
            A512DetP = ((al_at(It, 1) =:= stub) andalso (Nm =:= "m4b_detect_avx512vl_dq")),
            Ir = xav_fp_check_imms(
                Imms,
                Nm,
                Pc,
                Iv,
                Niv,
                DetSt,
                DetEn,
                Vbase,
                TextEnd,
                GFma,
                GF16,
                GS41,
                G512,
                Cedges
            ),
            case (not (al_car(Ir) =:= "")) of
                true -> al_vec([al_car(Ir), nil, nil, nil]);
                false -> case ((al_at(It, 1) =:= stub) andalso
                    (not (Fpx =:= nil orelse Fpx =:= [])) andalso
                    (not (((Fpx =:= avx2) orelse (Fpx =:= avx512)) andalso al_truthy(xav_fp_hw_avx2_stub_p(Nm))))) of
                    true -> al_vec([("stub " ++ Nm ++ " contains forbidden FMA/F16C instruction"), nil, nil, nil]);
                    false -> case ((not (Rk =:= nil orelse Rk =:= [])) andalso
                        (al_truthy(xav_fp_overlap_flag_p(Ra, 8, GFma)) orelse
                            al_truthy(xav_fp_overlap_flag_p(Ra, 8, GF16))) andalso
                        ((Rk =:= lea) orelse
                            ((not al_truthy(DetP)) andalso (Rk =:= write)) orelse
                            ((not al_truthy(DetP)) andalso (not ((Rk =:= load) orelse (Rk =:= cmp0) orelse (Rk =:= test)))))) of
                        true -> al_vec([
                            (Nm ++ "@" ++ al_str(Pc) ++ ": forbidden RIP-relative access to guard flag (" ++ al_str(Rk) ++ ")"),
                            nil,
                            nil,
                            nil
                        ]);
                        false -> case ((not (Rk =:= nil orelse Rk =:= [])) andalso
                            (GS41 > 0) andalso
                            al_truthy(xav_fp_overlap_flag_p(Ra, 8, GS41)) andalso
                            ((Rk =:= lea) orelse
                                ((not al_truthy(S41DetP)) andalso (Rk =:= write)) orelse
                                ((not al_truthy(S41DetP)) andalso
                                    (not ((Rk =:= load) orelse (Rk =:= cmp0) orelse (Rk =:= test)))))) of
                            true -> al_vec([
                                (Nm ++ "@" ++ al_str(Pc) ++ ": forbidden RIP-relative access to guard flag (" ++ al_str(Rk) ++ ")"),
                                nil,
                                nil,
                                nil
                            ]);
                            false -> case ((not (Rk =:= nil orelse Rk =:= [])) andalso
                                (G512 > 0) andalso
                                al_truthy(xav_fp_overlap_flag_p(Ra, 8, G512)) andalso
                                ((Rk =:= lea) orelse
                                    ((not al_truthy(A512DetP)) andalso (Rk =:= write)) orelse
                                    ((not al_truthy(A512DetP)) andalso
                                        (not ((Rk =:= load) orelse (Rk =:= cmp0) orelse (Rk =:= test)))))) of
                                true -> al_vec([
                                    (Nm ++ "@" ++ al_str(Pc) ++ ": forbidden RIP-relative access to guard flag (" ++ al_str(Rk) ++ ")"),
                                    nil,
                                    nil,
                                    nil
                                ]);
                                false -> case ((not (Rk =:= nil orelse Rk =:= [])) andalso
                                    (Ra >= Dv) andalso
                                    (Ra < RwEnd) andalso
                                    (not al_truthy(xav_fp_in_data_objs_p(Dranges, Ra)))) of
                                    true -> al_vec([
                                        (Nm ++ "@" ++ al_str(Pc) ++ ": RIP-relative RW reference outside data-objs: " ++ al_str(Ra)),
                                        nil,
                                        nil,
                                        nil
                                    ]);
                                    false -> case ((not (Rk =:= nil orelse Rk =:= [])) andalso
                                        (Ra >= Vbase) andalso
                                        (Ra < al_wrap((Vbase + 192)))) of
                                        true -> al_vec([
                                            (Nm ++ "@" ++ al_str(Pc) ++ ": RIP-relative reference into ELF header prefix"),
                                            nil,
                                            nil,
                                            nil
                                        ]);
                                        false -> case ((not (Rk =:= nil orelse Rk =:= [])) andalso (Ra > DetSt) andalso (Ra < DetEn)) of
                                            true -> al_vec([
                                                (Nm ++ "@" ++ al_str(Pc) ++ ": RIP-relative reference targets interior of detector"),
                                                nil,
                                                nil,
                                                nil
                                            ]);
                                            false -> case ((Kd =:= call) orelse (Kd =:= jmp) orelse (Kd =:= jcc)) of
                                                true -> case ((Tgt >= Vbase) andalso (Tgt < al_wrap((Vbase + 192)))) of
                                                    true -> al_vec([(Nm ++ "@" ++ al_str(Pc) ++ ": branch/call targets ELF header prefix"), nil, nil, nil]);
                                                    false -> case ((Tgt >= Ist) andalso (Tgt < Ien)) of
                                                        true -> case (not maps:is_key(Tgt, O2i)) of
                                                            true -> al_vec([
                                                                (Nm ++ "@" ++ al_str(Pc) ++ ": intra-item branch/call targets mid-instruction offset " ++ al_str(Tgt)),
                                                                nil,
                                                                nil,
                                                                nil
                                                            ]);
                                                            false -> case ((Kd =:= call) andalso (not (Tgt =:= Ist)) andalso (not (al_at(It, 1) =:= stub))) of
                                                                true -> al_vec([
                                                                    (Nm ++ "@" ++ al_str(Pc) ++ ": call targets nonzero interior offset of self"),
                                                                    nil,
                                                                    nil,
                                                                    nil
                                                                ]);
                                                                false -> case (Kd =:= call) of
                                                                    true -> xav_fp_check_item_insts(
                                                                        Insts,
                                                                        O2i,
                                                                        al_wrap((I + 1)),
                                                                        N,
                                                                        It,
                                                                        Iv,
                                                                        Niv,
                                                                        DetSt,
                                                                        DetEn,
                                                                        SseSt,
                                                                        Vbase,
                                                                        TextEnd,
                                                                        Dv,
                                                                        RwEnd,
                                                                        GFma,
                                                                        GF16,
                                                                        GS41,
                                                                        G512,
                                                                        Dranges,
                                                                        al_cons([call, Nm, Pc], Edges),
                                                                        al_cdr(Ir),
                                                                        Entries
                                                                    );
                                                                    false -> xav_fp_check_item_insts(
                                                                        Insts,
                                                                        O2i,
                                                                        al_wrap((I + 1)),
                                                                        N,
                                                                        It,
                                                                        Iv,
                                                                        Niv,
                                                                        DetSt,
                                                                        DetEn,
                                                                        SseSt,
                                                                        Vbase,
                                                                        TextEnd,
                                                                        Dv,
                                                                        RwEnd,
                                                                        GFma,
                                                                        GF16,
                                                                        GS41,
                                                                        G512,
                                                                        Dranges,
                                                                        Edges,
                                                                        al_cdr(Ir),
                                                                        Entries
                                                                    )
                                                                end
                                                            end
                                                        end;
                                                        false -> Tit = xav_fp_find_item(Iv, 0, Niv, Tgt),
                                                        case (Tit =:= nil orelse Tit =:= []) of
                                                            true -> al_vec([
                                                                (Nm ++ "@" ++ al_str(Pc) ++ ": inter-item branch/call targets gap or outside text"),
                                                                nil,
                                                                nil,
                                                                nil
                                                            ]);
                                                            false -> case ((not (Tgt =:= al_at(Tit, 2))) andalso
                                                                ((al_at(Tit, 2) =:= DetSt) orelse
                                                                    (not ((al_at(It, 1) =:= stub) andalso (al_at(Tit, 1) =:= stub))))) of
                                                                true -> al_vec([
                                                                    (Nm ++ "@" ++ al_str(Pc) ++ ": inter-item transfer targets interior offset of " ++ al_at(Tit, 0)),
                                                                    nil,
                                                                    nil,
                                                                    nil
                                                                ]);
                                                                false -> Ek = case (Kd =:= call) of
                                                                    true -> call;
                                                                    false -> case (Kd =:= jmp) of
                                                                        true -> tail;
                                                                        false -> cjmp
                                                                    end
                                                                end,
                                                                En1 = case (Tgt =:= al_at(Tit, 2)) of
                                                                    true -> Entries;
                                                                    false -> al_cons(al_cons(al_at(Tit, 0), Tgt), Entries)
                                                                end,
                                                                xav_fp_check_item_insts(
                                                                    Insts,
                                                                    O2i,
                                                                    al_wrap((I + 1)),
                                                                    N,
                                                                    It,
                                                                    Iv,
                                                                    Niv,
                                                                    DetSt,
                                                                    DetEn,
                                                                    SseSt,
                                                                    Vbase,
                                                                    TextEnd,
                                                                    Dv,
                                                                    RwEnd,
                                                                    GFma,
                                                                    GF16,
                                                                    GS41,
                                                                    G512,
                                                                    Dranges,
                                                                    al_cons([Ek, al_at(Tit, 0), Pc], Edges),
                                                                    al_cdr(Ir),
                                                                    En1
                                                                )
                                                            end
                                                        end
                                                    end
                                                end;
                                                false -> case ((not (Rk =:= nil orelse Rk =:= [])) andalso
                                                    (Ra >= al_wrap((Vbase + 192))) andalso
                                                    (Ra < al_wrap((Vbase + TextEnd)))) of
                                                    true -> Tit_1 = xav_fp_find_item(Iv, 0, Niv, Ra),
                                                    case (Tit_1 =:= nil orelse Tit_1 =:= []) of
                                                        true ->
                                                            al_vec([
                                                                (Nm ++ "@" ++ al_str(Pc) ++ ": RIP-relative code address targets alignment gap"),
                                                                nil,
                                                                nil,
                                                                nil
                                                            ]);
                                                        false ->
                                                            E1 = al_cons([addr, al_at(Tit_1, 0), Pc], Edges),
                                                            En1_1 = case ((Ra =:= al_at(Tit_1, 2)) orelse
                                                                ((Ist =:= SseSt) andalso
                                                                    ((Ra =:= al_wrap((SseSt + 379))) orelse (Ra =:= al_wrap((SseSt + 394)))))) of
                                                                true -> Entries;
                                                                false -> al_cons(al_cons(al_at(Tit_1, 0), Ra), Entries)
                                                            end,
                                                            xav_fp_check_item_insts(
                                                                Insts,
                                                                O2i,
                                                                al_wrap((I + 1)),
                                                                N,
                                                                It,
                                                                Iv,
                                                                Niv,
                                                                DetSt,
                                                                DetEn,
                                                                SseSt,
                                                                Vbase,
                                                                TextEnd,
                                                                Dv,
                                                                RwEnd,
                                                                GFma,
                                                                GF16,
                                                                GS41,
                                                                G512,
                                                                Dranges,
                                                                E1,
                                                                al_cdr(Ir),
                                                                En1_1
                                                            )
                                                    end;
                                                    false -> xav_fp_check_item_insts(
                                                        Insts,
                                                        O2i,
                                                        al_wrap((I + 1)),
                                                        N,
                                                        It,
                                                        Iv,
                                                        Niv,
                                                        DetSt,
                                                        DetEn,
                                                        SseSt,
                                                        Vbase,
                                                        TextEnd,
                                                        Dv,
                                                        RwEnd,
                                                        GFma,
                                                        GF16,
                                                        GS41,
                                                        G512,
                                                        Dranges,
                                                        Edges,
                                                        al_cdr(Ir),
                                                        Entries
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
    end.

%% Intersect two register/slot flag-holding maps (a key stays only if both maps bind it to the same flag id).
% local
% -spec xav_fp_meet_map(map(), map(), list(), map()) -> map().
xav_fp_meet_map(A, B, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            Va = maps:get(K, A, nil),
            Vb = maps:get(K, B, nil),
            xav_fp_meet_map(
                A,
                B,
                al_cdr(Ks),
                case ((not (Va =:= nil orelse Va =:= [])) andalso (Va =:= Vb)) of
                    true -> al_put(Acc, K, Va);
                    false -> Acc
                end
            )
    end.

%% Meet two abstract states `#(gmask regs slots cc-flag)` at a CFG merge point.
% local
% -spec xav_fp_meet_state(list(), list()) -> list().
xav_fp_meet_state(A, B) ->
    Gm = (al_at(A, 0) band al_at(B, 0)),
    Rm = xav_fp_meet_map(al_at(A, 1), al_at(B, 1), maps:keys(al_at(A, 1)), #{}),
    Sm = xav_fp_meet_map(al_at(A, 2), al_at(B, 2), maps:keys(al_at(A, 2)), #{}),
    Cc = case (al_at(A, 3) =:= al_at(B, 3)) of
        true -> al_at(A, 3);
        false -> 0
    end,
    al_vec([Gm, Rm, Sm, Cc]).

%% Remove every 8-byte spill slot `[d, d+8)` in `sm` that overlaps byte range `[wdisp, wdisp + wsz)`.
% local
% -spec xav_fp_kill_overlap_slots(map(), list(), integer(), integer(), map()) -> map().
xav_fp_kill_overlap_slots(Sm, Ks, Wdisp, Wsz, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            D = al_car(Ks),
            xav_fp_kill_overlap_slots(
                Sm,
                al_cdr(Ks),
                Wdisp,
                Wsz,
                case ((D < al_wrap((Wdisp + Wsz))) andalso (al_wrap((D + 8)) > Wdisp)) of
                    true -> Acc;
                    false -> al_put(Acc, D, maps:get(D, Sm, nil))
                end
            )
    end.

%% Retain only strictly caller-frame 8-byte `rbp`-negative spill slots (`disp <= -8`) from `sm`.
% local
% -spec xav_fp_keep_neg_slots(map(), list(), map()) -> map().
xav_fp_keep_neg_slots(Sm, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            D = al_car(Ks),
            xav_fp_keep_neg_slots(
                Sm,
                al_cdr(Ks),
                case (D =< -8) of
                    true -> al_put(Acc, D, maps:get(D, Sm, nil));
                    false -> Acc
                end
            )
    end.

%% Build `start-va -> t` map for every verified/pinned/re-encoded item in `iv`.
% local
% -spec xav_fp_call_ok_map(list(), integer(), integer(), map()) -> map().
xav_fp_call_ok_map(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false -> xav_fp_call_ok_map(Iv, al_wrap((I + 1)), N, al_put(M, al_at(al_at(Iv, I), 2), true))
    end.

%% Strict allowlist step of abstract state `st = #(gmask regs slots cc-flag)` across one decoded instruction `ins`.
%% Any unrecognized/untracked instruction, `rbp`/`rsp` write, `pop`, `push`, or indirect/unknown call kills ALL spill slots;
%% direct `call rel32` to a verified item in `call-ok-m` wipes registers/`cc` while preserving `rbp`-negative spill slots.
% local
% -spec xav_fp_step_state(list(), list(), integer(), integer(), integer(), integer(), map()) -> list().
xav_fp_step_state(St, Ins, GFma, GF16, GS41, G512, CallOkM) ->
    Gm = al_at(St, 0),
    Rm = al_at(St, 1),
    Sm = al_at(St, 2),
    Cc = al_at(St, 3),
    Rop = al_at(Ins, 9),
    case (not (is_list(Rop) andalso Rop =/= [])) of
        true -> al_vec([Gm, #{}, #{}, 0]);
        false ->
            Tag = al_car(Rop),
            case (Tag =:= nop) of
                true -> St;
                false -> case (Tag =:= 'load-flag') of
                    true -> R = al_nth(1, Rop),
                    Addr = al_nth(2, Rop),
                    Fid = case (Addr =:= GFma) of
                        true -> 1;
                        false -> case (Addr =:= GF16) of
                            true -> 2;
                            false -> case ((GS41 > 0) andalso (Addr =:= GS41)) of
                                true -> 3;
                                false -> case ((G512 > 0) andalso (Addr =:= G512)) of
                                    true -> 4;
                                    false -> 0
                                end
                            end
                        end
                    end,
                    Sm1 = case ((R =:= 5) orelse (R =:= 4)) of
                        true -> #{};
                        false -> Sm
                    end,
                    al_vec([
                        Gm,
                        case (Fid > 0) of
                            true -> al_put(Rm, R, Fid);
                            false -> maps:remove(R, Rm)
                        end,
                        Sm1,
                        Cc
                    ]);
                    false -> case (Tag =:= 'mov-rr') of
                        true -> Dst = al_nth(1, Rop),
                        Src = al_nth(2, Rop),
                        V = maps:get(Src, Rm, nil),
                        Sm1_1 = case ((Dst =:= 5) orelse (Dst =:= 4)) of
                            true -> #{};
                            false -> Sm
                        end,
                        al_vec([
                            Gm,
                            case (V =:= nil orelse V =:= []) of
                                true -> maps:remove(Dst, Rm);
                                false -> al_put(Rm, Dst, V)
                            end,
                            Sm1_1,
                            Cc
                        ]);
                        false -> case (Tag =:= spill) of
                            true -> Disp = al_nth(1, Rop),
                            Src_1 = al_nth(2, Rop),
                            V_1 = maps:get(Src_1, Rm, nil),
                            Sm1_2 = xav_fp_kill_overlap_slots(Sm, maps:keys(Sm), Disp, 8, #{}),
                            al_vec([
                                Gm,
                                Rm,
                                case (V_1 =:= nil orelse V_1 =:= []) of
                                    true -> Sm1_2;
                                    false -> al_put(Sm1_2, Disp, V_1)
                                end,
                                Cc
                            ]);
                            false -> case (Tag =:= reload) of
                                true -> Dst_1 = al_nth(1, Rop),
                                Disp_1 = al_nth(2, Rop),
                                V_2 = maps:get(Disp_1, Sm, nil),
                                Sm1_3 = case ((Dst_1 =:= 5) orelse (Dst_1 =:= 4)) of
                                    true -> #{};
                                    false -> Sm
                                end,
                                al_vec([
                                    Gm,
                                    case (V_2 =:= nil orelse V_2 =:= []) of
                                        true -> maps:remove(Dst_1, Rm);
                                        false -> al_put(Rm, Dst_1, V_2)
                                    end,
                                    Sm1_3,
                                    Cc
                                ]);
                                false -> case ((Tag =:= 'test-r') orelse (Tag =:= 'cmp-r0')) of
                                    true -> al_vec([Gm, Rm, Sm, al_map_get_or(Rm, al_nth(1, Rop), 0)]);
                                    false -> case (Tag =:= 'cmp-m0') of
                                        true -> al_vec([
                                            Gm,
                                            Rm,
                                            Sm,
                                            case (al_nth(1, Rop) =:= GFma) of
                                                true -> 1;
                                                false -> case (al_nth(1, Rop) =:= GF16) of
                                                    true -> 2;
                                                    false -> case ((GS41 > 0) andalso (al_nth(1, Rop) =:= GS41)) of
                                                        true -> 3;
                                                        false -> case ((G512 > 0) andalso (al_nth(1, Rop) =:= G512)) of
                                                            true -> 4;
                                                            false -> 0
                                                        end
                                                    end
                                                end
                                            end
                                        ]);
                                        false -> case (Tag =:= 'kill-r') of
                                            true -> R_1 = al_nth(1, Rop),
                                            KeepF = al_nth(2, Rop),
                                            Sm1_4 = case ((R_1 =:= 5) orelse (R_1 =:= 4)) of
                                                true -> #{};
                                                false -> Sm
                                            end,
                                            al_vec([
                                                Gm,
                                                maps:remove(R_1, Rm),
                                                Sm1_4,
                                                case al_truthy(KeepF) of
                                                    true -> Cc;
                                                    false -> 0
                                                end
                                            ]);
                                            false -> case ((Tag =:= 'lea-rip') orelse (Tag =:= 'lea-reg')) of
                                                true -> R_2 = al_nth(1, Rop),
                                                Sm1_5 = case ((R_2 =:= 5) orelse (R_2 =:= 4)) of
                                                    true -> #{};
                                                    false -> Sm
                                                end,
                                                al_vec([Gm, maps:remove(R_2, Rm), Sm1_5, Cc]);
                                                false -> case (Tag =:= 'kill-slot') of
                                                    true -> Sm1_6 = xav_fp_kill_overlap_slots(Sm, maps:keys(Sm), al_nth(1, Rop), al_nth(2, Rop), #{}),
                                                    al_vec([
                                                        Gm,
                                                        Rm,
                                                        Sm1_6,
                                                        case al_truthy(al_nth(3, Rop)) of
                                                            true -> Cc;
                                                            false -> 0
                                                        end
                                                    ]);
                                                    false -> case (Tag =:= 'pop-r') of
                                                        true -> al_vec([Gm, maps:remove(al_nth(1, Rop), Rm), #{}, Cc]);
                                                        false -> case ((Tag =:= 'push-r') orelse (Tag =:= 'push-imm') orelse (Tag =:= 'stk-store')) of
                                                            true -> al_vec([Gm, Rm, #{}, Cc]);
                                                            false -> case (Tag =:= 'kill-mem') of
                                                                true -> al_vec([
                                                                    Gm,
                                                                    Rm,
                                                                    #{},
                                                                    case al_truthy(al_nth(1, Rop)) of
                                                                        true -> Cc;
                                                                        false -> 0
                                                                    end
                                                                ]);
                                                                false -> case (Tag =:= 'kill-flags') of
                                                                    true -> al_vec([Gm, Rm, Sm, 0]);
                                                                    false -> case (Tag =:= 'direct-call') of
                                                                        true -> case maps:is_key(al_nth(1, Rop), CallOkM) of
                                                                            true -> al_vec([Gm, #{}, xav_fp_keep_neg_slots(Sm, maps:keys(Sm), #{}), 0]);
                                                                            false -> al_vec([Gm, #{}, #{}, 0])
                                                                        end;
                                                                        false -> al_vec([Gm, #{}, #{}, 0])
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

%% Propagate state `st` to successor instruction index `dst` in `states`; return `(states1 . wl1)`.
% local
% -spec xav_fp_prop_edge(integer(), list(), list(), list()) -> {list(), list()}.
xav_fp_prop_edge(Dst, St, States, Wl) ->
    case ((Dst < 0) orelse (Dst >= al_len(States))) of
        true -> al_cons(States, Wl);
        false ->
            Cur = al_at(States, Dst),
            case (Cur =:= nil orelse Cur =:= []) of
                true -> [vec_set(States, Dst, St) | al_cons(Dst, Wl)];
                false ->
                    Joined = xav_fp_meet_state(Cur, St),
                    case (Joined =:= Cur) of
                        true -> al_cons(States, Wl);
                        false -> [vec_set(States, Dst, Joined) | al_cons(Dst, Wl)]
                    end
            end
    end.

%% Fixed-point forward must-analysis over one item's decoded instructions, computing guarded flag masks per PC.
% local
% -spec xav_fp_guard_wl(list(), list(), integer(), map(), list(), integer(), integer(), integer(), integer(), map()) -> list().
xav_fp_guard_wl(Wl, Insts, N, O2i, States, GFma, GF16, GS41, G512, CallOkM) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> States;
        false ->
            I = al_car(Wl),
            Rem = al_cdr(Wl),
            St = al_at(States, I),
            Ins = al_at(Insts, I),
            Kd = al_at(Ins, 2),
            Tgt = al_at(Ins, 3),
            Cc = al_at(Ins, 4),
            St1 = xav_fp_step_state(St, Ins, GFma, GF16, GS41, G512, CallOkM),
            Fall = case ((Kd =:= jmp) orelse (Kd =:= ret) orelse (Kd =:= trap) orelse (Kd =:= ijmp)) of
                true -> -1;
                false -> al_wrap((I + 1))
            end,
            Ti = case ((Kd =:= jmp) orelse (Kd =:= jcc)) of
                true -> al_map_get_or(O2i, Tgt, -1);
                false -> -1
            end,
            CcF = al_at(St, 3),
            Gbit = case (CcF =:= 4) of
                true -> 9;
                false -> case (CcF > 0) of
                    true -> al_wrap((1 bsl (al_wrap((CcF - 1)) band 63)));
                    false -> 0
                end
            end,
            StT = case ((Kd =:= jcc) andalso (Cc =:= 5) andalso (Gbit > 0)) of
                true -> al_vec([(al_at(St1, 0) bor Gbit), al_at(St1, 1), al_at(St1, 2), 0]);
                false -> St1
            end,
            StF = case ((Kd =:= jcc) andalso (Cc =:= 4) andalso (Gbit > 0)) of
                true -> al_vec([(al_at(St1, 0) bor Gbit), al_at(St1, 1), al_at(St1, 2), 0]);
                false -> St1
            end,
            R1 = case (Fall >= 0) of
                true -> xav_fp_prop_edge(Fall, StF, States, Rem);
                false -> al_cons(States, Rem)
            end,
            R2 = case (Ti >= 0) of
                true -> xav_fp_prop_edge(Ti, StT, al_car(R1), al_cdr(R1));
                false -> R1
            end,
            xav_fp_guard_wl(al_cdr(R2), Insts, N, O2i, al_car(R2), GFma, GF16, GS41, G512, CallOkM)
    end.

%% Seed guard dataflow from every interior entry PC of this item, rejecting any mid-instruction entry PC.
% local
% -spec xav_fp_seed_entries(string(), list(), map(), list(), list()) -> list().
xav_fp_seed_entries(Nm, Pcs, O2i, States, Wl) ->
    case (Pcs =:= nil orelse Pcs =:= []) of
        true -> al_vec(["", States, Wl]);
        false ->
            Idx = al_map_get_or(O2i, al_car(Pcs), -1),
            case (Idx < 0) of
                true ->
                    al_vec([
                        (Nm ++ ": entry/reference PC " ++ al_str(al_car(Pcs)) ++ " is not a decoded instruction boundary"),
                        States,
                        Wl
                    ]);
                false ->
                    R = xav_fp_prop_edge(Idx, al_vec([0, #{}, #{}, 0]), States, Wl),
                    xav_fp_seed_entries(Nm, al_cdr(Pcs), O2i, al_car(R), al_cdr(R))
            end
    end.

%% Scan one item's decoded instructions with computed guard states: unreachable code is UNGUARDED (`gm = 0`).
% local
% -spec xav_fp_check_item_fpx(list(), list(), integer(), integer(), string(), boolean(), boolean()) -> list().
xav_fp_check_item_fpx(Insts, States, I, N, Nm, UFma, HwStub) ->
    case (I >= N) of
        true -> al_vec(["", UFma]);
        false ->
            Ins = al_at(Insts, I),
            Fpx = al_at(Ins, 8),
            St = al_at(States, I),
            Gm = case (St =:= nil orelse St =:= []) of
                true -> 0;
                false -> al_at(St, 0)
            end,
            case ((Fpx =:= f16c) andalso ((Gm band 2) =:= 0)) of
                true -> al_vec([
                    (Nm ++ "@" ++ al_str(al_at(Ins, 0)) ++ ": unguarded F16C instruction (never excused by fpre)"),
                    nil
                ]);
                false -> case ((Fpx =:= sse41) andalso ((Gm band 4) =:= 0)) of
                    true -> al_vec([
                        (Nm ++ "@" ++ al_str(al_at(Ins, 0)) ++ ": unguarded SSE4.1 roundsd instruction (never excused by fpre)"),
                        nil
                    ]);
                    false -> case ((Fpx =:= avx512) andalso (not al_truthy(HwStub)) andalso ((Gm band 8) =:= 0)) of
                        true -> al_vec([
                            (Nm ++ "@" ++ al_str(al_at(Ins, 0)) ++ ": unguarded AVX-512 EVEX instruction (never excused by fpre)"),
                            nil
                        ]);
                        false -> case (((Fpx =:= fma) orelse (Fpx =:= avx2)) andalso ((Gm band 1) =:= 0)) of
                            true -> xav_fp_check_item_fpx(Insts, States, al_wrap((I + 1)), N, Nm, true, HwStub);
                            false -> xav_fp_check_item_fpx(Insts, States, al_wrap((I + 1)), N, Nm, UFma, HwStub)
                        end
                    end
                end
            end
    end.

%% Check whether an item has any unguarded edge into `pprime` (unreachable PCs are treated as UNGUARDED `gm = 0`).
% local
% -spec xav_fp_has_unguarded_to_pp(list(), map(), list(), map()) -> boolean().
xav_fp_has_unguarded_to_pp(Edges, O2i, States, Pp) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> nil;
        false ->
            E = al_car(Edges),
            Callee = al_nth(1, E),
            Pc = al_nth(2, E),
            Idx = al_map_get_or(O2i, Pc, -1),
            St = case (Idx >= 0) of
                true -> al_at(States, Idx);
                false -> nil
            end,
            Gm = case (St =:= nil orelse St =:= []) of
                true -> 0;
                false -> al_at(St, 0)
            end,
            case (maps:is_key(Callee, Pp) andalso ((Gm band 1) =:= 0)) of
                true -> true;
                false -> xav_fp_has_unguarded_to_pp(al_cdr(Edges), O2i, States, Pp)
            end
    end.

%% True when item `i` has a reachable non-terminator last instruction and a fall-through gap into `P'` member `i + 1` with `gm & 1 == 0`.
% local
% -spec xav_fp_unguarded_fall_to_pp(integer(), integer(), list(), list(), list(), string(), integer(), map()) -> boolean().
xav_fp_unguarded_fall_to_pp(I, N, Iv, InstsV, StatesV, Elf, Vbase, Pp) ->
    case (al_wrap((I + 1)) >= N) of
        true -> nil;
        false ->
            It = al_at(Iv, I),
            Nxt = al_at(Iv, al_wrap((I + 1))),
            case ((not maps:is_key(al_at(Nxt, 0), Pp)) orelse
                (not al_truthy(xav_fp_pad_falls_through_p(Elf, al_wrap((al_at(It, 3) - Vbase)), al_wrap((al_at(Nxt, 2) - Vbase)))))) of
                true -> nil;
                false ->
                    InsV = al_at(InstsV, I),
                    Ni = al_len(InsV),
                    case (Ni =:= 0) of
                        true -> true;
                        false ->
                            LastI = al_wrap((Ni - 1)),
                            Lkd = al_at(al_at(InsV, LastI), 2),
                            Lst = al_at(al_at(StatesV, I), LastI),
                            ((not (Lst =:= nil orelse Lst =:= [])) andalso
                                (not ((Lkd =:= jmp) orelse (Lkd =:= ret) orelse (Lkd =:= trap) orelse (Lkd =:= ijmp))) andalso
                                ((al_at(Lst, 0) band 1) =:= 0))
                    end
            end
    end.

%% Iterate `P'` least fixpoint over all items (including `M(f)`, `imm-addr`, and reachable fall-through edges).
% local
% -spec xav_fp_close_pprime(list(), list(), list(), list(), list(), list(), string(), integer(), map(), integer(), integer(), boolean()) -> map().
xav_fp_close_pprime(Iv, InstsV, EdgesV, CedgesV, O2iV, StatesV, Elf, Vbase, Pp, I, N, Changed) ->
    case (I >= N) of
        true -> case al_truthy(Changed) of
            true -> xav_fp_close_pprime(Iv, InstsV, EdgesV, CedgesV, O2iV, StatesV, Elf, Vbase, Pp, 0, N, nil);
            false -> Pp
        end;
        false -> Nm = al_at(al_at(Iv, I), 0),
        case ((not maps:is_key(Nm, Pp)) andalso
            (al_truthy(xav_fp_has_unguarded_to_pp(al_at(EdgesV, I), al_at(O2iV, I), al_at(StatesV, I), Pp)) orelse
                al_truthy(xav_fp_has_unguarded_to_pp(al_at(CedgesV, I), al_at(O2iV, I), al_at(StatesV, I), Pp)) orelse
                al_truthy(xav_fp_unguarded_fall_to_pp(I, N, Iv, InstsV, StatesV, Elf, Vbase, Pp)))) of
            true ->
                xav_fp_close_pprime(
                    Iv,
                    InstsV,
                    EdgesV,
                    CedgesV,
                    O2iV,
                    StatesV,
                    Elf,
                    Vbase,
                    al_put(Pp, Nm, true),
                    al_wrap((I + 1)),
                    N,
                    true
                );
            false ->
                xav_fp_close_pprime(
                    Iv,
                    InstsV,
                    EdgesV,
                    CedgesV,
                    O2iV,
                    StatesV,
                    Elf,
                    Vbase,
                    Pp,
                    al_wrap((I + 1)),
                    N,
                    Changed
                )
        end
    end.

%% Build set map `"kind:callee" -> t` from recorded `(kind callee)` edge list.
% local
% -spec xav_fp_edge_set_from_rec(list(), map()) -> map().
xav_fp_edge_set_from_rec(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            E = al_car(Xs),
            xav_fp_edge_set_from_rec(
                al_cdr(Xs),
                case ((is_list(E) andalso E =/= []) andalso (xav_list_len(E) >= 2)) of
                    true -> al_put(M, (al_str(al_nth(0, E)) ++ ":" ++ al_str(al_nth(1, E))), true);
                    false -> M
                end
            )
    end.

%% Build set map `"kind:callee" -> t` from decoded `(kind callee pc)` edge list.
% local
% -spec xav_fp_edge_set_from_m(list(), map()) -> map().
xav_fp_edge_set_from_m(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            E = al_car(Xs),
            xav_fp_edge_set_from_m(
                al_cdr(Xs),
                al_put(M, (al_str(al_nth(0, E)) ++ ":" ++ al_str(al_nth(1, E))), true)
            )
    end.

%% Check T3 (`recorded edges == M(f)` verbatim): REQUIRED on every `rt` and `user` item (never skipped).
% local
% -spec xav_fp_check_t3(string(), any(), any(), list()) -> string().
xav_fp_check_t3(Nm, Kd, RecEdges, MEdges) ->
    case (Kd =:= stub) of
        true -> "";
        false -> case (not ((is_list(RecEdges) andalso RecEdges =/= []) andalso (al_car(RecEdges) =:= edges))) of
            true -> (Nm ++ ": T3 failure: missing required (edges ...) clause");
            false -> RecM = xav_fp_edge_set_from_rec(al_cdr(RecEdges), #{}),
            MM = xav_fp_edge_set_from_m(MEdges, #{}),
            case (RecM =:= MM) of
                true -> "";
                false -> (Nm ++ ": T3 failure: recorded edges differ from decoded machine edges M(f)")
            end
        end
    end.

%% Insert all string keys in `xs` into `m`.
% local
% -spec xav_fp_put_list(list(), map()) -> map().
xav_fp_put_list(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xav_fp_put_list(al_cdr(Xs), al_put(M, al_car(Xs), true))
    end.

%% Add backend-synthesized callees for a specific AIR-L opcode symbol `op` into `m`.
% local
% -spec xav_fp_op_syn_targets(string(), map()) -> map().
xav_fp_op_syn_targets(Op, M) ->
    case ((Op =:= "l.sdiv") orelse (Op =:= "l.udiv") orelse (Op =:= "l.srem") orelse (Op =:= "l.urem")) of
        true -> al_put(M, "rt_div_zero", true);
        false -> case ((Op =:= "l.alloc") orelse (Op =:= "l.alloc.fill")) of
            true -> al_put(M, "rt_alloc", true);
            false -> case (Op =:= "h.clo.new") of
                true -> al_put(M, "rt_alloc_clo", true);
                false -> case ((Op =:= "call.clo") orelse (Op =:= "tailcall.clo") orelse (Op =:= "h.mv.call")) of
                    true -> al_put(M, "rt_call_clo", true);
                    false -> case (Op =:= "h.arena.enter") of
                        true -> al_put(M, "rt_arena_enter", true);
                        false -> case (Op =:= "h.arena.exit") of
                            true -> al_put(al_put(M, "rt_arena_exit", true), "rt_arena_exit_mv", true);
                            false -> case (Op =:= "h.catch.enter") of
                                true -> al_put(M, "rt_err_catch_depth", true);
                                false -> case (Op =:= "h.catch-ret") of
                                    true -> al_put(al_put(M, "rt_unwind_return", true), "rt_arena_unwind_to", true);
                                    false -> case (Op =:= "l.fma") of
                                        true -> al_put(al_put(M, "rt_fma_soft_f64", true), "rt_fma_soft_f32", true);
                                        false -> case (Op =:= "l.fmsub") of
                                            true -> al_put(al_put(M, "rt_fmsub_soft_f64", true), "rt_fmsub_soft_f32", true);
                                            false -> case (Op =:= "v.fma") of
                                                true -> al_put(al_put(al_put(al_put(M, "rt_fma_soft_v2f64", true), "rt_fma_soft_v4f32", true), "rt_fma_soft_f64", true), "rt_fma_soft_f32", true);
                                                false -> case (Op =:= "l.f16.widen") of
                                                    true -> al_put(M, "rt_f16_to_f32", true);
                                                    false -> case (Op =:= "l.f16.narrow") of
                                                        true -> al_put(M, "rt_f32_to_f16", true);
                                                        false -> case (Op =:= "v.f16.widen") of
                                                            true -> al_put(M, "rt_f16_widen_v", true);
                                                            false -> case (Op =:= "v.f16.narrow") of
                                                                true -> al_put(M, "rt_f16_narrow_v", true);
                                                                false -> case (Op =:= "l.ffloor") of
                                                                    true -> al_put(M, "rt_soft_f64_floor", true);
                                                                    false -> case (Op =:= "l.fceil") of
                                                                        true -> al_put(M, "rt_soft_f64_ceil", true);
                                                                        false -> case (Op =:= "l.ftrunc") of
                                                                            true -> al_put(M, "rt_soft_f64_trunc", true);
                                                                            false -> M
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

%% Walk an AIR-L S-expression collecting referenced runtime/user callee symbols and op-synthesized callees into `m`.
% local
% -spec xav_fp_scan_sexp_syms(any(), map(), map()) -> map().
xav_fp_scan_sexp_syms(X, Ulbl, M) ->
    case (is_list(X) andalso X =/= []) of
        true -> Hd = al_car(X),
        case (((Hd =:= sym) orelse (Hd =:= fn) orelse (Hd =:= label)) andalso al_pairp(al_cdr(X))) of
            true -> S = al_str(al_car(al_cdr(X))),
            Ul = maps:get(S, Ulbl, nil),
            M1 = al_put(case is_list(Ul) of
    true -> al_put(M, Ul, true);
    false -> M
end, S, true),
            case (S =:= "rt_w1d_vec_writable") of
                true -> al_put(M1, "rt_x64_wr_slow", true);
                false -> M1
            end;
            false -> case is_atom(Hd) of
                true -> xav_fp_scan_sexp_syms(al_cdr(X), Ulbl, xav_fp_op_syn_targets(al_str(Hd), M));
                false -> xav_fp_scan_sexp_syms(al_cdr(X), Ulbl, xav_fp_scan_sexp_syms(Hd, Ulbl, M))
            end
        end;
        false -> case is_atom(X) of
            true -> S_1 = al_str(X),
            Ul_1 = maps:get(S_1, Ulbl, nil),
            case is_list(Ul_1) of
                true -> al_put(M, Ul_1, true);
                false -> M
            end;
            false -> M
        end
    end.

%% Collect exact allowed machine callees `Targets(A(f))` for a user AIR-L function.
% local
% -spec xav_fp_air_fn_targets(any(), map()) -> map().
xav_fp_air_fn_targets(AirFn, UserLblM) ->
    Base = [
        "rt_sb_stack_err",
        "rt_sandbox_fuel_err",
        "rt_err_type",
        "rt_err_pair",
        "rt_err_not_num",
        "rt_err_not_f64",
        "rt_err_arity",
        "rt_err_i64raw_ovf",
        "rt_gc_oom",
        "rt_err_i64_val",
        "rt_b_error",
        "rt_prim_oob",
        "rt_prim_oob_val",
        "rt_err_user",
        "rt_sb_cap_err",
        "rt_err_expects",
        "rt_tail_guard",
        "rt_tail_guard_chk",
        "rt_rem_slot"
    ],
    M0 = xav_fp_put_list(Base, #{}),
    xav_fp_scan_sexp_syms(AirFn, UserLblM, M0).

%% Collect explicit non-inlined AIR-L direct call targets of `air-fn` (excluding self-tail and inlined predicates) for T2.
% local
% -spec xav_fp_air_explicit_targets(any(), string(), map(), map(), map()) -> map().
xav_fp_air_explicit_targets(X, SelfLbl, Ulbl, Iset, M) ->
    case (not (is_list(X) andalso X =/= [])) of
        true -> M;
        false ->
            Hd = al_car(X),
            case (((Hd =:= call) orelse
                    (Hd =:= 'call.u') orelse
                    (Hd =:= 'call.rt') orelse
                    (Hd =:= tailcall) orelse
                    (Hd =:= 'tailcall.rt')) andalso
                al_pairp(al_cdr(X)) andalso
                al_pairp(al_car(al_cdr(X)))) of
                true -> Ref = al_car(al_cdr(X)),
                Raw = case ((is_list(Ref) andalso Ref =/= []) andalso al_pairp(al_cdr(Ref))) of
                    true -> al_str(al_car(al_cdr(Ref)));
                    false -> ""
                end,
                Lbl = al_map_get_or(Ulbl, Raw, Raw),
                InlP = ((Lbl =:= "rt_w1d_in_nursery") orelse
                    (Lbl =:= "rt_w1d_vec_writable") orelse
                    (Lbl =:= "rt_w1d_hash_seed")),
                SelfTailP = (((Hd =:= tailcall) orelse (Hd =:= 'tailcall.rt')) andalso (Lbl =:= SelfLbl)),
                xav_fp_air_explicit_targets(
                    al_cdr(X),
                    SelfLbl,
                    Ulbl,
                    Iset,
                    case ((not al_truthy(InlP)) andalso (not al_truthy(SelfTailP)) andalso maps:is_key(Lbl, Iset)) of
                        true -> al_put(M, Lbl, true);
                        false -> M
                    end
                );
                false -> xav_fp_air_explicit_targets(
                    al_cdr(X),
                    SelfLbl,
                    Ulbl,
                    Iset,
                    xav_fp_air_explicit_targets(Hd, SelfLbl, Ulbl, Iset, M)
                )
            end
    end.

%% Build set map `callee -> t` from decoded `(kind callee pc)` edge list.
% local
% -spec xav_fp_callee_set(list(), map()) -> map().
xav_fp_callee_set(Edges, M) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> M;
        false -> xav_fp_callee_set(al_cdr(Edges), al_put(M, al_nth(1, al_car(Edges)), true))
    end.

%% Check T1 (`Targets(M(f)) subset of Targets(A(f))`) for one user item.
% local
% -spec xav_fp_check_t1_edges(string(), list(), map()) -> string().
xav_fp_check_t1_edges(Nm, Edges, Allowed) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> "";
        false ->
            Callee = al_nth(1, al_car(Edges)),
            case maps:is_key(Callee, Allowed) of
                true -> xav_fp_check_t1_edges(Nm, al_cdr(Edges), Allowed);
                false -> (Nm ++ ": T1 failure: undocumented machine callee " ++ Callee ++ " not in Targets(A(f))")
            end
    end.

%% Check T2 (`ExplicitTargets(A(f)) subset of Targets(M(f))`) for one user item.
% local
% -spec xav_fp_check_t2_targets(string(), list(), map()) -> string().
xav_fp_check_t2_targets(Nm, Ks, MSet) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> "";
        false -> case maps:is_key(al_car(Ks), MSet) of
            true -> xav_fp_check_t2_targets(Nm, al_cdr(Ks), MSet);
            false -> (Nm ++ ": T2 failure: AIR-L callee " ++ al_car(Ks) ++ " vanished from machine edges M(f)")
        end
    end.

%% True when any `(addr ...)` or `(imm-addr ...)` edge in `edges` targets a member of `P'`.
% local
% -spec xav_fp_has_addr_to_pp(list(), map()) -> boolean().
xav_fp_has_addr_to_pp(Edges, Pp) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> nil;
        false -> case (((al_nth(0, al_car(Edges)) =:= addr) orelse (al_nth(0, al_car(Edges)) =:= 'imm-addr')) andalso
            maps:is_key(al_nth(1, al_car(Edges)), Pp)) of
            true -> true;
            false -> xav_fp_has_addr_to_pp(al_cdr(Edges), Pp)
        end
    end.

%% Rule (b): reject any data word in `S` whose target item lies in `P'`.
% local
% -spec xav_fp_check_s_not_pp(list(), map()) -> string().
xav_fp_check_s_not_pp(ScanS, Pp) ->
    case (ScanS =:= nil orelse ScanS =:= []) of
        true -> "";
        false ->
            Tgt = al_nth(1, al_car(ScanS)),
            case maps:is_key(Tgt, Pp) of
                true -> ("rule (b) violation: data word targets item in P': " ++ Tgt);
                false -> xav_fp_check_s_not_pp(al_cdr(ScanS), Pp)
            end
    end.

%% Check rules (a), (b), (c), (d) over `P'` using authoritative `fpre-m` (never dump's `ex` boolean).
% local
% -spec xav_fp_check_rules(list(), list(), list(), map(), list(), map(), map(), integer(), integer()) -> string().
xav_fp_check_rules(Iv, EdgesV, CedgesV, Pp, ScanS, RootsM, FpreM, I, N) ->
    case (I >= N) of
        true -> xav_fp_check_s_not_pp(ScanS, Pp);
        false ->
            It = al_at(Iv, I),
            Nm = al_at(It, 0),
            Kd = al_at(It, 1),
            InPp = maps:is_key(Nm, Pp),
            case (al_truthy(InPp) andalso ((Kd =:= stub) orelse (Kd =:= user) orelse maps:is_key(Nm, RootsM))) of
                true -> ("rule (a) violation: root/user/stub item in P': " ++ Nm);
                false -> case (al_truthy(InPp) andalso (not ((Kd =:= rt) andalso maps:is_key(Nm, FpreM)))) of
                    true -> ("rule (c) violation: item in P' lacks authoritative (fpre avx2-fma): " ++ Nm);
                    false -> case (al_truthy(InPp) andalso al_truthy(xav_fp_rtsv_p(Nm))) of
                        true -> ("rule (d) violation: P' contains RtSv helper: " ++ Nm);
                        false -> case (al_truthy(xav_fp_has_addr_to_pp(al_at(EdgesV, I), Pp)) orelse
                            al_truthy(xav_fp_has_addr_to_pp(al_at(CedgesV, I), Pp))) of
                            true -> ("rule (b) violation: addr/imm-addr edge from " ++ Nm ++ " targets item in P'");
                            false -> xav_fp_check_rules(Iv, EdgesV, CedgesV, Pp, ScanS, RootsM, FpreM, al_wrap((I + 1)), N)
                        end
                    end
                end
            end
    end.

%% Find a named clause `(key ...)` inside an `(rt-air-v1 ...)` body, or nil.
% local
% -spec xav_fp_clause(list(), any()) -> any().
xav_fp_clause(Xs, Key) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Xs)) andalso (al_car(al_car(Xs)) =:= Key)) of
            true -> al_cdr(al_car(Xs));
            false -> xav_fp_clause(al_cdr(Xs), Key)
        end
    end.

%% Build `air-fn-name -> air-fn-sexp` map.
% local
% -spec xav_fp_index_air_fns(list(), map()) -> map().
xav_fp_index_air_fns(Forms, M) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> M;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= func) andalso al_pairp(al_cdr(F))) of
                true -> xav_fp_index_air_fns(al_cdr(Forms), al_put(M, al_str(al_car(al_cdr(F))), F));
                false -> xav_fp_index_air_fns(al_cdr(Forms), M)
            end
    end.

%% Build `air-name -> label` map from all `user` items in `iv`.
% local
% -spec xav_fp_user_lbl_map(list(), integer(), integer(), map()) -> map().
xav_fp_user_lbl_map(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            It = al_at(Iv, I),
            xav_fp_user_lbl_map(
                Iv,
                al_wrap((I + 1)),
                N,
                case (al_at(It, 1) =:= user) of
                    true -> al_put(M, al_at(It, 4), al_at(It, 0));
                    false -> M
                end
            )
    end.

%% Build item name set map from `iv`.
% local
% -spec xav_fp_item_name_set(list(), integer(), integer(), map()) -> map().
xav_fp_item_name_set(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false -> xav_fp_item_name_set(Iv, al_wrap((I + 1)), N, al_put(M, al_at(al_at(Iv, I), 0), true))
    end.

%% Record interior entry PCs `(item-name . pc)` into `ent-m`.
% local
% -spec xav_fp_add_entries(list(), map()) -> map().
xav_fp_add_entries(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            E = al_car(Xs),
            Nm = al_car(E),
            Pc = al_cdr(E),
            xav_fp_add_entries(al_cdr(Xs), al_put(M, Nm, al_cons(Pc, al_map_get_or(M, Nm, nil))))
    end.

%% True when any immediate in `imms` lies in executable code `[vbase + 192, vbase + text-end)`.
% local
% -spec xav_fp_imms_have_code_p(list(), integer(), integer()) -> boolean().
xav_fp_imms_have_code_p(Imms, Vbase, TextEnd) ->
    case (Imms =:= nil orelse Imms =:= []) of
        true -> nil;
        false -> case ((al_car(Imms) >= al_wrap((Vbase + 192))) andalso (al_car(Imms) < al_wrap((Vbase + TextEnd)))) of
            true -> true;
            false -> xav_fp_imms_have_code_p(al_cdr(Imms), Vbase, TextEnd)
        end
    end.

%% Merge (union) code-pointer register set `m1` into `m0`, returning `(changed . union-map)`.
% local
% -spec xav_fp_cptr_union(list(), map(), boolean()) -> {boolean(), map()}.
xav_fp_cptr_union(Ks, M0, Changed) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Changed, M0);
        false ->
            K = al_car(Ks),
            case maps:is_key(K, M0) of
                true -> xav_fp_cptr_union(al_cdr(Ks), M0, Changed);
                false -> xav_fp_cptr_union(al_cdr(Ks), al_put(M0, K, true), true)
            end
    end.

%% Propagate code-pointer register set `cm` to successor instruction index `dst`.
% local
% -spec xav_fp_cptr_prop(integer(), map(), list(), list()) -> {list(), list()}.
xav_fp_cptr_prop(Dst, Cm, Csts, Wl) ->
    case ((Dst < 0) orelse (Dst >= al_len(Csts))) of
        true -> al_cons(Csts, Wl);
        false ->
            Cur = al_at(Csts, Dst),
            case (Cur =:= nil orelse Cur =:= []) of
                true -> [vec_set(Csts, Dst, Cm) | al_cons(Dst, Wl)];
                false ->
                    U = xav_fp_cptr_union(maps:keys(Cm), Cur, nil),
                    case al_truthy(al_car(U)) of
                        true -> [vec_set(Csts, Dst, al_cdr(U)) | al_cons(Dst, Wl)];
                        false -> al_cons(Csts, Wl)
                    end
            end
    end.

%% Trusted template-pinned `rt` items that legitimately invoke a vDSO or closure/worker function pointer via `call r/m`.
% local
% -spec xav_fp_rt_icall_ok_p(string()) -> boolean().
xav_fp_rt_icall_ok_p(Nm) ->
    ((Nm =:= "rt_b_sys_time_ns") orelse
        (Nm =:= "rt_b_sys_wall_seconds") orelse
        (Nm =:= "rt_pal_vdso_gettime_raw") orelse
        (Nm =:= "rt_w2p_pmap_chunk_entry") orelse
        (Nm =:= "rt_w2p_apply1_entry") orelse
        (Nm =:= "rt_w2p_pfold_chunk_entry") orelse
        (Nm =:= "rt_w2p_par_let_entry") orelse
        (Nm =:= "rt_w2p_actor_entry") orelse
        (Nm =:= "rt_w2p_spawn_entry") orelse
        (Nm =:= "rt_w2p_task_entry") orelse
        (Nm =:= "rt_b_funcall") orelse
        (Nm =:= "rt_b_apply")).

%% Keep only negative memory/stack-slot taint keys (`< 0`) from `cm` across `kill-all`.
% local
% -spec xav_fp_cptr_keep_mem(list(), map(), map()) -> map().
xav_fp_cptr_keep_mem(Ks, Cm, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xav_fp_cptr_keep_mem(
                al_cdr(Ks),
                Cm,
                case (K < 0) of
                    true -> al_put(Acc, K, true);
                    false -> Acc
                end
            )
    end.

%% Step code-pointer register map `cm` across instruction `ins`, returning `(err . next-cm)`.
%% Rejects indirect calls (`ff /2`), forbidden indirect jumps (`ff /4`), stack-laundered code pointers, and arithmetic on any code-pointer register.
% local
% -spec xav_fp_cptr_step(string(), any(), list(), map(), integer(), integer()) -> {string(), map()}.
xav_fp_cptr_step(Nm, KdItem, Ins, Cm, Vbase, TextEnd) ->
    Pc = al_at(Ins, 0),
    Kd = al_at(Ins, 2),
    Rk = al_at(Ins, 5),
    Ra = al_at(Ins, 6),
    Imms = al_at(Ins, 7),
    Rop = al_at(Ins, 9),
    Tag = case (is_list(Rop) andalso Rop =/= []) of
        true -> al_car(Rop);
        false -> nil
    end,
    CodeLo = al_wrap((Vbase + 192)),
    CodeHi = al_wrap((Vbase + TextEnd)),
    case ((Kd =:= icall) andalso
        (not (KdItem =:= user)) andalso
        (not ((KdItem =:= rt) andalso al_truthy(xav_fp_rt_icall_ok_p(Nm))))) of
        true -> al_cons((Nm ++ "@" ++ al_str(Pc) ++ ": forbidden indirect call (ff /2) in non-trampoline item"), Cm);
        false -> case ((Kd =:= ijmp) andalso (not (KdItem =:= user))) of
            true -> al_cons((Nm ++ "@" ++ al_str(Pc) ++ ": forbidden indirect jump (ff /4) in non-user item"), Cm);
            false -> case ((Kd =:= ret) andalso maps:is_key(-2, Cm)) of
                true -> al_cons((Nm ++ "@" ++ al_str(Pc) ++ ": code-pointer stack store before ret"), Cm);
                false -> case ((Tag =:= 'push-r') andalso maps:is_key(al_nth(1, Rop), Cm)) of
                    true -> al_cons((Nm ++ "@" ++ al_str(Pc) ++ ": code-pointer pushed to stack from r" ++ al_str(al_nth(1, Rop))), Cm);
                    false -> case ((Tag =:= 'push-imm') andalso al_truthy(xav_fp_imms_have_code_p(Imms, Vbase, TextEnd))) of
                        true -> al_cons((Nm ++ "@" ++ al_str(Pc) ++ ": code-pointer immediate pushed to stack"), Cm);
                        false -> case ((Tag =:= 'lea-rip') andalso (Rk =:= lea) andalso (Ra >= CodeLo) andalso (Ra < CodeHi)) of
                            true -> al_cons("", al_put(Cm, al_nth(1, Rop), true));
                            false -> case (Tag =:= 'lea-rip') of
                                true -> al_cons("", maps:remove(al_nth(1, Rop), Cm));
                                false -> case (Tag =:= 'lea-reg') of
                                    true -> case maps:is_key(al_nth(2, Rop), Cm) of
                                        true -> al_cons((Nm ++ "@" ++ al_str(Pc) ++ ": code-pointer arithmetic via lea on r" ++ al_str(al_nth(2, Rop))), Cm);
                                        false -> al_cons("", maps:remove(al_nth(1, Rop), Cm))
                                    end;
                                    false -> case (Tag =:= 'mov-rr') of
                                        true -> Dst = al_nth(1, Rop),
                                        Src = al_nth(2, Rop),
                                        al_cons("", case maps:is_key(Src, Cm) of
    true -> al_put(Cm, Dst, true);
    false -> maps:remove(Dst, Cm)
end);
                                        false -> case (Tag =:= spill) of
                                            true -> D = al_nth(1, Rop),
                                            S = al_nth(2, Rop),
                                            case (D >= 0) of
                                                true ->
                                                    al_cons("", case maps:is_key(S, Cm) of
    true -> al_put(Cm, -2, true);
    false -> Cm
end);
                                                false ->
                                                    K = al_wrap((-1000 - D)),
                                                    al_cons("", case maps:is_key(S, Cm) of
    true -> al_put(Cm, K, true);
    false -> maps:remove(K, Cm)
end)
                                            end;
                                            false -> case (Tag =:= 'stk-store') of
                                                true -> al_cons("", case maps:is_key(al_nth(1, Rop), Cm) of
    true -> al_put(Cm, -2, true);
    false -> Cm
end);
                                                false -> case (Tag =:= reload) of
                                                    true -> R = al_nth(1, Rop),
                                                    K_1 = al_wrap((-1000 - al_nth(2, Rop))),
                                                    al_cons("", case (maps:is_key(K_1, Cm) orelse maps:is_key(-2, Cm)) of
    true -> al_put(Cm, R, true);
    false -> maps:remove(R, Cm)
end);
                                                    false -> case (Tag =:= 'pop-r') of
                                                        true -> R_1 = al_nth(1, Rop),
                                                        al_cons("", case maps:is_key(-2, Cm) of
    true -> al_put(Cm, R_1, true);
    false -> maps:remove(R_1, Cm)
end);
                                                        false -> case (Tag =:= 'kill-r') of
                                                            true -> R_2 = al_nth(1, Rop),
                                                            KeepF = al_nth(2, Rop),
                                                            case ((not al_truthy(KeepF)) andalso maps:is_key(R_2, Cm)) of
                                                                true -> al_cons((Nm ++ "@" ++ al_str(Pc) ++ ": code-pointer arithmetic on r" ++ al_str(R_2)), Cm);
                                                                false -> case (al_truthy(KeepF) andalso
                                                                    (maps:is_key(-2, Cm) orelse al_truthy(xav_fp_imms_have_code_p(Imms, Vbase, TextEnd)))) of
                                                                    true -> al_cons("", al_put(Cm, R_2, true));
                                                                    false -> al_cons("", maps:remove(R_2, Cm))
                                                                end
                                                            end;
                                                            false -> case ((Tag =:= xchg) andalso (al_len(Cm) > 0)) of
                                                                true -> al_cons((Nm ++ "@" ++ al_str(Pc) ++ ": code-pointer laundered via xchg"), Cm);
                                                                false -> case ((Tag =:= 'kill-all') orelse (Tag =:= 'direct-call')) of
                                                                    true -> al_cons("", xav_fp_cptr_keep_mem(maps:keys(Cm), Cm, #{}));
                                                                    false -> al_cons("", Cm)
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

%% Worklist checking code-pointer arithmetic and indirect transfers over all decoded instructions of one item.
% local
% -spec xav_fp_cptr_wl(list(), list(), map(), list(), string(), any(), integer(), integer()) -> string().
xav_fp_cptr_wl(Wl, Insts, O2i, Csts, Nm, KdItem, Vbase, TextEnd) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> "";
        false ->
            I = al_car(Wl),
            Rem = al_cdr(Wl),
            Cm = al_at(Csts, I),
            Ins = al_at(Insts, I),
            Sr = xav_fp_cptr_step(Nm, KdItem, Ins, Cm, Vbase, TextEnd),
            case (not (al_car(Sr) =:= "")) of
                true -> al_car(Sr);
                false ->
                    Kd = al_at(Ins, 2),
                    Tgt = al_at(Ins, 3),
                    Cm1 = al_cdr(Sr),
                    Fall = case ((Kd =:= jmp) orelse (Kd =:= ret) orelse (Kd =:= trap) orelse (Kd =:= ijmp)) of
                        true -> -1;
                        false -> al_wrap((I + 1))
                    end,
                    Ti = case ((Kd =:= jmp) orelse (Kd =:= jcc)) of
                        true -> al_map_get_or(O2i, Tgt, -1);
                        false -> -1
                    end,
                    R1 = case (Fall >= 0) of
                        true -> xav_fp_cptr_prop(Fall, Cm1, Csts, Rem);
                        false -> al_cons(Csts, Rem)
                    end,
                    R2 = case (Ti >= 0) of
                        true -> xav_fp_cptr_prop(Ti, Cm1, al_car(R1), al_cdr(R1));
                        false -> R1
                    end,
                    xav_fp_cptr_wl(al_cdr(R2), Insts, O2i, al_car(R2), Nm, KdItem, Vbase, TextEnd)
            end
    end.

%% Verify no code-pointer arithmetic or forbidden indirect transfers occur in non-trampoline item `nm`.
% local
% -spec xav_fp_check_code_ptr_arith(string(), any(), list(), map(), integer(), integer()) -> string().
xav_fp_check_code_ptr_arith(Nm, KdItem, Insts, O2i, Vbase, TextEnd) ->
    N = al_len(Insts),
    case ((N =:= 0) orelse ((KdItem =:= stub) andalso (not (Nm =:= "xa_init_program")))) of
        true -> "";
        false ->
            Csts = al_vec(lists:duplicate(N, nil)),
            R0 = xav_fp_cptr_prop(0, #{}, Csts, nil),
            xav_fp_cptr_wl(al_cdr(R0), Insts, O2i, al_car(R0), Nm, KdItem, Vbase, TextEnd)
    end.

%% Decode every tiled item, enforce exclusive writes/immediates/edges/code-ptr-arith/T1/T2/T3, and collect per-item decode tables.
% local
% -spec xav_fp_decode_all(list(), integer(), integer(), string(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), list(), map(), map(), map(), list(), list(), list(), list(), map()) -> list().
xav_fp_decode_all(Iv, I, N, Elf, Vbase, TextEnd, Dv, RwEnd, DetSt, DetEn, SseSt, GFma, GF16, GS41, G512, Dranges, AirM, Ulbl, Iset, InstsV, O2iV, EdgesV, CedgesV, EntM) ->
    case (I >= N) of
        true -> al_vec(["", InstsV, O2iV, EdgesV, CedgesV, EntM]);
        false ->
            It = al_at(Iv, I),
            Nm = al_at(It, 0),
            Kd = al_at(It, 1),
            St = al_at(It, 2),
            En = al_at(It, 3),
            DecEn = case (St =:= SseSt) of
                true -> al_wrap((St + 379));
                false -> En
            end,
            Dr = xav_fp_decode_item_loop(Elf, al_wrap((St - Vbase)), al_wrap((DecEn - Vbase)), Vbase, 0, #{}, nil),
            case (not (al_at(Dr, 0) =:= "")) of
                true -> al_vec([al_at(Dr, 0), InstsV, O2iV, EdgesV, CedgesV, EntM]);
                false ->
                    InsV = al_at(Dr, 1),
                    O2i = al_at(Dr, 2),
                    Cr = xav_fp_check_item_insts(
                        InsV,
                        O2i,
                        0,
                        al_len(InsV),
                        It,
                        Iv,
                        N,
                        DetSt,
                        DetEn,
                        SseSt,
                        Vbase,
                        TextEnd,
                        Dv,
                        RwEnd,
                        GFma,
                        GF16,
                        GS41,
                        G512,
                        Dranges,
                        nil,
                        nil,
                        nil
                    ),
                    case (not (al_at(Cr, 0) =:= "")) of
                        true -> al_vec([al_at(Cr, 0), InstsV, O2iV, EdgesV, CedgesV, EntM]);
                        false ->
                            Edges = al_at(Cr, 1),
                            Cedges = al_at(Cr, 2),
                            Cpe = xav_fp_check_code_ptr_arith(Nm, Kd, InsV, O2i, Vbase, TextEnd),
                            T3e = case (Cpe =:= "") of
                                true -> xav_fp_check_t3(Nm, Kd, al_at(It, 6), Edges);
                                false -> Cpe
                            end,
                            MissAir = ((Kd =:= user) andalso (not maps:is_key(al_at(It, 4), AirM))),
                            T1e = case (not (T3e =:= "")) of
                                true -> T3e;
                                false -> case al_truthy(MissAir) of
                                    true -> (Nm ++ ": user item missing verified AIR-L body: " ++ al_str(al_at(It, 4)));
                                    false -> case (Kd =:= user) of
                                        true -> xav_fp_check_t1_edges(Nm, Edges, xav_fp_air_fn_targets(maps:get(al_at(It, 4), AirM, nil), Ulbl));
                                        false -> ""
                                    end
                                end
                            end,
                            T2e = case ((T1e =:= "") andalso (Kd =:= user)) of
                                true ->
                                    xav_fp_check_t2_targets(
                                        Nm,
                                        maps:keys(xav_fp_air_explicit_targets(maps:get(al_at(It, 4), AirM, nil), Nm, Ulbl, Iset, #{})),
                                        xav_fp_callee_set(Edges, #{})
                                    );
                                false -> ""
                            end,
                            case (not (T1e =:= "")) of
                                true -> al_vec([T1e, InstsV, O2iV, EdgesV, CedgesV, EntM]);
                                false -> case (not (T2e =:= "")) of
                                    true -> al_vec([T2e, InstsV, O2iV, EdgesV, CedgesV, EntM]);
                                    false -> xav_fp_decode_all(
                                        Iv,
                                        al_wrap((I + 1)),
                                        N,
                                        Elf,
                                        Vbase,
                                        TextEnd,
                                        Dv,
                                        RwEnd,
                                        DetSt,
                                        DetEn,
                                        SseSt,
                                        GFma,
                                        GF16,
                                        GS41,
                                        G512,
                                        Dranges,
                                        AirM,
                                        Ulbl,
                                        Iset,
                                        vec_set(InstsV, I, InsV),
                                        vec_set(O2iV, I, O2i),
                                        vec_set(EdgesV, I, Edges),
                                        vec_set(CedgesV, I, Cedges),
                                        xav_fp_add_entries(al_at(Cr, 3), EntM)
                                    )
                                end
                            end
                    end
            end
    end.

%% Add interior data-word targets from `S` as entry nodes (rejecting any interior target in the detector).
% local
% -spec xav_fp_s_entries(list(), list(), integer(), integer(), integer(), map()) -> list().
xav_fp_s_entries(ScanS, Iv, Niv, DetSt, DetEn, M) ->
    case (ScanS =:= nil orelse ScanS =:= []) of
        true -> al_vec(["", M]);
        false ->
            D = al_car(ScanS),
            Nm = al_nth(1, D),
            Va = al_nth(2, D),
            It = xav_fp_find_item(Iv, 0, Niv, Va),
            case ((Va > DetSt) andalso (Va < DetEn)) of
                true -> al_vec(["data word targets interior offset of detector", M]);
                false -> case ((not (It =:= nil orelse It =:= [])) andalso (not (Va =:= al_at(It, 2)))) of
                    true -> xav_fp_s_entries(
                        al_cdr(ScanS),
                        Iv,
                        Niv,
                        DetSt,
                        DetEn,
                        al_put(M, Nm, al_cons(Va, al_map_get_or(M, Nm, nil)))
                    );
                    false -> xav_fp_s_entries(al_cdr(ScanS), Iv, Niv, DetSt, DetEn, M)
                end
            end
    end.

%% Run per-item guard dataflow and seed `P0` with items holding unguarded FMA (failing immediately on unguarded F16C/SSE4.1 or mid-inst entry).
% local
% -spec xav_fp_run_guards(list(), integer(), integer(), list(), list(), map(), integer(), integer(), integer(), integer(), map(), list(), map()) -> list().
xav_fp_run_guards(Iv, I, N, InstsV, O2iV, EntM, GFma, GF16, GS41, G512, CallOkM, StatesV, P0) ->
    case (I >= N) of
        true -> al_vec(["", StatesV, P0]);
        false ->
            It = al_at(Iv, I),
            Nm = al_at(It, 0),
            InsV = al_at(InstsV, I),
            O2i = al_at(O2iV, I),
            Ni = al_len(InsV),
            Sts = al_vec(lists:duplicate(Ni, nil)),
            R0 = case (Ni > 0) of
                true -> xav_fp_prop_edge(0, al_vec([0, #{}, #{}, 0]), Sts, nil);
                false -> [Sts]
            end,
            R1 = xav_fp_seed_entries(Nm, al_map_get_or(EntM, Nm, nil), O2i, al_car(R0), al_cdr(R0)),
            case (not (al_at(R1, 0) =:= "")) of
                true -> al_vec([al_at(R1, 0), StatesV, P0]);
                false ->
                    Sts1 = xav_fp_guard_wl(al_at(R1, 2), InsV, Ni, O2i, al_at(R1, 1), GFma, GF16, GS41, G512, CallOkM),
                    HwAvx2 = case (al_at(It, 1) =:= stub) of true -> xav_fp_hw_avx2_stub_p(Nm); false -> nil end,
                    Fr = xav_fp_check_item_fpx(InsV, Sts1, 0, Ni, Nm, nil, HwAvx2),
                    case (not (al_at(Fr, 0) =:= "")) of
                        true -> al_vec([al_at(Fr, 0), StatesV, P0]);
                        false ->
                            xav_fp_run_guards(
                                Iv,
                                al_wrap((I + 1)),
                                N,
                                InstsV,
                                O2iV,
                                EntM,
                                GFma,
                                GF16,
                                GS41,
                                G512,
                                CallOkM,
                                vec_set(StatesV, I, Sts1),
                                case (al_truthy(al_at(Fr, 1)) andalso (not al_truthy(HwAvx2))) of
                                    true -> al_put(P0, Nm, true);
                                    false -> P0
                                end
                            )
                    end
            end
    end.

%% Collect all root names from `(roots (core ...) (err ...) (static ...))` into a map.
% local
% -spec xav_fp_roots_map(any(), map()) -> map().
xav_fp_roots_map(Rcl, M) ->
    case (not (is_list(Rcl) andalso Rcl =/= [])) of
        true -> M;
        false ->
            G = al_car(Rcl),
            xav_fp_roots_map(
                al_cdr(Rcl),
                case (is_list(G) andalso G =/= []) of
                    true -> xav_fp_put_list(al_cdr(G), M);
                    false -> M
                end
            )
    end.

%% Check that every authoritative root in `xs` is present in `roots-m` and in `iset`.
% local
% -spec xav_fp_check_auth_roots(list(), map(), map(), string()) -> string().
xav_fp_check_auth_roots(Xs, RootsM, Iset, Kind) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> "";
        false -> case (not maps:is_key(al_car(Xs), RootsM)) of
            true -> ("rt-air-v1 missing authoritative " ++ Kind ++ " root: " ++ al_car(Xs));
            false -> case (not maps:is_key(al_car(Xs), Iset)) of
                true -> ("closure mismatch: authoritative " ++ Kind ++ " root missing from items: " ++ al_car(Xs));
                false -> xav_fp_check_auth_roots(al_cdr(Xs), RootsM, Iset, Kind)
            end
        end
    end.

%% Verify all listed roots exist in `iset` and cover authoritative `core-roots` and `err-roots`.
% local
% -spec xav_fp_check_roots_all(map(), list(), list(), map()) -> string().
xav_fp_check_roots_all(RootsM, CoreR, ErrR, Iset) ->
    E1 = xav_fp_check_auth_roots(CoreR, RootsM, Iset, "core"),
    case (not (E1 =:= "")) of
        true -> E1;
        false ->
            E2 = xav_fp_check_auth_roots(ErrR, RootsM, Iset, "err"),
            case (not (E2 =:= "")) of
                true -> E2;
                false -> xav_fp_check_roots_loop(maps:keys(RootsM), Iset)
            end
    end.

%% Verify every listed root exists in the tiled image.
% local
% -spec xav_fp_check_roots_loop(list(), map()) -> string().
xav_fp_check_roots_loop(Ks, Iset) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> "";
        false -> case maps:is_key(al_car(Ks), Iset) of
            true -> xav_fp_check_roots_loop(al_cdr(Ks), Iset);
            false -> ("closure mismatch: root missing from rt-air-v1 items: " ++ al_car(Ks))
        end
    end.

%% Verify a parsed `(xa-air-mir-dump ... (rt-air-v1 ...))` form against linked `elf` bytes using trusted grounding.
% !caps: (!fs !exec)
% -spec xav_fpre_verify_image_form(string(), any(), string(), string()) -> string().
xav_fpre_verify_image_form(Elf, Form0, Comp, Td) ->
    Lay = xav_elf_image_layout(Elf),
    TextEnd = al_at(Lay, 0),
    DataOff = al_at(Lay, 1),
    DataFilesz = al_at(Lay, 2),
    DataMemsz = al_at(Lay, 3),
    Entry = al_at(Lay, 4),
    Vbase = 4194304,
    Dv = al_wrap((Vbase + DataOff)),
    RwEnd = al_wrap((Dv + DataMemsz)),
    case (TextEnd =:= 0) of
        true -> "unsupported linked image layout";
        false -> case (not ((is_list(Form0) andalso Form0 =/= []) andalso
            (xav_list_len(Form0) =:= 6) andalso
            al_pairp(al_nth(5, Form0)) andalso
            (al_car(al_nth(5, Form0)) =:= 'rt-air-v1'))) of
            true -> "linked-image verification requires an x86-64 MIR dump with (rt-air-v1 ...)";
            false -> Rtv = al_cdr(al_nth(5, Form0)),
            ItemsCl = xav_fp_clause(Rtv, items),
            DargsCl = xav_fp_clause(Rtv, 'data-args'),
            IargsCl = xav_fp_clause(Rtv, 'init-args'),
            DobjsCl = xav_fp_clause(Rtv, 'data-objs'),
            DrefsCl = xav_fp_clause(Rtv, drefs),
            RootsCl = xav_fp_clause(Rtv, roots),
            Pi = xav_fp_parse_items(ItemsCl, Elf, Vbase, TextEnd, al_wrap((Vbase + 192)), #{}, nil),
            case (not (al_at(Pi, 0) =:= "")) of
                true -> al_at(Pi, 0);
                false ->
                    Iv = al_at(Pi, 1),
                    Niv = al_len(Iv),
                    StartIt = xav_fp_find_item(Iv, 0, Niv, Entry),
                    case ((StartIt =:= nil orelse StartIt =:= []) orelse
                        (not (al_at(StartIt, 1) =:= stub)) orelse
                        (not (al_at(StartIt, 2) =:= Entry))) of
                        true -> "ELF e_entry does not match _start stub start";
                        false ->
                            Sdr = xav_fp_decode_item_loop(
                                Elf,
                                al_wrap((al_at(StartIt, 2) - Vbase)),
                                al_wrap((al_at(StartIt, 3) - Vbase)),
                                Vbase,
                                0,
                                #{},
                                nil
                            ),
                            case (not (al_at(Sdr, 0) =:= "")) of
                                true -> ("_start decode failed: " ++ al_at(Sdr, 0));
                                false ->
                                    DetIt = xav_fp_find_det_from_start(al_at(Sdr, 1), 0, al_len(al_at(Sdr, 1)), Iv, Niv, Elf, Vbase),
                                    case (DetIt =:= nil orelse DetIt =:= []) of
                                        true -> "missing canonical m4b_detect_cpu_features stub reached from _start";
                                        false ->
                                            Dr = xav_fp_check_detector(Elf, Vbase, DataOff, Dv, DataFilesz, DataMemsz, Iv, Niv, DetIt),
                                            case (not (al_at(Dr, 0) =:= "")) of
                                                true -> al_at(Dr, 0);
                                                false ->
                                                    xav_fpre_verify_image_body(
                                                        Elf,
                                                        Form0,
                                                        Comp,
                                                        Td,
                                                        Iv,
                                                        Niv,
                                                        Vbase,
                                                        TextEnd,
                                                        DataOff,
                                                        Dv,
                                                        DataFilesz,
                                                        DataMemsz,
                                                        RwEnd,
                                                        DetIt,
                                                        al_at(Dr, 1),
                                                        al_at(Dr, 2),
                                                        al_at(Dr, 3),
                                                        al_at(Dr, 4),
                                                        DargsCl,
                                                        IargsCl,
                                                        DobjsCl,
                                                        DrefsCl,
                                                        RootsCl
                                                    )
                                            end
                                    end
                            end
                    end
            end
        end
    end.

%% Compute max GC slot count from `(142 5 -8 c)` running-count stores in `insts` (0 if none).
% local
% -spec xav_fp_mir_max_ngc(list(), integer()) -> integer().
xav_fp_mir_max_ngc(Insts, Mx) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Mx;
        false ->
            Ins = al_car(Insts),
            case ((is_list(Ins) andalso Ins =/= []) andalso
                (al_car(Ins) =:= 142) andalso
                (al_nth(1, Ins) =:= 5) andalso
                (al_nth(2, Ins) =:= -8) andalso
                al_truthy(fixnump(al_nth(3, Ins)))) of
                true ->
                    xav_fp_mir_max_ngc(
                        al_cdr(Insts),
                        case (al_nth(3, Ins) > Mx) of
                            true -> al_nth(3, Ins);
                            false -> Mx
                        end
                    );
                false -> xav_fp_mir_max_ngc(al_cdr(Insts), Mx)
            end
    end.

%% Normalize `-O2` `meta-ngc` on USER-MIR entries when omitted (`0`) in older dumps, preserving optional `(ev 1 ...)` evidence.
% local
% -spec xav_fp_norm_mir_fns(list(), boolean(), list()) -> list().
xav_fp_norm_mir_fns(Fns, O2P, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fe = al_car(Fns),
            Flen = xav_list_len(Fe),
            Ngc0 = al_nth(1, Fe),
            Ngc = case (al_truthy(O2P) andalso al_truthy(fixnump(Ngc0)) andalso (Ngc0 =:= 0)) of
                true -> xav_fp_mir_max_ngc(al_nth(4, Fe), 0);
                false -> Ngc0
            end,
            Jts = case (Flen >= 6) of
                true -> al_nth(5, Fe);
                false -> nil
            end,
            Nfe = case (Flen >= 7) of
                true -> [al_nth(0, Fe), Ngc, al_nth(2, Fe), al_nth(3, Fe), al_nth(4, Fe), Jts, al_nth(6, Fe)];
                false -> [al_nth(0, Fe), Ngc, al_nth(2, Fe), al_nth(3, Fe), al_nth(4, Fe), Jts]
            end,
            xav_fp_norm_mir_fns(al_cdr(Fns), O2P, al_cons(Nfe, Acc))
    end.

%% Verify AIR-H, AIR-L (unprivileged), and post-RA USER-MIR before byte binding.
% local
% -spec xav_fp_verify_user_ir(any()) -> string().
xav_fp_verify_user_ir(Form0) ->
    O2P = (al_nth(1, Form0) =:= "air-m4b-o2"),
    MirFns = xav_fp_norm_mir_fns(al_nth(4, Form0), O2P, nil),
    Form5 = [al_car(Form0), al_nth(1, Form0), al_nth(2, Form0), al_nth(3, Form0), MirFns],
    {values, Ok, Msg, _Af, _Mf, _Mi} = xav_verify_air_form_rt(Form5, xav_make_rt_tables_image()),
    case al_truthy(Ok) of
        true -> "";
        false -> ("USER AIR/MIR verification failed: " ++ Msg)
    end.

%% Check all trusted grounding invariants: data-objs, runtime file-backed data bytes, stub prefix pin,
%% template-backed `rt` item bytes, and re-encoded `user` item bytes.
% local
% -spec xav_fp_check_grounding_all(string(), list(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), any(), map(), list(), list()) -> string().
xav_fp_check_grounding_all(Elf, Iv, Niv, Vbase, TextEnd, DataOff, Dv, DataFilesz, RwEnd, GFma, GF16, GSha, DobjsCl, Dm, Dranges, G) ->
    FbEnd = al_wrap((Dv + DataFilesz)),
    Rtdsz = al_nth(1, G),
    RtBssSz = al_nth(2, G),
    E1 = xav_fp_check_grounded_dobjs(
        DobjsCl,
        Dm,
        Dv,
        FbEnd,
        RwEnd,
        al_nth(0, G),
        Rtdsz,
        RtBssSz,
        al_nth(3, G),
        GFma,
        GF16,
        GSha
    ),
    E2 = case (E1 =:= "") of
        true -> xav_fp_check_rt_fb_bytes(Elf, DataOff, DataFilesz, Rtdsz, al_nth(8, G));
        false -> E1
    end,
    E3 = case (E2 =:= "") of
        true -> xav_fp_check_stub_pin(Iv, Niv, Elf, Vbase, TextEnd, al_nth(9, G), al_nth(11, G));
        false -> E2
    end,
    E4 = case (E3 =:= "") of
        true ->
            xav_fp_check_rt_reenc(
                Iv,
                0,
                Niv,
                Elf,
                Vbase,
                xav_fp_rt_reenc_map(al_nth(10, G), #{}),
                al_wrap((Dv + Rtdsz)),
                al_wrap((RwEnd - RtBssSz)),
                Dranges
            );
        false -> E3
    end,
    case (E4 =:= "") of
        true -> xav_fp_check_user_reenc(Iv, 0, Niv, Elf, Vbase, xav_fp_reenc_map(al_nth(7, G), #{}));
        false -> E4
    end.

%% Second half of `xav-fpre-verify-image-form`: full AIR/MIR verify, trusted grounding, data-objs, rt/stub/user byte pins.
% local
% !caps: (!fs !exec)
% -spec xav_fpre_verify_image_body(string(), any(), string(), string(), list(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), list(), integer(), integer(), integer(), integer(), any(), any(), any(), any(), any()) -> string().
xav_fpre_verify_image_body(Elf, Form0, Comp, Td, Iv, Niv, Vbase, TextEnd, DataOff, Dv, DataFilesz, DataMemsz, RwEnd, DetIt, GFma, GF16, GSha, SseSt, DargsCl, IargsCl, DobjsCl, DrefsCl, RootsCl) ->
    Iset = xav_fp_item_name_set(Iv, 0, Niv, #{}),
    Do = xav_fp_parse_data_objs(DobjsCl, Dv, RwEnd, Dv, Iset, #{}, nil),
    Uf = xav_fp_extract_ufns(al_nth(4, Form0), nil),
    IrErr = case ((al_at(Do, 0) =:= "") andalso al_truthy(al_car(Uf))) of
        true -> xav_fp_verify_user_ir(Form0);
        false -> ""
    end,
    case (not (al_at(Do, 0) =:= "")) of
        true -> al_at(Do, 0);
        false -> case (not ((is_list(DargsCl) andalso DargsCl =/= []) andalso (xav_list_len(DargsCl) =:= 2))) of
            true -> "missing or malformed data-args clause";
            false -> case (not ((is_list(IargsCl) andalso IargsCl =/= []) andalso (xav_list_len(IargsCl) =:= 7))) of
                true -> "missing or malformed init-args clause";
                false -> case (not al_truthy(al_car(Uf))) of
                    true -> "malformed or raw-byte USER-MIR function entry";
                    false -> case (not (IrErr =:= "")) of
                        true -> IrErr;
                        false -> O2P = (al_nth(1, Form0) =:= "air-m4b-o2"),
                        CliMainP = (not al_truthy(xav_fp_has_stub_p(Iv, 0, Niv, "m4b_run_cli_call"))),
                        RtItems = xav_fp_collect_rt_items(Iv, 0, Niv, nil),
                        Gr = xav_fp_run_grounding(
                            Comp,
                            Td,
                            al_nth(0, DargsCl),
                            al_nth(1, DargsCl),
                            Dv,
                            Vbase,
                            xav_fp_collect_lbl_pairs(Iv, 0, Niv, DobjsCl, nil),
                            al_cdr(Uf),
                            RtItems,
                            O2P,
                            CliMainP,
                            IargsCl
                        ),
                        case (not al_truthy(al_car(Gr))) of
                            true -> al_cdr(Gr);
                            false ->
                                G = al_cdr(Gr),
                                Gerr = xav_fp_check_grounding_all(
                                    Elf,
                                    Iv,
                                    Niv,
                                    Vbase,
                                    TextEnd,
                                    DataOff,
                                    Dv,
                                    DataFilesz,
                                    RwEnd,
                                    GFma,
                                    GF16,
                                    GSha,
                                    DobjsCl,
                                    al_at(Do, 1),
                                    al_at(Do, 2),
                                    G
                                ),
                                case (not (Gerr =:= "")) of
                                    true -> Gerr;
                                    false ->
                                        S41O = maps:get("rt_has_sse41", al_at(Do, 1), nil),
                                        A512O = maps:get("rt_has_avx512vl_dq", al_at(Do, 1), nil),
                                        xav_fpre_verify_image_tail(
                                            Elf,
                                            Form0,
                                            Iv,
                                            Niv,
                                            Vbase,
                                            TextEnd,
                                            DataOff,
                                            Dv,
                                            DataFilesz,
                                            RwEnd,
                                            DetIt,
                                            GFma,
                                            GF16,
                                            case (is_list(S41O) andalso S41O =/= []) of
                                                true -> al_car(S41O);
                                                false -> 0
                                            end,
                                            case (is_list(A512O) andalso A512O =/= []) of
                                                true -> al_car(A512O);
                                                false -> 0
                                            end,
                                            SseSt,
                                            al_at(Do, 2),
                                            DrefsCl,
                                            RootsCl,
                                            al_nth(4, G),
                                            al_nth(5, G),
                                            xav_fp_put_list(al_nth(6, G), #{})
                                        )
                                end
                        end
                    end
                end
            end
        end
    end.

%% Final stage of linked-image verification: `drefs = S`, full item decode/T1-T3, roots, guard dataflow, and rules (a)-(d).
% local
% -spec xav_fpre_verify_image_tail(string(), any(), list(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), list(), integer(), integer(), integer(), integer(), integer(), list(), any(), any(), list(), list(), map()) -> string().
xav_fpre_verify_image_tail(Elf, Form0, Iv, Niv, Vbase, TextEnd, DataOff, Dv, DataFilesz, RwEnd, DetIt, GFma, GF16, GS41, G512, SseSt, Dranges, DrefsCl, RootsCl, CoreR, ErrR, FpreM) ->
    Sr = xav_fp_scan_s_loop(
        Elf,
        DataOff,
        Dv,
        0,
        (DataFilesz band -8),
        Iv,
        Niv,
        Vbase,
        TextEnd,
        GFma,
        GF16,
        GS41,
        G512,
        nil
    ),
    case (not (al_at(Sr, 0) =:= "")) of
        true -> al_at(Sr, 0);
        false ->
            ScanS = al_at(Sr, 1),
            case (not (DrefsCl =:= ScanS)) of
                true -> "recorded drefs differ from authoritative image data-word scan S";
                false ->
                    DetSt = al_at(DetIt, 2),
                    DetEn = al_at(DetIt, 3),
                    Se = xav_fp_s_entries(ScanS, Iv, Niv, DetSt, DetEn, #{}),
                    case (not (al_at(Se, 0) =:= "")) of
                        true -> al_at(Se, 0);
                        false ->
                            AirL = al_nth(3, Form0),
                            AirM = case ((is_list(AirL) andalso AirL =/= []) andalso al_pairp(al_cdr(AirL))) of
                                true -> xav_fp_index_air_fns(al_cdr(al_cdr(AirL)), #{});
                                false -> #{}
                            end,
                            Ulbl = xav_fp_user_lbl_map(Iv, 0, Niv, #{}),
                            Iset = xav_fp_item_name_set(Iv, 0, Niv, #{}),
                            Da = xav_fp_decode_all(
                                Iv,
                                0,
                                Niv,
                                Elf,
                                Vbase,
                                TextEnd,
                                Dv,
                                RwEnd,
                                DetSt,
                                DetEn,
                                SseSt,
                                GFma,
                                GF16,
                                GS41,
                                G512,
                                Dranges,
                                AirM,
                                Ulbl,
                                Iset,
                                al_vec(lists:duplicate(Niv, al_vec([]))),
                                al_vec(lists:duplicate(Niv, #{})),
                                al_vec(lists:duplicate(Niv, nil)),
                                al_vec(lists:duplicate(Niv, nil)),
                                al_at(Se, 1)
                            ),
                            case (not (al_at(Da, 0) =:= "")) of
                                true -> al_at(Da, 0);
                                false ->
                                    RootsM = xav_fp_roots_map(RootsCl, #{}),
                                    Re = case (al_len(RootsM) =:= 0) of
                                        true -> "rt-air-v1 roots list is empty";
                                        false -> xav_fp_check_roots_all(RootsM, CoreR, ErrR, Iset)
                                    end,
                                    case (not (Re =:= "")) of
                                        true -> Re;
                                        false ->
                                            CallOkM = xav_fp_call_ok_map(Iv, 0, Niv, #{}),
                                            Gr = xav_fp_run_guards(
                                                Iv,
                                                0,
                                                Niv,
                                                al_at(Da, 1),
                                                al_at(Da, 2),
                                                al_at(Da, 5),
                                                GFma,
                                                GF16,
                                                GS41,
                                                G512,
                                                CallOkM,
                                                al_vec(lists:duplicate(Niv, al_vec([]))),
                                                #{}
                                            ),
                                            case (not (al_at(Gr, 0) =:= "")) of
                                                true -> al_at(Gr, 0);
                                                false ->
                                                    Pp = xav_fp_close_pprime(
                                                        Iv,
                                                        al_at(Da, 1),
                                                        al_at(Da, 3),
                                                        al_at(Da, 4),
                                                        al_at(Da, 2),
                                                        al_at(Gr, 1),
                                                        Elf,
                                                        Vbase,
                                                        al_at(Gr, 2),
                                                        0,
                                                        Niv,
                                                        nil
                                                    ),
                                                    xav_fp_check_rules(Iv, al_at(Da, 3), al_at(Da, 4), Pp, ScanS, RootsM, FpreM, 0, Niv)
                                            end
                                    end
                            end
                    end
            end
    end.

%% Verify a linked x86-64 ELF at `elf-path` against its `(rt-air-v1 ...)` dump at `mir-path`; return "" on PASS.
% !caps: (!fs !exec !try)
% -spec xav_fpre_verify_image_files(string(), string(), string(), string()) -> string().
xav_fpre_verify_image_files(ElfPath, MirPath, Comp, Td) ->
    R = al_try(fun() -> Forms = parse_lisp(read_file(MirPath)),
    case ((is_list(Forms) andalso Forms =/= []) andalso al_null(al_cdr(Forms))) of
        true -> xav_fpre_verify_image_form(read_file(ElfPath), al_car(Forms), Comp, Td);
        false -> "expected exactly one MIR dump form"
    end end),
    case (al_at(R, 0) =:= ok) of
        true -> al_at(R, 1);
        false -> ("linked-image verification error: " ++ al_str(al_at(R, 1)))
    end.

%% Encode a list of byte integers into a raw byte string for synthetic decoder unit tests.
% local
% -spec xav_fp_u_bytes(list(), list()) -> string().
xav_fp_u_bytes(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xav_fp_u_bytes(al_cdr(Bs), al_cons(bytes_byte(al_car(Bs)), Acc))
    end.

%% Encode 32-bit little-endian relative displacement `tgt - frm-next`.
% local
% -spec xav_fp_u_rel32(integer(), integer()) -> string().
xav_fp_u_rel32(FrmNext, Tgt) ->
    bytes_u32((al_wrap((Tgt - FrmNext)) band 4294967295)).

%% Repeat byte `b` `n` times (used to build a synthetic 1024-byte ELF prefix).
% local
% -spec xav_fp_u_rep(integer(), integer(), list()) -> string().
xav_fp_u_rep(B, N, Acc) ->
    case (N =< 0) of
        true -> bytes_concat(Acc);
        false -> xav_fp_u_rep(B, al_wrap((N - 1)), al_cons(bytes_byte(B), Acc))
    end.

%% Run decoder, item-instruction check, code-pointer check, and guard dataflow directly on raw bytes `raw`
%% (unmasked by rt-template or stub byte pins). Returns `(err . unguarded-fma-p)`.
% local
% -spec xav_fp_u_eval(string(), any(), string()) -> {string(), boolean()}.
xav_fp_u_eval(Nm, Kd, Raw) ->
    Vbase = 4194304,
    TextEnd = 4096,
    Dv = 4198400,
    RwEnd = 4202496,
    GFma = 4198464,
    GF16 = 4198472,
    GS41 = 4198480,
    G512 = 4198488,
    DetSt = 4194560,
    DetEn = 4195087,
    SseSt = 4195100,
    St = 4195328,
    En = al_wrap((St + al_len(Raw))),
    Elf = (xav_fp_u_rep(0, 1024, nil) ++ Raw),
    It = al_vec([Nm, Kd, St, En, nil, "", nil]),
    Iv = al_vec([
        al_vec(["m4b_detect_cpu_features", stub, DetSt, DetEn, nil, "", nil]),
        It,
        al_vec(["xfn_target", user, 4196352, 4196416, "target", "", nil])
    ]),
    Dranges = [
        al_cons(GFma, al_wrap((GFma + 8))),
        al_cons(GF16, al_wrap((GF16 + 8))),
        al_cons(GS41, al_wrap((GS41 + 8))),
        al_cons(G512, al_wrap((G512 + 8)))
    ],
    Dr = xav_fp_decode_item_loop(Elf, 1024, al_wrap((1024 + al_len(Raw))), Vbase, 0, #{}, nil),
    case (not (al_at(Dr, 0) =:= "")) of
        true -> [al_at(Dr, 0)];
        false ->
            InsV = al_at(Dr, 1),
            O2i = al_at(Dr, 2),
            Cr = xav_fp_check_item_insts(
                InsV,
                O2i,
                0,
                al_len(InsV),
                It,
                Iv,
                3,
                DetSt,
                DetEn,
                SseSt,
                Vbase,
                TextEnd,
                Dv,
                RwEnd,
                GFma,
                GF16,
                GS41,
                G512,
                Dranges,
                nil,
                nil,
                nil
            ),
            case (not (al_at(Cr, 0) =:= "")) of
                true -> [al_at(Cr, 0)];
                false ->
                    Cpe = xav_fp_check_code_ptr_arith(Nm, Kd, InsV, O2i, Vbase, TextEnd),
                    case (not (Cpe =:= "")) of
                        true -> [Cpe];
                        false ->
                            CallOkM = xav_fp_call_ok_map(Iv, 0, 3, #{}),
                            Gr = xav_fp_run_guards(
                                al_vec([It]),
                                0,
                                1,
                                al_vec([InsV]),
                                al_vec([O2i]),
                                #{},
                                GFma,
                                GF16,
                                GS41,
                                G512,
                                CallOkM,
                                al_vec([al_vec([])]),
                                #{}
                            ),
                            case (not (al_at(Gr, 0) =:= "")) of
                                true -> [al_at(Gr, 0)];
                                false -> al_cons("", maps:is_key(Nm, al_at(Gr, 2)))
                            end
                    end
            end
    end.

%% Assert a direct decoder unit case produces an error containing `want` (or `"GUARDED"`/`"UNGUARDED"` FMA status).
% local
% -spec xav_fp_u_expect(string(), string(), any(), string(), string()) -> string().
xav_fp_u_expect(Tag, Nm, Kd, Raw, Want) ->
    R = xav_fp_u_eval(Nm, Kd, Raw),
    case (Want =:= "GUARDED") of
        true -> case ((al_car(R) =:= "") andalso (not al_truthy(al_cdr(R)))) of
            true -> "";
            false -> ("fpre unit " ++ Tag ++ ": expected guarded FMA, got " ++ al_str(R))
        end;
        false -> case (Want =:= "UNGUARDED") of
            true -> case ((al_car(R) =:= "") andalso al_truthy(al_cdr(R))) of
                true -> "";
                false -> ("fpre unit " ++ Tag ++ ": expected unguarded FMA, got " ++ al_car(R))
            end;
            false -> case ((not (al_car(R) =:= "")) andalso (string_find(al_car(R), Want, 0) >= 0)) of
                true -> "";
                false -> ("fpre unit " ++ Tag ++ ": expected '" ++ Want ++ "', got '" ++ al_car(R) ++ "'")
            end
        end
    end.

%% Build direct-call spill-slot preservation and kill unit cases (unmasked by byte pins).
% local
% -spec xav_fp_u_call_cases(integer(), integer(), integer(), string()) -> list().
xav_fp_u_call_cases(St, GFma, Tgt, FmaRet) ->
    LdR11 = (xav_fp_u_bytes([76, 139, 29], nil) ++ xav_fp_u_rel32(al_wrap((St + 7)), GFma)),
    SpNeg = xav_fp_u_bytes([76, 137, 93, 240], nil),
    RlNeg = xav_fp_u_bytes([76, 139, 93, 240, 77, 133, 219, 117, 1, 195], nil),
    SpPos = xav_fp_u_bytes([76, 137, 93, 16], nil),
    RlPos = xav_fp_u_bytes([76, 139, 93, 16, 77, 133, 219, 117, 1, 195], nil),
    CDcall = (LdR11 ++ SpNeg ++ bytes_byte(232) ++ xav_fp_u_rel32(al_wrap((St + 16)), Tgt) ++ RlNeg ++ FmaRet),
    CIcall = (LdR11 ++ SpNeg ++ xav_fp_u_bytes([255, 208], nil) ++ RlNeg ++ FmaRet),
    CRspw = (LdR11 ++ SpNeg ++ xav_fp_u_bytes([72, 131, 196, 16, 232], nil) ++ xav_fp_u_rel32(al_wrap((St + 20)), Tgt) ++ RlNeg ++ FmaRet),
    CPop = (LdR11 ++ SpNeg ++ xav_fp_u_bytes([91, 232], nil) ++ xav_fp_u_rel32(al_wrap((St + 17)), Tgt) ++ RlNeg ++ FmaRet),
    CPos = (LdR11 ++ SpPos ++ bytes_byte(232) ++ xav_fp_u_rel32(al_wrap((St + 16)), Tgt) ++ RlPos ++ FmaRet),
    [
        ["dcall-spill-ok", "xfn_u", user, CDcall, "GUARDED"],
        ["icall-kills-spill", "xfn_u", user, CIcall, "UNGUARDED"],
        ["rspw-kills-spill", "xfn_u", user, CRspw, "UNGUARDED"],
        ["pop-kills-spill", "xfn_u", user, CPop, "UNGUARDED"],
        ["pos-slot-kills-spill", "xfn_u", user, CPos, "UNGUARDED"]
    ].

%% Run all direct decoder, code-pointer, and guard-dataflow unit tests; return "" on PASS.
% -spec xav_fpre_decoder_unit_tests() -> string().
xav_fpre_decoder_unit_tests() ->
    St = 4195328,
    GFma = 4198464,
    GF16 = 4198472,
    GS41 = 4198480,
    G512 = 4198488,
    DetSt = 4194560,
    Tgt = 4196352,
    FmaRet = xav_fp_u_bytes([196, 226, 241, 184, 194, 195], nil),
    S41Ret = xav_fp_u_bytes([102, 15, 58, 11, 192, 9, 195], nil),
    VpmullqRet = xav_fp_u_bytes([98, 242, 245, 40, 64, 194, 195], nil),
    VprolqRet = xav_fp_u_bytes([98, 241, 253, 40, 114, 201, 7, 195], nil),
    TailR11 = (xav_fp_u_bytes([77, 133, 219, 117, 1, 195], nil) ++ FmaRet),
    TailRbx = (xav_fp_u_bytes([72, 133, 219, 117, 1, 195], nil) ++ FmaRet),
    CPtra = (xav_fp_u_bytes([72, 141, 5], nil) ++ xav_fp_u_rel32(al_wrap((St + 7)), Tgt) ++ xav_fp_u_bytes([72, 131, 192, 40, 255, 224], nil)),
    CDeta = (xav_fp_u_bytes([72, 141, 5], nil) ++ xav_fp_u_rel32(al_wrap((St + 7)), DetSt) ++ xav_fp_u_bytes([72, 131, 192, 64, 255, 208, 195], nil)),
    CStk = (xav_fp_u_bytes([72, 141, 5], nil) ++ xav_fp_u_rel32(al_wrap((St + 7)), Tgt) ++ xav_fp_u_bytes([72, 137, 68, 36, 248, 72, 139, 76, 36, 248, 72, 131, 193, 40, 81, 195], nil)),
    CPret = (xav_fp_u_bytes([72, 141, 5], nil) ++ xav_fp_u_rel32(al_wrap((St + 7)), Tgt) ++ xav_fp_u_bytes([80, 89, 72, 131, 193, 40, 81, 195], nil)),
    CDret = (xav_fp_u_bytes([72, 141, 5], nil) ++ xav_fp_u_rel32(al_wrap((St + 7)), DetSt) ++ xav_fp_u_bytes([80, 89, 72, 131, 193, 64, 81, 195], nil)),
    CIret = (bytes_byte(104) ++ bytes_u32(Tgt) ++ bytes_byte(195)),
    CFsl = (xav_fp_u_bytes([100, 76, 139, 29], nil) ++ xav_fp_u_rel32(al_wrap((St + 8)), GFma) ++ TailR11),
    CGsl = (xav_fp_u_bytes([101, 76, 139, 29], nil) ++ xav_fp_u_rel32(al_wrap((St + 8)), GFma) ++ TailR11),
    CFsc = (xav_fp_u_bytes([100, 72, 131, 61], nil) ++ xav_fp_u_rel32(al_wrap((St + 9)), GFma) ++ xav_fp_u_bytes([0, 117, 1, 195], nil) ++ FmaRet),
    CHb1 = (xav_fp_u_bytes([72, 139, 29], nil) ++ xav_fp_u_rel32(al_wrap((St + 7)), GFma) ++ xav_fp_u_bytes([183, 1], nil) ++ TailRbx),
    CHb2 = (xav_fp_u_bytes([72, 139, 29], nil) ++ xav_fp_u_rel32(al_wrap((St + 7)), GFma) ++ xav_fp_u_bytes([128, 199, 1], nil) ++ TailRbx),
    CS41Ok = (xav_fp_u_bytes([76, 139, 29], nil) ++ xav_fp_u_rel32(al_wrap((St + 7)), GS41) ++ xav_fp_u_bytes([77, 133, 219, 117, 1, 195], nil) ++ S41Ret),
    CS41Bad = (xav_fp_u_bytes([76, 139, 29], nil) ++ xav_fp_u_rel32(al_wrap((St + 7)), GF16) ++ xav_fp_u_bytes([77, 133, 219, 117, 1, 195], nil) ++ S41Ret),
    C512Ok = (xav_fp_u_bytes([76, 139, 29], nil) ++ xav_fp_u_rel32(al_wrap((St + 7)), G512) ++ xav_fp_u_bytes([77, 133, 219, 117, 1, 195, 98, 242, 245, 40, 64, 194], nil) ++ VprolqRet),
    C512Bad = (xav_fp_u_bytes([76, 139, 29], nil) ++ xav_fp_u_rel32(al_wrap((St + 7)), GFma) ++ xav_fp_u_bytes([77, 133, 219, 117, 1, 195], nil) ++ VpmullqRet),
    Cases = [
        ["ptrarith", "xa_init_program", stub, CPtra, "code-pointer arithmetic"],
        ["detarith", "xa_init_program", stub, CDeta, "code-pointer arithmetic"],
        ["stk", "xa_init_program", stub, CStk, "code-pointer"],
        ["pushret", "xa_init_program", stub, CPret, "code-pointer pushed to stack"],
        ["detret", "xa_init_program", stub, CDret, "code-pointer pushed to stack"],
        ["immret", "xa_init_program", stub, CIret, "code-pointer immediate pushed to stack"],
        ["fsload", "xa_init_program", stub, CFsl, "forbidden RIP-relative access to guard flag"],
        ["gsload", "xa_init_program", stub, CGsl, "forbidden RIP-relative access to guard flag"],
        ["fscmp", "xa_init_program", stub, CFsc, "forbidden RIP-relative access to guard flag"],
        ["fma-stub", "xa_init_program", stub, FmaRet, "contains forbidden FMA/F16C instruction"],
        ["sse41-stub", "xa_init_program", stub, S41Ret, "contains forbidden FMA/F16C instruction"],
        ["sse41-roundsd-unguarded", "xfn_u", user, S41Ret, "unguarded SSE4.1 roundsd instruction"],
        ["sse41-roundsd-wrong-flag", "xfn_u", user, CS41Bad, "unguarded SSE4.1 roundsd instruction"],
        ["sse41-roundsd-guarded", "xfn_u", user, CS41Ok, "GUARDED"],
        ["avx512-stub", "xa_init_program", stub, VpmullqRet, "contains forbidden FMA/F16C instruction"],
        ["avx512-vpmullq-unguarded", "xfn_u", user, VpmullqRet, "unguarded AVX-512 EVEX instruction"],
        ["avx512-vprolq-unguarded", "xfn_u", user, VprolqRet, "unguarded AVX-512 EVEX instruction"],
        ["avx512-vpmullq-wrong-flag", "xfn_u", user, C512Bad, "unguarded AVX-512 EVEX instruction"],
        ["avx512-vpmullq-vprolq-guarded", "xfn_u", user, C512Ok, "GUARDED"],
        [
            "avx2-vpaddq-unguarded",
            "xfn_u",
            user,
            xav_fp_u_bytes([197, 245, 212, 194, 195], nil),
            "UNGUARDED"
        ],
        [
            "avx2-vpxor-unguarded",
            "xfn_u",
            user,
            xav_fp_u_bytes([196, 225, 117, 239, 194, 195], nil),
            "UNGUARDED"
        ],
        [
            "avx2-vmovdqu-unguarded",
            "xfn_u",
            user,
            xav_fp_u_bytes([196, 225, 126, 111, 193, 195], nil),
            "UNGUARDED"
        ],
        [
            "avx2-vpsubq-unguarded",
            "xfn_u",
            user,
            xav_fp_u_bytes([196, 225, 117, 251, 194, 195], nil),
            "UNGUARDED"
        ],
        [
            "avx-vmovq-unguarded",
            "xfn_u",
            user,
            xav_fp_u_bytes([196, 225, 249, 110, 192, 195], nil),
            "UNGUARDED"
        ],
        [
            "avx2-vpaddq-guarded",
            "xfn_u",
            user,
            (xav_fp_u_bytes([76, 139, 29], nil) ++ xav_fp_u_rel32(al_wrap((St + 7)), GFma) ++ xav_fp_u_bytes([77, 133, 219, 117, 1, 195, 197, 245, 212, 194, 195], nil)),
            "GUARDED"
        ],
        ["highbyte", "rt_unit", rt, CHb1, "UNGUARDED"],
        ["highbyte2", "rt_unit", rt, CHb2, "UNGUARDED"]
    ],
    E1 = xav_fp_u_run_cases(Cases),
    case (E1 =:= "") of
        true -> xav_fp_u_run_cases(xav_fp_u_call_cases(St, GFma, Tgt, FmaRet));
        false -> E1
    end.

%% Run a list of `(tag nm kd raw want)` direct decoder unit cases; return "" on all-pass or first failure message.
% local
% -spec xav_fp_u_run_cases(list()) -> string().
xav_fp_u_run_cases(Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> "";
        false ->
            C = al_car(Cs),
            E = xav_fp_u_expect(al_nth(0, C), al_nth(1, C), al_nth(2, C), al_nth(3, C), al_nth(4, C)),
            case (E =:= "") of
                true -> xav_fp_u_run_cases(al_cdr(Cs));
                false -> E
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

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

