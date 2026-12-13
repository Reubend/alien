% [Alien pure view (erlang) | 64 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1d_byte_strs_rev/2, xa_air_rt_w1d_u32s_to_le_rev/2, xa_air_rt_w1d_u32s_to_le/1, xa_air_rt_w1d_crc32c_s8_bytes/0, xa_air_rt_w1d_mask8_bytes/0, xa_air_rt_w1d_u32s_to_u64_le_rev/2, xa_air_rt_w1d_u32s_to_u64_le/1, xa_air_rt_w1d_sha_round_form/3, xa_air_rt_w1d_sha_rounds_loop/5, xa_air_rt_w1d_sha256_block_routine/0, xa_air_rt_w1d_in_list_p/2, xa_air_rt_w1d_lut256_rev/3, xa_air_rt_w1d_splats32_rev/2, xa_air_rt_w1d_hmask_rev/2, xa_air_rt_w1d_rep_rev/3, xa_air_rt_w1d_concat/1, xa_air_rt_w1d_concat_rev/2, xa_air_rt_w1d_data/0, xa_air_rt_w1d_helper_routines/0, xa_air_rt_w1d_x64_ew_routine/11, xa_air_rt_w1d_x64_subst_off/2, xa_air_rt_w1d_x64_subst_sym/3, xa_air_rt_w1d_x64_subst_sym_list/3, xa_air_rt_w1d_x64_subst_walk/3, xa_air_rt_w1d_x64_ew_routines/0, xa_air_rt_w1d_a64_shared/0, xa_air_rt_w1d_share_x64_arms/3, xa_air_rt_w1d_name_count/3, xa_air_rt_w1d_all_once_p/2, xa_air_rt_w1d_has_arm_p/2, xa_air_rt_w1d_add_a64_arm/1, xa_air_rt_w1d_x64_simd_routines/0, xa_air_rt_w1d_routines/0]).

%% Builds the raw byte table of 256 pre-allocated 1-byte Alien string heap objects (255..0)
%% so rt_d_byte_strs serves zero-allocation single-byte strings for byte and slice indexing.
xa_air_rt_w1d_byte_strs_rev(B, Acc) ->
    case (B < 0) of
        true -> Acc;
        false ->
            _Th1 = Acc,
            _Th2 = al_cons(0, _Th1),
            _Th3 = al_cons(0, _Th2),
            _Th4 = al_cons(0, _Th3),
            _Th5 = al_cons(0, _Th4),
            _Th6 = al_cons(0, _Th5),
            _Th7 = al_cons(0, _Th6),
            _Th8 = al_cons(0, _Th7),
            _Th9 = al_cons(B, _Th8),
            _Th10 = al_cons(0, _Th9),
            _Th11 = al_cons(0, _Th10),
            _Th12 = al_cons(0, _Th11),
            _Th13 = al_cons(0, _Th12),
            _Th14 = al_cons(0, _Th13),
            _Th15 = al_cons(0, _Th14),
            _Th16 = al_cons(0, _Th15),
            _Th17 = al_cons(1, _Th16),
            _Th18 = al_cons(0, _Th17),
            _Th19 = al_cons(0, _Th18),
            _Th20 = al_cons(0, _Th19),
            _Th21 = al_cons(0, _Th20),
            _Th22 = al_cons(0, _Th21),
            _Th23 = al_cons(0, _Th22),
            _Th24 = al_cons(24, _Th23),
            _Th25 = al_cons(16, _Th24),
            xa_air_rt_w1d_byte_strs_rev((B - 1), _Th25)
    end.

