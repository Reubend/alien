% [Alien pure view (erlang) | 52 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_xao_ae_legacy_pfx_p/1, xa_xao_ae_modrm/3, xa_xao_ae_op1/3, xa_xao_ae_op2/2, xa_xao_ae_finish/6, xa_xao_ae_vex/4, xa_xao_ae_evex/4, xa_xao_ae_decode/3, xa_xao_ae_decode_pfx/7, xa_xao_ae_decode_0f/5, xa_xao_ae_decode_all/4, xa_xao_ae_find/4, xa_xao_ae_boundary_p/2, xa_xao_ae_field_ok_p/2, xa_xao_ae_direct_p/2, xa_xao_ae_sym_idx/5, xa_xao_ae_rels_to/4, xa_xao_ae_all_offs/3, xa_xao_ae_local_text_tgts/3, xa_xao_ae_def_offs/3, xa_xao_ae_off_not_boundary/2, xa_xao_ae_field_bad/2, xa_xao_ae_x64_layout/1, xa_xao_ae_x64_direct/4, xa_xao_ae_a64_direct/4, xa_xao_ae_provider_desc/2, xa_xao_ae_x64_layout_cached/3, xa_xao_ae_rel_diag_cached/5, xa_xao_ae_provider_diag_cached/4, xa_xao_ae_obj_at/2, xa_xao_abi_entry_check_at/2, xa_xao_ae_line_ok_p/3, xa_xao_ae_any_entry_p/1, xa_xao_ae_field/2, xa_xao_ae_fields_ok_p/2, xa_xao_ae_str1_p/1, xa_xao_ae_reps_p/1, xa_xao_ae_guards_p/1, xa_xao_ae_hex64_p/1, xa_xao_ae_hex_from_p/2, xa_xao_ae_hex/4, xa_xao_ae_no_obj/2, xa_xao_ae_alias/1, xa_xao_abi_entry_form_ok_p/1, xa_xao_abi_entry_check/1, xa_xao_abi_entry_owners_bin/5, xa_xao_abi_entry_owners/2, xa_xao_abi_entry_obj_rels/7, xa_xao_abi_entry_rels_loop/3, xa_xao_abi_entry_verify_links/2]).

%% True for an accepted legacy prefix byte (lock, rep, segment and operand size). The address-size prefix `67` is
%% rejected: no emitter uses it and it changes the length of `moffs` and ModRM forms, so accepting it could desync.
% -spec xa_xao_ae_legacy_pfx_p(integer()) -> boolean().
xa_xao_ae_legacy_pfx_p(B) ->
    ((B =:= 240) orelse
        (B =:= 242) orelse
        (B =:= 243) orelse
        (B =:= 46) orelse
        (B =:= 54) orelse
        (B =:= 62) orelse
        (B =:= 38) orelse
        (B =:= 100) orelse
        (B =:= 101) orelse
        (B =:= 102)).

%% Byte length of the ModRM operand (ModRM, SIB and displacement) at `p` of `t` bounded by `n`, as `(vec len dlen)`
%% with the displacement length, or nil when truncated.
% -spec xa_xao_ae_modrm(string(), integer(), integer()) -> any().
xa_xao_ae_modrm(Tx, P, N) ->
    case (P >= N) of
        true -> nil;
        false ->
            M = al_at(Tx, P),
            Md = (M bsr 6),
            Rm = (M band 7),
            Sib = ((not (Md =:= 3)) andalso (Rm =:= 4)),
            Base = case (al_truthy(Sib) andalso (al_wrap((P + 1)) < N)) of
                true -> (al_at(Tx, al_wrap((P + 1))) band 7);
                false -> -1
            end,
            Dl = case (Md =:= 3) of
                true -> 0;
                false -> case (Md =:= 1) of
                    true -> 1;
                    false -> case (Md =:= 2) of
                        true -> 4;
                        false -> case ((Md =:= 0) andalso (Rm =:= 5)) of
                            true -> 4;
                            false -> case ((Md =:= 0) andalso al_truthy(Sib) andalso (Base =:= 5)) of
                                true -> 4;
                                false -> 0
                            end
                        end
                    end
                end
            end,
            Ln = al_wrap((1 + al_wrap((case al_truthy(Sib) of
    true -> 1;
    false -> 0
end + Dl)))),
            case ((al_truthy(Sib) andalso (al_wrap((P + 1)) >= N)) orelse (al_wrap((P + Ln)) > N)) of
                true -> nil;
                false -> al_vec([Ln, Dl])
            end
    end.

%% Operand shape of one-byte opcode `b` as `(vec modrm-p imm-len)` given REX.W `w` and an operand-size prefix `o16`,
%% or nil for an opcode invalid in 64-bit mode. A negative immediate length `-k` marks `F6`/`F7`, whose `/0` and `/1`
%% (`test`) carry a `k`-byte immediate. REX.W overrides `66`, so a 16-bit immediate needs `66` without REX.W; a
%% `66`-prefixed `E8`/`E9` (a `rel16` form) is rejected outright.
% -spec xa_xao_ae_op1(integer(), boolean(), boolean()) -> any().
xa_xao_ae_op1(B, W, O16) ->
    Iz = case (al_truthy(O16) andalso (not al_truthy(W))) of
        true -> 2;
        false -> 4
    end,
    case (B < 64) of
        true -> Lo = (B band 7),
        case ((B =:= 6) orelse
            (B =:= 7) orelse
            (B =:= 14) orelse
            (B =:= 22) orelse
            (B =:= 23) orelse
            (B =:= 30) orelse
            (B =:= 31) orelse
            (B =:= 39) orelse
            (B =:= 47) orelse
            (B =:= 55) orelse
            (B =:= 63) orelse
            (B =:= 15)) of
            true -> nil;
            false -> case (Lo < 4) of
                true -> al_vec([true, 0]);
                false -> case (Lo =:= 4) of
                    true -> al_vec([nil, 1]);
                    false -> case (Lo =:= 5) of
                        true -> al_vec([nil, Iz]);
                        false -> nil
                    end
                end
            end
        end;
        false -> case (B < 80) of
            true -> nil;
            false -> case (B < 96) of
                true -> al_vec([nil, 0]);
                false -> case (B =:= 99) of
                    true -> al_vec([true, 0]);
                    false -> case (B =:= 104) of
                        true -> al_vec([nil, Iz]);
                        false -> case (B =:= 105) of
                            true -> al_vec([true, Iz]);
                            false -> case (B =:= 106) of
                                true -> al_vec([nil, 1]);
                                false -> case (B =:= 107) of
                                    true -> al_vec([true, 1]);
                                    false -> case ((B >= 108) andalso (B =< 111)) of
                                        true -> al_vec([nil, 0]);
                                        false -> case ((B >= 112) andalso (B =< 127)) of
                                            true -> al_vec([nil, 1]);
                                            false -> case ((B =:= 128) orelse (B =:= 131)) of
                                                true -> al_vec([true, 1]);
                                                false -> case (B =:= 129) of
                                                    true -> al_vec([true, Iz]);
                                                    false -> case ((B >= 132) andalso (B =< 143)) of
                                                        true -> al_vec([true, 0]);
                                                        false -> case ((B >= 144) andalso (B =< 153)) of
                                                            true -> al_vec([nil, 0]);
                                                            false -> case ((B >= 155) andalso (B =< 159)) of
                                                                true -> al_vec([nil, 0]);
                                                                false -> case ((B >= 160) andalso (B =< 163)) of
                                                                    true -> al_vec([nil, 8]);
                                                                    false -> case ((B >= 164) andalso (B =< 167)) of
                                                                        true -> al_vec([nil, 0]);
                                                                        false -> case (B =:= 168) of
                                                                            true -> al_vec([nil, 1]);
                                                                            false -> case (B =:= 169) of
                                                                                true -> al_vec([nil, Iz]);
                                                                                false -> case ((B >= 170) andalso (B =< 175)) of
                                                                                    true -> al_vec([nil, 0]);
                                                                                    false -> case ((B >= 176) andalso (B =< 183)) of
                                                                                        true -> al_vec([nil, 1]);
                                                                                        false -> case ((B >= 184) andalso (B =< 191)) of
                                                                                            true -> al_vec([
                                                                                                nil,
                                                                                                case al_truthy(W) of
                                                                                                    true -> 8;
                                                                                                    false -> Iz
                                                                                                end
                                                                                            ]);
                                                                                            false -> case ((B =:= 192) orelse (B =:= 193) orelse (B =:= 198)) of
                                                                                                true -> al_vec([true, 1]);
                                                                                                false -> case (B =:= 194) of
                                                                                                    true -> al_vec([nil, 2]);
                                                                                                    false -> case (B =:= 195) of
                                                                                                        true -> al_vec([nil, 0]);
                                                                                                        false -> case (B =:= 199) of
                                                                                                            true -> al_vec([true, Iz]);
                                                                                                            false -> case (B =:= 200) of
                                                                                                                true -> al_vec([nil, 3]);
                                                                                                                false -> case ((B =:= 201) orelse (B =:= 203) orelse (B =:= 204) orelse (B =:= 207)) of
                                                                                                                    true -> al_vec([nil, 0]);
                                                                                                                    false -> case (B =:= 202) of
                                                                                                                        true -> al_vec([nil, 2]);
                                                                                                                        false -> case (B =:= 205) of
                                                                                                                            true -> al_vec([nil, 1]);
                                                                                                                            false -> case ((B >= 208) andalso (B =< 211)) of
                                                                                                                                true -> al_vec([true, 0]);
                                                                                                                                false -> case (B =:= 215) of
                                                                                                                                    true -> al_vec([nil, 0]);
                                                                                                                                    false -> case ((B >= 216) andalso (B =< 223)) of
                                                                                                                                        true -> al_vec([true, 0]);
                                                                                                                                        false -> case ((B >= 224) andalso (B =< 231)) of
                                                                                                                                            true -> al_vec([nil, 1]);
                                                                                                                                            false -> case ((B =:= 232) orelse (B =:= 233)) of
                                                                                                                                                true -> case al_truthy(O16) of
                                                                                                                                                    true -> nil;
                                                                                                                                                    false -> al_vec([nil, 4])
                                                                                                                                                end;
                                                                                                                                                false -> case (B =:= 235) of
                                                                                                                                                    true -> al_vec([nil, 1]);
                                                                                                                                                    false -> case ((B >= 236) andalso (B =< 239)) of
                                                                                                                                                        true -> al_vec([nil, 0]);
                                                                                                                                                        false -> case ((B =:= 241) orelse (B =:= 244) orelse (B =:= 245)) of
                                                                                                                                                            true -> al_vec([nil, 0]);
                                                                                                                                                            false -> case (B =:= 246) of
                                                                                                                                                                true -> al_vec([true, -1]);
                                                                                                                                                                false -> case (B =:= 247) of
                                                                                                                                                                    true -> al_vec([true, al_wrap((0 - Iz))]);
                                                                                                                                                                    false -> case ((B >= 248) andalso (B =< 253)) of
                                                                                                                                                                        true -> al_vec([nil, 0]);
                                                                                                                                                                        false -> case ((B =:= 254) orelse (B =:= 255)) of
                                                                                                                                                                            true -> al_vec([true, 0]);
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
                    end
                end
            end
        end
    end.

