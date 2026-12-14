% [Alien pure view (erlang) | 66 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_m4b_tmpl_corrupt/0, xa_air_m4b_tmpl_b64_val/1, xa_air_m4b_tmpl_lut/2, xa_air_m4b_tmpl_ch/3, xa_air_m4b_tmpl_idx/3, xa_air_m4b_tmpl_num_loop/4, xa_air_m4b_tmpl_num/3, xa_air_m4b_tmpl_digits_p/3, xa_air_m4b_tmpl_int/3, xa_air_m4b_tmpl_tok_end/3, xa_air_m4b_tmpl_w48/3, xa_air_m4b_tmpl_wpart/6, xa_air_m4b_tmpl_run_len/2, xa_air_m4b_tmpl_run/5, xa_air_m4b_tmpl_bytes/4, xa_air_m4b_tmpl_words/4, xa_air_m4b_tmpl_pieces/5, xa_air_m4b_tmpl_records/8, xa_air_m4b_tmpl_max_shards/0, xa_air_m4b_tmpl_link_at/3, xa_air_m4b_tmpl_read_fpre/4, xa_air_m4b_tmpl_shard/6, xa_air_m4b_tmpl_index_loop/7, xa_air_m4b_tmpl_index/1, xa_air_m4b_tmpl_fpre_table/1, xa_air_m4b_tmpl_fpre_only/2, xa_air_m4b_tmpl_fpre_p/2, xa_air_m4b_tmpl_find/3, xa_air_m4b_tmpl_align_op_p/1, xa_air_m4b_tmpl_align_kind/1, xa_air_m4b_tmpl_align_p/1, xa_air_m4b_rt_align_pad/3, xa_air_m4b_tmpl_align_ak/3, xa_air_m4b_tmpl_align/1, xa_air_m4b_cmod_set_id/2, xa_air_m4b_tmpl_event/7, xa_air_m4b_tmpl_events/8, xa_air_m4b_tmpl_label/3, xa_air_m4b_tmpl_bclos/6, xa_air_m4b_tmpl_defs/9, xa_air_m4b_tmpl_data_ins/6, xa_air_m4b_tmpl_data/7, xa_air_m4b_tmpl_skip_deps/3, xa_air_m4b_tmpl_tok_end_nl/2, xa_air_m4b_tmpl_push_deps/6, xa_air_m4b_tmpl_deps/3, xa_air_m4b_tmpl_start_deps/3, xa_air_m4b_tmpl_link_aliases/5, xa_air_m4b_tmpl_link_info/4, xa_air_m4b_tmpl_standalone_link_info_alts/2, xa_air_m4b_tmpl_standalone_link_info/2, xa_air_m4b_standalone_jit_stubs/3, xa_air_m4b_tmpl_err_roots/2, xa_air_m4b_tmpl_reach/6, xa_air_m4b_tmpl_kept/4, xa_air_m4b_tmpl_code/8, xa_air_m4b_tmpl_link/5, xa_air_m4b_tmpl_texts/0, xa_air_m4b_tmpl_any_text_p/1, xa_air_m4b_tmpl_have_p/0, xa_air_m4b_full_runtime_ref_p/1, xa_air_m4b_any_full_runtime_ref_p/1, xa_air_m4b_mod_uses_jit_p/2, xa_air_m4b_unbacked_jit_roots/4]).

%% Abort an air-m4b compile on a malformed template table instead of linking wrong code.
xa_air_m4b_tmpl_corrupt() ->
    error("Corrupt AIR M4b x86-64 runtime template table (run make templates)").

%% Map a byte to its 6-bit table value, or 64 when it is not a table character.
xa_air_m4b_tmpl_b64_val(C) ->
    case ((C >= 65) andalso (C =< 90)) of
        true -> al_wrap((C - 65));
        false -> case ((C >= 97) andalso (C =< 122)) of
            true -> al_wrap((C - 71));
            false -> case ((C >= 48) andalso (C =< 57)) of
                true -> al_wrap((C + 4));
                false -> case (C =:= 43) of
                    true -> 62;
                    false -> case (C =:= 47) of
                        true -> 63;
                        false -> 64
                    end
                end
            end
        end
    end.

%% Build the 256-byte lookup string that maps every byte to its table value (64 for non-table bytes).
xa_air_m4b_tmpl_lut(C, Acc) ->
    case (C < 0) of
        true -> bytes_concat(Acc);
        false -> xa_air_m4b_tmpl_lut(al_wrap((C - 1)), al_cons(bytes_byte(xa_air_m4b_tmpl_b64_val(C)), Acc))
    end.

%% Look up the 6-bit value of the table character at offset i; a non-table byte means the table is corrupt.
xa_air_m4b_tmpl_ch(Lut, S, I) ->
    V = al_at(Lut, al_at(S, I)),
    case (V > 63) of
        true -> xa_air_m4b_tmpl_corrupt();
        false -> V
    end.

%% Read the two-character little-endian dictionary or pool index at offset i.
xa_air_m4b_tmpl_idx(Lut, S, I) ->
    (xa_air_m4b_tmpl_ch(Lut, S, I) bor al_wrap((xa_air_m4b_tmpl_ch(Lut, S, al_wrap((I + 1))) bsl 6))).

%% Accumulate the decimal digits of [i, j); a non-digit byte means the table is corrupt.
xa_air_m4b_tmpl_num_loop(S, I, J, Acc) ->
    case (I >= J) of
        true -> Acc;
        false ->
            D = al_wrap((al_at(S, I) - 48)),
            case ((D >= 0) andalso (D =< 9)) of
                true -> xa_air_m4b_tmpl_num_loop(S, al_wrap((I + 1)), J, al_wrap((al_wrap((Acc * 10)) + D)));
                false -> xa_air_m4b_tmpl_corrupt()
            end
    end.

%% Parse the non-empty unsigned decimal number occupying [i, j).
xa_air_m4b_tmpl_num(S, I, J) ->
    case (I < J) of
        true -> xa_air_m4b_tmpl_num_loop(S, I, J, 0);
        false -> xa_air_m4b_tmpl_corrupt()
    end.

%% Test whether [i, j) holds only decimal digits.
xa_air_m4b_tmpl_digits_p(S, I, J) ->
    case (I >= J) of
        true -> true;
        false -> case al_truthy(begin
            C = al_at(S, I),
            ((C >= 48) andalso (C =< 57))
        end) of
            true -> xa_air_m4b_tmpl_digits_p(S, al_wrap((I + 1)), J);
            false -> nil
        end
    end.

