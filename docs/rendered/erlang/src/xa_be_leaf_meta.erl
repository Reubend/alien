% [Alien pure view (erlang) | 46 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_leaf_gm_nops/1, xa_be_leaf_gm_unpack/2, xa_be_leaf_gm_unpack1/3, xa_be_leaf_gm_up/2, xa_be_leaf_gm_zeros_p/3, xa_be_leaf_gm_x64_fill_p/3, xa_be_leaf_gm_w/2, xa_be_leaf_gm_nopw_p/3, xa_be_leaf_gm_a64_fill_p/3, xa_be_leaf_gm_bounds/5, xa_be_leaf_gm_end/4, xa_be_leaf_gm_first_fill/4, xa_be_leaf_gm_goff/2, xa_be_leaf_gm_tier/3, xa_be_leaf_gm_body/2, xa_be_leaf_gm_record/6, xa_be_leaf_gm_records/7, xa_be_leaf_gm_sort/1, xa_be_leaf_gm_sort_loop/2, xa_be_leaf_gm_ins/3, xa_be_leaf_gm_exports/3, xa_be_leaf_gm_minus/3, xa_be_leaf_gm_in_p/2, xa_be_leaf_gm_encode/1, xa_be_leaf_gm_enc_recs/3, xa_be_leaf_gm_enc_strs/2, xa_be_leaf_gm_cstr/3, xa_be_leaf_gm_nul/3, xa_be_leaf_gm_decode/1, xa_be_leaf_gm_dec_recs/6, xa_be_leaf_gm_f/3, xa_be_leaf_gm_shape_ok_p/3, xa_be_leaf_gm_payload/4, xa_obj_b_leaf_unw/1, xa_be_leaf_gm_set/3, xa_be_leaf_gm_nils/2, xa_obj_leaf_twin_td/2, xa_obj_leaf_short_catch_p/1, xa_obj_leaf_twin_mode/1, xa_obj_leaf_apple_emit/2, xa_obj_leaf_twin_bytes_p/1, xa_obj_leaf_manifest/1, xa_obj_leaf_mf_q/1, xa_obj_leaf_mf_syms/2, xa_obj_leaf_mf_strs/2, xa_obj_leaf_mf_rels/2]).

%% Bytes of the x86-64 `xa-push-nops-raw` fill of length n as a string (packed entries: count in bits 56..63, bytes
%% little-endian below).
xa_be_leaf_gm_nops(N) ->
    xa_dwc_bytes(xa_be_leaf_gm_unpack(lists:reverse(xa_push_nops_raw(N, nil)), nil)).

%% Reversed byte list of packed fill entries pks pushed onto acc.
xa_be_leaf_gm_unpack(Pks, Acc) ->
    case (Pks =:= nil orelse Pks =:= []) of
        true -> Acc;
        false ->
            xa_be_leaf_gm_unpack(
                al_cdr(Pks),
                xa_be_leaf_gm_unpack1((al_car(Pks) band 72057594037927935), (al_car(Pks) bsr 56), Acc)
            )
    end.

%% Push the low cnt bytes of v (little-endian) onto reversed acc.
xa_be_leaf_gm_unpack1(V, Cnt, Acc) ->
    case (Cnt =< 0) of
        true -> Acc;
        false -> xa_be_leaf_gm_unpack1((V bsr 8), al_wrap((Cnt - 1)), al_cons((V band 255), Acc))
    end.

%% Round p up to a multiple of a.
xa_be_leaf_gm_up(P, A) ->
    al_wrap((al_div(al_wrap((P + al_wrap((A - 1)))), A) * A)).

%% True when bytes [p, b) of text are all zero.
xa_be_leaf_gm_zeros_p(Text, P, B) ->
    case (P >= B) of
        true -> true;
        false -> case (al_at(Text, P) =:= 0) of
            true -> xa_be_leaf_gm_zeros_p(Text, al_wrap((P + 1)), B);
            false -> nil
        end
    end.