%% Operand shape of two-byte opcode `0F b` (as xa-xao-ae-op1; 0F 38 / 0F 3A are handled by the caller), or nil for
%% an opcode outside the accepted set (system, invalid or unused encodings) or a `66`-prefixed `jcc rel16`.
% -spec xa_xao_ae_op2(integer(), boolean()) -> any().
xa_xao_ae_op2(B, O16) ->
    case (al_truthy(O16) andalso (B >= 128) andalso (B =< 143)) of
        true -> nil;
        false -> case ((B =:= 5) orelse (B =:= 11) orelse (B =:= 49) orelse (B =:= 162) orelse (B =:= 119)) of
            true -> al_vec([nil, 0]);
            false -> case (B =:= 1) of
                true -> al_vec([true, 0]);
                false -> case (B =:= 13) of
                    true -> al_vec([true, 0]);
                    false -> case ((B >= 16) andalso (B =< 31)) of
                        true -> al_vec([true, 0]);
                        false -> case ((B >= 40) andalso (B =< 47)) of
                            true -> al_vec([true, 0]);
                            false -> case ((B >= 64) andalso (B =< 79)) of
                                true -> al_vec([true, 0]);
                                false -> case ((B >= 80) andalso (B =< 111)) of
                                    true -> al_vec([true, 0]);
                                    false -> case ((B >= 112) andalso (B =< 115)) of
                                        true -> al_vec([true, 1]);
                                        false -> case ((B >= 116) andalso (B =< 118)) of
                                            true -> al_vec([true, 0]);
                                            false -> case ((B >= 124) andalso (B =< 127)) of
                                                true -> al_vec([true, 0]);
                                                false -> case ((B >= 128) andalso (B =< 143)) of
                                                    true -> al_vec([nil, 4]);
                                                    false -> case ((B >= 144) andalso (B =< 159)) of
                                                        true -> al_vec([true, 0]);
                                                        false -> case ((B =:= 163) orelse
                                                            (B =:= 165) orelse
                                                            (B =:= 171) orelse
                                                            (B =:= 173) orelse
                                                            (B =:= 174) orelse
                                                            (B =:= 175)) of
                                                            true -> al_vec([true, 0]);
                                                            false -> case ((B =:= 164) orelse
                                                                (B =:= 172) orelse
                                                                (B =:= 186) orelse
                                                                (B =:= 194) orelse
                                                                (B =:= 196) orelse
                                                                (B =:= 197) orelse
                                                                (B =:= 198)) of
                                                                true -> al_vec([true, 1]);
                                                                false -> case ((B =:= 176) orelse
                                                                    (B =:= 177) orelse
                                                                    (B =:= 179) orelse
                                                                    (B =:= 182) orelse
                                                                    (B =:= 183) orelse
                                                                    (B =:= 184)) of
                                                                    true -> al_vec([true, 0]);
                                                                    false -> case ((B >= 187) andalso (B =< 193)) of
                                                                        true -> al_vec([true, 0]);
                                                                        false -> case ((B =:= 195) orelse (B =:= 199)) of
                                                                            true -> al_vec([true, 0]);
                                                                            false -> case ((B >= 200) andalso (B =< 207)) of
                                                                                true -> al_vec([nil, 0]);
                                                                                false -> case ((B >= 208) andalso (B =< 254)) of
                                                                                    true -> al_vec([true, 0]);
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
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Decoded instruction (see the section comment) from the operand shape `sh` of the opcode whose last byte sits at
%% `q - 1` (`op` its class), the instruction starting at `s`; nil when truncated, past 15 bytes, or invalid (`FF /7`,
%% `FE /2..7`, `8F /1..7`, `C6`/`C7` with a nonzero reg).
% -spec xa_xao_ae_finish(string(), integer(), integer(), integer(), any(), integer()) -> any().
xa_xao_ae_finish(Tx, S, Q, N, Sh, Op) ->
    case (Sh =:= nil orelse Sh =:= []) of
        true -> nil;
        false ->
            Mr = case al_truthy(al_at(Sh, 0)) of
                true -> xa_xao_ae_modrm(Tx, Q, N);
                false -> nil
            end,
            Reg = case (al_truthy(al_at(Sh, 0)) andalso (Q < N)) of
                true -> ((al_at(Tx, Q) bsr 3) band 7);
                false -> 0
            end,
            Bad = case case al_truthy(al_at(Sh, 0)) of true -> (Mr =:= nil orelse Mr =:= []); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (((Op =:= 255) andalso (Reg =:= 7)) orelse
                        ((Op =:= 254) andalso (Reg > 1)) orelse
                        ((Op =:= 143) andalso (Reg > 0)) orelse
                        (((Op =:= 198) orelse (Op =:= 199)) andalso (Reg > 0)))
            end,
            Ml = case (Mr =:= nil orelse Mr =:= []) of
                true -> 0;
                false -> al_at(Mr, 0)
            end,
            Il0 = al_at(Sh, 1),
            Il = case (Il0 < 0) of
                true ->
                    case (Reg =< 1) of
                        true -> al_wrap((0 - Il0));
                        false -> 0
                    end;
                false -> Il0
            end,
            E = al_wrap((Q + al_wrap((Ml + Il)))),
            case (al_truthy(Bad) orelse (E > N) orelse (al_wrap((E - S)) > 15)) of
                true -> nil;
                false ->
                    al_vec([
                        S,
                        al_wrap((E - S)),
                        case ((Mr =:= nil orelse Mr =:= []) orelse (al_at(Mr, 1) =:= 0)) of
                            true -> -1;
                            false -> al_wrap((al_wrap((Q + Ml)) - al_at(Mr, 1)))
                        end,
                        case (Mr =:= nil orelse Mr =:= []) of
                            true -> 0;
                            false -> al_at(Mr, 1)
                        end,
                        case (Il =:= 0) of
                            true -> -1;
                            false -> al_wrap((Q + Ml))
                        end,
                        Il,
                        Op
                    ])
            end
    end.