%% Tail-recursively encodes 32-bit unsigned integers into reversed little-endian bytes for static tables.
xa_air_rt_w1d_u32s_to_le_rev(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            W = al_car(Xs),
            B0 = (W band 255),
            B1 = ((W bsr 8) band 255),
            B2 = ((W bsr 16) band 255),
            B3 = ((W bsr 24) band 255),
            xa_air_rt_w1d_u32s_to_le_rev(al_cdr(Xs), [B3 | [B2 | [B1 | al_cons(B0, Acc)]]])
    end.

%% Serializes a list of 32-bit unsigned constants (SHA-256 H0 and K) to little-endian raw data bytes.
xa_air_rt_w1d_u32s_to_le(Xs) ->
    lists:reverse(xa_air_rt_w1d_u32s_to_le_rev(Xs, nil)).

%% Single bit-loop computing one entry of the Castagnoli CRC32C (0x82F63B78) lookup table.
% local
xa_air_rt_w1d_crc32c_bits(C, K) ->
    case (K =< 0) of
        true -> C;
        false ->
            xa_air_rt_w1d_crc32c_bits(
                case ((C band 1) =:= 1) of
                    true -> ((C bsr 1) bxor 2197175160);
                    false -> (C bsr 1)
                end,
                al_wrap((K - 1))
            )
    end.

%% Builds the base 256-entry Castagnoli CRC32C table T0 in a fresh mutable i64-vec.
% local
xa_air_rt_w1d_crc32c_t0(I, V) ->
    case (I >= 256) of
        true -> V;
        false -> xa_air_rt_w1d_crc32c_t0(al_wrap((I + 1)), i64_vec_set(V, I, xa_air_rt_w1d_crc32c_bits(I, 8)))
    end.

%% Derives slicing-by-8 table T_k from T0 and T_{k-1}.
% local
xa_air_rt_w1d_crc32c_next(T0, Prev, I, Out) ->
    case (I >= 256) of
        true -> Out;
        false ->
            P = al_at(Prev, I),
            Nx = (al_at(T0, (P band 255)) bxor (P bsr 8)),
            xa_air_rt_w1d_crc32c_next(T0, Prev, al_wrap((I + 1)), i64_vec_set(Out, I, Nx))
    end.

%% Appends 256 u32 entries of one CRC32C table in little-endian order onto reversed byte list acc.
% local
xa_air_rt_w1d_crc32c_ser(Tbl, I, Acc) ->
    case (I >= 256) of
        true -> Acc;
        false ->
            W = al_at(Tbl, I),
            B0 = (W band 255),
            B1 = ((W bsr 8) band 255),
            B2 = ((W bsr 16) band 255),
            B3 = ((W bsr 24) band 255),
            xa_air_rt_w1d_crc32c_ser(Tbl, al_wrap((I + 1)), [B3 | [B2 | [B1 | al_cons(B0, Acc)]]])
    end.

%% Builds all 8 slicing-by-8 Castagnoli CRC32C tables (T0..T7, 8192 bytes) for static .rodata.
% local
xa_air_rt_w1d_crc32c_s8_loop(T0, Cur, K, Acc) ->
    Acc1 = xa_air_rt_w1d_crc32c_ser(Cur, 0, Acc),
    case (K >= 7) of
        true -> lists:reverse(Acc1);
        false ->
            Nxt = xa_air_rt_w1d_crc32c_next(T0, Cur, 0, al_vec(lists:duplicate(256, 0))),
            xa_air_rt_w1d_crc32c_s8_loop(T0, Nxt, al_wrap((K + 1)), Acc1)
    end.

%% Returns the 8192-byte little-endian slicing-by-8 Castagnoli CRC32C table (T0..T7).
xa_air_rt_w1d_crc32c_s8_bytes() ->
    T0 = xa_air_rt_w1d_crc32c_t0(0, al_vec(lists:duplicate(256, 0))),
    xa_air_rt_w1d_crc32c_s8_loop(T0, T0, 0, nil).

%% Builds one 8-byte row of rt_d_mask8_idx for 8-bit mask m: set bit positions 0..7 packed first, padded with 0.
% local
xa_air_rt_w1d_mask8_row(M, Bit, Cnt, Acc) ->
    case (Bit >= 8) of
        true -> xa_air_rt_w1d_mask8_pad(Cnt, Acc);
        false -> case (not (((M bsr (Bit band 63)) band 1) =:= 0)) of
            true -> xa_air_rt_w1d_mask8_row(M, al_wrap((Bit + 1)), al_wrap((Cnt + 1)), al_cons(Bit, Acc));
            false -> xa_air_rt_w1d_mask8_row(M, al_wrap((Bit + 1)), Cnt, Acc)
        end
    end.

%% Pads a reversed mask8 row to 8 bytes with trailing 0s.
% local
xa_air_rt_w1d_mask8_pad(Cnt, Acc) ->
    case (Cnt >= 8) of
        true -> Acc;
        false -> xa_air_rt_w1d_mask8_pad(al_wrap((Cnt + 1)), al_cons(0, Acc))
    end.

%% Builds the 2048-byte static LUT rt_d_mask8_idx (256 x 8 bytes) for branchless AVX2 mask unpacking.
% local
xa_air_rt_w1d_mask8_bytes_loop(M, Acc) ->
    case (M >= 256) of
        true -> lists:reverse(Acc);
        false -> xa_air_rt_w1d_mask8_bytes_loop(al_wrap((M + 1)), xa_air_rt_w1d_mask8_row(M, 0, 0, Acc))
    end.

%% Returns the 2048-byte static LUT rt_d_mask8_idx mapping each 8-bit mask to 8 packed lane indices.
xa_air_rt_w1d_mask8_bytes() ->
    xa_air_rt_w1d_mask8_bytes_loop(0, nil).

%% Tail-recursively zero-extends 32-bit constants to 64-bit little-endian bytes in reverse order.
xa_air_rt_w1d_u32s_to_u64_le_rev(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            W = al_car(Xs),
            B0 = (W band 255),
            B1 = ((W bsr 8) band 255),
            B2 = ((W bsr 16) band 255),
            B3 = ((W bsr 24) band 255),
            xa_air_rt_w1d_u32s_to_u64_le_rev(
                al_cdr(Xs),
                [0 | [0 | [0 | [0 | [B3 | [B2 | [B1 | al_cons(B0, Acc)]]]]]]]
            )
    end.

%% Zero-extends SHA-256 round constants to 64-bit little-endian slots for unextended i64 loads.
xa_air_rt_w1d_u32s_to_u64_le(Xs) ->
    lists:reverse(xa_air_rt_w1d_u32s_to_u64_le_rev(Xs, nil)).

%% Generates one unrolled Alien-S v2 SHA-256 compression round, reading bswapped input pairs
%% for rounds 0..15 or expanding the message schedule W[t] on the fly for rounds 16..63.
xa_air_rt_w1d_sha_round_form(Idx, IsSched, Stvars) ->
    Va = al_nth(0, Stvars),
    Vb = al_nth(1, Stvars),
    Vc = al_nth(2, Stvars),
    Vd = al_nth(3, Stvars),
    Ve = al_nth(4, Stvars),
    Vf = al_nth(5, Stvars),
    Vg = al_nth(6, Stvars),
    Vh = al_nth(7, Stvars),
    Koff = (Idx * 8),
    Wbind = case al_truthy(IsSched) of
        true ->
            M15 = (-60 + (Idx * 4)),
            M2 = (-8 + (Idx * 4)),
            M16 = (-64 + (Idx * 4)),
            M7 = (-28 + (Idx * 4)),
            [
                [x15, i64, [zext, i64, [load, i32, wp, M15]]],
                [x2, i64, [zext, i64, [load, i32, wp, M2]]],
                [
                    w0,
                    i64,
                    [
                        '+',
                        [zext, i64, [load, i32, wp, M16]],
                        ['xor', [rotr32, x15, 7], [rotr32, x15, 18], [shr, x15, 3]],
                        [zext, i64, [load, i32, wp, M7]],
                        ['xor', [rotr32, x2, 17], [rotr32, x2, 19], [shr, x2, 10]]
                    ]
                ],
                [t1, i64, ['+', Vh, ['xor', [rotr32, Ve, 6], [rotr32, Ve, 11], [rotr32, Ve, 25]]]]
            ];
        false ->
            Wexpr = case (Idx =:= 0) of
                true -> [shr, q01, 32];
                false -> case (Idx =:= 1) of
                    true -> q01;
                    false -> case (Idx =:= 2) of
                        true -> [shr, q23, 32];
                        false -> q23
                    end
                end
            end,
            [
                [w0, i64, Wexpr],
                [t1, i64, ['+', Vh, ['xor', [rotr32, Ve, 6], [rotr32, Ve, 11], [rotr32, Ve, 25]]]]
            ]
    end,
    [
        'let*',
        Wbind,
        [store, i32, wp, (Idx * 4), [trunc, i32, w0]],
        ['set!', t1, ['+', t1, ['xor', Vg, ['and', Ve, ['xor', Vf, Vg]]]]],
        ['set!', t1, ['+', t1, [load, i64, kptr, Koff], w0]],
        ['set!', Vd, ['+', Vd, t1]],
        ['set!', t1, ['+', t1, ['xor', [rotr32, Va, 2], [rotr32, Va, 13], [rotr32, Va, 22]]]],
        ['set!', Vh, ['+', t1, ['or', ['and', Va, Vb], ['and', Vc, ['or', Va, Vb]]]]]
    ].

%% Emits consecutive unrolled SHA-256 round forms while rotating the 8 state variable names each step.
xa_air_rt_w1d_sha_rounds_loop(Idx, N, IsSched, Stvars, Acc) ->
    case (Idx >= N) of
        true -> lists:reverse(Acc);
        false ->
            Frm = xa_air_rt_w1d_sha_round_form(Idx, IsSched, Stvars),
            Nst = [
                al_nth(7, Stvars),
                al_nth(0, Stvars),
                al_nth(1, Stvars),
                al_nth(2, Stvars),
                al_nth(3, Stvars),
                al_nth(4, Stvars),
                al_nth(5, Stvars),
                al_nth(6, Stvars)
            ],
            xa_air_rt_w1d_sha_rounds_loop((Idx + 1), N, IsSched, Nst, al_cons(Frm, Acc))
    end.

%% Constructs the noguard multi-block rt_w1d_sha256_blocks_scalar(st, blk, nblks) routine with 8x-unrolled
%% 64-round compression over a stack-allocated 264-byte message schedule scratch buffer wiped once on exit.
xa_air_rt_w1d_sha256_block_routine() ->
    Stvars = [a, b, c, d, e, f, g, h],
    Stvars4 = [e, f, g, h, a, b, c, d],
    R03 = xa_air_rt_w1d_sha_rounds_loop(0, 4, nil, Stvars, nil),
    R47 = xa_air_rt_w1d_sha_rounds_loop(0, 4, nil, Stvars4, nil),
    RSched8 = xa_air_rt_w1d_sha_rounds_loop(0, 8, true, Stvars, nil),
    [
        routine,
        "rt_w1d_sha256_blocks_scalar",
        [[st, ptr], [blk, i64], [nblks, i64]],
        '->',
        nil,
        [attrs, noguard],
        ['if', ['<=', nblks, 0], [ret]],
        [
            'let',
            [[wbuf, ptr, [alloca, 264]], [bp, ptr, ['i64->ptr', blk]], [nrem, i64, nblks]],
            [store, i64, wbuf, 256, ['ptr->i64', st]],
            [
                while,
                ['>', nrem, 0],
                [
                    'let*',
                    [
                        [stp0, ptr, ['i64->ptr', [load, i64, wbuf, 256]]],
                        [kptr, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_sha_k64"]]]],
                        [wp, ptr, wbuf],
                        [a, i64, [zext, i64, [load, i32, stp0, 0]]],
                        [b, i64, [zext, i64, [load, i32, stp0, 4]]],
                        [c, i64, [zext, i64, [load, i32, stp0, 8]]],
                        [d, i64, [zext, i64, [load, i32, stp0, 12]]],
                        [e, i64, [zext, i64, [load, i32, stp0, 16]]],
                        [f, i64, [zext, i64, [load, i32, stp0, 20]]],
                        [g, i64, [zext, i64, [load, i32, stp0, 24]]],
                        [h, i64, [zext, i64, [load, i32, stp0, 28]]],
                        ['rem', i64, 2]
                    ],
                    [
                        progn,
                        [
                            while,
                            ['>', 'rem', 0],
                            [
                                progn,
                                ['let' | al_cons([[q01, i64, [bswap64, [load, i64, bp, 0]]], [q23, i64, [bswap64, [load, i64, bp, 8]]]], R03)],
                                ['set!', wp, ['ptr+', wp, 16]],
                                ['set!', kptr, ['ptr+', kptr, 32]],
                                ['let' | al_cons([[q01, i64, [bswap64, [load, i64, bp, 16]]], [q23, i64, [bswap64, [load, i64, bp, 24]]]], R47)],
                                ['set!', bp, ['ptr+', bp, 32]],
                                ['set!', wp, ['ptr+', wp, 16]],
                                ['set!', kptr, ['ptr+', kptr, 32]],
                                ['set!', 'rem', ['-', 'rem', 1]]
                            ]
                        ],
                        ['set!', 'rem', 6],
                        [
                            while,
                            ['>', 'rem', 0],
                            al_cons(progn, (RSched8 ++ [
                                ['set!', wp, ['ptr+', wp, 32]],
                                ['set!', kptr, ['ptr+', kptr, 64]],
                                ['set!', 'rem', ['-', 'rem', 1]]
                            ]))
                        ],
                        [
                            'let',
                            [[stp, ptr, ['i64->ptr', [load, i64, wbuf, 256]]]],
                            [store, i32, stp, 0, [trunc, i32, ['+', [zext, i64, [load, i32, stp, 0]], a]]],
                            [store, i32, stp, 4, [trunc, i32, ['+', [zext, i64, [load, i32, stp, 4]], b]]],
                            [store, i32, stp, 8, [trunc, i32, ['+', [zext, i64, [load, i32, stp, 8]], c]]],
                            [store, i32, stp, 12, [trunc, i32, ['+', [zext, i64, [load, i32, stp, 12]], d]]],
                            [store, i32, stp, 16, [trunc, i32, ['+', [zext, i64, [load, i32, stp, 16]], e]]],
                            [store, i32, stp, 20, [trunc, i32, ['+', [zext, i64, [load, i32, stp, 20]], f]]],
                            [store, i32, stp, 24, [trunc, i32, ['+', [zext, i64, [load, i32, stp, 24]], g]]],
                            [store, i32, stp, 28, [trunc, i32, ['+', [zext, i64, [load, i32, stp, 28]], h]]]
                        ],
                        ['set!', nrem, ['-', nrem, 1]]
                    ]
                ]
            ],
            [
                'let',
                [[wbase, i64, ['ptr->i64', wbuf]], [wi, i64, 0]],
                [
                    while,
                    ['<', wi, 264],
                    ['store-rel', i64, ['i64->ptr', ['+', wbase, wi]], 0, 0],
                    ['set!', wi, ['+', wi, 8]]
                ]
            ],
            [fence]
        ]
    ].

%% Stage-0 tail-recursive membership test used when constructing static 256-byte lookup tables.
xa_air_rt_w1d_in_list_p(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (X =:= al_car(Xs)) of
            true -> true;
            false -> xa_air_rt_w1d_in_list_p(X, al_cdr(Xs))
        end
    end.

%% Builds a 256-byte 0/1 classification LUT (whitespace or S-exp delimiters) in reverse countdown order.
xa_air_rt_w1d_lut256_rev(I, Vals, Acc) ->
    case (I < 0) of
        true -> Acc;
        false ->
            V = case al_truthy(xa_air_rt_w1d_in_list_p(I, Vals)) of
                true -> 1;
                false -> 0
            end,
            xa_air_rt_w1d_lut256_rev((I - 1), Vals, al_cons(V, Acc))
    end.

%% Builds 32-byte splat rows (one per byte value, in the order of the reversed list `rvals`) for the AVX2 byte
%% classifiers (rt_w1x_skip_ws_avx / rt_w1x_scan_atom_avx).
xa_air_rt_w1d_splats32_rev(Rvals, Acc) ->
    case (Rvals =:= nil orelse Rvals =:= []) of
        true -> Acc;
        false -> xa_air_rt_w1d_splats32_rev(al_cdr(Rvals), xa_air_rt_w1d_rep_rev(al_car(Rvals), 32, Acc))
    end.

%% Builds the little-endian u64 table hmask[k] = 2^32 - 2^k (bits k..31), k = 0..32: ANDing a byte-match bitmask of
%% an overlapping final block with hmask[k] drops its first k (already scanned) bytes with no variable shift.
xa_air_rt_w1d_hmask_rev(K, Acc) ->
    case (K < 0) of
        true -> Acc;
        false ->
            W = (4294967296 - al_wrap((1 bsl (K band 63)))),
            B0 = (W band 255),
            B1 = ((W bsr 8) band 255),
            B2 = ((W bsr 16) band 255),
            B3 = ((W bsr 24) band 255),
            xa_air_rt_w1d_hmask_rev((K - 1), [B0 | [B1 | [B2 | [B3 | [0 | [0 | [0 | al_cons(0, Acc)]]]]]]])
    end.

%% Prepends n copies of byte b onto acc.
xa_air_rt_w1d_rep_rev(B, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_air_rt_w1d_rep_rev(B, (N - 1), al_cons(B, Acc))
    end.

%% Concatenates a list of routine-form lists in order; every shard aggregator uses it to splice its
%% per-part `def-` helpers back into one bundle `equal` to the original single quoted list.
xa_air_rt_w1d_concat(Parts) ->
    xa_air_rt_w1d_concat_rev(lists:reverse(Parts), nil).

%% Tail-recursive worker for xa-air-rt-w1d-concat: prepends each part, last to first, onto acc.
xa_air_rt_w1d_concat_rev(Rparts, Acc) ->
    case (Rparts =:= nil orelse Rparts =:= []) of
        true -> Acc;
        false -> xa_air_rt_w1d_concat_rev(al_cdr(Rparts), xa_append_fast(al_car(Rparts), Acc))
    end.

%% Exports Wave 1 Data static (data ...) forms: canonical empty HAMT map, 256 single-byte strings,
%% SHA-256 H0/K tables, scanner LUTs, and data-structure error/formatting strings.
xa_air_rt_w1d_data() ->
    EmptyMapRaw = [
        data,
        "rt_d_empty_map_raw",
        "raw",
        [168, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0]
    ],
    ByteStrs = [data, "rt_d_byte_strs", "raw", xa_air_rt_w1d_byte_strs_rev(255, nil)],
    ShaH0 = [
        data,
        "rt_d_sha_h0",
        "raw",
        xa_air_rt_w1d_u32s_to_le([1779033703, 3144134277, 1013904242, 2773480762, 1359893119, 2600822924, 528734635, 1541459225])
    ],
    ShaK = [
        data,
        "rt_d_sha_k",
        "raw",
        xa_air_rt_w1d_u32s_to_le(
            [
                1116352408,
                1899447441,
                3049323471,
                3921009573,
                961987163,
                1508970993,
                2453635748,
                2870763221,
                3624381080,
                310598401,
                607225278,
                1426881987,
                1925078388,
                2162078206,
                2614888103,
                3248222580,
                3835390401,
                4022224774,
                264347078,
                604807628,
                770255983,
                1249150122,
                1555081692,
                1996064986,
                2554220882,
                2821834349,
                2952996808,
                3210313671,
                3336571891,
                3584528711,
                113926993,
                338241895,
                666307205,
                773529912,
                1294757372,
                1396182291,
                1695183700,
                1986661051,
                2177026350,
                2456956037,
                2730485921,
                2820302411,
                3259730800,
                3345764771,
                3516065817,
                3600352804,
                4094571909,
                275423344,
                430227734,
                506948616,
                659060556,
                883997877,
                958139571,
                1322822218,
                1537002063,
                1747873779,
                1955562222,
                2024104815,
                2227730452,
                2361852424,
                2428436474,
                2756734187,
                3204031479,
                3329325298
            ]
        )
    ],
    ShaK64 = [
        data,
        "rt_d_sha_k64",
        "raw",
        xa_air_rt_w1d_u32s_to_u64_le(
            [
                1116352408,
                1899447441,
                3049323471,
                3921009573,
                961987163,
                1508970993,
                2453635748,
                2870763221,
                3624381080,
                310598401,
                607225278,
                1426881987,
                1925078388,
                2162078206,
                2614888103,
                3248222580,
                3835390401,
                4022224774,
                264347078,
                604807628,
                770255983,
                1249150122,
                1555081692,
                1996064986,
                2554220882,
                2821834349,
                2952996808,
                3210313671,
                3336571891,
                3584528711,
                113926993,
                338241895,
                666307205,
                773529912,
                1294757372,
                1396182291,
                1695183700,
                1986661051,
                2177026350,
                2456956037,
                2730485921,
                2820302411,
                3259730800,
                3345764771,
                3516065817,
                3600352804,
                4094571909,
                275423344,
                430227734,
                506948616,
                659060556,
                883997877,
                958139571,
                1322822218,
                1537002063,
                1747873779,
                1955562222,
                2024104815,
                2227730452,
                2361852424,
                2428436474,
                2756734187,
                3204031479,
                3329325298
            ]
        )
    ],
    LutWs = [data, "rt_d_lut_ws", "raw", xa_air_rt_w1d_lut256_rev(255, [9, 10, 13, 32], nil)],
    LutDelim = [
        data,
        "rt_d_lut_delim",
        "raw",
        xa_air_rt_w1d_lut256_rev(255, [9, 10, 13, 32, 34, 39, 40, 41, 44, 59, 96], nil)
    ],
    SimdWs = [data, "rt_d_simd_ws", "raw", xa_air_rt_w1d_splats32_rev(lists:reverse([9, 10, 13, 32]), nil)],
    SimdHmask = [data, "rt_d_simd_hmask", "raw", xa_air_rt_w1d_hmask_rev(32, nil)],
    SimdAtomK = [data, "rt_d_simd_atom_k", "raw", xa_air_rt_w1d_splats32_rev(lists:reverse([211, 59, 96]), nil)],
    Bit32 = [
        data,
        "rt_d_bit32",
        "raw",
        xa_air_rt_w1d_u32s_to_le(
            [
                1,
                2,
                4,
                8,
                16,
                32,
                64,
                128,
                256,
                512,
                1024,
                2048,
                4096,
                8192,
                16384,
                32768,
                65536,
                131072,
                262144,
                524288,
                1048576,
                2097152,
                4194304,
                8388608,
                16777216,
                33554432,
                67108864,
                134217728,
                268435456,
                536870912,
                1073741824,
                2147483648
            ]
        )
    ],
    HmacConsts = [
        data,
        "rt_d_hmac_consts",
        "raw",
        [
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            54,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            92,
            128,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            0,
            3,
            0
        ]
    ],
    Crc32cS8 = [data, "rt_d_crc32c_s8", "raw", xa_air_rt_w1d_crc32c_s8_bytes()],
    Mask8Idx = [data, "rt_d_mask8_idx", "raw", xa_air_rt_w1d_mask8_bytes()],
    Strs = [
        [data, "rt_d_msg_not_map", "string", "Expected map\n"],
        [data, "rt_d_msg_not_slice", "string", "Expected slice\n"],
        [data, "rt_d_msg_depth", "string", "Maximum recursion depth exceeded\n"],
        [
            data,
            "rt_d_msg_i32_rng",
            "string",
            "i32 element out of range (expected -2147483648..2147483647)\n"
        ],
        [data, "rt_d_msg_u8_rng", "string", "u8 element out of range (expected 0..255)\n"],
        [data, "rt_d_msg_f32add_len", "string", "f32-vec-add length mismatch\n"],
        [data, "rt_d_msg_i32add_len", "string", "i32-vec-add length mismatch\n"],
        [data, "rt_d_msg_nul", "string", "Path contains interior NUL byte\n"],
        [data, "rt_d_msg_map_odd", "string", "map expects even number of key/value arguments\n"],
        [data, "rt_d_fmt_map_pfx", "string", "#<map:"],
        [data, "rt_d_fmt_pid_pfx", "string", "#<pid:"],
        [data, "rt_d_fmt_fut", "string", "#<future>"],
        [data, "rt_d_fmt_f64v_pfx", "string", "#<f64-vec:"],
        [data, "rt_d_fmt_i64v_pfx", "string", "#<i64-vec:"],
        [data, "rt_d_fmt_f32v_pfx", "string", "#<f32-vec:"],
        [data, "rt_d_fmt_i32v_pfx", "string", "#<i32-vec:"],
        [data, "rt_d_fmt_u8v_pfx", "string", "#<u8-vec:"],
        [data, "rt_d_fmt_eb_pfx", "string", "#<ext-bytes len="],
        [data, "rt_d_fmt_mb", "string", "#<mut-bytes>"],
        [data, "rt_d_msg_eb_nothash", "string", "ext-bytes: not-hashable\n"],
        [data, "rt_d_ef_strbuf", "string", "strbuf: expected builder, got "],
        [data, "rt_d_fmt_gt", "string", ">"],
        [data, "rt_d_fmt_squote", "string", "'"],
        [data, "rt_d_fmt_dotch", "string", "."],
        [data, "rt_d_fmt_bar", "string", "|"],
        [data, "rt_d_fmt_esc_nl", "string", "\\n"],
        [data, "rt_d_fmt_esc_tab", "string", "\\t"],
        [data, "rt_d_fmt_esc_cr", "string", "\\r"],
        [data, "rt_d_w1d_io", "string", "File I/O error\n"]
    ],
    [EmptyMapRaw | [ByteStrs | [ShaH0 | [ShaK | [ShaK64 | [LutWs | [LutDelim | [SimdWs | [SimdHmask | [SimdAtomK | [Bit32 | [HmacConsts | [Crc32cS8 | al_cons(Mask8Idx, xa_append_fast(
    Strs,
    xa_append_fast(
        xa_air_rt_w1d_html_data(),
        xa_append_fast(
            xa_air_rt_w1d_aead_data(),
            xa_append_fast(
                xa_air_rt_w1d_blake2b_data(),
                xa_append_fast(
                    xa_air_rt_w1d_sha1_data(),
                    xa_append_fast(
                        xa_air_rt_w1d_hmac_data(),
                        xa_append_fast(xa_air_rt_w1d_modexp_data(), xa_air_rt_w1d_siv_data())
                    )
                )
            )
        )
    )
))]]]]]]]]]]]]].

%% Part 1 of the Group A helper routine bundle assembled by xa-air-rt-w1d-helper-routines:
%% `rt_err_not_map` .. `rt_w1d_err_len_type_val` (28 routines), verbatim in template order.
% local
xa_air_rt_w1d_helper_part_01() ->
    [
        [
            routine,
            "rt_err_not_map",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_not_map"]]
        ],
        [
            routine,
            "rt_err_not_slice",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_not_slice"]]
        ],
        [
            routine,
            "rt_err_depth",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_depth"]]
        ],
        [
            routine,
            "rt_err_i32_rng",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_i32_rng"]]
        ],
        [
            routine,
            "rt_err_u8_rng",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_u8_rng"]]
        ],
        [
            routine,
            "rt_err_vsz",
            [[mx, i64]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['call-void', "rt_restore_heap_regs"],
            ['if', ['==', mx, 33554432], [tailcall, "rt_fatal_str", [data, "rt_d_ef_vsz_33m"]]],
            ['if', ['==', mx, 134217724], [tailcall, "rt_fatal_str", [data, "rt_d_ef_vsz_134m"]]],
            ['if', ['==', mx, 268435456], [tailcall, "rt_fatal_str", [data, "rt_d_ef_vsz_268m"]]],
            [tailcall, "rt_prim_oob"]
        ],
        [
            routine,
            "rt_err_not_f64",
            [[w, i64]],
            '->',
            nil,
            [attrs, noreturn],
            [tailcall, "rt_err_expects", [data, "rt_d_ef_f64"], w]
        ],
        [
            routine,
            "rt_err_not_i64v",
            [[w, i64]],
            '->',
            nil,
            [attrs, noreturn],
            [tailcall, "rt_err_expects", [data, "rt_d_ef_i64v"], w]
        ],
        [
            routine,
            "rt_err_not_f64v",
            [[w, i64]],
            '->',
            nil,
            [attrs, noreturn],
            [tailcall, "rt_err_expects", [data, "rt_d_ef_f64v"], w]
        ],
        [
            routine,
            "rt_err_not_f32v",
            [[w, i64]],
            '->',
            nil,
            [attrs, noreturn],
            [tailcall, "rt_err_expects", [data, "rt_d_ef_f32v"], w]
        ],
        [
            routine,
            "rt_err_not_i32v",
            [[w, i64]],
            '->',
            nil,
            [attrs, noreturn],
            [tailcall, "rt_err_expects", [data, "rt_d_ef_i32v"], w]
        ],
        [
            routine,
            "rt_err_not_u8v",
            [[w, i64]],
            '->',
            nil,
            [attrs, noreturn],
            [tailcall, "rt_err_expects", [data, "rt_d_ef_u8v"], w]
        ],
        [
            routine,
            "rt_err_f32add_len",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_f32add_len"]]
        ],
        [
            routine,
            "rt_err_i32add_len",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_i32add_len"]]
        ],
        [
            routine,
            "rt_err_nul",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_nul"]]
        ],
        [
            routine,
            "rt_err_io",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_w1d_io"]]
        ],
        [
            routine,
            "rt_w1d_err_not_map_val",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_not_map"],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_err_not_slice_val",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_not_slice"],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_err_not_str_val",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_not_str"],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_err_not_num_val",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_not_num"],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_err_not_i64v_val",
            [[w, i64]],
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_not_i64v", w],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_err_not_f64v_val",
            [[w, i64]],
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_not_f64v", w],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_err_not_f32v_val",
            [[w, i64]],
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_not_f32v", w],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_err_not_i32v_val",
            [[w, i64]],
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_not_i32v", w],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_err_not_u8v_val",
            [[w, i64]],
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_not_u8v", w],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_err_i32_rng_val",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_i32_rng"],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_err_u8_rng_val",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_u8_rng"],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_err_len_type_val",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_len_type", v],
            [ret, [nil]]
        ]
    ].

%% Part 2 of the Group A helper routine bundle assembled by xa-air-rt-w1d-helper-routines:
%% `rt_w1d_err_expects_val` .. `rt_w1d_val_to_i32` (12 routines), verbatim in template order.
% local
xa_air_rt_w1d_helper_part_02() ->
    [
        [
            routine,
            "rt_w1d_err_expects_val",
            [[pfx, val], [w, i64]],
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_expects", pfx, w],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_err_vsz_val",
            [[mx, i64]],
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_vsz", mx],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_w1d_sb_charge",
            [[cost, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                [
                    'if',
                    ['==', [load, i64, ['i64->ptr', ['+', tc, 320]], 0], 2],
                    [
                        'let',
                        [[cur, i64, [load, i64, ['i64->ptr', ['+', tc, 328]], 0]]],
                        [
                            'if',
                            ['<', cur, cost],
                            [
                                progn,
                                [store, i64, ['i64->ptr', ['+', tc, 328]], 0, -1],
                                ['call-void', "rt_sandbox_fuel_err"],
                                [ret]
                            ]
                        ],
                        [store, i64, ['i64->ptr', ['+', tc, 328]], 0, ['-', cur, cost]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_in_nursery",
            [[obj, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [ab, i64, ['tc-load', 'arena-base']],
                    [lo, i64, ['if', ['u<', ns, ab], ab, ns]],
                    [ne, i64, ['tc-load', 'nursery-end']]
                ],
                [ret, ['if', ['and', ['u>=', obj, lo], ['u<', obj, ne]], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_w1d_vec_writable",
            [[obj, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [ab, i64, ['tc-load', 'arena-base']],
                    [lo, i64, ['if', ['u<', ns, ab], ab, ns]],
                    [ne, i64, ['tc-load', 'nursery-end']]
                ],
                ['if', ['and', ['u>=', obj, lo], ['u<', obj, ne]], [ret, 1]],
                ['if', ['or', ['!=', ab, 0], ['!=', ['tc-load', 'arena-depth'], 0]], [ret, 0]],
                [
                    'let',
                    [[sb, i64, ['tc-load', sandbox]]],
                    ['if', ['and', ['!=', sb, 0], ['!=', sb, 3]], [ret, 0]],
                    [
                        'if',
                        ['and', ['u>=', obj, ['tc-load', 'old-start']], ['u<', obj, ['tc-load', 'old-bump']]],
                        [ret, 1]
                    ],
                    ['if', ['!=', ['and', obj, 4095], 16], [ret, 0]],
                    [
                        'let',
                        [[hdr, i64, [load, i64, ['i64->ptr', obj], 0]]],
                        [
                            ret,
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', ['and', hdr, 4], 0],
                                    ['==', ['load-acq', i64, ['i64->ptr', obj], -8], 1],
                                    ['==', [load, i64, ['i64->ptr', ['+', obj, [shr, hdr, 8]]], 0], 0]
                                ],
                                1,
                                0
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_alloc_big2",
            [[sign, i64], [lo, i64]],
            '->',
            [val],
            [
                'let*',
                [[p, i64, [call, "rt_alloc", 32]], [pp, ptr, ['i64->ptr', p]]],
                [store, i64, pp, 0, 8240],
                [store, i64, pp, 8, sign],
                [store, i64, pp, 16, 2],
                [store, i32, pp, 24, [trunc, i32, lo]],
                [store, i32, pp, 28, [trunc, i32, [shr, lo, 32]]],
                [ret, ['i64->val', ['or', p, 6]]]
            ]
        ],
        [
            routine,
            "rt_w1d_u64_to_val",
            [[u, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', [shr, u, 60], 0], [ret, ['fix-word', [shl, u, 3]]]],
            [tailcall, "rt_w1d_alloc_big2", 1, u]
        ],
        [
            routine,
            "rt_w1d_i64_to_val",
            [[x, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['let', [[sx, i64, [shl, x, 3]]], ['if', ['==', [sar, sx, 3], x], [ret, ['fix-word', sx]]]],
            [
                'if',
                ['>', x, 0],
                [tailcall, "rt_w1d_alloc_big2", 1, x],
                [tailcall, "rt_w1d_alloc_big2", -1, ['-', 0, x]]
            ]
        ],
        [
            routine,
            "rt_w1d_i128_to_val",
            [[lo, i64], [hi, i64]],
            '->',
            [val],
            ['if', ['==', hi, [sar, lo, 63]], [tailcall, "rt_w1d_i64_to_val", lo]],
            [
                'let',
                [[sign, i64, 1], [mlo, i64, lo], [mhi, i64, hi]],
                [
                    'if',
                    ['<', hi, 0],
                    [
                        progn,
                        ['set!', sign, -1],
                        [
                            'let',
                            [[nlo, i64, ['xor', lo, -1]], [nhi, i64, ['xor', hi, -1]]],
                            ['set!', mlo, ['+', nlo, 1]],
                            ['set!', mhi, ['+', nhi, ['if', ['u<', mlo, nlo], 1, 0]]]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [nl, i64, ['if', ['==', mhi, 0], 2, ['if', ['==', [shr, mhi, 32], 0], 3, 4]]],
                        [totb, i64, ['and', ['+', 24, ['*', nl, 4], 7], -8]],
                        [p, i64, [call, "rt_alloc", totb]],
                        [pp, ptr, ['i64->ptr', p]]
                    ],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 48]],
                    [store, i64, pp, 8, sign],
                    [store, i64, pp, 16, nl],
                    [store, i32, pp, 24, [trunc, i32, mlo]],
                    [store, i32, pp, 28, [trunc, i32, [shr, mlo, 32]]],
                    ['if', ['>', nl, 2], [store, i32, pp, 32, [trunc, i32, mhi]]],
                    ['if', ['>', nl, 3], [store, i32, pp, 36, [trunc, i32, [shr, mhi, 32]]]],
                    [ret, ['i64->val', ['or', p, 6]]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_val_to_low_u64",
            [[x, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 0], [ret, [sar, w, 3]]],
                ['if', ['!=', tg, 6], [progn, ['call-void', "rt_err_not_num"], [ret, 0]]],
                [
                    'let*',
                    [
                        [op, ptr, ['i64->ptr', ['-', w, 6]]],
                        [sign, i64, [load, i64, op, 8]],
                        [nl, i64, [load, i64, op, 16]]
                    ],
                    ['if', ['<=', nl, 0], [ret, 0]],
                    [
                        'let',
                        [[mag, i64, [zext, i64, [load, i32, op, 24]]]],
                        ['if', ['>', nl, 1], ['set!', mag, ['or', mag, [shl, [zext, i64, [load, i32, op, 28]], 32]]]],
                        [ret, ['if', ['<', sign, 0], ['-', 0, mag], mag]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_val_to_i64_slow",
            [[x, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let-mv',
                [[lane, i64], [ok, i64]],
                [call, "rt_try_unbox_i64", x],
                ['if', ['==', ok, 0], [progn, ['call-void', "rt_err_not_num"], [ret, 0]]],
                [ret, lane]
            ]
        ],
        [
            routine,
            "rt_w1d_val_to_i64",
            [[x, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['==', ['and', w, 7], 0], [ret, [sar, w, 3]]],
                [tailcall, "rt_w1d_val_to_i64_slow", ['i64->val', w]]
            ]
        ],
        [
            routine,
            "rt_w1d_val_to_i32",
            [[x, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                [
                    'if',
                    ['!=', ['and', w, 7], 0],
                    [
                        progn,
                        ['if', ['==', ['and', w, 7], 6], ['call-void', "rt_err_i32_rng"], ['call-void', "rt_err_not_num"]],
                        [ret, 0]
                    ]
                ],
                [
                    'let',
                    [[v, i64, [sar, w, 3]]],
                    [
                        'if',
                        ['or', ['<', v, -2147483648], ['>', v, 2147483647]],
                        [progn, ['call-void', "rt_err_i32_rng"], [ret, 0]]
                    ],
                    [ret, v]
                ]
            ]
        ]
    ].

%% Part 3 of the Group A helper routine bundle assembled by xa-air-rt-w1d-helper-routines:
%% `rt_w1d_val_to_u8` .. `rt_w1d_f64_box` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_helper_part_03() ->
    [
        [
            routine,
            "rt_w1d_val_to_u8",
            [[x, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                [
                    'if',
                    ['!=', ['and', w, 7], 0],
                    [
                        progn,
                        ['if', ['==', ['and', w, 7], 6], ['call-void', "rt_err_u8_rng"], ['call-void', "rt_err_not_num"]],
                        [ret, 0]
                    ]
                ],
                [
                    'let',
                    [[v, i64, [sar, w, 3]]],
                    ['if', ['or', ['<', v, 0], ['>', v, 255]], [progn, ['call-void', "rt_err_u8_rng"], [ret, 0]]],
                    [ret, v]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_big_to_f64",
            [[x, val]],
            '->',
            [f64],
            [attrs, noguard],
            [
                'let*',
                [
                    [obj, i64, ['-', ['val->i64', x], 6]],
                    [sign, i64, [load, i64, ['i64->ptr', obj], 8]],
                    [nl, i64, [load, i64, ['i64->ptr', obj], 16]],
                    [lbase, i64, ['+', obj, 24]]
                ],
                [
                    while,
                    ['>', nl, 0],
                    [
                        'if',
                        ['!=', [zext, i64, [load, i32, ['i64->ptr', lbase], ['*', ['-', nl, 1], 4]]], 0],
                        [break],
                        ['set!', nl, ['-', nl, 1]]
                    ]
                ],
                [
                    'if',
                    ['<=', nl, 0],
                    [
                        'let',
                        [[zbits, i64, ['if', ['<', sign, 0], -9223372036854775808, 0]]],
                        [ret, ['bits->f64', zbits]]
                    ]
                ],
                [
                    'let*',
                    [
                        [top_idx, i64, ['-', nl, 1]],
                        [l0, i64, [zext, i64, [load, i32, ['i64->ptr', lbase], ['*', top_idx, 4]]]],
                        [hi64, i64, [shl, l0, 32]],
                        [lo32, i64, 0],
                        [sticky, i64, 0]
                    ],
                    [
                        'if',
                        ['>=', top_idx, 1],
                        [
                            'set!',
                            hi64,
                            ['or', hi64, [zext, i64, [load, i32, ['i64->ptr', lbase], ['*', ['-', top_idx, 1], 4]]]]
                        ]
                    ],
                    [
                        'if',
                        ['>=', top_idx, 2],
                        ['set!', lo32, [zext, i64, [load, i32, ['i64->ptr', lbase], ['*', ['-', top_idx, 2], 4]]]]
                    ],
                    [
                        'let',
                        [[si, i64, ['-', top_idx, 2]]],
                        [
                            while,
                            ['>', si, 0],
                            ['set!', si, ['-', si, 1]],
                            ['set!', sticky, ['or', sticky, [zext, i64, [load, i32, ['i64->ptr', lbase], ['*', si, 4]]]]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [lz, i64, [clz, hi64]],
                            [norm64, i64, ['if', ['>', lz, 0], ['or', [shl, hi64, lz], [shr, lo32, ['-', 32, lz]]], hi64]],
                            [rem_lo32, i64, ['if', ['>', lz, 0], ['and', [shl, lo32, lz], 4294967295], lo32]],
                            [exp, i64, ['-', ['+', [shl, top_idx, 5], 31], lz]],
                            [mant, i64, [shr, norm64, 11]],
                            [rem11, i64, ['and', norm64, 2047]],
                            [rnd, i64, [shr, rem11, 10]],
                            [stk, i64, ['or', ['and', rem11, 1023], ['or', rem_lo32, sticky]]]
                        ],
                        [
                            'if',
                            ['!=', rnd, 0],
                            [
                                'if',
                                ['or', ['!=', stk, 0], ['!=', ['and', mant, 1], 0]],
                                [
                                    progn,
                                    ['set!', mant, ['+', mant, 1]],
                                    [
                                        'if',
                                        ['!=', [shr, mant, 53], 0],
                                        [progn, ['set!', mant, [shr, mant, 1]], ['set!', exp, ['+', exp, 1]]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [bexp, i64, ['+', exp, 1023]],
                                [
                                    fbits,
                                    i64,
                                    [
                                        'if',
                                        ['>=', bexp, 2047],
                                        9218868437227405312,
                                        ['or', [shl, bexp, 52], ['and', mant, 4503599627370495]]
                                    ]
                                ]
                            ],
                            ['if', ['<', sign, 0], ['set!', fbits, ['xor', fbits, -9223372036854775808]]],
                            [ret, ['bits->f64', fbits]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_val_to_f64",
            [[x, val]],
            '->',
            [f64],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 0], [ret, ['i64->f64', [sar, w, 3]]]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let',
                        [[hdr, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 0]]],
                        ['if', ['==', ['and', hdr, 248], 216], [ret, [load, f64, ['i64->ptr', ['-', w, 5]], 8]]]
                    ]
                ],
                ['if', ['==', tg, 6], [tailcall, "rt_w1d_big_to_f64", x]],
                ['call-void', "rt_err_not_f64", w],
                [ret, [f, 0.0]]
            ]
        ],
        [routine, "rt_w1d_f64_box", [[x, f64]], '->', [val], [attrs, noguard], [tailcall, "rt_f64_box", x]]
    ].

%% Part 4 of the Group A helper routine bundle assembled by xa-air-rt-w1d-helper-routines:
%% `rt_w1d_val_to_f32_bits` .. `rt_w1d_u64_to_str` (3 routines), verbatim in template order.
% local
xa_air_rt_w1d_helper_part_04() ->
    [
        [
            routine,
            "rt_w1d_val_to_f32_bits",
            [[x, val]],
            '->',
            [i32],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                [
                    'if',
                    ['==', tg, 0],
                    [
                        'let',
                        [[v, i64, [sar, w, 3]]],
                        ['if', ['==', v, 0], [ret, [trunc, i32, 0]]],
                        [
                            'let*',
                            [
                                [neg, i64, ['if', ['<', v, 0], 1, 0]],
                                [mag, i64, ['if', ['!=', neg, 0], ['-', 0, v], v]],
                                [lz, i64, [clz, mag]],
                                [norm64, i64, [shl, mag, lz]],
                                [exp, i64, ['-', 63, lz]],
                                [mant, i64, [shr, norm64, 40]],
                                [rem40, i64, ['and', norm64, 1099511627775]],
                                [rnd, i64, [shr, rem40, 39]],
                                [stk, i64, ['and', rem40, 549755813887]]
                            ],
                            [
                                'if',
                                ['!=', rnd, 0],
                                [
                                    'if',
                                    ['or', ['!=', stk, 0], ['!=', ['and', mant, 1], 0]],
                                    [
                                        progn,
                                        ['set!', mant, ['+', mant, 1]],
                                        [
                                            'if',
                                            ['!=', [shr, mant, 24], 0],
                                            [progn, ['set!', mant, [shr, mant, 1]], ['set!', exp, ['+', exp, 1]]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[fbits, i64, ['or', [shl, ['+', exp, 127], 23], ['and', mant, 8388607]]]],
                                ['if', ['!=', neg, 0], ['set!', fbits, ['or', fbits, 2147483648]]],
                                [ret, [trunc, i32, fbits]]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let',
                        [[hdr, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 0]]],
                        [
                            'if',
                            ['==', ['and', hdr, 248], 216],
                            [ret, ['f32->bits', ['f64->f32', [load, f64, ['i64->ptr', ['-', w, 5]], 8]]]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', tg, 6],
                    [
                        'let*',
                        [
                            [obj, i64, ['-', w, 6]],
                            [sign, i64, [load, i64, ['i64->ptr', obj], 8]],
                            [nl, i64, [load, i64, ['i64->ptr', obj], 16]],
                            [lbase, i64, ['+', obj, 24]]
                        ],
                        [
                            while,
                            ['>', nl, 0],
                            [
                                'if',
                                ['!=', [zext, i64, [load, i32, ['i64->ptr', lbase], ['*', ['-', nl, 1], 4]]], 0],
                                [break],
                                ['set!', nl, ['-', nl, 1]]
                            ]
                        ],
                        ['if', ['<=', nl, 0], [ret, [trunc, i32, ['if', ['<', sign, 0], -2147483648, 0]]]],
                        [
                            'let*',
                            [
                                [top_idx, i64, ['-', nl, 1]],
                                [l0, i64, [zext, i64, [load, i32, ['i64->ptr', lbase], ['*', top_idx, 4]]]],
                                [hi64, i64, [shl, l0, 32]],
                                [lo32, i64, 0],
                                [sticky, i64, 0]
                            ],
                            [
                                'if',
                                ['>=', top_idx, 1],
                                [
                                    'set!',
                                    hi64,
                                    ['or', hi64, [zext, i64, [load, i32, ['i64->ptr', lbase], ['*', ['-', top_idx, 1], 4]]]]
                                ]
                            ],
                            [
                                'if',
                                ['>=', top_idx, 2],
                                ['set!', lo32, [zext, i64, [load, i32, ['i64->ptr', lbase], ['*', ['-', top_idx, 2], 4]]]]
                            ],
                            [
                                'let',
                                [[si, i64, ['-', top_idx, 2]]],
                                [
                                    while,
                                    ['>', si, 0],
                                    ['set!', si, ['-', si, 1]],
                                    ['set!', sticky, ['or', sticky, [zext, i64, [load, i32, ['i64->ptr', lbase], ['*', si, 4]]]]]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [lz, i64, [clz, hi64]],
                                    [norm64, i64, ['if', ['>', lz, 0], ['or', [shl, hi64, lz], [shr, lo32, ['-', 32, lz]]], hi64]],
                                    [rem_lo32, i64, ['if', ['>', lz, 0], ['and', [shl, lo32, lz], 4294967295], lo32]],
                                    [exp, i64, ['-', ['+', [shl, top_idx, 5], 31], lz]],
                                    [mant, i64, [shr, norm64, 40]],
                                    [rem40, i64, ['and', norm64, 1099511627775]],
                                    [rnd, i64, [shr, rem40, 39]],
                                    [stk, i64, ['or', ['and', rem40, 549755813887], ['or', rem_lo32, sticky]]]
                                ],
                                [
                                    'if',
                                    ['!=', rnd, 0],
                                    [
                                        'if',
                                        ['or', ['!=', stk, 0], ['!=', ['and', mant, 1], 0]],
                                        [
                                            progn,
                                            ['set!', mant, ['+', mant, 1]],
                                            [
                                                'if',
                                                ['!=', [shr, mant, 24], 0],
                                                [progn, ['set!', mant, [shr, mant, 1]], ['set!', exp, ['+', exp, 1]]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [bexp, i64, ['+', exp, 127]],
                                        [fbits, i64, ['if', ['>=', bexp, 255], 2139095040, ['or', [shl, bexp, 23], ['and', mant, 8388607]]]]
                                    ],
                                    ['if', ['<', sign, 0], ['set!', fbits, ['or', fbits, 2147483648]]],
                                    [ret, [trunc, i32, fbits]]
                                ]
                            ]
                        ]
                    ]
                ],
                ['call-void', "rt_err_not_num"],
                [ret, [trunc, i32, 0]]
            ]
        ],
        [
            routine,
            "rt_w1d_idx_bounds",
            [[idx, val], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[wi, i64, ['val->i64', idx]]],
                ['if', ['!=', ['and', wi, 7], 0], [progn, ['call-void', "rt_prim_oob"], [ret, 0]]],
                [
                    'let',
                    [[i, i64, [sar, wi, 3]]],
                    ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                    ['if', ['or', ['<', i, 0], ['>=', i, n]], [progn, ['call-void', "rt_prim_oob"], [ret, 0]]],
                    [ret, i]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_u64_to_str",
            [[u, i64]],
            '->',
            [val],
            [
                'let',
                [[tmp, i64, u], [nd, i64, 1]],
                [while, ['u>=', tmp, 10], ['set!', nd, ['+', nd, 1]], ['set!', tmp, [udiv, tmp, 10]]],
                [
                    'let*',
                    [
                        [out, val, [call, "rt_str_alloc", nd]],
                        [oo, i64, ['-', ['val->i64', out], 2]],
                        ['rem', i64, u],
                        [idx, i64, ['-', nd, 1]]
                    ],
                    [
                        while,
                        ['u>=', 'rem', 10],
                        [store, i8, ['i64->ptr', ['+', oo, 16]], idx, [trunc, i8, ['+', [urem, 'rem', 10], 48]]],
                        ['set!', 'rem', [udiv, 'rem', 10]],
                        ['set!', idx, ['-', idx, 1]]
                    ],
                    [store, i8, ['i64->ptr', ['+', oo, 16]], idx, [trunc, i8, ['+', 'rem', 48]]],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Part 5 of the Group A helper routine bundle: native wrapping 64-bit u64 ALU runtime fallbacks (unary + arithmetic).
% local
xa_air_rt_w1d_helper_part_05() ->
    [
        [
            routine,
            "rt_b_u64",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_u64_to_val", [call, "rt_w1d_val_to_low_u64", x]]
        ],
        [
            routine,
            "rt_b_u64_to_i64",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_i64_to_val", [call, "rt_w1d_val_to_low_u64", x]]
        ],
        [
            routine,
            "rt_b_u64_not",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_u64_to_val", ['xor', [call, "rt_w1d_val_to_low_u64", x], -1]]
        ],
        [
            routine,
            "rt_b_u64_bswap",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_u64_to_val", [bswap64, [call, "rt_w1d_val_to_low_u64", x]]]
        ],
        [
            routine,
            "rt_b_u64_add",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [tailcall, "rt_w1d_u64_to_val", ['+', ua, ub]]
            ]
        ],
        [
            routine,
            "rt_b_u64_sub",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [tailcall, "rt_w1d_u64_to_val", ['-', ua, ub]]
            ]
        ],
        [
            routine,
            "rt_b_u64_mul",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [tailcall, "rt_w1d_u64_to_val", ['*', ua, ub]]
            ]
        ],
        [
            routine,
            "rt_b_u64_mulhi",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [tailcall, "rt_w1d_u64_to_val", [umulh, ua, ub]]
            ]
        ],
        [
            routine,
            "rt_b_u64_div",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                ['if', ['==', ub, 0], [progn, ['call-void', "rt_div_zero"], [ret, [nil]]]],
                [tailcall, "rt_w1d_u64_to_val", [udiv, ua, ub]]
            ]
        ],
        [
            routine,
            "rt_b_u64_rem",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                ['if', ['==', ub, 0], [progn, ['call-void', "rt_div_zero"], [ret, [nil]]]],
                [tailcall, "rt_w1d_u64_to_val", [urem, ua, ub]]
            ]
        ],
        [
            routine,
            "rt_b_u64_add_carry",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [ret, ['if', ['u<', ['+', ua, ub], ua], ['fix-word', 8], ['fix-word', 0]]]
            ]
        ],
        [
            routine,
            "rt_b_u64_sub_borrow",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [ret, ['if', ['u<', ua, ub], ['fix-word', 8], ['fix-word', 0]]]
            ]
        ]
    ].

%% Part 6 of the Group A helper routine bundle: native wrapping 64-bit u64 bitwise, shift, rotate and compare fallbacks.
% local
xa_air_rt_w1d_helper_part_06() ->
    [
        [
            routine,
            "rt_b_u64_and",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [tailcall, "rt_w1d_u64_to_val", ['and', ua, ub]]
            ]
        ],
        [
            routine,
            "rt_b_u64_or",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [tailcall, "rt_w1d_u64_to_val", ['or', ua, ub]]
            ]
        ],
        [
            routine,
            "rt_b_u64_xor",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [tailcall, "rt_w1d_u64_to_val", ['xor', ua, ub]]
            ]
        ],
        [
            routine,
            "rt_b_u64_shl",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [tailcall, "rt_w1d_u64_to_val", [shl, ua, ub]]
            ]
        ],
        [
            routine,
            "rt_b_u64_shr",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [tailcall, "rt_w1d_u64_to_val", [shr, ua, ub]]
            ]
        ],
        [
            routine,
            "rt_b_u64_sar",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [tailcall, "rt_w1d_u64_to_val", [sar, ua, ub]]
            ]
        ],
        [
            routine,
            "rt_b_u64_rotl",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [ua, i64, [call, "rt_w1d_val_to_low_u64", a]],
                    [k, i64, ['and', [call, "rt_w1d_val_to_low_u64", b], 63]]
                ],
                [tailcall, "rt_w1d_u64_to_val", ['or', [shl, ua, k], [shr, ua, ['-', 0, k]]]]
            ]
        ],
        [
            routine,
            "rt_b_u64_rotr",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [ua, i64, [call, "rt_w1d_val_to_low_u64", a]],
                    [k, i64, ['and', [call, "rt_w1d_val_to_low_u64", b], 63]]
                ],
                [tailcall, "rt_w1d_u64_to_val", ['or', [shr, ua, k], [shl, ua, ['-', 0, k]]]]
            ]
        ],
        [
            routine,
            "rt_b_u64_eq",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [ret, ['if', ['==', ua, ub], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_u64_lt",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [ret, ['if', ['u<', ua, ub], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_u64_le",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [ret, ['if', ['u<=', ua, ub], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_u64_gt",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [ret, ['if', ['u>', ua, ub], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_u64_ge",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ua, i64, [call, "rt_w1d_val_to_low_u64", a]], [ub, i64, [call, "rt_w1d_val_to_low_u64", b]]],
                [ret, ['if', ['u>=', ua, ub], ['$alien:sym:true'], [nil]]]
            ]
        ]
    ].

%% Returns Wave 1 Data error traps, sandbox-tick/nursery checks, bounds validation,
%% and numeric/BigInt/f64/f32 value conversion helper routines.
xa_air_rt_w1d_helper_routines() ->
    xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_helper_part_01(),
            xa_air_rt_w1d_helper_part_02(),
            xa_air_rt_w1d_helper_part_03(),
            xa_air_rt_w1d_helper_part_04(),
            xa_air_rt_w1d_helper_part_05(),
            xa_air_rt_w1d_helper_part_06()
        ]
    ).

%% Builds an x86-64 elementwise kernel d[i] = x[i] OP y[i] (or x[i] OP s, s broadcast from the expression `bcast` over
%% the f64 param sc) over n lanes: four W-byte vector steps per iteration, single vector steps, then scalar lanes via
%% `tail`. W = 32 (AVX/AVX2, ending in vzeroupper) or 16 (SSE2); when `ret-res` is true, carries and returns `res` for
%% frameless tail-call dispatch. The 16-byte body is also the AArch64 arm (NEON).
xa_air_rt_w1d_x64_ew_routine(Rname, Vop, Vt, W, ShGrp, ShVec, Msk, Esz, Bcast, Tail, RetRes) ->
    Step = case al_truthy(Bcast) of
        true -> [vstore, Vt, d, off, [Vop, [vload, Vt, x, off], vs]];
        false -> [vstore, Vt, d, off, [Vop, [vload, Vt, x, off], [vload, Vt, y, off]]]
    end,
    S0 = xa_air_rt_w1d_x64_subst_off(Step, 0),
    S1 = xa_air_rt_w1d_x64_subst_off(Step, W),
    S2 = xa_air_rt_w1d_x64_subst_off(Step, (2 * W)),
    S3 = xa_air_rt_w1d_x64_subst_off(Step, (3 * W)),
    Adv4 = case al_truthy(Bcast) of
        true -> [['set!', d, ['ptr+', d, grp]], ['set!', x, ['ptr+', x, grp]]];
        false -> [['set!', d, ['ptr+', d, grp]], ['set!', x, ['ptr+', x, grp]], ['set!', y, ['ptr+', y, grp]]]
    end,
    Adv1 = case al_truthy(Bcast) of
        true -> [['set!', d, ['ptr+', d, vw]], ['set!', x, ['ptr+', x, vw]]];
        false -> [['set!', d, ['ptr+', d, vw]], ['set!', x, ['ptr+', x, vw]], ['set!', y, ['ptr+', y, vw]]]
    end,
    Adve = case al_truthy(Bcast) of
        true -> [['set!', d, ['ptr+', d, Esz]], ['set!', x, ['ptr+', x, Esz]]];
        false -> [['set!', d, ['ptr+', d, Esz]], ['set!', x, ['ptr+', x, Esz]], ['set!', y, ['ptr+', y, Esz]]]
    end,
    GrpLoop = ([while, ['>', k, 0], S0, S1, S2, S3] ++ (xa_air_rt_w1d_x64_subst_sym_list(Adv4, grp, (4 * W)) ++ [['set!', k, ['-', k, 1]]])),
    VecLoop = ([while, ['>', k, 0], S0] ++ (xa_air_rt_w1d_x64_subst_sym_list(Adv1, vw, W) ++ [['set!', k, ['-', k, 1]]])),
    TailLoop = ([while, ['>', k, 0], Tail] ++ (Adve ++ [['set!', k, ['-', k, 1]]])),
    VsBind = case al_truthy(Bcast) of
        true -> [[vs, Vt, [vbcast, Vt, Bcast]]];
        false -> nil
    end,
    RetForm = case al_truthy(RetRes) of
        true -> [ret, res];
        false -> [ret]
    end,
    Rets = case al_truthy(RetRes) of
        true -> [val];
        false -> nil
    end,
    Body = ([['set!', k, [shr, n, ShGrp]], GrpLoop, ['set!', k, ['and', [shr, n, ShVec], 3]], VecLoop] ++ (case (W == 32) of
    true -> [[vzeroupper]];
    false -> nil
end ++ [['set!', k, ['and', n, Msk]], TailLoop, RetForm])),
    BaseParams = case al_truthy(Bcast) of
        true -> [[dp, i64], [xp, i64], [n, i64], [sc, f64]];
        false -> [[dp, i64], [xp, i64], [yp, i64], [n, i64]]
    end,
    Params = case al_truthy(RetRes) of
        true -> (BaseParams ++ [[res, val]]);
        false -> BaseParams
    end,
    Binds = ([[d, ptr, ['i64->ptr', dp]], [x, ptr, ['i64->ptr', xp]]] ++ (case al_truthy(Bcast) of
    true -> nil;
    false -> [[y, ptr, ['i64->ptr', yp]]]
end ++ ([[k, i64, 0]] ++ VsBind))),
    [
        routine,
        Rname,
        Params,
        '->',
        Rets,
        [attrs, noguard],
        [impl | al_cons(['x86-64', ['let' | al_cons(Binds, Body)]], case (W == 16) of
            true -> [[aarch64, ['let' | al_cons(Binds, Body)]], [portable, RetForm]];
            false -> [[portable, RetForm]]
        end)]
    ].

%% Replaces the OFF placeholder of a vector step template with a byte offset.
xa_air_rt_w1d_x64_subst_off(Step, Off) ->
    xa_air_rt_w1d_x64_subst_sym(Step, off, Off).

%% Replaces symbol `from` with `to` throughout a nested statement template (explicit-stack tree walk).
xa_air_rt_w1d_x64_subst_sym(Form, From, To) ->
    al_car(xa_air_rt_w1d_x64_subst_sym_list([Form], From, To)).

%% Replaces symbol `from` with `to` in every form of a list of templates, rebuilding nested lists iteratively.
xa_air_rt_w1d_x64_subst_sym_list(Forms, From, To) ->
    xa_air_rt_w1d_x64_subst_walk([[Forms]], From, To).

%% Explicit-stack tree rebuild for `xa-air-rt-w1d-x64-subst-sym-list`: each frame is (pending . done-reversed).
xa_air_rt_w1d_x64_subst_walk(Stk, From, To) ->
    Fr = al_car(Stk),
    Pending = al_car(Fr),
    Done = al_cdr(Fr),
    case (Pending =:= nil orelse Pending =:= []) of
        true -> Built = lists:reverse(Done),
        case al_null(al_cdr(Stk)) of
            true -> Built;
            false ->
                Up = al_car(al_cdr(Stk)),
                xa_air_rt_w1d_x64_subst_walk(
                    al_cons([al_car(Up) | al_cons(Built, al_cdr(Up))], al_cdr(al_cdr(Stk))),
                    From,
                    To
                )
        end;
        false -> case al_pairp(al_car(Pending)) of
            true -> xa_air_rt_w1d_x64_subst_walk(
                [[al_car(Pending)] | al_cons(al_cons(al_cdr(Pending), Done), al_cdr(Stk))],
                From,
                To
            );
            false -> X = al_car(Pending),
            xa_air_rt_w1d_x64_subst_walk(
                al_cons([al_cdr(Pending) | al_cons(case (X =:= From) of
                    true -> To;
                    false -> X
                end, Done)], al_cdr(Stk)),
                From,
                To
            )
        end
    end.

%% Returns the generated x86-64 elementwise kernels (AVX2 and SSE2 variants) behind the f64/f32/i32 vector add/mul/
%% scale lane routines.
xa_air_rt_w1d_x64_ew_routines() ->
    [
        xa_air_rt_w1d_x64_ew_routine(
            "rt_w1x_f64_add_avx",
            vadd,
            [vec, f64, 4],
            32,
            4,
            2,
            3,
            8,
            nil,
            [store, f64, d, 0, [fadd, [load, f64, x, 0], [load, f64, y, 0]]],
            true
        ),
        xa_air_rt_w1d_x64_ew_routine(
            "rt_w1x_f64_add_sse",
            vadd,
            [vec, f64, 2],
            16,
            3,
            1,
            1,
            8,
            nil,
            [store, f64, d, 0, [fadd, [load, f64, x, 0], [load, f64, y, 0]]],
            true
        ),
        xa_air_rt_w1d_x64_ew_routine(
            "rt_w1x_f64_mul_avx",
            vmul,
            [vec, f64, 4],
            32,
            4,
            2,
            3,
            8,
            nil,
            [store, f64, d, 0, [fmul, [load, f64, x, 0], [load, f64, y, 0]]],
            true
        ),
        xa_air_rt_w1d_x64_ew_routine(
            "rt_w1x_f64_mul_sse",
            vmul,
            [vec, f64, 2],
            16,
            3,
            1,
            1,
            8,
            nil,
            [store, f64, d, 0, [fmul, [load, f64, x, 0], [load, f64, y, 0]]],
            true
        ),
        xa_air_rt_w1d_x64_ew_routine(
            "rt_w1x_f64_scale_avx",
            vmul,
            [vec, f64, 4],
            32,
            4,
            2,
            3,
            8,
            sc,
            [store, f64, d, 0, [fmul, [load, f64, x, 0], sc]],
            nil
        ),
        xa_air_rt_w1d_x64_ew_routine(
            "rt_w1x_f64_scale_sse",
            vmul,
            [vec, f64, 2],
            16,
            3,
            1,
            1,
            8,
            sc,
            [store, f64, d, 0, [fmul, [load, f64, x, 0], sc]],
            nil
        ),
        xa_air_rt_w1d_x64_ew_routine(
            "rt_w1x_f32_add_avx",
            vadd,
            [vec, f32, 8],
            32,
            5,
            3,
            7,
            4,
            nil,
            [store, f32, d, 0, ['f32-add', [load, f32, x, 0], [load, f32, y, 0]]],
            true
        ),
        xa_air_rt_w1d_x64_ew_routine(
            "rt_w1x_f32_add_sse",
            vadd,
            [vec, f32, 4],
            16,
            4,
            2,
            3,
            4,
            nil,
            [store, f32, d, 0, ['f32-add', [load, f32, x, 0], [load, f32, y, 0]]],
            true
        ),
        xa_air_rt_w1d_x64_ew_routine(
            "rt_w1x_f32_scale_avx",
            vmul,
            [vec, f32, 8],
            32,
            5,
            3,
            7,
            4,
            ['f64->f32', sc],
            [store, f32, d, 0, ['f32-mul', [load, f32, x, 0], ['f64->f32', sc]]],
            true
        ),
        xa_air_rt_w1d_x64_ew_routine(
            "rt_w1x_f32_scale_sse",
            vmul,
            [vec, f32, 4],
            16,
            4,
            2,
            3,
            4,
            ['f64->f32', sc],
            [store, f32, d, 0, ['f32-mul', [load, f32, x, 0], ['f64->f32', sc]]],
            true
        ),
        xa_air_rt_w1d_x64_ew_routine(
            "rt_w1x_i32_add_avx",
            vadd,
            [vec, i32, 8],
            32,
            5,
            3,
            7,
            4,
            nil,
            [
                store,
                i32,
                d,
                0,
                [trunc, i32, ['+', [sext, i64, [load, i32, x, 0]], [sext, i64, [load, i32, y, 0]]]]
            ],
            true
        ),
        xa_air_rt_w1d_x64_ew_routine(
            "rt_w1x_i32_add_sse",
            vadd,
            [vec, i32, 4],
            16,
            4,
            2,
            3,
            4,
            nil,
            [
                store,
                i32,
                d,
                0,
                [trunc, i32, ['+', [sext, i64, [load, i32, x, 0]], [sext, i64, [load, i32, y, 0]]]]
            ],
            true
        )
    ].

%% Names of the 16-byte SSE2 kernels whose x86-64 body is also their AArch64 (NEON) arm, unchanged.
xa_air_rt_w1d_a64_shared() ->
    ["rt_w1x_f64_sum_sse", "rt_w1x_f64_dot_sse", "rt_w1x_f64_axpy_sse"].

%% Gives each routine form named in `names` an aarch64 `impl` arm equal to its x86-64 arm; others pass through. Raises
%% unless every name matched exactly one routine, so a rename cannot leave a kernel on its portable stub.
xa_air_rt_w1d_share_x64_arms(Names, Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            case al_truthy(xa_air_rt_w1d_all_once_p(Names, Acc)) of
                true -> lists:reverse(Acc);
                false -> error("xa-air-rt-w1d: a shared x86-64 kernel name matches no routine or several")
            end;
        false ->
            F = al_car(Forms),
            xa_air_rt_w1d_share_x64_arms(
                Names,
                al_cdr(Forms),
                al_cons(case al_truthy(xa_air_rt_w1d_in_list_p(al_nth(1, F), Names)) of
                    true -> xa_air_rt_w1d_add_a64_arm(F);
                    false -> F
                end, Acc)
            )
    end.

%% Number of routine forms in `forms` named `name`.
xa_air_rt_w1d_name_count(Forms, Name, N) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> N;
        false ->
            xa_air_rt_w1d_name_count(
                al_cdr(Forms),
                Name,
                case (al_nth(1, al_car(Forms)) =:= Name) of
                    true -> al_wrap((N + 1));
                    false -> N
                end
            )
    end.

%% Whether every name in `names` names exactly one routine form in `forms`.
xa_air_rt_w1d_all_once_p(Names, Forms) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false -> case (not (xa_air_rt_w1d_name_count(Forms, al_car(Names), 0) == 1)) of
            true -> nil;
            false -> xa_air_rt_w1d_all_once_p(al_cdr(Names), Forms)
        end
    end.

%% Whether an `impl` arm list already has an arm for target symbol `tgt`.
xa_air_rt_w1d_has_arm_p(Arms, Tgt) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Arms)) andalso (al_car(al_car(Arms)) =:= Tgt)) of
            true -> true;
            false -> xa_air_rt_w1d_has_arm_p(al_cdr(Arms), Tgt)
        end
    end.

%% Inserts `(aarch64 . S)` right after the `(x86-64 . S)` arm of a `(routine name params -> rets (attrs ...) (impl ...))`
%% form, raising if the form does not have that shape or already has an aarch64 arm.
xa_air_rt_w1d_add_a64_arm(F) ->
    Impl = al_nth(6, F),
    X86 = case ((is_list(Impl) andalso Impl =/= []) andalso (al_car(Impl) =:= impl)) of
        true -> al_nth(1, Impl);
        false -> nil
    end,
    case (not ((is_list(X86) andalso X86 =/= []) andalso
        (al_car(X86) =:= 'x86-64') andalso
        (xa_list_len(F) == 7) andalso
        (not al_truthy(xa_air_rt_w1d_has_arm_p(al_cdr(Impl), aarch64))))) of
        true -> error(("xa-air-rt-w1d: cannot share the x86-64 arm of " ++ al_str(al_nth(1, F))));
        false ->
            [
                al_nth(0, F),
                al_nth(1, F),
                al_nth(2, F),
                al_nth(3, F),
                al_nth(4, F),
                al_nth(5, F),
                [impl | [X86 | al_cons(al_cons(aarch64, al_cdr(X86)), al_cdr(al_cdr(Impl)))]]
            ]
    end.

%% Part 1 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
%% `rt_w1x_f64_sum_avx`, verbatim in template order.
% local
xa_air_rt_w1d_simd_part_01() ->
    [
        [
            routine,
            "rt_w1x_f64_sum_avx",
            [[p, ptr], [m, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [y0, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [y1, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [y2, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [y3, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [cur, ptr, p],
                            [k, i64, 0],
                            [lim16, i64, ['and', m, -16]],
                            [lim32, i64, ['and', m, -32]],
                            [res, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim32],
                            ['set!', y0, [vadd, y0, [vload, [vec, f64, 4], cur, 0]]],
                            ['set!', y1, [vadd, y1, [vload, [vec, f64, 4], cur, 32]]],
                            ['set!', y2, [vadd, y2, [vload, [vec, f64, 4], cur, 64]]],
                            ['set!', y3, [vadd, y3, [vload, [vec, f64, 4], cur, 96]]],
                            ['set!', y0, [vadd, y0, [vload, [vec, f64, 4], cur, 128]]],
                            ['set!', y1, [vadd, y1, [vload, [vec, f64, 4], cur, 160]]],
                            ['set!', y2, [vadd, y2, [vload, [vec, f64, 4], cur, 192]]],
                            ['set!', y3, [vadd, y3, [vload, [vec, f64, 4], cur, 224]]],
                            ['set!', cur, ['ptr+', cur, 256]],
                            ['set!', k, ['+', k, 32]]
                        ],
                        [
                            'if',
                            ['<', k, lim16],
                            [
                                progn,
                                ['set!', y0, [vadd, y0, [vload, [vec, f64, 4], cur, 0]]],
                                ['set!', y1, [vadd, y1, [vload, [vec, f64, 4], cur, 32]]],
                                ['set!', y2, [vadd, y2, [vload, [vec, f64, 4], cur, 64]]],
                                ['set!', y3, [vadd, y3, [vload, [vec, f64, 4], cur, 96]]],
                                ['set!', cur, ['ptr+', cur, 128]],
                                ['set!', k, ['+', k, 16]]
                            ]
                        ],
                        ['set!', y0, [vadd, y0, y1]],
                        ['set!', y2, [vadd, y2, y3]],
                        ['set!', y0, [vadd, y0, y2]],
                        [
                            while,
                            ['<=', ['+', k, 4], m],
                            ['set!', y0, [vadd, y0, [vload, [vec, f64, 4], cur, 0]]],
                            ['set!', cur, ['ptr+', cur, 32]],
                            ['set!', k, ['+', k, 4]]
                        ],
                        [
                            'let*',
                            [
                                [hi, [vec, f64, 2], [vget, [vec, f64, 2], y0, 1]],
                                [lo, [vec, f64, 2], [vget, [vec, f64, 2], y0, 0]]
                            ],
                            [vzeroupper],
                            [
                                'let',
                                [[x, [vec, f64, 2], [vadd, lo, hi]]],
                                [
                                    'if',
                                    ['<=', ['+', k, 2], m],
                                    [
                                        progn,
                                        ['set!', x, [vadd, x, [vload, [vec, f64, 2], cur, 0]]],
                                        ['set!', cur, ['ptr+', cur, 16]],
                                        ['set!', k, ['+', k, 2]]
                                    ]
                                ],
                                ['set!', res, [fadd, [vget, f64, x, 0], [vget, f64, x, 1]]],
                                ['if', ['<', k, m], ['set!', res, [fadd, res, [load, f64, cur, 0]]]]
                            ]
                        ],
                        [ret, res]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [
                            [a0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [cur, ptr, p],
                            [k, i64, 0],
                            [lim16, i64, ['and', m, -16]],
                            [res, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim16],
                            ['set!', a0, [vadd, a0, [vload, [vec, f64, 2], cur, 0]]],
                            ['set!', b0, [vadd, b0, [vload, [vec, f64, 2], cur, 16]]],
                            ['set!', a1, [vadd, a1, [vload, [vec, f64, 2], cur, 32]]],
                            ['set!', b1, [vadd, b1, [vload, [vec, f64, 2], cur, 48]]],
                            ['set!', a2, [vadd, a2, [vload, [vec, f64, 2], cur, 64]]],
                            ['set!', b2, [vadd, b2, [vload, [vec, f64, 2], cur, 80]]],
                            ['set!', a3, [vadd, a3, [vload, [vec, f64, 2], cur, 96]]],
                            ['set!', b3, [vadd, b3, [vload, [vec, f64, 2], cur, 112]]],
                            ['set!', cur, ['ptr+', cur, 128]],
                            ['set!', k, ['+', k, 16]]
                        ],
                        ['set!', a0, [vadd, a0, a1]],
                        ['set!', b0, [vadd, b0, b1]],
                        ['set!', a2, [vadd, a2, a3]],
                        ['set!', b2, [vadd, b2, b3]],
                        ['set!', a0, [vadd, a0, a2]],
                        ['set!', b0, [vadd, b0, b2]],
                        [
                            while,
                            ['<=', ['+', k, 4], m],
                            ['set!', a0, [vadd, a0, [vload, [vec, f64, 2], cur, 0]]],
                            ['set!', b0, [vadd, b0, [vload, [vec, f64, 2], cur, 16]]],
                            ['set!', cur, ['ptr+', cur, 32]],
                            ['set!', k, ['+', k, 4]]
                        ],
                        [
                            'let',
                            [[x, [vec, f64, 2], [vadd, a0, b0]]],
                            [
                                'if',
                                ['<=', ['+', k, 2], m],
                                [
                                    progn,
                                    ['set!', x, [vadd, x, [vload, [vec, f64, 2], cur, 0]]],
                                    ['set!', cur, ['ptr+', cur, 16]],
                                    ['set!', k, ['+', k, 2]]
                                ]
                            ],
                            ['set!', res, [fadd, [vget, f64, x, 0], [vget, f64, x, 1]]],
                            ['if', ['<', k, m], ['set!', res, [fadd, res, [load, f64, cur, 0]]]]
                        ],
                        [ret, res]
                    ]
                ],
                [portable, [ret, [f, 0.0]]]
            ]
        ]
    ].

%% Part 2 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
%% `rt_w1x_f64_sum_sse`, verbatim in template order.
% local
xa_air_rt_w1d_simd_part_02() ->
    [
        [
            routine,
            "rt_w1x_f64_sum_sse",
            [[p, ptr], [m, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [x0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [x1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [x2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [x3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [cur, ptr, p],
                            [k, i64, 0],
                            [lim8, i64, ['and', m, -8]],
                            [res, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim8],
                            ['set!', x0, [vadd, x0, [vload, [vec, f64, 2], cur, 0]]],
                            ['set!', x1, [vadd, x1, [vload, [vec, f64, 2], cur, 16]]],
                            ['set!', x2, [vadd, x2, [vload, [vec, f64, 2], cur, 32]]],
                            ['set!', x3, [vadd, x3, [vload, [vec, f64, 2], cur, 48]]],
                            ['set!', cur, ['ptr+', cur, 64]],
                            ['set!', k, ['+', k, 8]]
                        ],
                        ['set!', x0, [vadd, x0, x1]],
                        ['set!', x2, [vadd, x2, x3]],
                        ['set!', x0, [vadd, x0, x2]],
                        [
                            while,
                            ['<=', ['+', k, 2], m],
                            ['set!', x0, [vadd, x0, [vload, [vec, f64, 2], cur, 0]]],
                            ['set!', cur, ['ptr+', cur, 16]],
                            ['set!', k, ['+', k, 2]]
                        ],
                        ['set!', res, [fadd, [vget, f64, x0, 0], [vget, f64, x0, 1]]],
                        ['if', ['<', k, m], ['set!', res, [fadd, res, [load, f64, cur, 0]]]],
                        [ret, res]
                    ]
                ],
                [portable, [ret, [f, 0.0]]]
            ]
        ]
    ].

%% Part 3 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
%% `rt_w1x_f64_dot_avx`, verbatim in template order.
% local
xa_air_rt_w1d_simd_part_03() ->
    [
        [
            routine,
            "rt_w1x_f64_dot_avx",
            [[pa, ptr], [pb, ptr], [m, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [y0, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [y1, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [y2, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [y3, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [ca, ptr, pa],
                            [cb, ptr, pb],
                            [k, i64, 0],
                            [lim16, i64, ['and', m, -16]],
                            [lim32, i64, ['and', m, -32]],
                            [res, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim32],
                            ['set!', y0, [vfma, [vload, [vec, f64, 4], ca, 0], [vload, [vec, f64, 4], cb, 0], y0]],
                            ['set!', y1, [vfma, [vload, [vec, f64, 4], ca, 32], [vload, [vec, f64, 4], cb, 32], y1]],
                            ['set!', y2, [vfma, [vload, [vec, f64, 4], ca, 64], [vload, [vec, f64, 4], cb, 64], y2]],
                            ['set!', y3, [vfma, [vload, [vec, f64, 4], ca, 96], [vload, [vec, f64, 4], cb, 96], y3]],
                            ['set!', y0, [vfma, [vload, [vec, f64, 4], ca, 128], [vload, [vec, f64, 4], cb, 128], y0]],
                            ['set!', y1, [vfma, [vload, [vec, f64, 4], ca, 160], [vload, [vec, f64, 4], cb, 160], y1]],
                            ['set!', y2, [vfma, [vload, [vec, f64, 4], ca, 192], [vload, [vec, f64, 4], cb, 192], y2]],
                            ['set!', y3, [vfma, [vload, [vec, f64, 4], ca, 224], [vload, [vec, f64, 4], cb, 224], y3]],
                            ['set!', ca, ['ptr+', ca, 256]],
                            ['set!', cb, ['ptr+', cb, 256]],
                            ['set!', k, ['+', k, 32]]
                        ],
                        [
                            'if',
                            ['<', k, lim16],
                            [
                                progn,
                                ['set!', y0, [vfma, [vload, [vec, f64, 4], ca, 0], [vload, [vec, f64, 4], cb, 0], y0]],
                                ['set!', y1, [vfma, [vload, [vec, f64, 4], ca, 32], [vload, [vec, f64, 4], cb, 32], y1]],
                                ['set!', y2, [vfma, [vload, [vec, f64, 4], ca, 64], [vload, [vec, f64, 4], cb, 64], y2]],
                                ['set!', y3, [vfma, [vload, [vec, f64, 4], ca, 96], [vload, [vec, f64, 4], cb, 96], y3]],
                                ['set!', ca, ['ptr+', ca, 128]],
                                ['set!', cb, ['ptr+', cb, 128]],
                                ['set!', k, ['+', k, 16]]
                            ]
                        ],
                        ['set!', y0, [vadd, y0, y1]],
                        ['set!', y2, [vadd, y2, y3]],
                        ['set!', y0, [vadd, y0, y2]],
                        [
                            while,
                            ['<=', ['+', k, 4], m],
                            ['set!', y0, [vfma, [vload, [vec, f64, 4], ca, 0], [vload, [vec, f64, 4], cb, 0], y0]],
                            ['set!', ca, ['ptr+', ca, 32]],
                            ['set!', cb, ['ptr+', cb, 32]],
                            ['set!', k, ['+', k, 4]]
                        ],
                        [
                            'let*',
                            [
                                [hi, [vec, f64, 2], [vget, [vec, f64, 2], y0, 1]],
                                [lo, [vec, f64, 2], [vget, [vec, f64, 2], y0, 0]]
                            ],
                            [vzeroupper],
                            [
                                'let',
                                [[x, [vec, f64, 2], [vadd, lo, hi]]],
                                [
                                    'if',
                                    ['<=', ['+', k, 2], m],
                                    [
                                        progn,
                                        ['set!', x, [vadd, x, [vmul, [vload, [vec, f64, 2], ca, 0], [vload, [vec, f64, 2], cb, 0]]]],
                                        ['set!', ca, ['ptr+', ca, 16]],
                                        ['set!', cb, ['ptr+', cb, 16]],
                                        ['set!', k, ['+', k, 2]]
                                    ]
                                ],
                                ['set!', res, [fadd, [vget, f64, x, 0], [vget, f64, x, 1]]],
                                ['if', ['<', k, m], ['set!', res, [fadd, res, [fmul, [load, f64, ca, 0], [load, f64, cb, 0]]]]]
                            ]
                        ],
                        [ret, res]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [
                            [a0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [ca, ptr, pa],
                            [cb, ptr, pb],
                            [k, i64, 0],
                            [lim16, i64, ['and', m, -16]],
                            [res, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim16],
                            ['set!', a0, [vfma, [vload, [vec, f64, 2], ca, 0], [vload, [vec, f64, 2], cb, 0], a0]],
                            ['set!', b0, [vfma, [vload, [vec, f64, 2], ca, 16], [vload, [vec, f64, 2], cb, 16], b0]],
                            ['set!', a1, [vfma, [vload, [vec, f64, 2], ca, 32], [vload, [vec, f64, 2], cb, 32], a1]],
                            ['set!', b1, [vfma, [vload, [vec, f64, 2], ca, 48], [vload, [vec, f64, 2], cb, 48], b1]],
                            ['set!', a2, [vfma, [vload, [vec, f64, 2], ca, 64], [vload, [vec, f64, 2], cb, 64], a2]],
                            ['set!', b2, [vfma, [vload, [vec, f64, 2], ca, 80], [vload, [vec, f64, 2], cb, 80], b2]],
                            ['set!', a3, [vfma, [vload, [vec, f64, 2], ca, 96], [vload, [vec, f64, 2], cb, 96], a3]],
                            ['set!', b3, [vfma, [vload, [vec, f64, 2], ca, 112], [vload, [vec, f64, 2], cb, 112], b3]],
                            ['set!', ca, ['ptr+', ca, 128]],
                            ['set!', cb, ['ptr+', cb, 128]],
                            ['set!', k, ['+', k, 16]]
                        ],
                        ['set!', a0, [vadd, a0, a1]],
                        ['set!', b0, [vadd, b0, b1]],
                        ['set!', a2, [vadd, a2, a3]],
                        ['set!', b2, [vadd, b2, b3]],
                        ['set!', a0, [vadd, a0, a2]],
                        ['set!', b0, [vadd, b0, b2]],
                        [
                            while,
                            ['<=', ['+', k, 4], m],
                            ['set!', a0, [vfma, [vload, [vec, f64, 2], ca, 0], [vload, [vec, f64, 2], cb, 0], a0]],
                            ['set!', b0, [vfma, [vload, [vec, f64, 2], ca, 16], [vload, [vec, f64, 2], cb, 16], b0]],
                            ['set!', ca, ['ptr+', ca, 32]],
                            ['set!', cb, ['ptr+', cb, 32]],
                            ['set!', k, ['+', k, 4]]
                        ],
                        [
                            'let',
                            [[x, [vec, f64, 2], [vadd, a0, b0]]],
                            [
                                'if',
                                ['<=', ['+', k, 2], m],
                                [
                                    progn,
                                    ['set!', x, [vadd, x, [vmul, [vload, [vec, f64, 2], ca, 0], [vload, [vec, f64, 2], cb, 0]]]],
                                    ['set!', ca, ['ptr+', ca, 16]],
                                    ['set!', cb, ['ptr+', cb, 16]],
                                    ['set!', k, ['+', k, 2]]
                                ]
                            ],
                            ['set!', res, [fadd, [vget, f64, x, 0], [vget, f64, x, 1]]],
                            ['if', ['<', k, m], ['set!', res, [fadd, res, [fmul, [load, f64, ca, 0], [load, f64, cb, 0]]]]]
                        ],
                        [ret, res]
                    ]
                ],
                [portable, [ret, [f, 0.0]]]
            ]
        ]
    ].

%% Part 4 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
%% `rt_w1x_f64_dot_sse` .. `rt_w1x_f64_axpy_sse` (3 routines), verbatim in template order.
% local
xa_air_rt_w1d_simd_part_04() ->
    [
        [
            routine,
            "rt_w1x_f64_dot_sse",
            [[pa, ptr], [pb, ptr], [m, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [x0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [x1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [x2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [x3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [ca, ptr, pa],
                            [cb, ptr, pb],
                            [k, i64, 0],
                            [lim8, i64, ['and', m, -8]],
                            [res, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim8],
                            ['set!', x0, [vadd, x0, [vmul, [vload, [vec, f64, 2], ca, 0], [vload, [vec, f64, 2], cb, 0]]]],
                            ['set!', x1, [vadd, x1, [vmul, [vload, [vec, f64, 2], ca, 16], [vload, [vec, f64, 2], cb, 16]]]],
                            ['set!', x2, [vadd, x2, [vmul, [vload, [vec, f64, 2], ca, 32], [vload, [vec, f64, 2], cb, 32]]]],
                            ['set!', x3, [vadd, x3, [vmul, [vload, [vec, f64, 2], ca, 48], [vload, [vec, f64, 2], cb, 48]]]],
                            ['set!', ca, ['ptr+', ca, 64]],
                            ['set!', cb, ['ptr+', cb, 64]],
                            ['set!', k, ['+', k, 8]]
                        ],
                        ['set!', x0, [vadd, x0, x1]],
                        ['set!', x2, [vadd, x2, x3]],
                        ['set!', x0, [vadd, x0, x2]],
                        [
                            while,
                            ['<=', ['+', k, 2], m],
                            ['set!', x0, [vadd, x0, [vmul, [vload, [vec, f64, 2], ca, 0], [vload, [vec, f64, 2], cb, 0]]]],
                            ['set!', ca, ['ptr+', ca, 16]],
                            ['set!', cb, ['ptr+', cb, 16]],
                            ['set!', k, ['+', k, 2]]
                        ],
                        ['set!', res, [fadd, [vget, f64, x0, 0], [vget, f64, x0, 1]]],
                        ['if', ['<', k, m], ['set!', res, [fadd, res, [fmul, [load, f64, ca, 0], [load, f64, cb, 0]]]]],
                        [ret, res]
                    ]
                ],
                [portable, [ret, [f, 0.0]]]
            ]
        ],
        [
            routine,
            "rt_w1x_f64_axpy_avx",
            [[dp, i64], [px, i64], [py, i64], [nf, i64], [nu, i64], [sc, f64], [res, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [d, ptr, ['i64->ptr', dp]],
                            [x, ptr, ['i64->ptr', px]],
                            [y, ptr, ['i64->ptr', py]],
                            [vs, [vec, f64, 4], [vbcast, [vec, f64, 4], sc]],
                            [k, i64, [shr, nf, 2]]
                        ],
                        [
                            while,
                            ['>', k, 0],
                            [
                                vstore,
                                [vec, f64, 4],
                                d,
                                0,
                                [vfma, vs, [vload, [vec, f64, 4], x, 0], [vload, [vec, f64, 4], y, 0]]
                            ],
                            [
                                vstore,
                                [vec, f64, 4],
                                d,
                                32,
                                [vfma, vs, [vload, [vec, f64, 4], x, 32], [vload, [vec, f64, 4], y, 32]]
                            ],
                            [
                                vstore,
                                [vec, f64, 4],
                                d,
                                64,
                                [vfma, vs, [vload, [vec, f64, 4], x, 64], [vload, [vec, f64, 4], y, 64]]
                            ],
                            [
                                vstore,
                                [vec, f64, 4],
                                d,
                                96,
                                [vfma, vs, [vload, [vec, f64, 4], x, 96], [vload, [vec, f64, 4], y, 96]]
                            ],
                            ['set!', d, ['ptr+', d, 128]],
                            ['set!', x, ['ptr+', x, 128]],
                            ['set!', y, ['ptr+', y, 128]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        ['set!', k, ['and', nf, 3]],
                        [
                            while,
                            ['>', k, 0],
                            [
                                vstore,
                                [vec, f64, 4],
                                d,
                                0,
                                [vfma, vs, [vload, [vec, f64, 4], x, 0], [vload, [vec, f64, 4], y, 0]]
                            ],
                            ['set!', d, ['ptr+', d, 32]],
                            ['set!', x, ['ptr+', x, 32]],
                            ['set!', y, ['ptr+', y, 32]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [vzeroupper],
                        ['set!', k, nu],
                        [
                            while,
                            ['>', k, 0],
                            [store, f64, d, 0, [fadd, [fmul, [load, f64, x, 0], sc], [load, f64, y, 0]]],
                            ['set!', d, ['ptr+', d, 8]],
                            ['set!', x, ['ptr+', x, 8]],
                            ['set!', y, ['ptr+', y, 8]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [ret, res]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [
                            [d, ptr, ['i64->ptr', dp]],
                            [x, ptr, ['i64->ptr', px]],
                            [y, ptr, ['i64->ptr', py]],
                            [vs, [vec, f64, 2], [vbcast, [vec, f64, 2], sc]],
                            [k, i64, nf]
                        ],
                        [
                            while,
                            ['>', k, 0],
                            [
                                'let*',
                                [
                                    [y0, [vec, f64, 2], [vload, [vec, f64, 2], y, 0]],
                                    [y1, [vec, f64, 2], [vload, [vec, f64, 2], y, 16]],
                                    [x0, [vec, f64, 2], [vload, [vec, f64, 2], x, 0]],
                                    [x1, [vec, f64, 2], [vload, [vec, f64, 2], x, 16]],
                                    [r0, [vec, f64, 2], [vfma, vs, x0, y0]],
                                    [r1, [vec, f64, 2], [vfma, vs, x1, y1]]
                                ],
                                [vstore, [vec, f64, 2], d, 0, r0],
                                [vstore, [vec, f64, 2], d, 16, r1]
                            ],
                            ['set!', d, ['ptr+', d, 32]],
                            ['set!', x, ['ptr+', x, 32]],
                            ['set!', y, ['ptr+', y, 32]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        ['set!', k, nu],
                        [
                            while,
                            ['>', k, 0],
                            [store, f64, d, 0, [fadd, [fmul, [load, f64, x, 0], sc], [load, f64, y, 0]]],
                            ['set!', d, ['ptr+', d, 8]],
                            ['set!', x, ['ptr+', x, 8]],
                            ['set!', y, ['ptr+', y, 8]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [ret, res]
                    ]
                ],
                [portable, [ret, res]]
            ]
        ],
        [
            routine,
            "rt_w1x_f64_axpy_sse",
            [[dp, i64], [px, i64], [py, i64], [nu, i64], [sc, f64], [res, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [d, ptr, ['i64->ptr', dp]],
                            [x, ptr, ['i64->ptr', px]],
                            [y, ptr, ['i64->ptr', py]],
                            [vs, [vec, f64, 2], [vbcast, [vec, f64, 2], sc]],
                            [k, i64, [shr, nu, 1]]
                        ],
                        [
                            while,
                            ['>', k, 0],
                            [
                                vstore,
                                [vec, f64, 2],
                                d,
                                0,
                                [vadd, [vmul, [vload, [vec, f64, 2], x, 0], vs], [vload, [vec, f64, 2], y, 0]]
                            ],
                            ['set!', d, ['ptr+', d, 16]],
                            ['set!', x, ['ptr+', x, 16]],
                            ['set!', y, ['ptr+', y, 16]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [
                            'if',
                            ['!=', ['and', nu, 1], 0],
                            [store, f64, d, 0, [fadd, [fmul, [load, f64, x, 0], sc], [load, f64, y, 0]]]
                        ],
                        [ret, res]
                    ]
                ],
                [portable, [ret, res]]
            ]
        ]
    ].

%% Part 5 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
%% `rt_w1x_f32_sum_avx`, verbatim in template order.
% local
xa_air_rt_w1d_simd_part_05() ->
    [
        [
            routine,
            "rt_w1x_f32_sum_avx",
            [[p, i64], [m, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [y0, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [y1, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [y2, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [y3, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [cur, ptr, ['i64->ptr', p]],
                            [k, i64, 0],
                            [lim16, i64, ['and', m, -16]],
                            [lim32, i64, ['and', m, -32]],
                            [acc, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim32],
                            ['set!', y0, [vadd, y0, [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cur, 0]]]],
                            ['set!', y1, [vadd, y1, [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cur, 16]]]],
                            ['set!', y2, [vadd, y2, [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cur, 32]]]],
                            ['set!', y3, [vadd, y3, [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cur, 48]]]],
                            ['set!', y0, [vadd, y0, [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cur, 64]]]],
                            ['set!', y1, [vadd, y1, [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cur, 80]]]],
                            ['set!', y2, [vadd, y2, [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cur, 96]]]],
                            ['set!', y3, [vadd, y3, [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cur, 112]]]],
                            ['set!', cur, ['ptr+', cur, 128]],
                            ['set!', k, ['+', k, 32]]
                        ],
                        [
                            'if',
                            ['<', k, lim16],
                            [
                                progn,
                                ['set!', y0, [vadd, y0, [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cur, 0]]]],
                                ['set!', y1, [vadd, y1, [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cur, 16]]]],
                                ['set!', y2, [vadd, y2, [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cur, 32]]]],
                                ['set!', y3, [vadd, y3, [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cur, 48]]]],
                                ['set!', cur, ['ptr+', cur, 64]],
                                ['set!', k, ['+', k, 16]]
                            ]
                        ],
                        ['set!', y0, [vadd, y0, y1]],
                        ['set!', y2, [vadd, y2, y3]],
                        ['set!', y0, [vadd, y0, y2]],
                        [
                            while,
                            ['<=', ['+', k, 4], m],
                            ['set!', y0, [vadd, y0, [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cur, 0]]]],
                            ['set!', cur, ['ptr+', cur, 16]],
                            ['set!', k, ['+', k, 4]]
                        ],
                        [
                            'let*',
                            [
                                [hi, [vec, f64, 2], [vget, [vec, f64, 2], y0, 1]],
                                [lo, [vec, f64, 2], [vget, [vec, f64, 2], y0, 0]]
                            ],
                            [vzeroupper],
                            [
                                'set!',
                                acc,
                                [
                                    fadd,
                                    [fadd, [fadd, [fadd, acc, [vget, f64, lo, 0]], [vget, f64, lo, 1]], [vget, f64, hi, 0]],
                                    [vget, f64, hi, 1]
                                ]
                            ]
                        ],
                        [
                            while,
                            ['<', k, m],
                            ['set!', acc, [fadd, acc, ['f32->f64', [load, f32, cur, 0]]]],
                            ['set!', cur, ['ptr+', cur, 4]],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [ret, acc]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [
                            [a0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [cur, ptr, ['i64->ptr', p]],
                            [k, i64, 0],
                            [lim16, i64, ['and', m, -16]],
                            [acc, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim16],
                            ['set!', a0, [vadd, a0, [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cur, 0]]]],
                            ['set!', b0, [vadd, b0, [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cur, 8]]]],
                            ['set!', a1, [vadd, a1, [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cur, 16]]]],
                            ['set!', b1, [vadd, b1, [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cur, 24]]]],
                            ['set!', a2, [vadd, a2, [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cur, 32]]]],
                            ['set!', b2, [vadd, b2, [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cur, 40]]]],
                            ['set!', a3, [vadd, a3, [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cur, 48]]]],
                            ['set!', b3, [vadd, b3, [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cur, 56]]]],
                            ['set!', cur, ['ptr+', cur, 64]],
                            ['set!', k, ['+', k, 16]]
                        ],
                        ['set!', a0, [vadd, a0, a1]],
                        ['set!', b0, [vadd, b0, b1]],
                        ['set!', a2, [vadd, a2, a3]],
                        ['set!', b2, [vadd, b2, b3]],
                        ['set!', a0, [vadd, a0, a2]],
                        ['set!', b0, [vadd, b0, b2]],
                        [
                            while,
                            ['<=', ['+', k, 4], m],
                            ['set!', a0, [vadd, a0, [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cur, 0]]]],
                            ['set!', b0, [vadd, b0, [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cur, 8]]]],
                            ['set!', cur, ['ptr+', cur, 16]],
                            ['set!', k, ['+', k, 4]]
                        ],
                        [
                            'set!',
                            acc,
                            [
                                fadd,
                                [fadd, [fadd, [fadd, acc, [vget, f64, a0, 0]], [vget, f64, a0, 1]], [vget, f64, b0, 0]],
                                [vget, f64, b0, 1]
                            ]
                        ],
                        [
                            while,
                            ['<', k, m],
                            ['set!', acc, [fadd, acc, ['f32->f64', [load, f32, cur, 0]]]],
                            ['set!', cur, ['ptr+', cur, 4]],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [ret, acc]
                    ]
                ],
                [portable, [ret, [f, 0.0]]]
            ]
        ]
    ].

%% Part 6 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
%% `rt_w1x_f32_dot_avx`, verbatim in template order.
% local
xa_air_rt_w1d_simd_part_06() ->
    [
        [
            routine,
            "rt_w1x_f32_dot_avx",
            [[pa, i64], [pb, i64], [m, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [y0, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [y1, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [y2, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [y3, [vec, f64, 4], [vzero, [vec, f64, 4]]],
                            [ca, ptr, ['i64->ptr', pa]],
                            [cb, ptr, ['i64->ptr', pb]],
                            [k, i64, 0],
                            [lim16, i64, ['and', m, -16]],
                            [lim32, i64, ['and', m, -32]],
                            [acc, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim32],
                            [
                                'set!',
                                y0,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], ca, 0]],
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cb, 0]],
                                    y0
                                ]
                            ],
                            [
                                'set!',
                                y1,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], ca, 16]],
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cb, 16]],
                                    y1
                                ]
                            ],
                            [
                                'set!',
                                y2,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], ca, 32]],
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cb, 32]],
                                    y2
                                ]
                            ],
                            [
                                'set!',
                                y3,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], ca, 48]],
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cb, 48]],
                                    y3
                                ]
                            ],
                            [
                                'set!',
                                y0,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], ca, 64]],
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cb, 64]],
                                    y0
                                ]
                            ],
                            [
                                'set!',
                                y1,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], ca, 80]],
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cb, 80]],
                                    y1
                                ]
                            ],
                            [
                                'set!',
                                y2,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], ca, 96]],
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cb, 96]],
                                    y2
                                ]
                            ],
                            [
                                'set!',
                                y3,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], ca, 112]],
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cb, 112]],
                                    y3
                                ]
                            ],
                            ['set!', ca, ['ptr+', ca, 128]],
                            ['set!', cb, ['ptr+', cb, 128]],
                            ['set!', k, ['+', k, 32]]
                        ],
                        [
                            'if',
                            ['<', k, lim16],
                            [
                                progn,
                                [
                                    'set!',
                                    y0,
                                    [
                                        vfma,
                                        [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], ca, 0]],
                                        [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cb, 0]],
                                        y0
                                    ]
                                ],
                                [
                                    'set!',
                                    y1,
                                    [
                                        vfma,
                                        [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], ca, 16]],
                                        [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cb, 16]],
                                        y1
                                    ]
                                ],
                                [
                                    'set!',
                                    y2,
                                    [
                                        vfma,
                                        [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], ca, 32]],
                                        [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cb, 32]],
                                        y2
                                    ]
                                ],
                                [
                                    'set!',
                                    y3,
                                    [
                                        vfma,
                                        [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], ca, 48]],
                                        [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cb, 48]],
                                        y3
                                    ]
                                ],
                                ['set!', ca, ['ptr+', ca, 64]],
                                ['set!', cb, ['ptr+', cb, 64]],
                                ['set!', k, ['+', k, 16]]
                            ]
                        ],
                        ['set!', y0, [vadd, y0, y1]],
                        ['set!', y2, [vadd, y2, y3]],
                        ['set!', y0, [vadd, y0, y2]],
                        [
                            while,
                            ['<=', ['+', k, 4], m],
                            [
                                'set!',
                                y0,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], ca, 0]],
                                    [vwiden, [vec, f64, 4], [vload, [vec, f32, 4], cb, 0]],
                                    y0
                                ]
                            ],
                            ['set!', ca, ['ptr+', ca, 16]],
                            ['set!', cb, ['ptr+', cb, 16]],
                            ['set!', k, ['+', k, 4]]
                        ],
                        [
                            'let*',
                            [
                                [hi, [vec, f64, 2], [vget, [vec, f64, 2], y0, 1]],
                                [lo, [vec, f64, 2], [vget, [vec, f64, 2], y0, 0]]
                            ],
                            [vzeroupper],
                            [
                                'set!',
                                acc,
                                [
                                    fadd,
                                    [fadd, [fadd, [fadd, acc, [vget, f64, lo, 0]], [vget, f64, lo, 1]], [vget, f64, hi, 0]],
                                    [vget, f64, hi, 1]
                                ]
                            ]
                        ],
                        [
                            while,
                            ['<', k, m],
                            [
                                'set!',
                                acc,
                                [fadd, acc, [fmul, ['f32->f64', [load, f32, ca, 0]], ['f32->f64', [load, f32, cb, 0]]]]
                            ],
                            ['set!', ca, ['ptr+', ca, 4]],
                            ['set!', cb, ['ptr+', cb, 4]],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [ret, acc]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [
                            [a0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b0, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b1, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b2, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [a3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [b3, [vec, f64, 2], [vzero, [vec, f64, 2]]],
                            [ca, ptr, ['i64->ptr', pa]],
                            [cb, ptr, ['i64->ptr', pb]],
                            [k, i64, 0],
                            [lim16, i64, ['and', m, -16]],
                            [acc, f64, [f, 0.0]]
                        ],
                        [
                            while,
                            ['<', k, lim16],
                            [
                                'set!',
                                a0,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], ca, 0]],
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cb, 0]],
                                    a0
                                ]
                            ],
                            [
                                'set!',
                                b0,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], ca, 8]],
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cb, 8]],
                                    b0
                                ]
                            ],
                            [
                                'set!',
                                a1,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], ca, 16]],
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cb, 16]],
                                    a1
                                ]
                            ],
                            [
                                'set!',
                                b1,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], ca, 24]],
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cb, 24]],
                                    b1
                                ]
                            ],
                            [
                                'set!',
                                a2,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], ca, 32]],
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cb, 32]],
                                    a2
                                ]
                            ],
                            [
                                'set!',
                                b2,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], ca, 40]],
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cb, 40]],
                                    b2
                                ]
                            ],
                            [
                                'set!',
                                a3,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], ca, 48]],
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cb, 48]],
                                    a3
                                ]
                            ],
                            [
                                'set!',
                                b3,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], ca, 56]],
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cb, 56]],
                                    b3
                                ]
                            ],
                            ['set!', ca, ['ptr+', ca, 64]],
                            ['set!', cb, ['ptr+', cb, 64]],
                            ['set!', k, ['+', k, 16]]
                        ],
                        ['set!', a0, [vadd, a0, a1]],
                        ['set!', b0, [vadd, b0, b1]],
                        ['set!', a2, [vadd, a2, a3]],
                        ['set!', b2, [vadd, b2, b3]],
                        ['set!', a0, [vadd, a0, a2]],
                        ['set!', b0, [vadd, b0, b2]],
                        [
                            while,
                            ['<=', ['+', k, 4], m],
                            [
                                'set!',
                                a0,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], ca, 0]],
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cb, 0]],
                                    a0
                                ]
                            ],
                            [
                                'set!',
                                b0,
                                [
                                    vfma,
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], ca, 8]],
                                    [vwiden, [vec, f64, 2], [vload, [vec, f32, 2], cb, 8]],
                                    b0
                                ]
                            ],
                            ['set!', ca, ['ptr+', ca, 16]],
                            ['set!', cb, ['ptr+', cb, 16]],
                            ['set!', k, ['+', k, 4]]
                        ],
                        [
                            'set!',
                            acc,
                            [
                                fadd,
                                [fadd, [fadd, [fadd, acc, [vget, f64, a0, 0]], [vget, f64, a0, 1]], [vget, f64, b0, 0]],
                                [vget, f64, b0, 1]
                            ]
                        ],
                        [
                            while,
                            ['<', k, m],
                            [
                                'set!',
                                acc,
                                [fadd, acc, [fmul, ['f32->f64', [load, f32, ca, 0]], ['f32->f64', [load, f32, cb, 0]]]]
                            ],
                            ['set!', ca, ['ptr+', ca, 4]],
                            ['set!', cb, ['ptr+', cb, 4]],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [ret, acc]
                    ]
                ],
                [portable, [ret, [f, 0.0]]]
            ]
        ]
    ].