%% True when bytes [p, b) of text are exactly an x86-64 alignment fill for position p: `align16` / `align32` NOPs, or
%% `align8` zero bytes. A zero-length gap is fill.
xa_be_leaf_gm_x64_fill_p(Text, P, B) ->
    case (P =:= B) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (((xa_be_leaf_gm_up(P, 16) =:= B) orelse (xa_be_leaf_gm_up(P, 32) =:= B)) andalso
                (al_sub(Text, P, B) =:= xa_be_leaf_gm_nops(al_wrap((B - P))))) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (xa_be_leaf_gm_up(P, 8) =:= B) of
                        true ->
                            xa_be_leaf_gm_zeros_p(Text, P, B);
                        false -> nil
                    end
            end
    end.

%% Little-endian u32 of text at p.
xa_be_leaf_gm_w(Text, P) ->
    xa_be_leaf_md_rd(Text, P, 4).

%% True when words [p, b) are all `nop` (0xd503201f).
xa_be_leaf_gm_nopw_p(Text, P, B) ->
    case (P >= B) of
        true -> true;
        false -> case (xa_be_leaf_gm_w(Text, P) =:= 3573751839) of
            true -> xa_be_leaf_gm_nopw_p(Text, al_wrap((P + 4)), B);
            false -> nil
        end
    end.

%% True when words [p, b) are exactly an AArch64 alignment fill for position p: `align32` `nop` words, or
%% `align8` / `align16` zero words. A zero-length gap is fill.
xa_be_leaf_gm_a64_fill_p(Text, P, B) ->
    case (P =:= B) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case (xa_be_leaf_gm_up(P, 32) =:= B) of
                true ->
                    xa_be_leaf_gm_nopw_p(Text, P, B);
                false -> nil
            end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case ((xa_be_leaf_gm_up(P, 8) =:= B) orelse (xa_be_leaf_gm_up(P, 16) =:= B)) of
                        true ->
                            xa_be_leaf_gm_zeros_p(Text, P, B);
                        false -> nil
                    end
            end
    end.

%% Instruction boundaries of text from start up to b (ascending, start first), or nil unless the decode lands
%% exactly on b. x86-64 uses the table-driven length decoder; AArch64 is one 4-byte word per instruction.
xa_be_leaf_gm_bounds(Text, Isa, P, B, Acc) ->
    case (P =:= B) of
        true -> lists:reverse(al_cons(P, Acc));
        false -> case (P > B) of
            true -> nil;
            false -> case (Isa =:= "x86-64") of
                true -> N = xa_dwc_pk_len(xa_dwc_decode(Text, P, B)),
                case (N =< 0) of
                    true -> nil;
                    false -> xa_be_leaf_gm_bounds(Text, Isa, al_wrap((P + N)), B, al_cons(P, Acc))
                end;
                false -> xa_be_leaf_gm_bounds(Text, Isa, al_wrap((P + 4)), B, al_cons(P, Acc))
            end
        end
    end.

%% End of the body starting at start whose owner range stops at b: the first instruction boundary whose tail to b is
%% exactly alignment fill, or -1 when no boundary qualifies or the decode does not land on b.
xa_be_leaf_gm_end(Text, Isa, Start, B) ->
    case ((Start < 0) orelse (Start > B) orelse (B > al_len(Text))) of
        true -> -1;
        false -> xa_be_leaf_gm_first_fill(Text, Isa, xa_be_leaf_gm_bounds(Text, Isa, Start, B, nil), B)
    end.

xa_be_leaf_gm_first_fill(Text, Isa, Bs, B) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> -1;
        false -> case al_truthy(case (Isa =:= "x86-64") of
            true -> xa_be_leaf_gm_x64_fill_p(Text, al_car(Bs), B);
            false -> xa_be_leaf_gm_a64_fill_p(Text, al_car(Bs), B)
        end) of
            true -> al_car(Bs);
            false -> xa_be_leaf_gm_first_fill(Text, Isa, al_cdr(Bs), B)
        end
    end.

%% Offset of the global text symbol named nm, or -1.
xa_be_leaf_gm_goff(Globals, Nm) ->
    xa_be_leaf_md_off(Globals, Nm).