%% Decoded VEX instruction at `s` whose VEX prefix byte (`C4` or `C5`) sits at `p`, or nil.
% -spec xa_xao_ae_vex(string(), integer(), integer(), integer()) -> any().
xa_xao_ae_vex(Tx, S, P, N) ->
    C4 = (al_at(Tx, P) =:= 196),
    Mp = case (not al_truthy(C4)) of
        true -> 1;
        false -> case (al_wrap((P + 1)) < N) of
            true -> (al_at(Tx, al_wrap((P + 1))) band 31);
            false -> -1
        end
    end,
    O = al_wrap((P + case al_truthy(C4) of
    true -> 3;
    false -> 2
end)),
    case ((Mp < 1) orelse (Mp > 3) orelse (O >= N)) of
        true -> nil;
        false ->
            B = al_at(Tx, O),
            Nomr = ((Mp =:= 1) andalso (B =:= 119)),
            Imm = ((Mp =:= 3) orelse
                ((Mp =:= 1) andalso
                    (((B >= 112) andalso (B =< 115)) orelse
                        (B =:= 194) orelse
                        (B =:= 196) orelse
                        (B =:= 197) orelse
                        (B =:= 198)))),
            xa_xao_ae_finish(
                Tx,
                S,
                al_wrap((O + 1)),
                N,
                al_vec([
                    (not al_truthy(Nomr)),
                    case al_truthy(Imm) of
                        true -> 1;
                        false -> 0
                    end
                ]),
                al_wrap((512 + B))
            )
    end.

%% Decoded EVEX (AVX-512) instruction at `s` whose `62` prefix byte sits at `p`: three payload bytes, an opcode in map
%% 1, 2 or 3 (`0F`, `0F38`, `0F3A`), a ModRM operand (a compressed `disp8*N` is still one byte), and an `imm8` for map 3
%% and the immediate forms of map 1 (map 2 has none); nil otherwise, so the unused `MAP5`/`MAP6` fail closed.
% -spec xa_xao_ae_evex(string(), integer(), integer(), integer()) -> any().
xa_xao_ae_evex(Tx, S, P, N) ->
    case (al_wrap((P + 4)) >= N) of
        true -> nil;
        false ->
            P0 = al_at(Tx, al_wrap((P + 1))),
            P1 = al_at(Tx, al_wrap((P + 2))),
            Mp = (P0 band 7),
            B = al_at(Tx, al_wrap((P + 4))),
            Imm = ((Mp =:= 3) orelse
                ((Mp =:= 1) andalso
                    (((B >= 112) andalso (B =< 115)) orelse
                        (B =:= 194) orelse
                        (B =:= 196) orelse
                        (B =:= 197) orelse
                        (B =:= 198)))),
            case ((not ((P0 band 12) =:= 0)) orelse
                ((P1 band 4) =:= 0) orelse
                (not ((Mp =:= 1) orelse (Mp =:= 2) orelse (Mp =:= 3)))) of
                true -> nil;
                false ->
                    xa_xao_ae_finish(
                        Tx,
                        S,
                        al_wrap((P + 5)),
                        N,
                        al_vec([
                            true,
                            case al_truthy(Imm) of
                                true -> 1;
                                false -> 0
                            end
                        ]),
                        al_wrap((1280 + B))
                    )
            end
    end.

%% Decoded instruction at offset `s` of text `t` (length `n`), or nil for an unknown, invalid or truncated encoding.
% -spec xa_xao_ae_decode(string(), integer(), integer()) -> any().
xa_xao_ae_decode(Tx, S, N) ->
    xa_xao_ae_decode_pfx(Tx, S, S, N, nil, nil, 0).

%% Prefix scan of xa-xao-ae-decode at `p` (`o16` operand-size prefix seen, `rex` the REX byte or nil, `k` prefixes).
% -spec xa_xao_ae_decode_pfx(string(), integer(), integer(), integer(), boolean(), any(), integer()) -> any().
xa_xao_ae_decode_pfx(Tx, S, P, N, O16, Rex, K) ->
    case ((P >= N) orelse (K > 14)) of
        true -> nil;
        false ->
            B = al_at(Tx, P),
            case ((Rex =:= nil orelse Rex =:= []) andalso al_truthy(xa_xao_ae_legacy_pfx_p(B))) of
                true -> xa_xao_ae_decode_pfx(
                    Tx,
                    S,
                    al_wrap((P + 1)),
                    N,
                    case O16 of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (B =:= 102) end,
                    nil,
                    al_wrap((K + 1))
                );
                false -> case ((Rex =:= nil orelse Rex =:= []) andalso (B >= 64) andalso (B =< 79)) of
                    true -> xa_xao_ae_decode_pfx(Tx, S, al_wrap((P + 1)), N, O16, B, al_wrap((K + 1)));
                    false -> case ((B =:= 196) orelse (B =:= 197)) of
                        true -> case ((not (Rex =:= nil orelse Rex =:= [])) orelse (K > 0)) of
                            true -> nil;
                            false -> xa_xao_ae_vex(Tx, S, P, N)
                        end;
                        false -> case (B =:= 98) of
                            true -> case ((not (Rex =:= nil orelse Rex =:= [])) orelse (K > 0)) of
                                true -> nil;
                                false -> xa_xao_ae_evex(Tx, S, P, N)
                            end;
                            false -> case (B =:= 15) of
                                true -> xa_xao_ae_decode_0f(Tx, S, al_wrap((P + 1)), N, O16);
                                false -> xa_xao_ae_finish(
                                    Tx,
                                    S,
                                    al_wrap((P + 1)),
                                    N,
                                    xa_xao_ae_op1(B, ((not (Rex =:= nil orelse Rex =:= [])) andalso ((Rex band 8) =:= 8)), O16),
                                    B
                                )
                            end
                        end
                    end
                end
            end
    end.

%% Two- and three-byte (`0F 38`, `0F 3A`) opcodes whose `0F` escape ends at `p` (`o16`: a `66` prefix was seen).
% -spec xa_xao_ae_decode_0f(string(), integer(), integer(), integer(), boolean()) -> any().
xa_xao_ae_decode_0f(Tx, S, P, N, O16) ->
    case (P >= N) of
        true -> nil;
        false ->
            B = al_at(Tx, P),
            case (B =:= 56) of
                true -> case (al_wrap((P + 1)) >= N) of
                    true -> nil;
                    false ->
                        xa_xao_ae_finish(
                            Tx,
                            S,
                            al_wrap((P + 2)),
                            N,
                            al_vec([true, 0]),
                            al_wrap((768 + al_at(Tx, al_wrap((P + 1)))))
                        )
                end;
                false -> case (B =:= 58) of
                    true -> case (al_wrap((P + 1)) >= N) of
                        true -> nil;
                        false ->
                            xa_xao_ae_finish(
                                Tx,
                                S,
                                al_wrap((P + 2)),
                                N,
                                al_vec([true, 1]),
                                al_wrap((1024 + al_at(Tx, al_wrap((P + 1)))))
                            )
                    end;
                    false -> xa_xao_ae_finish(Tx, S, al_wrap((P + 1)), N, xa_xao_ae_op2(B, O16), al_wrap((256 + B)))
                end
            end
    end.