%% Part 7 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
%% `rt_w1x_i32_sum_avx` .. `rt_w1x_find_byte_avx` (3 routines), verbatim in template order.
% local
xa_air_rt_w1d_simd_part_07() ->
    [
        [
            routine,
            "rt_w1x_i32_sum_avx",
            [[p, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [s0, [vec, i64, 4], [vzero, [vec, i64, 4]]],
                            [s1, [vec, i64, 4], [vzero, [vec, i64, 4]]],
                            [s2, [vec, i64, 4], [vzero, [vec, i64, 4]]],
                            [s3, [vec, i64, 4], [vzero, [vec, i64, 4]]],
                            [c, ptr, ['i64->ptr', p]],
                            [k, i64, [shr, n, 4]],
                            [buf, ptr, [alloca, 32]],
                            [s, i64, 0]
                        ],
                        [
                            while,
                            ['>', k, 0],
                            ['set!', s0, [vadd, s0, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 0]]]],
                            ['set!', s1, [vadd, s1, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 16]]]],
                            ['set!', s2, [vadd, s2, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 32]]]],
                            ['set!', s3, [vadd, s3, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 48]]]],
                            ['set!', c, ['ptr+', c, 64]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        ['set!', k, ['and', [shr, n, 2], 3]],
                        [
                            while,
                            ['>', k, 0],
                            ['set!', s0, [vadd, s0, [vwiden, [vec, i64, 4], [vload, [vec, i32, 4], c, 0]]]],
                            ['set!', c, ['ptr+', c, 16]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [vstore, [vec, i64, 4], buf, 0, [vadd, [vadd, s0, s1], [vadd, s2, s3]]],
                        [vzeroupper],
                        [
                            'set!',
                            s,
                            [
                                '+',
                                ['+', [load, i64, buf, 0], [load, i64, buf, 8]],
                                ['+', [load, i64, buf, 16], [load, i64, buf, 24]]
                            ]
                        ],
                        ['set!', k, ['and', n, 3]],
                        [
                            while,
                            ['>', k, 0],
                            ['set!', s, ['+', s, [sext, i64, [load, i32, c, 0]]]],
                            ['set!', c, ['ptr+', c, 4]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [ret, s]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [
                            [s0, [vec, i64, 2], [vzero, [vec, i64, 2]]],
                            [s1, [vec, i64, 2], [vzero, [vec, i64, 2]]],
                            [s2, [vec, i64, 2], [vzero, [vec, i64, 2]]],
                            [s3, [vec, i64, 2], [vzero, [vec, i64, 2]]],
                            [c, ptr, ['i64->ptr', p]],
                            [k, i64, [shr, n, 3]],
                            [s, i64, 0]
                        ],
                        [
                            while,
                            ['>', k, 0],
                            ['set!', s0, [vadd, s0, [vwiden, [vec, i64, 2], [vload, [vec, i32, 2], c, 0]]]],
                            ['set!', s1, [vadd, s1, [vwiden, [vec, i64, 2], [vload, [vec, i32, 2], c, 8]]]],
                            ['set!', s2, [vadd, s2, [vwiden, [vec, i64, 2], [vload, [vec, i32, 2], c, 16]]]],
                            ['set!', s3, [vadd, s3, [vwiden, [vec, i64, 2], [vload, [vec, i32, 2], c, 24]]]],
                            ['set!', c, ['ptr+', c, 32]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        ['set!', s, [vred, add, [vadd, [vadd, s0, s1], [vadd, s2, s3]]]],
                        ['set!', k, ['and', n, 7]],
                        [
                            while,
                            ['>', k, 0],
                            ['set!', s, ['+', s, [sext, i64, [load, i32, c, 0]]]],
                            ['set!', c, ['ptr+', c, 4]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [ret, s]
                    ]
                ],
                [portable, [ret, 0]]
            ]
        ],
        [
            routine,
            "rt_w1x_eq_bytes",
            [[pa, i64], [n, i64], [pb, i64], [lb, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    ['if', ['!=', n, lb], [ret, 0]],
                    ['if', ['==', pa, pb], [ret, 1]],
                    [
                        'if',
                        ['>=', n, 16],
                        [
                            'let',
                            [[a, ptr, ['i64->ptr', pa]], [b, ptr, ['i64->ptr', pb]]],
                            [
                                'if',
                                ['<=', n, 32],
                                [
                                    ret,
                                    [
                                        select,
                                        [
                                            '==',
                                            [
                                                'and',
                                                [vmask, [veq, [vload, [vec, i8, 16], a, 0], [vload, [vec, i8, 16], b, 0]]],
                                                [vmask, [veq, [vload, [vec, i8, 16], a, ['-', n, 16]], [vload, [vec, i8, 16], b, ['-', n, 16]]]]
                                            ],
                                            65535
                                        ],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['and', ['>=', n, 64], ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]],
                                [tailcall, "rt_w1x_eq_bytes_avx", pa, pb, n]
                            ],
                            [
                                'let',
                                [[a0, ptr, a], [b0, ptr, b], [k, i64, [shr, ['-', n, 1], 5]]],
                                [
                                    'if',
                                    [
                                        '!=',
                                        [
                                            'and',
                                            [vmask, [veq, [vload, [vec, i8, 16], a, ['-', n, 32]], [vload, [vec, i8, 16], b, ['-', n, 32]]]],
                                            [vmask, [veq, [vload, [vec, i8, 16], a, ['-', n, 16]], [vload, [vec, i8, 16], b, ['-', n, 16]]]]
                                        ],
                                        65535
                                    ],
                                    [ret, 0]
                                ],
                                [
                                    while,
                                    ['>', k, 0],
                                    [
                                        'if',
                                        [
                                            '!=',
                                            [
                                                'and',
                                                [vmask, [veq, [vload, [vec, i8, 16], a, 0], [vload, [vec, i8, 16], b, 0]]],
                                                [vmask, [veq, [vload, [vec, i8, 16], a, 16], [vload, [vec, i8, 16], b, 16]]]
                                            ],
                                            65535
                                        ],
                                        [ret, 0]
                                    ],
                                    ['set!', a, ['ptr+', a, 32]],
                                    ['set!', b, ['ptr+', b, 32]],
                                    ['set!', k, ['-', k, 1]]
                                ],
                                [ret, 1]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[a, ptr, ['i64->ptr', pa]], [b, ptr, ['i64->ptr', pb]]],
                        [
                            'if',
                            ['>=', n, 8],
                            [
                                ret,
                                [
                                    select,
                                    [
                                        '==',
                                        [
                                            'or',
                                            ['xor', [load, i64, a, 0], [load, i64, b, 0]],
                                            ['xor', [load, i64, a, ['-', n, 8]], [load, i64, b, ['-', n, 8]]]
                                        ],
                                        0
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['>=', n, 4],
                            [
                                ret,
                                [
                                    select,
                                    [
                                        '==',
                                        [
                                            'or',
                                            ['xor', [zext, i64, [load, i32, a, 0]], [zext, i64, [load, i32, b, 0]]],
                                            ['xor', [zext, i64, [load, i32, a, ['-', n, 4]]], [zext, i64, [load, i32, b, ['-', n, 4]]]]
                                        ],
                                        0
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['>=', n, 2],
                            [
                                ret,
                                [
                                    select,
                                    [
                                        '==',
                                        [
                                            'or',
                                            ['xor', [zext, i64, [load, i16, a, 0]], [zext, i64, [load, i16, b, 0]]],
                                            ['xor', [zext, i64, [load, i16, a, ['-', n, 2]]], [zext, i64, [load, i16, b, ['-', n, 2]]]]
                                        ],
                                        0
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['==', n, 1],
                            [ret, [select, ['==', [zext, i64, [load, i8, a, 0]], [zext, i64, [load, i8, b, 0]]], 1, 0]]
                        ],
                        [ret, 1]
                    ]
                ],
                [portable, [ret, 0]]
            ]
        ]
    ].

%% Part 7b of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
%% `rt_w1x_find_byte_avx`, verbatim in template order.
% local
xa_air_rt_w1d_simd_part_07b() ->
    [
        [
            routine,
            "rt_w1x_find_byte_avx",
            [[sp, ptr], [start, i64], [slen, i64], [target, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let*',
                        [
                            [tv, [vec, i8, 32], [vbcast, [vec, i8, 32], target]],
                            [cur, ptr, ['ptr+', sp, start]],
                            [m0, i64, [vmask, [veq, [vload, [vec, i8, 32], cur, 0], tv]]]
                        ],
                        ['if', ['!=', m0, 0], [progn, [vzeroupper], [ret, ['fix-word', [shl, ['+', start, [ctz, m0]], 3]]]]],
                        [
                            'let',
                            [[m1, i64, [vmask, [veq, [vload, [vec, i8, 32], cur, 32], tv]]]],
                            [
                                'if',
                                ['!=', m1, 0],
                                [progn, [vzeroupper], [ret, ['fix-word', [shl, ['+', ['+', start, 32], [ctz, m1]], 3]]]]
                            ]
                        ],
                        ['set!', cur, ['ptr+', cur, 64]],
                        [
                            'if',
                            ['<=', ['+', start, 96], slen],
                            [
                                'let',
                                [[m2, i64, [vmask, [veq, [vload, [vec, i8, 32], cur, 0], tv]]]],
                                [
                                    'if',
                                    ['!=', m2, 0],
                                    [progn, [vzeroupper], [ret, ['fix-word', [shl, ['+', ['+', start, 64], [ctz, m2]], 3]]]]
                                ],
                                ['set!', cur, ['ptr+', cur, 32]]
                            ]
                        ],
                        [
                            'let',
                            [[k, i64, [shr, ['-', slen, ['-', ['ptr->i64', cur], ['ptr->i64', sp]]], 7]]],
                            [
                                while,
                                ['>', k, 0],
                                [
                                    'let*',
                                    [
                                        [
                                            e01,
                                            [vec, i8, 32],
                                            [vor, [veq, [vload, [vec, i8, 32], cur, 0], tv], [veq, [vload, [vec, i8, 32], cur, 32], tv]]
                                        ],
                                        [
                                            e23,
                                            [vec, i8, 32],
                                            [vor, [veq, [vload, [vec, i8, 32], cur, 64], tv], [veq, [vload, [vec, i8, 32], cur, 96], tv]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['!=', [vmask, [vor, e01, e23]], 0],
                                        [progn, ['if', ['==', [vmask, e01], 0], ['set!', cur, ['ptr+', cur, 64]]], [break]]
                                    ]
                                ],
                                ['set!', cur, ['ptr+', cur, 128]],
                                ['set!', k, ['-', k, 1]]
                            ]
                        ],
                        [
                            'let',
                            [[pos, i64, ['-', ['ptr->i64', cur], ['ptr->i64', sp]]]],
                            [
                                while,
                                ['<=', ['+', pos, 32], slen],
                                [
                                    'let',
                                    [[m, i64, [vmask, [veq, [vload, [vec, i8, 32], sp, pos], tv]]]],
                                    ['if', ['!=', m, 0], [progn, [vzeroupper], [ret, ['fix-word', [shl, ['+', pos, [ctz, m]], 3]]]]]
                                ],
                                ['set!', pos, ['+', pos, 32]]
                            ],
                            [
                                'if',
                                ['<', pos, slen],
                                [
                                    'let*',
                                    [
                                        [last, i64, ['-', slen, 32]],
                                        [hm, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_hmask"]]]],
                                        [
                                            m,
                                            i64,
                                            [
                                                'and',
                                                [vmask, [veq, [vload, [vec, i8, 32], sp, last], tv]],
                                                [load, i64, hm, [shl, ['-', pos, last], 3]]
                                            ]
                                        ]
                                    ],
                                    ['if', ['!=', m, 0], [progn, [vzeroupper], [ret, ['fix-word', [shl, ['+', last, [ctz, m]], 3]]]]]
                                ]
                            ],
                            [vzeroupper],
                            [ret, ['i64->val', -8]]
                        ]
                    ]
                ],
                [portable, [ret, ['i64->val', -8]]]
            ]
        ]
    ].

%% Part 8 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
%% `rt_w1x_find_byte_sse`, verbatim in template order.
% local
xa_air_rt_w1d_simd_part_08() ->
    [
        [
            routine,
            "rt_w1x_find_byte_sse",
            [[sp, ptr], [start, i64], [slen, i64], [target, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [['rem', i64, ['-', slen, start]]],
                        [
                            'if',
                            ['<', 'rem', 8],
                            [
                                'let',
                                [[pos, i64, start]],
                                [
                                    while,
                                    ['<', pos, slen],
                                    ['if', ['==', [zext, i64, [load, i8, sp, pos]], target], [ret, ['fix-word', [shl, pos, 3]]]],
                                    ['set!', pos, ['+', pos, 1]]
                                ],
                                [ret, ['i64->val', -8]]
                            ]
                        ],
                        [
                            'if',
                            ['<', 'rem', 16],
                            [
                                'let*',
                                [
                                    [ones, i64, 72340172838076673],
                                    [highs, i64, -9187201950435737472],
                                    [pat, i64, ['*', target, ones]],
                                    [x0, i64, ['xor', [load, i64, sp, start], pat]],
                                    [hz0, i64, ['and', ['and', ['-', x0, ones], ['xor', x0, -1]], highs]]
                                ],
                                ['if', ['!=', hz0, 0], [ret, ['fix-word', [shl, ['+', start, [shr, [ctz, hz0], 3]], 3]]]],
                                [
                                    'let*',
                                    [
                                        [last8, i64, ['-', slen, 8]],
                                        [x1, i64, ['xor', [load, i64, sp, last8], pat]],
                                        [hz1, i64, ['and', ['and', ['-', x1, ones], ['xor', x1, -1]], highs]]
                                    ],
                                    ['if', ['!=', hz1, 0], [ret, ['fix-word', [shl, ['+', last8, [shr, [ctz, hz1], 3]], 3]]]],
                                    [ret, ['i64->val', -8]]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [tv, [vec, i8, 16], [vbcast, [vec, i8, 16], target]],
                                [cur, ptr, ['ptr+', sp, start]],
                                [k, i64, [shr, 'rem', 5]]
                            ],
                            [
                                'if',
                                ['>', k, 0],
                                [
                                    while,
                                    ['==', 0, 0],
                                    [
                                        'let',
                                        [
                                            [
                                                m,
                                                i64,
                                                [
                                                    'or',
                                                    [vmask, [veq, [vload, [vec, i8, 16], cur, 0], tv]],
                                                    [shl, [vmask, [veq, [vload, [vec, i8, 16], cur, 16], tv]], 16]
                                                ]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['!=', m, 0],
                                            [ret, ['fix-word', [shl, ['+', ['-', ['ptr->i64', cur], ['ptr->i64', sp]], [ctz, m]], 3]]]
                                        ]
                                    ],
                                    ['set!', cur, ['ptr+', cur, 32]],
                                    ['set!', k, ['-', k, 1]],
                                    ['if', ['==', k, 0], [break]]
                                ]
                            ],
                            [
                                'let',
                                [[pos, i64, ['-', ['ptr->i64', cur], ['ptr->i64', sp]]]],
                                [
                                    'if',
                                    ['<=', ['+', pos, 16], slen],
                                    [
                                        'let',
                                        [[m, i64, [vmask, [veq, [vload, [vec, i8, 16], cur, 0], tv]]]],
                                        ['if', ['!=', m, 0], [ret, ['fix-word', [shl, ['+', pos, [ctz, m]], 3]]]],
                                        ['set!', pos, ['+', pos, 16]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['<', pos, slen],
                                    [
                                        'let*',
                                        [
                                            [last, i64, ['-', slen, 16]],
                                            [hm, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_hmask"]]]],
                                            [
                                                m,
                                                i64,
                                                [
                                                    'and',
                                                    [vmask, [veq, [vload, [vec, i8, 16], sp, last], tv]],
                                                    [load, i64, hm, [shl, ['-', pos, last], 3]]
                                                ]
                                            ]
                                        ],
                                        ['if', ['!=', m, 0], [ret, ['fix-word', [shl, ['+', last, [ctz, m]], 3]]]]
                                    ]
                                ],
                                [ret, ['i64->val', -8]]
                            ]
                        ]
                    ]
                ],
                [
                    aarch64,
                    [
                        'if',
                        ['>', ['+', start, 16], slen],
                        [
                            'let',
                            [[pos, i64, start]],
                            [
                                while,
                                ['<', pos, slen],
                                ['if', ['==', [zext, i64, [load, i8, sp, pos]], target], [ret, ['fix-word', [shl, pos, 3]]]],
                                ['set!', pos, ['+', pos, 1]]
                            ],
                            [ret, ['i64->val', -8]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [tv, [vec, i8, 16], [vbcast, [vec, i8, 16], target]],
                            [cur, ptr, ['ptr+', sp, start]],
                            [k, i64, [shr, ['-', slen, start], 5]]
                        ],
                        [
                            while,
                            ['>', k, 0],
                            [
                                'let',
                                [
                                    [e0, [vec, i8, 16], [veq, [vload, [vec, i8, 16], cur, 0], tv]],
                                    [e1, [vec, i8, 16], [veq, [vload, [vec, i8, 16], cur, 16], tv]]
                                ],
                                [
                                    'if',
                                    ['!=', [vred, min, [vor, e0, e1]], 0],
                                    [
                                        'let',
                                        [[at, i64, ['-', ['ptr->i64', cur], ['ptr->i64', sp]]], [m0, i64, [vmask, e0]]],
                                        ['if', ['!=', m0, 0], [ret, ['fix-word', [shl, ['+', at, [ctz, m0]], 3]]]],
                                        [ret, ['fix-word', [shl, ['+', ['+', at, 16], [ctz, [vmask, e1]]], 3]]]
                                    ]
                                ]
                            ],
                            ['set!', cur, ['ptr+', cur, 32]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [
                            'let',
                            [[pos, i64, ['-', ['ptr->i64', cur], ['ptr->i64', sp]]]],
                            [
                                'if',
                                ['<=', ['+', pos, 16], slen],
                                [
                                    'let',
                                    [[e, [vec, i8, 16], [veq, [vload, [vec, i8, 16], cur, 0], tv]]],
                                    ['if', ['!=', [vred, min, e], 0], [ret, ['fix-word', [shl, ['+', pos, [ctz, [vmask, e]]], 3]]]],
                                    ['set!', pos, ['+', pos, 16]]
                                ]
                            ],
                            [
                                'if',
                                ['<', pos, slen],
                                [
                                    'let*',
                                    [
                                        [last, i64, ['-', slen, 16]],
                                        [hm, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_hmask"]]]],
                                        [
                                            m,
                                            i64,
                                            [
                                                'and',
                                                [vmask, [veq, [vload, [vec, i8, 16], sp, last], tv]],
                                                [load, i64, hm, [shl, ['-', pos, last], 3]]
                                            ]
                                        ]
                                    ],
                                    ['if', ['!=', m, 0], [ret, ['fix-word', [shl, ['+', last, [ctz, m]], 3]]]]
                                ]
                            ],
                            [ret, ['i64->val', -8]]
                        ]
                    ]
                ],
                [portable, [ret, ['i64->val', -8]]]
            ]
        ]
    ].

%% Part 8b of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
%% `rt_w1x_skip_ws_avx`, verbatim in template order.
% local
xa_air_rt_w1d_simd_part_08b() ->
    [
        [
            routine,
            "rt_w1x_skip_ws_avx",
            [[sp, ptr], [pos, i64], [slen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let*',
                        [
                            [tb, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_ws"]]]],
                            [k0, [vec, i8, 32], [vload, [vec, i8, 32], tb, 0]],
                            [k1, [vec, i8, 32], [vload, [vec, i8, 32], tb, 32]],
                            [k2, [vec, i8, 32], [vload, [vec, i8, 32], tb, 64]],
                            [k3, [vec, i8, 32], [vload, [vec, i8, 32], tb, 96]],
                            [all, i64, 4294967295],
                            [cur, ptr, ['ptr+', sp, pos]],
                            [k, i64, [shr, ['-', slen, pos], 6]]
                        ],
                        [
                            while,
                            ['>', k, 0],
                            [
                                'let*',
                                [
                                    [v0, [vec, i8, 32], [vload, [vec, i8, 32], cur, 0]],
                                    [v1, [vec, i8, 32], [vload, [vec, i8, 32], cur, 32]],
                                    [m0, i64, [vmask, [vor, [vor, [veq, v0, k0], [veq, v0, k1]], [vor, [veq, v0, k2], [veq, v0, k3]]]]],
                                    [m1, i64, [vmask, [vor, [vor, [veq, v1, k0], [veq, v1, k1]], [vor, [veq, v1, k2], [veq, v1, k3]]]]]
                                ],
                                [
                                    'if',
                                    ['!=', ['and', m0, m1], all],
                                    [
                                        'let',
                                        [[at, i64, ['-', ['ptr->i64', cur], ['ptr->i64', sp]]]],
                                        [vzeroupper],
                                        ['if', ['!=', m0, all], [ret, ['fix-word', [shl, ['+', at, [ctz, ['xor', m0, all]]], 3]]]],
                                        [ret, ['fix-word', [shl, ['+', ['+', at, 32], [ctz, ['xor', m1, all]]], 3]]]
                                    ]
                                ]
                            ],
                            ['set!', cur, ['ptr+', cur, 64]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        ['set!', pos, ['-', ['ptr->i64', cur], ['ptr->i64', sp]]],
                        [
                            'if',
                            ['<=', ['+', pos, 32], slen],
                            [
                                'let*',
                                [
                                    [v, [vec, i8, 32], [vload, [vec, i8, 32], cur, 0]],
                                    [m, i64, [vmask, [vor, [vor, [veq, v, k0], [veq, v, k1]], [vor, [veq, v, k2], [veq, v, k3]]]]]
                                ],
                                [
                                    'if',
                                    ['!=', m, all],
                                    [progn, [vzeroupper], [ret, ['fix-word', [shl, ['+', pos, [ctz, ['xor', m, all]]], 3]]]]
                                ],
                                ['set!', pos, ['+', pos, 32]]
                            ]
                        ],
                        [
                            'if',
                            ['<', pos, slen],
                            [
                                'let*',
                                [
                                    [last, i64, ['-', slen, 32]],
                                    [hm, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_hmask"]]]],
                                    [v, [vec, i8, 32], [vload, [vec, i8, 32], sp, last]],
                                    [
                                        m,
                                        i64,
                                        [
                                            'and',
                                            ['xor', [vmask, [vor, [vor, [veq, v, k0], [veq, v, k1]], [vor, [veq, v, k2], [veq, v, k3]]]], all],
                                            [load, i64, hm, [shl, ['-', pos, last], 3]]
                                        ]
                                    ]
                                ],
                                ['if', ['!=', m, 0], [progn, [vzeroupper], [ret, ['fix-word', [shl, ['+', last, [ctz, m]], 3]]]]]
                            ]
                        ],
                        [vzeroupper],
                        [ret, ['fix-word', [shl, slen, 3]]]
                    ]
                ],
                [
                    windows,
                    [
                        'let*',
                        [
                            [tb, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_ws"]]]],
                            [k0, [vec, i8, 16], [vload, [vec, i8, 16], tb, 0]],
                            [k1, [vec, i8, 16], [vload, [vec, i8, 16], tb, 32]],
                            [k2, [vec, i8, 16], [vload, [vec, i8, 16], tb, 64]],
                            [k3, [vec, i8, 16], [vload, [vec, i8, 16], tb, 96]],
                            [cur, ptr, ['ptr+', sp, pos]]
                        ],
                        [
                            while,
                            ['<=', ['+', pos, 16], slen],
                            [
                                'let*',
                                [
                                    [v, [vec, i8, 16], [vload, [vec, i8, 16], cur, 0]],
                                    [
                                        m,
                                        i64,
                                        ['xor', [vmask, [vor, [vor, [veq, v, k0], [veq, v, k1]], [vor, [veq, v, k2], [veq, v, k3]]]], 65535]
                                    ]
                                ],
                                ['if', ['!=', m, 0], [ret, ['fix-word', [shl, ['+', pos, [ctz, m]], 3]]]]
                            ],
                            ['set!', cur, ['ptr+', cur, 16]],
                            ['set!', pos, ['+', pos, 16]]
                        ],
                        [
                            'if',
                            ['<', pos, slen],
                            [
                                'let*',
                                [
                                    [last, i64, ['-', slen, 16]],
                                    [hm, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_hmask"]]]],
                                    [v, [vec, i8, 16], [vload, [vec, i8, 16], sp, last]],
                                    [
                                        m,
                                        i64,
                                        [
                                            'and',
                                            ['xor', [vmask, [vor, [vor, [veq, v, k0], [veq, v, k1]], [vor, [veq, v, k2], [veq, v, k3]]]], 65535],
                                            [load, i64, hm, [shl, ['-', pos, last], 3]]
                                        ]
                                    ]
                                ],
                                ['if', ['!=', m, 0], [ret, ['fix-word', [shl, ['+', last, [ctz, m]], 3]]]]
                            ]
                        ],
                        [ret, ['fix-word', [shl, slen, 3]]]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let*',
                        [
                            [tb, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_ws"]]]],
                            [k0, [vec, i8, 16], [vload, [vec, i8, 16], tb, 0]],
                            [k1, [vec, i8, 16], [vload, [vec, i8, 16], tb, 32]],
                            [k2, [vec, i8, 16], [vload, [vec, i8, 16], tb, 64]],
                            [k3, [vec, i8, 16], [vload, [vec, i8, 16], tb, 96]],
                            [cur, ptr, ['ptr+', sp, pos]]
                        ],
                        [
                            while,
                            ['<=', ['+', pos, 16], slen],
                            [
                                'let*',
                                [
                                    [v, [vec, i8, 16], [vload, [vec, i8, 16], cur, 0]],
                                    [w, [vec, i8, 16], [vor, [vor, [veq, v, k0], [veq, v, k1]], [vor, [veq, v, k2], [veq, v, k3]]]]
                                ],
                                [
                                    'if',
                                    ['==', [vred, max, w], 0],
                                    [ret, ['fix-word', [shl, ['+', pos, [ctz, ['xor', [vmask, w], 65535]]], 3]]]
                                ]
                            ],
                            ['set!', cur, ['ptr+', cur, 16]],
                            ['set!', pos, ['+', pos, 16]]
                        ],
                        [
                            'if',
                            ['<', pos, slen],
                            [
                                'let*',
                                [
                                    [last, i64, ['-', slen, 16]],
                                    [hm, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_hmask"]]]],
                                    [v, [vec, i8, 16], [vload, [vec, i8, 16], sp, last]],
                                    [
                                        m,
                                        i64,
                                        [
                                            'and',
                                            ['xor', [vmask, [vor, [vor, [veq, v, k0], [veq, v, k1]], [vor, [veq, v, k2], [veq, v, k3]]]], 65535],
                                            [load, i64, hm, [shl, ['-', pos, last], 3]]
                                        ]
                                    ]
                                ],
                                ['if', ['!=', m, 0], [ret, ['fix-word', [shl, ['+', last, [ctz, m]], 3]]]]
                            ]
                        ],
                        [ret, ['fix-word', [shl, slen, 3]]]
                    ]
                ],
                [portable, [ret, [nil]]]
            ]
        ]
    ].

%% Part 9 of the register-resident SIMD kernel bundle assembled by xa-air-rt-w1d-x64-simd-routines:
%% `rt_w1x_scan_atom_avx`, verbatim in template order.
% local
xa_air_rt_w1d_simd_part_09() ->
    [
        [
            routine,
            "rt_w1x_scan_atom_avx",
            [[sp, ptr], [pos, i64], [slen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let*',
                        [
                            [ak, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_atom_k"]]]],
                            [c45, i64, ['or', 45, ['and', pos, 0]]],
                            [k45, [vec, i8, 32], [vbcast, [vec, i8, 32], c45]],
                            [k59, [vec, i8, 32], [vload, [vec, i8, 32], ak, 32]],
                            [k96, [vec, i8, 32], [vload, [vec, i8, 32], ak, 64]],
                            [lut, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_lut_delim"]]]]
                        ],
                        [
                            while,
                            ['<=', ['+', pos, 64], slen],
                            [
                                'let*',
                                [
                                    [v0, [vec, i8, 32], [vload, [vec, i8, 32], sp, pos]],
                                    [v1, [vec, i8, 32], [vload, [vec, i8, 32], sp, ['+', pos, 32]]],
                                    [a0, [vec, i8, 32], [vor, [vgt, k45, v0], [vor, [veq, v0, k59], [veq, v0, k96]]]],
                                    [a1, [vec, i8, 32], [vor, [vgt, k45, v1], [vor, [veq, v1, k59], [veq, v1, k96]]]]
                                ],
                                [
                                    'if',
                                    ['!=', [vmask, [vor, a0, a1]], 0],
                                    [
                                        'let',
                                        [[m0, i64, [vmask, a0]]],
                                        [
                                            while,
                                            ['!=', m0, 0],
                                            [
                                                'let',
                                                [[idx, i64, ['+', pos, [ctz, m0]]]],
                                                [
                                                    'if',
                                                    ['!=', [zext, i64, [load, i8, lut, [zext, i64, [load, i8, sp, idx]]]], 0],
                                                    [progn, [vzeroupper], [ret, ['fix-word', [shl, idx, 3]]]]
                                                ],
                                                ['set!', m0, ['and', m0, ['-', m0, 1]]]
                                            ]
                                        ],
                                        [
                                            'let',
                                            [[m1, i64, [vmask, a1]]],
                                            [
                                                while,
                                                ['!=', m1, 0],
                                                [
                                                    'let',
                                                    [[idx, i64, ['+', ['+', pos, 32], [ctz, m1]]]],
                                                    [
                                                        'if',
                                                        ['!=', [zext, i64, [load, i8, lut, [zext, i64, [load, i8, sp, idx]]]], 0],
                                                        [progn, [vzeroupper], [ret, ['fix-word', [shl, idx, 3]]]]
                                                    ],
                                                    ['set!', m1, ['and', m1, ['-', m1, 1]]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', pos, ['+', pos, 64]]
                        ],
                        [
                            'if',
                            ['<=', ['+', pos, 32], slen],
                            [
                                'let*',
                                [
                                    [v, [vec, i8, 32], [vload, [vec, i8, 32], sp, pos]],
                                    [m, i64, [vmask, [vor, [vgt, k45, v], [vor, [veq, v, k59], [veq, v, k96]]]]]
                                ],
                                [
                                    while,
                                    ['!=', m, 0],
                                    [
                                        'let',
                                        [[idx, i64, ['+', pos, [ctz, m]]]],
                                        [
                                            'if',
                                            ['!=', [zext, i64, [load, i8, lut, [zext, i64, [load, i8, sp, idx]]]], 0],
                                            [progn, [vzeroupper], [ret, ['fix-word', [shl, idx, 3]]]]
                                        ],
                                        ['set!', m, ['and', m, ['-', m, 1]]]
                                    ]
                                ],
                                ['set!', pos, ['+', pos, 32]]
                            ]
                        ],
                        [
                            'if',
                            ['<', pos, slen],
                            [
                                'let*',
                                [
                                    [last, i64, ['-', slen, 32]],
                                    [v, [vec, i8, 32], [vload, [vec, i8, 32], sp, last]],
                                    [hm, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_hmask"]]]],
                                    [
                                        m,
                                        i64,
                                        [
                                            'and',
                                            [vmask, [vor, [vgt, k45, v], [vor, [veq, v, k59], [veq, v, k96]]]],
                                            [load, i64, hm, [shl, ['-', pos, last], 3]]
                                        ]
                                    ]
                                ],
                                [
                                    while,
                                    ['!=', m, 0],
                                    [
                                        'let',
                                        [[idx, i64, ['+', last, [ctz, m]]]],
                                        [
                                            'if',
                                            ['!=', [zext, i64, [load, i8, lut, [zext, i64, [load, i8, sp, idx]]]], 0],
                                            [progn, [vzeroupper], [ret, ['fix-word', [shl, idx, 3]]]]
                                        ],
                                        ['set!', m, ['and', m, ['-', m, 1]]]
                                    ]
                                ]
                            ]
                        ],
                        [vzeroupper],
                        [ret, ['fix-word', [shl, slen, 3]]]
                    ]
                ],
                [
                    windows,
                    [
                        'let*',
                        [
                            [ak, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_atom_k"]]]],
                            [k211, [vec, i8, 16], [vload, [vec, i8, 16], ak, 0]],
                            [k59, [vec, i8, 16], [vload, [vec, i8, 16], ak, 32]],
                            [k96, [vec, i8, 16], [vload, [vec, i8, 16], ak, 64]],
                            [lut, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_lut_delim"]]]]
                        ],
                        [
                            while,
                            ['<=', ['+', pos, 16], slen],
                            [
                                'let*',
                                [
                                    [v, [vec, i8, 16], [vload, [vec, i8, 16], sp, pos]],
                                    [m, i64, [vmask, [vor, [vor, [vadd, v, k211], v], [vor, [veq, v, k59], [veq, v, k96]]]]]
                                ],
                                [
                                    while,
                                    ['!=', m, 0],
                                    [
                                        'let',
                                        [[idx, i64, ['+', pos, [ctz, m]]]],
                                        [
                                            'if',
                                            ['!=', [zext, i64, [load, i8, lut, [zext, i64, [load, i8, sp, idx]]]], 0],
                                            [ret, ['fix-word', [shl, idx, 3]]]
                                        ],
                                        ['set!', m, ['and', m, ['-', m, 1]]]
                                    ]
                                ]
                            ],
                            ['set!', pos, ['+', pos, 16]]
                        ],
                        [
                            'if',
                            ['<', pos, slen],
                            [
                                'let*',
                                [
                                    [last, i64, ['-', slen, 16]],
                                    [v, [vec, i8, 16], [vload, [vec, i8, 16], sp, last]],
                                    [hm, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_hmask"]]]],
                                    [
                                        m,
                                        i64,
                                        [
                                            'and',
                                            [vmask, [vor, [vor, [vadd, v, k211], v], [vor, [veq, v, k59], [veq, v, k96]]]],
                                            [load, i64, hm, [shl, ['-', pos, last], 3]]
                                        ]
                                    ]
                                ],
                                [
                                    while,
                                    ['!=', m, 0],
                                    [
                                        'let',
                                        [[idx, i64, ['+', last, [ctz, m]]]],
                                        [
                                            'if',
                                            ['!=', [zext, i64, [load, i8, lut, [zext, i64, [load, i8, sp, idx]]]], 0],
                                            [ret, ['fix-word', [shl, idx, 3]]]
                                        ],
                                        ['set!', m, ['and', m, ['-', m, 1]]]
                                    ]
                                ]
                            ]
                        ],
                        [ret, ['fix-word', [shl, slen, 3]]]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let*',
                        [
                            [ak, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_atom_k"]]]],
                            [k211, [vec, i8, 16], [vload, [vec, i8, 16], ak, 0]],
                            [k59, [vec, i8, 16], [vload, [vec, i8, 16], ak, 32]],
                            [k96, [vec, i8, 16], [vload, [vec, i8, 16], ak, 64]],
                            [lut, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_lut_delim"]]]]
                        ],
                        [
                            while,
                            ['<=', ['+', pos, 16], slen],
                            [
                                'let*',
                                [
                                    [v, [vec, i8, 16], [vload, [vec, i8, 16], sp, pos]],
                                    [acc, [vec, i8, 16], [vor, [vor, [vadd, v, k211], v], [vor, [veq, v, k59], [veq, v, k96]]]]
                                ],
                                [
                                    'if',
                                    ['<', [vred, min, acc], 0],
                                    [
                                        'let',
                                        [[m, i64, [vmask, acc]]],
                                        [
                                            while,
                                            ['!=', m, 0],
                                            [
                                                'let',
                                                [[idx, i64, ['+', pos, [ctz, m]]]],
                                                [
                                                    'if',
                                                    ['!=', [zext, i64, [load, i8, lut, [zext, i64, [load, i8, sp, idx]]]], 0],
                                                    [ret, ['fix-word', [shl, idx, 3]]]
                                                ],
                                                ['set!', m, ['and', m, ['-', m, 1]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', pos, ['+', pos, 16]]
                        ],
                        [
                            'if',
                            ['<', pos, slen],
                            [
                                'let*',
                                [
                                    [last, i64, ['-', slen, 16]],
                                    [v, [vec, i8, 16], [vload, [vec, i8, 16], sp, last]],
                                    [hm, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_hmask"]]]],
                                    [
                                        m,
                                        i64,
                                        [
                                            'and',
                                            [vmask, [vor, [vor, [vadd, v, k211], v], [vor, [veq, v, k59], [veq, v, k96]]]],
                                            [load, i64, hm, [shl, ['-', pos, last], 3]]
                                        ]
                                    ]
                                ],
                                [
                                    while,
                                    ['!=', m, 0],
                                    [
                                        'let',
                                        [[idx, i64, ['+', last, [ctz, m]]]],
                                        [
                                            'if',
                                            ['!=', [zext, i64, [load, i8, lut, [zext, i64, [load, i8, sp, idx]]]], 0],
                                            [ret, ['fix-word', [shl, idx, 3]]]
                                        ],
                                        ['set!', m, ['and', m, ['-', m, 1]]]
                                    ]
                                ]
                            ]
                        ],
                        [ret, ['fix-word', [shl, slen, 3]]]
                    ]
                ],
                [portable, [ret, [nil]]]
            ]
        ]
    ].

%% Returns the register-resident SIMD kernels behind the f64/f32/i32/u8 vector primitives and byte scans. Each keeps the
%% exact lane grouping and reduction order of its portable caller, so results are
%% bit-identical; 256-bit (AVX2) regions end in a single vzeroupper. AArch64 mirrors the AVX2+FMA order
%% (rt_has_avx2_fma = 1): the `_avx` routines carry 128-bit NEON arms of the same order and the 16-byte SSE2 bodies
%% double as NEON arms (xa-air-rt-w1d-a64-shared). Only the x86-64 and aarch64 arms of the callers' `impl` forms reach
%% them, so their portable arms are unreachable stubs.
%% AVX2 range-filter count & write kernels for i32-vec (8/16 lanes per iter via vpcmpgtd + vmovmskps).
% local
xa_air_rt_w1d_simd_filter_i32() ->
    [
        [
            routine,
            "rt_w1x_i32_filter_count_avx",
            [[vp, ptr], [lo, i64], [hi, i64], [mn, i64], [mx, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [vmn, [vec, i32, 8], [vbcast, [vec, i32, 8], mn]],
                            [vmx, [vec, i32, 8], [vbcast, [vec, i32, 8], mx]],
                            [cur, ptr, ['ptr+', vp, [shl, lo, 2]]],
                            [i, i64, lo],
                            [lim16, i64, ['-', hi, 15]],
                            [k, i64, 0]
                        ],
                        [
                            while,
                            ['<', i, lim16],
                            [
                                'let*',
                                [
                                    [x0, [vec, i32, 8], [vload, [vec, i32, 8], cur, 0]],
                                    [x1, [vec, i32, 8], [vload, [vec, i32, 8], cur, 32]],
                                    [m0, i64, ['xor', [vmask, [vor, [vgt, vmn, x0], [vgt, x0, vmx]]], 255]],
                                    [m1, i64, ['xor', [vmask, [vor, [vgt, vmn, x1], [vgt, x1, vmx]]], 255]]
                                ],
                                ['set!', k, ['+', k, [popcnt, ['or', m0, [shl, m1, 8]]]]],
                                ['set!', cur, ['ptr+', cur, 64]],
                                ['set!', i, ['+', i, 16]]
                            ]
                        ],
                        [vzeroupper],
                        [
                            'let',
                            [[span, i64, ['-', mx, mn]]],
                            [
                                while,
                                ['<', i, hi],
                                [
                                    'set!',
                                    k,
                                    ['+', k, [select, ['u<=', ['-', [sext, i64, [loadx, i32, vp, i, 4, 0]], mn], span], 1, 0]]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ],
                        [ret, k]
                    ]
                ],
                [portable, [ret, 0]]
            ]
        ],
        [
            routine,
            "rt_w1x_i32_filter_write_avx",
            [[vp, ptr], [dst, ptr], [lo, i64], [hi, i64], [mn, i64], [mx, i64], [k_lim, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [vmn, [vec, i32, 8], [vbcast, [vec, i32, 8], mn]],
                            [vmx, [vec, i32, 8], [vbcast, [vec, i32, 8], mx]],
                            [lut, i64, ['val->i64', [data, "rt_d_mask8_idx"]]],
                            [cur, ptr, ['ptr+', vp, [shl, lo, 2]]],
                            [i, i64, lo],
                            [lim8, i64, ['-', hi, 7]],
                            [k, i64, 0]
                        ],
                        [
                            while,
                            ['<', i, lim8],
                            [
                                'let*',
                                [
                                    [x0, [vec, i32, 8], [vload, [vec, i32, 8], cur, 0]],
                                    [m, i64, ['xor', [vmask, [vor, [vgt, vmn, x0], [vgt, x0, vmx]]], 255]]
                                ],
                                [
                                    'if',
                                    ['!=', m, 0],
                                    [
                                        'let',
                                        [[cnt, i64, [popcnt, m]], [w, i64, [load, i64, ['i64->ptr', ['+', lut, [shl, m, 3]]], 0]]],
                                        [
                                            'if',
                                            ['u<=', ['+', k, 8], k_lim],
                                            [
                                                progn,
                                                [storex, i32, dst, k, 4, 0, [trunc, i32, ['+', i, ['and', w, 7]]]],
                                                [storex, i32, dst, k, 4, 4, [trunc, i32, ['+', i, ['and', [shr, w, 8], 7]]]],
                                                [storex, i32, dst, k, 4, 8, [trunc, i32, ['+', i, ['and', [shr, w, 16], 7]]]],
                                                [storex, i32, dst, k, 4, 12, [trunc, i32, ['+', i, ['and', [shr, w, 24], 7]]]],
                                                [storex, i32, dst, k, 4, 16, [trunc, i32, ['+', i, ['and', [shr, w, 32], 7]]]],
                                                [storex, i32, dst, k, 4, 20, [trunc, i32, ['+', i, ['and', [shr, w, 40], 7]]]],
                                                [storex, i32, dst, k, 4, 24, [trunc, i32, ['+', i, ['and', [shr, w, 48], 7]]]],
                                                [storex, i32, dst, k, 4, 28, [trunc, i32, ['+', i, ['and', [shr, w, 56], 7]]]],
                                                ['set!', k, ['+', k, cnt]]
                                            ],
                                            [
                                                'let',
                                                [['rem', i64, cnt]],
                                                [
                                                    while,
                                                    ['>', 'rem', 0],
                                                    [storex, i32, dst, k, 4, 0, [trunc, i32, ['+', i, ['and', w, 7]]]],
                                                    ['set!', w, [shr, w, 8]],
                                                    ['set!', k, ['+', k, 1]],
                                                    ['set!', 'rem', ['-', 'rem', 1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                ['set!', cur, ['ptr+', cur, 32]],
                                ['set!', i, ['+', i, 8]]
                            ]
                        ],
                        [vzeroupper],
                        [
                            'let',
                            [[span, i64, ['-', mx, mn]]],
                            [
                                while,
                                ['<', i, hi],
                                [
                                    'if',
                                    ['u<=', ['-', [sext, i64, [loadx, i32, vp, i, 4, 0]], mn], span],
                                    [progn, [storex, i32, dst, k, 4, 0, [trunc, i32, i]], ['set!', k, ['+', k, 1]]]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ],
                        [ret, k]
                    ]
                ],
                [portable, [ret, 0]]
            ]
        ],
        [
            routine,
            "rt_w1x_i32_mask_range_avx",
            [[vp, ptr], [dst, ptr], [lo, i64], [hi, i64], [mn, i64], [mx, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let*',
                        [
                            [vmn, [vec, i32, 8], [vbcast, [vec, i32, 8], mn]],
                            [vmx, [vec, i32, 8], [vbcast, [vec, i32, 8], mx]],
                            [cur, ptr, ['ptr+', vp, [shl, lo, 2]]],
                            [dp, ptr, dst],
                            [n, i64, ['-', hi, lo]],
                            [k, i64, [shr, n, 4]]
                        ],
                        [
                            while,
                            ['>', k, 0],
                            [
                                'let*',
                                [
                                    [x0, [vec, i32, 8], [vload, [vec, i32, 8], cur, 0]],
                                    [x1, [vec, i32, 8], [vload, [vec, i32, 8], cur, 32]],
                                    [m0, i64, ['xor', [vmask, [vor, [vgt, vmn, x0], [vgt, x0, vmx]]], 255]],
                                    [m1, i64, ['xor', [vmask, [vor, [vgt, vmn, x1], [vgt, x1, vmx]]], 255]]
                                ],
                                [store, i8, dp, 0, [trunc, i8, m0]],
                                [store, i8, dp, 1, [trunc, i8, m1]],
                                ['set!', dp, ['ptr+', dp, 2]],
                                ['set!', cur, ['ptr+', cur, 64]],
                                ['set!', k, ['-', k, 1]]
                            ]
                        ],
                        [vzeroupper],
                        [
                            'let',
                            [[rem_b, i64, ['and', n, -16]], [span, i64, ['-', mx, mn]]],
                            [
                                while,
                                ['<', rem_b, n],
                                [
                                    'let',
                                    [[b, i64, 0], [bit, i64, 0], [lim, i64, [select, ['<', ['+', rem_b, 8], n], ['+', rem_b, 8], n]]],
                                    [
                                        while,
                                        ['<', ['+', rem_b, bit], lim],
                                        [
                                            'if',
                                            ['u<=', ['-', [sext, i64, [loadx, i32, vp, ['+', lo, ['+', rem_b, bit]], 4, 0]], mn], span],
                                            ['set!', b, ['or', b, [shl, 1, bit]]]
                                        ],
                                        ['set!', bit, ['+', bit, 1]]
                                    ],
                                    [store, i8, dp, 0, [trunc, i8, b]],
                                    ['set!', dp, ['ptr+', dp, 1]],
                                    ['set!', rem_b, ['+', rem_b, 8]]
                                ]
                            ]
                        ]
                    ]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_w1x_f64_mul_add1_avx",
            [[pa, ptr], [pb, ptr], [pd, ptr], [n, i64], [alpha, f64], [one, f64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let',
                        [
                            [va, [vec, f64, 4], [vbcast, [vec, f64, 4], alpha]],
                            [v1, [vec, f64, 4], [vbcast, [vec, f64, 4], one]],
                            [ca, ptr, pa],
                            [cb, ptr, pb],
                            [cd, ptr, pd],
                            [k, i64, [shr, n, 3]]
                        ],
                        [
                            while,
                            ['>', k, 0],
                            [
                                'let',
                                [
                                    [a0, [vec, f64, 4], [vload, [vec, f64, 4], ca, 0]],
                                    [a1, [vec, f64, 4], [vload, [vec, f64, 4], ca, 32]],
                                    [b0, [vec, f64, 4], [vload, [vec, f64, 4], cb, 0]],
                                    [b1, [vec, f64, 4], [vload, [vec, f64, 4], cb, 32]]
                                ],
                                [vstore, [vec, f64, 4], cd, 0, [vmul, a0, [vadd, v1, [vmul, va, b0]]]],
                                [vstore, [vec, f64, 4], cd, 32, [vmul, a1, [vadd, v1, [vmul, va, b1]]]],
                                ['set!', ca, ['ptr+', ca, 64]],
                                ['set!', cb, ['ptr+', cb, 64]],
                                ['set!', cd, ['ptr+', cd, 64]],
                                ['set!', k, ['-', k, 1]]
                            ]
                        ],
                        [vzeroupper],
                        [
                            'let',
                            [[i, i64, ['and', n, -8]]],
                            [
                                while,
                                ['<', i, n],
                                [
                                    storex,
                                    f64,
                                    pd,
                                    i,
                                    8,
                                    0,
                                    [fmul, [loadx, f64, pa, i, 8, 0], [fadd, 1.0, [fmul, alpha, [loadx, f64, pb, i, 8, 0]]]]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ]
                    ]
                ],
                [portable, [ret]]
            ]
        ]
    ].

%% AVX2 packed-bitmask f64 filter kernels (8 f64s/iter via vcmppd + vmovmskpd, 100% NaN-safe, zero branches!).
% local
xa_air_rt_w1d_simd_mask_f64() ->
    [
        [
            routine,
            "rt_w1x_f64_mask_range_avx",
            [[vp, ptr], [mp, ptr], [dp, ptr], [lo, i64], [vn, i64], [nb, i64], [mn, f64], [mx, f64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let*',
                        [
                            [vmn, [vec, f64, 4], [vbcast, [vec, f64, 4], mn]],
                            [vmx, [vec, f64, 4], [vbcast, [vec, f64, 4], mx]],
                            [safe_b, i64, [shr, ['-', vn, lo], 3]],
                            [lim_b, i64, [select, ['<', nb, safe_b], nb, safe_b]],
                            [bi, i64, 0],
                            [cur, ptr, ['ptr+', vp, [shl, lo, 3]]]
                        ],
                        [
                            while,
                            ['<', bi, lim_b],
                            [
                                'let*',
                                [
                                    [mb, i64, [zext, i64, [loadx, i8, mp, bi, 1, 0]]],
                                    [x0, [vec, f64, 4], [vload, [vec, f64, 4], cur, 0]],
                                    [x1, [vec, f64, 4], [vload, [vec, f64, 4], cur, 32]],
                                    [
                                        m0,
                                        i64,
                                        [
                                            'and',
                                            [vmask, [vor, [vgt, x0, vmn], [veq, x0, vmn]]],
                                            [vmask, [vor, [vgt, vmx, x0], [veq, x0, vmx]]]
                                        ]
                                    ],
                                    [
                                        m1,
                                        i64,
                                        [
                                            'and',
                                            [vmask, [vor, [vgt, x1, vmn], [veq, x1, vmn]]],
                                            [vmask, [vor, [vgt, vmx, x1], [veq, x1, vmx]]]
                                        ]
                                    ]
                                ],
                                [storex, i8, dp, bi, 1, 0, [trunc, i8, ['and', mb, ['or', m0, [shl, m1, 4]]]]],
                                ['set!', cur, ['ptr+', cur, 64]],
                                ['set!', bi, ['+', bi, 1]]
                            ]
                        ],
                        [vzeroupper],
                        [
                            while,
                            ['<', bi, nb],
                            [
                                'let',
                                [
                                    [mb, i64, [zext, i64, [loadx, i8, mp, bi, 1, 0]]],
                                    [base, i64, ['+', lo, [shl, bi, 3]]],
                                    [ob, i64, 0]
                                ],
                                [
                                    while,
                                    ['!=', mb, 0],
                                    [
                                        'let*',
                                        [[tz, i64, [ctz, mb]], [idx, i64, ['+', base, tz]]],
                                        ['if', ['u>=', idx, vn], [tailcall, "rt_prim_oob"]],
                                        [
                                            'let',
                                            [[x, f64, [loadx, f64, vp, idx, 8, 0]]],
                                            [
                                                'set!',
                                                ob,
                                                ['or', ob, [shl, ['and', [select, ['f>=', x, mn], 1, 0], [select, ['f<=', x, mx], 1, 0]], tz]]
                                            ]
                                        ],
                                        ['set!', mb, ['and', mb, ['-', mb, 1]]]
                                    ]
                                ],
                                [storex, i8, dp, bi, 1, 0, [trunc, i8, ob]]
                            ],
                            ['set!', bi, ['+', bi, 1]]
                        ]
                    ]
                ],
                [
                    windows,
                    [
                        'let',
                        [[bi, i64, 0]],
                        [
                            while,
                            ['<', bi, nb],
                            [
                                'let',
                                [
                                    [mb, i64, [zext, i64, [loadx, i8, mp, bi, 1, 0]]],
                                    [base, i64, ['+', lo, [shl, bi, 3]]],
                                    [ob, i64, 0]
                                ],
                                [
                                    while,
                                    ['!=', mb, 0],
                                    [
                                        'let*',
                                        [[tz, i64, [ctz, mb]], [idx, i64, ['+', base, tz]]],
                                        ['if', ['u>=', idx, vn], [tailcall, "rt_prim_oob"]],
                                        [
                                            'let',
                                            [[x, f64, [loadx, f64, vp, idx, 8, 0]]],
                                            [
                                                'set!',
                                                ob,
                                                ['or', ob, [shl, ['and', [select, ['f>=', x, mn], 1, 0], [select, ['f<=', x, mx], 1, 0]], tz]]
                                            ]
                                        ],
                                        ['set!', mb, ['and', mb, ['-', mb, 1]]]
                                    ]
                                ],
                                [storex, i8, dp, bi, 1, 0, [trunc, i8, ob]]
                            ],
                            ['set!', bi, ['+', bi, 1]]
                        ]
                    ]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_w1x_f64_mask_lt_avx",
            [[vp, ptr], [mp, ptr], [dp, ptr], [lo, i64], [vn, i64], [nb, i64], [mx, f64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let*',
                        [
                            [vmx, [vec, f64, 4], [vbcast, [vec, f64, 4], mx]],
                            [safe_b, i64, [shr, ['-', vn, lo], 3]],
                            [lim_b, i64, [select, ['<', nb, safe_b], nb, safe_b]],
                            [bi, i64, 0],
                            [cur, ptr, ['ptr+', vp, [shl, lo, 3]]]
                        ],
                        [
                            while,
                            ['<', bi, lim_b],
                            [
                                'let*',
                                [
                                    [mb, i64, [zext, i64, [loadx, i8, mp, bi, 1, 0]]],
                                    [x0, [vec, f64, 4], [vload, [vec, f64, 4], cur, 0]],
                                    [x1, [vec, f64, 4], [vload, [vec, f64, 4], cur, 32]],
                                    [m0, i64, [vmask, [vgt, vmx, x0]]],
                                    [m1, i64, [vmask, [vgt, vmx, x1]]]
                                ],
                                [storex, i8, dp, bi, 1, 0, [trunc, i8, ['and', mb, ['or', m0, [shl, m1, 4]]]]],
                                ['set!', cur, ['ptr+', cur, 64]],
                                ['set!', bi, ['+', bi, 1]]
                            ]
                        ],
                        [vzeroupper],
                        [
                            while,
                            ['<', bi, nb],
                            [
                                'let',
                                [
                                    [mb, i64, [zext, i64, [loadx, i8, mp, bi, 1, 0]]],
                                    [base, i64, ['+', lo, [shl, bi, 3]]],
                                    [ob, i64, 0]
                                ],
                                [
                                    while,
                                    ['!=', mb, 0],
                                    [
                                        'let*',
                                        [[tz, i64, [ctz, mb]], [idx, i64, ['+', base, tz]]],
                                        ['if', ['u>=', idx, vn], [tailcall, "rt_prim_oob"]],
                                        ['set!', ob, ['or', ob, [shl, [select, ['f<', [loadx, f64, vp, idx, 8, 0], mx], 1, 0], tz]]],
                                        ['set!', mb, ['and', mb, ['-', mb, 1]]]
                                    ]
                                ],
                                [storex, i8, dp, bi, 1, 0, [trunc, i8, ob]]
                            ],
                            ['set!', bi, ['+', bi, 1]]
                        ]
                    ]
                ],
                [portable, [ret]]
            ]
        ]
    ].

%% Assembles all register-resident SIMD kernels behind the vector, equality, fill, and byte-scan primitives.
xa_air_rt_w1d_x64_simd_routines() ->
    xa_append_fast(
        xa_air_rt_w1d_x64_ew_routines(),
        xa_air_rt_w1d_share_x64_arms(
            xa_air_rt_w1d_a64_shared(),
            xa_air_rt_w1d_concat(
                [
                    xa_air_rt_w1d_simd_part_01(),
                    xa_air_rt_w1d_simd_part_02(),
                    xa_air_rt_w1d_simd_part_03(),
                    xa_air_rt_w1d_simd_part_04(),
                    xa_air_rt_w1d_simd_part_05(),
                    xa_air_rt_w1d_simd_part_06(),
                    xa_air_rt_w1d_simd_part_07(),
                    xa_air_rt_w1d_simd_part_07b(),
                    xa_air_rt_w1d_simd_part_08(),
                    xa_air_rt_w1d_simd_part_08b(),
                    xa_air_rt_w1d_simd_part_09(),
                    xa_air_rt_w1d_simd_filter_i32(),
                    xa_air_rt_w1d_simd_mask_f64(),
                    xa_air_rt_w1d_simd_extra_a(),
                    xa_air_rt_w1d_simd_extra_b()
                ]
            ),
            nil
        )
    ).

%% Beam-block checks and the pair kernels (reversal and the result max-heap sift) shared by the beam builtins.
% local
xa_air_rt_w1d_beam_core() ->
    [
        [
            routine,
            "rt_w1d_beam_chk",
            [[s, val], [beam_v, val]],
            '->',
            [i64],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wb, i64, ['val->i64', beam_v]]],
                [
                    'if',
                    ['or', ['!=', ['and', ws, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', ws], -5], 248], 56]],
                    [progn, ['call-void', "rt_err_not_f64v", ws], [ret, 0]]
                ],
                ['if', ['!=', ['and', wb, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, 0]]],
                [
                    'let',
                    [[n, i64, [load, i64, ['i64->ptr', ws], 3]], [b, i64, [sar, wb, 3]]],
                    [
                        'if',
                        ['or', ['<', b, 0], ['>', b, n], ['>', ['+', b, 4], n]],
                        [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                    ],
                    [
                        'let*',
                        [
                            [sp, ptr, ['i64->ptr', ['+', ws, 11]]],
                            [kf, f64, [loadx, f64, sp, b, 8, 0]],
                            [cf, f64, [loadx, f64, sp, b, 8, 8]],
                            [af, f64, [loadx, f64, sp, b, 8, 16]],
                            [k, i64, ['f64->i64', kf]],
                            [c, i64, ['f64->i64', cf]],
                            [a, i64, ['f64->i64', af]]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['!=', ['f64->bits', ['i64->f64', k]], ['f64->bits', kf]],
                                ['!=', ['f64->bits', ['i64->f64', c]], ['f64->bits', cf]],
                                ['!=', ['f64->bits', ['i64->f64', a]], ['f64->bits', af]],
                                ['<', k, 0],
                                ['<', c, 0],
                                ['<', a, 0],
                                ['>', c, a],
                                ['>', k, n],
                                ['>', a, n],
                                ['>', ['+', ['+', b, 4], [shl, ['+', k, a], 1]], n]
                            ],
                            [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                        ],
                        [ret, 1]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_pairs_reverse",
            [[h, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[hp, ptr, ['i64->ptr', h]], [i, i64, 0], [j, i64, ['-', n, 1]]],
                [
                    while,
                    ['<', i, j],
                    [
                        'let',
                        [[ka, f64, [loadx, f64, hp, i, 16, 0]], [pa, f64, [loadx, f64, hp, i, 16, 8]]],
                        [storex, f64, hp, i, 16, 0, [loadx, f64, hp, j, 16, 0]],
                        [storex, f64, hp, i, 16, 8, [loadx, f64, hp, j, 16, 8]],
                        [storex, f64, hp, j, 16, 0, ka],
                        [storex, f64, hp, j, 16, 8, pa]
                    ],
                    ['set!', i, ['+', i, 1]],
                    ['set!', j, ['-', j, 1]]
                ],
                [ret]
            ]
        ],
        [
            routine,
            "rt_w1d_heap_down_max",
            [[h, i64], [n, i64], [i, i64], [key, f64], [pay, f64], [e, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [pe, i64, ['+', h, [shl, n, 4]]],
                    [dh, i64, ['-', 16, h]],
                    [pj, i64, ['+', h, [shl, i, 4]]],
                    [pl, i64, ['+', ['+', pj, pj], dh]],
                    [x, f64, key],
                    [y, f64, pay],
                    [left, i64, e]
                ],
                [
                    while,
                    ['>=', left, 0],
                    [
                        while,
                        ['u<', pl, pe],
                        [
                            'let',
                            [[pc, i64, pl], [tie, i64, 0]],
                            [
                                'if',
                                ['<', ['+', pl, 16], pe],
                                [
                                    'let',
                                    [[ck, f64, [load, f64, ['i64->ptr', pl], 0]], [rk, f64, [load, f64, ['i64->ptr', pl], 16]]],
                                    ['set!', tie, [select, ['f<', ck, rk], 0, [select, ['f<', rk, ck], 0, 1]]],
                                    ['set!', pc, [select, ['f<', ck, rk], ['+', pl, 16], pl]]
                                ]
                            ],
                            [
                                'let',
                                [[ck, f64, [load, f64, ['i64->ptr', pc], 0]]],
                                [
                                    'if',
                                    ['and', ['==', tie, 0], ['f<', x, ck]],
                                    [
                                        progn,
                                        [store, f64, ['i64->ptr', pj], 0, ck],
                                        [store, f64, ['i64->ptr', pj], 8, [load, f64, ['i64->ptr', pc], 8]],
                                        ['set!', pj, pc],
                                        ['set!', pl, ['+', ['+', pc, pc], dh]]
                                    ],
                                    ['set!', pl, [select, ['and', ['==', tie, 0], ['f<', ck, x]], pe, ['-', 0, pl]]]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['<', pl, 0], ['set!', pl, ['-', 0, pl]]],
                    [
                        while,
                        ['<', pl, pe],
                        [
                            'let',
                            [[pc, i64, pl], [d, i64, 1]],
                            [
                                'if',
                                ['<', ['+', pl, 16], pe],
                                [
                                    'let',
                                    [[ck, f64, [load, f64, ['i64->ptr', pl], 0]], [rk, f64, [load, f64, ['i64->ptr', pl], 16]]],
                                    [
                                        'if',
                                        ['==', ['or', [select, ['f<', ck, rk], 1, 0], [select, ['f<', rk, ck], 1, 0]], 0],
                                        [
                                            'let',
                                            [
                                                [ta, i64, [select, ['f-ord', ck, ck], ['f64->bits', ck], 9223372036854775807]],
                                                [tb, i64, [select, ['f-ord', rk, rk], ['f64->bits', rk], 9223372036854775807]],
                                                [cp, f64, [load, f64, ['i64->ptr', pl], 8]],
                                                [rp, f64, [load, f64, ['i64->ptr', pl], 24]]
                                            ],
                                            ['set!', ta, ['xor', ta, [shr, [sar, ta, 63], 1]]],
                                            ['set!', tb, ['xor', tb, [shr, [sar, tb, 63], 1]]],
                                            ['set!', d, [select, ['==', ta, tb], 0, 1]],
                                            ['if', ['<', ta, tb], ['set!', d, -1]],
                                            [
                                                'if',
                                                ['==', d, 0],
                                                [
                                                    progn,
                                                    ['set!', ta, [select, ['f-ord', cp, cp], ['f64->bits', cp], 9223372036854775807]],
                                                    ['set!', tb, [select, ['f-ord', rp, rp], ['f64->bits', rp], 9223372036854775807]],
                                                    ['set!', ta, ['xor', ta, [shr, [sar, ta, 63], 1]]],
                                                    ['set!', tb, ['xor', tb, [shr, [sar, tb, 63], 1]]],
                                                    ['set!', d, [select, ['==', ta, tb], 0, 1]],
                                                    ['if', ['<', ta, tb], ['set!', d, -1]]
                                                ]
                                            ],
                                            [
                                                'if',
                                                ['==', d, 0],
                                                [
                                                    progn,
                                                    ['set!', ta, ['f64->bits', ck]],
                                                    ['set!', tb, ['f64->bits', rk]],
                                                    ['set!', d, [select, ['==', ta, tb], 0, 1]],
                                                    ['if', ['<', ta, tb], ['set!', d, -1]]
                                                ]
                                            ],
                                            ['if', ['and', ['==', d, 0], ['<', ['f64->bits', cp], ['f64->bits', rp]]], ['set!', d, -1]],
                                            ['set!', pc, [select, ['<', d, 0], ['+', pl, 16], pl]]
                                        ],
                                        ['set!', pc, [select, ['f<', ck, rk], ['+', pl, 16], pl]]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[ck, f64, [load, f64, ['i64->ptr', pc], 0]]],
                                ['set!', d, 1],
                                [
                                    'if',
                                    ['f<', x, ck],
                                    ['set!', d, -1],
                                    [
                                        'if',
                                        ['not', ['f<', ck, x]],
                                        [
                                            'let',
                                            [
                                                [ta, i64, [select, ['f-ord', x, x], ['f64->bits', x], 9223372036854775807]],
                                                [tb, i64, [select, ['f-ord', ck, ck], ['f64->bits', ck], 9223372036854775807]],
                                                [cp, f64, [load, f64, ['i64->ptr', pc], 8]]
                                            ],
                                            ['set!', ta, ['xor', ta, [shr, [sar, ta, 63], 1]]],
                                            ['set!', tb, ['xor', tb, [shr, [sar, tb, 63], 1]]],
                                            ['set!', d, [select, ['==', ta, tb], 0, 1]],
                                            ['if', ['<', ta, tb], ['set!', d, -1]],
                                            [
                                                'if',
                                                ['==', d, 0],
                                                [
                                                    progn,
                                                    ['set!', ta, [select, ['f-ord', y, y], ['f64->bits', y], 9223372036854775807]],
                                                    ['set!', tb, [select, ['f-ord', cp, cp], ['f64->bits', cp], 9223372036854775807]],
                                                    ['set!', ta, ['xor', ta, [shr, [sar, ta, 63], 1]]],
                                                    ['set!', tb, ['xor', tb, [shr, [sar, tb, 63], 1]]],
                                                    ['set!', d, [select, ['==', ta, tb], 0, 1]],
                                                    ['if', ['<', ta, tb], ['set!', d, -1]]
                                                ]
                                            ],
                                            [
                                                'if',
                                                ['==', d, 0],
                                                [
                                                    progn,
                                                    ['set!', ta, ['f64->bits', x]],
                                                    ['set!', tb, ['f64->bits', ck]],
                                                    ['set!', d, [select, ['==', ta, tb], 0, 1]],
                                                    ['if', ['<', ta, tb], ['set!', d, -1]]
                                                ]
                                            ],
                                            ['if', ['and', ['==', d, 0], ['<', ['f64->bits', y], ['f64->bits', cp]]], ['set!', d, -1]]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['<', d, 0],
                                    [
                                        progn,
                                        [store, f64, ['i64->ptr', pj], 0, ck],
                                        [store, f64, ['i64->ptr', pj], 8, [load, f64, ['i64->ptr', pc], 8]],
                                        ['set!', pj, pc],
                                        ['set!', pl, ['+', ['+', pc, pc], dh]]
                                    ],
                                    ['set!', pl, pe]
                                ]
                            ]
                        ]
                    ],
                    [store, f64, ['i64->ptr', pj], 0, x],
                    [store, f64, ['i64->ptr', pj], 8, y],
                    ['set!', left, ['-', left, 1]],
                    [
                        'if',
                        ['>=', left, 0],
                        [
                            progn,
                            ['set!', pe, ['-', pe, 16]],
                            ['set!', pj, ['-', 16, dh]],
                            ['set!', x, [load, f64, ['i64->ptr', pe], 0]],
                            ['set!', y, [load, f64, ['i64->ptr', pe], 8]],
                            [store, f64, ['i64->ptr', pe], 0, [load, f64, ['i64->ptr', pj], 0]],
                            [store, f64, ['i64->ptr', pe], 8, [load, f64, ['i64->ptr', pj], 8]],
                            ['set!', pl, ['+', pj, 16]]
                        ]
                    ]
                ],
                [ret]
            ]
        ]
    ].

%% Beam merge kernels: keys and payloads into a beam block's result heap and candidate heap (min-heap sift).
% local
xa_air_rt_w1d_beam_merge() ->
    [
        [
            routine,
            "rt_w1d_beam_merge_run",
            [[ws, i64], [ko, i64], [wi, i64], [io, i64], [cnt, i64], [b, i64], [wk, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'call-void',
                "rt_w1d_beam_merge_core",
                ws,
                ['+', ['+', ws, 11], [shl, ko, 3]],
                ['if', ['==', [load, i64, ['i64->ptr', wi], 3], 0], 0, ['+', ['+', wi, 11], [shl, io, 2]]],
                io,
                cnt,
                b,
                wk
            ],
            [ret]
        ],
        [
            routine,
            "rt_w1d_beam_merge_core",
            [[ws, i64], [kp, i64], [ip, i64], [io, i64], [cnt, i64], [b, i64], [wk, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [sp, ptr, ['i64->ptr', ['+', ws, 11]]],
                    [k, i64, ['f64->i64', [loadx, f64, sp, b, 8, 0]]],
                    [cn, i64, ['f64->i64', [loadx, f64, sp, b, 8, 8]]],
                    [ccap, i64, ['f64->i64', [loadx, f64, sp, b, 8, 16]]],
                    [rn, i64, ['f64->i64', [loadx, f64, sp, b, 8, 24]]],
                    [rb, i64, ['+', ['+', ws, 11], [shl, ['+', b, 4], 3]]],
                    [rp, ptr, ['i64->ptr', rb]],
                    [cp, ptr, ['i64->ptr', ['+', rb, [shl, k, 4]]]],
                    [nk, i64, [load, i64, ['i64->ptr', wk], 3]],
                    [i, i64, 0]
                ],
                ['if', ['or', ['<', rn, 0], ['>', rn, k]], ['set!', rn, k]],
                ['if', ['<=', k, 0], ['set!', i, cnt]],
                [
                    while,
                    ['<', i, cnt],
                    [
                        'let',
                        [[kr, f64, [loadx, f64, ['i64->ptr', kp], i, 8, 0]]],
                        [
                            'if',
                            ['or', ['<', rn, k], ['f<', kr, [load, f64, rp, 0]]],
                            [
                                'let*',
                                [
                                    [key, f64, ['if', ['f==', kr, kr], kr, ['bits->f64', 9218868437227405312]]],
                                    [p, i64, ['if', ['==', ip, 0], ['+', io, i], [sext, i64, [loadx, i32, ['i64->ptr', ip], i, 4, 0]]]],
                                    [pf, f64, ['i64->f64', p]]
                                ],
                                [
                                    'if',
                                    ['<', cn, ccap],
                                    [
                                        'let',
                                        [[j, i64, cn], [go, i64, 1]],
                                        [
                                            while,
                                            ['and', ['!=', go, 0], ['>', j, 0]],
                                            [
                                                'let',
                                                [[pj, i64, [shr, ['-', j, 1], 1]]],
                                                [
                                                    'if',
                                                    ['f>', [loadx, f64, cp, pj, 16, 0], key],
                                                    [
                                                        progn,
                                                        [storex, f64, cp, j, 16, 0, [loadx, f64, cp, pj, 16, 0]],
                                                        [storex, f64, cp, j, 16, 8, [loadx, f64, cp, pj, 16, 8]],
                                                        ['set!', j, pj]
                                                    ],
                                                    ['set!', go, 0]
                                                ]
                                            ]
                                        ],
                                        [storex, f64, cp, j, 16, 0, key],
                                        [storex, f64, cp, j, 16, 8, pf],
                                        ['set!', cn, ['+', cn, 1]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['or', ['==', nk, 0], ['==', [zext, i64, [loadx, i8, ['i64->ptr', ['+', wk, 11]], p, 1, 0]], 0]],
                                    [
                                        'if',
                                        ['<', rn, k],
                                        [
                                            'let',
                                            [[j, i64, rn], [go, i64, 1]],
                                            [
                                                while,
                                                ['and', ['!=', go, 0], ['>', j, 0]],
                                                [
                                                    'let',
                                                    [[pj, i64, [shr, ['-', j, 1], 1]]],
                                                    [
                                                        'if',
                                                        ['f<', [loadx, f64, rp, pj, 16, 0], key],
                                                        [
                                                            progn,
                                                            [storex, f64, rp, j, 16, 0, [loadx, f64, rp, pj, 16, 0]],
                                                            [storex, f64, rp, j, 16, 8, [loadx, f64, rp, pj, 16, 8]],
                                                            ['set!', j, pj]
                                                        ],
                                                        ['set!', go, 0]
                                                    ]
                                                ]
                                            ],
                                            [storex, f64, rp, j, 16, 0, key],
                                            [storex, f64, rp, j, 16, 8, pf],
                                            ['set!', rn, ['+', rn, 1]]
                                        ],
                                        [
                                            'let',
                                            [[j, i64, 0], [go, i64, 1]],
                                            [
                                                while,
                                                ['!=', go, 0],
                                                [
                                                    'let',
                                                    [[l, i64, ['+', [shl, j, 1], 1]]],
                                                    [
                                                        'if',
                                                        ['>=', l, k],
                                                        ['set!', go, 0],
                                                        [
                                                            'let*',
                                                            [
                                                                [
                                                                    c,
                                                                    i64,
                                                                    [
                                                                        'if',
                                                                        ['<', ['+', l, 1], k],
                                                                        [select, ['f>', [loadx, f64, rp, ['+', l, 1], 16, 0], [loadx, f64, rp, l, 16, 0]], ['+', l, 1], l],
                                                                        l
                                                                    ]
                                                                ],
                                                                [ck, f64, [loadx, f64, rp, c, 16, 0]]
                                                            ],
                                                            [
                                                                'if',
                                                                ['f>', ck, key],
                                                                [
                                                                    progn,
                                                                    [storex, f64, rp, j, 16, 0, ck],
                                                                    [storex, f64, rp, j, 16, 8, [loadx, f64, rp, c, 16, 8]],
                                                                    ['set!', j, c]
                                                                ],
                                                                ['set!', go, 0]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [storex, f64, rp, j, 16, 0, key],
                                            [storex, f64, rp, j, 16, 8, pf]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [storex, f64, sp, b, 8, 8, ['i64->f64', cn]],
                [storex, f64, sp, b, 8, 24, ['i64->f64', rn]],
                [ret]
            ]
        ],
        [
            routine,
            "rt_w1d_heap_down_min",
            [[h, i64], [n, i64], [i, i64], [key, f64], [pay, f64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[hp, ptr, ['i64->ptr', h]], [j, i64, i], [go, i64, 1]],
                [
                    while,
                    ['!=', go, 0],
                    [
                        'let',
                        [[l, i64, ['+', [shl, j, 1], 1]]],
                        [
                            'if',
                            ['>=', l, n],
                            ['set!', go, 0],
                            [
                                'let*',
                                [
                                    [
                                        c,
                                        i64,
                                        [
                                            'if',
                                            ['<', ['+', l, 1], n],
                                            [select, ['f<', [loadx, f64, hp, ['+', l, 1], 16, 0], [loadx, f64, hp, l, 16, 0]], ['+', l, 1], l],
                                            l
                                        ]
                                    ],
                                    [ck, f64, [loadx, f64, hp, c, 16, 0]]
                                ],
                                [
                                    'if',
                                    ['f<', ck, key],
                                    [
                                        progn,
                                        [storex, f64, hp, j, 16, 0, ck],
                                        [storex, f64, hp, j, 16, 8, [loadx, f64, hp, c, 16, 8]],
                                        ['set!', j, c]
                                    ],
                                    ['set!', go, 0]
                                ]
                            ]
                        ]
                    ]
                ],
                [storex, f64, hp, j, 16, 0, key],
                [storex, f64, hp, j, 16, 8, pay],
                [ret]
            ]
        ]
    ].

%% Beam-block argument checks and in-place runners.
% local
xa_air_rt_w1d_beam_run() ->
    [
        [
            routine,
            "rt_w1d_f64v_copy",
            [[s, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [n, i64, [load, i64, ['i64->ptr', ['val->i64', s]], 3]],
                    [totb, i64, ['+', 16, [shl, n, 3]]],
                    [p, i64, [call, "rt_alloc", totb]]
                ],
                [memcpy, ['i64->ptr', p], ['i64->ptr', ['-', ['val->i64', s], 5]], totb],
                [store, i64, ['i64->ptr', p], 0, ['or', [shl, totb, 8], 56]],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ],
        [
            routine,
            "rt_w1d_f64v_inplace",
            [[s, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]]],
                [
                    'if',
                    [
                        'or',
                        ['==', ['tc-load', sandbox], 2],
                        ['!=', ['and', ws, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ws], -5], 248], 56]
                    ],
                    [ret, 0]
                ],
                [ret, [call, "rt_w1d_vec_writable", ['-', ws, 5]]]
            ]
        ],
        [
            routine,
            "rt_w1d_beam_reset_chk",
            [[s, val], [beam_v, val], [k_v, val], [a_v, val]],
            '->',
            [i64],
            [
                'let',
                [
                    [ws, i64, ['val->i64', s]],
                    [wb, i64, ['val->i64', beam_v]],
                    [wk, i64, ['val->i64', k_v]],
                    [wa, i64, ['val->i64', a_v]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', ws, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', ws], -5], 248], 56]],
                    [progn, ['call-void', "rt_err_not_f64v", ws], [ret, 0]]
                ],
                [
                    'if',
                    ['!=', ['and', ['or', wb, ['or', wk, wa]], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, 0]]
                ],
                [
                    'let',
                    [
                        [n, i64, [load, i64, ['i64->ptr', ws], 3]],
                        [b, i64, [sar, wb, 3]],
                        [k, i64, [sar, wk, 3]],
                        [a, i64, [sar, wa, 3]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<', b, 0],
                            ['<', k, 0],
                            ['<', a, 0],
                            ['>', b, n],
                            ['>', k, n],
                            ['>', a, n],
                            ['>', ['+', ['+', b, 4], [shl, ['+', k, a], 1]], n]
                        ],
                        [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                    ],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', k, 1]]],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_beam_reset_run",
            [[ws, i64], [b, i64], [k, i64], [a, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [sp, ptr, ['i64->ptr', ['+', ws, 11]]],
                    [p, ptr, ['i64->ptr', ['+', ['+', ws, 11], [shl, ['+', b, 4], 3]]]],
                    [big, f64, [f, 1.0e+300]],
                    [neg, f64, [f, -1.0]],
                    [i, i64, 0]
                ],
                [storex, f64, sp, b, 8, 0, ['i64->f64', k]],
                [storex, f64, sp, b, 8, 8, [f, 0.0]],
                [storex, f64, sp, b, 8, 16, ['i64->f64', a]],
                [storex, f64, sp, b, 8, 24, [f, 0.0]],
                [
                    while,
                    ['<', i, k],
                    [store, f64, p, 0, big],
                    [store, f64, p, 8, neg],
                    ['set!', p, ['ptr+', p, 16]],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret]
            ]
        ],
        [
            routine,
            "rt_w1d_beam_merge_chk",
            [[s, val], [ko_v, val], [ids, val], [io_v, val], [cnt_v, val], [beam_v, val], [skip, val]],
            '->',
            [i64],
            ['if', ['==', [call, "rt_w1d_beam_chk", s, beam_v], 0], [ret, 0]],
            [
                'let',
                [
                    [wi, i64, ['val->i64', ids]],
                    [wk, i64, ['val->i64', skip]],
                    [wo, i64, ['val->i64', ko_v]],
                    [wio, i64, ['val->i64', io_v]],
                    [wc, i64, ['val->i64', cnt_v]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wi, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wi], -5], 248], 184]],
                    [progn, ['call-void', "rt_err_not_i32v", wi], [ret, 0]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wk, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wk], -5], 248], 248]],
                    [progn, ['call-void', "rt_err_not_u8v", wk], [ret, 0]]
                ],
                [
                    'if',
                    ['!=', ['and', ['or', wo, ['or', wio, wc]], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, 0]]
                ],
                [
                    'let',
                    [
                        [n, i64, [load, i64, ['i64->ptr', ['val->i64', s]], 3]],
                        [ni, i64, [load, i64, ['i64->ptr', wi], 3]],
                        [nk, i64, [load, i64, ['i64->ptr', wk], 3]],
                        [ko, i64, [sar, wo, 3]],
                        [io, i64, [sar, wio, 3]],
                        [cnt, i64, [sar, wc, 3]],
                        [i, i64, 0]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<', ko, 0],
                            ['<', io, 0],
                            ['<', cnt, 0],
                            ['>', ko, n],
                            ['>', cnt, n],
                            ['>', ['+', ko, cnt], n],
                            ['and', ['>', ni, 0], ['or', ['>', io, ni], ['>', ['+', io, cnt], ni]]],
                            ['and', ['==', ni, 0], ['or', ['>', io, 4503599627370496], ['>', ['+', io, cnt], 4503599627370496]]]
                        ],
                        [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                    ],
                    [
                        'if',
                        ['>', nk, 0],
                        [
                            while,
                            ['<', i, cnt],
                            [
                                'let',
                                [
                                    [
                                        p,
                                        i64,
                                        [
                                            'if',
                                            ['==', ni, 0],
                                            ['+', io, i],
                                            [sext, i64, [loadx, i32, ['i64->ptr', ['+', wi, 11]], ['+', io, i], 4, 0]]
                                        ]
                                    ]
                                ],
                                ['if', ['or', ['<', p, 0], ['>=', p, nk]], [progn, ['call-void', "rt_prim_oob"], [ret, 0]]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', cnt, 1]]],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_beam_pop_run",
            [[ws, i64], [b, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [sp, ptr, ['i64->ptr', ['+', ws, 11]]],
                    [k, i64, ['f64->i64', [loadx, f64, sp, b, 8, 0]]],
                    [cn, i64, ['f64->i64', [loadx, f64, sp, b, 8, 8]]],
                    [cb, i64, ['+', ['+', ws, 11], [shl, ['+', ['+', b, 4], [shl, k, 1]], 3]]]
                ],
                [
                    'if',
                    ['>', cn, 0],
                    [
                        'let',
                        [[m, i64, ['-', cn, 1]]],
                        [storex, f64, sp, b, 8, 8, ['i64->f64', m]],
                        [
                            'call-void',
                            "rt_w1d_heap_down_min",
                            cb,
                            m,
                            0,
                            [loadx, f64, ['i64->ptr', cb], m, 16, 0],
                            [loadx, f64, ['i64->ptr', cb], m, 16, 8]
                        ]
                    ]
                ],
                [ret]
            ]
        ]
    ].

%% The f64 beam-block routine bundle.
% local
xa_air_rt_w1d_beam() ->
    xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_beam_core(),
            xa_air_rt_w1d_beam_merge(),
            xa_air_rt_w1d_beam_run(),
            xa_air_rt_w1d_beam_sort(),
            xa_air_rt_w1d_beam_pub(),
            xa_air_rt_w1d_beam_step(),
            xa_air_rt_w1d_beam_search_routines(),
            xa_air_rt_w1d_code_scan_routines()
        ]
    ).

%% Public export assembling all Wave 1 Data Alien-S v2 routine groups for AIR runtime lowering.
xa_air_rt_w1d_routines() ->
    _Th1 = xa_air_rt_w1d_helper_routines(),
    _Th2 = xa_append_fast(xa_air_rt_w1d_map_routines(), _Th1),
    _Th3 = xa_append_fast(xa_air_rt_w1d_slice_routines(), _Th2),
    _Th4 = xa_append_fast(xa_air_rt_w1d_vec_make_routines(), _Th3),
    _Th5 = xa_append_fast(xa_air_rt_w1d_strbuf_freeze_routines(), _Th4),
    _Th6 = xa_append_fast(xa_air_rt_w1d_pvec_routines(), _Th5),
    _Th7 = xa_append_fast(xa_air_rt_w1d_u8_2d_routines(), _Th6),
    _Th8 = xa_append_fast(xa_air_rt_w1d_x64_simd_routines(), _Th7),
    _Th9 = xa_append_fast(xa_air_rt_w1d_bytes_routines(), _Th8),
    _Th10 = xa_append_fast(xa_air_rt_w1d_html_scan_routines(), _Th9),
    _Th11 = xa_append_fast(xa_air_rt_w1d_beam(), _Th10),
    _Th12 = xa_append_fast(xa_air_rt_w1d_rng(), _Th11),
    _Th13 = xa_append_fast(xa_air_rt_w1d_crypto_routines(), _Th12),
    _Th14 = xa_append_fast(xa_air_rt_w1d_poly_routines(), _Th13),
    _Th15 = xa_append_fast(xa_air_rt_w1d_aead_routines(), _Th14),
    xa_append_fast(
        xa_append_fast(
            xa_air_rt_w1d_blake2b_routines(),
            xa_append_fast(
                xa_air_rt_w1d_hmac_routines(),
                xa_append_fast(
                    xa_air_rt_w1d_sha1_routines(),
                    xa_append_fast(xa_air_rt_w1d_modexp_routines(), xa_air_rt_w1d_siv_routines())
                )
            )
        ),
        _Th15
    ).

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