%% Tier of export c-sym from the final code: 0 when no `xa_lf_fast_<c-sym>` body exists, 2 when its body binds the
%% bailout label, else 1.
xa_be_leaf_gm_tier(Bodies, CSym, Isa) ->
    B = xa_be_leaf_gm_body(Bodies, CSym),
    case (B =:= nil orelse B =:= []) of
        true -> 0;
        false -> case al_truthy(xa_be_leaf_md_has_lbl_p(al_cdr(B), Isa, xa_be_leaf_bail_lbl(CSym))) of
            true -> 2;
            false -> 1
        end
    end.

%% The `(c-sym . insts)` entry of bodies for c-sym, or nil.
xa_be_leaf_gm_body(Bodies, CSym) ->
    case (Bodies =:= nil orelse Bodies =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Bodies)) =:= CSym) of
            true -> al_car(Bodies);
            false -> xa_be_leaf_gm_body(al_cdr(Bodies), CSym)
        end
    end.

%% One record `#(name tier c-off c-len fast-off fast-len slow-off slow-len)` for export c-sym, or nil when an extent
%% cannot be derived exactly (the gate then reports the missing record).
xa_be_leaf_gm_record(CSym, Tier, Defs, Globals, Text, Isa) ->
    Tsz = al_len(Text),
    COff = xa_be_leaf_gm_goff(Globals, CSym),
    FOff = case (Tier > 0) of
        true -> xa_be_leaf_md_off(Defs, xa_be_leaf_fast_lbl(CSym));
        false -> 0
    end,
    SOff = case (Tier > 0) of
        true -> xa_be_leaf_md_off(Defs, xa_be_leaf_slow_lbl(CSym));
        false -> 0
    end,
    case (COff < 0) of
        true -> nil;
        false -> case (Tier =:= 0) of
            true -> Ce = xa_be_leaf_gm_end(Text, Isa, COff, xa_be_leaf_md_next(Defs, COff, Tsz)),
            case (Ce =< COff) of
                true -> nil;
                false -> al_vec([CSym, 0, COff, al_wrap((Ce - COff)), 0, 0, 0, 0])
            end;
            false -> case ((FOff =< COff) orelse (SOff =< FOff)) of
                true -> nil;
                false -> Ce_1 = xa_be_leaf_gm_end(Text, Isa, COff, FOff),
                Fe = xa_be_leaf_gm_end(Text, Isa, FOff, SOff),
                Se = xa_be_leaf_gm_end(Text, Isa, SOff, xa_be_leaf_md_next(Defs, SOff, Tsz)),
                case ((Ce_1 =< COff) orelse
                    (Fe =< FOff) orelse
                    (Se =< SOff) orelse
                    (not (xa_be_leaf_md_next(Defs, COff, Tsz) =:= FOff)) orelse
                    (not (xa_be_leaf_md_next(Defs, FOff, Tsz) =:= SOff))) of
                    true -> nil;
                    false ->
                        al_vec([
                            CSym,
                            Tier,
                            COff,
                            al_wrap((Ce_1 - COff)),
                            FOff,
                            al_wrap((Fe - FOff)),
                            SOff,
                            al_wrap((Se - SOff))
                        ])
                end
            end
        end
    end.