%% Linear decode of `t` from offset `s` to exactly `n`: `(vec insts nil)` with the instructions in order (a vector), or
%% `(vec nil off)` with the offset of the first byte no valid instruction covers.
% -spec xa_xao_ae_decode_all(string(), integer(), integer(), list()) -> list().
xa_xao_ae_decode_all(Tx, S, N, Acc) ->
    case (S >= N) of
        true -> al_vec([al_apply(vec, lists:reverse(Acc)), nil]);
        false ->
            Ins = xa_xao_ae_decode(Tx, S, N),
            case (Ins =:= nil orelse Ins =:= []) of
                true -> al_vec([nil, S]);
                false -> xa_xao_ae_decode_all(Tx, al_wrap((S + al_at(Ins, 1))), N, al_cons(Ins, Acc))
            end
    end.

%% Index of the decoded instruction (of `iv`, sorted by start) containing byte offset `off`, else -1.
% -spec xa_xao_ae_find(list(), integer(), integer(), integer()) -> integer().
xa_xao_ae_find(Iv, Off, Lo, Hi) ->
    case (Lo > Hi) of
        true -> -1;
        false ->
            Mid = al_wrap(al_div(al_wrap((Lo + Hi)), 2)),
            Ins = al_at(Iv, Mid),
            S = al_at(Ins, 0),
            case (Off < S) of
                true -> xa_xao_ae_find(Iv, Off, Lo, al_wrap((Mid - 1)));
                false -> case (Off >= al_wrap((S + al_at(Ins, 1)))) of
                    true -> xa_xao_ae_find(Iv, Off, al_wrap((Mid + 1)), Hi);
                    false -> Mid
                end
            end
    end.

%% True when `off` is the start of a decoded instruction of `iv`.
% -spec xa_xao_ae_boundary_p(list(), integer()) -> boolean().
xa_xao_ae_boundary_p(Iv, Off) ->
    K = xa_xao_ae_find(Iv, Off, 0, al_wrap((al_len(Iv) - 1))),
    ((K >= 0) andalso (al_at(al_at(Iv, K), 0) =:= Off)).

%% True when the 4-byte field at `off` is exactly the displacement or the 32-bit immediate of one decoded instruction.
% -spec xa_xao_ae_field_ok_p(list(), integer()) -> boolean().
xa_xao_ae_field_ok_p(Iv, Off) ->
    K = xa_xao_ae_find(Iv, Off, 0, al_wrap((al_len(Iv) - 1))),
    case (K >= 0) of
        true ->
            begin
                Ins = al_at(Iv, K),
                (((al_at(Ins, 2) =:= Off) andalso (al_at(Ins, 3) =:= 4)) orelse
                    ((al_at(Ins, 4) =:= Off) andalso (al_at(Ins, 5) =:= 4)))
            end;
        false -> nil
    end.

%% True when the field at `off` is the `rel32` of a 5-byte unprefixed `E8` / `E9` that starts at `off - 1`.
% -spec xa_xao_ae_direct_p(list(), integer()) -> boolean().
xa_xao_ae_direct_p(Iv, Off) ->
    K = xa_xao_ae_find(Iv, Off, 0, al_wrap((al_len(Iv) - 1))),
    case (K >= 0) of
        true ->
            begin
                Ins = al_at(Iv, K),
                ((al_at(Ins, 0) =:= al_wrap((Off - 1))) andalso
                    (al_at(Ins, 1) =:= 5) andalso
                    ((al_at(Ins, 6) =:= 232) orelse (al_at(Ins, 6) =:= 233)))
            end;
        false -> nil
    end.

%% Index of `sym` in the packed external symbol table `bin` (`[u32 slen, bytes]*`) from position `pos`, else -1.
% -spec xa_xao_ae_sym_idx(string(), integer(), integer(), integer(), string()) -> integer().
xa_xao_ae_sym_idx(Bin, Pos, N, K, Sym) ->
    case (Pos >= N) of
        true -> -1;
        false ->
            {values, S, Npos} = xal_read_str_at(Bin, Pos),
            case (S =:= Sym) of
                true -> K;
                false -> xa_xao_ae_sym_idx(Bin, Npos, N, al_wrap((K + 1)), Sym)
            end
    end.

%% Offsets (raw packed offset words) of the `[u32 off, u32 target]` relocations of `rbin` (from `pos`) whose target
%% code is the external symbol index `k`.
% -spec xa_xao_ae_rels_to(string(), integer(), integer(), list()) -> list().
xa_xao_ae_rels_to(Rbin, Pos, K, Acc) ->
    case (al_wrap((Pos + 8)) > al_len(Rbin)) of
        true -> lists:reverse(Acc);
        false ->
            xa_xao_ae_rels_to(
                Rbin,
                al_wrap((Pos + 8)),
                K,
                case (bytes_u32_at(Rbin, al_wrap((Pos + 4))) =:= K) of
                    true -> al_cons(bytes_u32_at(Rbin, Pos), Acc);
                    false -> Acc
                end
            )
    end.

%% Every relocation field offset of the packed text relocation table `rbin` (x86-64: raw offsets).
% -spec xa_xao_ae_all_offs(string(), integer(), list()) -> list().
xa_xao_ae_all_offs(Rbin, Pos, Acc) ->
    case (al_wrap((Pos + 8)) > al_len(Rbin)) of
        true -> lists:reverse(Acc);
        false -> xa_xao_ae_all_offs(Rbin, al_wrap((Pos + 8)), al_cons(bytes_u32_at(Rbin, Pos), Acc))
    end.

%% Local `.text` targets (`bit31` set, section 0) of the relocations of `rbin` (text or cdata), as offsets.
% -spec xa_xao_ae_local_text_tgts(string(), integer(), list()) -> list().
xa_xao_ae_local_text_tgts(Rbin, Pos, Acc) ->
    case (al_wrap((Pos + 8)) > al_len(Rbin)) of
        true -> Acc;
        false ->
            Tc = bytes_u32_at(Rbin, al_wrap((Pos + 4))),
            xa_xao_ae_local_text_tgts(
                Rbin,
                al_wrap((Pos + 8)),
                case ((((Tc bsr 31) band 1) =:= 1) andalso (((Tc bsr 29) band 3) =:= 0)) of
                    true -> al_cons((Tc band 536870911), Acc);
                    false -> Acc
                end
            )
    end.

%% Offsets of the global definitions of the packed table `bin` (`[u32 off, u32 slen, sym]*`), returning `(vec ok offs)`
%% and failing closed (`ok = nil`) on truncated headers or overflowing `slen` instead of silently dropping entries.
% -spec xa_xao_ae_def_offs(string(), integer(), list()) -> list().
xa_xao_ae_def_offs(Bin, Pos, Acc) ->
    N = al_len(Bin),
    case (Pos =:= N) of
        true -> al_vec([true, Acc]);
        false -> case (al_wrap((Pos + 8)) > N) of
            true -> al_vec([nil, nil]);
            false -> Slen = bytes_u32_at(Bin, al_wrap((Pos + 4))),
            case ((Slen < 0) orelse (Slen > al_wrap((N - al_wrap((Pos + 8)))))) of
                true -> al_vec([nil, nil]);
                false -> xa_xao_ae_def_offs(Bin, al_wrap((al_wrap((Pos + 8)) + Slen)), al_cons(bytes_u32_at(Bin, Pos), Acc))
            end
        end
    end.

