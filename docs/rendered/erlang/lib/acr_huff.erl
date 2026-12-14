% [Alien pure view (erlang) | 16 fns, 2 structs | 0 effectful]
-module(acr_huff).
-export([acr_huff_build_table/0, acr_huff_encode_with/2, acr_huff_encode/1, acr_huff_decode_range_with/5, acr_huff_decode_limit/2, acr_huff_decode/1]).

%% Precomputed canonical RFC 7541 Appendix B encode codewords and binary decode trie.
-record(hufftable, {codes, lens, left, right, syms}).

%% Mutable-style accumulator record passed while building the 520-node Huffman decode trie.
-record(hufftrieacc, {left, right, syms, alloc}).

% module acr_huff

make_hufftable(Codes, Lens, Left, Right, Syms) -> #hufftable{codes = Codes, lens = Lens, left = Left, right = Right, syms = Syms}.
hufftable_p(X) -> is_record(X, hufftable).
hufftable_codes(#hufftable{codes = Val}) -> Val.
hufftable_with_codes(Rec, Val) -> Rec#hufftable{codes = Val}.
hufftable_lens(#hufftable{lens = Val}) -> Val.
hufftable_with_lens(Rec, Val) -> Rec#hufftable{lens = Val}.
hufftable_left(#hufftable{left = Val}) -> Val.
hufftable_with_left(Rec, Val) -> Rec#hufftable{left = Val}.
hufftable_right(#hufftable{right = Val}) -> Val.
hufftable_with_right(Rec, Val) -> Rec#hufftable{right = Val}.
hufftable_syms(#hufftable{syms = Val}) -> Val.
hufftable_with_syms(Rec, Val) -> Rec#hufftable{syms = Val}.

make_hufftrieacc(Left, Right, Syms, Alloc) -> #hufftrieacc{left = Left, right = Right, syms = Syms, alloc = Alloc}.
hufftrieacc_p(X) -> is_record(X, hufftrieacc).
hufftrieacc_left(#hufftrieacc{left = Val}) -> Val.
hufftrieacc_with_left(Rec, Val) -> Rec#hufftrieacc{left = Val}.
hufftrieacc_right(#hufftrieacc{right = Val}) -> Val.
hufftrieacc_with_right(Rec, Val) -> Rec#hufftrieacc{right = Val}.
hufftrieacc_syms(#hufftrieacc{syms = Val}) -> Val.
hufftrieacc_with_syms(Rec, Val) -> Rec#hufftrieacc{syms = Val}.
hufftrieacc_alloc(#hufftrieacc{alloc = Val}) -> Val.
hufftrieacc_with_alloc(Rec, Val) -> Rec#hufftrieacc{alloc = Val}.

%% Return the 257-element RFC 7541 Appendix B Huffman code bit-length vector (0..255 + EOS=256).
% local
% -spec huff_bitlens_vec() -> list(integer()).
huff_bitlens_vec() ->
    al_vec([
        13,
        23,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        24,
        30,
        28,
        28,
        30,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        30,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        28,
        6,
        10,
        10,
        12,
        13,
        6,
        8,
        11,
        10,
        10,
        8,
        11,
        8,
        6,
        6,
        6,
        5,
        5,
        5,
        6,
        6,
        6,
        6,
        6,
        6,
        6,
        7,
        8,
        15,
        6,
        12,
        10,
        13,
        6,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        7,
        8,
        7,
        8,
        13,
        19,
        13,
        14,
        6,
        15,
        5,
        6,
        5,
        6,
        5,
        6,
        6,
        6,
        5,
        7,
        7,
        6,
        6,
        6,
        5,
        6,
        7,
        6,
        5,
        5,
        6,
        7,
        7,
        7,
        7,
        7,
        15,
        11,
        14,
        13,
        28,
        20,
        22,
        20,
        20,
        22,
        22,
        22,
        23,
        22,
        23,
        23,
        23,
        23,
        23,
        24,
        23,
        24,
        24,
        22,
        23,
        24,
        23,
        23,
        23,
        23,
        21,
        22,
        23,
        22,
        23,
        23,
        24,
        22,
        21,
        20,
        22,
        22,
        23,
        23,
        21,
        23,
        22,
        22,
        24,
        21,
        22,
        23,
        23,
        21,
        21,
        22,
        21,
        23,
        22,
        23,
        23,
        20,
        22,
        22,
        22,
        23,
        22,
        22,
        23,
        26,
        26,
        20,
        19,
        22,
        23,
        22,
        25,
        26,
        26,
        26,
        27,
        27,
        26,
        24,
        25,
        19,
        21,
        26,
        27,
        27,
        26,
        27,
        24,
        21,
        21,
        26,
        26,
        28,
        27,
        27,
        27,
        20,
        24,
        20,
        21,
        22,
        21,
        21,
        23,
        22,
        22,
        25,
        25,
        24,
        24,
        26,
        23,
        26,
        27,
        26,
        26,
        27,
        27,
        27,
        27,
        27,
        28,
        27,
        27,
        27,
        27,
        27,
        26,
        30
    ]).

%% Swap the 4 bytes of an unsigned 32-bit word between big-endian and little-endian order.
% local
% -spec swap_u32(integer()) -> integer().
swap_u32(W) ->
    ((al_wrap(((W band 255) bsl 24)) bor al_wrap((((W bsr 8) band 255) bsl 16))) bor (al_wrap((((W bsr 16) band 255) bsl 8)) bor ((W bsr 24) band 255))).

%% Encode an unsigned 32-bit word as 4 big-endian bytes.
% local
% -spec u32_be(integer()) -> string().
u32_be(W) ->
    bytes_u32(swap_u32(W)).

%% Count how many Huffman symbols occupy each bit length 1..30.
% local
% -spec huff_count_lens(list(integer()), integer(), list(integer())) -> list(integer()).
huff_count_lens(Lens, I, Counts) ->
    case (I >= 257) of
        true -> Counts;
        false ->
            Bl = al_at(Lens, I),
            C1 = i64_vec_set(Counts, Bl, al_wrap((al_at(Counts, Bl) + 1))),
            huff_count_lens(Lens, al_wrap((I + 1)), C1)
    end.

%% Compute the starting canonical Huffman codeword for each bit length 1..30.
% local
% -spec huff_next_codes(list(integer()), integer(), integer(), list(integer())) -> list(integer()).
huff_next_codes(Counts, Bl, Code, NextC) ->
    case (Bl > 30) of
        true -> NextC;
        false ->
            Nc = al_wrap((al_wrap((Code + al_at(Counts, al_wrap((Bl - 1))))) bsl 1)),
            NextC1 = i64_vec_set(NextC, Bl, Nc),
            huff_next_codes(Counts, al_wrap((Bl + 1)), Nc, NextC1)
    end.

%% Assign canonical Huffman codewords for symbols 0..256 in ascending symbol order.
% local
% -spec huff_assign_codes(list(integer()), list(integer()), integer(), list(integer())) -> list(integer()).
huff_assign_codes(Lens, NextC, I, Codes) ->
    case (I >= 257) of
        true -> Codes;
        false ->
            Bl = al_at(Lens, I),
            C = al_at(NextC, Bl),
            Codes1 = i64_vec_set(Codes, I, C),
            NextC1 = i64_vec_set(NextC, Bl, al_wrap((C + 1))),
            huff_assign_codes(Lens, NextC1, al_wrap((I + 1)), Codes1)
    end.

%% Insert one symbol codeword into the binary Huffman decode trie.
% local
% -spec huff_trie_insert_bits(list(integer()), list(integer()), list(integer()), integer(), integer(), integer(), integer(), integer()) -> hufftrieacc().
huff_trie_insert_bits(Left, Right, Syms, Node, Code, BitIdx, Sym, Alloc) ->
    case (BitIdx < 0) of
        true -> make_hufftrieacc(Left, Right, i64_vec_set(Syms, Node, Sym), Alloc);
        false ->
            B = ((Code bsr (BitIdx band 63)) band 1),
            Child = case (B =:= 0) of
                true -> al_at(Left, Node);
                false -> al_at(Right, Node)
            end,
            case (Child >= 0) of
                true -> huff_trie_insert_bits(Left, Right, Syms, Child, Code, al_wrap((BitIdx - 1)), Sym, Alloc);
                false ->
                    Nn = Alloc,
                    case (B =:= 0) of
                        true ->
                            huff_trie_insert_bits(
                                i64_vec_set(Left, Node, Nn),
                                Right,
                                Syms,
                                Nn,
                                Code,
                                al_wrap((BitIdx - 1)),
                                Sym,
                                al_wrap((Alloc + 1))
                            );
                        false ->
                            huff_trie_insert_bits(
                                Left,
                                i64_vec_set(Right, Node, Nn),
                                Syms,
                                Nn,
                                Code,
                                al_wrap((BitIdx - 1)),
                                Sym,
                                al_wrap((Alloc + 1))
                            )
                    end
            end
    end.

%% Populate the binary decode trie for all 257 RFC 7541 Appendix B symbols.
% local
% -spec huff_trie_build(list(integer()), list(integer()), list(integer()), list(integer()), list(integer()), integer(), integer()) -> hufftrieacc().
huff_trie_build(Codes, Lens, Left, Right, Syms, I, Alloc) ->
    case (I >= 257) of
        true -> make_hufftrieacc(Left, Right, Syms, Alloc);
        false ->
            Acc1 = huff_trie_insert_bits(
                Left,
                Right,
                Syms,
                0,
                al_at(Codes, I),
                al_wrap((al_at(Lens, I) - 1)),
                I,
                Alloc
            ),
            huff_trie_build(
                Codes,
                Lens,
                hufftrieacc_left(Acc1),
                hufftrieacc_right(Acc1),
                hufftrieacc_syms(Acc1),
                al_wrap((I + 1)),
                hufftrieacc_alloc(Acc1)
            )
    end.

%% Build the complete RFC 7541 Appendix B Huffman encode/decode table.
% -spec acr_huff_build_table() -> hufftable().
acr_huff_build_table() ->
    Lens = huff_bitlens_vec(),
    Counts = huff_count_lens(Lens, 0, al_vec(lists:duplicate(32, 0))),
    NextC = huff_next_codes(Counts, 1, 0, al_vec(lists:duplicate(32, 0))),
    Codes = huff_assign_codes(Lens, NextC, 0, al_vec(lists:duplicate(257, 0))),
    Tacc = huff_trie_build(
        Codes,
        Lens,
        al_vec(lists:duplicate(520, -1)),
        al_vec(lists:duplicate(520, -1)),
        al_vec(lists:duplicate(520, -1)),
        0,
        1
    ),
    make_hufftable(Codes, Lens, hufftrieacc_left(Tacc), hufftrieacc_right(Tacc), hufftrieacc_syms(Tacc)).

%% Encode raw bytes into RFC 7541 Appendix B Huffman bits using a single !strbuf (self-tail-recursive for O(1)
%% Wasm32 stack; drains bytes before each codeword so nbits stays strictly in 0..7 and nb1 <= 37 << 60).
% local
% !unique: Sb: !strbuf
% -spec huff_encode_loop(string(), integer(), integer(), list(integer()), list(integer()), integer(), integer(), strbuf()) -> string().
huff_encode_loop(S, I, N, Codes, Lens, Acc, Nbits, Sb) ->
    case (Nbits >= 8) of
        true -> Rem = al_wrap((Nbits - 8)),
        Oct = ((Acc bsr (Rem band 63)) band 255),
        Acc1 = case (Rem =:= 0) of
            true -> 0;
            false -> (Acc band al_wrap((al_wrap((1 bsl (Rem band 63))) - 1)))
        end,
        huff_encode_loop(S, I, N, Codes, Lens, Acc1, Rem, strbuf_push_byte_bang(Sb, Oct));
        false -> case (I >= N) of
            true -> case (Nbits =:= 0) of
                true -> strbuf_to_str(Sb);
                false ->
                    Pad = al_wrap((8 - Nbits)),
                    Oct_1 = (al_wrap((Acc bsl (Pad band 63))) bor al_wrap((al_wrap((1 bsl (Pad band 63))) - 1))),
                    strbuf_to_str(strbuf_push_byte_bang(Sb, (Oct_1 band 255)))
            end;
            false -> B = al_at(S, I),
            Bl = al_at(Lens, B),
            case ((Bl < 1) orelse (Bl > 30)) of
                true -> "";
                false ->
                    Acc1_1 = (al_wrap((Acc bsl (Bl band 63))) bor al_at(Codes, B)),
                    Nb1 = al_wrap((Nbits + Bl)),
                    huff_encode_loop(S, al_wrap((I + 1)), N, Codes, Lens, Acc1_1, Nb1, Sb)
            end
        end
    end.

%% Encode s using a caller-supplied prebuilt Huffman table (fails closed to "" on malformed table).
% -spec acr_huff_encode_with(hufftable(), string()) -> string().
acr_huff_encode_with(Ht, S) ->
    Codes = hufftable_codes(Ht),
    Lens = hufftable_lens(Ht),
    case ((al_len(Codes) < 256) orelse (al_len(Lens) < 256)) of
        true -> "";
        false -> huff_encode_loop(S, 0, al_len(S), Codes, Lens, 0, 0, strbuf_new(al_len(S)))
    end.

%% Encode s using RFC 7541 Appendix B Huffman coding.
% -spec acr_huff_encode(string()) -> string().
acr_huff_encode(S) ->
    acr_huff_encode_with(acr_huff_build_table(), S).

%% Decode bits from s[start..end) into a single !strbuf while enforcing limit before each byte.
% local
% !unique: Sb: !strbuf
% -spec huff_decode_loop(string(), integer(), integer(), integer(), integer(), integer(), integer(), boolean(), list(integer()), list(integer()), list(integer()), integer(), strbuf(), integer(), integer()) -> result:result(string(), string()).
huff_decode_loop(S, I, End, Oct, BitIdx, Node, BitsInSym, AllOnes, Left, Right, Syms, Tlen, Sb, Count, Limit) ->
    case (BitIdx < 0) of
        true -> case (I >= End) of
            true ->
                case ((BitsInSym =< 7) andalso ((BitsInSym =:= 0) orelse al_truthy(AllOnes))) of
                    true -> result:ok(strbuf_to_str(Sb));
                    false -> result:err("huff: invalid RFC 7541 padding")
                end;
            false ->
                huff_decode_loop(
                    S,
                    al_wrap((I + 1)),
                    End,
                    al_at(S, I),
                    7,
                    Node,
                    BitsInSym,
                    AllOnes,
                    Left,
                    Right,
                    Syms,
                    Tlen,
                    Sb,
                    Count,
                    Limit
                )
        end;
        false -> B = ((Oct bsr (BitIdx band 63)) band 1),
        Next = case (B =:= 0) of
            true -> al_at(Left, Node);
            false -> al_at(Right, Node)
        end,
        Bit1 = al_wrap((BitIdx - 1)),
        case ((Next < 0) orelse (Next >= Tlen)) of
            true -> result:err("huff: invalid codeword");
            false ->
                Symbol = al_at(Syms, Next),
                case (Symbol =:= 256) of
                    true -> result:err("huff: unexpected EOS symbol");
                    false -> case (Symbol < 0) of
                        true -> huff_decode_loop(
                            S,
                            I,
                            End,
                            Oct,
                            Bit1,
                            Next,
                            al_wrap((BitsInSym + 1)),
                            case al_truthy(AllOnes) of true -> (B =:= 1); false -> nil end,
                            Left,
                            Right,
                            Syms,
                            Tlen,
                            Sb,
                            Count,
                            Limit
                        );
                        false -> case (Symbol > 255) of
                            true -> result:err("huff: invalid Huffman table");
                            false -> case (Count >= Limit) of
                                true -> result:err("huff: decoded length exceeds budget");
                                false -> huff_decode_loop(
                                    S,
                                    I,
                                    End,
                                    Oct,
                                    Bit1,
                                    0,
                                    0,
                                    true,
                                    Left,
                                    Right,
                                    Syms,
                                    Tlen,
                                    strbuf_push_byte_bang(Sb, Symbol),
                                    al_wrap((Count + 1)),
                                    Limit
                                )
                            end
                        end
                    end
                end
        end
    end.

%% Decode a slice s[start..end) using a prebuilt table, rejecting invalid slices, tables, padding, or output > limit.
% -spec acr_huff_decode_range_with(hufftable(), string(), integer(), integer(), integer()) -> result:result(string(), string()).
acr_huff_decode_range_with(Ht, S, Start, End, Limit) ->
    Left = hufftable_left(Ht),
    Right = hufftable_right(Ht),
    Syms = hufftable_syms(Ht),
    Tlen = al_len(Left),
    case ((Start < 0) orelse (End < Start) orelse (End > al_len(S))) of
        true -> result:err("huff: invalid slice bounds");
        false -> case (Limit < 0) of
            true -> result:err("huff: negative limit");
            false -> case ((Tlen =< 0) orelse (not (al_len(Right) =:= Tlen)) orelse (not (al_len(Syms) =:= Tlen))) of
                true -> result:err("huff: invalid Huffman table");
                false -> EffLim = case (Limit > 67108864) of
                    true -> 67108864;
                    false -> Limit
                end,
                RawLen = al_wrap((End - Start)),
                InitCap = case (RawLen < EffLim) of
                    true -> RawLen;
                    false -> EffLim
                end,
                huff_decode_loop(
                    S,
                    Start,
                    End,
                    0,
                    -1,
                    0,
                    0,
                    true,
                    Left,
                    Right,
                    Syms,
                    Tlen,
                    strbuf_new(InitCap),
                    0,
                    EffLim
                )
            end
        end
    end.

%% Decode a Huffman-encoded string with an explicit decoded-byte budget limit.
% -spec acr_huff_decode_limit(string(), integer()) -> result:result(string(), string()).
acr_huff_decode_limit(S, Limit) ->
    acr_huff_decode_range_with(acr_huff_build_table(), S, 0, al_len(S), Limit).

%% Decode a Huffman-encoded string with the RFC 7541 worst-case 8/5x ceiling (<= 64 MiB).
% -spec acr_huff_decode(string()) -> string() | nil.
acr_huff_decode(S) ->
    N = al_len(S),
    MaxOut = al_wrap(al_div(al_wrap((al_wrap((N * 8)) + 4)), 5)),
    Cap = case (MaxOut > 67108864) of
        true -> 67108864;
        false -> MaxOut
    end,
    case acr_huff_decode_limit(S, Cap) of
        _ -> v;
        _ -> nil;
        _ -> nil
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