%% Records of every export of exps (nil records dropped), sorted by c_off.
xa_be_leaf_gm_records(Exps, Bodies, Defs, Globals, Text, Isa, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> xa_be_leaf_gm_sort(Acc);
        false ->
            C = al_car(Exps),
            R = xa_be_leaf_gm_record(C, xa_be_leaf_gm_tier(Bodies, C, Isa), Defs, Globals, Text, Isa),
            xa_be_leaf_gm_records(
                al_cdr(Exps),
                Bodies,
                Defs,
                Globals,
                Text,
                Isa,
                case (R =:= nil orelse R =:= []) of
                    true -> Acc;
                    false -> al_cons(R, Acc)
                end
            )
    end.

%% Insertion sort of records by c_off.
xa_be_leaf_gm_sort(Rs) ->
    xa_be_leaf_gm_sort_loop(Rs, nil).

xa_be_leaf_gm_sort_loop(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false -> xa_be_leaf_gm_sort_loop(al_cdr(Rs), xa_be_leaf_gm_ins(al_car(Rs), Acc, nil))
    end.

xa_be_leaf_gm_ins(R, Xs, Pre) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_rev_prepend(Pre, [R]);
        false -> case (al_at(R, 2) =< al_at(al_car(Xs), 2)) of
            true -> xa_rev_prepend(Pre, al_cons(R, Xs));
            false -> xa_be_leaf_gm_ins(R, al_cdr(Xs), al_cons(al_car(Xs), Pre))
        end
    end.

%% Export C symbols of a lifecycle-carrying global list gdefs (the `--lib` lifecycle names of lib-pfx removed).
xa_be_leaf_gm_exports(Gdefs, LibP, LibPfx) ->
    case (not al_truthy(LibP)) of
        true -> nil;
        false -> xa_be_leaf_gm_minus(Gdefs, xa_ffi_lifecycle_names(LibPfx), nil)
    end.

xa_be_leaf_gm_minus(Xs, Drop, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_be_leaf_gm_in_p(al_car(Xs), Drop)) of
            true -> xa_be_leaf_gm_minus(al_cdr(Xs), Drop, Acc);
            false -> xa_be_leaf_gm_minus(al_cdr(Xs), Drop, al_cons(al_car(Xs), Acc))
        end
    end.

%% True when string x equals some element of xs.
xa_be_leaf_gm_in_p(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (X =:= al_car(Xs)) of
            true -> true;
            false -> xa_be_leaf_gm_in_p(X, al_cdr(Xs))
        end
    end.

%% Encode records as the section payload: header, 40-byte records, string table (exact size, no padding).
xa_be_leaf_gm_encode(Recs) ->
    _Th1 = xa_be_leaf_md_u(xa_list_len(Recs), 4, xa_be_leaf_md_u(1, 4, xa_be_leaf_md_str("ALNLEAF1", 0, nil))),
    _Th2 = xa_be_leaf_gm_enc_recs(Recs, 0, _Th1),
    _Th3 = xa_be_leaf_gm_enc_strs(Recs, _Th2),
    xa_dwc_bytes(_Th3).

xa_be_leaf_gm_enc_recs(Rs, Noff, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false ->
            R = al_car(Rs),
            xa_be_leaf_gm_enc_recs(
                al_cdr(Rs),
                al_wrap((Noff + al_wrap((al_len(al_at(R, 0)) + 1)))),
                begin
                    _Th1 = Acc,
                    _Th2 = xa_be_leaf_md_u(Noff, 4, _Th1),
                    _Th3 = xa_be_leaf_md_u(al_at(R, 1), 4, _Th2),
                    _Th4 = xa_be_leaf_md_u(1, 4, _Th3),
                    _Th5 = xa_be_leaf_md_u(0, 4, _Th4),
                    _Th6 = xa_be_leaf_md_u(al_at(R, 2), 4, _Th5),
                    _Th7 = xa_be_leaf_md_u(al_at(R, 3), 4, _Th6),
                    _Th8 = xa_be_leaf_md_u(al_at(R, 4), 4, _Th7),
                    _Th9 = xa_be_leaf_md_u(al_at(R, 5), 4, _Th8),
                    _Th10 = xa_be_leaf_md_u(al_at(R, 6), 4, _Th9),
                    xa_be_leaf_md_u(al_at(R, 7), 4, _Th10)
                end
            )
    end.

xa_be_leaf_gm_enc_strs(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false -> xa_be_leaf_gm_enc_strs(al_cdr(Rs), al_cons(0, xa_be_leaf_md_str(al_at(al_car(Rs), 0), 0, Acc)))
    end.

%% NUL-terminated string of s at p (stopping at lim), or nil when unterminated.
xa_be_leaf_gm_cstr(S, P, Lim) ->
    E = xa_be_leaf_gm_nul(S, P, Lim),
    case (E < 0) of
        true -> nil;
        false -> al_sub(S, P, E)
    end.

xa_be_leaf_gm_nul(S, P, Lim) ->
    case (P >= Lim) of
        true -> -1;
        false -> case (al_at(S, P) =:= 0) of
            true -> P;
            false -> xa_be_leaf_gm_nul(S, al_wrap((P + 1)), Lim)
        end
    end.

%% Decode a section payload into records `#(name tier sec c-off c-len fast-off fast-len slow-off slow-len)`, or nil
%% when the shape is malformed: magic, version 1, exact size `16 + 40n + strtab` (the string table ends with NUL),
%% in-range unique names, sorted disjoint in-record ranges, the tier and zero-field rules, text_sec_idx 1, reserved 0.
xa_be_leaf_gm_decode(S) ->
    case ((not is_list(S)) orelse
        (al_len(S) < 16) orelse
        (not (al_sub(S, 0, 8) =:= "ALNLEAF1")) orelse
        (not (xa_be_leaf_md_rd(S, 8, 4) =:= 1))) of
        true -> nil;
        false ->
            N = xa_be_leaf_md_rd(S, 12, 4),
            Sb = al_wrap((16 + al_wrap((40 * N)))),
            Sz = al_len(S),
            case ((Sb > Sz) orelse
                ((N > 0) andalso ((Sb =:= Sz) orelse (not (al_at(S, al_wrap((Sz - 1))) =:= 0)))) orelse
                ((N =:= 0) andalso (not (Sb =:= Sz)))) of
                true -> nil;
                false ->
                    Rs = xa_be_leaf_gm_dec_recs(S, 16, N, Sb, Sz, nil),
                    case ((not (Rs =:= bad)) andalso al_truthy(xa_be_leaf_gm_shape_ok_p(Rs, -1, nil))) of
                        true -> Rs;
                        false -> nil
                    end
            end
    end.

xa_be_leaf_gm_dec_recs(S, P, K, Sb, Sz, Acc) ->
    case (K =< 0) of
        true -> lists:reverse(Acc);
        false ->
            No = xa_be_leaf_gm_f(S, P, 0),
            Nm = case (al_wrap((Sb + No)) < Sz) of
                true -> xa_be_leaf_gm_cstr(S, al_wrap((Sb + No)), Sz);
                false -> nil
            end,
            case ((Nm =:= nil orelse Nm =:= []) orelse
                (al_len(Nm) =:= 0) orelse
                (not (xa_be_leaf_gm_f(S, P, 2) =:= 1)) orelse
                (not (xa_be_leaf_gm_f(S, P, 3) =:= 0))) of
                true -> bad;
                false ->
                    xa_be_leaf_gm_dec_recs(
                        S,
                        al_wrap((P + 40)),
                        al_wrap((K - 1)),
                        Sb,
                        Sz,
                        al_cons(al_vec([
                            Nm,
                            xa_be_leaf_gm_f(S, P, 1),
                            1,
                            xa_be_leaf_gm_f(S, P, 4),
                            xa_be_leaf_gm_f(S, P, 5),
                            xa_be_leaf_gm_f(S, P, 6),
                            xa_be_leaf_gm_f(S, P, 7),
                            xa_be_leaf_gm_f(S, P, 8),
                            xa_be_leaf_gm_f(S, P, 9)
                        ]), Acc)
                    )
            end
    end.

%% Field i (u32) of the 40-byte record at p.
xa_be_leaf_gm_f(S, P, I) ->
    xa_be_leaf_md_rd(S, al_wrap((P + al_wrap((4 * I)))), 4).

%% True when decoded records rs obey the tier / zero-field rules, are sorted with disjoint in-record ranges, and have
%% unique names (prev-end the end of the previous record's last range, names the names seen).
xa_be_leaf_gm_shape_ok_p(Rs, PrevEnd, Names) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> true;
        false ->
            R = al_car(Rs),
            Tier = al_at(R, 1),
            C0 = al_at(R, 3),
            Cl = al_at(R, 4),
            F0 = al_at(R, 5),
            Fl = al_at(R, 6),
            S0 = al_at(R, 7),
            Sl = al_at(R, 8),
            Ok = case (Tier =:= 0) of
                true -> ((Cl > 0) andalso (F0 =:= 0) andalso (Fl =:= 0) andalso (S0 =:= 0) andalso (Sl =:= 0));
                false -> case ((Tier =:= 1) orelse (Tier =:= 2)) of
                    true -> ((Cl > 0) andalso
                        (Fl > 0) andalso
                        (Sl > 0) andalso
                        (al_wrap((C0 + Cl)) =< F0) andalso
                        (al_wrap((F0 + Fl)) =< S0));
                    false -> nil
                end
            end,
            End = case (Tier =:= 0) of
                true -> al_wrap((C0 + Cl));
                false -> al_wrap((S0 + Sl))
            end,
            case al_truthy(Ok) of
                true ->
                    case (C0 >= PrevEnd) of
                        true ->
                            case (not al_truthy(xa_be_leaf_gm_in_p(al_at(R, 0), Names))) of
                                true ->
                                    xa_be_leaf_gm_shape_ok_p(al_cdr(Rs), End, al_cons(al_at(R, 0), Names));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Gate payload of a final bundle: one record per export of exps, or nil when exps is empty (non-`--lib` objects and
%% libraries without `export-c` stay byte-identical).
xa_be_leaf_gm_payload(Bundle, Code, Isa, Exps) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> nil;
        false ->
            Locals = xa_obj_b_locals(Bundle),
            Globals = xa_obj_b_globals(Bundle),
            Text = xa_obj_elf_payload_str(xa_obj_b_text(Bundle)),
            Bodies = xa_be_leaf_md_bodies(Code, Isa, nil),
            xa_be_leaf_gm_encode(xa_be_leaf_gm_records(Exps, Bodies, xa_append_fast(Locals, Globals), Globals, Text, Isa, nil))
    end.

%% The per-PC unwind descriptor bytes of a bundle (field 17, consumed only by the `-g` post-passes), or nil.
xa_obj_b_leaf_unw(B) ->
    case (xa_list_len(B) > 17) of
        true ->
            M = al_nth(17, B),
            case (is_list(M) andalso (al_len(M) > 0)) of
                true -> M;
                false -> nil
            end;
        false -> nil
    end.

%% Bundle b padded with nils to at least 18 fields, with field 16 set to gate and field 17 to unw.
xa_be_leaf_gm_set(B, Gate, Unw) ->
    N = xa_list_len(B),
    xa_be_leaf_md_set_nth(
        xa_be_leaf_md_set_nth(
            case (N < 18) of
                true -> xa_append_fast(B, xa_be_leaf_gm_nils(al_wrap((18 - N)), nil));
                false -> B
            end,
            16,
            Gate,
            0,
            nil
        ),
        17,
        Unw,
        0,
        nil
    ).

xa_be_leaf_gm_nils(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xa_be_leaf_gm_nils(al_wrap((K - 1)), al_cons(nil, Acc))
    end.

%% Target descriptor td with the twin mode of opts (`"leaf-twin"`: 'elf or 'manifest) recorded in slot 9 (slot 8,
%% the `-g` description, padded with nil when absent); td unchanged without the flag. Apple targets only.
xa_obj_leaf_twin_td(Td, Opts) ->
    M = maps:get("leaf-twin", Opts, nil),
    K = case al_truthy(maps:get("leaf-test-short-catch", Opts, nil)) of
        true -> ['short-catch'];
        false -> nil
    end,
    case ((M =:= nil orelse M =:= []) andalso (K =:= nil orelse K =:= [])) of
        true -> Td;
        false -> case ((not (M =:= nil orelse M =:= [])) andalso (not al_truthy(xa_tgt_apple_p(Td)))) of
            true -> error("--leaf-twin-elf / --leaf-twin-manifest require an Apple Mach-O target");
            false -> case (xa_list_len(Td) >= 9) of
                true -> xa_append_fast(Td, al_cons(M, K));
                false -> xa_append_fast(Td, [nil | al_cons(M, K)])
            end
        end
    end.

%% True when descriptor td carries the harness-only Test #12 knob (slot 10, set only by `xa-be-leaf-st-obj-cli-short-catch`,
%% never by a CLI flag) that leaves the AArch64 `--lib` general trampoline's catch-depth check as the short
%% `(bcond "cs" "rt_err_catch_depth")` for the re-emitted two-export Apple negative control (Sections 3.6, 5.2).
xa_obj_leaf_short_catch_p(Td) ->
    ((is_list(Td) andalso Td =/= []) andalso
        (xa_list_len(Td) > 10) andalso
        (al_nth(10, Td) =:= 'short-catch')).

%% Twin mode of a target descriptor ('elf, 'manifest, or nil).
xa_obj_leaf_twin_mode(Td) ->
    case ((is_list(Td) andalso Td =/= []) andalso (xa_list_len(Td) > 9)) of
        true -> al_nth(9, Td);
        false -> nil
    end.

%% The Apple object bytes of pruned bundle pb: the Mach-O object, or in twin mode the ELF twin or the manifest text.
xa_obj_leaf_apple_emit(Pb, Td) ->
    M = xa_obj_leaf_twin_mode(Td),
    case (M =:= elf) of
        true -> xa_obj_elf_emit(Pb);
        false -> case (M =:= manifest) of
            true -> xa_obj_leaf_manifest(Pb);
            false -> xa_obj_macho_emit(Pb)
        end
    end.

%% True when b is a twin output (ELF bytes or manifest text), which the Mach-O `-g` post-pass leaves unchanged.
xa_obj_leaf_twin_bytes_p(B) ->
    (is_list(B) andalso
        (al_len(B) >= 4) andalso
        ((al_sub(B, 0, 4) =:= xa_dwc_bytes([70, 76, 69, 127])) orelse (al_sub(B, 0, 4) =:= "(ali"))).

%% Manifest text of bundle b: `(alien-leaf-manifest 1 (locals ...) (globals ...) (exts ...) (trelocs ...))`, each
%% symbol `("name" sec off kind)` and each relocation `(off kind skind "name" addend)`.
xa_obj_leaf_manifest(B) ->
    bytes_concat(
        [
            "(alien-leaf-manifest 1\n (locals",
            xa_obj_leaf_mf_syms(xa_obj_b_locals(B), nil),
            ")\n (globals",
            xa_obj_leaf_mf_syms(xa_obj_b_globals(B), nil),
            ")\n (exts",
            xa_obj_leaf_mf_strs(xa_obj_b_exts(B), nil),
            ")\n (trelocs",
            xa_obj_leaf_mf_rels(xa_obj_b_trelocs(B), nil),
            "))\n"
        ]
    ).

xa_obj_leaf_mf_q(S) ->
    ("\"" ++ al_str(S) ++ "\"").

xa_obj_leaf_mf_syms(Ss, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            S = al_car(Ss),
            xa_obj_leaf_mf_syms(
                al_cdr(Ss),
                al_cons(("\n  (" ++ xa_obj_leaf_mf_q(xa_obj_sym_name(S)) ++ " " ++ al_str(xa_obj_sym_sec(S)) ++ " " ++ al_str(xa_obj_sym_off(S)) ++ " " ++ begin
                    K = xa_obj_sym_kind(S),
                    case (K =:= nil orelse K =:= []) of
                        true -> "none";
                        false -> al_str(K)
                    end
                end ++ ")"), Acc)
            )
    end.

xa_obj_leaf_mf_strs(Ss, Acc) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xa_obj_leaf_mf_strs(al_cdr(Ss), al_cons((" " ++ xa_obj_leaf_mf_q(al_car(Ss))), Acc))
    end.

xa_obj_leaf_mf_rels(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            R = al_car(Rs),
            xa_obj_leaf_mf_rels(
                al_cdr(Rs),
                al_cons(("\n  (" ++ al_str(xa_obj_tr_off(R)) ++ " " ++ al_str(xa_obj_tr_kind(R)) ++ " " ++ al_str(xa_obj_tr_skind(R)) ++ " " ++ xa_obj_leaf_mf_q(xa_obj_lbl_name(xa_obj_tr_sname(R))) ++ " " ++ al_str(xa_obj_tr_addend(R)) ++ ")"), Acc)
            )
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