%% First offset of `offs` that is not a decoded instruction boundary of `iv`, else -1.
% -spec xa_xao_ae_off_not_boundary(list(), list()) -> integer().
xa_xao_ae_off_not_boundary(Iv, Offs) ->
    case (Offs =:= nil orelse Offs =:= []) of
        true -> -1;
        false -> case al_truthy(xa_xao_ae_boundary_p(Iv, al_car(Offs))) of
            true -> xa_xao_ae_off_not_boundary(Iv, al_cdr(Offs));
            false -> al_car(Offs)
        end
    end.

%% First relocation field offset of `offs` not lying on a decoded displacement or 32-bit immediate, else -1.
% -spec xa_xao_ae_field_bad(list(), list()) -> integer().
xa_xao_ae_field_bad(Iv, Offs) ->
    case (Offs =:= nil orelse Offs =:= []) of
        true -> -1;
        false -> case al_truthy(xa_xao_ae_field_ok_p(Iv, al_car(Offs))) of
            true -> xa_xao_ae_field_bad(Iv, al_cdr(Offs));
            false -> al_car(Offs)
        end
    end.

%% Diagnostic (or nil) of the x86-64 text layout of object `obj` (steps 1 to 3 of Section 7.4): one uninterrupted
%% linear decode of `[0, |text|)`, every text definition and local text target on a decoded boundary, and every
%% `text-rel32` field wholly inside one instruction's displacement or immediate. Also returns the decode: `(vec err iv)`.
% -spec xa_xao_ae_x64_layout(list()) -> list().
xa_xao_ae_x64_layout(Obj) ->
    Tx = al_at(Obj, 3),
    D = xa_xao_ae_decode_all(Tx, 0, al_len(Tx), nil),
    Oid = al_str(al_at(Obj, 0)),
    case al_null(al_at(D, 0)) of
        true ->
            al_vec([
                ("Link error: " ++ (Oid ++ (": .text does not decode as one linear instruction chain at offset " ++ al_str(al_at(D, 1))))),
                nil
            ]);
        false ->
            Iv = al_at(D, 0),
            Dr = xa_xao_ae_def_offs(
                al_at(Obj, 7),
                0,
                xa_xao_ae_local_text_tgts(al_at(Obj, 11), 0, xa_xao_ae_local_text_tgts(al_at(Obj, 12), 0, nil))
            ),
            DefsOk = al_at(Dr, 0),
            Nb = case al_truthy(DefsOk) of
                true -> xa_xao_ae_off_not_boundary(Iv, al_at(Dr, 1));
                false -> -1
            end,
            Fb = case (al_truthy(DefsOk) andalso (Nb < 0)) of
                true -> xa_xao_ae_field_bad(Iv, xa_xao_ae_all_offs(al_at(Obj, 11), 0, nil));
                false -> -1
            end,
            case (not al_truthy(DefsOk)) of
                true -> al_vec([("Link error: " ++ (Oid ++ ": malformed or truncated text_defs table")), Iv]);
                false -> case (Nb >= 0) of
                    true -> al_vec([
                        ("Link error: " ++ (Oid ++ (": text definition at " ++ (al_str(Nb) ++ " is not on a decoded instruction boundary")))),
                        Iv
                    ]);
                    false -> case (Fb >= 0) of
                        true -> al_vec([
                            ("Link error: " ++ (Oid ++ (": text relocation at " ++ (al_str(Fb) ++ " splits a decoded instruction")))),
                            Iv
                        ]);
                        false -> al_vec([nil, Iv])
                    end
                end
            end
    end.

%% Diagnostic (or nil) for the relocation fields `offs` of `obj` against a worker alias on x86-64 (step 4).
% -spec xa_xao_ae_x64_direct(list(), list(), string(), string()) -> any().
xa_xao_ae_x64_direct(Iv, Offs, Oid, Sym) ->
    case (Offs =:= nil orelse Offs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_xao_ae_direct_p(Iv, al_car(Offs))) of
            true -> xa_xao_ae_x64_direct(Iv, al_cdr(Offs), Oid, Sym);
            false -> ("Link error: relocation against guard-eliding worker alias " ++ (Sym ++ (" in " ++ (Oid ++ (" at " ++ (al_str(al_car(Offs)) ++ " is not the rel32 of a direct call or jump"))))))
        end
    end.

%% Diagnostic (or nil) for the packed AArch64 relocations `raws` of `obj` against a worker alias: kind `CALL26` (0) on
%% a `bl` word or `JUMP26` (1) on a `b` word, 4-aligned and inside `.text`; `ADR21`, `ABS64` and mismatches fail.
% -spec xa_xao_ae_a64_direct(string(), list(), string(), string()) -> any().
xa_xao_ae_a64_direct(Tx, Raws, Oid, Sym) ->
    case (Raws =:= nil orelse Raws =:= []) of
        true -> nil;
        false ->
            Raw = al_car(Raws),
            Kind = (Raw bsr 29),
            Off = (Raw band 536870911),
            W = case (((Off band 3) =:= 0) andalso (al_wrap((Off + 4)) =< al_len(Tx))) of
                true -> bytes_u32_at(Tx, Off);
                false -> -1
            end,
            Top = case (W < 0) of
                true -> -1;
                false -> (W band 4227858432)
            end,
            Ok = (((Kind =:= 0) andalso (Top =:= 2483027968)) orelse ((Kind =:= 1) andalso (Top =:= 335544320))),
            case al_truthy(Ok) of
                true -> xa_xao_ae_a64_direct(Tx, al_cdr(Raws), Oid, Sym);
                false -> ("Link error: AArch64 relocation against guard-eliding worker alias " ++ (Sym ++ (" in " ++ (Oid ++ " is not a CALL26 bl or JUMP26 b"))))
            end
    end.