%% Parse the signed decimal 64-bit data word in [i, j) (at most 19 digits); its value may exceed the fixnum range.
xa_air_m4b_tmpl_int(S, I, J) ->
    D = case ((I < J) andalso (al_at(S, I) =:= 45)) of
        true -> al_wrap((I + 1));
        false -> I
    end,
    case ((D < J) andalso (al_wrap((J - D)) =< 19) andalso al_truthy(xa_air_m4b_tmpl_digits_p(S, D, J))) of
        true -> al_int(al_sub(S, I, J));
        false -> xa_air_m4b_tmpl_corrupt()
    end.

%% Return the end of the space-delimited token starting at i, bounded by the end of its line.
xa_air_m4b_tmpl_tok_end(S, I, End) ->
    Sp = string_find(S, " ", I),
    case ((Sp < 0) orelse (Sp > End)) of
        true -> End;
        false -> Sp
    end.

%% Decode eight table characters at i into one 48-bit little-endian value (six code bytes); the values are checked
%% together, since any non-table byte maps to 64 or more.
xa_air_m4b_tmpl_w48(Lut, S, I) ->
    V0 = al_at(Lut, al_at(S, I)),
    V1 = al_at(Lut, al_at(S, al_wrap((I + 1)))),
    V2 = al_at(Lut, al_at(S, al_wrap((I + 2)))),
    V3 = al_at(Lut, al_at(S, al_wrap((I + 3)))),
    V4 = al_at(Lut, al_at(S, al_wrap((I + 4)))),
    V5 = al_at(Lut, al_at(S, al_wrap((I + 5)))),
    V6 = al_at(Lut, al_at(S, al_wrap((I + 6)))),
    V7 = al_at(Lut, al_at(S, al_wrap((I + 7)))),
    case ((V0 bor (V1 bor (V2 bor (V3 bor (V4 bor (V5 bor (V6 bor V7))))))) > 63) of
        true -> xa_air_m4b_tmpl_corrupt();
        false -> (V0 bor (al_wrap((V1 bsl 6)) bor (al_wrap((V2 bsl 12)) bor (al_wrap((V3 bsl 18)) bor (al_wrap((V4 bsl 24)) bor (al_wrap((V5 bsl 30)) bor (al_wrap((V6 bsl 36)) bor al_wrap((V7 bsl 42)))))))))
    end.

%% Accumulate the characters of a final partial group [i, j) little-endian, starting at bit `shift`.
xa_air_m4b_tmpl_wpart(Lut, S, I, J, Shift, Acc) ->
    case (I >= J) of
        true -> Acc;
        false ->
            xa_air_m4b_tmpl_wpart(
                Lut,
                S,
                al_wrap((I + 1)),
                J,
                al_wrap((Shift + 6)),
                (Acc bor al_wrap((xa_air_m4b_tmpl_ch(Lut, S, I) bsl (Shift band 63))))
            )
    end.

%% Return the number of bytes held by the code run [i, j).
xa_air_m4b_tmpl_run_len(I, J) ->
    (al_wrap((al_wrap((J - I)) * 3)) bsr 2).

%% Decode the code run [i, j) onto a reversed chunk accumulator as packed words of six bytes (fewer for the tail),
%% rejecting impossible tail lengths and non-canonical padding bits.
xa_air_m4b_tmpl_run(Lut, S, I, J, Acc) ->
    case (al_wrap((I + 8)) =< J) of
        true ->
            xa_air_m4b_tmpl_run(
                Lut,
                S,
                al_wrap((I + 8)),
                J,
                al_cons((432345564227567616 bor xa_air_m4b_tmpl_w48(Lut, S, I)), Acc)
            );
        false ->
            Nc = al_wrap((J - I)),
            case (Nc =:= 0) of
                true -> Acc;
                false ->
                    Nb = (al_wrap((Nc * 3)) bsr 2),
                    W = xa_air_m4b_tmpl_wpart(Lut, S, I, J, 0, 0),
                    case ((Nb =:= (al_wrap((al_wrap((Nc - 1)) * 3)) bsr 2)) orelse
                        (W >= al_wrap((1 bsl (al_wrap((Nb * 8)) band 63))))) of
                        true -> xa_air_m4b_tmpl_corrupt();
                        false -> al_cons((al_wrap((Nb bsl 56)) bor W), Acc)
                    end
            end
    end.

%% Decode the table characters [i, j) into a byte string.
xa_air_m4b_tmpl_bytes(Lut, S, I, J) ->
    xa_chunks_to_bytes(lists:reverse(xa_air_m4b_tmpl_run(Lut, S, I, J, nil))).

%% Collect the space-separated words of [i, end) in order.
xa_air_m4b_tmpl_words(S, I, End, Acc) ->
    case (I >= End) of
        true -> lists:reverse(Acc);
        false ->
            J = xa_air_m4b_tmpl_tok_end(S, I, End),
            xa_air_m4b_tmpl_words(S, al_wrap((J + 1)), End, al_cons(al_sub(S, I, J), Acc))
    end.

%% Decode reusable pool pieces once before workers link records, storing packed words in forward order.
xa_air_m4b_tmpl_pieces(Lut, S, I, End, Acc) ->
    case (I >= End) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            J = xa_air_m4b_tmpl_tok_end(S, I, End),
            Words = lists:reverse(xa_air_m4b_tmpl_run(Lut, S, I, J, nil)),
            xa_air_m4b_tmpl_pieces(
                Lut,
                S,
                al_wrap((J + 1)),
                End,
                al_cons(al_cons(xa_air_m4b_tmpl_run_len(I, J), Words), Acc)
            )
    end.

%% Map each routine name to the start of its record (after the * of an -O2 variant line): the record's byte offset
%% shifted up by 4 bits with the shard number below it, so one map hit locates both. Returns (o1 . o2) maps.
xa_air_m4b_tmpl_records(Lut, S, I, N, Dict, Shard, Acc, Acc2) ->
    case (I >= N) of
        true -> al_cons(Acc, Acc2);
        false ->
            Eol = string_find(S, "\n", I),
            O2 = (al_at(S, I) =:= 42),
            St = case al_truthy(O2) of
                true -> al_wrap((I + 1));
                false -> I
            end,
            case (Eol < al_wrap((St + 3))) of
                true -> xa_air_m4b_tmpl_corrupt();
                false ->
                    Name = al_at(Dict, xa_air_m4b_tmpl_idx(Lut, S, St)),
                    Start = al_wrap((al_wrap((St bsl 4)) + Shard)),
                    case al_truthy(O2) of
                        true ->
                            xa_air_m4b_tmpl_records(
                                Lut,
                                S,
                                al_wrap((Eol + 1)),
                                N,
                                Dict,
                                Shard,
                                Acc,
                                xa_sb_put(Name, Start, Acc2)
                            );
                        false ->
                            xa_air_m4b_tmpl_records(
                                Lut,
                                S,
                                al_wrap((Eol + 1)),
                                N,
                                Dict,
                                Shard,
                                xa_sb_put(Name, Start, Acc),
                                Acc2
                            )
                    end
            end
    end.