%% Emitter descriptor (`abi-desc`) the provider object `prov` carries for worker alias `sym`, or nil. The object
%% format has no descriptor slot before W13-Z (B's `xa-air-dual-abi-desc` emits none), so every lookup fails closed.
% -spec xa_xao_ae_provider_desc(list(), string()) -> any().
xa_xao_ae_provider_desc(Prov, Sym) ->
    nil.

%% Cached x86-64 layout lookup for object `obj` (index `oi`), decoding `.text` at most once per object index.
% -spec xa_xao_ae_x64_layout_cached(integer(), list(), #{integer() => list()}) -> {list(), #{integer() => list()}}.
xa_xao_ae_x64_layout_cached(Oi, Obj, Lcache) ->
    case maps:is_key(Oi, Lcache) of
        true -> {values, maps:get(Oi, Lcache, nil), Lcache};
        false ->
            Lay = xa_xao_ae_x64_layout(Obj),
            {values, Lay, al_put(Lcache, Oi, Lay)}
    end.

%% Memoized diagnostic (or nil) plus updated layout cache for relocations against worker alias `sym` in `obj` (`oi`).
% -spec xa_xao_ae_rel_diag_cached(string(), integer(), list(), list(), #{integer() => list()}) -> {any(), #{integer() => list()}}.
xa_xao_ae_rel_diag_cached(Sym, Oi, Obj, Ctx, Lcache) ->
    K = xa_xao_ae_sym_idx(al_at(Obj, 13), 0, al_len(al_at(Obj, 13)), 0, Sym),
    Trels = case (K < 0) of
        true -> nil;
        false -> xa_xao_ae_rels_to(al_at(Obj, 11), 0, K, nil)
    end,
    Crels = case (K < 0) of
        true -> nil;
        false -> xa_xao_ae_rels_to(al_at(Obj, 12), 0, K, nil)
    end,
    Owner = maps:get(Sym, al_at(Ctx, 2), nil),
    Oid = al_str(al_at(Obj, 0)),
    IsA64 = al_at(Ctx, 1),
    case (is_list(Crels) andalso Crels =/= []) of
        true -> {values, ("Link error: data relocation against guard-eliding worker alias " ++ (Sym ++ (" in " ++ Oid))), Lcache};
        false -> case (Owner =:= nil orelse Owner =:= []) of
            true -> {values, ("Link error: guard-eliding worker alias " ++ (Sym ++ " has no defining object")), Lcache};
            false -> case (Owner =:= Oi) of
                true -> {values, ("Link error: object " ++ (Oid ++ (" references its own worker alias " ++ Sym))), Lcache};
                false -> case al_truthy(IsA64) of
                    true -> Derr = xa_xao_ae_a64_direct(al_at(Obj, 3), Trels, Oid, Sym),
                    case al_truthy(Derr) of
                        true -> {values, Derr, Lcache};
                        false -> xa_xao_ae_provider_diag_cached(Sym, Owner, Ctx, Lcache)
                    end;
                    false -> {values, Lay, Lc1} = xa_xao_ae_x64_layout_cached(Oi, Obj, Lcache),
                    Derr_1 = case al_at(Lay, 0) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_xao_ae_x64_direct(al_at(Lay, 1), Trels, Oid, Sym)
                    end,
                    case al_truthy(Derr_1) of
                        true -> {values, Derr_1, Lc1};
                        false -> xa_xao_ae_provider_diag_cached(Sym, Owner, Ctx, Lc1)
                    end
                end
            end
        end
    end.

%% Memoized diagnostic (or nil) plus updated layout cache for the provider object `owner` of worker alias `sym`.
% -spec xa_xao_ae_provider_diag_cached(string(), integer(), list(), #{integer() => list()}) -> {any(), #{integer() => list()}}.
xa_xao_ae_provider_diag_cached(Sym, Owner, Ctx, Lcache) ->
    Prov = xa_xao_ae_obj_at(al_at(Ctx, 0), Owner),
    case (Prov =:= nil orelse Prov =:= []) of
        true -> {values, ("Link error: provider of guard-eliding worker alias " ++ (Sym ++ " is not linked")), Lcache};
        false -> case (not al_truthy(al_at(Ctx, 1))) of
            true -> {values, Lay, Lc1} = xa_xao_ae_x64_layout_cached(Owner, Prov, Lcache),
            case is_list(al_at(Lay, 0)) of
                true -> {values, al_at(Lay, 0), Lc1};
                false -> case al_null(xa_xao_ae_provider_desc(Prov, Sym)) of
                    true -> {values, ("Link error: stale abi-entry for " ++ (Sym ++ ("; rebuild " ++ (al_str(al_at(Prov, 0)) ++ " importers (provider has no abi-desc)")))), Lc1};
                    false -> {values, nil, Lc1}
                end
            end;
            false -> case al_null(xa_xao_ae_provider_desc(Prov, Sym)) of
                true -> {values, ("Link error: stale abi-entry for " ++ (Sym ++ ("; rebuild " ++ (al_str(al_at(Prov, 0)) ++ " importers (provider has no abi-desc)")))), Lcache};
                false -> {values, nil, Lcache}
            end
        end
    end.

%% Linked object with index `oi` among `iobjs`, else nil.
% -spec xa_xao_ae_obj_at(list(xal_idxobjpair()), integer()) -> any().
xa_xao_ae_obj_at(Iobjs, Oi) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Iobjs)) =:= Oi) of
            true -> al_cdr(al_car(Iobjs));
            false -> xa_xao_ae_obj_at(al_cdr(Iobjs), Oi)
        end
    end.

%% True when every `M` line of the XIF1 interface `text` from position `pos` that holds an `abi-entry` form (head in
%% any case, any spacing) is exactly one well-formed current record (xa-xao-abi-entry-form-ok-p); other lines are left
%% to the interface parser.
% -spec xa_xao_abi_entry_check_at(string(), integer()) -> boolean().
xa_xao_abi_entry_check_at(Text, Pos) ->
    case (Pos >= al_len(Text)) of
        true -> true;
        false ->
            Le0 = string_find(Text, "\n", Pos),
            Le = case (Le0 < 0) of
                true -> al_len(Text);
                false -> Le0
            end,
            case al_truthy(xa_xao_ae_line_ok_p(Text, Pos, Le)) of
                true ->
                    xa_xao_abi_entry_check_at(Text, al_wrap((Le + 1)));
                false -> nil
            end
    end.

%% True unless line `[s, e)` of an interface is an `M` line naming an `abi-entry` that is not one valid record.
% -spec xa_xao_ae_line_ok_p(string(), integer(), integer()) -> boolean().
xa_xao_ae_line_ok_p(Text, S, E) ->
    MP = case (al_wrap((E - S)) > 2) of true -> string_eq_at(Text, S, "M "); false -> nil end,
    Body = case al_truthy(MP) of
        true -> xal_xif_unesc_line(Text, al_wrap((S + 2)), E);
        false -> nil
    end,
    R = case is_list(Body) of
        true -> al_try_parse_lisp(Body);
        false -> nil
    end,
    Fs = case ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok)) of
        true -> al_at(R, 1);
        false -> nil
    end,
    case (not al_truthy(xa_xao_ae_any_entry_p(Fs))) of
        true -> true;
        false -> case al_pairp(al_cdr(Fs)) of
            true -> nil;
            false -> xa_xao_abi_entry_form_ok_p(al_car(Fs))
        end
    end.

%% True when a form of `fs` is a list whose head symbol is `abi-entry` in any case.
% -spec xa_xao_ae_any_entry_p(any()) -> boolean().
xa_xao_ae_any_entry_p(Fs) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            is_atom(al_car(al_car(Fs))) andalso
            (string:lowercase(al_str(al_car(al_car(Fs)))) =:= "abi-entry")) of
            true -> true;
            false -> xa_xao_ae_any_entry_p(al_cdr(Fs))
        end
    end.

%% Field `(k ...)` (head compared in lower case) of the record field list `fs`, else nil.
% -spec xa_xao_ae_field(any(), string()) -> any().
xa_xao_ae_field(Fs, K) ->
    case (not (is_list(Fs) andalso Fs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            is_atom(al_car(al_car(Fs))) andalso
            (string:lowercase(al_str(al_car(al_car(Fs)))) =:= K)) of
            true -> al_car(Fs);
            false -> xa_xao_ae_field(al_cdr(Fs), K)
        end
    end.

%% True when every field of `fs` is a proper list with one of the nine record heads and no head repeats.
% -spec xa_xao_ae_fields_ok_p(any(), any()) -> boolean().
xa_xao_ae_fields_ok_p(Fs, Seen) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> (al_len(Seen) =:= 9);
        false -> case (not ((is_list(Fs) andalso Fs =/= []) andalso
            al_pairp(al_car(Fs)) andalso
            al_truthy(xal_xif_proper_list_p(al_car(Fs))) andalso
            is_atom(al_car(al_car(Fs))))) of
            true -> nil;
            false -> H = string:lowercase(al_str(al_car(al_car(Fs)))),
            case (not maps:is_key(H, Seen)) of
                true ->
                    case ((H =:= "abi") orelse
                        (H =:= "provider") orelse
                        (H =:= "target") orelse
                        (H =:= "opts") orelse
                        (H =:= "obj") orelse
                        (H =:= "worker-kind") orelse
                        (H =:= "params") orelse
                        (H =:= "rets") orelse
                        (H =:= "dropped-guards")) of
                        true ->
                            xa_xao_ae_fields_ok_p(al_cdr(Fs), al_put(Seen, H, true));
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% True when field `f` is `(k "<non-empty string>")`.
% -spec xa_xao_ae_str1_p(any()) -> boolean().
xa_xao_ae_str1_p(F) ->
    ((is_list(F) andalso F =/= []) andalso
        al_pairp(al_cdr(F)) andalso
        al_null(al_cdr(al_cdr(F))) andalso
        is_list(al_nth(1, F)) andalso
        (al_len(al_nth(1, F)) > 0)).

%% True when every element of `xs` is a rep symbol `val`, `i64` or `f64`.
% -spec xa_xao_ae_reps_p(any()) -> boolean().
xa_xao_ae_reps_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not ((is_list(Xs) andalso Xs =/= []) andalso is_atom(al_car(Xs)))) of
            true -> nil;
            false -> case al_truthy(begin
                R = al_str(al_car(Xs)),
                ((R =:= "val") orelse (R =:= "i64") orelse (R =:= "f64"))
            end) of
                true -> xa_xao_ae_reps_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% True when every element of `xs` is a dropped guard `(I FACT)` with a fixnum `I >= 0`.
% -spec xa_xao_ae_guards_p(any()) -> boolean().
xa_xao_ae_guards_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not ((is_list(Xs) andalso Xs =/= []) andalso
            al_pairp(al_car(Xs)) andalso
            al_pairp(al_cdr(al_car(Xs))) andalso
            al_null(al_cdr(al_cdr(al_car(Xs)))))) of
            true -> nil;
            false -> case (is_number(al_car(al_car(Xs))) andalso
                (not is_float(al_car(al_car(Xs)))) andalso
                (al_car(al_car(Xs)) >= 0)) of
                true -> xa_xao_ae_guards_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% True when `s` is 64 lowercase hex digits.
% -spec xa_xao_ae_hex64_p(any()) -> boolean().
xa_xao_ae_hex64_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) =:= 64) of true -> xa_xao_ae_hex_from_p(S, 0); false -> nil end;
        false -> nil
    end.

%% True when bytes `i..` of `s` are lowercase hex digits.
% -spec xa_xao_ae_hex_from_p(string(), integer()) -> boolean().
xa_xao_ae_hex_from_p(S, I) ->
    case (I >= al_len(S)) of
        true -> true;
        false -> case al_truthy(begin
            C = al_at(S, I),
            (((C >= 48) andalso (C =< 57)) orelse ((C >= 97) andalso (C =< 102)))
        end) of
            true -> xa_xao_ae_hex_from_p(S, al_wrap((I + 1)));
            false -> nil
        end
    end.

%% Lowercase hex text of bytes `[i, n)` of the byte string `b`.
% -spec xa_xao_ae_hex(string(), integer(), integer(), list()) -> string().
xa_xao_ae_hex(B, I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xa_xao_ae_hex(
                B,
                al_wrap((I + 1)),
                N,
                [al_sub("0123456789abcdef", (al_at(B, I) band 15), al_wrap(((al_at(B, I) band 15) + 1))) | al_cons(al_sub("0123456789abcdef", (al_at(B, I) bsr 4), al_wrap(((al_at(B, I) bsr 4) + 1))), Acc)]
            )
    end.

%% Record fields `fs` without the `obj` field, in order.
% -spec xa_xao_ae_no_obj(any(), list()) -> list().
xa_xao_ae_no_obj(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Fs)) andalso (string:lowercase(al_str(al_car(al_car(Fs)))) =:= "obj")) of
            true -> xa_xao_ae_no_obj(al_cdr(Fs), Acc);
            false -> xa_xao_ae_no_obj(al_cdr(Fs), al_cons(al_car(Fs), Acc))
        end
    end.

%% Alias `__air_w_<h16>_<name>` recomputed from record `f` with the builtin `sha256` over the same canonical text the
%% compiler hashes (xa-xif-abi-entry-h16: the record without its worker symbol and `obj`, provider identity included).
% -spec xa_xao_ae_alias(any()) -> string().
xa_xao_ae_alias(F) ->
    D = sha256(format_sexp(['abi-entry' | al_cons(al_nth(1, F), xa_xao_ae_no_obj(al_cdr(al_cdr(al_cdr(F))), nil))])),
    ("__air_w_" ++ (xa_xao_ae_hex(D, 0, 8, nil) ++ ("_" ++ al_nth(1, F)))).

%% Count `(ngpr . nfp)` representations in rep list `rs`.
% local
% -spec xa_xao_ae_cnt_reps(any(), integer(), integer()) -> xal_intpair().
xa_xao_ae_cnt_reps(Rs, Ng, Nf) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> al_cons(Ng, Nf);
        false -> case (al_str(al_car(Rs)) =:= "f64") of
            true -> xa_xao_ae_cnt_reps(al_cdr(Rs), Ng, al_wrap((Nf + 1)));
            false -> xa_xao_ae_cnt_reps(al_cdr(Rs), al_wrap((Ng + 1)), Nf)
        end
    end.