%% Return how many shards a record start can address, so adding one past the limit fails closed instead of aliasing.
xa_air_m4b_tmpl_max_shards() ->
    16.

%% Return the offset of the optional link line at line offset i (its first byte is =), or -1 when records start there.
xa_air_m4b_tmpl_link_at(S, I, N) ->
    case ((I < N) andalso (al_at(S, I) =:= 61)) of
        true -> I;
        false -> -1
    end.

%% Read the optional feature-precondition lines between link metadata and machine records (public: the MIR
%% emitter in src/xa_comp_mod_mir.aln reads them too, so a per-module XAO build must link it).
xa_air_m4b_tmpl_read_fpre(Text, I, N, P) ->
    case ((I >= N) orelse (not al_truthy(string_eq_at(Text, I, "(fpre ")))) of
        true -> al_cons(I, P);
        false ->
            Start = al_wrap((I + 6)),
            E = string_find(Text, " ", Start),
            Eol = string_find(Text, "\n", Start),
            Name = case (E > Start) of
                true -> al_sub(Text, Start, E);
                false -> ""
            end,
            case ((Name =:= "") orelse
                (not (Eol =:= al_wrap((E + 10)))) orelse
                (not al_truthy(string_eq_at(Text, E, " avx2-fma)"))) orelse
                al_truthy(xa_sb_get_val(Name, P))) of
                true -> xa_air_m4b_tmpl_corrupt();
                false -> xa_air_m4b_tmpl_read_fpre(Text, al_wrap((Eol + 1)), N, xa_sb_put(Name, true, P))
            end
    end.

%% Parse the shard sub-index and extend the shared record and feature-precondition name maps.
xa_air_m4b_tmpl_shard(Lut, Text, Shard, O1, O2, Fpre) ->
    N = al_len(Text),
    case (N =:= 0) of
        true -> [al_vec([Text, al_vec([]), al_vec([]), -1]), O1, O2, Fpre];
        false ->
            E1 = string_find(Text, "\n", 0),
            E2 = case (E1 < 0) of
                true -> -1;
                false -> string_find(Text, "\n", al_wrap((E1 + 1)))
            end,
            case ((E2 < 0) orelse (not (al_at(Text, al_wrap((N - 1))) =:= 10))) of
                true -> xa_air_m4b_tmpl_corrupt();
                false ->
                    Lk = xa_air_m4b_tmpl_link_at(Text, al_wrap((E2 + 1)), N),
                    R0 = case (Lk < 0) of
                        true -> al_wrap((E2 + 1));
                        false -> al_wrap((string_find(Text, "\n", Lk) + 1))
                    end,
                    Dict = xa_air_list_to_vec(xa_air_m4b_tmpl_words(Text, 0, E1, nil)),
                    Features = xa_air_m4b_tmpl_read_fpre(Text, R0, N, Fpre),
                    Recs = xa_air_m4b_tmpl_records(Lut, Text, al_car(Features), N, Dict, Shard, O1, O2),
                    [
                        al_vec([Text, Dict, xa_air_m4b_tmpl_pieces(Lut, Text, al_wrap((E1 + 1)), E2, nil), Lk]),
                        al_car(Recs),
                        al_cdr(Recs),
                        al_cdr(Features)
                    ]
            end
    end.

%% Parse the shard tables in order, numbering them exactly as the record starts encode them.
xa_air_m4b_tmpl_index_loop(Lut, Texts, Shard, Subs, O1, O2, Fpre) ->
    case (Texts =:= nil orelse Texts =:= []) of
        true -> al_vec([xa_air_list_to_vec(lists:reverse(Subs)), nil, nil, O1, Lut, O2, Fpre]);
        false -> case (Shard >= xa_air_m4b_tmpl_max_shards()) of
            true -> xa_air_m4b_tmpl_corrupt();
            false -> R = xa_air_m4b_tmpl_shard(Lut, al_car(Texts), Shard, O1, O2, Fpre),
            xa_air_m4b_tmpl_index_loop(
                Lut,
                al_cdr(Texts),
                al_wrap((Shard + 1)),
                al_cons(al_car(R), Subs),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R)
            )
        end
    end.

%% Parse every shard's dictionary, pool and record starts once per air-m4b compile; the runtime workers share the
%% result. Empty shards have no records, so their routines compile live.
xa_air_m4b_tmpl_index(Texts) ->
    xa_air_m4b_tmpl_index_loop(xa_air_m4b_tmpl_lut(255, nil), Texts, 0, nil, #{}, #{}, #{}).

%% Expose shard feature metadata for whole-runtime equality checks.
xa_air_m4b_tmpl_fpre_table(Index) ->
    al_at(Index, 6).

%% Read only the generated feature metadata without decoding machine records or allocating the large label dictionaries.
xa_air_m4b_tmpl_fpre_only(Texts, P) ->
    case (Texts =:= nil orelse Texts =:= []) of
        true -> P;
        false ->
            S = al_car(Texts),
            N = al_len(S),
            E1 = case (N > 0) of
                true -> string_find(S, "\n", 0);
                false -> -1
            end,
            E2 = case (E1 >= 0) of
                true -> string_find(S, "\n", al_wrap((E1 + 1)));
                false -> -1
            end,
            Lk = case (E2 >= 0) of
                true -> xa_air_m4b_tmpl_link_at(S, al_wrap((E2 + 1)), N);
                false -> -1
            end,
            R0 = case (Lk >= 0) of
                true -> al_wrap((string_find(S, "\n", Lk) + 1));
                false -> al_wrap((E2 + 1))
            end,
            Next = case (E2 >= 0) of
                true -> al_cdr(xa_air_m4b_tmpl_read_fpre(S, R0, N, P));
                false -> P
            end,
            xa_air_m4b_tmpl_fpre_only(al_cdr(Texts), Next)
    end.

%% True when the shard records a computed AVX2/FMA precondition for this routine.
xa_air_m4b_tmpl_fpre_p(Index, Name) ->
    xa_sb_has_p(Name, xa_air_m4b_tmpl_fpre_table(Index)).

%% Return the packed start of the record to link for a routine into module `mod`: its -O2 variant when the module
%% compiles at -O2 and the routine has one, else its plain record; nil when the routine has no template.
xa_air_m4b_tmpl_find(Index, Name, Mod) ->
    O1 = xa_sb_get_val(Name, al_at(Index, 3)),
    case ((not (O1 =:= nil orelse O1 =:= [])) andalso al_truthy(xa_cmod_o2_p(Mod))) of
        true ->
            O2 = xa_sb_get_val(Name, al_at(Index, 5)),
            case (O2 =:= nil orelse O2 =:= []) of
                true -> O1;
                false -> O2
            end;
        false -> O1
    end.

%% Test whether an x86-64 IR opcode (numeric or mnemonic) is an align8/align16 directive.
xa_air_m4b_tmpl_align_op_p(Op) ->
    Id = case is_number(Op) of
        true -> Op;
        false -> xa_op_id(Op)
    end,
    ((Id =:= 50) orelse (Id =:= 51)).

%% Test whether a routine's IR contains alignment directives, whose padding depends on the routine's entry address.
%% Tracks the maximum required alignment (0, 16, 32, or 64) across the whole routine; only 64 can short-circuit.
% local
xa_air_m4b_tmpl_align_kind_loop(Ir, Best) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> Best;
        false -> case (is_number(al_car(al_car(Ir))) andalso (al_car(al_car(Ir)) =:= 267)) of
            true -> 64;
            false -> case (is_number(al_car(al_car(Ir))) andalso (al_car(al_car(Ir)) =:= 191)) of
                true -> xa_air_m4b_tmpl_align_kind_loop(
                    al_cdr(Ir),
                    case (Best < 32) of
                        true -> 32;
                        false -> Best
                    end
                );
                false -> case al_truthy(xa_air_m4b_tmpl_align_op_p(al_car(al_car(Ir)))) of
                    true -> xa_air_m4b_tmpl_align_kind_loop(
                        al_cdr(Ir),
                        case (Best < 16) of
                            true -> 16;
                            false -> Best
                        end
                    );
                    false -> xa_air_m4b_tmpl_align_kind_loop(al_cdr(Ir), Best)
                end
            end
        end
    end.

%% Return the entry alignment requirement (0, 16, 32, or 64) of a runtime routine's IR (64 for op 267, 32 for op 191).
xa_air_m4b_tmpl_align_kind(Ir) ->
    xa_air_m4b_tmpl_align_kind_loop(Ir, 0).

%% Backward-compatible predicate: true when the routine holds any alignment directive.
xa_air_m4b_tmpl_align_p(Ir) ->
    (xa_air_m4b_tmpl_align_kind(Ir) > 0).

%% Compute runtime routine padding for kind (65='A': 32B at -O2 / 16B at -O1; 66='B': 32B always; 85='U': 0).
xa_air_m4b_rt_align_pad(Kind, Mod, Pos) ->
    case (Kind =:= 66) of
        true -> xa_align32_pad(Pos);
        false -> case (Kind =:= 65) of
            true -> case al_truthy(xa_cmod_o2_p(Mod)) of
                true -> xa_align32_pad(Pos);
                false -> (al_wrap((16 - (Pos band 15))) band 15)
            end;
            false -> case (Kind =:= 85) of
                true -> 0;
                false -> xa_air_m4b_tmpl_corrupt()
            end
        end
    end.

%% Pad a runtime chunk's stream with NOPs according to alignment requirement ak (0, 16, 32, or 64) and module tier.
xa_air_m4b_tmpl_align_ak(Sst, Ak, Mod) ->
    Pos = al_car(Sst),
    Pad = case (Ak =:= 64) of
        true -> xa_align64_pad(Pos);
        false -> case (Ak =:= 32) of
            true -> xa_align32_pad(Pos);
            false -> case (Ak =:= 16) of
                true -> case al_truthy(xa_cmod_o2_p(Mod)) of
                    true -> xa_align32_pad(Pos);
                    false -> (al_wrap((16 - (Pos band 15))) band 15)
                end;
                false -> 0
            end
        end
    end,
    case (Pad =:= 0) of
        true -> Sst;
        false -> [al_wrap((Pos + Pad)), al_nth(1, Sst), xa_push_nops_raw(Pad, al_nth(2, Sst))]
    end.

%% Pad a runtime chunk's stream with NOPs up to the next 32-byte boundary.
xa_air_m4b_tmpl_align(Sst) ->
    Pos = al_car(Sst),
    Pad = xa_align32_pad(Pos),
    case (Pad =:= 0) of
        true -> Sst;
        false -> [al_wrap((Pos + Pad)), al_nth(1, Sst), xa_push_nops_raw(Pad, al_nth(2, Sst))]
    end.

%% Apply one event at generator id `id` to a module whose counter already skipped the generator's other allocations:
%% Functionally replace the monotonic id counter (3rd cons slot) of an xa-cmod without relying on late macros.
xa_air_m4b_cmod_set_id(Mod, Nid) ->
    R1 = al_cdr(Mod),
    [al_car(Mod) | [al_car(R1) | al_cons(Nid, al_cdr(al_cdr(R1)))]].

%% $ interns a string (a hit consumes no id, exactly as in live lowering), ' adds an f64 quote and & allocates a label.
%% Returns (label-prefix id mod) for the label the event names.
xa_air_m4b_tmpl_event(Lut, S, C, Colon, J, Dict, Mod) ->
    case (C =:= 36) of
        true -> R = xa_cmod_intern_str(xa_air_m4b_tmpl_bytes(Lut, S, al_wrap((Colon + 1)), J), Mod),
        ["xstr_", al_car(R), al_cdr(R)];
        false -> case (C =:= 39) of
            true -> R_1 = xa_cmod_add_quote(al_f64(al_sub(S, al_wrap((Colon + 1)), J)), Mod),
            ["xq_", al_car(R_1), al_cdr(R_1)];
            false -> case (al_wrap((J - Colon)) =:= 3) of
                true -> R_2 = xa_cmod_next_id(Mod),
                [al_at(Dict, xa_air_m4b_tmpl_idx(Lut, S, al_wrap((Colon + 1)))), al_car(R_2), al_cdr(R_2)];
                false -> xa_air_m4b_tmpl_corrupt()
            end
        end
    end.

%% Replay a record's events in increasing generator id order, advancing the label-id counter over the generator's
%% other allocations between them. Returns (i mod labels next-id), where labels maps each label the generator named
%% for an event (xstr_ID, xq_ID or PFX<id>) to this module's label for the same event.
xa_air_m4b_tmpl_events(Lut, S, I, End, Dict, NextId, Mod, Labels) ->
    C = case (I < End) of
        true -> al_at(S, I);
        false -> 0
    end,
    case (not ((C =:= 36) orelse (C =:= 39) orelse (C =:= 38))) of
        true -> [I, Mod, Labels, NextId];
        false ->
            J = xa_air_m4b_tmpl_tok_end(S, I, End),
            Colon = string_find(S, ":", I),
            Id = case ((Colon < 0) orelse (Colon > J)) of
                true -> -1;
                false -> xa_air_m4b_tmpl_num(S, al_wrap((I + 1)), Colon)
            end,
            case (Id < NextId) of
                true -> xa_air_m4b_tmpl_corrupt();
                false ->
                    Ev = xa_air_m4b_tmpl_event(
                        Lut,
                        S,
                        C,
                        Colon,
                        J,
                        Dict,
                        xa_air_m4b_cmod_set_id(Mod, al_wrap((xa_cmod_xcmid(Mod) + al_wrap((Id - NextId)))))
                    ),
                    Pfx = al_car(Ev),
                    M1 = al_nth(2, Ev),
                    xa_air_m4b_tmpl_events(
                        Lut,
                        S,
                        al_wrap((J + 1)),
                        End,
                        Dict,
                        al_wrap((Id + 1)),
                        M1,
                        xa_sb_put((Pfx ++ al_str(Id)), xa_obj_sym(Pfx, al_nth(1, Ev), M1), Labels)
                    )
            end
    end.

%% Map a dictionary label through an event label map.
xa_air_m4b_tmpl_label(Dict, K, Labels) ->
    G = al_at(Dict, K),
    Hit = xa_sb_get_val(G, Labels),
    case (Hit =:= nil orelse Hit =:= []) of
        true -> G;
        false -> Hit
    end.

%% Collect a record's builtin-closure labels in order. Returns (i . labels).
xa_air_m4b_tmpl_bclos(Lut, S, I, End, Dict, Acc) ->
    case ((I >= End) orelse (not (al_at(S, I) =:= 37))) of
        true -> al_cons(I, lists:reverse(Acc));
        false ->
            J = xa_air_m4b_tmpl_tok_end(S, I, End),
            case (al_wrap((J - I)) =:= 3) of
                true ->
                    xa_air_m4b_tmpl_bclos(
                        Lut,
                        S,
                        al_wrap((J + 1)),
                        End,
                        Dict,
                        al_cons(al_at(Dict, xa_air_m4b_tmpl_idx(Lut, S, al_wrap((I + 1)))), Acc)
                    );
                false -> xa_air_m4b_tmpl_corrupt()
            end
    end.

%% Define a record's string labels relative to the routine's entry, extending the worker's label map and the chunk's
%% definition list in the same order as a live worker. Returns (i labels defs).
xa_air_m4b_tmpl_defs(Lut, S, I, End, Dict, Labels, Pos, Gtbl, Sdefs) ->
    case ((I >= End) orelse (not (al_at(S, I) =:= 33))) of
        true -> [I, Gtbl, Sdefs];
        false ->
            J = xa_air_m4b_tmpl_tok_end(S, I, End),
            Label = xa_air_m4b_tmpl_label(Dict, xa_air_m4b_tmpl_idx(Lut, S, al_wrap((I + 1))), Labels),
            Addr = al_wrap((Pos + xa_air_m4b_tmpl_num(S, al_wrap((I + 3)), J))),
            xa_air_m4b_tmpl_defs(
                Lut,
                S,
                al_wrap((J + 1)),
                End,
                Dict,
                Labels,
                Pos,
                xa_lbl_put(Label, Addr, Gtbl),
                al_cons(al_cons(Label, Addr), Sdefs)
            )
    end.

%% Decode one data token [i, j) into the x86-64 data instruction a live compile of the routine appends.
xa_air_m4b_tmpl_data_ins(Lut, S, I, J, Dict, Labels) ->
    K = case (al_wrap((I + 1)) < J) of
        true -> al_at(S, al_wrap((I + 1)));
        false -> 0
    end,
    case ((K =:= 65) andalso (J =:= al_wrap((I + 2)))) of
        true -> [50];
        false -> case ((K =:= 76) andalso (J =:= al_wrap((I + 4)))) of
            true -> [0, xa_air_m4b_tmpl_label(Dict, xa_air_m4b_tmpl_idx(Lut, S, al_wrap((I + 2))), Labels)];
            false -> case ((K =:= 82) andalso (J =:= al_wrap((I + 4)))) of
                true -> [47, xa_air_m4b_tmpl_label(Dict, xa_air_m4b_tmpl_idx(Lut, S, al_wrap((I + 2))), Labels)];
                false -> case (K =:= 78) of
                    true -> [46, xa_air_m4b_tmpl_int(S, al_wrap((I + 2)), J)];
                    false -> case (K =:= 83) of
                        true -> [48, xa_air_m4b_tmpl_bytes(Lut, S, al_wrap((I + 2)), J)];
                        false -> case (K =:= 90) of
                            true -> [49, xa_air_m4b_tmpl_num(S, al_wrap((I + 2)), J)];
                            false -> xa_air_m4b_tmpl_corrupt()
                        end
                    end
                end
            end
        end
    end.

%% Append a record's static data items to the module in order, as the live compile does. Returns (i . mod).
xa_air_m4b_tmpl_data(Lut, S, I, End, Dict, Labels, Mod) ->
    case ((I >= End) orelse (not (al_at(S, I) =:= 46))) of
        true -> al_cons(I, Mod);
        false ->
            J = xa_air_m4b_tmpl_tok_end(S, I, End),
            xa_air_m4b_tmpl_data(
                Lut,
                S,
                al_wrap((J + 1)),
                End,
                Dict,
                Labels,
                xa_cmod_emit_data(xa_air_m4b_tmpl_data_ins(Lut, S, I, J, Dict, Labels), Mod)
            )
    end.

%% Locate the end of the optional dependency token at record offset i.
xa_air_m4b_tmpl_skip_deps(S, I, End) ->
    case ((I < End) andalso (al_at(S, I) =:= 94)) of
        true -> al_wrap((xa_air_m4b_tmpl_tok_end(S, I, End) + 1));
        false -> I
    end.

%% Return the end of the token at i, its next space or newline byte (every table line ends with a newline), without
%% scanning the rest of a long record line.
xa_air_m4b_tmpl_tok_end_nl(S, I) ->
    C = al_at(S, I),
    case ((C =:= 32) orelse (C =:= 10)) of
        true -> I;
        false -> xa_air_m4b_tmpl_tok_end_nl(S, al_wrap((I + 1)))
    end.

%% Prepend decoded dependencies to the link worklist; all tokens are compiler-generated label indices.
xa_air_m4b_tmpl_push_deps(Lut, Dict, S, I, End, Wl) ->
    case (I =:= End) of
        true -> Wl;
        false -> case (al_wrap((I + 2)) > End) of
            true -> xa_air_m4b_tmpl_corrupt();
            false -> xa_air_m4b_tmpl_push_deps(
                Lut,
                Dict,
                S,
                al_wrap((I + 2)),
                End,
                al_cons(al_at(Dict, xa_air_m4b_tmpl_idx(Lut, S, I)), Wl)
            )
        end
    end.

%% Read a routine's target-specific dependency prefix without decoding code, data, or events.
%% A missing record/prefix (live bootstrap or an older table) requires the raw-body scanner.
xa_air_m4b_tmpl_deps(Index, Name, Wl) ->
    Start = case (Index =:= nil orelse Index =:= []) of
        true -> nil;
        false -> xa_sb_get_val(Name, al_at(Index, 3))
    end,
    case (Start =:= nil orelse Start =:= []) of
        true -> nil;
        false -> xa_air_m4b_tmpl_start_deps(Index, Start, Wl)
    end.

%% Prepend the dependency prefix of the record packed in `start` to wl, returning (t . wl1), or nil without a prefix.
xa_air_m4b_tmpl_start_deps(Index, Start, Wl) ->
    Sub = al_at(al_at(Index, 0), (Start band 15)),
    S = al_at(Sub, 0),
    H = xa_air_m4b_tmpl_tok_end_nl(S, al_wrap(((Start bsr 4) + 3))),
    case ((al_at(S, H) =:= 32) andalso (al_at(S, al_wrap((H + 1))) =:= 94)) of
        true ->
            al_cons(true, xa_air_m4b_tmpl_push_deps(
    al_at(Index, 4),
    al_at(Sub, 1),
    S,
    al_wrap((H + 2)),
    xa_air_m4b_tmpl_tok_end_nl(S, al_wrap((H + 1))),
    Wl
));
        false -> nil
    end.

%% Add the ~CANON ALIAS tokens of a link line, from the delimiter at i (a space, or the line's newline) on, to the
%% alias -> routine map acc.
xa_air_m4b_tmpl_link_aliases(Lut, Dict, S, I, Acc) ->
    case (al_at(S, I) =:= 10) of
        true -> Acc;
        false ->
            J = xa_air_m4b_tmpl_tok_end_nl(S, al_wrap((I + 1))),
            case ((al_wrap((J - I)) =:= 6) andalso (al_at(S, al_wrap((I + 1))) =:= 126)) of
                true ->
                    xa_air_m4b_tmpl_link_aliases(
                        Lut,
                        Dict,
                        S,
                        J,
                        xa_sb_put(
                            al_at(Dict, xa_air_m4b_tmpl_idx(Lut, S, al_wrap((I + 4)))),
                            al_at(Dict, xa_air_m4b_tmpl_idx(Lut, S, al_wrap((I + 2)))),
                            Acc
                        )
                    );
                false -> xa_air_m4b_tmpl_corrupt()
            end
    end.

%% Collect every shard's link line from shard k on: (merged-order routine names, reversed . alias map), or nil when a
%% shard has none (a stubbed live-path or older table), so the caller falls back to the raw routine forms.
xa_air_m4b_tmpl_link_info(Index, K, Names, Als) ->
    Subs = al_at(Index, 0),
    case (K >= al_len(Subs)) of
        true -> al_cons(Names, Als);
        false ->
            Sub = al_at(Subs, K),
            Lk = case (al_len(Sub) > 3) of
                true -> al_at(Sub, 3);
                false -> -1
            end,
            case (Lk < 0) of
                true -> nil;
                false ->
                    S = al_at(Sub, 0),
                    E = xa_air_m4b_tmpl_tok_end_nl(S, al_wrap((Lk + 1))),
                    xa_air_m4b_tmpl_link_info(
                        Index,
                        al_wrap((K + 1)),
                        xa_air_m4b_tmpl_push_deps(al_at(Index, 4), al_at(Sub, 1), S, al_wrap((Lk + 1)), E, Names),
                        xa_air_m4b_tmpl_link_aliases(al_at(Index, 4), al_at(Sub, 1), S, E, Als)
                    )
            end
    end.

%% Fail back to live runtime lowering until all alternatives are represented in the template shards.
% local
xa_air_m4b_tmpl_have_jit_alts_p(Alts, Recs) ->
    case (Alts =:= nil orelse Alts =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_sb_has_p(cdar(Alts), Recs)) of
                true ->
                    xa_air_m4b_tmpl_have_jit_alts_p(al_cdr(Alts), Recs);
                false -> nil
            end
    end.

%% Return (routine-names aliases records), binding the given alias list `alts` when non-nil and present in shards.
xa_air_m4b_tmpl_standalone_link_info_alts(Index, Alts) ->
    Li = xa_air_m4b_tmpl_link_info(Index, 0, nil, #{}),
    Recs = al_at(Index, 3),
    case (Li =:= nil orelse Li =:= []) of
        true -> nil;
        false -> case (Alts =:= nil orelse Alts =:= []) of
            true -> [al_car(Li), al_cdr(Li), Recs];
            false -> case al_truthy(xa_air_m4b_tmpl_have_jit_alts_p(Alts, Recs)) of
                true -> Link = xa_air_rt_standalone_jit_aliases(Alts, Recs, al_cdr(Li)),
                [al_car(Li), al_cdr(Link), al_car(Link)];
                false -> nil
            end
        end
    end.

%% Return (routine-names aliases records), optionally binding the compact static alternatives.
xa_air_m4b_tmpl_standalone_link_info(Index, CompactP) ->
    xa_air_m4b_tmpl_standalone_link_info_alts(
        Index,
        case al_truthy(CompactP) of
            true -> xa_air_rt_standalone_jit_alts();
            false -> nil
        end
    ).

%% Emit original runtime entry labels for the alternatives reached by the standalone dependency walk.
xa_air_m4b_standalone_jit_stubs(Alts, RtNames, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> Acc;
        false ->
            Edge = al_car(Alts),
            A = case al_truthy(xa_sb_has_p(al_cdr(Edge), RtNames)) of
                true -> xa_asm(Acc, label(al_car(Edge)), jmp(al_cdr(Edge)));
                false -> Acc
            end,
            xa_air_m4b_standalone_jit_stubs(al_cdr(Alts), RtNames, A)
    end.

%% Prepend the routine names starting with rt_err_ (runtime error entry points every shaken runtime keeps) onto acc.
xa_air_m4b_tmpl_err_roots(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            xa_air_m4b_tmpl_err_roots(
                al_cdr(Names),
                case al_truthy(string_eq_at(al_car(Names), 0, "rt_err_")) of
                    true -> al_cons(al_car(Names), Acc);
                    false -> Acc
                end
            )
    end.

%% Raw runtime reachability from template dependency prefixes alone, reaching the same set as
%% xa-air-rt-raw-worklist-indexed: a name is a routine when the -O1 record map recs holds it, an alias in als stands for
%% its routine, and an rt_clo_* label reaches its builtin's target. Returns the visited set (routine names plus the
%% other labels they reference, for static-data liveness), or nil when a reached routine has no dependency prefix.
xa_air_m4b_tmpl_reach(Wl, Visited, Recs, Als, BcloTbl, Index) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Visited;
        false ->
            Sym = al_car(Wl),
            Rest = al_cdr(Wl),
            case ((not is_list(Sym)) orelse al_truthy(xa_sb_has_p(Sym, Visited))) of
                true -> xa_air_m4b_tmpl_reach(Rest, Visited, Recs, Als, BcloTbl, Index);
                false ->
                    Start0 = xa_sb_get_val(Sym, Recs),
                    Canon = case (Start0 =:= nil orelse Start0 =:= []) of
                        true -> xa_sb_get_val(Sym, Als);
                        false -> nil
                    end,
                    Key = case (Canon =:= nil orelse Canon =:= []) of
                        true -> Sym;
                        false -> Canon
                    end,
                    Start = case (Canon =:= nil orelse Canon =:= []) of
                        true -> Start0;
                        false -> xa_sb_get_val(Canon, Recs)
                    end,
                    case ((not (Canon =:= nil orelse Canon =:= [])) andalso al_truthy(xa_sb_has_p(Key, Visited))) of
                        true -> xa_air_m4b_tmpl_reach(Rest, Visited, Recs, Als, BcloTbl, Index);
                        false -> case (Start =:= nil orelse Start =:= []) of
                            true -> Clo = case al_truthy(string_eq_at(Key, 0, "rt_clo_")) of
                                true -> xa_sb_get_val(Key, BcloTbl);
                                false -> nil
                            end,
                            Rest1 = case (Clo =:= nil orelse Clo =:= []) of
                                true -> xa_air_rt_tramp_deps(Key, Rest);
                                false -> al_cons(al_car(Clo), Rest)
                            end,
                            xa_air_m4b_tmpl_reach(Rest1, xa_sb_put(Key, true, Visited), Recs, Als, BcloTbl, Index);
                            false -> Deps = xa_air_m4b_tmpl_start_deps(Index, Start, Rest),
                            case (Deps =:= nil orelse Deps =:= []) of
                                true -> nil;
                                false -> xa_air_m4b_tmpl_reach(al_cdr(Deps), xa_sb_put(Key, true, Visited), Recs, Als, BcloTbl, Index)
                            end
                        end
                    end
            end
    end.

%% Keep the reached routines of the reversed merged-order name list in forward merged order. Returns nil when a reached
%% routine has no -O1 record, so it would have to be lowered live from its raw form.
xa_air_m4b_tmpl_kept(Rnames, Visited, Recs, Acc) ->
    case (Rnames =:= nil orelse Rnames =:= []) of
        true -> Acc;
        false -> case (not al_truthy(xa_sb_has_p(al_car(Rnames), Visited))) of
            true -> xa_air_m4b_tmpl_kept(al_cdr(Rnames), Visited, Recs, Acc);
            false -> case al_truthy(xa_sb_has_p(al_car(Rnames), Recs)) of
                true -> xa_air_m4b_tmpl_kept(al_cdr(Rnames), Visited, Recs, al_cons(al_car(Rnames), Acc));
                false -> nil
            end
        end
    end.

%% Append a record's code runs, pool pieces and deferred rel32 references at the chunk position, reading the labels
%% and pool of the record's own shard sub-index. Returns (pos . acc).
xa_air_m4b_tmpl_code(Lut, S, I, End, Sub, Pos, Labels, Acc) ->
    case (I >= End) of
        true -> al_cons(Pos, Acc);
        false ->
            J = xa_air_m4b_tmpl_tok_end(S, I, End),
            C = al_at(S, I),
            case (C =:= 64) of
                true -> case (al_wrap((J - I)) =:= 3) of
                    true ->
                        Label = xa_air_m4b_tmpl_label(al_at(Sub, 1), xa_air_m4b_tmpl_idx(Lut, S, al_wrap((I + 1))), Labels),
                        Next = al_wrap((Pos + 4)),
                        xa_air_m4b_tmpl_code(
                            Lut,
                            S,
                            al_wrap((J + 1)),
                            End,
                            Sub,
                            Next,
                            Labels,
                            al_cons(al_cons(Label, Next), Acc)
                        );
                    false -> xa_air_m4b_tmpl_corrupt()
                end;
                false -> case (C =:= 35) of
                    true -> case (al_wrap((J - I)) =:= 3) of
                        true ->
                            Piece = al_at(al_at(Sub, 2), xa_air_m4b_tmpl_idx(Lut, S, al_wrap((I + 1)))),
                            xa_air_m4b_tmpl_code(
                                Lut,
                                S,
                                al_wrap((J + 1)),
                                End,
                                Sub,
                                al_wrap((Pos + al_car(Piece))),
                                Labels,
                                xa_rev_prepend(al_cdr(Piece), Acc)
                            );
                        false -> xa_air_m4b_tmpl_corrupt()
                    end;
                    false -> xa_air_m4b_tmpl_code(
                        Lut,
                        S,
                        al_wrap((J + 1)),
                        End,
                        Sub,
                        al_wrap((Pos + xa_air_m4b_tmpl_run_len(I, J))),
                        Labels,
                        xa_air_m4b_tmpl_run(Lut, S, I, J, Acc)
                    )
                end
            end
    end.

%% Link the record packed in `start` into a runtime worker's chunk, with the same stream, labels, definitions,
%% interned strings, quotes, static data and label-id counter as live emission of the routine. The low 4 bits of
%% `start` select the shard sub-index and the rest is the record's byte offset in it. Returns (mod sst sdefs bclos).
xa_air_m4b_tmpl_link(Index, Start, Mod, Sst, Sdefs) ->
    Sub = al_at(al_at(Index, 0), (Start band 15)),
    S = al_at(Sub, 0),
    Dict = al_at(Sub, 1),
    Lut = al_at(Index, 4),
    Off = (Start bsr 4),
    End = string_find(S, "\n", Off),
    H = al_wrap((Off + 3)),
    Hend = xa_air_m4b_tmpl_tok_end(S, H, End),
    Kind = al_at(S, H),
    Ev = xa_air_m4b_tmpl_events(
        Lut,
        S,
        xa_air_m4b_tmpl_skip_deps(S, al_wrap((Hend + 1)), End),
        End,
        Dict,
        1,
        Mod,
        nil
    ),
    Labels = al_nth(2, Ev),
    Bc = xa_air_m4b_tmpl_bclos(Lut, S, al_car(Ev), End, Dict, nil),
    Sst1 = xa_air_m4b_tmpl_align_ak(
        Sst,
        case (Kind =:= 66) of
            true -> 32;
            false -> case (Kind =:= 65) of
                true -> 16;
                false -> case (Kind =:= 85) of
                    true -> 0;
                    false -> xa_air_m4b_tmpl_corrupt()
                end
            end
        end,
        Mod
    ),
    Pos = al_car(Sst1),
    Df = xa_air_m4b_tmpl_defs(Lut, S, al_car(Bc), End, Dict, Labels, Pos, al_nth(1, Sst1), Sdefs),
    Dt = xa_air_m4b_tmpl_data(Lut, S, al_car(Df), End, Dict, Labels, al_nth(1, Ev)),
    Code = xa_air_m4b_tmpl_code(Lut, S, al_car(Dt), End, Sub, Pos, Labels, al_nth(2, Sst1)),
    M1 = al_cdr(Dt),
    Gap = al_wrap((xa_air_m4b_tmpl_num(S, al_wrap((H + 1)), Hend) - al_nth(3, Ev))),
    case (Gap < 0) of
        true -> xa_air_m4b_tmpl_corrupt();
        false ->
            [
                xa_air_m4b_cmod_set_id(M1, al_wrap((xa_cmod_xcmid(M1) + Gap))),
                [al_car(Code), al_nth(1, Df), al_cdr(Code)],
                al_nth(2, Df),
                al_cdr(Bc)
            ]
    end.

%% Return every generated shard table in the order the packed record starts number them: one shard per portable
%% runtime source module, so a regeneration rewrites only the shards whose routines changed.
xa_air_m4b_tmpl_texts() ->
    [
        xa_air_m4b_tmpl_text_core(),
        xa_air_m4b_tmpl_text_num(),
        xa_air_m4b_tmpl_text_data(),
        xa_air_m4b_tmpl_text_sys(),
        xa_air_m4b_tmpl_text_sb(),
        xa_air_m4b_tmpl_text_par(),
        xa_air_m4b_tmpl_text_pal()
    ].

%% Test whether any shard still holds a table, so a stubbed (all-empty) build lowers every routine live.
xa_air_m4b_tmpl_any_text_p(Texts) ->
    case (Texts =:= nil orelse Texts =:= []) of
        true -> nil;
        false -> case (al_len(al_car(Texts)) > 0) of
            true -> true;
            false -> xa_air_m4b_tmpl_any_text_p(al_cdr(Texts))
        end
    end.

%% Test whether an air-m4b compile can link preassembled records instead of lowering the whole runtime.
xa_air_m4b_tmpl_have_p() ->
    xa_air_m4b_tmpl_any_text_p(xa_air_m4b_tmpl_texts()).

%% An xa-jit-call reference by itself does not make a standalone ELF a JIT host. It checks the
%% immutable export table for xa-jit-compile BEFORE building or consuming the runtime symbol table.
%% Keep the builtin itself (and its diagnostic) via normal reachability. Any compiler hook or other
%% JIT/sandbox capability still takes the full-runtime path.
xa_air_m4b_full_runtime_ref_p(Ref) ->
    case al_truthy(xa_air_rt_jit_ref_p(Ref)) of
        true ->
            ((not (Ref =:= "rt_b_xa_jit_call")) andalso (not (Ref =:= "rt_clo_xa_jit_call")));
        false -> nil
    end.

%% Detect runtime references that require the reflective export table, not just a JIT-related name.
xa_air_m4b_any_full_runtime_ref_p(Refs) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_m4b_full_runtime_ref_p(al_car(Refs))) of
            true -> true;
            false -> xa_air_m4b_any_full_runtime_ref_p(al_cdr(Refs))
        end
    end.

%% Use the same policy in unfused AIR-L compiles, retaining the full set for embedded compiler hooks.
xa_air_m4b_mod_uses_jit_p(Lmod, Bclos) ->
    case xa_air_rt_any_jit_fn_p(xa_air_mod_funcs(Lmod)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_air_m4b_any_full_runtime_ref_p(xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(Lmod), nil)) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_air_m4b_any_full_runtime_ref_p(Bclos)
            end
    end.

%% Preserve the no-compiler --jit-aln diagnostic for a binary that refers to xa-jit-call but cannot host JIT.
%% A plain call cannot launch an isolated worker; the actual isolated builtin roots its worker separately.
xa_air_m4b_unbacked_jit_roots(Refs, Bclos, Roots, CompactP) ->
    case (al_truthy(xa_air_rt_m4b_str_in_p("rt_b_xa_jit_call", Refs)) orelse
        al_truthy(xa_air_rt_m4b_str_in_p("rt_clo_xa_jit_call", Bclos))) of
        true ->
            al_cons("rt_w2s_jit_cli_exec", case al_truthy(CompactP) of
    true -> Roots;
    false -> al_cons("rt_w2s_jit_cli_cleanup", Roots)
end);
        false -> Roots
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

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_f64(X) when is_float(X) -> X;
al_f64(X) when is_integer(X) ->
    try float(X)
    catch
        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;
        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end
    end;
al_f64(S) when is_list(S) ->
    case string:to_float(S) of
        {F, _} when is_float(F) -> F;
        _ -> al_f64(al_int(S))
    end.