%% True when `(k, tgt, ps, rs)` satisfies target-aware worker-kind representation consistency.
% local
% -spec xa_xao_ae_worker_kind_ok_p(string(), string(), any(), any()) -> boolean().
xa_xao_ae_worker_kind_ok_p(K, Tgt, Ps, Rs) ->
    Nrs = al_len(Rs),
    Nps = al_len(Ps),
    Rc = xa_xao_ae_cnt_reps(Rs, 0, 0),
    Ng = al_car(Rc),
    Nf = al_cdr(Rc),
    Win64 = ((string_find(Tgt, "windows", 0) >= 0) orelse (Tgt =:= "win64")),
    X64 = case Win64 of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((string_find(Tgt, "x86_64", 0) >= 0) orelse (string_find(Tgt, "x86-64", 0) >= 0))
    end,
    MvOk = ((Nrs >= 2) andalso
        (Nrs =< 8) andalso
        ((not al_truthy(X64)) orelse (Ng =< 4)) andalso
        ((not al_truthy(Win64)) orelse (Nf =< 6))),
    V2Ok = ((not al_truthy(Win64)) andalso (Nps =< 32) andalso (al_cdr(xa_xao_ae_cnt_reps(Ps, 0, 0)) > 0)),
    case ((K =:= "raw-f64") orelse (K =:= "raw-f64+unchecked")) of
        true -> ((Nrs =:= 1) andalso ((al_cdr(xa_xao_ae_cnt_reps(Ps, 0, 0)) > 0) orelse (Nf > 0)));
        false -> case (K =:= "unchecked") of
            true -> (Nrs =:= 1);
            false -> case ((K =:= "raw-f64-v2") orelse (K =:= "raw-f64-v2+unchecked")) of
                true -> case (Nrs =:= 1) of true -> V2Ok; false -> nil end;
                false -> case ((K =:= "raw-mv") orelse (K =:= "raw-mv+unchecked")) of
                    true -> MvOk;
                    false -> case ((K =:= "raw-f64-v2+raw-mv") orelse (K =:= "raw-f64-v2+raw-mv+unchecked")) of
                        true -> case al_truthy(MvOk) of true -> V2Ok; false -> nil end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% True for a well-formed current `(abi-entry "<name>" "<worker-sym>" FIELD ...)` record: the full schema (each of the
%% nine fields exactly once, ABI 1, non-empty provider, target and opts, a 64-hex `obj`, a known worker kind matching
%% its target and rep lists, dropped guards) and a worker symbol equal to the recomputed alias.
% -spec xa_xao_abi_entry_form_ok_p(any()) -> boolean().
xa_xao_abi_entry_form_ok_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case al_truthy(xal_xif_proper_list_p(F)) of
                true ->
                    case al_pairp(al_cdr(F)) of
                        true ->
                            case al_pairp(al_cdr(al_cdr(F))) of
                                true ->
                                    case is_list(al_nth(1, F)) of
                                        true ->
                                            case is_list(al_nth(2, F)) of
                                                true ->
                                                    case (al_len(al_nth(1, F)) > 0) of
                                                        true ->
                                                            begin
                                                                Fs = al_cdr(al_cdr(al_cdr(F))),
                                                                Ab = xa_xao_ae_field(Fs, "abi"),
                                                                Ob = xa_xao_ae_field(Fs, "obj"),
                                                                Tg = xa_xao_ae_field(Fs, "target"),
                                                                Wk = xa_xao_ae_field(Fs, "worker-kind"),
                                                                Pf = xa_xao_ae_field(Fs, "params"),
                                                                Rf = xa_xao_ae_field(Fs, "rets"),
                                                                Ps = case (is_list(Pf) andalso Pf =/= []) of
                                                                    true -> al_cdr(Pf);
                                                                    false -> nil
                                                                end,
                                                                Rs = case (is_list(Rf) andalso Rf =/= []) of
                                                                    true -> al_cdr(Rf);
                                                                    false -> nil
                                                                end,
                                                                K = case ((is_list(Wk) andalso Wk =/= []) andalso al_pairp(al_cdr(Wk)) andalso is_atom(al_nth(1, Wk))) of
                                                                    true -> al_str(al_nth(1, Wk));
                                                                    false -> ""
                                                                end,
                                                                case al_truthy(xa_xao_ae_fields_ok_p(Fs, #{})) of
                                                                    true ->
                                                                        case (is_list(Ab) andalso Ab =/= []) of
                                                                            true ->
                                                                                case al_pairp(al_cdr(Ab)) of
                                                                                    true ->
                                                                                        case (al_nth(1, Ab) =:= 1) of
                                                                                            true ->
                                                                                                case al_null(al_cdr(al_cdr(Ab))) of
                                                                                                    true ->
                                                                                                        case al_truthy(xa_xao_ae_str1_p(xa_xao_ae_field(Fs, "provider"))) of
                                                                                                            true ->
                                                                                                                case al_truthy(xa_xao_ae_str1_p(Tg)) of
                                                                                                                    true ->
                                                                                                                        case al_truthy(xa_xao_ae_str1_p(xa_xao_ae_field(Fs, "opts"))) of
                                                                                                                            true ->
                                                                                                                                case al_truthy(xa_xao_ae_str1_p(Ob)) of
                                                                                                                                    true ->
                                                                                                                                        case al_truthy(xa_xao_ae_hex64_p(al_nth(1, Ob))) of
                                                                                                                                            true ->
                                                                                                                                                case al_truthy(xa_xao_ae_reps_p(Ps)) of
                                                                                                                                                    true ->
                                                                                                                                                        case al_truthy(xa_xao_ae_reps_p(Rs)) of
                                                                                                                                                            true ->
                                                                                                                                                                case al_null(al_cdr(al_cdr(Wk))) of
                                                                                                                                                                    true ->
                                                                                                                                                                        case al_truthy(xa_xao_ae_worker_kind_ok_p(K, al_nth(1, Tg), Ps, Rs)) of
                                                                                                                                                                            true ->
                                                                                                                                                                                case al_truthy(xa_xao_ae_guards_p(al_cdr(xa_xao_ae_field(Fs, "dropped-guards")))) of
                                                                                                                                                                                    true ->
                                                                                                                                                                                        (al_nth(2, F) =:= xa_xao_ae_alias(F));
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
    end.

%% Vet the `abi-entry` records of one XIF1 interface text before it is parsed.
% -spec xa_xao_abi_entry_check(string()) -> boolean().
xa_xao_abi_entry_check(Text) ->
    xa_xao_abi_entry_check_at(Text, 0).

%% `(vec owners err)` after recording every `__air_w_*` definition of the packed `[u32 off, u32 slen, sym]*` table
%% `bin` of object `oi` in `owners`; `err` names any duplicate definition (same or foreign object), else nil.
% -spec xa_xao_abi_entry_owners_bin(string(), integer(), integer(), integer(), xal_intmap()) -> list().
xa_xao_abi_entry_owners_bin(Bin, Pos, N, Oi, Owners) ->
    case (Pos >= N) of
        true -> al_vec([Owners, nil]);
        false ->
            Slen = xal_read_u32_at(Bin, al_wrap((Pos + 4))),
            S0 = al_wrap((Pos + 8)),
            Sym = xal_read_slice_at(Bin, S0, Slen, "def sym"),
            WP = string_eq_at(Sym, 0, "__air_w_"),
            Prev = case al_truthy(WP) of
                true -> maps:get(Sym, Owners, nil);
                false -> nil
            end,
            case (not al_truthy(WP)) of
                true -> xa_xao_abi_entry_owners_bin(Bin, al_wrap((S0 + Slen)), N, Oi, Owners);
                false -> case (not (Prev =:= nil orelse Prev =:= [])) of
                    true -> al_vec([
                        Owners,
                        ("Link error: guard-eliding worker alias " ++ Sym ++ " is defined twice or by a foreign object")
                    ]);
                    false -> xa_xao_abi_entry_owners_bin(Bin, al_wrap((S0 + Slen)), N, Oi, al_put(Owners, Sym, Oi))
                end
            end
    end.

%% `(vec owners err)` over the global text and deferred closure definition tables of every non-runtime object of
%% `iobjs`, pinning each worker alias to its one defining object (including objects lacking a local prefix).
% -spec xa_xao_abi_entry_owners(list(xal_idxobjpair()), xal_intmap()) -> list().
xa_xao_abi_entry_owners(Iobjs, Owners) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> al_vec([Owners, nil]);
        false ->
            Oi = al_car(al_car(Iobjs)),
            Obj = al_cdr(al_car(Iobjs)),
            case al_truthy(al_at(Obj, 2)) of
                true -> xa_xao_abi_entry_owners(al_cdr(Iobjs), Owners);
                false ->
                    R1 = xa_xao_abi_entry_owners_bin(al_at(Obj, 7), 0, al_len(al_at(Obj, 7)), Oi, Owners),
                    R2 = case al_truthy(al_at(R1, 1)) of
                        true -> R1;
                        false -> xa_xao_abi_entry_owners_bin(al_at(Obj, 15), 0, al_len(al_at(Obj, 15)), Oi, al_at(R1, 0))
                    end,
                    case al_truthy(al_at(R2, 1)) of
                        true -> R2;
                        false -> xa_xao_abi_entry_owners(al_cdr(Iobjs), al_at(R2, 0))
                    end
            end
    end.

%% First diagnostic (plus updated layout cache) for a relocation of object `obj` (`oi`) against a worker alias.
% -spec xa_xao_abi_entry_obj_rels(string(), integer(), integer(), integer(), list(), list(), #{integer() => list()}) -> {any(), #{integer() => list()}}.
xa_xao_abi_entry_obj_rels(Rbin, Pos, N, Oi, Obj, Ctx, Lcache) ->
    case (Pos >= N) of
        true -> {values, nil, Lcache};
        false ->
            {values, Sym, Npos} = xal_read_str_at(Rbin, Pos),
            case al_truthy(string_eq_at(Sym, 0, "__air_w_")) of
                true ->
                    {values, Err, Lc1} = xa_xao_ae_rel_diag_cached(Sym, Oi, Obj, Ctx, Lcache),
                    case al_truthy(Err) of
                        true -> {values, Err, Lc1};
                        false -> xa_xao_abi_entry_obj_rels(Rbin, Npos, N, Oi, Obj, Ctx, Lc1)
                    end;
                false -> xa_xao_abi_entry_obj_rels(Rbin, Npos, N, Oi, Obj, Ctx, Lcache)
            end
    end.

%% First relocation diagnostic over the final packed relocation tables of the objects `xs` (fresh or decoded), or nil.
% -spec xa_xao_abi_entry_rels_loop(list(xal_idxobjpair()), list(), #{integer() => list()}) -> any().
xa_xao_abi_entry_rels_loop(Xs, Ctx, Lcache) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Oi = al_car(al_car(Xs)),
            Obj = al_cdr(al_car(Xs)),
            {values, Err, Lc1} = xa_xao_abi_entry_obj_rels(al_at(Obj, 13), 0, al_len(al_at(Obj, 13)), Oi, Obj, Ctx, Lcache),
            case al_truthy(Err) of
                true -> Err;
                false -> xa_xao_abi_entry_rels_loop(al_cdr(Xs), Ctx, Lc1)
            end
    end.

%% Full `abi-entry` link check over every linked object `iobjs` for the target `is-a64`: pin each worker alias to one
%% defining object, then check every relocation against one; returns the first diagnostic or nil.
% -spec xa_xao_abi_entry_verify_links(list(xal_idxobjpair()), boolean()) -> any().
xa_xao_abi_entry_verify_links(Iobjs, IsA64) ->
    Ow = xa_xao_abi_entry_owners(Iobjs, #{}),
    case al_truthy(al_at(Ow, 1)) of
        true -> al_at(Ow, 1);
        false -> xa_xao_abi_entry_rels_loop(Iobjs, al_vec([Iobjs, IsA64, al_at(Ow, 0)]), #{})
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

al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);
al_try_parse_lisp(_) -> erlang:error(badarg).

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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

